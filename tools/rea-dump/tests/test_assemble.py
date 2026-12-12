import json
from pathlib import Path

from dumpkit.assemble import assemble_module
from dumpkit.raw import Insn, RawFunction, read_raw, write_raw


def make_raw(tmp_path: Path) -> Path:
    raw = tmp_path / "raw"
    raw.mkdir()
    meta = {
        "binary": "SCRIPT_LIBRIARY.dll",
        "sha256": "a" * 64,
        "provider": "ida",
        "analyser": {"name": "IDA 9.3 (idalib)", "version": "9.3"},
        "image_base": 0x10000000,
        "sections": [{"name": ".text", "start": 0x10001000, "end": 0x10002000,
                      "exec": True}],
        "externals": [],
        "thunks": [],
        "warnings": [],
    }
    fns = [
        RawFunction(0x10001000, 2, "sub_10001000",
                    [Insn(0x10001000, "ret")],
                    "int sub_10001000() { return 0; }"),
        RawFunction(0x10001100, 1, "sub_10001100",
                    [Insn(0x10001100, "ret")], None, "decompiler failed"),
    ]
    write_raw(raw, meta, fns)
    return raw


def test_assemble_writes_contract_tree(tmp_path):
    raw = make_raw(tmp_path)
    out = tmp_path / "out"
    manifest = assemble_module(raw, out, tool_version="1")
    assert manifest["counts"]["procedures"] == 2
    assert manifest["counts"]["pseudocode_failed"] == 1
    assert sorted(p.name for p in (out / "asm").iterdir()) == [
        "10001000.asm", "10001100.asm"]
    assert (out / "pseudocode" / "functions" / "10001000.c").is_file()
    assert (out / "pseudocode" / "functions" / "10001100.c.error.txt").is_file()
    procs = json.loads((out / "procedures.json").read_text(encoding="utf-8"))
    assert procs[0] == {"addr": "0x10001000", "size": 2, "name": "sub_10001000"}
    index = json.loads((out / "pseudocode" / "index.json").read_text(encoding="utf-8"))
    assert index["counts"] == {"selected": 2, "requested": 2,
                               "written": 1, "failed": 1}
    assert manifest["warnings"]


def test_strict_pseudo_raises_on_failure(tmp_path):
    raw = make_raw(tmp_path)
    try:
        assemble_module(raw, tmp_path / "out", tool_version="1", strict_pseudo=True)
    except RuntimeError as exc:
        assert "10001100" in str(exc)
    else:
        raise AssertionError("strict mode must fail")


def test_missing_binary_classifies_gaps_as_unexplained(tmp_path):
    raw = make_raw(tmp_path)
    manifest = assemble_module(raw, tmp_path / "out", tool_version="1")
    assert manifest["counts"]["gaps_unexplained"] > 0
    assert any("binary" in warning for warning in manifest["warnings"])


def test_manifest_module_is_the_binary_stem(tmp_path):
    raw = make_raw(tmp_path)
    manifest = assemble_module(
        raw, tmp_path / "tree", tool_version="1", module="SOUNDSERVICE"
    )
    assert manifest["module"] == "SOUNDSERVICE"


def test_assemble_drops_bodies_outside_executable_sections(tmp_path):
    raw = make_raw(tmp_path)
    meta, fns = read_raw(raw)
    meta["sections"].append(
        {"name": ".start", "start": 0x10003000, "end": 0x10004000,
         "exec": False}
    )
    fns.append(
        RawFunction(0x10003000, 2, "DllEntryPoint",
                    [Insn(0x10003000, "ret")], "int x() { return 0; }")
    )
    write_raw(raw, meta, fns)

    out = tmp_path / "out"
    manifest = assemble_module(raw, out, tool_version="1")

    assert manifest["counts"]["procedures"] == 2
    procedures = json.loads((out / "procedures.json").read_text())
    assert [item["addr"] for item in procedures] == [
        "0x10001000", "0x10001100"]
    assert not (out / "asm" / "10003000.asm").exists()
    assert not (
        out / "pseudocode" / "functions" / "10003000.c"
    ).exists()


