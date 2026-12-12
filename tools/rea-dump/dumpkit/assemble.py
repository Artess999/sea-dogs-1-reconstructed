"""Assemble a raw analyser dump into the published contract tree.

:func:`assemble_module` is the single writer that turns either provider's
``raw/`` directory (``meta.json`` + ``functions.jsonl``, see
:mod:`dumpkit.raw`) into the consumer-facing module tree under
``ref/rea/<provider>/<Module>/``. Because both the IDA and Ghidra analysers
emit the same raw format, the published tree is identical by construction.

The tree written, in order:

* ``procedures.json`` — body functions sorted by address
  (``{"addr", "size", "name"}``).
* ``asm/<ADDR>.asm`` — one listing per function (uppercase hex filename).
* ``pseudocode/functions/<ADDR>.c`` — one decompilation per function, or
  ``<ADDR>.c.error.txt`` when the decompiler failed.
* ``pseudocode/index.json`` — the single pseudocode index with
  ``selected/requested/written/failed`` counts.
* ``coverage.json`` — executable-section gap classification before and after
  recognition (see :mod:`dumpkit.coverage`).
* ``overview.json`` — ``image_base``, sections, entry, ``sha256``.
* ``survey.json`` — analyser identity, counts, ``externals``, ``thunks``,
  warnings.
* ``manifest.json`` — module identity, tool/analyser versions, counts,
  warnings and artifact paths.

Coverage uses every function body for the ``after`` intervals; ``before`` is
the same set minus functions whose start appears in ``meta["recognized"]``.
The binary bytes for gap classification come from ``meta["binary_path"]`` when
present, otherwise ``raw_dir.parent / meta["binary"]``; when neither is
readable every gap is classified ``unexplained`` (never ``padding``), so a
missing image fails the completeness gate instead of passing it silently.

``strict_pseudo=True`` raises :class:`RuntimeError` naming the failed
addresses *after* the tree is written, so the caller still has a complete
dump to inspect.
"""

from __future__ import annotations

import datetime as _dt
import shutil
from pathlib import Path
from typing import Callable

from .contract import (
    asm_filename,
    asm_text,
    hex_addr,
    lines_document,
    procedures_document,
    pseudo_filename,
    pseudo_text,
    write_json,
    xrefs_document,
)
from .coverage import (
    body_intervals,
    classify_gaps,
    coverage_document,
    executable_ranges,
    find_gaps,
)
from .raw import RawFunction, read_raw
from .vtables import globals_document


def _binary_image(
    meta: dict, raw_dir: Path
) -> tuple[bytes | None, Callable[[int], int | None] | None]:
    """Read the binary and return ``(bytes, va -> file offset)``.

    ``VA - image_base`` is only a file offset when ``PointerToRawData`` equals
    ``VirtualAddress``. Debug builds often have ``.text`` at RVA ``0x1000`` and
    raw ``0x200``, so the mapping must come from the PE section table.
    """
    path_value = meta.get("binary_path")
    path = Path(path_value) if path_value else raw_dir.parent / meta["binary"]
    try:
        data = path.read_bytes()
    except OSError:
        return None, None

    try:
        import pefile

        pe = pefile.PE(str(path), fast_load=True)
        base = meta.get("image_base", pe.OPTIONAL_HEADER.ImageBase)
        sections = [
            (
                base + section.VirtualAddress,
                base + section.VirtualAddress
                + max(section.Misc_VirtualSize, section.SizeOfRawData),
                section.PointerToRawData,
            )
            for section in pe.sections
        ]
        pe.close()

        def offset_of(va: int) -> int | None:
            for start, end, raw in sections:
                if start <= va < end:
                    offset = raw + (va - start)
                    return offset if 0 <= offset < len(data) else None
            return None

        return data, offset_of
    except Exception:  # noqa: BLE001 - fall back to the identity mapping
        return data, lambda va: va - meta["image_base"]


def _unexplained_gaps(gaps: list[tuple[int, int]]) -> list[dict]:
    """Classify every gap as ``unexplained`` when no image bytes are readable."""
    return [
        {"start": hex_addr(start), "end": hex_addr(end), "status": "unexplained"}
        for start, end in gaps
    ]


def enrich_gaps(
    entries: list[dict],
    data: bytes,
    image_base: int,
    intervals: list[tuple[int, int]],
    offset_of: Callable[[int], int | None] | None = None,
) -> list[dict]:
    """Add the raw bytes and nearest function boundaries to gap entries."""
    ordered = sorted(intervals)
    enriched: list[dict] = []
    for entry in entries:
        start = int(entry["start"], 16)
        end = int(entry["end"], 16)
        offset = offset_of(start) if offset_of else start - image_base
        raw = (
            data[offset:offset + 32]
            if offset is not None and 0 <= offset < len(data)
            else b""
        )
        before = max(
            (
                interval_start
                for interval_start, interval_end in ordered
                if interval_end <= start
            ),
            default=None,
        )
        after = min(
            (interval_start for interval_start, _ in ordered if interval_start >= end),
            default=None,
        )
        enriched.append(
            {
                **entry,
                "bytes": raw[:32].hex(),
                "nearest_before": hex_addr(before) if before is not None else None,
                "nearest_after": hex_addr(after) if after is not None else None,
            }
        )
    return enriched


