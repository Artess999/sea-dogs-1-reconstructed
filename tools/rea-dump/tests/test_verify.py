import json
from pathlib import Path

import pytest

from dumpkit.verify import verify_module


def test_verify_warns_on_ghidra_pseudo_failure(tmp_path):
    mod = tmp_path / "ghidra" / "a"
    (mod / "asm").mkdir(parents=True)
    (mod / "pseudocode" / "functions").mkdir(parents=True)
    (mod / "procedures.json").write_text(json.dumps([
        {"addr": "0x10001000", "size": 1, "name": "FUN_10001000"}]), encoding="utf-8")
    (mod / "asm" / "10001000.asm").write_text(
        '0x10001000: ret ; "x.cpp"\n', encoding="utf-8")
    (mod / "pseudocode" / "functions" / "10001000.c.error.txt").write_text("timeout")
    (mod / "pseudocode" / "index.json").write_text(json.dumps({
        "counts": {"failed": 1}}))
    (mod / "coverage.json").write_text(json.dumps({
        "after": {"unexplained": []}}))
    (mod / "manifest.json").write_text(json.dumps({
        "counts": {"procedures": 1, "asm_files": 1, "asm_errors": 0,
                   "pseudocode_files": 0, "pseudocode_failed": 1,
                   "gaps_unexplained": 0},
        "warnings": ["pseudocode incomplete (ghidra): 1 failed"]}))
    checks = verify_module(mod)
    by_name = {c.name: c for c in checks}
    assert by_name["pseudocode"].ok is True
    assert "1 failed" in by_name["pseudocode"].detail


def _write_module(tmp_path, provider, name="m", *, procedures=1, pseudo_failed=0,
                  unexplained=(), crosscheck="missing", asm_body="0x10001000: ret\n"):
    """Build a minimal module tree and return its directory."""
    mod = tmp_path / provider / name
    (mod / "asm").mkdir(parents=True)
    (mod / "pseudocode" / "functions").mkdir(parents=True)

    addrs = [0x10001000 + i * 0x10 for i in range(procedures)]
    for i, addr in enumerate(addrs):
        (mod / "asm" / f"{addr:X}.asm").write_text(asm_body, encoding="utf-8")
        if i < procedures - pseudo_failed:
            (mod / "pseudocode" / "functions" / f"{addr:X}.c").write_text("// x\n")
        else:
            (mod / "pseudocode" / "functions" / f"{addr:X}.c.error.txt").write_text(
                "timeout")

    (mod / "procedures.json").write_text(json.dumps([
        {"addr": f"0x{addr:x}", "size": 1, "name": f"sub_{addr:X}"}
        for addr in addrs
    ]), encoding="utf-8")
    (mod / "pseudocode" / "index.json").write_text(json.dumps({
        "counts": {"failed": pseudo_failed}}))
    (mod / "coverage.json").write_text(json.dumps({
        "after": {"unexplained": list(unexplained)}}))
    (mod / "manifest.json").write_text(json.dumps({
        "provider": {"id": provider},
        "counts": {"procedures": procedures, "asm_files": procedures,
                   "asm_errors": 0,
                   "pseudocode_files": procedures - pseudo_failed,
                   "pseudocode_failed": pseudo_failed}}))
    if crosscheck != "missing":
        (mod / "crosscheck.json").write_text(json.dumps(crosscheck))
    return mod


def test_ida_pseudocode_failure_is_informational(tmp_path):
    # Hex-Rays cannot decompile x87 CRT math helpers in the Debug build, so a
    # failed decompilation is recorded (.c.error.txt) and reported, never a
    # hard gate failure.  The completeness gate is coverage + crosscheck.
    mod = _write_module(tmp_path, "ida", pseudo_failed=1)
    checks = verify_module(mod)
    by_name = {c.name: c for c in checks}
    assert by_name["pseudocode"].ok is True
    assert "1 failed" in by_name["pseudocode"].detail


def test_ida_coverage_fails_on_unexplained_gap(tmp_path):
    mod = _write_module(tmp_path, "ida", unexplained=["0x10001010"])
    checks = verify_module(mod)
    by_name = {c.name: c for c in checks}
    assert by_name["coverage"].ok is False
    assert "0x10001010" in by_name["coverage"].detail


def test_ghidra_coverage_order_baseline_skipped(tmp_path):
    mod = _write_module(tmp_path, "ghidra", unexplained=["0x10001010"])
    checks = verify_module(mod)
    by_name = {c.name: c for c in checks}
    assert by_name["coverage"].skipped is True
    assert by_name["order"].skipped is True
    assert by_name["baseline"].skipped is True
    assert by_name["coverage"].ok is True


def test_crosscheck_missing_fails_with_require_both(tmp_path):
    mod = _write_module(tmp_path, "ida")
    without = {c.name: c for c in verify_module(mod)}
    assert without["crosscheck"].skipped is True
    with_req = {c.name: c for c in verify_module(mod, require_both=True)}
    assert with_req["crosscheck"].ok is False


def test_crosscheck_not_ok_fails(tmp_path):
    mod = _write_module(
        tmp_path, "ida",
        crosscheck={"ok": False, "ghidra_only": [{"address": "0x10002000"}],
                    "unclassified": []},
    )
    checks = verify_module(mod)
    by_name = {c.name: c for c in checks}
    assert by_name["crosscheck"].ok is False


