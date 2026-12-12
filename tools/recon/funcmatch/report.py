"""CSV and Markdown reports for the function-level acceptance gate.

The reports are deterministic: CSV rows are ordered by ref address, the
module report has fixed sections, and the summary preserves the caller's
module order. ``closed`` is supplied by the orchestration and is never
recomputed here; only the caller has the accepted-extras and coverage
evidence that decision needs.
"""

from __future__ import annotations

import csv
import io
from dataclasses import dataclass
from pathlib import Path

from .coverage import CoverageGap
from . import derived, matched
from .derived import DERIVED_STATUSES
from .inventory import PATCH2019_MODULES, is_patch2019_witness

__all__ = [
    "FunctionRow",
    "ModuleResult",
    "read_module",
    "write_module_csv",
    "write_module_md",
    "write_summary",
]

STATUSES = ("EXACT", "SEMANTIC", "DIFF", "AMBIGUOUS")

#: Derived statuses the summary prints on their own column, not in the cell.
#: ``EXACT-SEH`` is the SEH scope-table proof and deserves to sit next to
#: ``EXACT``; the rest stay in the ``derived`` cell.
SUMMARY_SEH_COLUMN = "EXACT-SEH"
SUMMARY_DERIVED = tuple(
    status for status in DERIVED_STATUSES if status != SUMMARY_SEH_COLUMN
)

#: Only an explicit ``patch2019`` run of a 2019 target is a diagnostic witness;
#: every other module keeps its normal (2007) ``ref`` under either set.
PATCH2019_NOTE = (
    "The 2019 targets (`ENGINE`, `LOCATION`, `XINTERFACE`, `SOUNDSERVICE`) "
    "were measured against the 2019 fan-patch (`patch2019`), not the "
    "recovered originals; every other module keeps its normal 2007 `ref`. "
    "This is diagnostic only; acceptance uses the recovered images in "
    "`ref/dmc-original/` and their dumps in `ref/rea-dmc/` (see "
    "`docs/superpowers/plans/2026-11-07-dmc-original-reference.md`)."
)

#: Emitted when the run measured the four 2019 targets against the accepted
#: recovered originals. Derived from the results, never from a caller flag.
RECOVERED_NOTE = (
    "The 2019 targets (`ENGINE`, `LOCATION`, `XINTERFACE`, `SOUNDSERVICE`) "
    "were measured against the recovered originals (`ref/dmc-original`; dumps "
    "in `ref/rea-dmc`); every other module keeps its normal 2007 `ref`. The "
    "2019 fan-patch baseline is preserved in `reports/functions-patch2019.md` "
    "as a diagnostic witness. Uncertain masks and coverage gaps are counted "
    "in the table and listed per module in `reports/functions/<Module>.md`."
)

#: One header line per module report, so a module file states its reference.
RECOVERED_REFERENCE_LINE = (
    "> Reference set: recovered (`ref/dmc-original`, dumps in `ref/rea-dmc`)."
)
PATCH2019_REFERENCE_LINE = (
    "> Reference set: patch2019 (diagnostic witness only; not acceptance)."
)

#: Emitted when a recovered 2019 run used the fan-patch as operand evidence.
#: The sha names the exact patch, so a witness-assisted `EXACT` is auditable
#: and can never be mistaken for a recovered-only one.
WITNESS_REFERENCE_LINE = (
    "> Witness: 2019 fan-patch {sha} - evidence only, not the reference."
)

CSV_COLUMNS = (
    "ref_addr",
    "ref_name",
    "ref_size",
    "our_addr",
    "our_name",
    "our_size",
    "status",
    "pair_by",
    "pair_score",
    "first_diff_ref",
    "first_diff_off",
    "first_diff_our",
    "first_diff_kind",
    "masks",
    "witness",
    "uncertain",
    "note",
    "derived",
    "derived_note",
)


