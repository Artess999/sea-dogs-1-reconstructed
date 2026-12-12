"""Tests for tools/recon/doctor.py.

Every check gets its own fake tree under ``tmp_path``; nothing touches the real
workspace.  The junction tests are skipped when the machine refuses
``mklink /J`` (unprivileged or non-Windows).
"""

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


# --------------------------------------------------------------------------
# helpers
# --------------------------------------------------------------------------


def write_bytes(path: Path, data: bytes) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)


def write_text(path: Path, text: str, encoding: str = "utf-8") -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding=encoding)


def by_id(checks) -> dict:
    return {check.id: check for check in checks}


def make_junction(link: Path, target: Path) -> None:
    if os.name != "nt":
        pytest.skip("junctions are a Windows feature")
    link.parent.mkdir(parents=True, exist_ok=True)
    proc = subprocess.run(
        ["cmd", "/c", "mklink", "/J", str(link), str(target)],
        capture_output=True,
    )
    if proc.returncode != 0:
        pytest.skip(
            "mklink /J refused: "
            + (proc.stdout + proc.stderr).decode("oem", "replace")
        )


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


def make_toolchain(
    root: Path,
    bins=("cl.exe", "link.exe", "rc.exe"),
    psdk: bool = True,
    dx8: bool = True,
) -> None:
    toolchain = root / "k3_source" / "TOOLCHAIN"
    for name in bins:
        write_bytes(toolchain / "VC7" / "bin" / name, b"MZ")
    if psdk:
        write_bytes(toolchain / "PSDK" / "Include" / "windows.h", b"/* */")
    if dx8:
        write_bytes(toolchain / "DX81SDK" / "include" / "d3d8.h", b"/* */")


def make_variants(root: Path, headers, extra_files=()) -> Path:
    directory = root / "tools" / "recon" / "header_variants"
    write_text(directory / "variants.json", json.dumps({"headers": headers}))
    for name in extra_files:
        write_bytes(directory / name, b"// variant\n")
    return directory


def make_variant_files(directory: Path, names) -> None:
    for name in names:
        write_bytes(directory / name, b"// variant\n")


# --------------------------------------------------------------------------
# YAML loading (PyYAML and the stdlib fallback)
# --------------------------------------------------------------------------

CONFIG_SAMPLE = """\
# generated file
targets:
  alpha:
    path: D:/build/alpha.dll
    pdb: D:/build/alpha.pdb
    data-sources:
      - reccmp/data/alpha.csv
  beta:
    path: "D:/build/beta.dll"
"""


def test_mini_yaml_parses_nested_targets():
    document = doctor._mini_yaml(CONFIG_SAMPLE)
    assert document["targets"]["alpha"]["path"] == "D:/build/alpha.dll"
    assert document["targets"]["alpha"]["data-sources"] == ["reccmp/data/alpha.csv"]
    assert document["targets"]["beta"]["path"] == "D:/build/beta.dll"


def test_mini_yaml_drops_comments_and_trailing_colons():
    document = doctor._mini_yaml("a: 1  # note\nb:\n  c: 2\n")
    assert document == {"a": "1", "b": {"c": "2"}}


def test_load_yaml_prefers_pyyaml_or_falls_back():
    document = doctor.load_yaml(CONFIG_SAMPLE)
    assert list(document["targets"]) == ["alpha", "beta"]
    assert document["targets"]["alpha"]["data-sources"] == ["reccmp/data/alpha.csv"]


def test_load_yaml_falls_back_when_pyyaml_is_missing(monkeypatch):
    monkeypatch.setitem(sys.modules, "yaml", None)
    document = doctor.load_yaml(CONFIG_SAMPLE)
    assert document["targets"]["beta"]["path"] == "D:/build/beta.dll"


# --------------------------------------------------------------------------
# 1. canonical build-root junction
# --------------------------------------------------------------------------


def test_build_root_missing_junction_fails(tmp_path):
    repo = tmp_path / "repo"
    (repo / "k3_source").mkdir(parents=True)
    check = doctor.check_build_root(repo, str(tmp_path / "not-there"))
    assert check.status == doctor.FAIL
    assert "missing" in check.summary


