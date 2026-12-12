#!/usr/bin/env python3
"""Write the current per-module percentages to a CSV: ``module,percent,percent_full,bit_identical``.

Rows are sorted from the **lowest ``percent`` to the highest** (ties by module
name), so the worst modules come first.  A module has nothing left to inspect -
and is **omitted** - only when its two displayed percentages are both ``100``
**and** its bit-identity verdict is identical; pass ``--all`` to keep it.  A
``100``/``100`` module that is not bit-identical stays listed: the score can be
full while real byte differences remain.

**Bit identity** (computed on every run, never cached) is decision 22's
criterion, measured by ``tools/recon/binequiv.py``: relocation slots and IAT
slots are masked, absolute pointer operands are normalised, the debug record is
excluded, and functions are paired by **content**, not by address.  A module is
``yes`` when the verdict is ``identical`` or ``pointer-only`` (the same code and
data, with a different link order or different absolute addresses), ``no`` for
``real-differences`` / ``missing-code``, and the bit-identical modules are
listed **at the bottom** of the CSV.  A literal byte comparison is deliberately
not used: two builds of the same code differ in thousands of relocation slots
when their COMDAT order differs (``SEA_CAMERAS``: an identical 6-byte
``CreateState`` folded at 0x4560 in the reference and 0x4570 here rotates the
rest of ``.text``), and decision 22 says order does not matter.

The numbers are measured by the same accounting ``tools/recon/regress.py`` gates
with, so they match ``reports/reccmp/<Module>.json`` and the module table in
``docs/INDEX.md``:

* a **function row** is ``FUNCTION`` or ``VTORDISP`` (type 1/10), never a
  vtable or data row;
* an **effective** row counts as ``1.0`` (reccmp's Progress numerator), so the
  figure is the score reccmp prints for the module;
* ``percent`` is measured from ``reports/reccmp/<Module>.json`` (the canonical
  ``--nolib`` run - game functions only, the same convention for every module,
  ``MODEL`` included);
* ``percent_full`` is measured from ``reports/reccmp/<Module>_full.json`` (the
  same run with the LIBRARY/CRT rows).

Usage (from the repository root)::

    python tools/recon/module_percent_csv.py
    python tools/recon/module_percent_csv.py --out modules.csv
    python tools/recon/module_percent_csv.py --metric progress
    python tools/recon/module_percent_csv.py --decimals 2
    python tools/recon/module_percent_csv.py --no-identity
    python tools/recon/module_percent_csv.py --jobs 12

Exit codes: 0 wrote the CSV, 1 a canonical report is missing or malformed,
2 usage error.
"""

from __future__ import annotations

import argparse
import csv
import json
import math
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))

import regress  # noqa: E402  (same-directory helper: the ledger definitions)

BINEQUIV = ROOT / "tools" / "recon" / "binequiv.py"

# Decision 22: the same code and data.  ``pointer-only`` means the bytes are
# equal once relocation slots and absolute pointer operands are normalised (a
# different link order or different addresses), which is still the same build.
IDENTICAL_VERDICTS = {"identical", "pointer-only", "content-identical (no PDB)"}


def modules() -> list[str]:
    directory = ROOT / "reccmp" / "annotations"
    return sorted(path.stem for path in directory.glob("*.cpp"))


def percentage(path: Path, metric: str) -> float:
    document = json.loads(path.read_text(encoding="utf-8"))
    ledger = regress.parse_document(document, path, path.stem)
    functions = {
        address: row
        for address, row in ledger["rows"].items()
        if regress.is_function(row)
    }
    total = math.fsum(
        regress.effective_value(row) for row in functions.values() if not row["stub"]
    )
    if metric == "progress":
        denominator = max(ledger["function_count"], len(functions)) or 1
    else:
        denominator = len(functions) or 1
    return 100.0 * total / denominator


def audit_one(module: str) -> tuple[str, str | None]:
    """Run binequiv for one module (fresh) and return its verdict.

    The audit writes JSON, Markdown and CSV by default, so every path is
    redirected into a temporary directory: the canonical reports are never
    touched.
    """
    with tempfile.TemporaryDirectory(prefix="binequiv-") as tmp:
        report = Path(tmp) / "report.json"
        subprocess.run(
            [
                sys.executable,
                str(BINEQUIV),
                "--module",
                module,
                "--quiet",
                "--json",
                str(report),
                "--md",
                str(Path(tmp) / "report.md"),
                "--csv",
                str(Path(tmp) / "report.csv"),
            ],
            cwd=str(ROOT),
            capture_output=True,
            text=True,
        )
        try:
            document = json.loads(report.read_text(encoding="utf-8"))
            return module, document["modules"][0]["verdict"]
        except (OSError, ValueError, KeyError, IndexError):
            return module, None