@dataclass(frozen=True)
class FunctionRow:
    """One ref function's report row.

    ``our_addr`` is ``None`` when the ref function has no pair (an
    ``AMBIGUOUS`` row). ``first_diff_off`` is function-relative;
    ``first_diff_ref``/``first_diff_our`` are the absolute addresses of that
    offset. ``uncertain`` holds the ref offsets of uncertain masks.
    """

    ref_addr: int
    ref_name: str
    ref_size: int
    our_addr: int | None
    our_name: str
    our_size: int | None
    status: str
    pair_by: str
    pair_score: int
    first_diff_ref: int | None
    first_diff_off: int | None
    first_diff_our: int | None
    first_diff_kind: str
    masks: int
    uncertain: tuple[int, ...]
    note: str
    #: Machine-readable witness-mask count (``""``, ``"iat:1"``, ``"data:3"``).
    witness: str = ""
    #: One human-readable line per witness mask, for the module report.
    witness_evidence: tuple[str, ...] = ()
    #: Report-level derived status (``accepted-order``, ``blocked-by-callee``,
    #: ``UNVERIFIED-SEH`` or ``EXACT-SEH``).  Never a gate verdict and never
    #: added to the EXACT total.
    derived: str = ""
    derived_note: str = ""


@dataclass(frozen=True)
class ModuleResult:
    """Everything the reports need for one module.

    ``closed`` is the caller's verdict and is printed unchanged. An
    ``UNAVAILABLE`` module carries the setup failure in ``unavailable`` and
    is normally otherwise empty. ``ref_set`` records which reference was
    requested; it is a diagnostic witness only for the four 2019 targets.
    """

    module: str
    rows: tuple[FunctionRow, ...]
    extras: tuple[int, ...]
    coverage_gaps: tuple[CoverageGap, ...]
    ref_count: int
    closed: bool
    unavailable: str = ""
    reloc_coverage: str = "full"
    ref_set: str = "recovered"
    #: The 2019 fan-patch sha when the run used it as operand evidence; empty
    #: for a recovered-only or patch2019 run.
    witness_patch: str = ""
    #: Counts the module CSV has no column for.  A result rebuilt from a
    #: committed report (`read_module`) knows the numbers, not the addresses,
    #: so it sets these and leaves ``extras``/``coverage_gaps`` empty.
    extra_count: int | None = None
    gap_count: int | None = None
    #: ``(EXACT-self-confirmed, EXACT-circular)`` for the one-line proof
    #: summary.  ``None`` when the caller has no mask detail (a report rebuilt
    #: from a CSV), so the line is omitted rather than printed with zeros.
    proof_counts: tuple[int, int] | None = None


def _address(value: int | None) -> str:
    """Absolute address as ``0x%08X``; empty for an unpaired side."""
    return "" if value is None else f"0x{value:08X}"


def _offset(value: int | None) -> str:
    """Function-relative offset as unpadded hex; empty when absent."""
    return "" if value is None else f"0x{value:X}"


def _optional_number(value: int | None) -> str:
    return "" if value is None else str(value)


def _csv_row(row: FunctionRow) -> list[str]:
    return [
        _address(row.ref_addr),
        row.ref_name,
        str(row.ref_size),
        _address(row.our_addr),
        row.our_name,
        _optional_number(row.our_size),
        row.status,
        row.pair_by,
        str(row.pair_score),
        _address(row.first_diff_ref),
        _offset(row.first_diff_off),
        _address(row.first_diff_our),
        row.first_diff_kind,
        str(row.masks),
        row.witness,
        ";".join(f"0x{offset:X}" for offset in row.uncertain),
        row.note,
        row.derived,
        row.derived_note,
    ]