def test_build_root_junction_to_repo_is_ok(tmp_path):
    repo = tmp_path / "repo"
    (repo / "k3_source").mkdir(parents=True)
    link = tmp_path / "drive" / "drive_v2"
    make_junction(link, repo / "k3_source")

    check = doctor.check_build_root(repo, str(link))
    assert check.status == doctor.OK
    assert "->" in check.summary
    assert str(repo / "k3_source") in check.detail


def test_build_root_junction_elsewhere_fails(tmp_path):
    repo = tmp_path / "repo"
    (repo / "k3_source").mkdir(parents=True)
    other = tmp_path / "farm" / "k3_source"
    other.mkdir(parents=True)
    link = tmp_path / "drive" / "drive_v2"
    make_junction(link, other)

    check = doctor.check_build_root(repo, str(link))
    assert check.status == doctor.FAIL
    assert "expected" in check.summary.lower()


def test_build_root_junction_case_insensitive_compare(tmp_path):
    repo = tmp_path / "Repo"
    (repo / "k3_source").mkdir(parents=True)
    resolved = doctor.resolve_path(str(repo / "k3_source"))
    assert doctor._norm(resolved.upper()) == doctor._norm(str(repo / "k3_source"))


def test_build_root_accepts_junction_to_junction(tmp_path):
    """A farm worktree is itself a junction: compare resolved targets."""
    real = tmp_path / "realsrc"
    real.mkdir()
    repo = tmp_path / "repo"
    repo.mkdir()
    make_junction(repo / "k3_source", real)
    link = tmp_path / "drive" / "drive_v2"
    make_junction(link, repo / "k3_source")

    check = doctor.check_build_root(repo, str(link))
    assert check.status == doctor.OK
    assert doctor._norm(check.summary.split(" -> ")[1]) == doctor._norm(str(real))


def test_build_root_dangling_junction_fails_with_repair(tmp_path):
    target = tmp_path / "gone"
    target.mkdir()
    link = tmp_path / "drive" / "drive_v2"
    make_junction(link, target)
    os.rmdir(target)

    assert os.path.lexists(link) and not os.path.exists(link)
    check = doctor.check_build_root(tmp_path / "repo", str(link))
    assert check.status == doctor.FAIL
    assert "dangling" in check.summary
    assert "rmdir" in check.advice


# --------------------------------------------------------------------------
# 2. toolchain
# --------------------------------------------------------------------------


def test_toolchain_complete_is_ok(tmp_path):
    make_toolchain(tmp_path)
    checks = by_id(doctor.check_toolchain(tmp_path))
    assert {check.status for check in checks.values()} == {doctor.OK}


def test_toolchain_missing_bin_fails_with_name(tmp_path):
    make_toolchain(tmp_path, bins=("cl.exe", "link.exe"))
    checks = by_id(doctor.check_toolchain(tmp_path))
    assert checks["toolchain.vc7"].status == doctor.FAIL
    assert "rc.exe" in checks["toolchain.vc7"].summary
    assert checks["toolchain.psdk"].status == doctor.OK


def test_toolchain_missing_sdk_headers_fail(tmp_path):
    make_toolchain(tmp_path, psdk=False, dx8=False)
    checks = by_id(doctor.check_toolchain(tmp_path))
    assert checks["toolchain.vc7"].status == doctor.OK
    assert checks["toolchain.psdk"].status == doctor.FAIL
    assert checks["toolchain.dx8"].status == doctor.FAIL


# --------------------------------------------------------------------------
# 3. header variants
# --------------------------------------------------------------------------


def variants_doc():
    return [
        {
            "canonical": "Common_h/attributes.h",
            "variants": {"legacy": "legacy.h", "exact": "exact.h"},
            "modules": {"ship": "exact", "sea_ai": "legacy"},
        }
    ]


def test_variants_ok(tmp_path):
    directory = make_variants(tmp_path, variants_doc())
    make_variant_files(directory, ["legacy.h", "exact.h"])
    check = doctor.check_variants(tmp_path, {"ship", "sea_ai"})[0]
    assert check.status == doctor.OK
    assert "2 module assignments" in check.summary


def test_variants_missing_file_fails(tmp_path):
    directory = make_variants(tmp_path, variants_doc())
    make_variant_files(directory, ["legacy.h"])
    check = doctor.check_variants(tmp_path, {"ship", "sea_ai"})[0]
    assert check.status == doctor.FAIL
    assert "exact.h" in check.detail


