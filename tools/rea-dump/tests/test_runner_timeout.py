import subprocess

import pytest

import dump
from dumpkit import ghidra


def test_ida_runner_timeout(monkeypatch, tmp_path):
    def fake_run(*args, **kwargs):
        raise subprocess.TimeoutExpired("ida", 1)

    monkeypatch.setattr(dump.subprocess, "run", fake_run)
    with pytest.raises(RuntimeError, match="timed out"):
        dump._ida_runner(tmp_path / "a.dll", tmp_path / "raw", None)


def test_ghidra_runner_timeout(monkeypatch, tmp_path):
    binary = tmp_path / "a.dll"
    binary.write_bytes(b"x")

    def fake_run(*args, **kwargs):
        raise subprocess.TimeoutExpired("ghidra", 1)

    monkeypatch.setattr(ghidra.subprocess, "run", fake_run)
    with pytest.raises(RuntimeError, match="timed out"):
        ghidra.run_ghidra(
            binary,
            tmp_path / "raw",
            ghidra_home=tmp_path,
            project_dir=tmp_path / "proj",
            timeout=1,
        )


def test_ida_runner_passes_an_also_file(monkeypatch, tmp_path):
    captured = {}

    def fake_run(cmd, **kwargs):
        captured["cmd"] = cmd

        class Result:
            returncode = 0
            stdout = ""
            stderr = ""

        return Result()

    hints = tmp_path / "hints.txt"
    hints.write_text("0x10001000 4\n", encoding="utf-8")
    monkeypatch.setattr(dump, "_ALSO_FILE", hints)
    monkeypatch.setattr(dump.subprocess, "run", fake_run)
    dump._ida_runner(tmp_path / "a.dll", tmp_path / "raw", None)
    assert "--also" in captured["cmd"]
    assert str(hints) in captured["cmd"]


def test_ida_runner_passes_a_force_file(monkeypatch, tmp_path):
    captured = {}

    def fake_run(cmd, **kwargs):
        captured["cmd"] = cmd

        class Result:
            returncode = 0
            stdout = ""
            stderr = ""

        return Result()

    force = tmp_path / "force.txt"
    force.write_text("0x10001000 0x10001010\n", encoding="utf-8")
    monkeypatch.setattr(dump, "_FORCE_FILE", force)
    monkeypatch.setattr(dump.subprocess, "run", fake_run)
    dump._ida_runner(tmp_path / "a.dll", tmp_path / "raw", None)
    assert "--force-functions" in captured["cmd"]
    assert str(force) in captured["cmd"]
