"""``.text`` coverage accounting for one image.

A gap is a run of executable-section bytes that neither a function body nor a
classified data object accounts for. Padding runs (``int3``, ``nop``, zero
fill) are linker layout, not a gap. An uncovered run that not even one
instruction can start in is reported as ``uncertain``: it may be data the
dump did not classify.

The target is x86-32 only.
"""

from __future__ import annotations

import hashlib
import json
import sys
import threading
from dataclasses import dataclass
from pathlib import Path

import capstone

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import compare  # noqa: E402

from . import datasig  # noqa: E402

# Bytes a linker emits to align or reserve space between functions.
_PADDING = frozenset((0xCC, 0x90, 0x00))

# IMAGE_SCN_MEM_EXECUTE; a PE section without it is data, not a coverage scope.
_EXECUTE = 0x20000000

# Constructing a capstone engine is expensive, so the plausibility check shares
# one engine per thread, as disasm does.
_thread_state = threading.local()


@dataclass(frozen=True)
class CoverageGap:
    """An executable byte run no function or classified data object explains."""

    addr: int
    size: int
    kind: str
    note: str


def _disassembler() -> capstone.Cs:
    md = getattr(_thread_state, "md", None)
    if md is None:
        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        _thread_state.md = md
    return md


def _plausible(code: bytes, base: int) -> bool:
    """True when at least one instruction can start in ``code``.

    Capstone skips bytes it cannot decode, so the first instruction it returns
    may start after an undecodable prefix. A run with no instruction at all is
    the one case the caller cannot call code.
    """
    return next(_disassembler().disasm(code, base), None) is not None


def _span(section: compare.Section) -> int:
    """Declared virtual extent of ``section``, with a raw-size fallback."""
    return section.vsize if section.vsize > 0 else section.raw_size


def _exec_sections(image: compare.Image) -> list[compare.Section]:
    """Sections the PE marks executable; ``.text`` is the headerless fallback.

    :class:`compare.Section` does not carry characteristics, so the PE object
    is consulted when the image has one. A test image built without a PE has
    only section names to go by.
    """
    raw_sections = getattr(getattr(image, "pe", None), "sections", None)
    if raw_sections:
        selected = [
            section
            for section, raw in zip(image.sections, raw_sections)
            if int(getattr(raw, "Characteristics", 0)) & _EXECUTE
        ]
        if selected:
            return selected
    return [section for section in image.sections if section.name == ".text"]


def _read(
    image: compare.Image, section: compare.Section, offset: int, size: int
) -> bytes:
    """Bytes of a section interval; bytes past the file are zero fill."""
    begin = section.raw_off + offset
    raw_end = min(len(image.data), section.raw_off + section.raw_size)
    end = min(begin + size, raw_end)
    raw = image.data[begin:end] if begin < raw_end else b""
    return raw + b"\x00" * (size - len(raw))


def _merge(intervals: list[tuple[int, int]]) -> list[tuple[int, int]]:
    """Sorted, disjoint intervals; touching and overlapping runs are joined."""
    merged: list[tuple[int, int]] = []
    for start, end in sorted((start, end) for start, end in intervals if end > start):
        if merged and start <= merged[-1][1]:
            merged[-1] = (merged[-1][0], max(merged[-1][1], end))
        else:
            merged.append((start, end))
    return merged


def _uncovered(
    window: tuple[int, int], covered: list[tuple[int, int]]
) -> list[tuple[int, int]]:
    """Runs of ``window`` that no covered interval touches."""
    start, end = window
    result: list[tuple[int, int]] = []
    position = start
    for covered_start, covered_end in covered:
        if covered_end <= position:
            continue
        if covered_start > position:
            result.append((position, min(covered_start, end)))
        position = max(position, covered_end)
        if position >= end:
            break
    if position < end:
        result.append((position, end))
    return result


def _nonpadding(data: bytes, base: int) -> list[tuple[int, bytes]]:
    """Maximal non-padding runs of ``data`` as ``(addr, bytes)``."""
    runs: list[tuple[int, bytes]] = []
    start: int | None = None
    for position, byte in enumerate(data):
        if byte in _PADDING:
            if start is not None:
                runs.append((base + start, data[start:position]))
                start = None
        elif start is None:
            start = position
    if start is not None:
        runs.append((base + start, data[start:]))
    return runs