def test_variants_empty_file_fails(tmp_path):
    directory = make_variants(tmp_path, variants_doc())
    make_variant_files(directory, ["legacy.h", "exact.h"])
    (directory / "exact.h").write_bytes(b"")
    check = doctor.check_variants(tmp_path, {"ship", "sea_ai"})[0]
    assert check.status == doctor.FAIL
    assert "empty" in check.detail


def test_variants_unknown_module_fails(tmp_path):
    directory = make_variants(tmp_path, variants_doc())
    make_variant_files(directory, ["legacy.h", "exact.h"])
    check = doctor.check_variants(tmp_path, {"ship"})[0]
    assert check.status == doctor.FAIL
    assert "sea_ai" in check.detail


def test_variants_unused_file_warns(tmp_path):
    directory = make_variants(tmp_path, variants_doc())
    make_variant_files(directory, ["legacy.h", "exact.h", "spare.h"])
    check = doctor.check_variants(tmp_path, {"ship", "sea_ai"})[0]
    assert check.status == doctor.WARN
    assert "spare.h" in check.summary


def test_variants_malformed_fails(tmp_path):
    directory = tmp_path / "tools" / "recon" / "header_variants"
    directory.mkdir(parents=True)

    write_text(directory / "variants.json", "{not json")
    check = doctor.check_variants(tmp_path, set())[0]
    assert check.status == doctor.FAIL
    assert "invalid JSON" in check.summary

    # modules map to a list: used to crash on `list in dict` (unhashable).
    write_text(
        directory / "variants.json",
        json.dumps(
            {
                "headers": [
                    {
                        "canonical": "Common_h/x.h",
                        "variants": {"a": "a.h"},
                        "modules": {"ship": ["a"]},
                    }
                ]
            }
        ),
    )
    write_bytes(directory / "a.h", b"//\n")
    check = doctor.check_variants(tmp_path, {"ship"})[0]
    assert check.status == doctor.FAIL
    assert "modules" in check.detail

    # variants itself is a list, not a name -> filename object.
    write_text(
        directory / "variants.json",
        json.dumps(
            {
                "headers": [
                    {
                        "canonical": "Common_h/x.h",
                        "variants": ["a.h"],
                        "modules": {"ship": "a"},
                    }
                ]
            }
        ),
    )
    check = doctor.check_variants(tmp_path, {"ship"})[0]
    assert check.status == doctor.FAIL
    assert "variants" in check.detail


# --------------------------------------------------------------------------
# 4. reference PDB path map
# --------------------------------------------------------------------------


def test_pdb_map_counts_absolute_and_relative_sources(tmp_path):
    write_text(
        tmp_path / "tools/recon/ref_pdb_paths.json",
        json.dumps(
            {
                "generated_from": "ref",
                "modules": {
                    "Alpha": {
                        "sources": [
                            r"d:\work\k3\drive_v2\a.cpp",
                            ".\\b.cpp",
                            "D:/work/c.cpp",
                        ]
                    }
                },
            }
        ),
    )
    check = doctor.check_pdb_map(tmp_path)
    assert check.status == doctor.OK
    assert "1 modules" in check.summary
    assert "2 absolute / 1 relative" in check.summary


def test_pdb_map_empty_modules_fails(tmp_path):
    write_text(
        tmp_path / "tools/recon/ref_pdb_paths.json",
        json.dumps({"generated_from": "ref", "modules": {}}),
    )
    check = doctor.check_pdb_map(tmp_path)
    assert check.status == doctor.FAIL


def test_pdb_map_unparsable_fails(tmp_path):
    write_text(tmp_path / "tools/recon/ref_pdb_paths.json", "{oops")
    check = doctor.check_pdb_map(tmp_path)
    assert check.status == doctor.FAIL
    assert "invalid JSON" in check.summary


# --------------------------------------------------------------------------
# 5. reccmp toolchain
# --------------------------------------------------------------------------


def make_venv(root: Path, names) -> None:
    for name in names:
        write_bytes(root / ".venv-reccmp" / "Scripts" / f"{name}.exe", b"MZ")


