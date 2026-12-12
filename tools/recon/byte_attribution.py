#!/usr/bin/env python3
"""Re-derive docs/byte-differences.csv and the per-module attribution split.

Reads the accepted/reference audit in ``reports/reccmp/binequiv.json`` and the
marker typing in ``reccmp/annotations/*.cpp``.  Only the standard library is
used.  The four ``.rdata`` reorder values are measured inputs (the whole
``rdata_real`` of those modules is string-table ordering); everything else is
derived.

Usage
-----
    python tools/recon/byte_attribution.py            # write CSV + print split
    python tools/recon/byte_attribution.py --check    # compare with committed CSV
"""

from __future__ import annotations

import argparse
import csv
import io
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
AUDIT = ROOT / "reports" / "reccmp" / "binequiv.json"
ANNOTATIONS = ROOT / "reccmp" / "annotations"
CSV_PATH = ROOT / "docs" / "byte-differences.csv"

# Measured in docs/byte-differences.md, "rdata reorder with identical strings":
# the whole rdata_real of these four modules is string-table ordering.
RDATA_REORDER = {
    "Blot": 96,
    "locator": 98,
    "Teleport": 106,
    "sea_ai": 581,
}

_MARKER = re.compile(
    r"^//\s*(FUNCTION|LIBRARY|STUB|GLOBAL|VTABLE|STRING):\s*\S+\s+"
    r"(0x[0-9A-Fa-f]+)(?:\s+([A-Za-z_]+))?\s*$"
)
_MARKER_ANY = re.compile(r"^(FUNCTION|LIBRARY|STUB|GLOBAL|VTABLE|STRING):")


def load_markers(module: str) -> dict[int, tuple[str, str]]:
    """Return ``{VA: (kind, symbol)}`` for one catalogue."""
    path = ANNOTATIONS / f"{module}.cpp"
    if not path.exists():
        candidates = [p for p in ANNOTATIONS.glob("*.cpp") if p.stem.lower() == module.lower()]
        if not candidates:
            return {}
        path = candidates[0]
    lines = path.read_text(encoding="latin-1", errors="replace").splitlines()
    out: dict[int, tuple[str, str]] = {}
    for index, line in enumerate(lines):
        match = _MARKER.match(line)
        if not match:
            continue
        kind = match.group(1)
        va = int(match.group(2), 16)
        symbol = None
        for probe in range(index + 1, min(index + 3, len(lines))):
            text = lines[probe].strip()
            if not text.startswith("//"):
                break
            name = text[2:].strip()
            if not name or _MARKER_ANY.match(name):
                continue
            symbol = name
            break
        if symbol is not None:
            out[va] = (kind, symbol)
    return out


def image_base(path: str) -> int:
    """Read the PE ImageBase with the standard library (no pefile)."""
    data = Path(path).read_bytes()
    e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
    coff = e_lfanew + 4
    opt = coff + 20
    magic = struct.unpack_from("<H", data, opt)[0]
    if magic == 0x10B:  # PE32
        return struct.unpack_from("<I", data, opt + 28)[0]
    if magic == 0x20B:  # PE32+
        return struct.unpack_from("<Q", data, opt + 24)[0]
    raise ValueError(f"{path}: unknown optional-header magic 0x{magic:x}")


def marker_at(markers: dict[int, tuple[str, str]], base: int, rva: int) -> str:
    entry = markers.get(base + rva)
    if entry is None:
        return "NONE"
    kind = entry[0]
    if kind == "LIBRARY":
        return "LIBRARY"
    if kind in ("FUNCTION", "STUB"):
        return "PROJECT"
    return "NONE"


