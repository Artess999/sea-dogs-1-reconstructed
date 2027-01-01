#!/usr/bin/env python3
"""Run clang-tidy or emit compile_commands.json for the VC6 C++ targets.

clang-tidy is resolved from SD1_CLANG_TIDY, PATH, then the Visual Studio LLVM
installation (or C:\\Program Files\\LLVM).  Target defines and include paths
come from tools/recon/targets.json so the same flags work for every module.

Usage::

    python tools/recon/clang_tidy.py --target TOUCH
    python tools/recon/clang_tidy.py --target TOUCH --fix
    python tools/recon/clang_tidy.py --staged --warnings-as-errors
    python tools/recon/clang_tidy.py --compile-commands
"""

from __future__ import annotations

import argparse
import json
import os
import re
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
CPP_SUFFIXES = {".c", ".cc", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".hxx"}
HEADER_SUFFIXES = {".h", ".hh", ".hpp", ".hxx"}
SKIP_PARTS = {"BUILD", "TOOLCHAIN"}
BASE_DEFINES = ("WIN32", "NDEBUG", "_WINDOWS", "_MBCS")
INCLUDE_RE = re.compile(r'^\s*#\s*include\s*"([^"]+)"')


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


def is_source_target(rel: str) -> bool:
    path = rel.replace("\\", "/")
    parts = path.split("/")
    if len(parts) < 2 or parts[0] != "sd1_source":
        return False
    if Path(path).suffix.lower() not in CPP_SUFFIXES:
        return False
    return not any(part in SKIP_PARTS for part in parts[1:])


def git(root: Path, *args: str) -> bytes:
    proc = subprocess.run(
        ["git", *args],
        cwd=root,
        capture_output=True,
        check=False,
    )
    if proc.returncode != 0:
        raise RuntimeError(
            f"git {' '.join(args)} failed: "
            + proc.stderr.decode("utf-8", "replace").strip()
        )
    return proc.stdout


def staged_source_files(root: Path) -> list[str]:
    out = git(
        root,
        "diff",
        "--cached",
        "--name-only",
        "-z",
        "--diff-filter=ACMR",
    )
    files: list[str] = []
    for raw in out.split(b"\0"):
        if not raw:
            continue
        rel = raw.decode("utf-8", "replace").replace("\\", "/")
        if is_source_target(rel):
            files.append(rel)
    return files


def target_for_source(rel: str, targets: dict[str, dict]) -> str | None:
    parts = rel.replace("\\", "/").split("/")
    if len(parts) < 3 or parts[0] != "sd1_source":
        return None
    module = parts[1]
    for name in targets:
        if name.lower() == module.lower():
            return name
    return None


def project_source_files(root: Path) -> list[str]:
    files: list[str] = []
    for path in (root / SOURCE_ROOT).rglob("*"):
        if not path.is_file():
            continue
        rel = path.relative_to(root).as_posix()
        if is_source_target(rel):
            files.append(rel)
    return sorted(files)


def resolve_quoted_include(root: Path, importer_rel: str, include_name: str) -> str | None:
    root_resolved = root.resolve()
    candidates = [
        (root / importer_rel).parent / include_name.replace("\\", "/"),
        root / SOURCE_ROOT / "COMMON_H" / include_name.replace("\\", "/"),
        root / SOURCE_ROOT / include_name.replace("\\", "/"),
    ]
    for candidate in candidates:
        resolved = candidate.resolve()
        if not resolved.is_file():
            continue
        try:
            rel = resolved.relative_to(root_resolved).as_posix()
        except ValueError:
            return None
        if is_source_target(rel):
            return rel
    return None


def build_importers(root: Path) -> dict[str, list[str]]:
    importers: dict[str, list[str]] = {}
    for rel in project_source_files(root):
        try:
            text = (root / rel).read_text(encoding="latin-1")
        except OSError:
            continue
        for line in text.splitlines():
            match = INCLUDE_RE.match(line)
            if not match:
                continue
            included = resolve_quoted_include(root, rel, match.group(1))
            if included:
                importers.setdefault(included, []).append(rel)
    return importers