def _executable_functions(
    meta: dict, fns: list[RawFunction]
) -> tuple[list[RawFunction], list[int], list[tuple[int, int, int]]]:
    """Split bodies by the provider's executable sections.

    The consumer contract is "body functions of the code section". A memory
    image that keeps the StarForce loader in ``.start`` or code-like data in
    ``.brick``/``.rsrc`` can make an analyser report bodies there; those are
    not game code and must not enter the inventory. When the metadata carries
    no section list the filter is a no-op (synthetic tests and old raws).

    Returns ``(kept, dropped_starts, overruns)`` where *overruns* holds
    ``(start, bytes_past_end, section_end)`` for kept bodies that extend past
    the end of their executable section. Such bodies are kept rather than
    truncated; the caller records the overrun in the manifest.
    """
    ranges = sorted(
        (section["start"], section["end"])
        for section in meta.get("sections") or []
        if section.get("exec")
    )
    if not ranges:
        return list(fns), [], []

    kept: list[RawFunction] = []
    dropped: list[int] = []
    overruns: list[tuple[int, int, int]] = []
    for fn in fns:
        containing = next(
            ((start, end) for start, end in ranges if start <= fn.addr < end),
            None,
        )
        if containing is None:
            dropped.append(fn.addr)
            continue
        kept.append(fn)
        section_end = containing[1]
        body_end = fn.addr + fn.size
        if body_end > section_end:
            overruns.append((fn.addr, body_end - section_end, section_end))
    return kept, dropped, overruns


def _pseudo_failed(fn: RawFunction) -> bool:
    """A function whose decompiler produced no pseudocode is a failure."""
    return fn.pseudocode is None


def _write_text(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="utf-8", newline="\n") as handle:
        handle.write(text)