def test_reccmp_toolchain_all_present_is_ok(tmp_path):
    make_venv(
        tmp_path,
        [
            "reccmp-reccmp",
            "reccmp-datacmp",
            "reccmp-vtable",
            "reccmp-roadmap",
            "reccmp-verexp",
        ],
    )
    check = doctor.check_reccmp_toolchain(tmp_path)
    assert check.status == doctor.OK
    assert "5/5" in check.summary


def test_reccmp_toolchain_optional_missing_warns(tmp_path):
    make_venv(tmp_path, ["reccmp-reccmp"])
    check = doctor.check_reccmp_toolchain(tmp_path)
    assert check.status == doctor.WARN
    assert "reccmp-datacmp" in check.detail


def test_reccmp_toolchain_required_missing_fails(tmp_path):
    make_venv(tmp_path, ["reccmp-datacmp"])
    check = doctor.check_reccmp_toolchain(tmp_path)
    assert check.status == doctor.FAIL
    assert "reccmp-reccmp" in check.summary


def test_reccmp_toolchain_missing_venv_fails(tmp_path):
    check = doctor.check_reccmp_toolchain(tmp_path)
    assert check.status == doctor.FAIL
    assert "missing" in check.summary


# --------------------------------------------------------------------------
# 6. configs
# --------------------------------------------------------------------------


def configs(*target_sets):
    names = doctor.CONFIG_NAMES
    return {
        name: {"targets": {target: {} for target in targets}}
        for name, targets in zip(names, target_sets)
    }


def test_configs_agree_is_ok():
    check = doctor.check_configs(configs(["a", "b"], ["a", "b"], ["a", "b"]), {})
    assert check.status == doctor.OK
    assert "project 2, build 2, user 2" in check.summary


def test_configs_disagree_warns():
    check = doctor.check_configs(configs(["a", "b"], ["a", "b"], ["a", "b", "c"]), {})
    assert check.status == doctor.WARN
    assert "c" in check.detail


def test_configs_parse_error_fails():
    check = doctor.check_configs(
        {"reccmp-project.yml": None, "reccmp-build.yml": None, "reccmp-user.yml": None},
        {"reccmp-project.yml": "mapping values are not allowed here"},
    )
    assert check.status == doctor.FAIL
    assert "reccmp-project.yml" in check.detail


def test_configs_without_targets_fail():
    check = doctor.check_configs(
        {"reccmp-project.yml": {}, "reccmp-build.yml": {}, "reccmp-user.yml": {}},
        {},
    )
    assert check.status == doctor.FAIL


def test_load_configs_reports_unreadable_file(tmp_path):
    _configs, errors = doctor.load_configs(tmp_path)
    assert set(errors) == set(doctor.CONFIG_NAMES)
    assert "cannot read" in errors[doctor.PROJECT_YML]


def test_load_configs_reports_malformed_yaml(tmp_path):
    pytest.importorskip("yaml")
    write_text(tmp_path / "reccmp-project.yml", "targets: [unclosed\n")
    write_text(tmp_path / "reccmp-build.yml", "targets: {}\n")
    write_text(tmp_path / "reccmp-user.yml", "targets: {}\n")
    _configs, errors = doctor.load_configs(tmp_path)
    assert "reccmp-project.yml" in errors
    check = doctor.check_configs(_configs, errors)
    assert check.status == doctor.FAIL


def test_non_utf8_config_fails_without_crashing(tmp_path, capsys):
    """A cp1251 config must be a FAIL, not a UnicodeDecodeError out of main."""
    write_text(tmp_path / "reccmp-project.yml", "targets: {}\n")
    write_text(tmp_path / "reccmp-build.yml", "targets: {}\n")
    # "Привет" in cp1251: invalid UTF-8.
    write_bytes(
        tmp_path / "reccmp-user.yml",
        b"# \xcf\xf0\xe8\xe2\xe5\xf2\ntargets: {}\n",
    )

    configs, errors = doctor.load_configs(tmp_path)
    assert "cannot read" in errors[doctor.USER_YML]
    assert doctor.check_configs(configs, errors).status == doctor.FAIL

    code = doctor.main(["--root", str(tmp_path), "--json", "--quick"])
    assert code == 1
    report = json.loads(capsys.readouterr().out)
    entry = {check["id"]: check for check in report["checks"]}["configs.reccmp"]
    assert entry["status"] == doctor.FAIL
    assert "cannot read" in entry["detail"]


# --------------------------------------------------------------------------
# 7. analysis builds
# --------------------------------------------------------------------------


