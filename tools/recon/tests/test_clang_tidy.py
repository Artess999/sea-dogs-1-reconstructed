"""Tests for tools/recon/clang_tidy.py."""

from __future__ import annotations

import json
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools" / "recon"))

import clang_tidy as ct  # noqa: E402


def test_parse_target_names_is_case_insensitive_and_expands_all():
    targets = {"TOUCH": {}, "SHIP": {}}

    assert ct.parse_target_names(["touch,SHIP"], targets) == ["TOUCH", "SHIP"]
    assert ct.parse_target_names(["all"], targets) == ["TOUCH", "SHIP"]
    with pytest.raises(KeyError):
        ct.parse_target_names(["MISSING"], targets)


def test_compiler_arguments_match_vc6_include_and_define_setup(tmp_path):
    entry = {"defines": ["WIN32", "TOUCH_EXPORTS"]}

    args = ct.compiler_arguments(tmp_path, entry)

    assert args[:5] == [
        "--target=i686-pc-windows-msvc",
        "-fms-extensions",
        "-x",
        "c++",
        "-std=c++03",
    ]
    assert "-I" in args
    assert str(tmp_path / "sd1_source" / "COMMON_H") in args
    assert "-isystem" in args
    assert str(tmp_path / "sd1_source" / "TOOLCHAIN" / "DX81SDK" / "include") in args
    assert "-DWIN32" in args
    assert "-DTOUCH_EXPORTS" in args


def test_compile_commands_contains_sorted_sources_and_flags(tmp_path):
    source_dir = tmp_path / "sd1_source" / "EXAMPLE"
    source_dir.mkdir(parents=True)
    (source_dir / "b.cpp").write_text("int b;\n", encoding="utf-8")
    (source_dir / "a.cpp").write_text("int a;\n", encoding="utf-8")
    targets = {"EXAMPLE": {"defines": ["WIN32"]}}

    entries = ct.compile_commands(tmp_path, ["EXAMPLE"], targets)

    assert [Path(entry["file"]).name for entry in entries] == ["a.cpp", "b.cpp"]
    first = entries[0]
    assert first["directory"] == str(source_dir)
    assert first["arguments"][0] == "clang++"
    assert "-std=c++03" in first["arguments"]
    assert "-DWIN32" in first["arguments"]
    assert first["arguments"][-2:] == ["-c", str(source_dir / "a.cpp")]


def test_prepare_compat_headers_rewrites_ocidl_typedef(tmp_path):
    header = tmp_path / ct.OCIDL_HEADER
    header.parent.mkdir(parents=True)
    header.write_text(ct.OCIDL_BROKEN_TYPEDEF + "\n", encoding="latin-1", newline="\n")

    ct.prepare_compat_headers(tmp_path)
    ct.prepare_compat_headers(tmp_path)

    fixed = tmp_path / ct.CLANG_COMPAT_DIR / "ocidl.h"
    assert fixed.read_text(encoding="latin-1").strip() == ct.OCIDL_FIXED_TYPEDEF


def test_write_compile_commands_creates_parent_and_json(tmp_path):
    output = tmp_path / "sd1_source" / "BUILD" / "compile_commands.json"
    entries = [{"directory": "d", "arguments": ["clang++"], "file": "f.cpp"}]

    ct.write_compile_commands(tmp_path, output, entries)

    assert json.loads(output.read_text(encoding="utf-8")) == entries


def test_find_clang_tidy_prefers_env_override(tmp_path, monkeypatch):
    executable = tmp_path / "clang-tidy.exe"
    executable.write_text("", encoding="utf-8")
    monkeypatch.setenv("SD1_CLANG_TIDY", str(executable))

    assert ct.find_clang_tidy() == str(executable)


def test_find_clang_tidy_rejects_missing_env_override(tmp_path, monkeypatch):
    monkeypatch.setenv("SD1_CLANG_TIDY", str(tmp_path / "missing.exe"))

    with pytest.raises(RuntimeError):
        ct.find_clang_tidy()


def test_target_for_source_resolves_targets_and_common_headers():
    targets = {"TOUCH": {}, "ENGINE": {}}

    assert ct.target_for_source("sd1_source/TOUCH/TOUCH.cpp", targets) == "TOUCH"
    assert ct.target_for_source("sd1_source/engine/g06_layer.cpp", targets) == "ENGINE"
    assert ct.target_for_source("sd1_source/COMMON_H/player_types.h", targets) is None
    assert ct.is_source_target("sd1_source/TOUCH/TOUCH.cpp")
    assert ct.is_source_target("sd1_source/TOUCH/TOUCH.h")
    assert not ct.is_source_target("sd1_source/BUILD/TOUCH/TOUCH.cpp")
    assert not ct.is_source_target("tools/recon/clang_tidy.py")


