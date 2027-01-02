#!/usr/bin/env python3
"""Run ast-grep structural rules on staged C/C++ files under sd1_source/.

The pre-commit hook calls this after formatting and clang-tidy.  Rules come
from sgconfig.yml; only staged files are passed so the hook stays fast.

ast-grep is resolved from SD1_AST_GREP, PATH (ast-grep or sg), or npx.
"""

from __future__ import annotations

import argparse
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CPP_SUFFIXES = {".c", ".cc", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".hxx"}
SKIP_PARTS = {"BUILD", "TOOLCHAIN"}
CONFIG = Path("sgconfig.yml")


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
    path = rel.replace("\\", "/")
    parts = path.split("/")
    if len(parts) < 2 or parts[0] != "sd1_source":
        return False
    if Path(path).suffix.lower() not in CPP_SUFFIXES:
        return False
    return not any(part in SKIP_PARTS for part in parts[1:])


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
        if is_target(rel):
            files.append(rel)
    return files


def find_ast_grep() -> list[str] | None:
    override = os.environ.get("SD1_AST_GREP")
    if override:
        candidate = Path(override)
        if candidate.is_file():
            return [str(candidate)]
        found = shutil.which(override)
        if found:
            return [found]
        raise RuntimeError(f"SD1_AST_GREP points to a missing executable: {override}")

    for name in ("ast-grep", "ast-grep.exe", "sg", "sg.exe"):
        found = shutil.which(name)
        if found:
            return [found]

    npx = shutil.which("npx") or shutil.which("npx.cmd")
    if npx:
        return [npx, "--yes", "--loglevel=error", "-p", "@ast-grep/cli", "ast-grep"]
    return None


def command_for_subprocess(command: list[str]) -> list[str] | str:
    if os.name != "nt" or Path(command[0]).suffix.lower() not in {".cmd", ".bat"}:
        return command
    comspec = os.environ.get("COMSPEC", "cmd.exe")
    command_line = subprocess.list2cmdline(command)
    return f'{subprocess.list2cmdline([comspec])} /d /s /c "{command_line}"'


def run_staged(root: Path) -> int:
    files = staged_source_files(root)
    if not files:
        return 0
    config = root / CONFIG
    if not config.is_file():
        print(f"pre-commit: {config} not found", file=sys.stderr)
        return 1
    try:
        command = find_ast_grep()
    except RuntimeError as exc:
        print(f"pre-commit: {exc}", file=sys.stderr)
        return 1
    if not command:
        print(
            "pre-commit: ast-grep not found; install @ast-grep/cli or set SD1_AST_GREP",
            file=sys.stderr,
        )
        return 1
    cmd = [*command, "scan", "--error", "--config", str(config), *files]
    proc = subprocess.run(command_for_subprocess(cmd), cwd=root, check=False)
    if proc.returncode != 0:
        print("pre-commit: ast-grep found staged source issues", file=sys.stderr)
        return proc.returncode if proc.returncode > 0 else 1
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument(
        "--staged",
        action="store_true",
        help="scan staged C/C++ files under sd1_source/ (the pre-commit mode)",
    )
    args = parser.parse_args()
    if not args.staged:
        parser.error("--staged is required")
    try:
        return run_staged(ROOT)
    except RuntimeError as exc:
        print(f"pre-commit: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
