#!/usr/bin/env python3
"""Run clang-tidy or emit compile_commands.json for the VC6 C++ targets.

clang-tidy is resolved from SD1_CLANG_TIDY, PATH, then the Visual Studio LLVM
installation (or C:\\Program Files\\LLVM).  Target defines and include paths
come from tools/recon/targets.json so the same flags work for every module.

Usage::

    python tools/recon/clang_tidy.py --target TOUCH
    python tools/recon/clang_tidy.py --target TOUCH --fix
    python tools/recon/clang_tidy.py --compile-commands
"""

from __future__ import annotations

import argparse
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TARGETS_JSON = Path("tools") / "recon" / "targets.json"
SOURCE_ROOT = Path("sd1_source")
COMPILE_COMMANDS_DEFAULT = SOURCE_ROOT / "BUILD" / "compile_commands.json"
INCLUDE_DIRS = (
    SOURCE_ROOT / "COMMON_H",
    SOURCE_ROOT,
)
CLANG_COMPAT_DIR = SOURCE_ROOT / "BUILD" / "clang_compat"
OCIDL_HEADER = SOURCE_ROOT / "TOOLCHAIN" / "vc6-sp3" / "VC98" / "INCLUDE" / "ocidl.h"
OCIDL_BROKEN_TYPEDEF = "typedef __RPC_FAR *LPFONTEVENTS;"
OCIDL_FIXED_TYPEDEF = "typedef int __RPC_FAR *LPFONTEVENTS;"
SYSTEM_INCLUDE_DIRS = (
    SOURCE_ROOT / "TOOLCHAIN" / "DX81SDK" / "include",
    SOURCE_ROOT / "TOOLCHAIN" / "vc6-sp3" / "VC98" / "INCLUDE",
)
COMMON_COMPILER_ARGS = (
    "--target=i686-pc-windows-msvc",
    "-fms-extensions",
    "-x",
    "c++",
    "-std=c++03",
)


def load_targets(root: Path) -> dict[str, dict]:
    data = json.loads((root / TARGETS_JSON).read_text(encoding="utf-8"))
    if not isinstance(data, dict) or not data:
        raise ValueError(f"{root / TARGETS_JSON}: target table must be a non-empty object")
    return data


def parse_target_names(values: list[str], targets: dict[str, dict]) -> list[str]:
    by_lower = {name.lower(): name for name in targets}
    result: list[str] = []
    for value in values:
        for part in value.split(","):
            requested = part.strip()
            if not requested:
                continue
            if requested.lower() == "all":
                for name in targets:
                    if name not in result:
                        result.append(name)
                continue
            canonical = by_lower.get(requested.lower())
            if canonical is None:
                raise KeyError(f"unknown target {requested!r}")
            if canonical not in result:
                result.append(canonical)
    return result


def prepare_compat_headers(root: Path) -> None:
    source = root / OCIDL_HEADER
    if not source.is_file():
        return
    text = source.read_bytes().decode("latin-1")
    if OCIDL_BROKEN_TYPEDEF not in text:
        return
    data = text.replace(OCIDL_BROKEN_TYPEDEF, OCIDL_FIXED_TYPEDEF).encode("latin-1")
    destination = root / CLANG_COMPAT_DIR / "ocidl.h"
    if destination.is_file() and destination.read_bytes() == data:
        return
    destination.parent.mkdir(parents=True, exist_ok=True)
    try:
        destination.write_bytes(data)
    except PermissionError:
        if not (destination.is_file() and destination.read_bytes() == data):
            raise


def compiler_arguments(root: Path, entry: dict) -> list[str]:
    args = list(COMMON_COMPILER_ARGS)
    for rel in INCLUDE_DIRS:
        args.extend(["-I", str(root / rel)])
    args.extend(["-I", str(root / CLANG_COMPAT_DIR)])
    for rel in SYSTEM_INCLUDE_DIRS:
        args.extend(["-isystem", str(root / rel)])
    for define in entry.get("defines", []):
        args.append(f"-D{define}")
    return args


def target_sources(root: Path, target: str) -> list[Path]:
    source_dir = root / SOURCE_ROOT / target
    return sorted(source_dir.glob("*.cpp"))


def compile_commands(root: Path, target_names: list[str], targets: dict[str, dict]) -> list[dict]:
    entries: list[dict] = []
    for target in target_names:
        entry = targets[target]
        source_dir = root / SOURCE_ROOT / target
        target_args = compiler_arguments(root, entry)
        for path in target_sources(root, target):
            command = ["clang++", *target_args, "-c", str(path)]
            entries.append(
                {
                    "directory": str(source_dir),
                    "arguments": command,
                    "file": str(path),
                }
            )
    return entries


def write_compile_commands(root: Path, path: Path, entries: list[dict]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(entries, indent=2) + "\n", encoding="utf-8")