def test_consumer_source_follows_includes_to_translation_unit():
    importers = {
        "sd1_source/TEST/a.h": ["sd1_source/TEST/b.h"],
        "sd1_source/TEST/b.h": ["sd1_source/TEST/a.cpp"],
    }

    assert ct.consumer_source("sd1_source/TEST/a.h", importers) == "sd1_source/TEST/a.cpp"


def test_run_clang_tidy_staged_uses_target_and_common_defines(tmp_path, monkeypatch):
    (tmp_path / ".clang-tidy").write_text("Checks: '*'\n", encoding="utf-8")
    targets = {"TOUCH": {"defines": ["WIN32", "TOUCH_EXPORTS"]}}
    calls = []

    def fake_run(cmd, **kwargs):
        calls.append((cmd, kwargs))
        return type("Result", (), {"returncode": 0})()

    monkeypatch.setattr(ct, "staged_source_files",
                        lambda root: ["sd1_source/TOUCH/a.cpp", "sd1_source/COMMON_H/b.h"])
    monkeypatch.setattr(ct.subprocess, "run", fake_run)

    result = ct.run_clang_tidy_staged(
        tmp_path,
        "clang-tidy",
        targets,
        warnings_as_errors=True,
    )

    assert result == 0
    assert len(calls) == 2
    first_cmd, first_kwargs = calls[0]
    second_cmd, _ = calls[1]
    assert "--warnings-as-errors=*" in first_cmd
    assert f"--config-file={tmp_path / '.clang-tidy'}" in first_cmd
    assert "-DTOUCH_EXPORTS" in first_cmd
    assert "-DUSRDLL" not in second_cmd
    assert "-DTOUCH_EXPORTS" not in second_cmd
    assert "-DWIN32" in second_cmd
    assert second_cmd[second_cmd.index("--") + 1 :][:2] == ["-include", "windows.h"]
    assert first_cmd[first_cmd.index("--") + 1 :][:5] == list(ct.COMMON_COMPILER_ARGS)
    assert first_cmd[1] == str(tmp_path / "sd1_source" / "TOUCH" / "a.cpp")
    assert second_cmd[1] == str(tmp_path / "sd1_source" / "COMMON_H" / "b.h")
    assert first_kwargs["cwd"] == tmp_path


def test_run_clang_tidy_staged_returns_failure_on_tool_error(tmp_path, monkeypatch):
    targets = {"TOUCH": {"defines": ["WIN32"]}}
    monkeypatch.setattr(ct, "staged_source_files", lambda root: ["sd1_source/TOUCH/a.cpp"])
    monkeypatch.setattr(ct.subprocess, "run",
                        lambda cmd, **kwargs: type("Result", (), {"returncode": 1})())

    assert ct.run_clang_tidy_staged(tmp_path, "clang-tidy", targets) == 1


def test_run_clang_tidy_passes_project_config_checks_and_fix(tmp_path, monkeypatch):
    source_dir = tmp_path / "sd1_source" / "EXAMPLE"
    source_dir.mkdir(parents=True)
    source = source_dir / "a.cpp"
    source.write_text("int a;\n", encoding="utf-8")
    (tmp_path / ".clang-tidy").write_text("Checks: '*'\n", encoding="utf-8")
    calls = []

    def fake_run(cmd, **kwargs):
        calls.append((cmd, kwargs))
        return type("Result", (), {"returncode": 0})()

    monkeypatch.setattr(ct.subprocess, "run", fake_run)
    targets = {"EXAMPLE": {"defines": ["WIN32"]}}

    result = ct.run_clang_tidy(
        tmp_path,
        "clang-tidy",
        ["EXAMPLE"],
        targets,
        fix=True,
        checks="-*,readability-*",
    )

    assert result == 0
    assert len(calls) == 1
    cmd, kwargs = calls[0]
    assert cmd[0] == "clang-tidy"
    assert cmd[1] == str(source)
    assert f"--config-file={tmp_path / '.clang-tidy'}" in cmd
    assert "--checks=-*,readability-*" in cmd
    assert "--fix" in cmd
    assert cmd[cmd.index("--") + 1 :][:5] == list(ct.COMMON_COMPILER_ARGS)
    assert kwargs["cwd"] == tmp_path