def consumer_source(rel: str, importers: dict[str, list[str]]) -> str | None:
    seen = {rel}
    queue = [rel]
    while queue:
        current = queue.pop(0)
        for importer in sorted(importers.get(current, [])):
            if importer in seen:
                continue
            seen.add(importer)
            if Path(importer).suffix.lower() == ".cpp":
                return importer
            queue.append(importer)
    return None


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
    warnings_as_errors: bool = False,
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
            if warnings_as_errors:
                cmd.append("--warnings-as-errors=*")
            cmd.append("--")
            cmd.extend(target_args)
            proc = subprocess.run(cmd, cwd=root, check=False)
            if proc.returncode != 0:
                print(f"clang-tidy: {path.relative_to(root)} failed", file=sys.stderr)
                failed = True
    return 1 if failed else 0


def run_clang_tidy_staged(
    root: Path,
    clang_tidy: str,
    targets: dict[str, dict],
    *,
    checks: str | None = None,
    warnings_as_errors: bool = False,
) -> int:
    config = root / ".clang-tidy"
    base_entry = {"defines": list(BASE_DEFINES)}
    staged = staged_source_files(root)
    if not staged:
        return 0
    importers: dict[str, list[str]] = {}
    has_headers = any(Path(rel).suffix.lower() in HEADER_SUFFIXES for rel in staged)
    if has_headers:
        importers = build_importers(root)

    lint_targets: list[tuple[str, str]] = []
    seen_targets: set[str] = set()
    for rel in staged:
        lint_rel = rel
        if Path(rel).suffix.lower() in HEADER_SUFFIXES:
            consumer = consumer_source(rel, importers)
            if consumer:
                lint_rel = consumer
        if lint_rel in seen_targets:
            continue
        seen_targets.add(lint_rel)
        lint_targets.append((rel, lint_rel))

    failed = False
    for original_rel, rel in lint_targets:
        target = target_for_source(rel, targets)
        entry = targets[target] if target else base_entry
        path = root / rel
        cmd = [clang_tidy, str(path)]
        if config.is_file():
            cmd.append(f"--config-file={config}")
        if checks:
            cmd.append(f"--checks={checks}")
        if warnings_as_errors:
            cmd.append("--warnings-as-errors=*")
        cmd.append("--")
        target_args = compiler_arguments(root, entry)
        if rel == original_rel and Path(rel).suffix.lower() in HEADER_SUFFIXES:
            target_args = ["-include", "windows.h", *target_args]
        cmd.extend(target_args)
        proc = subprocess.run(cmd, cwd=root, check=False)
        if proc.returncode != 0:
            print(f"clang-tidy: {rel} failed", file=sys.stderr)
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
        "--staged",
        action="store_true",
        help="lint staged C/C++ files under sd1_source/ (pre-commit mode)",
    )
    parser.add_argument(
        "--warnings-as-errors",
        action="store_true",
        help="treat clang-tidy warnings as errors",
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

    if args.staged and args.compile_commands:
        parser.error("--staged and --compile-commands are mutually exclusive")
    if args.staged and args.target:
        parser.error("--staged cannot be combined with --target")
    if args.staged and args.fix:
        parser.error("--staged cannot be combined with --fix")

    root = ROOT
    try:
        targets = load_targets(root)
        if args.compile_commands:
            selected = parse_target_names(args.target, targets) if args.target else list(targets)
        elif args.staged:
            selected = []
        else:
            if not args.target:
                parser.error("--target is required unless --staged or --compile-commands is used")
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
    if args.staged:
        return run_clang_tidy_staged(
            root,
            clang_tidy,
            targets,
            checks=args.checks,
            warnings_as_errors=args.warnings_as_errors,
        )
    return run_clang_tidy(
        root,
        clang_tidy,
        selected,
        targets,
        fix=args.fix,
        checks=args.checks,
        warnings_as_errors=args.warnings_as_errors,
    )


if __name__ == "__main__":
    raise SystemExit(main())
