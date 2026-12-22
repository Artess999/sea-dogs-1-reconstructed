"""Tests for tools/recon/doctor.py using temporary SD1-shaped trees."""

from __future__ import annotations

import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import doctor  # noqa: E402


def write_bytes(path: Path, data: bytes) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)


def write_text(path: Path, text: str, encoding: str = "utf-8") -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding=encoding)


def by_id(checks) -> dict:
    return {check.id: check for check in checks}


def git_available() -> bool:
    return shutil.which("git") is not None


def git_repo(root: Path, files: dict[str, bytes]) -> None:
    if not git_available():
        pytest.skip("git is not installed")
    root.mkdir(parents=True, exist_ok=True)
    subprocess.run(["git", "init", "-q"], cwd=root, check=True, capture_output=True)
    for rel, data in files.items():
        write_bytes(root / rel, data)
    subprocess.run(["git", "add", "-A"], cwd=root, check=True, capture_output=True)
    subprocess.run(
        [
            "git",
            "-c",
            "user.email=doctor@example.invalid",
            "-c",
            "user.name=doctor",
            "commit",
            "-qm",
            "fixture",
        ],
        cwd=root,
        check=True,
        capture_output=True,
    )


def make_toolchain(root: Path, missing=()) -> None:
    toolchain = root / "sd1_source" / "TOOLCHAIN"
    files = {
        toolchain / "setenv.cmd": b"@echo off\n",
        toolchain / "vc6-sp3" / "VC98" / "BIN" / "C1.DLL": b"MZ",
        toolchain / "vc6-sp3" / "VC98" / "BIN" / "C1XX.DLL": b"MZ",
        toolchain / "vc6-sp3" / "VC98" / "BIN" / "C2.DLL": b"MZ",
        toolchain / "VC98" / "BIN" / "CL.EXE": b"MZ",
        toolchain / "VC98" / "BIN" / "LINK.EXE": b"MZ",
        toolchain / "VC98" / "BIN" / "CVTRES.EXE": b"MZ",
        toolchain / "VC98" / "LIB" / "kernel32.lib": b"lib",
        toolchain / "VC98" / "LIB" / "user32.lib": b"lib",
        toolchain / "VC98" / "LIB" / "libc.lib": b"lib",
    }
    for path, data in files.items():
        if path.name in missing:
            continue
        write_bytes(path, data)


def make_targets(root: Path, names=("TOUCH", "SHIP"), engine=True) -> None:
    table: dict[str, dict] = {}
    for name in names:
        table[name] = {"kind": "dll", "filename": f"{name}.dll"}
        write_bytes(root / "sd1_source" / name / "main.cpp", b"int x;\r\n")
    if engine:
        table["ENGINE"] = {"kind": "exe", "filename": "ENGINE.exe"}
        write_bytes(root / "sd1_source" / "ENGINE" / "main.cpp", b"int x;\r\n")
    write_text(root / "tools/recon/targets.json", json.dumps(table))


def make_venv(root: Path, names) -> None:
    for name in names:
        write_bytes(root / ".venv-reccmp" / "Scripts" / f"{name}.exe", b"MZ")


def full_tree(root: Path) -> None:
    make_toolchain(root)
    make_targets(root)
    make_venv(
        root,
        [
            "reccmp-reccmp",
            "reccmp-datacmp",
            "reccmp-verexp",
            "reccmp-vtable",
            "reccmp-roadmap",
            "reccmp-cvdump",
        ],
    )
    target_names = ["TOUCH", "SHIP", "ENGINE"]
    write_text(
        root / "reccmp-project.yml",
        "targets:\n" + "".join(f"  {name}:\n    filename: {name}.dll\n" for name in target_names[:-1])
        + f"  ENGINE:\n    filename: ENGINE.exe\n",
    )
    build_lines = ["targets:"]
    user_lines = ["targets:"]
    for name in target_names:
        filename = "ENGINE.exe" if name == "ENGINE" else f"{name}.dll"
        stem = Path(filename).stem
        write_bytes(root / "sd1_source/BUILD" / name / "analysis" / filename, b"MZ")
        write_bytes(root / "sd1_source/BUILD" / name / "analysis" / f"{stem}.pdb", b"pdb")
        build_lines += [
            f"  {name}:",
            f"    path: sd1_source/BUILD/{name}/analysis/{filename}",
            f"    pdb: sd1_source/BUILD/{name}/analysis/{stem}.pdb",
        ]
        user_lines += [f"  {name}:", f"    path: ref/{filename}"]
    write_text(root / "reccmp-build.yml", "\n".join(build_lines) + "\n")
    write_text(root / "reccmp-user.yml", "\n".join(user_lines) + "\n")