def build_doc(entries):
    return {"targets": entries}


def test_builds_missing_artifacts_warn(tmp_path):
    present = tmp_path / "BUILD" / "a.dll"
    write_bytes(present, b"MZ")
    document = build_doc(
        {
            "a": {"path": str(present), "pdb": str(tmp_path / "BUILD" / "a.pdb")},
            "b": {"path": str(tmp_path / "BUILD" / "b.dll"), "pdb": ""},
        }
    )
    checks = by_id(doctor.check_builds(tmp_path, document))
    assert checks["builds.artifacts"].status == doctor.WARN
    assert "3 missing artifact(s)" in checks["builds.artifacts"].summary


def test_builds_engine_name_fails(tmp_path):
    binary = tmp_path / "BUILD" / "ENGINE" / "ENGINE.dll"
    pdb = tmp_path / "BUILD" / "ENGINE" / "ENGINE.pdb"
    write_bytes(binary, b"MZ")
    write_bytes(pdb, b"pdb")
    document = build_doc({"ENGINE": {"path": str(binary), "pdb": str(pdb)}})
    checks = by_id(doctor.check_builds(tmp_path, document))
    assert checks["builds.engine"].status == doctor.FAIL
    assert "ENGINE.EXE" in checks["builds.engine"].summary


def test_builds_engine_ok(tmp_path):
    binary = tmp_path / "BUILD" / "ENGINE" / "ENGINE.EXE"
    pdb = tmp_path / "BUILD" / "ENGINE" / "ENGINE.pdb"
    write_bytes(binary, b"MZ")
    write_bytes(pdb, b"pdb")
    document = build_doc({"ENGINE": {"path": str(binary), "pdb": str(pdb)}})
    checks = by_id(doctor.check_builds(tmp_path, document))
    assert checks["builds.engine"].status == doctor.OK
    assert checks["builds.artifacts"].status == doctor.OK


def test_builds_ref_dirs_are_reported(tmp_path):
    write_bytes(
        tmp_path / "k3_source" / "BUILD" / "reccmp" / "alpha" / "ref" / "a.obj",
        b"x",
    )
    (tmp_path / "k3_source" / "BUILD" / "reccmp" / "beta" / "ref").mkdir(parents=True)
    document = build_doc({"alpha": {}, "beta": {}})
    checks = by_id(doctor.check_builds(tmp_path, document))
    assert checks["builds.refs"].status == doctor.WARN
    assert "alpha" in checks["builds.refs"].summary
    assert "1 empty" in checks["builds.refs"].summary


def test_builds_without_config_fails(tmp_path):
    checks = by_id(doctor.check_builds(tmp_path, None))
    assert checks["builds.artifacts"].status == doctor.FAIL
    assert checks["builds.engine"].status == doctor.FAIL


# --------------------------------------------------------------------------
# 8. source hygiene
# --------------------------------------------------------------------------


def test_source_encoding_undecodable_fails(tmp_path):
    # 0x98 is one of the few bytes cp1251 leaves undefined, so this file is not
    # valid cp1251.  The check certifies cp1251 decodability; it cannot by
    # itself prove a file is "not UTF-8" (see the test below).
    write_bytes(tmp_path / "k3_source" / "M" / "a.h", b"int x;\x98\n")
    check = doctor.check_source_encoding(tmp_path, {"M"})
    assert check.status == doctor.FAIL
    assert "a.h" in check.detail


def test_source_encoding_accepts_utf8_cyrillic(tmp_path):
    """Documents the limitation: UTF-8 Cyrillic bytes also decode as cp1251."""
    write_bytes(
        tmp_path / "k3_source" / "M" / "a.h", "// Привет\n".encode("utf-8")
    )
    check = doctor.check_source_encoding(tmp_path, {"M"})
    assert check.status == doctor.OK
    assert "0 undecodable" in check.summary


def test_source_encoding_bom_warns(tmp_path):
    write_bytes(tmp_path / "k3_source" / "M" / "a.h", b"\xef\xbb\xbfint x;\n")
    check = doctor.check_source_encoding(tmp_path, {"M"})
    assert check.status == doctor.WARN
    assert "BOM" in check.summary


