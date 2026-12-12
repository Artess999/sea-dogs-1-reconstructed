"""Greedy per-file DMC-era source search for one module.

For every source file in the module, try the same-named file from a later
tree when its mtime predates the DMC build (2007-05-17). Rebuild and compare;
keep a replacement only when the module score grows. Byte copies preserve
cp1251. This is a search helper, not a substitute for ref-based reconstruction.

Example:
    python tools/recon/search_files.py --module DIALOG --trees Return,CoAS
"""

from __future__ import annotations

import argparse
import datetime as dt
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DMC_DATE = dt.datetime(2007, 5, 17, 23, 59, 59)
TREES = {
    "Return": Path(r"E:\sea-dogs-sources\eddy_files\Sources\k3_source"),
    "CoAS": Path(r"E:\sea-dogs-sources\eddy_files\Sources\k3_source_addon"),
    "CoAS_base": Path(r"E:\sea-dogs-sources\eddy_files\Sources\k3_source_addon_base"),
}
EXTS = {".cpp", ".c", ".h", ".hpp", ".inl"}


def score(module: str, ref: Path, build_root: Path) -> float | None:
    result = subprocess.run(
        [sys.executable, str(ROOT / "tools/recon/compare.py"), "--ref", str(ref),
         "--ours", str(build_root), "--module", module],
        capture_output=True, text=True,
    )
    for line in result.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 2 and parts[0].lower() == module.lower():
            try:
                return float(parts[1])
            except ValueError:
                return None
    return None


def build(module: str, build_root: Path, config: str, pdb_map: Path) -> bool:
    result = subprocess.run(
        ["pwsh", "-File", "tools/build_all.ps1", "-Project", module,
         "-Configuration", config, "-Rebuild", "-Map", "-PdbPathMap", str(pdb_map)],
        cwd=build_root, capture_output=True, text=True,
    )
    if result.returncode != 0:
        tail = (result.stdout + result.stderr).splitlines()[-8:]
        print("    build failed: " + " | ".join(tail))
    return result.returncode == 0


def module_dir(repo: Path, module: str) -> Path | None:
    want = module.lower()
    for child in repo.iterdir():
        if child.is_dir() and child.name.lower() == want:
            return child
    return None


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--module", required=True)
    parser.add_argument("--trees", default="Return,CoAS,CoAS_base")
    parser.add_argument("--repo", type=Path, default=ROOT / "k3_source")
    parser.add_argument("--ref", type=Path, default=ROOT / "ref")
    parser.add_argument("--build-root", type=Path, default=Path(r"D:\work\k3\drive_v2"))
    parser.add_argument("--pdb-map", type=Path, default=ROOT / "tools/recon/ref_pdb_paths.json")
    parser.add_argument("--config", default="Release|Win32")
    parser.add_argument("--include-late", action="store_true",
                        help="also try variants modified after the DMC build date")
    parser.add_argument("--only", default=None,
                        help="fnmatch pattern for relative paths, e.g. '*.cpp' or 'sea/*'")
    args = parser.parse_args()

    src = module_dir(args.repo, args.module)
    if src is None:
        raise SystemExit(f"module dir not found: {args.module}")
    current = score(args.module, args.ref, args.build_root)
    if current is None:
        raise SystemExit(f"module is not built: {args.module}")
    print(f"{args.module}: start {current:.3f}")

    kept: list[str] = []
    for name in args.trees.split(","):
        tree = TREES.get(name)
        if tree is None:
            print(f"  skip unknown tree: {name}")
            continue
        cand_root = tree / src.relative_to(args.repo)
        if not cand_root.is_dir():
            print(f"  skip {name}: no matching dir {cand_root}")
            continue
        for path in sorted(src.rglob("*")):
            if not path.is_file() or path.suffix.lower() not in EXTS:
                continue
            rel = path.relative_to(src)
            # ENGINE/program contains game scripts, not compiled sources.
            if rel.parts and rel.parts[0].lower() == "program":
                continue
            if args.only:
                from fnmatch import fnmatch
                if not fnmatch(str(rel).replace("\\", "/"), args.only):
                    continue
            cand = cand_root / rel
            if not cand.exists():
                continue
            when = dt.datetime.fromtimestamp(cand.stat().st_mtime)
            if not args.include_late and when > DMC_DATE:
                continue
            old = path.read_bytes()
            new = cand.read_bytes()
            if old == new:
                continue
            path.write_bytes(new)
            if not build(args.module, args.build_root, args.config, args.pdb_map):
                path.write_bytes(old)
                continue
            got = score(args.module, args.ref, args.build_root)
            if got is not None and got > current + 1e-9:
                print(f"  + {name}/{rel}: {current:.3f} -> {got:.3f}")
                current = got
                kept.append(f"{name}/{rel}")
            else:
                path.write_bytes(old)
    print(f"{args.module}: final {current:.3f}; kept {len(kept)}")
    for item in kept:
        print(f"  {item}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
