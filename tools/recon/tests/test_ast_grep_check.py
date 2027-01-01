"""Tests for tools/recon/ast_grep_check.py."""

from __future__ import annotations

import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools" / "recon"))

import ast_grep_check as ag  # noqa: E402


def test_is_target_filters_source_paths():
    assert ag.is_target("sd1_source/TOUCH/a.cpp")
    assert ag.is_target("sd1_source/TOUCH/a.h")
    assert not ag.is_target("sd1_source/BUILD/TOUCH/a.cpp")
    assert not ag.is_target("sd1_source/TOOLCHAIN/vc6-sp3/a.h")
    assert not ag.is_target("tools/recon/a.py")


def test_find_ast_grep_prefers_env_override(tmp_path, monkeypatch):
    executable = tmp_path / "ast-grep.exe"
    executable.write_text("", encoding="utf-8")
    monkeypatch.setenv("SD1_AST_GREP", str(executable))

    assert ag.find_ast_grep() == [str(executable)]


def test_find_ast_grep_rejects_missing_env_override(tmp_path, monkeypatch):
    monkeypatch.setenv("SD1_AST_GREP", str(tmp_path / "missing.exe"))

    with pytest.raises(RuntimeError):
        ag.find_ast_grep()


def test_run_staged_passes_staged_files_and_error_flag(tmp_path, monkeypatch):
    (tmp_path / "sgconfig.yml").write_text("ruleDirs: []\n", encoding="utf-8")
    monkeypatch.setattr(ag, "staged_source_files", lambda root: ["sd1_source/TOUCH/a.cpp"])
    monkeypatch.setattr(ag, "find_ast_grep", lambda: ["ast-grep"])
    calls = []

    def fake_run(cmd, **kwargs):
        calls.append((cmd, kwargs))
        return type("Result", (), {"returncode": 0})()

    monkeypatch.setattr(ag.subprocess, "run", fake_run)

    assert ag.run_staged(tmp_path) == 0
    assert len(calls) == 1
    cmd, kwargs = calls[0]
    assert cmd == [
        "ast-grep",
        "scan",
        "--error",
        "--config",
        str(tmp_path / "sgconfig.yml"),
        "sd1_source/TOUCH/a.cpp",
    ]
    assert kwargs["cwd"] == tmp_path


def test_run_staged_returns_failure_on_findings(tmp_path, monkeypatch):
    (tmp_path / "sgconfig.yml").write_text("ruleDirs: []\n", encoding="utf-8")
    monkeypatch.setattr(ag, "staged_source_files", lambda root: ["sd1_source/TOUCH/a.cpp"])
    monkeypatch.setattr(ag, "find_ast_grep", lambda: ["ast-grep"])
    monkeypatch.setattr(ag.subprocess, "run",
                        lambda cmd, **kwargs: type("Result", (), {"returncode": 4})())

    assert ag.run_staged(tmp_path) == 4


def test_run_staged_skips_without_staged_sources(tmp_path, monkeypatch):
    monkeypatch.setattr(ag, "staged_source_files", lambda root: [])

    assert ag.run_staged(tmp_path) == 0


def test_run_staged_reports_missing_tool(tmp_path, monkeypatch):
    (tmp_path / "sgconfig.yml").write_text("ruleDirs: []\n", encoding="utf-8")
    monkeypatch.setattr(ag, "staged_source_files", lambda root: ["sd1_source/TOUCH/a.cpp"])
    monkeypatch.setattr(ag, "find_ast_grep", lambda: None)

    assert ag.run_staged(tmp_path) == 1
