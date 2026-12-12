"""Render the state of the offline dump as Markdown.

The report is generated, never hand-edited: it joins the per-module
``manifest.json``/``coverage.json``/``crosscheck.json`` with the verdicts in
``reports/current.csv`` and lists every reference binary that has no dump.
"""

from __future__ import annotations

import argparse
import csv
import datetime as _dt
import json
import sys
from pathlib import Path

from .verify import _expected_targets

_REPO_ROOT = Path(__file__).resolve().parents[3]


def _read_json(path: Path) -> dict:
    try:
        value = json.loads(Path(path).read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return {}
    return value if isinstance(value, dict) else {}


def _verdicts(path: Path) -> dict[str, str]:
    verdicts: dict[str, str] = {}
    try:
        with Path(path).open(newline="", encoding="utf-8") as handle:
            for row in csv.DictReader(handle):
                module = (row.get("module") or "").strip()
                if module:
                    verdicts[module.lower()] = (row.get("verdict") or "").strip()
    except OSError:
        pass
    return verdicts


def _accepted_entry(accepted: dict | None, module: str) -> dict:
    if not accepted:
        return {}
    for name, entry in (accepted.get("modules") or {}).items():
        if str(name).lower() == module.lower():
            return entry or {}
    return {}


def build_report(
    rea_root: Path,
    current_csv: Path,
    *,
    bin_roots: list[Path] | None = None,
    accepted: dict | None = None,
) -> dict:
    """Collect the dump state into a JSON-serialisable document."""
    rea_root = Path(rea_root)
    verdicts = _verdicts(Path(current_csv))
    rows: list[dict] = []
    present: dict[str, set[str]] = {"ida": set(), "ghidra": set()}

    for provider in ("ida", "ghidra"):
        base = rea_root / provider
        if not base.is_dir():
            continue
        for module_dir in sorted(base.iterdir(), key=lambda item: item.name.lower()):
            if not module_dir.is_dir() or module_dir.name.startswith("."):
                continue
            present[provider].add(module_dir.name.lower())
            manifest = _read_json(module_dir / "manifest.json")
            counts = manifest.get("counts") or {}
            coverage = _read_json(module_dir / "coverage.json")
            crosscheck = _read_json(module_dir / "crosscheck.json")
            unexplained = (
                (coverage.get("after") or {}).get("unexplained") or []
            )
            allowed = {
                str(address).lower()
                for address in _accepted_entry(
                    accepted, module_dir.name
                ).get("allow_unexplained", [])
            }
            unaccepted = [
                address for address in unexplained
                if str(address).lower() not in allowed
            ]
            rows.append(
                {
                    "provider": provider,
                    "module": module_dir.name,
                    "verdict": verdicts.get(module_dir.name.lower(), ""),
                    "procedures": counts.get("procedures", 0),
                    "pseudocode_failed": counts.get("pseudocode_failed", 0),
                    "unexplained": len(unexplained),
                    "unaccepted": len(unaccepted),
                    "crosscheck": (
                        crosscheck.get("ok") if crosscheck else None
                    ),
                    "generated_at": manifest.get("generated_at", ""),
                    "warnings": manifest.get("warnings") or [],
                }
            )

    status = _read_json(rea_root / "status.json")
    running = list(status.get("running") or [])
    expected = _expected_targets(bin_roots or [_REPO_ROOT / "ref"])
    missing = [stem for stem in expected if stem.lower() not in present["ida"]]
    accepted_total = sum(
        row["unexplained"] - row["unaccepted"]
        for row in rows
        if row["provider"] == "ida"
    )
    unaccepted_total = sum(
        row["unaccepted"] for row in rows if row["provider"] == "ida"
    )

    problems: list[str] = [f"missing dump: {stem}" for stem in missing]
    crosscheck_reported: set[str] = set()
    for row in rows:
        if row["provider"] == "ida" and row["unaccepted"]:
            problems.append(
                f"ida/{row['module']}: {row['unaccepted']} unexplained gap(s)"
            )
        if row["crosscheck"] is False and row["module"].lower() not in crosscheck_reported:
            crosscheck_reported.add(row["module"].lower())
            problems.append(f"{row['module']}: crosscheck failed")

    return {
        "generated_at": _dt.datetime.now(_dt.timezone.utc)
        .replace(microsecond=0)
        .isoformat(),
        "rows": rows,
        "running": running,
        "missing": missing,
        "problems": problems,
        "totals": {
            "targets": len(expected),
            "dumped": len(present["ida"]),
            "missing": len(missing),
            "procedures": sum(
                row["procedures"] for row in rows if row["provider"] == "ida"
            ),
            "pseudocode_failed": sum(
                row["pseudocode_failed"] for row in rows if row["provider"] == "ida"
            ),
            "unexplained": sum(
                row["unexplained"] for row in rows if row["provider"] == "ida"
            ),
            "accepted": accepted_total,
            "unaccepted": unaccepted_total,
        },
    }


def render_markdown(report: dict) -> str:
    """Render the report document as a Markdown page."""
    totals = report["totals"]
    lines = [
        "# Offline dump status",
        "",
        f"Generated: {report['generated_at']}",
        "",
        f"- targets: {totals['targets']}",
        f"- dumped: {totals['dumped']}",
        f"- missing: {totals['missing']}",
        f"- IDA procedures: {totals['procedures']}",
        f"- IDA pseudocode failures: {totals['pseudocode_failed']}",
        f"- IDA unexplained gaps: {totals['unexplained']}",
        f"- accepted by dump-accepted.json: {totals['accepted']}",
        f"- unaccepted: {totals['unaccepted']}",
    ]
    if report["missing"]:
        lines.append(f"- missing modules: {', '.join(report['missing'])}")
    if report["running"]:
        lines.extend(["", "## Running", ""])
        for entry in report["running"]:
            lines.append(
                f"- {entry.get('module', '?')} "
                f"({', '.join(entry.get('providers') or [])}) "
                f"since {entry.get('started_at', '?')} "
                f"pid {entry.get('pid', '?')}"
            )
    lines.extend(
        [
            "",
            "| provider | module | verdict | procedures | pseudocode failed | "
            "unexplained | crosscheck | generated |",
            "|---|---|---|---:|---:|---:|---|---|",
        ]
    )
    for row in report["rows"]:
        crosscheck = (
            "ok" if row["crosscheck"] else
            "failed" if row["crosscheck"] is False else "-"
        )
        lines.append(
            f"| {row['provider']} | {row['module']} | {row['verdict']} | "
            f"{row['procedures']} | {row['pseudocode_failed']} | "
            f"{row['unexplained']} | {crosscheck} | {row['generated_at']} |"
        )
    if report["problems"]:
        lines.extend(["", "## Problems", ""])
        lines.extend(f"- {problem}" for problem in report["problems"])
    return "\n".join(lines) + "\n"


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        prog="report.py",
        description="Write the offline dump status report.",
    )
    parser.add_argument("--rea-root", type=Path, default=_REPO_ROOT / "ref" / "rea")
    parser.add_argument(
        "--current",
        type=Path,
        default=_REPO_ROOT / "reports" / "current.csv",
    )
    parser.add_argument(
        "--bin-root",
        action="append",
        default=[],
        help="reference binary root (repeatable; default: repo ref/)",
    )
    parser.add_argument(
        "--out",
        type=Path,
        default=_REPO_ROOT / "reports" / "dump.md",
    )
    parser.add_argument(
        "--accepted",
        type=Path,
        default=_REPO_ROOT / "tools" / "rea-dump" / "dump-accepted.json",
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="exit 1 when a target is missing or a non-accepted problem exists",
    )
    args = parser.parse_args(argv)

    accepted = _read_json(args.accepted) if args.accepted.is_file() else None
    bin_roots = [Path(root) for root in (args.bin_root or [_REPO_ROOT / "ref"])]
    report = build_report(
        args.rea_root, args.current, bin_roots=bin_roots, accepted=accepted
    )
    text = render_markdown(report)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(text, encoding="utf-8", newline="\n")
    print(f"{args.out}: {report['totals']}")
    if args.check and report["problems"]:
        for problem in report["problems"]:
            print(f"problem: {problem}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