def module_row(module: dict, markers: dict[int, tuple[str, str]], base: int) -> tuple[dict, dict]:
    """Return (CSV row, per-module split) for one module."""
    name = module["module"]
    functions = [f for f in module["functions"] if f.get("real_bytes", 0) > 0]
    total = sum(f.get("total_real_bytes", 0) for f in functions)

    project = library = unclassified = 0
    project_rows: list[tuple[int, str]] = []
    for f in functions:
        kind = marker_at(markers, base, f["ref_rva"])
        value = f.get("total_real_bytes", 0)
        if kind == "LIBRARY":
            library += value
        elif kind == "PROJECT":
            project += value
            project_rows.append((value, f.get("name", "")))
        else:
            unclassified += value

    # Reference-confirmed paired subset: each paired+different reference row
    # contributes its our-side mate's total_real_bytes.
    ourfn: dict[int, dict] = {}
    for f in functions:
        old = ourfn.get(f["ref_rva"])
        if old is None or f.get("total_real_bytes", 0) > old.get("total_real_bytes", 0):
            ourfn[f["ref_rva"]] = f
    paired_project = paired_library = 0
    for ref in module["reference_functions"]:
        if ref.get("status") != "paired+different":
            continue
        kind = marker_at(markers, base, ref["rva"])
        if kind not in ("PROJECT", "LIBRARY"):
            continue
        mate = ourfn.get(ref["rva"])
        value = mate.get("total_real_bytes", 0) if mate else ref.get("real_bytes", 0)
        if kind == "LIBRARY":
            paired_library += value
        else:
            paired_project += value

    project_rows.sort(key=lambda item: (-item[0], item[1]))
    top_name, top_bytes = ("", 0)
    if total > 0 and project_rows and module["verdict"] != "pointer-only":
        top_bytes, top_name = project_rows[0]

    row = {
        "module": name,
        "verdict": module["verdict"],
        "text_ref_vsize": module["text_ref_size"],
        "text_our_vsize": module["text_our_size"],
        "text_real": module["text_real"],
        "text_pointer": module["text_pointer"],
        "real_total": module["real_total"],
        "missing_bytes": module["missing_bytes"],
        "extra_functions": module["extra_functions"],
        "extra_bytes": module["extra_bytes"],
        "total_real_bytes": total,
        "map_correction_bytes": 0,
        "total_real_corrected": total,
        "project_total": project,
        "library_total": library,
        "unclassified_total": unclassified,
        "paired_project_total": paired_project,
        "paired_library_total": paired_library,
        "identical_functions/total": f"{module['identical']}/{len(module['functions'])}",
        "top_project_function": top_name,
        "top_project_bytes": top_bytes,
        "rdata_real": module["rdata_real"],
        "rdata_reorder_same_strings": RDATA_REORDER.get(name, ""),
    }
    split = {
        "module": name,
        "verdict": module["verdict"],
        "total_real": total,
        "rows": len(functions),
        "text_real": module["text_real"],
        "project": project,
        "library": library,
        "unclassified": unclassified,
        "holes": module["missing_bytes"],
        "extra_fns": module["extra_functions"],
        "extra": module["extra_bytes"],
    }
    return row, split


def build() -> tuple[list[dict], list[dict]]:
    import json

    payload = json.loads(AUDIT.read_text(encoding="utf-8"))
    rows: list[dict] = []
    splits: list[dict] = []
    for module in payload["modules"]:
        markers = load_markers(module["module"])
        base = image_base(module["ref_path"])
        row, split = module_row(module, markers, base)
        rows.append(row)
        splits.append(split)
    rows.sort(key=lambda row: row["module"])
    splits.sort(key=lambda row: row["module"])
    return rows, splits


def csv_text(rows: list[dict]) -> str:
    out = io.StringIO()
    writer = csv.DictWriter(out, fieldnames=list(rows[0].keys()), lineterminator="\n")
    writer.writeheader()
    writer.writerows(rows)
    return out.getvalue()


def print_split(splits: list[dict]) -> None:
    fields = ["module", "verdict", "total_real", "rows", "text_real", "project",
              "library", "unclassified", "holes", "extra_fns", "extra"]
    print("\t".join(fields))
    for split in splits:
        print("\t".join(str(split[field]) for field in fields))
    totals = {field: sum(row[field] for row in splits) for field in fields[2:]}
    print("\t".join(["TOTAL", ""] + [str(totals[field]) for field in fields[2:]]))


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true",
                        help="compare the re-derived CSV with the committed file")
    args = parser.parse_args()

    rows, splits = build()
    text = csv_text(rows)
    if args.check:
        committed = CSV_PATH.read_text(encoding="utf-8")
        if committed == text:
            print(f"{CSV_PATH.relative_to(ROOT)}: OK ({len(rows)} modules)")
            return 0
        committed_lines = committed.splitlines()
        derived_lines = text.splitlines()
        for index, (old, new) in enumerate(zip(committed_lines, derived_lines), 1):
            if old != new:
                print(f"first difference at line {index}:\n  committed: {old}\n  derived:   {new}")
                break
        else:
            print(f"line count differs: committed {len(committed_lines)}, derived {len(derived_lines)}")
        return 1

    CSV_PATH.write_text(text, encoding="utf-8", newline="")
    print(f"wrote {CSV_PATH.relative_to(ROOT)} ({len(rows)} modules)")
    print_split(splits)
    return 0


if __name__ == "__main__":
    sys.exit(main())