def test_assemble_records_dropped_bodies_in_manifest(tmp_path):
    raw = make_raw(tmp_path)
    meta, fns = read_raw(raw)
    meta["sections"].append(
        {"name": ".start", "start": 0x10003000, "end": 0x10004000,
         "exec": False}
    )
    fns.append(
        RawFunction(0x10003000, 2, "DllEntryPoint",
                    [Insn(0x10003000, "ret")], "int x() { return 0; }")
    )
    write_raw(raw, meta, fns)

    out = tmp_path / "out"
    manifest = assemble_module(raw, out, tool_version="1")

    assert manifest["counts"]["bodies_dropped"] == 1
    assert any(
        "outside executable sections dropped" in warning
        and "0x10003000" in warning
        for warning in manifest["warnings"]
    )
    assert not (out / "asm" / "10003000.asm").exists()


def test_exec_section_filter_uses_flags_not_names(tmp_path):
    raw = tmp_path / "raw"
    raw.mkdir()
    meta = {
        "binary": "ODD.dll",
        "sha256": "c" * 64,
        "provider": "ida",
        "analyser": {"name": "IDA 9.3 (idalib)", "version": "9.3"},
        "image_base": 0x10000000,
        "sections": [
            {"name": ".texec", "start": 0x10001000, "end": 0x10002000,
             "exec": True},
            {"name": ".text", "start": 0x10003000, "end": 0x10004000,
             "exec": False},
        ],
        "externals": [],
        "thunks": [],
        "warnings": [],
    }
    fns = [
        RawFunction(0x10001000, 2, "kept",
                    [Insn(0x10001000, "ret")], "int kept() { return 0; }"),
        RawFunction(0x10003000, 2, "dropped",
                    [Insn(0x10003000, "ret")], "int dropped() { return 0; }"),
    ]
    write_raw(raw, meta, fns)

    out = tmp_path / "out"
    manifest = assemble_module(raw, out, tool_version="1")

    assert manifest["counts"]["procedures"] == 1
    procedures = json.loads((out / "procedures.json").read_text())
    assert [item["addr"] for item in procedures] == ["0x10001000"]
    assert (out / "asm" / "10001000.asm").is_file()
    assert not (out / "asm" / "10003000.asm").exists()


def test_assemble_warns_when_body_extends_past_exec_section(tmp_path):
    raw = make_raw(tmp_path)
    meta, fns = read_raw(raw)
    fns.append(
        RawFunction(0x10001FF0, 0x20, "overrun",
                    [Insn(0x10001FF0, "ret")], "int overrun() { return 0; }")
    )
    write_raw(raw, meta, fns)

    out = tmp_path / "out"
    manifest = assemble_module(raw, out, tool_version="1")

    # The body is kept (not truncated); only a warning records the overrun.
    assert manifest["counts"]["procedures"] == 3
    assert (out / "asm" / "10001FF0.asm").is_file()
    assert any(
        "0x10001ff0" in warning
        and "0x10" in warning
        and "past executable section end 0x10002000" in warning
        for warning in manifest["warnings"]
    )


def test_assemble_writes_lines_json(tmp_path):
    raw = make_raw(tmp_path)
    out = tmp_path / "out"
    manifest = assemble_module(raw, out, tool_version="1")
    document = json.loads((out / "lines.json").read_text(encoding="utf-8"))
    assert document["hints"] == []
    assert manifest["artifacts"]["lines"] == "lines.json"


def test_assemble_writes_vtables_and_globals(tmp_path):
    raw = make_raw(tmp_path)
    out = tmp_path / "out"
    manifest = assemble_module(raw, out, tool_version="1")
    assert json.loads((out / "vtables.json").read_text())["vtables"] == []
    assert json.loads((out / "globals.json").read_text())["globals"] == []
    assert manifest["artifacts"]["vtables"] == "vtables.json"
    assert manifest["artifacts"]["globals"] == "globals.json"