# --------------------------------------------------------------------------
# YAML loading


def test_mini_yaml_parses_nested_targets():
    text = (
        "targets:\n"
        "  alpha:\n"
        "    path: D:/build/alpha.dll\n"
        "    data-sources:\n"
        "      - reccmp/data/alpha.csv\n"
        "  beta:\n"
        "    path: \"D:/build/beta.dll\"\n"
    )
    document = doctor._mini_yaml(text)
    assert document["targets"]["alpha"]["path"] == "D:/build/alpha.dll"
    assert document["targets"]["alpha"]["data-sources"] == ["reccmp/data/alpha.csv"]
    assert document["targets"]["beta"]["path"] == "D:/build/beta.dll"


def test_load_yaml_falls_back_when_pyyaml_is_missing(monkeypatch):
    monkeypatch.setitem(sys.modules, "yaml", None)
    document = doctor.load_yaml("targets:\n  alpha:\n    path: a.dll\n")
    assert document["targets"]["alpha"]["path"] == "a.dll"


# --------------------------------------------------------------------------
# tree, toolchain, targets


def test_source_tree_missing_fails(tmp_path):
    check = doctor.check_source_tree(tmp_path)
    assert check.status == doctor.FAIL


def test_source_tree_lists_module_directories(tmp_path):
    write_bytes(tmp_path / "sd1_source" / "TOUCH" / "a.cpp", b"int x;\n")
    check = doctor.check_source_tree(tmp_path)
    assert check.status == doctor.OK
    assert "1 module" in check.summary


def test_toolchain_complete_is_ok(tmp_path):
    make_toolchain(tmp_path)
    checks = by_id(doctor.check_toolchain(tmp_path))
    assert {check.status for check in checks.values()} == {doctor.OK}


def test_toolchain_missing_binary_fails(tmp_path):
    make_toolchain(tmp_path, missing=("LINK.EXE",))
    checks = by_id(doctor.check_toolchain(tmp_path))
    assert checks["toolchain.vc6"].status == doctor.FAIL
    assert "LINK.EXE" in checks["toolchain.vc6"].summary


def test_targets_table_valid_and_invalid(tmp_path):
    write_text(
        tmp_path / "tools/recon/targets.json",
        json.dumps(
            {
                "TOUCH": {"kind": "dll", "filename": "TOUCH.dll"},
                "ENGINE": {"kind": "exe", "filename": "ENGINE.exe"},
            }
        ),
    )
    write_bytes(tmp_path / "sd1_source/TOUCH/a.cpp", b"int a;\n")
    write_bytes(tmp_path / "sd1_source/ENGINE/a.cpp", b"int a;\n")
    assert doctor.check_targets(tmp_path).status == doctor.OK

    write_text(tmp_path / "tools/recon/targets.json", "{bad")
    assert doctor.check_targets(tmp_path).status == doctor.FAIL

    write_text(
        tmp_path / "tools/recon/targets.json",
        json.dumps({"ENGINE": {"kind": "dll", "filename": "ENGINE.dll"}}),
    )
    assert doctor.check_targets(tmp_path).status == doctor.FAIL


# --------------------------------------------------------------------------
# reccmp toolchain and configs


def test_reccmp_toolchain_states(tmp_path):
    assert doctor.check_reccmp_toolchain(tmp_path).status == doctor.FAIL

    make_venv(tmp_path, ["reccmp-reccmp"])
    check = doctor.check_reccmp_toolchain(tmp_path)
    assert check.status == doctor.FAIL
    assert "reccmp-datacmp" in check.summary

    make_venv(tmp_path, ["reccmp-datacmp", "reccmp-verexp", "reccmp-vtable"])
    assert doctor.check_reccmp_toolchain(tmp_path).status == doctor.WARN

    make_venv(tmp_path, ["reccmp-roadmap", "reccmp-cvdump"])
    check = doctor.check_reccmp_toolchain(tmp_path)
    assert check.status == doctor.OK
    assert "6/6" in check.summary


def configs(*target_sets):
    return {
        name: {"targets": {target: {} for target in targets}}
        for name, targets in zip(doctor.CONFIG_NAMES, target_sets)
    }