def test_source_encoding_clean_is_ok(tmp_path):
    write_bytes(tmp_path / "k3_source" / "M" / "a.h", b"// \xcf\xf0\xe8\xe2\xe5\xf2\n")
    check = doctor.check_source_encoding(tmp_path, {"M"})
    assert check.status == doctor.OK
    assert "1 files scanned" in check.summary


def test_source_scan_skips_build_and_toolchain(tmp_path):
    write_bytes(tmp_path / "k3_source" / "BUILD" / "x" / "a.cpp", b"\x98")
    write_bytes(tmp_path / "k3_source" / "TOOLCHAIN" / "b.h", b"\x98")
    write_bytes(tmp_path / "k3_source" / "M" / "ok.cpp", b"int x;\n")
    check = doctor.check_source_encoding(tmp_path, {"M"})
    assert check.status == doctor.OK
    assert "1 files scanned" in check.summary


def test_source_scan_uses_git_when_available(tmp_path):
    git_repo(tmp_path, {"k3_source/M/a.cpp": b"int a;\n"})
    write_bytes(tmp_path / "k3_source" / "M" / "untracked.cpp", b"\x98")
    check = doctor.check_source_encoding(tmp_path, {"M"})
    assert check.status == doctor.OK, "untracked files must not be scanned"


def test_line_endings_report_counts_and_deviants(tmp_path):
    write_bytes(tmp_path / "k3_source" / "M" / "a.cpp", b"a\r\nb\r\n")
    write_bytes(tmp_path / "k3_source" / "M" / "b.cpp", b"a\r\nb\r\n")
    write_bytes(tmp_path / "k3_source" / "M" / "c.cpp", b"a\nb\n")
    write_bytes(tmp_path / "k3_source" / "M" / "d.cpp", b"a\r\nb\n")
    check = doctor.check_source_line_endings(tmp_path, {"M"})
    assert check.status == doctor.OK
    assert "4 files: 2 CRLF, 1 LF, 1 mixed, 0 without newline" in check.summary
    assert "1 differ" in check.summary
    assert "c.cpp" in check.detail


def test_line_endings_ignores_unknown_directories(tmp_path):
    write_bytes(tmp_path / "k3_source" / "shared" / "a.h", b"a\n")
    write_bytes(tmp_path / "k3_source" / "M" / "b.cpp", b"b\r\n")
    check = doctor.check_source_line_endings(tmp_path, {"M"})
    assert "0 differ" in check.summary
    assert check.status == doctor.OK


# --------------------------------------------------------------------------
# 9. working-tree contamination
# --------------------------------------------------------------------------


def test_worktree_dirty_sources_warn(tmp_path):
    git_repo(tmp_path, {"k3_source/M/a.cpp": b"int a;\n"})
    write_bytes(tmp_path / "k3_source" / "M" / "a.cpp", b"int b;\n")
    check = doctor.check_worktree(tmp_path)
    assert check.status == doctor.WARN
    assert "1 dirty path(s)" in check.summary


def test_worktree_clean_is_ok(tmp_path):
    git_repo(tmp_path, {"k3_source/M/a.cpp": b"int a;\n"})
    check = doctor.check_worktree(tmp_path)
    assert check.status == doctor.OK


def test_worktree_without_git_is_ok(tmp_path):
    (tmp_path / "k3_source").mkdir()
    check = doctor.check_worktree(tmp_path)
    assert check.status == doctor.OK
    assert "unavailable" in check.summary


# --------------------------------------------------------------------------
# 10. report freshness
# --------------------------------------------------------------------------


def test_report_older_than_build_warns(tmp_path):
    binary = tmp_path / "BUILD" / "a.dll"
    write_bytes(binary, b"MZ")
    report = tmp_path / "reports" / "reccmp" / "a.json"
    write_text(report, "{}")
    os.utime(report, (1_000_000, 1_000_000))
    document = build_doc({"a": {"path": str(binary)}})
    check = doctor.check_reports(tmp_path, document)
    assert check.status == doctor.WARN
    assert "report older" in check.detail


def test_report_current_is_ok(tmp_path):
    binary = tmp_path / "BUILD" / "a.dll"
    write_bytes(binary, b"MZ")
    report = tmp_path / "reports" / "reccmp" / "a.json"
    write_text(report, "{}")
    os.utime(binary, (1_000_000, 1_000_000))
    document = build_doc({"a": {"path": str(binary)}})
    check = doctor.check_reports(tmp_path, document)
    assert check.status == doctor.OK
    assert "0 report(s) older" in check.summary


