"""CLI and wiring for the permutation-tolerant function-body metric.

``funcover`` measures how many reference ``.text`` bytes are present in our
build regardless of function order. The package modules own one responsibility
each; this file is the only place that reads the repository: it resolves a
module, validates the our-side dump, computes body keys, pairs the functions,
closes the exact pairs over their targets, assembles the row and writes
``reports/funcover.*``.

A stale our-side dump is a hard error: :func:`funcmatch.inventory.load_inventory`
performs the sha256 check and its :class:`~funcmatch.errors.StaleDumpError`
propagates unchanged. ``run_module`` computes one row and its phase timings;
when given an ``out_dir`` it writes that single row there, while ``main`` omits
it and writes the reports only after every requested module has been computed,
so a failed run cannot leave a partial report behind.

``--match exact|shape`` selects which pairing source the per-module diagnostics
expand. It never reaches the pairing or the assembly, so it cannot change
``coverage``, ``coverage_lower`` or ``coverage_partial``.

The report phase also measures the strict lower bound (closure-kept pairs with
no unverifiable reference) and the partial-vs-score decomposition: the exact
set difference between the in-order pair bytes ``P`` and the same-offset score
bytes ``S``. Both are asserted before a row is written; a failed identity is a
run error, never a rounded cell.
"""

from __future__ import annotations

import argparse
import bisect
import csv
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import compare  # noqa: E402

from funcmatch import datasig, disasm, masks, preflight  # noqa: E402
from funcmatch.errors import DecodeError, SetupError  # noqa: E402
from funcmatch.inventory import (  # noqa: E402
    DEFAULT_OURS,
    load_inventory,
    resolve_target,
)

from funcover import closure as closure_module  # noqa: E402
from funcover import keys, pairing, report  # noqa: E402

__all__ = ["main", "run_module"]

#: The default report directory, relative to the working tree.
DEFAULT_OUT_DIR = Path("reports")


def _text_section(image: compare.Image) -> compare.Section:
    for section in image.sections:
        if section.name.casefold() == ".text":
            return section
    raise SetupError(f"{image.path}: no .text section")


def _text_size(image: compare.Image) -> int:
    """Ref/our ``.text`` VirtualSize used by ``coverage_full_text``."""
    section = _text_section(image)
    return section.vsize or section.raw_size


def _score_text_size(image: compare.Image) -> int:
    """The ``.text`` denominator ``compare.py`` scores: max(vsize, raw_size)."""
    section = _text_section(image)
    return max(section.vsize, section.raw_size)


def _text_score_terms(
    ref_image: compare.Image,
    our_image: compare.Image,
    rules: compare.Rules | None = None,
) -> tuple[int, int, int]:
    """The committed ``.text`` score's exact terms: matched, positional, size.

    ``matched`` is what ``compare._section_compare`` credits (the same
    function ``compare.py`` uses, so the block-alignment fallback is included);
    ``same`` is the number of bytes equal at the same section offset;
    ``size`` is ``max(len(ref .text), len(our .text))``. The score is
    ``100 * matched / size``. Zeroing rules touch the PE header, export
    directory, import-name hints and debug entries, never ``.text`` on the
    supported targets; passing ``rules`` still normalizes both images so the
    reproduction does not rely on that.
    """
    ref_section = _text_section(ref_image)
    our_section = _text_section(our_image)
    ref_data = ref_image.data
    our_data = our_image.data
    if rules is not None:
        ref_data = bytes(compare.normalize(ref_image, rules))
        our_data = bytes(compare.normalize(our_image, rules))
    left = ref_data[ref_section.raw_off:
                    ref_section.raw_off + ref_section.raw_size]
    right = our_data[our_section.raw_off:
                     our_section.raw_off + our_section.raw_size]
    matched, _gaps = compare._section_compare(left, right)
    same = sum(1 for x, y in zip(left, right) if x == y)
    return matched, same, max(len(left), len(right))


def _text_bounds(
    image: compare.Image, section: compare.Section
) -> tuple[int, int]:
    """Absolute ``[start, end)`` of a section in the loaded address space."""
    start = image.image_base + section.va
    return start, start + max(section.vsize, section.raw_size)


def _gap_ranges(
    funcs, image: compare.Image, section: compare.Section
) -> list[tuple[int, int]]:
    """``.text`` absolute ranges outside every procedure, in address order.

    ``section.va`` is an RVA while ``func.addr`` is an absolute VA, so the
    section bounds are rebased once here. Overlapping procedures are merged
    (their union, not their summed sizes), and both ends are clipped to the
    section.
    """
    start, end = _text_bounds(image, section)
    ranges = sorted(
        (max(func.addr, start), min(func.addr + func.size, end))
        for func in funcs
    )
    gaps: list[tuple[int, int]] = []
    cursor = start
    for range_start, stop in ranges:
        if stop <= range_start or stop <= cursor:
            continue
        if range_start > cursor:
            gaps.append((cursor, range_start))
        cursor = max(cursor, stop)
    if cursor < end:
        gaps.append((cursor, end))
    return gaps


