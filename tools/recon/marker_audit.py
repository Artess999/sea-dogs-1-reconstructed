"""Audit catalogue markers against the IDA reference inventory.

Every FUNCTION/LIBRARY/STUB marker names a reference procedure start.  A marker
that does not sit on a `procedures.json` start is either a mis-anchor (the row
compares against an interior span, which reads as a near-zero score) or a
procedure the inventory missed.  Both are worth listing: the first is a
catalogue defect, the second is a coverage fact.

DATA/GLOBAL/STRING/VTABLE markers are checked against the reference section
map: a data marker in `.text`, or a vtable in a section that cannot hold one,
is the same class of defect as a code marker off its start.

Usage
-----
    python tools/recon/marker_audit.py            # summary per module
    python tools/recon/marker_audit.py --module LOCATION --verbose
"""

from __future__ import annotations

import argparse
import json
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "recon"))

import binequiv as be  # noqa: E402
import byte_attribution as ba  # noqa: E402

PROCEDURES = ROOT / "ref" / "rea" / "ida"
CODE_KINDS = ("FUNCTION", "STUB", "LIBRARY")


def load_procedures(module: str) -> dict[int, dict]:
    path = PROCEDURES / module / "procedures.json"
    if not path.exists():
        return {}
    out = {}
    for row in json.loads(path.read_text(encoding="utf-8")):
        out[int(row["addr"], 16)] = row
    return out


def containing(procs: dict[int, dict], va: int) -> dict | None:
    best = None
    for start, row in procs.items():
        end = start + row.get("size", 0)
        if start <= va < end and (best is None or start > best[0]):
            best = (start, row)
    return best


def ref_image(module: str):
    for name in (module + ".DLL", module + ".dll", module + ".EXE", module + ".exe"):
        path = ROOT / "ref" / "Modules" / name
        if path.exists():
            return be.Image.load(path)
    path = ROOT / "ref" / "ENGINE.EXE"
    return be.Image.load(path) if path.exists() else None


def data_marker_problems(module: str, markers: dict) -> list[tuple[int, str, str, str]]:
    """(va, kind, symbol, section) for data-side markers in the wrong section."""
    img = ref_image(module)
    if img is None:
        return []
    out = []
    for va, (kind, symbol) in markers.items():
        if kind not in ("DATA", "GLOBAL", "STRING", "VTABLE"):
            continue
        section = img.section_of_rva(va - img.image_base)
        name = section.name if section is not None else None
        if kind in ("DATA", "GLOBAL") and name not in (".data", ".rdata"):
            out.append((va, kind, symbol or "", name or "none"))
        elif kind == "STRING" and name not in (".rdata", ".data"):
            out.append((va, kind, symbol or "", name or "none"))
        elif kind == "VTABLE" and name not in (".rdata", ".data"):
            out.append((va, kind, symbol or "", name or "none"))
    return out


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--module", action="append", default=[])
    parser.add_argument("--verbose", action="store_true")
    args = parser.parse_args()

    names = args.module or sorted(p.stem for p in (ROOT / "reccmp" / "annotations").glob("*.cpp"))
    totals = Counter()
    suspicious: list[tuple[str, int, str, str]] = []
    wrong_section: list[tuple[str, int, str, str, str]] = []

    for module in names:
        procs = load_procedures(module)
        if not procs:
            print("%-20s no procedures.json" % module)
            continue
        markers = ba.load_markers(module)
        code = {va: entry for va, entry in markers.items() if entry[0] in CODE_KINDS}
        on_start = sum(1 for va in code if va in procs)
        not_start = [(va, entry) for va, entry in code.items() if va not in procs]
        covered = len({va for va in procs if va in code})
        totals["modules"] += 1
        totals["markers"] += len(code)
        totals["on_start"] += on_start
        totals["not_start"] += len(not_start)
        print("%-20s code markers %4d  on a proc start %4d  not on a start %3d  "
              "proc starts marked %4d / %4d"
              % (module, len(code), on_start, len(not_start), covered, len(procs)))
        for va, (kind, symbol) in sorted(not_start):
            host = containing(procs, va)
            host_text = ("inside %s (%#x)" % (host[1].get("name", "?"), host[0])) if host else "no procedure"
            suspicious.append((module, va, symbol or "", host_text))
        for va, kind, symbol, section in data_marker_problems(module, markers):
            wrong_section.append((module, va, kind, symbol, section))

    print()
    print("totals:", dict(totals))
    if suspicious:
        print("markers not on a reference procedure start:", len(suspicious))
        for module, va, symbol, host in suspicious[:40]:
            print("   %-18s %#010x %-44s %s" % (module, va, symbol[:44], host))
    print()
    print("data-side markers in the wrong section:", len(wrong_section))
    for module, va, kind, symbol, section in wrong_section[:20]:
        print("   %-18s %#010x %-8s %-40s section=%s" % (module, va, kind, symbol[:40], section))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
