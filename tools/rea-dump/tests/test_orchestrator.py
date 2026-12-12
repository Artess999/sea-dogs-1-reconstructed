import json
from pathlib import Path

import pytest

from dumpkit.orchestrator import (
    discover_targets,
    publish,
    run_module,
    select_targets,
    should_skip,
)
from dumpkit.raw import Insn, RawFunction, write_raw


def test_discover_targets_finds_dlls_and_engine(tmp_path):
    (tmp_path / "Modules").mkdir()
    (tmp_path / "Modules" / "a.dll").write_bytes(b"x")
    (tmp_path / "ENGINE.exe").write_bytes(b"x")
    names = [p.name for p in discover_targets(tmp_path)]
    assert names == ["a.dll", "ENGINE.exe"]


def test_failed_module_leaves_previous_dump(tmp_path):
    dest = tmp_path / "ida" / "a"
    dest.mkdir(parents=True)
    (dest / "procedures.json").write_text("[]", encoding="utf-8")
    binary = tmp_path / "a.dll"
    binary.write_bytes(b"x")

    def broken(binary, raw, hints=None):
        raw.mkdir(parents=True, exist_ok=True)
        (raw / "meta.json").write_text("{}", encoding="utf-8")
        (raw / "functions.jsonl").write_text("not json\n", encoding="utf-8")
        return ""

    with pytest.raises((ValueError, RuntimeError)):
        run_module(binary, tmp_path, ["ida"], {"ida": broken},
                   tool_version="1", force=True)
    assert json.loads((dest / "procedures.json").read_text()) == []


def _crosscheck_gap_runners(binary):
    """Runners where Ghidra proves a body IDA lacks (post-retry)."""

    def meta(provider):
        return {
            "binary": binary.name,
            "sha256": "0" * 64,
            "provider": provider,
            "analyser": {"name": provider, "version": "1"},
            "image_base": 0x10000000,
            "sections": [
                {"name": ".text", "start": 0x10001000,
                 "end": 0x10004000, "exec": True}
            ],
            "externals": [],
            "thunks": [],
            "warnings": [],
        }

    ida_fns = [
        RawFunction(0x10001000, 1, "sub_10001000",
                    [Insn(0x10001000, "ret")], "int sub_10001000() {}"),
    ]
    ghidra_fns = ida_fns + [
        RawFunction(0x10003000, 1, "FUN_10003000",
                    [Insn(0x10003000, "ret")], "int FUN_10003000() {}"),
    ]

    def runner(provider, functions):
        def run(binary, raw, hints=None):
            write_raw(raw, meta(provider), functions)
            return ""
        return run

    return {
        "ida": runner("ida", ida_fns),
        "ghidra": runner("ghidra", ghidra_fns),
    }


def test_crosscheck_gap_still_publishes_with_warning(tmp_path):
    binary = tmp_path / "a.dll"
    binary.write_bytes(b"x")

    result = run_module(
        binary, tmp_path, ["ida", "ghidra"],
        _crosscheck_gap_runners(binary),
        tool_version="1", force=True,
    )

    assert result["status"] == "ok"
    assert any("crosscheck" in warning for warning in result["warnings"])
    for provider in ("ida", "ghidra"):
        module_dir = tmp_path / provider / "a"
        manifest = json.loads(
            (module_dir / "manifest.json").read_text(encoding="utf-8")
        )
        assert any("crosscheck" in w for w in manifest["warnings"])
        assert manifest["counts"]["crosscheck"] == "warning"
        assert (module_dir / "crosscheck.json").is_file()


def test_strict_crosscheck_gap_is_fatal(tmp_path):
    binary = tmp_path / "a.dll"
    binary.write_bytes(b"x")

    with pytest.raises(RuntimeError, match="crosscheck incomplete"):
        run_module(
            binary, tmp_path, ["ida", "ghidra"],
            _crosscheck_gap_runners(binary),
            tool_version="1", force=True, strict=True,
        )
    assert not (tmp_path / "ida" / "a").exists()


def test_should_skip_requires_all_providers(tmp_path):
    import hashlib

    mod = tmp_path / "ida" / "a"
    mod.mkdir(parents=True)
    binary = tmp_path / "a.dll"
    binary.write_bytes(b"x")
    sha = hashlib.sha256(b"x").hexdigest()

    def write_manifest(providers):
        (mod / "manifest.json").write_text(json.dumps({
            "sha256": sha, "tool_version": "1", "providers": providers,
        }), encoding="utf-8")

    # Single provider: up to date once analysis.log is present.
    write_manifest(["ida"])
    (mod / "analysis.log").write_text("log", encoding="utf-8")
    assert should_skip(mod, binary, "1", ["ida"]) is True
    assert should_skip(mod, binary, "1", ["ida", "ghidra"]) is False

    # Both providers recorded but analysis.log missing -> incomplete.
    write_manifest(["ida", "ghidra"])
    (mod / "analysis.log").unlink()
    assert should_skip(mod, binary, "1", ["ida", "ghidra"]) is False

    # analysis.log present but crosscheck.json missing -> still incomplete.
    (mod / "analysis.log").write_text("log", encoding="utf-8")
    assert should_skip(mod, binary, "1", ["ida", "ghidra"]) is False

    # Both artifacts present -> complete.
    (mod / "crosscheck.json").write_text("{}", encoding="utf-8")
    assert should_skip(mod, binary, "1", ["ida", "ghidra"]) is True


def test_publish_replaces_existing(tmp_path):
    dest = tmp_path / "ida" / "a"
    dest.mkdir(parents=True)
    (dest / "old.txt").write_text("old", encoding="utf-8")
    src = tmp_path / "staging"
    src.mkdir()
    (src / "new.txt").write_text("new", encoding="utf-8")
    publish(src, dest)
    assert not src.exists()
    assert (dest / "new.txt").read_text() == "new"
    assert not (dest / "old.txt").exists()