def test_report_missing_is_not_warned(tmp_path):
    binary = tmp_path / "BUILD" / "a.dll"
    write_bytes(binary, b"MZ")
    document = build_doc({"a": {"path": str(binary)}})
    check = doctor.check_reports(tmp_path, document)
    assert check.status == doctor.OK
    assert "1 without report" in check.summary


def test_stray_tmp_reports_warn(tmp_path):
    write_text(tmp_path / "reports" / "reccmp" / "_tmp_x.json", "{}")
    document = build_doc({"a": {"path": str(tmp_path / "none.dll")}})
    check = doctor.check_reports(tmp_path, document)
    assert check.status == doctor.WARN
    assert "_tmp" in check.summary


# --------------------------------------------------------------------------
# 11. disk and paths
# --------------------------------------------------------------------------


def test_disk_free_is_reported(tmp_path):
    check = doctor.check_disk_free(tmp_path)
    assert check.status in {doctor.OK, doctor.WARN, doctor.FAIL}
    assert "GB free" in check.summary


def test_path_length_warns_at_240(tmp_path):
    check = doctor.check_path_lengths(tmp_path, ["a" * 250])
    assert check.status == doctor.WARN
    assert "250" in check.summary


def test_path_length_short_is_ok(tmp_path):
    check = doctor.check_path_lengths(tmp_path, ["k3_source/x.cpp"])
    assert check.status == doctor.OK


# --------------------------------------------------------------------------
# orchestration, JSON shape and CLI
# --------------------------------------------------------------------------


def healthy_tree(root: Path) -> None:
    """A tree where every check passes except builds.engine (no ENGINE target)."""
    make_toolchain(root)
    directory = make_variants(root, variants_doc())
    make_variant_files(directory, ["legacy.h", "exact.h"])
    write_text(
        root / "reccmp-project.yml",
        "targets:\n  ship:\n    filename: ship.dll\n"
        "  sea_ai:\n    filename: sea_ai.dll\n",
    )
    build_lines = ["targets:"]
    user_lines = ["targets:"]
    for name in ("ship", "sea_ai"):
        write_bytes(root / "BUILD" / name / f"{name}.dll", b"MZ")
        write_bytes(root / "BUILD" / name / f"{name}.pdb", b"pdb")
        build_lines += [
            f"  {name}:",
            f"    path: BUILD/{name}/{name}.dll",
            f"    pdb: BUILD/{name}/{name}.pdb",
        ]
        user_lines += [f"  {name}:", f"    path: ref/{name}.dll"]
    write_text(root / "reccmp-build.yml", "\n".join(build_lines) + "\n")
    write_text(root / "reccmp-user.yml", "\n".join(user_lines) + "\n")
    write_text(
        root / "tools/recon/ref_pdb_paths.json",
        json.dumps({"generated_from": "ref", "modules": {"Ship": {"sources": []}}}),
    )
    write_bytes(root / "k3_source" / "Ship" / "ship.cpp", b"int x;\r\n")
    write_bytes(root / "k3_source" / "Sea_ai" / "sea_ai.cpp", b"int y;\r\n")
    make_venv(
        root,
        [
            "reccmp-reccmp",
            "reccmp-datacmp",
            "reccmp-vtable",
            "reccmp-roadmap",
            "reccmp-verexp",
        ],
    )


def minimal_tree(root: Path) -> None:
    make_toolchain(root)
    directory = make_variants(root, variants_doc())
    make_variant_files(directory, ["legacy.h", "exact.h"])
    write_text(
        root / "reccmp-project.yml",
        "targets:\n  ship:\n    filename: ship.dll\n  sea_ai:\n    filename: sea_ai.dll\n",
    )
    write_text(
        root / "reccmp-build.yml",
        "targets:\n  ship:\n    path: ship.dll\n    pdb: ship.pdb\n",
    )
    write_text(
        root / "reccmp-user.yml",
        "targets:\n  ship:\n    path: ref/ship.dll\n",
    )
    write_text(
        root / "tools/recon/ref_pdb_paths.json",
        json.dumps({"generated_from": "ref", "modules": {"Ship": {"sources": []}}}),
    )
    write_bytes(root / "k3_source" / "Ship" / "ship.cpp", b"int x;\r\n")