def _unassigned_bytes(
    funcs, image: compare.Image, section: compare.Section
) -> int:
    """The union of ``.text`` bytes outside every procedure."""
    return sum(end - start for start, end in _gap_ranges(funcs, image, section))


def _padding_ranges(funcs, excluded: keys.Excluded) -> list[tuple[int, int]]:
    sizes = {func.addr: func.size for func in funcs}
    return [
        (addr, addr + sizes.get(addr, 0))
        for addr in excluded.padding_addrs
        if sizes.get(addr, 0) > 0
    ]


def _padding_matched_bytes(
    ref_image: compare.Image,
    our_image: compare.Image,
    funcs,
    excluded: keys.Excluded,
) -> int:
    """Ref non-code bytes byte-equal to ours at the same RVA.

    The ranges are the ``0xCC`` padding procedures and the ``.text`` bytes
    outside every procedure (``unassigned``). These are the bytes ``score``
    still sees positionally, so the count is the ``padding_score_share``
    column; they never enter the denominator or a coverage numerator.
    """
    ref_section = _text_section(ref_image)
    our_section = _text_section(our_image)
    ranges = _gap_ranges(funcs, ref_image, ref_section) + _padding_ranges(
        funcs, excluded
    )
    matched = 0
    ref_data = ref_image.data
    our_data = our_image.data
    # The ref raw extent, not its VirtualSize: the VirtualSize-to-raw tail is
    # part of the bytes score sees. The our side must stay inside its own raw
    # extent: compare.py never compares across sections, so a ref tail with no
    # our .text bytes is not a match.
    ref_raw_end = ref_section.raw_off + ref_section.raw_size
    our_raw_end = our_section.raw_off + our_section.raw_size
    for start, end in ranges:
        for va in range(start, end):
            rva = va - ref_image.image_base
            ref_offset = compare._rva_to_offset(ref_image, rva)
            our_offset = compare._rva_to_offset(our_image, rva)
            if ref_offset is None or our_offset is None:
                continue
            if ref_offset >= ref_raw_end or our_offset >= our_raw_end:
                continue
            if (
                ref_offset < len(ref_data)
                and our_offset < len(our_data)
                and ref_data[ref_offset] == our_data[our_offset]
            ):
                matched += 1
    return matched


def _indexed_refs(
    bodies: dict[int, bytes], relocs: dict[int, int]
) -> set[int]:
    """Jump-table starts named by an ``_is_indexed_table`` operand.

    A ``[reg*scale + disp32]`` operand's displacement is the table start; a
    relocation at that slot, when present, is the authoritative value.
    """
    starts: set[int] = set()
    for addr, body in bodies.items():
        if not body:
            continue
        try:
            insns = disasm.decode_body(body, addr)
        except DecodeError:
            continue
        for insn in insns:
            for operand in insn.operands:
                if operand.kind != "mem" or not operand.disp_size:
                    continue
                form = masks._memory_form(insn, operand)
                if not masks._is_indexed_table(form):
                    continue
                if operand.value is None:
                    continue
                location = insn.addr + operand.disp_offset
                starts.add(relocs.get(location, operand.value))
    return starts


def _text_scores(root: Path) -> dict[str, float]:
    """The committed ``.text`` score per module from ``reports/current.csv``."""
    path = Path(root) / "reports" / "current.csv"
    try:
        with path.open(encoding="utf-8", newline="") as handle:
            rows = list(csv.DictReader(handle))
    except OSError as exc:
        raise SetupError(f"cannot read {path}: {exc}") from exc
    scores: dict[str, float] = {}
    for row in rows:
        module = row.get("module")
        value = row.get("text_pct")
        if not module or value in (None, ""):
            continue
        try:
            scores[module] = float(value)
        except ValueError:
            continue
    return scores


def _text_score(root: Path, module: str) -> float:
    scores = _text_scores(root)
    for name, value in scores.items():
        if name.casefold() == module.casefold():
            return value
    raise SetupError(
        f"{module}: no .text score in {Path(root) / 'reports' / 'current.csv'}"
    )


