#!/usr/bin/env python3
"""Build the VC6 analysis output (DLL/EXE + PDB) for one target.

VC6 needs ``/Zi`` at compile time and ``/DEBUG`` at link time, so unlike the
DMC reccmp ``build_debug.py`` this recompiles.  The accepted output is linked
from its own objects without ``/DEBUG``; the analysis output uses the same
sources with ``/Zi`` and ``/DEBUG``.

    python tools/reccmp/build_debug_vc6.py --target TOUCH

The script then checks that both images have the same ``.text`` size, which is
the cheap guard against a stale object or a different flag set.
"""

from __future__ import annotations

import argparse
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BUILD = ROOT / "sd1_source" / "BUILD"


def sections(path: Path) -> dict[str, tuple[int, int]]:
    data = path.read_bytes()
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    count = struct.unpack_from("<H", data, pe + 6)[0]
    opt_size = struct.unpack_from("<H", data, pe + 20)[0]
    at = pe + 24 + opt_size
    out: dict[str, tuple[int, int]] = {}
    for _ in range(count):
        name = data[at:at + 8].rstrip(b"\x00").decode("latin-1")
        vsize, _va, rsize, _rptr = struct.unpack_from("<IIII", data, at + 8)
        out[name] = (vsize, rsize)
        at += 40
    return out


def target_paths(target: str, filename: str) -> tuple[Path, Path, Path, Path]:
    base = BUILD / target
    stem = Path(filename).stem
    ext = Path(filename).suffix
    return (
        base / "accepted" / filename,
        base / "analysis" / filename,
        base / "analysis" / f"{stem}.pdb",
        base / "analysis" / f"{stem}.map",
    )


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--target", required=True)
    parser.add_argument("--filename", help="output filename (default from targets.json)")
    parser.add_argument("--skip-build", action="store_true")
    args = parser.parse_args(argv)

    table_path = ROOT / "tools" / "recon" / "targets.json"
    if args.filename:
        filename = args.filename
    else:
        import json

        table = json.loads(table_path.read_text(encoding="utf-8"))
        if args.target not in table:
            raise SystemExit(f"unknown target {args.target}")
        filename = table[args.target]["filename"]

    if not args.skip_build:
        script = ROOT / "tools" / "recon" / "build.ps1"
        proc = subprocess.run(
            ["powershell", "-ExecutionPolicy", "Bypass", "-File", str(script),
             "-Target", args.target, "-Phase", "analysis"],
            cwd=ROOT,
        )
        if proc.returncode != 0:
            raise SystemExit(proc.returncode)

    accepted, analysis, pdb, _map = target_paths(args.target, filename)
    if not analysis.exists():
        raise SystemExit(f"analysis output missing: {analysis}")
    if not pdb.exists():
        raise SystemExit(f"analysis PDB missing: {pdb}")
    if accepted.exists():
        a = sections(accepted).get(".text")
        d = sections(analysis).get(".text")
        if a and d and a[0] != d[0]:
            raise SystemExit(
                f".text size differs: accepted {a[0]:#x} vs analysis {d[0]:#x}; "
                "the analysis build is not instruction-identical"
            )
        print(f".text {d[0]:#x} bytes on both sides")
    print(f"analysis: {analysis}")
    print(f"pdb: {pdb}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