def test_summarize_shape_and_statuses():
    checks = [
        doctor.Check("a", "build-root", doctor.OK, "ok"),
        doctor.Check("b", "toolchain", doctor.WARN, "warn", "x", "fix the warning"),
        doctor.Check("c", "toolchain", doctor.FAIL, "fail", "y", "fix the failure"),
    ]
    report = doctor.summarize(checks)
    assert set(report) == {"checks", "counts", "next"}
    assert report["counts"] == {"ok": 1, "warn": 1, "fail": 1}
    assert set(report["checks"][0]) == {"id", "group", "status", "summary", "detail"}
    assert report["next"][0] == "fix the failure"
    assert sum(report["counts"].values()) == len(report["checks"])


def test_exit_code_semantics():
    assert doctor.exit_code({"counts": {"ok": 1, "warn": 0, "fail": 0}}) == 0
    assert doctor.exit_code({"counts": {"ok": 0, "warn": 1, "fail": 0}}) == 0
    assert doctor.exit_code({"counts": {"ok": 0, "warn": 1, "fail": 0}}, strict=True) == 1
    assert doctor.exit_code({"counts": {"ok": 0, "warn": 0, "fail": 1}}) == 1


def test_collect_quick_skips_slow_groups(tmp_path):
    minimal_tree(tmp_path)
    checks = by_id(doctor.collect(tmp_path, quick=True, canonical=str(tmp_path / "nope")))
    assert "sources.encoding" not in checks
    assert "sources.line-endings" not in checks
    assert "builds.artifacts" not in checks
    assert "configs.reccmp" in checks


def test_collect_writes_nothing(tmp_path):
    minimal_tree(tmp_path)

    def snapshot() -> list[str]:
        return sorted(str(path.relative_to(tmp_path)) for path in tmp_path.rglob("*"))

    before = snapshot()
    doctor.collect(tmp_path, quick=False, canonical=str(tmp_path / "nope"))
    assert snapshot() == before


def test_collect_does_not_touch_git_index(tmp_path):
    if not git_available():
        pytest.skip("git is not installed")
    git_repo(tmp_path, {"k3_source/Ship/ship.cpp": b"int x;\r\n"})
    index = tmp_path / ".git" / "index"
    before = index.stat().st_mtime_ns

    doctor.collect(tmp_path, quick=True, canonical=str(tmp_path / "k3_source"))

    assert index.stat().st_mtime_ns == before, "--no-optional-locks must keep the index"


def test_main_strict_exits_1_on_warn(tmp_path, capsys):
    healthy_tree(tmp_path)
    args = [
        "--root",
        str(tmp_path),
        "--json",
        "--junction",
        str(tmp_path / "k3_source"),
    ]
    assert doctor.main(args) == 0
    report = json.loads(capsys.readouterr().out)
    assert report["counts"] == {"ok": 16, "warn": 1, "fail": 0}
    assert {check["id"] for check in report["checks"] if check["status"] == doctor.WARN} == {
        "builds.engine"
    }

    assert doctor.main(args + ["--strict"]) == 1
    capsys.readouterr()


def test_main_json_prints_machine_summary(tmp_path, capsys):
    minimal_tree(tmp_path)
    code = doctor.main(
        ["--root", str(tmp_path), "--json", "--quick", "--junction", str(tmp_path / "nope")]
    )
    assert code == 1  # the junction is deliberately absent in this fixture
    report = json.loads(capsys.readouterr().out)
    assert report["counts"]["fail"] >= 1
    assert any(check["id"] == "build-root.junction" for check in report["checks"])
    assert isinstance(report["next"], list)


def test_main_human_report_lists_groups(tmp_path, capsys):
    minimal_tree(tmp_path)
    code = doctor.main(
        ["--root", str(tmp_path), "--quick", "--junction", str(tmp_path / "nope")]
    )
    assert code == 1
    output = capsys.readouterr().out
    assert "read-only health check" in output
    assert "BUILD ROOT" in output
    assert "What to do next" in output


def test_main_rejects_missing_root(tmp_path, capsys):
    code = doctor.main(["--root", str(tmp_path / "absent"), "--json"])
    assert code == 2
    assert "not a directory" in capsys.readouterr().err
