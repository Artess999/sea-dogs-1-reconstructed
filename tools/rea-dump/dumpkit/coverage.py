"""Coverage math: subtract function bodies from executable ranges.

This is the completeness gate.  An executable gap is *explained* only when
every byte of it is padding (``0xCC``, ``0x90`` or ``0x00``); anything else is
``unexplained`` and must fail acceptance.  Functions whose gaps are not
padding are reported, never silently dropped.
"""

from __future__ import annotations

from typing import Callable

from .contract import hex_addr
from .raw import RawFunction

#: Bytes that make a gap harmless: int3, nop and zero fill/alignment.
_PADDING_BYTES = frozenset({0xCC, 0x90, 0x00})

#: Multi-byte alignment NOPs emitted by MSVC (including the hot-patch form).
_NOP_SEQUENCES = (
    b"\x8d\x49\x00",
    b"\x8d\x40\x00",
    b"\x8d\x64\x24\x00",
    b"\x66\x90",
    b"\x8b\xff",
    b"\x8d\xa4\x24\x00\x00\x00\x00",
)


def _is_padding(chunk: bytes) -> bool:
    """True when *chunk* is only padding and alignment NOPs."""
    index = 0
    while index < len(chunk):
        if chunk[index] in _PADDING_BYTES:
            index += 1
            continue
        for sequence in _NOP_SEQUENCES:
            if chunk.startswith(sequence, index):
                index += len(sequence)
                break
        else:
            return False
    return True


def executable_ranges(meta: dict) -> list[tuple[int, int]]:
    """Return ``(start, end)`` for every section marked ``"exec": true``."""
    ranges = [
        (section["start"], section["end"])
        for section in meta.get("sections", [])
        if section.get("exec")
    ]
    return sorted(ranges)


def find_gaps(
    ranges: list[tuple[int, int]], intervals: list[tuple[int, int]]
) -> list[tuple[int, int]]:
    """Subtract *intervals* from *ranges*, returning the uncovered spans.

    Intervals may overlap, be out of order or stick out past a range; the
    result is sorted by address and contains only non-empty spans.
    """
    if not ranges:
        return []

    gaps: list[tuple[int, int]] = []
    ordered_intervals = sorted(intervals)
    for range_start, range_end in sorted(ranges):
        if range_end <= range_start:
            continue
        cursor = range_start
        for interval_start, interval_end in ordered_intervals:
            if interval_end <= cursor:
                continue
            if interval_start >= range_end:
                break
            if interval_start > cursor:
                gaps.append((cursor, min(interval_start, range_end)))
            cursor = max(cursor, min(interval_end, range_end))
            if cursor >= range_end:
                break
        if cursor < range_end:
            gaps.append((cursor, range_end))
    return gaps


def _explained(
    data: bytes,
    image_base: int,
    start: int,
    end: int,
    data_ranges: list[tuple[int, int]],
    offset_of: Callable[[int], int | None] | None = None,
) -> bool:
    """True when every byte of ``[start, end)`` is padding or inside a data range.

    A gap is a single span between two functions; the MSVC Debug build packs an
    SEH handler thunk and its ``0xCC`` padding into one span, so a gap is
    explained when each byte is either padding or classified data, and only an
    unclassified *code* byte keeps it ``unexplained``.
    """
    offset = offset_of(start) if offset_of else start - image_base
    if offset is None:
        return False
    for index, byte in enumerate(data[offset : offset + (end - start)]):
        if byte in _PADDING_BYTES:
            continue
        ea = start + index
        if not any(lo <= ea < hi for lo, hi in data_ranges):
            return False
    return True


def classify_gaps(
    data: bytes,
    image_base: int,
    gaps: list[tuple[int, int]],
    data_ranges: list[tuple[int, int]] | None = None,
    offset_of: Callable[[int], int | None] | None = None,
) -> list[dict]:
    """Label each gap as ``padding``, ``data`` or ``unexplained``.

    Bytes are read at ``start - image_base``.  A gap that falls outside the
    file (or runs past its end) counts as padding: there is no code to miss.
    After the padding rule, a gap whose bytes are all padding or inside
    ``data_ranges`` is ``data``; anything else (an unclassified code byte) stays
    ``unexplained``.
    """
    entries: list[dict] = []
    for start, end in gaps:
        offset = offset_of(start) if offset_of else start - image_base
        if offset is None or offset < 0 or offset >= len(data):
            status = "padding"
        else:
            chunk = data[offset : offset + (end - start)]
            if _is_padding(chunk):
                status = "padding"
            elif data_ranges is not None and (
                _explained(
                    data, image_base, start, end, data_ranges, offset_of
                )
                or (
                    end - start > 1
                    and _explained(
                        data, image_base, start + 1, end, data_ranges,
                        offset_of,
                    )
                )
            ):
                status = "data"
            else:
                status = "unexplained"
        entries.append({"start": hex_addr(start), "end": hex_addr(end), "status": status})
    return entries


def body_intervals(fns: list[RawFunction]) -> list[tuple[int, int]]:
    """Return the half-open ``[addr, addr + size)`` span of each function."""
    return sorted((fn.addr, fn.addr + fn.size) for fn in fns)


def _gap_summary(gaps: list[dict]) -> dict:
    return {
        "gaps": list(gaps),
        "gap_count": len(gaps),
        "unexplained": [
            gap["start"] for gap in gaps if gap.get("status") == "unexplained"
        ],
    }


def coverage_document(
    meta: dict,
    before: list[dict],
    after: list[dict],
    recognized: list[dict],
) -> dict:
    """Build ``coverage.json`` from classified gaps before and after recovery."""
    return {
        "version": 1,
        "provider": meta["provider"],
        "binary": meta["binary"],
        "sha256": meta["sha256"],
        "text_ranges": [
            [hex_addr(start), hex_addr(end)]
            for start, end in executable_ranges(meta)
        ],
        "data_ranges": [
            [hex_addr(start), hex_addr(end)]
            for start, end in meta.get("data_ranges", [])
        ],
        "before": _gap_summary(before),
        "after": _gap_summary(after),
        "vtable_targets": list(meta.get("vtable_targets", [])),
        "recognized": list(recognized),
        "recovered": [],
    }
