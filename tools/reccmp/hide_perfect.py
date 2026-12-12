#!/usr/bin/env python3
"""Turn on reccmp's "Hide 100% match" filter in generated HTML reports.

reccmp's HTML writer bakes the initial filter state into the page
(``hidePerfect: false``).  Regenerating a report resets it, so this tool patches
the saved page instead of the generator:

    python tools/reccmp/hide_perfect.py reports/reccmp/Animation_full.html
    python tools/reccmp/hide_perfect.py --all
    python tools/reccmp/hide_perfect.py --all --reports reports/reccmp --off

The page's own checkbox reflects the state on load, so no other edit is needed.
Exit codes: 0 patched (or already on), 1 the marker was not found, 2 usage.
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DEFAULT_REPORTS = ROOT / "reports" / "reccmp"

ON = "hidePerfect: true,"
OFF = "hidePerfect: false,"


def patch(path: Path, enable: bool) -> bool:
    text = path.read_text(encoding="utf-8")
    wanted, other = (ON, OFF) if enable else (OFF, ON)
    if wanted in text:
        return True
    if other not in text:
        return False
    path.write_text(text.replace(other, wanted), encoding="utf-8", newline="")
    return True


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="*", type=Path, help="HTML report(s) to patch")
    parser.add_argument("--all", action="store_true", help="patch every *.html under --reports")
    parser.add_argument("--reports", type=Path, default=DEFAULT_REPORTS, help="report directory")
    parser.add_argument("--off", action="store_true", help="turn the filter back off")
    args = parser.parse_args(argv)

    enable = not args.off
    targets = list(args.files)
    if args.all:
        targets += sorted(args.reports.glob("*.html"))
    if not targets:
        parser.error("pass at least one file or --all")

    failed = 0
    for path in targets:
        if not path.exists():
            print(f"missing: {path}", file=sys.stderr)
            failed += 1
            continue
        if patch(path, enable):
            print(f"{'on ' if enable else 'off'}  {path}")
        else:
            print(f"no filter marker: {path}", file=sys.stderr)
            failed += 1
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