def _dump_data_ranges(
    dump_dir: Path, image: compare.Image
) -> list[tuple[int, int]]:
    """Data extents the dump's own coverage pass classified in code sections.

    ``coverage.json`` records IDA's data/code split for executable sections,
    including multi-byte alignment NOPs, linker markers and jump tables that
    never appear in ``globals.json`` (which only carries named data outside
    code). The gate reuses that evidence rather than re-decoding every gap.
    The document's embedded ``sha256`` must match the image being judged: a
    dump from a different build is no evidence. A missing, malformed or stale
    file is no evidence, not an error.
    """
    path = Path(dump_dir) / "coverage.json"
    try:
        document = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return []
    if not isinstance(document, dict):
        return []
    expected = document.get("sha256")
    if not isinstance(expected, str):
        return []
    actual = hashlib.sha256(image.data).hexdigest()
    if expected.lower() != actual:
        return []
    entries = document.get("data_ranges")
    if not isinstance(entries, list):
        return []
    ranges: list[tuple[int, int]] = []
    for entry in entries:
        if not isinstance(entry, (list, tuple)) or len(entry) != 2:
            continue
        try:
            start = int(str(entry[0]), 16)
            end = int(str(entry[1]), 16)
        except ValueError:
            continue
        if end > start:
            ranges.append((start, end))
    return ranges


def load_data_ranges(
    dump_dir: Path, image: compare.Image
) -> list[tuple[int, int]]:
    """Classified data extents from ``globals.json`` and dump coverage.

    The dump parser is :func:`funcmatch.datasig.load_globals`; this function
    only projects each object to an address interval and discards the part
    outside the image's executable sections. Objects are already absolute VAs,
    so no rebasing is applied. ``coverage.json`` contributes the executable-
    section data runs IDA classified (jump tables, alignment NOPs, linker
    markers); it is clipped the same way.
    """
    objects = datasig.load_globals(dump_dir)
    windows = [
        (
            image.image_base + section.va,
            image.image_base + section.va + _span(section),
        )
        for section in _exec_sections(image)
    ]
    ranges: list[tuple[int, int]] = []
    intervals = [(obj.addr, obj.addr + obj.size) for obj in objects.values() if obj.size > 0]
    intervals.extend(_dump_data_ranges(dump_dir, image))
    for start, end in intervals:
        for window_start, window_end in windows:
            clipped_start = max(start, window_start)
            clipped_end = min(end, window_end)
            if clipped_start < clipped_end:
                ranges.append((clipped_start, clipped_end))
    return sorted(set(ranges))


def text_gaps(
    image: compare.Image,
    funcs: list,
    data_ranges: list[tuple[int, int]],
) -> list[CoverageGap]:
    """Unaccounted executable runs, sorted by address.

    ``funcs`` is any list of objects with ``addr`` and ``size`` attributes
    (``order.RefFunc``, ``order.OurFunc`` or a test double). ``data_ranges``
    are absolute VA intervals, normally from :func:`load_data_ranges`. Each
    uncovered run is split on padding bytes, so a gap never starts or ends in
    alignment fill. A run with no plausible instruction start is ``uncertain``;
    everything else is a plain ``gap``.
    """
    covered = _merge(
        [(int(func.addr), int(func.addr) + int(func.size)) for func in funcs]
        + [(int(start), int(end)) for start, end in data_ranges]
    )

    gaps: list[CoverageGap] = []
    for section in _exec_sections(image):
        start = image.image_base + section.va
        end = start + _span(section)
        local = _merge(
            [
                (max(covered_start, start), min(covered_end, end))
                for covered_start, covered_end in covered
                if covered_end > start and covered_start < end
            ]
        )
        for run_start, run_end in _uncovered((start, end), local):
            data = _read(image, section, run_start - start, run_end - run_start)
            for addr, chunk in _nonpadding(data, run_start):
                if _plausible(chunk, addr):
                    kind = "gap"
                    note = "uncovered executable bytes"
                else:
                    kind = "uncertain"
                    note = "no plausible instruction sequence"
                gaps.append(CoverageGap(addr, len(chunk), kind, note))

    gaps.sort(key=lambda gap: gap.addr)
    return gaps
