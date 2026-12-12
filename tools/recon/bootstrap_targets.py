#!/usr/bin/env python3
"""Bootstrap the target table and the three reccmp YAML files.

Run once from the repository root:

    python tools/recon/bootstrap_targets.py

Writes:

* ``tools/recon/targets.json`` - the build table (kept by hand afterwards);
* ``reccmp-project.yml``        - committed; filename, source root, sha256;
* ``reccmp-user.yml``           - local; reference paths;
* ``reccmp-build.yml``          - local; analysis build paths.

The YAML files are maintained by hand after this initial pass.
"""

from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
REF = ROOT / "ref"
BUILD = ROOT / "sd1_source" / "BUILD"

DLL_DEFINES = ["WIN32", "NDEBUG", "_WINDOWS", "_MBCS", "_USRDLL"]
EXE_DEFINES = ["WIN32", "NDEBUG", "_WINDOWS", "_MBCS"]
DEFAULT_LIBS = [
    "kernel32.lib", "user32.lib", "gdi32.lib", "winspool.lib", "comdlg32.lib",
    "advapi32.lib", "shell32.lib", "ole32.lib", "oleaut32.lib", "uuid.lib",
    "odbc32.lib", "odbccp32.lib",
]


def targets() -> list[dict]:
    rows = []
    for path in sorted((REF / "MODULES").glob("*.dll"), key=lambda p: p.stem.lower()):
        rows.append(
            {
                "name": path.stem,
                "kind": "dll",
                "filename": path.name,
                "defines": DLL_DEFINES + [f"{path.stem.upper()}_EXPORTS"],
                "libs": [],
            }
        )
    engine = REF / "ENGINE.exe"
    if engine.exists():
        rows.append(
            {
                "name": "ENGINE",
                "kind": "exe",
                "filename": engine.name,
                "defines": EXE_DEFINES,
                "libs": ["comctl32.lib"],
            }
        )
    return rows


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as fh:
        for chunk in iter(lambda: fh.read(1 << 20), b""):
            digest.update(chunk)
    return digest.hexdigest()


def write_targets(rows: list[dict], force: bool) -> None:
    out = ROOT / "tools" / "recon" / "targets.json"
    if out.exists() and not force:
        print(f"kept {out} (use --force to rewrite)")
        return
    data = {}
    for row in rows:
        data[row["name"]] = {
            "kind": row["kind"],
            "filename": row["filename"],
            "defines": row["defines"],
            "libs": row["libs"],
            "cflags": [],
            "ldflags": [],
        }
    out.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
    print(f"wrote {out}")


def write_project(rows: list[dict]) -> None:
    lines = [
        "# reccmp project file - committed. Generated once by bootstrap_targets.py.",
        "targets:",
    ]
    for row in rows:
        ref = REF / ("ENGINE.exe" if row["kind"] == "exe" else Path("MODULES") / row["filename"])
        lines += [
            f"  {row['name']}:",
            f"    filename: {row['filename']}",
            "    source-root: reccmp/annotations",
            "    encoding: utf-8",
            "    hash:",
            f"      sha256: {sha256(ref)}",
        ]
    (ROOT / "reccmp-project.yml").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("wrote reccmp-project.yml")


def write_local(rows: list[dict]) -> None:
    user = ["# Local: where the original binaries are.", "targets:"]
    build = ["# Local: where the analysis (debug) builds are.", f"project: {ROOT.as_posix()}", "targets:"]
    for row in rows:
        ref = (REF / row["filename"]) if row["kind"] == "exe" else (REF / "MODULES" / row["filename"])
        ext = ".exe" if row["kind"] == "exe" else ".dll"
        stem = row["filename"][: -len(ext)]
        user += [f"  {row['name']}:", f"    path: {ref.as_posix()}"]
        build += [
            f"  {row['name']}:",
            f"    path: {(BUILD / row['name'] / 'analysis' / row['filename']).as_posix()}",
            f"    pdb: {(BUILD / row['name'] / 'analysis' / (stem + '.pdb')).as_posix()}",
        ]
    (ROOT / "reccmp-user.yml").write_text("\n".join(user) + "\n", encoding="utf-8")
    (ROOT / "reccmp-build.yml").write_text("\n".join(build) + "\n", encoding="utf-8")
    print("wrote reccmp-user.yml and reccmp-build.yml (local)")


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--force", action="store_true", help="rewrite targets.json")
    args = parser.parse_args(argv)
    rows = targets()
    write_targets(rows, args.force)
    write_project(rows)
    write_local(rows)
    print(f"{len(rows)} targets")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