def test_manifest_mismatch_fails(tmp_path):
    mod = _write_module(tmp_path, "ida")
    manifest = json.loads((mod / "manifest.json").read_text(encoding="utf-8"))
    manifest["counts"]["asm_files"] = 2
    (mod / "manifest.json").write_text(json.dumps(manifest), encoding="utf-8")
    checks = verify_module(mod)
    by_name = {c.name: c for c in checks}
    assert by_name["manifest"].ok is False


def test_procedures_malformed_entry_fails_gracefully(tmp_path):
    mod = _write_module(tmp_path, "ida")
    (mod / "procedures.json").write_text(json.dumps([
        {"addr": "0x10001000", "size": 1, "name": "x"},
        "junk",
    ]), encoding="utf-8")
    checks = verify_module(mod)
    by_name = {c.name: c for c in checks}
    assert by_name["procedures"].ok is False
    assert "entry[1]" in by_name["procedures"].detail
    assert "str" in by_name["procedures"].detail


def test_procedures_not_a_list_fails_gracefully(tmp_path):
    mod = _write_module(tmp_path, "ida")
    (mod / "procedures.json").write_text(json.dumps({"addr": "0x10001000"}))
    checks = verify_module(mod)
    by_name = {c.name: c for c in checks}
    assert by_name["procedures"].ok is False
    assert "not a list" in by_name["procedures"].detail


def test_ghidra_coverage_missing_file_skipped(tmp_path):
    mod = _write_module(tmp_path, "ghidra")
    (mod / "coverage.json").unlink()
    checks = verify_module(mod)
    by_name = {c.name: c for c in checks}
    assert by_name["coverage"].skipped is True
    assert by_name["coverage"].ok is True


def test_provider_id_case_is_normalized(tmp_path):
    mod = _write_module(tmp_path, "ghidra")
    manifest = json.loads((mod / "manifest.json").read_text(encoding="utf-8"))
    manifest["provider"]["id"] = "Ghidra"
    (mod / "manifest.json").write_text(json.dumps(manifest), encoding="utf-8")
    checks = verify_module(mod)
    by_name = {c.name: c for c in checks}
    assert by_name["coverage"].skipped is True


def test_baseline_script_libriary_ida(tmp_path):
    # 184 procedures at 0x10001000 + i*0x10; i=43 is exactly 0x100012B0.
    mod = _write_module(tmp_path, "ida", name="SCRIPT_LIBRIARY", procedures=184)
    checks = verify_module(mod)
    by_name = {c.name: c for c in checks}
    assert by_name["baseline"].ok is True


def test_baseline_below_threshold_fails(tmp_path):
    mod = _write_module(tmp_path, "ida", name="SCRIPT_LIBRIARY", procedures=183)
    checks = verify_module(mod)
    by_name = {c.name: c for c in checks}
    assert by_name["baseline"].ok is False


def test_baseline_skipped_for_non_script_libriary(tmp_path):
    mod = _write_module(tmp_path, "ida", name="OTHER")
    checks = verify_module(mod)
    by_name = {c.name: c for c in checks}
    assert by_name["baseline"].skipped is True
from dumpkit.verify import verify_targets


def test_verify_all_lists_missing_target(tmp_path):
    _write_module(tmp_path / "rea", "ida", "touch")
    bins = tmp_path / "ref" / "Modules"
    bins.mkdir(parents=True)
    (bins / "touch.dll").write_bytes(b"x")
    (bins / "SOUNDSERVICE.DLL").write_bytes(b"x")
    checks = verify_targets(
        tmp_path / "rea", [tmp_path / "ref"], require_targets=True
    )
    assert any(not c.ok and "SOUNDSERVICE" in c.detail for c in checks)


def test_accepted_gap_is_reported_not_failed(tmp_path):
    mod = _write_module(tmp_path, "ida", "LOCATION", unexplained=["0x10001010"])
    accepted = {"modules": {"LOCATION": {
        "allow_unexplained": ["0x10001010"], "reason": "string literal"}}}
    checks = verify_module(mod, accepted=accepted)
    coverage = {c.name: c for c in checks}["coverage"]
    assert coverage.ok is True
    assert "accepted" in coverage.detail


def test_unlisted_gap_still_fails(tmp_path):
    mod = _write_module(tmp_path, "ida", "LOCATION", unexplained=["0x10001010"])
    accepted = {"modules": {"LOCATION": {
        "allow_unexplained": [], "reason": "string literal"}}}
    checks = verify_module(mod, accepted=accepted)
    assert {c.name: c for c in checks}["coverage"].ok is False


def test_new_gap_beyond_allowlist_fails(tmp_path):
    mod = _write_module(
        tmp_path, "ida", "LOCATION",
        unexplained=["0x10001010", "0x10001020"],
    )
    accepted = {"modules": {"LOCATION": {
        "allow_unexplained": ["0x10001010"], "reason": "string literal"}}}
    checks = verify_module(mod, accepted=accepted)
    coverage = {c.name: c for c in checks}["coverage"]
    assert coverage.ok is False
    assert "0x10001020" in coverage.detail


def test_verify_all_skips_hidden_temp_dirs(tmp_path):
    _write_module(tmp_path / "rea", "ida", "touch")
    (tmp_path / "rea" / "ida" / ".tmp-123").mkdir()
    checks = verify_targets(tmp_path / "rea", [tmp_path / "ref"])
    assert not any("manifest.json missing" in c.detail for c in checks)
