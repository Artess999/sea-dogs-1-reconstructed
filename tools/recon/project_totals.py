#!/usr/bin/env python3
"""Recompute the project ledger from the canonical ``--nolib`` reports.

The project totals quoted in ``plan.md`` and ``docs/`` were previously carried
by hand from round to round, which let a raw score, an effective score and a
``function_count``-based deficit drift into the same sentence.  This tool makes
the ledger one command: it reads the 46 canonical ``reports/reccmp/<Module>.json``
files named by ``reccmp/annotations/*.cpp`` and measures every module with the
same accounting ``tools/recon/regress.py`` gates with.

Definitions (all from ``regress.py``, which mirrors reccmp):

* a **function row** is ``FUNCTION`` or ``VTORDISP`` (type 1/10), never a
  vtable or data row;
* the **denominator** is the report's ``function_count`` (raised to the number
  of function rows when the report declares fewer, exactly like reccmp);
* **raw sum** - ``sum(matching)`` over function rows;
* **effective sum** - ``sum(1.0 if row.effective else matching)``, reccmp's own
  Progress numerator.  An effective row is one whose remaining difference is
  normalisable (relocation/line immediately), so it counts as matched for
  Progress while its raw ``matching`` stays below 1.0.  This is the only
  difference between the two sums; both are reported, never mixed;
* **Progress** = effective sum / function_count; **Accuracy** = effective sum /
  function rows; **Implemented** = function_count with a recompiled counterpart
  / function_count;
* **deficit** = rows - effective sum (the documented rows-based deficit);
* **below 100** counts are given for raw ``matching < 1`` and for
  ``effective < 1``, over function rows and over all rows.

Usage (from the repository root)::

    python tools/recon/project_totals.py
    python tools/recon/project_totals.py --module ENGINE --module net
    python tools/recon/project_totals.py --json reports/reccmp/project-totals.json
    python tools/recon/project_totals.py --stale 7      # flag old reports

A full run (no ``--module`` filter) also updates the project Accuracy /
Progress row in ``README.md`` with the measured values; pass ``--no-readme``
to skip that update.

Exit codes: 0 every canonical report was read, 1 a report is missing or
malformed, 2 usage error.
"""

from __future__ import annotations

import argparse
import json
import math
import os
import re
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))

import regress  # noqa: E402  (same-directory helper: the ledger definitions)


def canonical_modules() -> list[str]:
    directory = ROOT / "reccmp" / "annotations"
    return sorted(path.stem for path in directory.glob("*.cpp"))


def measure(module: str) -> dict:
    path = ROOT / "reports" / "reccmp" / f"{module}.json"
    document = json.loads(path.read_text(encoding="utf-8"))
    ledger = regress.parse_document(document, path, module)
    rows = ledger["rows"]
    functions = {a: r for a, r in rows.items() if regress.is_function(r)}
    raw = math.fsum(r["matching"] for r in functions.values() if not r["stub"])
    effective = math.fsum(
        regress.effective_value(r) for r in functions.values() if not r["stub"]
    )
    return {
        "module": module,
        "function_rows": len(functions),
        "function_count": ledger["function_count"],
        "implemented": sum(1 for r in functions.values() if r["recomp"]),
        "raw_sum": raw,
        "effective_sum": effective,
        "below_raw": sum(1 for r in rows.values() if r["matching"] < 1.0),
        "below_effective": sum(
            1 for r in rows.values() if regress.effective_value(r) < 1.0
        ),
        "below_raw_functions": sum(
            1 for r in functions.values() if r["matching"] < 1.0
        ),
        "below_effective_functions": sum(
            1 for r in functions.values() if regress.effective_value(r) < 1.0
        ),
        "report_age_days": (time.time() - path.stat().st_mtime) / 86400.0,
    }


def totals(measured: list[dict]) -> dict:
    function_rows = sum(m["function_rows"] for m in measured)
    function_count = sum(m["function_count"] for m in measured)
    implemented = sum(m["implemented"] for m in measured)
    raw = math.fsum(m["raw_sum"] for m in measured)
    effective = math.fsum(m["effective_sum"] for m in measured)
    return {
        "modules": len(measured),
        "function_rows": function_rows,
        "function_count": function_count,
        "implemented": implemented,
        "raw_sum": raw,
        "effective_sum": effective,
        "progress": 100.0 * effective / function_count if function_count else 0.0,
        "accuracy": 100.0 * effective / function_rows if function_rows else 0.0,
        "implemented_pct": 100.0 * implemented / function_count if function_count else 0.0,
        "deficit": function_rows - effective,
        "raw_deficit": function_rows - raw,
        "below_raw": sum(m["below_raw"] for m in measured),
        "below_effective": sum(m["below_effective"] for m in measured),
        "below_raw_functions": sum(m["below_raw_functions"] for m in measured),
        "below_effective_functions": sum(
            m["below_effective_functions"] for m in measured
        ),
    }