def identity_map(modules_: list[str], jobs: int) -> dict[str, str | None]:
    print(
        f"measuring decision-22 identity for {len(modules_)} modules "
        f"({jobs} workers) ...",
        file=sys.stderr,
    )
    with ThreadPoolExecutor(max_workers=max(1, jobs)) as pool:
        return dict(pool.map(audit_one, modules_))


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument(
        "--out",
        type=Path,
        default=ROOT / "reports" / "reccmp" / "module-percent.csv",
        help="CSV path (default reports/reccmp/module-percent.csv)",
    )
    parser.add_argument(
        "--metric",
        choices=("accuracy", "progress"),
        default="accuracy",
        help="accuracy = sum / function rows; progress = sum / function_count",
    )
    parser.add_argument("--decimals", type=int, default=6, help="decimal places (default 6)")
    parser.add_argument(
        "--all",
        action="store_true",
        help="also write modules whose two displayed percentages are both 100 and that are bit-identical",
    )
    parser.add_argument(
        "--no-identity",
        action="store_true",
        help="skip the decision-22 identity audit (order by percent only)",
    )
    parser.add_argument(
        "--jobs",
        type=int,
        default=8,
        help="parallel binequiv processes for the identity audit (default 8)",
    )
    args = parser.parse_args(argv)

    rows = []
    missing = []
    for module in modules():
        nolib = ROOT / "reports" / "reccmp" / f"{module}.json"
        full = ROOT / "reports" / "reccmp" / f"{module}_full.json"
        absent = [str(p.relative_to(ROOT)) for p in (nolib, full) if not p.exists()]
        if absent:
            missing.extend(absent)
            continue
        try:
            rows.append(
                (
                    module,
                    percentage(nolib, args.metric),
                    percentage(full, args.metric),
                )
            )
        except (ValueError, KeyError, regress.ConfigError) as error:
            print(f"{module}: {error}", file=sys.stderr)
            return 1

    if missing:
        print("missing canonical report(s):", file=sys.stderr)
        for name in missing:
            print(f"  {name}", file=sys.stderr)
        return 1

    identity: dict[str, str | None] = {}
    if not args.no_identity:
        identity = identity_map([row[0] for row in rows], args.jobs)

    args.out.parent.mkdir(parents=True, exist_ok=True)
    # Non-identical modules first (lowest ``percent`` to highest, ties by name),
    # then the bit-identical ones at the bottom.
    rows.sort(
        key=lambda row: (
            1 if identity.get(row[0]) in IDENTICAL_VERDICTS else 0,
            row[1],
            row[0],
        )
    )
    # A module has nothing left to look at only when both displayed columns are
    # 100 *and* decision 22 says the module is bit-identical.  A 100/100 score
    # can still hide real byte differences, so those modules stay listed.  With
    # --no-identity there is no verdict, and the percentage test alone decides.
    # The test uses the *displayed* value, so a row reading 100.000000 in both
    # columns is never listed.
    at_100 = f"100.{'0' * args.decimals}"
    hidden = [
        row
        for row in rows
        if f"{row[1]:.{args.decimals}f}" == at_100
        and f"{row[2]:.{args.decimals}f}" == at_100
        and (args.no_identity or identity.get(row[0]) in IDENTICAL_VERDICTS)
    ]
    if not args.all:
        rows = [row for row in rows if row not in hidden]
    with args.out.open("w", encoding="utf-8", newline="") as handle:
        writer = csv.writer(handle)
        writer.writerow(
            [
                "module",
                f"percent_{args.metric}",
                f"percent_full_{args.metric}",
                "bit_identical",
            ]
        )
        for module, value, full in rows:
            verdict = identity.get(module)
            if args.no_identity:
                mark = ""
            elif verdict is None:
                mark = "unknown"
            elif verdict in IDENTICAL_VERDICTS:
                mark = "yes"
            else:
                mark = "no"
            writer.writerow(
                [
                    module,
                    f"{value:.{args.decimals}f}",
                    f"{full:.{args.decimals}f}",
                    mark,
                ]
            )

    print(
        f"wrote {args.out} ({len(rows)} modules, metric: {args.metric}"
        + (f", {len(hidden)} at 100 and bit-identical omitted" if hidden and not args.all else "")
        + ")"
    )
    if not args.no_identity:
        same = [row[0] for row in rows if identity.get(row[0]) in IDENTICAL_VERDICTS]
        different = [row[0] for row in rows if identity.get(row[0]) not in IDENTICAL_VERDICTS and identity.get(row[0]) is not None]
        unknown = sum(1 for row in rows if identity.get(row[0]) is None)
        print(
            f"decision-22 identity: {len(same)} identical (bottom), "
            f"{len(different)} different"
            + (f", {unknown} unknown" if unknown else "")
        )
        if same:
            print("  identical: " + ", ".join(same))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