def _level2_estimate(
    root: Path,
    module: str,
    ref_bodies: dict[int, bytes],
    our_bodies: dict[int, bytes],
) -> int:
    """The gate's DIFF block-LCS estimate, or 0 when its CSV is absent.

    The rows come from ``reports/functions/<module>.csv``; only ``DIFF`` rows
    with both addresses and both bodies contribute, and the per-body match is
    the same 16-byte block alignment ``compare.py`` uses for a section (the
    gate's estimate table in the design). A missing or unreadable file is not
    an error: the column is diagnostic and must not make the run depend on the
    gate's output.
    """
    path = Path(root) / "reports" / "functions" / f"{module}.csv"
    try:
        with path.open(encoding="utf-8", newline="") as handle:
            rows = list(csv.DictReader(handle))
    except (OSError, ValueError):
        return 0

    total = 0
    for row in rows:
        if row.get("status") != "DIFF":
            continue
        ref_text = row.get("ref_addr") or ""
        our_text = row.get("our_addr") or ""
        if not ref_text or not our_text:
            continue
        try:
            ref_addr = int(ref_text, 16)
            our_addr = int(our_text, 16)
        except ValueError:
            continue
        ref_body = ref_bodies.get(ref_addr)
        our_body = our_bodies.get(our_addr)
        if not ref_body or not our_body:
            continue
        total += compare._block_align(ref_body, our_body)[0]
    return total


def _keys_for_side(bodies: dict[int, bytes], relocs: dict[int, int]):
    """Exact, legacy and shape keys for one side, skipping missing bodies.

    Relocations are filtered to the body's address range with a bisect over
    the sorted locations, so each key sees only its own slots instead of
    scanning the whole image table (thousands of entries on ``net``).
    """
    exact: dict[int, str] = {}
    legacy: dict[int, str] = {}
    shapes: dict[int, str] = {}
    locations = sorted(relocs)
    for addr, body in bodies.items():
        if body is None:
            continue
        start = bisect.bisect_left(locations, addr)
        stop = bisect.bisect_left(locations, addr + len(body))
        local = locations[start:stop]
        exact[addr] = keys.exact_key(body, addr, local)
        legacy[addr] = keys.legacy_key(body, addr, local)
        shapes[addr] = keys.shape_key(body, addr)
    return exact, legacy, shapes


def run_module(
    module: str,
    *,
    root: Path = Path("."),
    ours: Path = DEFAULT_OURS,
    out_dir: Path | None = None,
) -> tuple[report.ModuleResult, dict[str, float]]:
    """Compute one module's row and its ``keys``/``pairing``/``closure``/
    ``order``/``report`` phase timings.

    ``out_dir``, when supplied, is where this one row's reports are written
    immediately; ``main`` omits it and writes every requested module together,
    so a failed multi-module run leaves no partial report. Every setup failure,
    including a stale our-side dump, propagates before anything is written.
    """
    root = Path(root)
    timings: dict[str, float] = {}

    target = resolve_target(
        module,
        ref_root=root / "ref",
        ours_root=Path(ours),
        ref_dump_root=root / "ref" / "rea" / "ida",
        our_dump_root=root / "ref" / "rea-ours" / "ida",
    )
    inventory = load_inventory(target)

    # Fail closed on build-root drift before the coverage work starts.
    preflight.check_images(inventory.ref_image, inventory.our_image, module)

    # -- keys -------------------------------------------------------------
    start = time.perf_counter()
    ref_relocs = masks.relocations(inventory.ref_image)
    our_relocs = masks.relocations(inventory.our_image)
    ref_keys, ref_legacy, ref_shapes = _keys_for_side(
        inventory.ref_body, ref_relocs
    )
    our_keys, our_legacy, our_shapes = _keys_for_side(
        inventory.our_body, our_relocs
    )
    indexed = _indexed_refs(inventory.ref_body, ref_relocs)
    excluded = keys.classify_non_code(
        inventory.ref_image, inventory.ref, inventory.ref_body, indexed
    )
    timings["keys"] = time.perf_counter() - start

    # -- pairing ----------------------------------------------------------
    start = time.perf_counter()
    pairs = pairing.pair_functions(
        inventory.ref,
        inventory.our,
        ref_keys,
        our_keys,
        ref_shapes,
        our_shapes,
        inventory.ref_body,
        inventory.our_body,
    )
    exact_pairs = [pair for pair in pairs if pair.level == "exact"]
    timings["pairing"] = time.perf_counter() - start

    # -- closure ----------------------------------------------------------
    start = time.perf_counter()
    ref_imports = masks.imports(inventory.ref_image)
    our_imports = masks.imports(inventory.our_image)
    ref_globals = datasig.load_globals(target.ref_dump)
    our_globals = datasig.load_globals(target.our_dump)
    closed = closure_module.close_pairs(
        exact_pairs,
        inventory.ref,
        inventory.our,
        inventory.ref_image,
        inventory.our_image,
        inventory.ref_body,
        inventory.our_body,
        ref_relocs,
        our_relocs,
        ref_imports,
        our_imports,
        ref_globals,
        our_globals,
        ref_keys,
        our_keys,
    )
    timings["closure"] = time.perf_counter() - start

    # -- order ------------------------------------------------------------
    # Compute the byte-weighted key LCS once, over the same pair set the row
    # uses, and hand it to assemble so the report phase does not repeat it.
    start = time.perf_counter()
    code_pairs = report.code_pairs(pairs, excluded)
    in_order = report.pairs_in_order(code_pairs)
    timings["order"] = time.perf_counter() - start

    # -- report -----------------------------------------------------------
    start = time.perf_counter()
    # The recovered 2019 images carry a base override; a 2007 target does not.
    is_2019 = target.base_override is not None
    uncertain = report.mask_uncertain(module, ref_relocs, is_2019)
    matched_internal = pairing.internal_branch_only_pairs(
        pairs, ref_legacy, our_legacy
    )
    padding_matched = _padding_matched_bytes(
        inventory.ref_image, inventory.our_image, inventory.ref, excluded
    )
    unassigned = _unassigned_bytes(
        inventory.ref, inventory.ref_image, _text_section(inventory.ref_image)
    )
    estimate = _level2_estimate(
        root, module, inventory.ref_body, inventory.our_body
    )
    score_matched, score_same, score_size = _text_score_terms(
        inventory.ref_image,
        inventory.our_image,
        compare.Rules.load(root / "tools" / "recon" / "rules.json"),
    )
    decomposition = report.score_split(
        code_pairs,
        in_order,
        inventory.ref_image,
        inventory.our_image,
        inventory.ref,
        excluded,
        inventory.ref_body,
        inventory.our_body,
        section_matched_bytes=score_matched,
        section_same_offset_bytes=score_same,
        section_bytes=score_size,
    )
    result = report.assemble(
        module,
        _text_size(inventory.ref_image),
        _text_size(inventory.our_image),
        _text_score(root, module),
        pairs,
        closed,
        excluded,
        inventory.ref,
        matched_internal,
        uncertain,
        padding_matched,
        in_order=in_order,
        ref_classes=ref_keys,
        our_classes=our_keys,
        our_funcs=inventory.our,
        score_text_bytes=_score_text_size(inventory.ref_image),
        unassigned=unassigned,
        level2_estimate_bytes=estimate,
        score_decomposition=decomposition,
    )
    timings["report"] = time.perf_counter() - start
    if out_dir is not None:
        report.write_reports([result], Path(out_dir), timings={module: timings})
    return result, timings