def assemble_module(
    raw_dir: Path,
    out_dir: Path,
    *,
    tool_version: str,
    strict_pseudo: bool = False,
    module: str | None = None,
) -> dict:
    """Write the contract tree for one module and return the manifest dict."""
    raw_dir = Path(raw_dir)
    out_dir = Path(out_dir)
    meta, fns = read_raw(raw_dir)
    fns, dropped_bodies, overruns = _executable_functions(meta, fns)

    provider = meta["provider"]
    analyser = meta["analyser"]
    analyser_name = analyser["name"]

    # Always write a fresh tree: the orchestrator re-assembles the same
    # workspace after a ``--also`` retry, and stale artifacts from the first
    # assembly must not survive.
    shutil.rmtree(out_dir, ignore_errors=True)
    out_dir.mkdir(parents=True, exist_ok=True)

    # procedures.json and lines.json
    write_json(out_dir / "procedures.json", procedures_document(fns))
    write_json(
        out_dir / "lines.json",
        lines_document(
            fns,
            binary=meta["binary"],
            sha256=meta["sha256"],
            provider=provider,
        ),
    )
    write_json(
        out_dir / "xrefs.json",
        xrefs_document(
            fns,
            binary=meta["binary"],
            sha256=meta["sha256"],
            provider=provider,
        ),
    )
    write_json(
        out_dir / "vtables.json",
        {
            "version": 1,
            "binary": meta["binary"],
            "sha256": meta["sha256"],
            "provider": provider,
            "vtables": list(meta.get("vtables") or []),
        },
    )
    write_json(out_dir / "globals.json", globals_document(meta))

    # asm/<ADDR>.asm
    asm_dir = out_dir / "asm"
    asm_dir.mkdir(parents=True, exist_ok=True)
    for fn in fns:
        _write_text(
            asm_dir / asm_filename(fn.addr),
            asm_text(fn, provider, analyser_name),
        )

    # pseudocode/functions/<ADDR>.c (or <ADDR>.c.error.txt)
    functions_dir = out_dir / "pseudocode" / "functions"
    functions_dir.mkdir(parents=True, exist_ok=True)
    for fn in fns:
        if _pseudo_failed(fn):
            _write_text(
                functions_dir / (pseudo_filename(fn.addr) + ".error.txt"),
                fn.error or "",
            )
        else:
            _write_text(
                functions_dir / pseudo_filename(fn.addr),
                pseudo_text(fn, provider, analyser_name),
            )

    # pseudocode/index.json
    functions_index = []
    for fn in sorted(fns, key=lambda item: item.addr):
        entry = {
            "address": hex_addr(fn.addr),
            "name": fn.name,
            "size": fn.size,
        }
        if _pseudo_failed(fn):
            entry["status"] = "failed"
            entry["file"] = f"functions/{pseudo_filename(fn.addr)}.error.txt"
        else:
            entry["status"] = "written"
            entry["file"] = f"functions/{pseudo_filename(fn.addr)}"
        functions_index.append(entry)

    written = sum(1 for fn in fns if not _pseudo_failed(fn))
    failed = len(fns) - written
    write_json(
        out_dir / "pseudocode" / "index.json",
        {
            "version": 1,
            "provider": {"id": provider, "name": analyser_name},
            "binary": meta["binary"],
            "sha256": meta["sha256"],
            "functions": functions_index,
            "counts": {
                "selected": len(fns),
                "requested": len(fns),
                "written": written,
                "failed": failed,
            },
        },
    )

    # coverage.json
    ranges = executable_ranges(meta)
    after_intervals = body_intervals(fns)
    recognized = meta.get("recognized", [])
    recognized_starts = {int(entry["address"], 16) for entry in recognized}
    before_intervals = [
        interval for interval in after_intervals
        if interval[0] not in recognized_starts
    ]

    data, offset_of = _binary_image(meta, raw_dir)
    image_base = meta["image_base"]
    data_ranges = meta.get("data_ranges")
    before_gaps = find_gaps(ranges, before_intervals)
    after_gaps = find_gaps(ranges, after_intervals)
    if data is None:
        before_classified = _unexplained_gaps(before_gaps)
        after_classified = _unexplained_gaps(after_gaps)
    else:
        before_classified = classify_gaps(
            data, image_base, before_gaps, data_ranges, offset_of
        )
        after_classified = classify_gaps(
            data, image_base, after_gaps, data_ranges, offset_of
        )
    image = data if data is not None else b""
    before_classified = enrich_gaps(
        before_classified, image, image_base, after_intervals, offset_of
    )
    after_classified = enrich_gaps(
        after_classified, image, image_base, after_intervals, offset_of
    )
    coverage = coverage_document(
        meta, before_classified, after_classified, recognized
    )
    write_json(out_dir / "coverage.json", coverage)

    gaps_remaining = coverage["after"]["gap_count"]
    gaps_unexplained = len(coverage["after"]["unexplained"])

    # overview.json
    write_json(
        out_dir / "overview.json",
        {
            "binary": meta["binary"],
            "sha256": meta["sha256"],
            "provider": provider,
            "image_base": image_base,
            "entry": meta.get("entry"),
            "sections": meta.get("sections", []),
        },
    )

    # survey.json
    externals = meta.get("externals", [])
    thunks = meta.get("thunks", [])
    write_json(
        out_dir / "survey.json",
        {
            "binary": meta["binary"],
            "sha256": meta["sha256"],
            "provider": provider,
            "analyser": analyser,
            "counts": {
                "procedures": len(fns),
                "externals": len(externals),
                "thunks": len(thunks),
            },
            "externals": [hex_addr(address) for address in externals],
            "thunks": [hex_addr(address) for address in thunks],
            "warnings": meta.get("warnings", []),
        },
    )

    # manifest.json
    counts = {
        "procedures": len(fns),
        "asm_files": len(fns),
        "asm_errors": 0,
        "pseudocode_files": written,
        "pseudocode_failed": failed,
        "bodies_dropped": len(dropped_bodies),
        "bodies_overrun": len(overruns),
        "gaps_remaining": gaps_remaining,
        "gaps_unexplained": gaps_unexplained,
    }
    warnings: list[str] = []
    if dropped_bodies:
        first = ", ".join(hex_addr(addr) for addr in dropped_bodies[:5])
        if len(dropped_bodies) > 5:
            first += ", ..."
        plural = "body" if len(dropped_bodies) == 1 else "bodies"
        warnings.append(
            f"{len(dropped_bodies)} {plural} outside executable sections "
            f"dropped (first: {first})"
        )
    for addr, overrun, section_end in overruns:
        warnings.append(
            f"body {hex_addr(addr)} extends {hex_addr(overrun)} byte(s) past "
            f"executable section end {hex_addr(section_end)}"
        )
    if data is None:
        warnings.append("binary image not found; gaps classified as unexplained")
    if failed:
        warnings.append(f"pseudocode incomplete: {failed} failed")
    if gaps_unexplained:
        warnings.append(
            f"{gaps_unexplained} unexplained gap(s) in executable sections "
            "(see coverage.json)"
        )

    manifest = {
        "module": module or out_dir.name,
        "binary": meta["binary"],
        "sha256": meta["sha256"],
        "generated_at": _dt.datetime.now(_dt.timezone.utc)
        .replace(microsecond=0)
        .isoformat(),
        "tool_version": tool_version,
        "provider": {"id": provider},
        "analyser": analyser,
        "counts": counts,
        "warnings": warnings,
        "artifacts": {
            "overview": "overview.json",
            "survey": "survey.json",
            "procedures": "procedures.json",
            "lines": "lines.json",
            "xrefs": "xrefs.json",
            "vtables": "vtables.json",
            "globals": "globals.json",
            "assembly": "asm/",
            "pseudocode": "pseudocode/",
            "coverage": "coverage.json",
        },
    }
    write_json(out_dir / "manifest.json", manifest)

    if strict_pseudo and failed:
        failed_addrs = sorted(fn.addr for fn in fns if _pseudo_failed(fn))
        raise RuntimeError(
            "pseudocode failed for: " + ", ".join(hex_addr(a) for a in failed_addrs)
        )

    return manifest
