"""Inventory source-file variants across the available trees.

Records path, tree, size, mtime, sha1, encoding and whether the file predates
the DMC build (2007-05-17). Also lists ref source basenames missing from every
tree. Used to decide which later-branch file is a DMC-era candidate.
"""

from __future__ import annotations

import argparse
import csv
import datetime as dt
import hashlib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

TREES = {
    "K3": ROOT / "k3_source",
    "Return": Path(r"E:\sea-dogs-sources\eddy_files\Sources\k3_source"),
    "CoAS": Path(r"E:\sea-dogs-sources\eddy_files\Sources\k3_source_addon"),
    "CoAS_base": Path(r"E:\sea-dogs-sources\eddy_files\Sources\k3_source_addon_base"),
    "coas_engine": Path(r"E:\sea-dogs-sources\coas_engine"),
    "DriveV2_2003": Path(r"E:\sea-dogs-sources\DRIVE_V2_LAST_VERSION\DRIVE_V2"),
}

# Trees whose files kept the original mtime.
ORIGINAL_DATES = {"Return", "CoAS", "CoAS_base", "DriveV2_2003"}
DMC_DATE = dt.datetime(2007, 5, 17, 23, 59, 59)
EXTS = {".cpp", ".c", ".cxx", ".cc", ".h", ".hpp", ".inl", ".rc", ".vcproj", ".sln"}
SKIP_DIRS = {"TOOLCHAIN", "BUILD", ".git", "Release", "Debug", "__pycache__"}
SKIP_NAMES = {"build_all.ps1", "building.md"}


def encoding_of(data: bytes) -> str:
    if data.startswith(b"\xef\xbb\xbf"):
        return "utf8-bom"
    if data.startswith(b"\xff\xfe") or data.startswith(b"\xfe\xff"):
        return "utf16-bom"
    if not any(b >= 0x80 for b in data):
        return "ascii"
    try:
        data.decode("utf-8")
        return "utf8"
    except UnicodeDecodeError:
        try:
            data.decode("cp1251")
            return "cp1251"
        except UnicodeDecodeError:
            return "other"


def walk(tree: Path):
    for path in tree.rglob("*"):
        if not path.is_file() or path.suffix.lower() not in EXTS:
            continue
        rel = path.relative_to(tree)
        parts = [part.lower() for part in rel.parts]
        # ENGINE/program holds game scripts, not compiled sources.
        if len(parts) >= 2 and parts[0] == "engine" and parts[1] == "program":
            continue
        if any(part in SKIP_DIRS for part in rel.parts):
            continue
        if rel.name.lower() in SKIP_NAMES:
            continue
        yield path, rel


def ref_source_names(ref: Path) -> set[str]:
    names: set[str] = set()
    targets = sorted((ref / "Modules").glob("*.dll"))
    if (ref / "ENGINE.exe").exists():
        targets.append(ref / "ENGINE.exe")
    for path in targets:
        data = path.read_bytes()
        for match in re.finditer(rb"[\x20-\x7e]{4,200}", data):
            text = match.group().decode("ascii").strip()
            if not re.search(r"\.(cpp|h|inl)\b", text, re.I):
                continue
            if re.search(r"(?i)(vs70builds|crt\\|i386\\)", text):
                continue
            base = text.replace("/", "\\").rsplit("\\", 1)[-1]
            if re.fullmatch(r"[A-Za-z0-9_.\-]+\.(cpp|h|inl)", base, re.I):
                names.add(base.lower())
    return names


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--out", type=Path, default=ROOT / "reports" / "provenance.csv")
    parser.add_argument("--missing-out", type=Path, default=ROOT / "reports" / "provenance_missing.txt")
    parser.add_argument("--ref", type=Path, default=ROOT / "ref")
    args = parser.parse_args()

    rows = []
    tree_names: dict[str, set[str]] = {}
    for tree_name, tree in TREES.items():
        if not tree.is_dir():
            print(f"skip missing tree: {tree_name} ({tree})", file=sys.stderr)
            continue
        tree_names[tree_name] = set()
        for path, rel in walk(tree):
            data = path.read_bytes()
            mtime = path.stat().st_mtime
            when = dt.datetime.fromtimestamp(mtime)
            if tree_name in ORIGINAL_DATES:
                era = "yes" if when <= DMC_DATE else "no"
            else:
                era = "unknown"
            rel_str = str(rel).replace("\\", "/")
            tree_names[tree_name].add(rel.name.lower())
            rows.append(
                {
                    "relpath": rel_str,
                    "tree": tree_name,
                    "size": len(data),
                    "mtime": when.strftime("%Y-%m-%d %H:%M:%S"),
                    "sha1": hashlib.sha1(data).hexdigest(),
                    "encoding": encoding_of(data),
                    "is_dmc_era": era,
                    "note": "",
                }
            )

    rows.sort(key=lambda r: (r["relpath"].lower(), r["tree"]))
    args.out.parent.mkdir(parents=True, exist_ok=True)
    with args.out.open("w", newline="", encoding="utf-8") as handle:
        writer = csv.DictWriter(handle, fieldnames=list(rows[0].keys()))
        writer.writeheader()
        writer.writerows(rows)

    missing = sorted(ref_source_names(args.ref) - set().union(*tree_names.values()))
    args.missing_out.parent.mkdir(parents=True, exist_ok=True)
    args.missing_out.write_text("\n".join(missing) + ("\n" if missing else ""), encoding="utf-8")

    print(f"wrote {args.out}: {len(rows)} rows, {len(tree_names)} trees")
    print(f"missing from all trees: {len(missing)} -> {args.missing_out}")
    for name in missing:
        print(f"  {name}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