def _parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog="funcover_cli.py",
        description=(
            "Permutation-tolerant function-body coverage (diagnostic only)."
        ),
    )
    parser.add_argument(
        "--module",
        action="append",
        default=[],
        help="module to measure; repeatable",
    )
    parser.add_argument(
        "--all",
        action="store_true",
        help="measure every discovered module",
    )
    parser.add_argument(
        "--match",
        choices=("exact", "shape"),
        default="exact",
        help=(
            "which pairing source the per-module diagnostics expand; never "
            "changes a coverage cell"
        ),
    )
    parser.add_argument(
        "--timing-only",
        action="store_true",
        help="compute and print the phase timings without writing reports",
    )
    parser.add_argument(
        "--ours",
        type=Path,
        default=DEFAULT_OURS,
        help=f"our build root (default: {DEFAULT_OURS})",
    )
    parser.add_argument(
        "--out-dir",
        type=Path,
        default=DEFAULT_OUT_DIR,
        help=f"report directory (default: {DEFAULT_OUT_DIR})",
    )
    return parser


def _all_module_names(ours: Path) -> list[str]:
    from funcmatch.cli import all_targets  # lazy: --all only

    return [target.name for target in all_targets(ours_root=Path(ours))]


def main(argv: list[str] | None = None) -> int:
    """Run the metric; returns the process exit code."""
    parser = _parser()
    args = parser.parse_args(argv)

    if not args.module and not args.all:
        parser.error("either --module or --all is required")
    if args.module and args.all:
        parser.error("--module and --all are mutually exclusive")

    modules = (
        list(args.module)
        if args.module
        else _all_module_names(Path(args.ours))
    )

    results: list[report.ModuleResult] = []
    timings: dict[str, dict[str, float]] = {}
    try:
        for module in modules:
            result, phases = run_module(module, ours=Path(args.ours))
            results.append(result)
            timings[module] = phases
    except SetupError as exc:
        print(str(exc), file=sys.stderr)
        return 2

    if args.timing_only:
        # No coverage row: the phase table is the whole timing-only output.
        print(report.render_timings(timings))
        return 0

    print(report.render_table(results))
    if timings:
        print()
        print(report.render_timings(timings))

    csv_path, md_path = report.write_reports(
        results, Path(args.out_dir), timings=timings, match=args.match
    )
    print()
    print(f"wrote {csv_path}")
    print(f"wrote {md_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