def print_table(measured: list[dict], result: dict) -> None:
    print(
        "| module | rows | fc | raw sum | effective sum | Progress % | Accuracy % | below raw/eff |"
    )
    print("|---|---:|---:|---:|---:|---:|---:|---:|")
    for m in measured:
        progress = 100.0 * m["effective_sum"] / max(m["function_count"], 1)
        accuracy = 100.0 * m["effective_sum"] / max(m["function_rows"], 1)
        print(
            "| `%s` | %d | %d | %.6f | %.6f | %.6f | %.6f | %d/%d |"
            % (
                m["module"],
                m["function_rows"],
                m["function_count"],
                m["raw_sum"],
                m["effective_sum"],
                progress,
                accuracy,
                m["below_raw"],
                m["below_effective"],
            )
        )
    print()
    print("**Project totals (%d canonical nolib reports)**" % result["modules"])
    print()
    print("| item | value |")
    print("|---|---:|")
    print("| function_count | %d |" % result["function_count"])
    print("| function rows | %d |" % result["function_rows"])
    print("| implemented | %d |" % result["implemented"])
    print("| Implemented %% | %.6f |" % result["implemented_pct"])
    print("| raw sum | %.6f |" % result["raw_sum"])
    print("| effective sum | %.6f |" % result["effective_sum"])
    print("| Progress %% (effective sum / function_count) | %.6f |" % result["progress"])
    print("| Accuracy %% (effective sum / function rows) | %.6f |" % result["accuracy"])
    print("| deficit (rows - effective sum) | %.6f |" % result["deficit"])
    print("| raw deficit (rows - raw sum) | %.6f |" % result["raw_deficit"])
    print("| below 100, all rows (raw / effective) | %d / %d |" % (result["below_raw"], result["below_effective"]))
    print(
        "| below 100, function rows (raw / effective) | %d / %d |"
        % (result["below_raw_functions"], result["below_effective_functions"])
    )


README_ROW = re.compile(
    r"^\| project Accuracy / Progress \| .*\|$", re.MULTILINE
)


def update_readme(result: dict) -> Path:
    path = ROOT / "README.md"
    text = path.read_text(encoding="utf-8")
    row = "| project Accuracy / Progress | %.2f%% / %.2f%% |" % (
        result["accuracy"],
        result["progress"],
    )
    if not README_ROW.search(text):
        raise ValueError(
            "README.md has no 'project Accuracy / Progress' row to update"
        )
    updated = README_ROW.sub(lambda _: row, text, count=1)
    if updated != text:
        path.write_text(updated, encoding="utf-8")
    return path


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--module", action="append", default=[], help="restrict to these modules")
    parser.add_argument("--json", type=Path, help="also write the ledger as JSON")
    parser.add_argument(
        "--stale",
        type=float,
        metavar="DAYS",
        help="flag reports older than DAYS (warning only)",
    )
    parser.add_argument(
        "--no-readme",
        action="store_true",
        help="do not update the Accuracy / Progress row in README.md",
    )
    args = parser.parse_args(argv)

    modules = args.module or canonical_modules()
    missing = [m for m in modules if not (ROOT / "reports" / "reccmp" / f"{m}.json").exists()]
    if missing:
        print("missing canonical report(s): %s" % ", ".join(missing), file=sys.stderr)
        return 1

    measured = []
    for module in modules:
        try:
            measured.append(measure(module))
        except (ValueError, KeyError, regress.ConfigError) as error:
            print("%s: %s" % (module, error), file=sys.stderr)
            return 1

    result = totals(measured)
    print_table(measured, result)

    if args.stale is not None:
        stale = [m for m in measured if m["report_age_days"] > args.stale]
        if stale:
            print()
            print("stale reports (> %.0f days):" % args.stale)
            for m in stale:
                print("  %-20s %.1f days" % (m["module"], m["report_age_days"]))

    if args.json:
        payload = {"totals": result, "modules": measured}
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(payload, indent=1) + "\n", encoding="utf-8")
        print()
        print("wrote %s" % args.json)

    if not args.no_readme and not args.module:
        try:
            readme = update_readme(result)
        except ValueError as error:
            print("%s" % error, file=sys.stderr)
            return 1
        print()
        print(
            "updated %s: Accuracy %.2f%%, Progress %.2f%%"
            % (
                readme.relative_to(ROOT),
                result["accuracy"],
                result["progress"],
            )
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