def test_publish_retries_transient_file_lock(tmp_path, monkeypatch):
    import os

    dest = tmp_path / "ida" / "a"
    dest.mkdir(parents=True)
    src = tmp_path / "staging"
    src.mkdir()
    (src / "new.txt").write_text("new", encoding="utf-8")

    real_replace = os.replace
    calls = {"n": 0}

    def flaky_replace(a, b):
        calls["n"] += 1
        if calls["n"] <= 2:
            raise PermissionError(13, "access denied")
        return real_replace(a, b)

    monkeypatch.setattr(os, "replace", flaky_replace)
    publish(src, dest)
    assert (dest / "new.txt").read_text() == "new"
    assert calls["n"] >= 3


def test_unique_project_name_is_unique(tmp_path):
    from dumpkit.ghidra import unique_project_name
    binary = tmp_path / "a.dll"
    assert unique_project_name(binary) != unique_project_name(binary)


def test_only_accepts_repeated_and_comma_values():
    targets = [type("T", (), {"stem": s})() for s in ("A", "B", "C")]
    assert [t.stem for t in select_targets(targets, ["A", "B,C"])] == ["A", "B", "C"]


def test_only_is_case_insensitive_and_accepts_dll_suffix():
    targets = [type("T", (), {"stem": s})() for s in ("SOUNDSERVICE", "touch")]
    assert [t.stem for t in select_targets(targets, ["soundservice.DLL"])] == [
        "SOUNDSERVICE"
    ]


def test_discover_targets_includes_uppercase_dll_and_engine(tmp_path):
    modules = tmp_path / "Modules"
    modules.mkdir()
    (modules / "SOUNDSERVICE.DLL").write_bytes(b"x")
    (modules / "touch.dll").write_bytes(b"x")
    (tmp_path / "ENGINE.EXE").write_bytes(b"x")
    names = [p.stem for p in discover_targets(tmp_path)]
    assert names == ["SOUNDSERVICE", "touch", "ENGINE"]
from concurrent.futures import ThreadPoolExecutor

from dumpkit.orchestrator import run_module


def test_concurrent_modules_get_distinct_workspaces(tmp_path):
    binaries = [tmp_path / "a.dll", tmp_path / "b.dll"]
    for binary in binaries:
        binary.write_bytes(b"x")

    def runner(binary, raw, hints=None):
        from dumpkit.raw import Insn, RawFunction, write_raw
        write_raw(
            raw,
            {
                "binary": binary.name,
                "sha256": "0" * 64,
                "provider": "ida",
                "analyser": {"name": "fake", "version": "1"},
                "image_base": 0x10000000,
                "sections": [{"name": ".text", "start": 0x10001000,
                              "end": 0x10002000, "exec": True}],
                "externals": [], "thunks": [], "warnings": [],
            },
            [RawFunction(0x10001000, 1, "sub_10001000",
                         [Insn(0x10001000, "ret")], "x")],
        )
        return ""

    def run(binary):
        return run_module(
            binary, tmp_path, ["ida"], {"ida": runner},
            tool_version="1", force=True,
        )

    with ThreadPoolExecutor(max_workers=2) as pool:
        results = list(pool.map(run, binaries))

    assert all(result["status"] == "ok" for result in results)
    assert (tmp_path / "ida" / "a" / "procedures.json").is_file()
    assert (tmp_path / "ida" / "b" / "procedures.json").is_file()


def test_publish_backup_name_is_unique_per_destination(tmp_path, monkeypatch):
    from dumpkit import orchestrator

    dest = tmp_path / "ida" / "a"
    dest.mkdir(parents=True)
    (dest / "x").write_text("old", encoding="utf-8")
    tmp = tmp_path / "tmp" / "a"
    tmp.mkdir(parents=True)
    (tmp / "x").write_text("new", encoding="utf-8")

    seen = []
    real = orchestrator._os_replace

    def fake(src, dst):
        seen.append(Path(dst).name)
        return real(src, dst)

    monkeypatch.setattr(orchestrator, "_os_replace", fake)
    orchestrator.publish(tmp, dest)
    assert any(name.startswith(".old-") and "a" in name for name in seen)


def test_publish_many_restores_both_on_failure(tmp_path, monkeypatch):
    import pytest
    from dumpkit import orchestrator

    items = []
    for name in ("a", "b"):
        dest = tmp_path / "ida" / name
        dest.mkdir(parents=True)
        (dest / "x").write_text("old", encoding="utf-8")
        tmp = tmp_path / "tmp" / name
        tmp.mkdir(parents=True)
        (tmp / "x").write_text("new", encoding="utf-8")
        items.append((tmp, dest))

    real = orchestrator._os_replace
    calls = {"n": 0}

    def fake(src, dst):
        calls["n"] += 1
        if calls["n"] == 4:
            raise OSError("boom")
        return real(src, dst)

    monkeypatch.setattr(orchestrator, "_os_replace", fake)
    with pytest.raises(OSError):
        orchestrator.publish_many(items)
    for name in ("a", "b"):
        assert (tmp_path / "ida" / name / "x").read_text(encoding="utf-8") == "old"


def test_discover_targets_ours_build_layout(tmp_path):
    modules = tmp_path / "ENGINE" / "modules"
    modules.mkdir(parents=True)
    (modules / "a.dll").write_bytes(b"x")
    (modules / "b.dll").write_bytes(b"x")
    release = tmp_path / "ENGINE" / "Release"
    release.mkdir(parents=True)
    (release / "ENGINE.exe").write_bytes(b"x")
    names = [p.stem for p in discover_targets(tmp_path, side="ours")]
    assert names == ["a", "b", "ENGINE"]