def write_module_csv(result: ModuleResult, out_dir: Path) -> Path:
    """Write ``<out_dir>/<Module>.csv``, rows sorted by ref address."""
    out_dir = Path(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    path = out_dir / f"{result.module}.csv"

    buffer = io.StringIO()
    writer = csv.writer(buffer, lineterminator="\n")
    writer.writerow(CSV_COLUMNS)
    for row in sorted(result.rows, key=lambda item: item.ref_addr):
        writer.writerow(_csv_row(row))

    path.write_text(buffer.getvalue(), encoding="utf-8", newline="")
    return path


def _cell(value: object) -> str:
    """One Markdown table cell; pipes are escaped and newlines flattened."""
    text = " ".join(str(value).splitlines())
    return text.replace("|", "\\|")


def _status_counts(rows: tuple[FunctionRow, ...]) -> dict[str, int]:
    counts = {status: 0 for status in STATUSES}
    for row in rows:
        counts[row.status] = counts.get(row.status, 0) + 1
    return counts


def _uncertain_count(rows: tuple[FunctionRow, ...]) -> int:
    """Total uncertain mask offsets, not just the functions that have one."""
    return sum(len(row.uncertain) for row in rows)


def _paired_count(rows: tuple[FunctionRow, ...]) -> int:
    return sum(1 for row in rows if row.our_addr is not None)


def _extras_count(result: ModuleResult) -> int:
    return (
        len(result.extras)
        if result.extra_count is None
        else result.extra_count
    )


def _gaps_count(result: ModuleResult) -> int:
    return (
        len(result.coverage_gaps)
        if result.gap_count is None
        else result.gap_count
    )


def _derived_counts(rows: tuple[FunctionRow, ...]) -> dict[str, int]:
    """Counts of the report-level derived statuses, kept out of EXACT."""
    counts = {status: 0 for status in DERIVED_STATUSES}
    for row in rows:
        if row.derived:
            counts[row.derived] = counts.get(row.derived, 0) + 1
    return counts


def _summary_derived(counts: dict[str, int]) -> str:
    """One compact cell: ``14 accepted-order; 4 blocked-by-callee; ...``.

    ``EXACT-SEH`` is not here: the summary prints it in its own column next to
    ``EXACT``, so the same proof is never counted twice in one row.
    """
    parts = [
        f"{counts[status]} {status}"
        for status in SUMMARY_DERIVED
        if counts.get(status)
    ]
    return "; ".join(parts) if parts else "-"


def _exact_seh_count(rows: tuple[FunctionRow, ...]) -> int:
    """Rows whose SEH scope-table proof passed (its own summary column)."""
    return sum(1 for row in rows if row.derived == SUMMARY_SEH_COLUMN)


def _witness_class_counts(rows: tuple[FunctionRow, ...]) -> dict[str, int]:
    """Witness mask counts by evidence class (``iat``, ``data-sig``, ...).

    The row's ``witness`` field is the machine-readable summary
    (``iat:1;data-window:2``); this aggregates it so the module report shows
    window-proven evidence separately from full-extent evidence.
    """
    counts: dict[str, int] = {}
    for row in rows:
        for part in row.witness.split(";"):
            label, separator, value = part.partition(":")
            if not separator or not value:
                continue
            try:
                counts[label] = counts.get(label, 0) + int(value)
            except ValueError:
                continue
    return counts


def _first_divergence(row: FunctionRow) -> str:
    """Describe the first divergence, even when there is no byte address.

    Boundary and unpaired rows carry their reason in ``first_diff_kind`` and
    ``note`` without a byte offset. Returning only ``-`` would hide why an
    often-large non-EXACT function failed.
    """
    if row.first_diff_ref is not None:
        detail = f"0x{row.first_diff_ref:08X}"
        if row.first_diff_off is not None:
            detail += f" (off 0x{row.first_diff_off:X})"
        if row.first_diff_kind:
            detail += f" {row.first_diff_kind}"
        if row.note:
            detail += f": {row.note}"
        return detail

    if row.first_diff_kind and row.note:
        return f"{row.first_diff_kind}: {row.note}"
    if row.first_diff_kind or row.note:
        reason = row.first_diff_kind or row.note
        if row.our_addr is None:
            return f"unpaired: {reason}"
        return reason
    return "unpaired" if row.our_addr is None else "-"


def _is_2019_target(module: str) -> bool:
    return module.casefold() in PATCH2019_MODULES


def _reference_set_line(result: ModuleResult) -> str | None:
    """The reference-set header line for a 2019 target, else ``None``.

    Only the four 2019 targets have a distinct reference set; every other
    module keeps its normal 2007 ``ref`` under either set, so its header is
    unchanged.
    """
    if not _is_2019_target(result.module):
        return None
    if is_patch2019_witness(result.module, result.ref_set):
        return PATCH2019_REFERENCE_LINE
    if result.ref_set == "recovered":
        return RECOVERED_REFERENCE_LINE
    return None


def _module_md(result: ModuleResult) -> str:
    lines = [f"# Module {_cell(result.module)}", ""]
    reference_line = _reference_set_line(result)
    if reference_line is not None:
        lines.extend([reference_line, ""])
    if result.witness_patch:
        lines.extend(
            [
                WITNESS_REFERENCE_LINE.format(sha=result.witness_patch),
                "",
            ]
        )
    if is_patch2019_witness(result.module, result.ref_set):
        lines.extend([f"> **Diagnostic (patch2019):** {PATCH2019_NOTE}", ""])

    if result.unavailable:
        lines.extend([f"**UNAVAILABLE:** {_cell(result.unavailable)}", ""])
        return "\n".join(lines)

    counts = _status_counts(result.rows)
    paired = _paired_count(result.rows)
    uncertain = _uncertain_count(result.rows)
    lines.extend(
        [
            "| metric | value |",
            "| --- | --- |",
            f"| ref functions | {result.ref_count} |",
            f"| paired | {paired}/{result.ref_count} |",
        ]
    )
    for status in STATUSES:
        lines.append(f"| {status} | {counts[status]} |")
    derived_counts = _derived_counts(result.rows)
    for status in DERIVED_STATUSES:
        lines.append(f"| derived {status} | {derived_counts[status]} |")
    if result.proof_counts is not None:
        self_confirmed, circular = result.proof_counts
        lines.append(
            "| proof summary | `{}` |".format(
                matched.summary_line(
                    counts["EXACT"],
                    matched=derived_counts[derived.EXACT_MATCHED],
                    self_confirmed=self_confirmed,
                    circular=circular,
                )
            )
        )
    if result.witness_patch:
        witness_exact = sum(
            1
            for row in result.rows
            if row.status == "EXACT" and row.witness
        )
        lines.append(f"| witness-assisted EXACT | {witness_exact} |")
        classes = _witness_class_counts(result.rows)
        if classes:
            detail = ", ".join(
                f"{label} {count}" for label, count in sorted(classes.items())
            )
            lines.append(f"| witness masks by class | {detail} |")
    lines.extend(
        [
            f"| uncertain masks | {uncertain} |",
            f"| coverage gaps | {_gaps_count(result)} |",
            f"| extras | {_extras_count(result)} |",
            f"| relocation coverage | {_cell(result.reloc_coverage)} |",
            f"| closed | {'yes' if result.closed else 'no'} |",
            "",
            "> Derived statuses are report-level evidence, separate from the "
            "gate verdicts.  `accepted-order` and `blocked-by-callee` are "
            "proofs over the pair map; `EXACT-SEH` is the SEH scope-table "
            "proof.  None of them is added to the EXACT count.",
            "",
            "## Derived statuses",
            "",
        ]
    )

    derived_rows = [
        row
        for row in sorted(result.rows, key=lambda item: item.ref_addr)
        if row.derived
    ]
    if derived_rows:
        lines.extend(
            [
                "| ref_addr | function | derived | note |",
                "| --- | --- | --- | --- |",
            ]
        )
        for row in derived_rows:
            lines.append(
                "| 0x{addr:08X} | {name} | {derived} | {note} |".format(
                    addr=row.ref_addr,
                    name=_cell(row.ref_name),
                    derived=_cell(row.derived),
                    note=_cell(row.derived_note),
                )
            )
    else:
        lines.append("None.")
    lines.extend(
        [
            "",
            "## Uncertain masks",
            "",
        ]
    )

    uncertain_rows = [
        row
        for row in sorted(result.rows, key=lambda item: item.ref_addr)
        if row.uncertain
    ]
    if uncertain_rows:
        for row in uncertain_rows:
            offsets = ", ".join(f"0x{offset:X}" for offset in row.uncertain)
            lines.append(
                f"- {row.ref_name} (0x{row.ref_addr:08X}): {offsets}"
            )
    else:
        lines.append("None.")

    if result.witness_patch:
        lines.extend(
            [
                "",
                "## Witness masks",
                "",
                "Rows whose `EXACT` verdict depends on a mask the 2019 "
                "fan-patch proved; the reference is still the recovered "
                "image. `data-sig` is a full known extent, `data-window` "
                "proves only the bytes the instruction accessed "
                "(1/2/4/8/10/16) at the witness-proven target, "
                "`data-table` is an entry-by-entry table proof, and "
                "`static-witness` proves the target dword is the compile-time "
                "initializer (`recovered == patch`) that our build "
                "reproduces. A `static-mismatch` row is a proven data gap: "
                "the value is static and our build does not reproduce it.",
                "",
            ]
        )
        witness_rows = [
            row
            for row in sorted(result.rows, key=lambda item: item.ref_addr)
            if row.witness
            and (
                row.status == "EXACT"
                or "static-mismatch" in row.witness
            )
        ]
        if witness_rows:
            for row in witness_rows:
                detail = (
                    "; ".join(row.witness_evidence)
                    if row.witness_evidence
                    else row.witness
                )
                lines.append(
                    f"- {row.ref_name} (0x{row.ref_addr:08X}): "
                    f"{row.witness} - {detail}"
                )
        else:
            lines.append("None.")

    lines.extend(["", "## Extras", ""])

    if result.extras:
        for addr in sorted(result.extras):
            lines.append(f"- 0x{addr:08X}")
    else:
        lines.append("None.")
    lines.extend(["", "## Coverage gaps", ""])

    if result.coverage_gaps:
        lines.extend(
            [
                "| address | size | kind | note |",
                "| --- | --- | --- | --- |",
            ]
        )
        for gap in sorted(
            result.coverage_gaps,
            key=lambda item: (item.addr, item.size, item.kind, item.note),
        ):
            lines.append(
                "| 0x{addr:08X} | {size} | {kind} | {note} |".format(
                    addr=gap.addr,
                    size=gap.size,
                    kind=_cell(gap.kind),
                    note=_cell(gap.note),
                )
            )
    else:
        lines.append("None.")
    lines.extend(["", "## Largest non-EXACT functions", ""])

    non_exact = [row for row in result.rows if row.status != "EXACT"]
    largest = sorted(
        non_exact, key=lambda item: (-item.ref_size, item.ref_addr)
    )[:10]
    if largest:
        lines.extend(
            [
                "| ref_addr | function | status | size | first divergence |",
                "| --- | --- | --- | --- | --- |",
            ]
        )
        for row in largest:
            lines.append(
                "| 0x{addr:08X} | {name} | {status} | {size} | {diff} |".format(
                    addr=row.ref_addr,
                    name=_cell(row.ref_name),
                    status=_cell(row.status),
                    size=row.ref_size,
                    diff=_cell(_first_divergence(row)),
                )
            )
    else:
        lines.append("None.")
    lines.append("")

    return "\n".join(lines)


def write_module_md(result: ModuleResult, out_dir: Path) -> Path:
    """Write ``<out_dir>/<Module>.md`` with the module's acceptance summary."""
    out_dir = Path(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    path = out_dir / f"{result.module}.md"
    path.write_text(_module_md(result), encoding="utf-8", newline="")
    return path


def _parse_optional(value: str) -> int | None:
    return None if not value.strip() else int(value, 0)


def _parse_uncertain(value: str) -> tuple[int, ...]:
    return tuple(int(part, 0) for part in value.split(";") if part.strip())


def _module_metrics(text: str) -> dict[str, str]:
    """The two-column metric cells of a module report, keyed by name."""
    metrics: dict[str, str] = {}
    for line in text.splitlines():
        if not line.startswith("| ") or line.startswith("| ---"):
            continue
        cells = [cell.strip() for cell in line.strip().strip("|").split("|")]
        if len(cells) != 2:
            continue
        metrics.setdefault(cells[0], cells[1])
    return metrics


def read_module(csv_path: Path, md_path: Path | None = None) -> ModuleResult:
    """Rebuild one module's result from its committed report files.

    The CSV is the authoritative record of every row (verdict, ``pair_by``,
    first divergence, masks, ``uncertain``, ``derived``); nothing here is
    inferred from a hand-edited summary. The three aggregates the CSV has no
    column for - ``coverage gaps``, ``extras`` and ``closed`` - and the
    reference-set line come from the sibling ``<Module>.md`` the same run
    writes. That is what lets one module's run regenerate ``functions.md``
    with every other module's published numbers, without re-running the gate.
    """
    csv_path = Path(csv_path)
    if md_path is None:
        md_path = csv_path.with_suffix(".md")
    rows: list[FunctionRow] = []
    with csv_path.open(encoding="utf-8-sig") as handle:
        for item in csv.DictReader(handle):
            rows.append(
                FunctionRow(
                    ref_addr=int(item["ref_addr"], 0),
                    ref_name=item["ref_name"],
                    ref_size=int(item["ref_size"]),
                    our_addr=_parse_optional(item["our_addr"]),
                    our_name=item["our_name"],
                    our_size=_parse_optional(item["our_size"]),
                    status=item["status"],
                    pair_by=item["pair_by"],
                    pair_score=int(item["pair_score"] or 0),
                    first_diff_ref=_parse_optional(item["first_diff_ref"]),
                    first_diff_off=_parse_optional(item["first_diff_off"]),
                    first_diff_our=_parse_optional(item["first_diff_our"]),
                    first_diff_kind=item["first_diff_kind"],
                    masks=int(item["masks"] or 0),
                    uncertain=_parse_uncertain(item["uncertain"]),
                    note=item["note"],
                    witness=item.get("witness", ""),
                    derived=item.get("derived", ""),
                    derived_note=item.get("derived_note", ""),
                )
            )
    text = md_path.read_text(encoding="utf-8") if Path(md_path).is_file() else ""
    metrics = _module_metrics(text)
    unavailable = ""
    for line in text.splitlines():
        if line.startswith("**UNAVAILABLE:**"):
            unavailable = line.removeprefix("**UNAVAILABLE:**").strip()
            unavailable = unavailable.replace("\\|", "|")
            break
    ref_set = (
        "patch2019"
        if PATCH2019_REFERENCE_LINE in text
        else "recovered"
    )
    return ModuleResult(
        module=csv_path.stem,
        rows=tuple(rows),
        extras=(),
        coverage_gaps=(),
        ref_count=len(rows),
        closed=metrics.get("closed", "no") == "yes",
        unavailable=unavailable,
        reloc_coverage=metrics.get("relocation coverage", "full"),
        ref_set=ref_set,
        extra_count=int(metrics.get("extras", "0") or 0),
        gap_count=int(metrics.get("coverage gaps", "0") or 0),
    )


def _summary_row(result: ModuleResult) -> str:
    counts = _status_counts(result.rows)
    derived = _summary_derived(_derived_counts(result.rows))
    values = [
        _cell(result.module),
        str(result.ref_count),
        str(_paired_count(result.rows)),
        str(counts["EXACT"]),
        str(_exact_seh_count(result.rows)),
        str(counts["SEMANTIC"]),
        str(counts["DIFF"]),
        str(counts["AMBIGUOUS"]),
        str(_uncertain_count(result.rows)),
        str(_gaps_count(result)),
        str(_extras_count(result)),
        _cell(derived),
    ]
    if result.unavailable:
        closed = f"UNAVAILABLE: {result.unavailable}"
    else:
        closed = "yes" if result.closed else "no"
    values.append(_cell(closed))
    return "| " + " | ".join(values) + " |"


def summary_note(results: list[ModuleResult]) -> str:
    """The note that explains a partially populated ``derived`` column.

    The note is a function of the rows: when some modules carry a derived
    status and others show ``-``, name the populated modules.  A uniform table
    (all or none) needs no note, so a regenerated summary cannot keep a stale
    one.
    """
    populated = [
        result.module for result in results if any(row.derived for row in result.rows)
    ]
    if not populated or len(populated) == len(results):
        return ""
    names = ", ".join(f"`{name}`" for name in populated)
    head = (
        f"`derived` was populated for {names} only"
        if len(populated) == 1
        else f"`derived` was populated for {names}"
    )
    return (
        head
        + "; the other rows were generated before the derived pass existed "
        "and show `-`."
    )


def _uses_recovered_reference(results: list[ModuleResult]) -> bool:
    """True when a 2019 target was measured against the recovered originals."""
    return any(
        _is_2019_target(result.module) and result.ref_set == "recovered"
        for result in results
    )


def write_summary(
    results: list[ModuleResult],
    path: Path,
    *,
    patch2019_note: bool = False,
) -> Path:
    """Write the all-module table to ``path`` in the caller's module order.

    ``patch2019_note`` is set by the caller when the run used the 2019
    fan-patch reference set; the note names only the four targets whose
    reference actually differs, so the 2007 modules are not mislabelled. The
    recovered note is derived from the results themselves, so a re-run cannot
    silently lose its reference label.
    """
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    lines = [
        "# Function-level acceptance",
        "",
        "| module | ref funcs | paired | EXACT | EXACT-SEH | SEMANTIC | DIFF | "
        "AMBIGUOUS | uncertain | coverage gaps | extras | derived | closed |",
        "| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | "
        "--- | --- | --- |",
    ]
    lines.extend(_summary_row(result) for result in results)
    note = summary_note(results)
    if note:
        lines.extend(["", f"> {note}"])
    if patch2019_note:
        lines.extend(["", f"> {PATCH2019_NOTE}"])
    elif _uses_recovered_reference(results):
        lines.extend(["", f"> {RECOVERED_NOTE}"])
    lines.append("")
    path.write_text("\n".join(lines), encoding="utf-8", newline="")
    return path
