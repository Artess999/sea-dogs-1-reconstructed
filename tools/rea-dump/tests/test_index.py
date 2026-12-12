import json
from pathlib import Path

import pytest

from dumpkit.index import build_index, search


def _module(root: Path, provider: str, name: str) -> None:
    mod = root / provider / name
    (mod / "asm").mkdir(parents=True)
    (mod / "pseudocode" / "functions").mkdir(parents=True)
    (mod / "pseudocode" / "functions" / "10001000.c").write_text(
        "// pseudo\n", encoding="utf-8")
    (mod / "asm" / "10001000.asm").write_text(
        "0x10001000: ret\n", encoding="utf-8")
    (mod / "procedures.json").write_text(
        json.dumps(
            [
                {
                    "addr": "0x10001000",
                    "size": 0x30,
                    "name": "sub_10001000",
                    "files": ["touch"],
                    "names": ["Touch::IsSinked"],
                },
            ]
        ),
        encoding="utf-8",
    )
    (mod / "manifest.json").write_text(
        json.dumps(
            {
                "module": name,
                "counts": {
                    "procedures": 1,
                    "pseudocode_failed": 0,
                    "gaps_unexplained": 0,
                },
            }
        ),
        encoding="utf-8",
    )
    (mod / "xrefs.json").write_text(
        json.dumps(
            {
                "functions": [
                    {
                        "address": "0x10001000",
                        "callers": ["0x10002000"],
                        "callees": [],
                        "strings": [
                            {"address": "0x10030000", "value": "Assert failed"}
                        ],
                        "data": [],
                    }
                ]
            }
        ),
        encoding="utf-8",
    )
    (mod / "lines.json").write_text(
        json.dumps(
            {
                "hints": [
                    {
                        "file": '".\\\\touch.cpp"',
                        "line": 126,
                        "address": "0x10001010",
                    }
                ]
            }
        ),
        encoding="utf-8",
    )


def test_build_and_find_by_address_and_file(tmp_path):
    rea = tmp_path / "rea"
    _module(rea, "ida", "touch")
    out = rea / "index.sqlite"
    counts = build_index(rea, out)
    assert counts["functions"] == 1
    by_addr = search(out, addr=0x10001010)
    assert by_addr[0]["module"] == "touch"
    by_file = search(out, file="touch.cpp")
    assert by_file[0]["name"] == "sub_10001000"
    assert by_file[0]["alias"] == "Touch::IsSinked"
    assert search(out, string="Assert")[0]["module"] == "touch"


def test_rebuild_keeps_old_index_on_failure(tmp_path):
    rea = tmp_path / "rea"
    _module(rea, "ida", "touch")
    out = rea / "index.sqlite"
    build_index(rea, out)

    bad = rea / "ida" / "bad"
    bad.mkdir()
    (bad / "procedures.json").write_text("{", encoding="utf-8")
    with pytest.raises(Exception):
        build_index(rea, out)
    assert search(out, module="touch")


def test_find_address_falls_back_to_nearest(tmp_path):
    rea = tmp_path / "rea"
    _module(rea, "ida", "touch")
    out = rea / "index.sqlite"
    build_index(rea, out)
    rows = search(out, addr=0x10002000)
    assert rows[0]["module"] == "touch"
    assert rows[0]["nearest"] is True


def test_index_uses_crosscheck_alias(tmp_path):
    rea = tmp_path / "rea"
    _module(rea, "ida", "touch")
    mod = rea / "ida" / "touch"
    (mod / "procedures.json").write_text(json.dumps([
        {"addr": "0x10001000", "size": 0x30, "name": "sub_10001000"}]),
        encoding="utf-8")
    (mod / "crosscheck.json").write_text(json.dumps({
        "name_aliases": [{"address": "0x10001000", "ida": "sub_10001000",
                          "ghidra": "Touch::IsSinked"}]}), encoding="utf-8")
    out = rea / "index.sqlite"
    build_index(rea, out)
    rows = search(out, name="Touch")
    assert rows[0]["alias"] == "Touch::IsSinked"


def test_index_keeps_the_module_name_when_an_alias_exists(tmp_path):
    rea = tmp_path / "rea"
    _module(rea, "ida", "touch")
    mod = rea / "ida" / "touch"
    (mod / "procedures.json").write_text(json.dumps([
        {"addr": "0x10001000", "size": 0x30, "name": "sub_10001000"}]),
        encoding="utf-8")
    (mod / "crosscheck.json").write_text(json.dumps({
        "name_aliases": [{"address": "0x10001000", "ida": "sub_10001000",
                          "ghidra": "Touch::IsSinked"}]}), encoding="utf-8")
    out = rea / "index.sqlite"
    build_index(rea, out)
    rows = search(out, module="touch")
    assert rows and all(row["module"] == "touch" for row in rows)


def test_index_falls_back_to_asm_for_old_dumps(tmp_path):
    rea = tmp_path / "rea"
    _module(rea, "ida", "touch")
    mod = rea / "ida" / "touch"
    (mod / "procedures.json").write_text(json.dumps([
        {"addr": "0x10001000", "size": 0x30, "name": "sub_10001000"}]),
        encoding="utf-8")
    (mod / "asm" / "10001000.asm").write_text(
        '0x10001000: push offset aTouchCpp ; ".\\\\touch.cpp"\\n',
        encoding="utf-8")
    out = rea / "index.sqlite"
    build_index(rea, out)
    assert search(out, file="touch.cpp")


def test_find_by_file_matches_a_whole_stem(tmp_path):
    rea = tmp_path / "rea"
    _module(rea, "ida", "touch")
    out = rea / "index.sqlite"
    build_index(rea, out)
    assert search(out, file="touch.cpp")
    assert search(out, file="tou") == []


def test_index_paths_are_module_relative(tmp_path):
    rea = tmp_path / "rea"
    _module(rea, "ida", "touch")
    out = rea / "index.sqlite"
    build_index(rea, out)
    row = search(out, module="touch")[0]
    assert row["pseudo_path"] == "pseudocode/functions/10001000.c"
    assert row["asm_path"] == "asm/10001000.asm"