def find_clang_tidy() -> str | None:
    override = os.environ.get("SD1_CLANG_TIDY")
    if override:
        candidate = Path(override)
        if candidate.is_file():
            return str(candidate)
        found = shutil.which(override)
        if found:
            return found
        raise RuntimeError(f"SD1_CLANG_TIDY points to a missing executable: {override}")

    for name in ("clang-tidy", "clang-tidy.exe"):
        found = shutil.which(name)
        if found:
            return found

    if os.name == "nt":
        bases = [
            os.environ.get("ProgramFiles"),
            os.environ.get("ProgramFiles(x86)"),
            os.environ.get("LOCALAPPDATA"),
        ]
        candidates: list[Path] = []
        is_arm = os.environ.get("PROCESSOR_ARCHITECTURE", "").lower().startswith("arm")
        for base in bases:
            if not base:
                continue
            base_path = Path(base)
            candidates.extend(
                base_path.glob("Microsoft Visual Studio/*/*/VC/Tools/Llvm/*/bin/clang-tidy.exe")
            )
            candidates.extend(base_path.glob("LLVM/bin/clang-tidy.exe"))

        def rank(candidate: Path) -> tuple[int, str]:
            parts = [part.lower() for part in candidate.parts]
            if "arm64" in parts:
                return (0 if is_arm else 3, str(candidate))
            if "x64" in parts:
                return (1, str(candidate))
            if "x86" in parts:
                return (2, str(candidate))
            return (4, str(candidate))

        for candidate in sorted(candidates, key=rank):
            if candidate.is_file() and (is_arm or "arm64" not in
                                        [part.lower() for part in candidate.parts]):
                return str(candidate)
    return None


def check_toolchain_headers(root: Path) -> None:
    missing = [str(root / rel) for rel in SYSTEM_INCLUDE_DIRS if not (root / rel).is_dir()]
    if missing:
        raise RuntimeError("missing toolchain headers: " + ", ".join(missing))


def run_clang_tidy(
    root: Path,
    clang_tidy: str,
    target_names: list[str],
    targets: dict[str, dict],
    *,
    fix: bool = False,
    checks: str | None = None,
) -> int:
    config = root / ".clang-tidy"
    failed = False
    for target in target_names:
        entry = targets[target]
        target_args = compiler_arguments(root, entry)
        for path in target_sources(root, target):
            cmd = [clang_tidy, str(path)]
            if config.is_file():
                cmd.append(f"--config-file={config}")
            if checks:
                cmd.append(f"--checks={checks}")
            if fix:
                cmd.append("--fix")
            cmd.append("--")
            cmd.extend(target_args)
            proc = subprocess.run(cmd, cwd=root, check=False)
            if proc.returncode != 0:
                print(f"clang-tidy: {path.relative_to(root)} failed", file=sys.stderr)
                failed = True
    return 1 if failed else 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument(
        "--target",
        action="append",
        default=[],
        help="target stem, comma-separated list, or 'all' (repeatable)",
    )
    parser.add_argument(
        "--fix",
        action="store_true",
        help="apply clang-tidy suggested fixes in place, including included headers",
    )
    parser.add_argument(
        "--checks",
        help="override the configured check filter",
    )
    parser.add_argument(
        "--compile-commands",
        action="store_true",
        help="write compile_commands.json for clangd/clang-tidy and exit",
    )
    parser.add_argument(
        "--compile-commands-output",
        type=Path,
        default=COMPILE_COMMANDS_DEFAULT,
        help="output path for --compile-commands (default: sd1_source/BUILD/compile_commands.json)",
    )
    args = parser.parse_args()

    root = ROOT
    try:
        targets = load_targets(root)
        if args.compile_commands:
            selected = parse_target_names(args.target, targets) if args.target else list(targets)
        else:
            if not args.target:
                parser.error("--target is required unless --compile-commands is used")
            selected = parse_target_names(args.target, targets)
    except (KeyError, ValueError) as exc:
        print(f"clang_tidy: {exc}", file=sys.stderr)
        return 2

    if args.compile_commands:
        output = args.compile_commands_output
        if not output.is_absolute():
            output = root / output
        prepare_compat_headers(root)
        entries = compile_commands(root, selected, targets)
        write_compile_commands(root, output, entries)
        print(f"clang-tidy: wrote {len(entries)} entries to {output}")
        return 0

    try:
        check_toolchain_headers(root)
        prepare_compat_headers(root)
        clang_tidy = find_clang_tidy()
    except RuntimeError as exc:
        print(f"clang-tidy: {exc}", file=sys.stderr)
        return 1
    if not clang_tidy:
        print(
            "clang-tidy: clang-tidy not found; install LLVM/Visual Studio "
            "or set SD1_CLANG_TIDY",
            file=sys.stderr,
        )
        return 1
    return run_clang_tidy(
        root,
        clang_tidy,
        selected,
        targets,
        fix=args.fix,
        checks=args.checks,
    )


if __name__ == "__main__":
    raise SystemExit(main())
