"""Tests for tools/recon/format_staged_cpp.py."""

from __future__ import annotations

import os
import shutil
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[3]
SCRIPT = ROOT / "tools" / "recon" / "format_staged_cpp.py"
sys.path.insert(0, str(ROOT / "tools" / "recon"))

import format_staged_cpp as fmt  # noqa: E402


def git(root: Path, *args: str) -> subprocess.CompletedProcess:
    return subprocess.run(
        ["git", *args],
        cwd=root,
        check=True,
        capture_output=True,
        text=True,
    )


def make_repo(tmp_path: Path) -> Path:
    if shutil.which("git") is None:
        pytest.skip("git is not installed")
    root = tmp_path / "repo"
    root.mkdir()
    git(root, "init", "-q")
    git(root, "config", "user.email", "format@example.invalid")
    git(root, "config", "user.name", "format")
    git(root, "config", "core.autocrlf", "false")
    shutil.copy2(ROOT / ".clang-format", root / ".clang-format")
    src = root / "sd1_source" / "TEST" / "a.cpp"
    src.parent.mkdir(parents=True)
    src.write_text(
        "void untouched()\n"
        "{\n"
        "        int stale = 1;\n"
        "}\n"
        "\n"
        "void target()\n"
        "{\n"
        "    int x = 1;\n"
        "    untouched();\n"
        "}\n",
        encoding="utf-8",
    )
    git(root, "add", "-A")
    git(root, "commit", "-qm", "fixture")
    return root


def clang_format() -> str:
    try:
        found = fmt.find_clang_format()
    except RuntimeError as exc:
        pytest.skip(str(exc))
    if not found:
        pytest.skip("clang-format is not installed")
    return found


def run_tool(root: Path, *, env_extra: dict[str, str] | None = None):
    env = os.environ.copy()
    env.pop("SD1_CLANG_FORMAT", None)
    if env_extra:
        env.update(env_extra)
    return subprocess.run(
        [sys.executable, str(SCRIPT), "--staged"],
        cwd=root,
        env=env,
        capture_output=True,
        text=True,
    )


def test_formats_only_staged_lines_and_restages(tmp_path):
    cf = clang_format()
    root = make_repo(tmp_path)
    src = root / "sd1_source" / "TEST" / "a.cpp"
    text = src.read_text(encoding="utf-8")
    text = text.replace("    int x = 1;\n", "    int x=1;int y=2;\n")
    src.write_text(text, encoding="utf-8")
    git(root, "add", str(src))

    result = run_tool(root, env_extra={"SD1_CLANG_FORMAT": cf})

    assert result.returncode == 1, result.stdout + result.stderr
    assert "sd1_source/TEST/a.cpp" in result.stdout
    formatted = src.read_text(encoding="utf-8")
    assert "    int x = 1;\n    int y = 2;\n" in formatted
    # Outside the staged hunk the deliberately odd indentation is untouched.
    assert "        int stale = 1;\n" in formatted
    staged = git(root, "show", ":sd1_source/TEST/a.cpp").stdout
    assert staged == formatted

    again = run_tool(root, env_extra={"SD1_CLANG_FORMAT": cf})
    assert again.returncode == 0, again.stdout + again.stderr


def test_skips_file_with_unstaged_changes(tmp_path):
    cf = clang_format()
    root = make_repo(tmp_path)
    src = root / "sd1_source" / "TEST" / "a.cpp"
    text = src.read_text(encoding="utf-8")
    src.write_text(text.replace("    int x = 1;\n", "    int x=1;\n"),
                   encoding="utf-8")
    git(root, "add", str(src))
    dirty = src.read_text(encoding="utf-8") + "// unstaged\n"
    src.write_text(dirty, encoding="utf-8")

    result = run_tool(root, env_extra={"SD1_CLANG_FORMAT": cf})

    assert result.returncode == 0, result.stdout + result.stderr
    assert "unstaged changes" in result.stderr
    assert src.read_text(encoding="utf-8") == dirty


def test_no_staged_cpp_does_not_need_formatter(tmp_path):
    if shutil.which("git") is None:
        pytest.skip("git is not installed")
    root = tmp_path / "repo"
    root.mkdir()
    git(root, "init", "-q")
    git(root, "config", "user.email", "format@example.invalid")
    git(root, "config", "user.name", "format")
    (root / "notes.txt").write_text("hi\n", encoding="utf-8")
    git(root, "add", "notes.txt")

    result = run_tool(
        root,
        env_extra={"SD1_CLANG_FORMAT": str(tmp_path / "missing-clang-format")},
    )

    assert result.returncode == 0, result.stdout + result.stderr