def test_configs_agree_and_disagree():
    check = doctor.check_configs(configs(["a", "b"], ["a", "b"], ["a", "b"]), {})
    assert check.status == doctor.OK
    check = doctor.check_configs(configs(["a", "b"], ["a", "b"], ["a", "b", "c"]), {})
    assert check.status == doctor.WARN
    assert "c" in check.detail


def test_configs_parse_errors_fail():
    check = doctor.check_configs(
        {"reccmp-project.yml": None, "reccmp-build.yml": None, "reccmp-user.yml": None},
        {"reccmp-project.yml": "cannot read"},
    )
    assert check.status == doctor.FAIL


def test_load_configs_reports_unreadable_and_non_utf8(tmp_path):
    _configs, errors = doctor.load_configs(tmp_path)
    assert set(errors) == set(doctor.CONFIG_NAMES)

    write_text(tmp_path / "reccmp-project.yml", "targets: {}\n")
    write_text(tmp_path / "reccmp-build.yml", "targets: {}\n")
    write_bytes(tmp_path / "reccmp-user.yml", b"# \xff\xfe\ntargets: {}\n")
    _configs, errors = doctor.load_configs(tmp_path)
    assert "utf-8" in errors[doctor.USER_YML].lower() or "cannot read" in errors[doctor.USER_YML]


# --------------------------------------------------------------------------
# builds, reports


def test_builds_artifacts_and_engine(tmp_path):
    binary = tmp_path / "sd1_source/BUILD/ENGINE/analysis/ENGINE.exe"
    pdb = tmp_path / "sd1_source/BUILD/ENGINE/analysis/ENGINE.pdb"
    write_bytes(binary, b"MZ")
    write_bytes(pdb, b"pdb")
    document = {"targets": {"ENGINE": {"path": str(binary), "pdb": str(pdb)}}}
    checks = by_id(doctor.check_builds(tmp_path, document))
    assert checks["builds.engine"].status == doctor.OK
    assert checks["builds.artifacts"].status == doctor.OK

    bad = tmp_path / "ENGINE.dll"
    write_bytes(bad, b"MZ")
    document = {"targets": {"ENGINE": {"path": str(bad), "pdb": str(pdb)}}}
    checks = by_id(doctor.check_builds(tmp_path, document))
    assert checks["builds.engine"].status == doctor.FAIL

    checks = by_id(doctor.check_builds(tmp_path, None))
    assert checks["builds.artifacts"].status == doctor.FAIL


def test_builds_missing_artifacts_warn(tmp_path):
    document = {"targets": {"a": {"path": str(tmp_path / "missing.dll"), "pdb": ""}}}
    checks = by_id(doctor.check_builds(tmp_path, document))
    assert checks["builds.artifacts"].status == doctor.WARN


def test_reports_freshness_and_stray_tmp(tmp_path):
    binary = tmp_path / "sd1_source/BUILD/TOUCH/analysis/TOUCH.dll"
    write_bytes(binary, b"MZ")
    report = tmp_path / "reports/reccmp/TOUCH.json"
    write_text(report, "{}")
    os.utime(report, (1_000_000, 1_000_000))
    document = {"targets": {"TOUCH": {"path": str(binary)}}}
    check = doctor.check_reports(tmp_path, document)
    assert check.status == doctor.WARN
    assert "report older" in check.detail

    write_text(tmp_path / "reports/reccmp/_tmp_x.json", "{}")
    check = doctor.check_reports(tmp_path, {"targets": {"TOUCH": {"path": str(binary)}}})
    assert "_tmp" in check.summary


# --------------------------------------------------------------------------
# source hygiene


def test_source_encoding_utf8_and_bom(tmp_path):
    write_bytes(tmp_path / "sd1_source/TOUCH/a.cpp", b"int x;\n")
    assert doctor.check_source_encoding(tmp_path, {"TOUCH"}).status == doctor.OK

    write_bytes(tmp_path / "sd1_source/TOUCH/b.cpp", b"int x;\xff\n")
    check = doctor.check_source_encoding(tmp_path, {"TOUCH"})
    assert check.status == doctor.FAIL
    assert "b.cpp" in check.detail

    write_bytes(tmp_path / "sd1_source/TOUCH/b.cpp", b"\xef\xbb\xbfint x;\n")
    check = doctor.check_source_encoding(tmp_path, {"TOUCH"})
    assert check.status == doctor.WARN
    assert "BOM" in check.summary


