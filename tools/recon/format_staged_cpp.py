#!/usr/bin/env python3
"""Format staged C/C++ lines under sd1_source/ with clang-format.

The pre-commit hook runs this before the annotation lint and the reccmp report
refresh.  Only the staged line ranges (the hunks in ``git diff --cached``) are
formatted, so a one-line edit does not reformat an untouched file.  A new file
is formatted in full.

The formatter is resolved from ``SD1_CLANG_FORMAT``, then ``PATH``, then the
Visual Studio bundled LLVM installation (or ``C:\\Program Files\\LLVM``).

Formatted files are restaged by the hook.  When anything changed the script
exits 1 so the commit pauses: review the formatting, rebuild the affected
target if the analysis build is stale, and run the commit again.  Files with
unstaged edits are left alone and reported, because formatting them in the
working tree would otherwise stage those edits too.

Usage::

    python tools/recon/format_staged_cpp.py --staged
"""

from __future__ import annotations

import argparse
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

CPP_SUFFIXES = {".c", ".cc", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".hxx"}
SKIP_PARTS = {"BUILD", "TOOLCHAIN", "PROBE"}
HUNK_RE = re.compile(r"^@@ -\d+(?:,\d+)? \+(\d+)(?:,(\d+))? @@")


def repo_root() -> Path:
    """Return the working-tree root for the current directory."""
    proc = subprocess.run(
        ["git", "rev-parse", "--show-toplevel"],
        capture_output=True,
        text=True,
        check=False,
    )
    if proc.returncode != 0:
        raise RuntimeError(proc.stderr.strip() or "not inside a git repository")
    return Path(proc.stdout.strip())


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


def is_target(rel: str) -> bool:
    """True for game C/C++ sources that the formatter owns."""
    path = rel.replace("\\", "/")
    parts = path.split("/")
    if len(parts) < 2 or parts[0] != "sd1_source":
        return False
    if Path(path).suffix.lower() not in CPP_SUFFIXES:
        return False
    return not any(part in SKIP_PARTS for part in parts[1:])


def staged_cpp_files(root: Path) -> list[str]:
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
        if is_target(rel):
            files.append(rel)
    return files


def staged_ranges(root: Path, rel: str) -> list[tuple[int, int]]:
    """Return merged 1-based new-file line ranges from the staged diff."""
    out = git(
        root,
        "diff",
        "--cached",
        "--unified=0",
        "--no-color",
        "--no-ext-diff",
        "--",
        rel,
    )
    ranges: list[tuple[int, int]] = []
    for line in out.decode("utf-8", "replace").splitlines():
        match = HUNK_RE.match(line)
        if not match:
            continue
        start = int(match.group(1))
        count = int(match.group(2)) if match.group(2) is not None else 1
        if count <= 0:
            continue
        ranges.append((start, start + count - 1))
    merged: list[tuple[int, int]] = []
    for start, end in sorted(ranges):
        if merged and start <= merged[-1][1] + 1:
            merged[-1] = (merged[-1][0], max(merged[-1][1], end))
        else:
            merged.append((start, end))
    return merged


def has_unstaged_changes(root: Path, rel: str) -> bool:
    proc = subprocess.run(
        ["git", "diff", "--quiet", "--", rel],
        cwd=root,
        capture_output=True,
        check=False,
    )
    return proc.returncode != 0


def find_clang_format() -> str | None:
    override = os.environ.get("SD1_CLANG_FORMAT")
    if override:
        candidate = Path(override)
        if candidate.is_file():
            return str(candidate)
        found = shutil.which(override)
        if found:
            return found
        raise RuntimeError(
            f"SD1_CLANG_FORMAT points to a missing executable: {override}"
        )

    for name in ("clang-format", "clang-format.exe"):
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
                base_path.glob(
                    "Microsoft Visual Studio/*/*/VC/Tools/Llvm/*/bin/clang-format.exe"
                )
            )
            candidates.extend(
                base_path.glob("LLVM/bin/clang-format.exe")
            )
        # Prefer x64/x86 over ARM64 when VS installs both LLVM toolsets.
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


def format_staged(root: Path, clang_format: str, config: Path) -> list[str]:
    """Format staged ranges in place, restage changed files, return them."""
    style = "file:" + str(config.resolve()).replace("\\", "/")
    formatted: list[str] = []
    for rel in staged_cpp_files(root):
        ranges = staged_ranges(root, rel)
        if not ranges:
            continue
        if has_unstaged_changes(root, rel):
            print(
                f"pre-commit: {rel} has unstaged changes; skipping format",
                file=sys.stderr,
            )
            continue

        path = root / rel
        before = path.read_bytes()
        cmd = [clang_format, f"--style={style}"]
        cmd.extend(f"--lines={start}:{end}" for start, end in ranges)
        cmd.extend(["-i", str(path)])
        proc = subprocess.run(
            cmd,
            cwd=root,
            capture_output=True,
            text=True,
            check=False,
        )
        if proc.returncode != 0:
            detail = (proc.stderr or proc.stdout).strip()
            raise RuntimeError(f"clang-format failed for {rel}: {detail}")
        if path.read_bytes() != before:
            git(root, "add", "--", rel)
            formatted.append(rel)
    return formatted


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument(
        "--staged",
        action="store_true",
        help="format the staged C/C++ changes (the pre-commit mode)",
    )
    args = parser.parse_args()
    if not args.staged:
        parser.error("--staged is required")

    try:
        root = repo_root()
    except RuntimeError as exc:
        print(f"pre-commit: {exc}", file=sys.stderr)
        return 1

    files = staged_cpp_files(root)
    if not files:
        return 0

    config = root / ".clang-format"
    if not config.is_file():
        print(f"pre-commit: {config} not found", file=sys.stderr)
        return 1
    try:
        clang_format = find_clang_format()
    except RuntimeError as exc:
        print(f"pre-commit: {exc}", file=sys.stderr)
        return 1
    if not clang_format:
        print(
            "pre-commit: clang-format not found; install LLVM/Visual Studio "
            "or set SD1_CLANG_FORMAT",
            file=sys.stderr,
        )
        return 1

    try:
        formatted = format_staged(root, clang_format, config)
    except RuntimeError as exc:
        print(f"pre-commit: {exc}", file=sys.stderr)
        return 1

    if formatted:
        print("pre-commit: formatted staged C/C++ files:")
        for rel in formatted:
            print(f"  {rel}")
        print(
            "pre-commit: review the changes, rebuild if line numbers moved, "
            "then run the commit again."
        )
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