def test_source_scan_skips_build_and_toolchain(tmp_path):
    write_bytes(tmp_path / "sd1_source/BUILD/x/a.cpp", b"\xff")
    write_bytes(tmp_path / "sd1_source/TOOLCHAIN/b.h", b"\xff")
    write_bytes(tmp_path / "sd1_source/TOUCH/ok.cpp", b"int x;\n")
    check = doctor.check_source_encoding(tmp_path, {"TOUCH"})
    assert check.status == doctor.OK
    assert "1 files scanned" in check.summary


def test_source_scan_uses_git_when_available(tmp_path):
    git_repo(tmp_path, {"sd1_source/TOUCH/a.cpp": b"int a;\n"})
    write_bytes(tmp_path / "sd1_source/TOUCH/untracked.cpp", b"\xff")
    check = doctor.check_source_encoding(tmp_path, {"TOUCH"})
    assert check.status == doctor.OK


def test_line_endings_report_counts_and_deviants(tmp_path):
    write_bytes(tmp_path / "sd1_source/TOUCH/a.cpp", b"a\r\nb\r\n")
    write_bytes(tmp_path / "sd1_source/TOUCH/b.cpp", b"a\r\nb\r\n")
    write_bytes(tmp_path / "sd1_source/TOUCH/c.cpp", b"a\nb\n")
    write_bytes(tmp_path / "sd1_source/TOUCH/d.cpp", b"a\r\nb\n")
    check = doctor.check_source_line_endings(tmp_path, {"TOUCH"})
    assert check.status == doctor.OK
    assert "4 files: 2 CRLF, 1 LF, 1 mixed, 0 without newline" in check.summary
    assert "1 differ" in check.summary
    assert "c.cpp" in check.detail


# --------------------------------------------------------------------------
# worktree, disk, orchestration


def test_worktree_dirty_and_clean(tmp_path):
    git_repo(tmp_path, {"sd1_source/TOUCH/a.cpp": b"int a;\n"})
    assert doctor.check_worktree(tmp_path).status == doctor.OK
    write_bytes(tmp_path / "sd1_source/TOUCH/a.cpp", b"int b;\n")
    check = doctor.check_worktree(tmp_path)
    assert check.status == doctor.WARN
    assert "1 dirty path(s)" in check.summary


def test_disk_checks(tmp_path):
    assert "GB free" in doctor.check_disk_free(tmp_path).summary
    assert doctor.check_path_lengths(tmp_path, ["a" * 250]).status == doctor.WARN
    assert doctor.check_path_lengths(tmp_path, ["sd1_source/x.cpp"]).status == doctor.OK


def test_summarize_and_exit_code():
    checks = [
        doctor.Check("a", "source", doctor.OK, "ok"),
        doctor.Check("b", "toolchain", doctor.WARN, "warn", "x", "fix warning"),
        doctor.Check("c", "toolchain", doctor.FAIL, "fail", "y", "fix failure"),
    ]
    report = doctor.summarize(checks)
    assert report["counts"] == {"ok": 1, "warn": 1, "fail": 1}
    assert report["next"][0] == "fix failure"
    assert doctor.exit_code({"counts": {"ok": 1, "warn": 0, "fail": 0}}) == 0
    assert doctor.exit_code({"counts": {"ok": 0, "warn": 1, "fail": 0}}) == 0
    assert doctor.exit_code({"counts": {"ok": 0, "warn": 1, "fail": 0}}, strict=True) == 1
    assert doctor.exit_code({"counts": {"ok": 0, "warn": 0, "fail": 1}}) == 1


def test_collect_quick_and_no_writes(tmp_path):
    full_tree(tmp_path)

    def snapshot() -> list[str]:
        return sorted(str(path.relative_to(tmp_path)) for path in tmp_path.rglob("*"))

    before = snapshot()
    checks = by_id(doctor.collect(tmp_path, quick=True))
    assert "sources.encoding" not in checks
    assert "builds.artifacts" not in checks
    assert "configs.reccmp" in checks
    assert snapshot() == before


def test_cli_json_and_bad_root(tmp_path, capsys):
    full_tree(tmp_path)
    code = doctor.main(["--root", str(tmp_path), "--json", "--quick"])
    report = json.loads(capsys.readouterr().out)
    assert code in (0, 1)
    assert "checks" in report and "counts" in report

    assert doctor.main(["--root", str(tmp_path / "nope")]) == 2
