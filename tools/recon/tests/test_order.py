"""Tests for the ref-vs-ours layout ordering tool."""

import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import order  # noqa: E402
from order import OurFunc, RefFunc  # noqa: E402


def test_parse_source_refs_from_asm_comments():
    asm = """
0x10001015: push offset aBlastCpp; ".\\blast.cpp"
0x10001020: push 49h ; 'I'
0x10001030: push offset aLocatorCpp; "d:\\work\\k3\\drive_v2\\locator\\Locator.cpp"
0x10001040: mov eax, ds:0x10030000
"""
    assert order.parse_source_refs(asm) == {"blast", "locator"}


def test_parse_source_refs_ignores_non_source_strings():
    asm = 'push offset aMsg; "not a source file"\npush offset aH; ".\\\\foo.h"\n'
    assert order.parse_source_refs(asm) == {"foo"}


def test_match_exact_handles_aliases_at_one_address():
    ref = [RefFunc(0x10001000, 0x10, "?AddGeometry@BLAST@@QAEXPADJ@Z")]
    ours = [
        OurFunc(
            0x10001000,
            0x10,
            ("?AddGeometry@BLAST@@QAEXPADJ@Z", "??0ENTITY@@QAE@XZ"),
            "blast.obj",
        )
    ]
    pairs = order.match_exact(ref, ours)
    assert [(p.ref.addr, p.our.addr) for p in pairs] == [(0x10001000, 0x10001000)]


def test_match_exact_is_case_insensitive_and_monotonic():
    ref = [
        RefFunc(0x10001000, 0x10, "Alpha"),
        RefFunc(0x10001010, 0x10, "BETA"),
    ]
    ours = [
        OurFunc(0x10001000, 0x10, ("alpha",), "a.obj"),
        OurFunc(0x10001010, 0x10, ("beta",), "b.obj"),
    ]
    pairs = order.match_exact(ref, ours)
    assert [p.ref.name for p in pairs] == ["Alpha", "BETA"]


def test_delta_runs_groups_equal_shifts():
    pairs = [
        order.Pair(RefFunc(0x10001000, 0x10, "a"), OurFunc(0x10001000, 0x10, ("a",), "a.obj")),
        order.Pair(RefFunc(0x10001010, 0x10, "b"), OurFunc(0x10001010, 0x10, ("b",), "a.obj")),
        order.Pair(RefFunc(0x10002020, 0x10, "c"), OurFunc(0x10001020, 0x10, ("c",), "b.obj")),
        order.Pair(RefFunc(0x10002030, 0x10, "d"), OurFunc(0x10001030, 0x10, ("d",), "b.obj")),
        order.Pair(RefFunc(0x10003140, 0x10, "e"), OurFunc(0x10001040, 0x10, ("e",), "c.obj")),
    ]
    runs = order.delta_runs(pairs)
    assert [r.delta for r in runs] == [0, 0x1000, 0x2100]
    assert [r.count for r in runs] == [2, 2, 1]


def test_align_by_size_keeps_order_and_skips_mismatches():
    ref = [
        RefFunc(0x1000, 0x10, "r1"),
        RefFunc(0x1010, 0x20, "r2"),
        RefFunc(0x1030, 0x30, "r3"),
    ]
    ours = [
        OurFunc(0x2000, 0x10, ("o1",), "a.obj"),
        OurFunc(0x2010, 0x30, ("o3",), "b.obj"),
    ]
    pairs = order.align_by_size(ref, ours)
    assert [(p.ref.name, p.our.names[0]) for p in pairs] == [("r1", "o1"), ("r3", "o3")]


def test_align_functions_prefers_position_over_duplicate_name():
    ref = [
        RefFunc(0x1000, 0x10, "_memcpy"),
        RefFunc(0x1010, 0x20, "_memcpy_0"),
    ]
    ours = [
        OurFunc(0x2000, 0x10, ("_memmove",), "memmove.obj"),
        OurFunc(0x2010, 0x20, ("_memcpy",), "memcpy.obj"),
    ]
    pairs = order.align_functions(ref, ours)
    assert [(p.ref.addr, p.our.addr) for p in pairs] == [(0x1000, 0x2000), (0x1010, 0x2010)]


def test_lcs_pairs_ignores_inserted_units():
    left = ["a.obj", "b.obj", "c.obj"]
    right = ["x.obj", "a.obj", "b.obj", "c.obj"]
    assert order.lcs_pairs(left, right) == [(0, 1), (1, 2), (2, 3)]


def test_unit_blocks_merges_consecutive_units():
    funcs = [
        OurFunc(0x1000, 0x10, ("a1",), "a.obj"),
        OurFunc(0x1010, 0x10, ("a2",), "a.obj"),
        OurFunc(0x1020, 0x10, ("b1",), "b.obj"),
        OurFunc(0x1030, 0x10, ("a3",), "a.obj"),
    ]
    blocks = order.unit_blocks(funcs)
    assert [(b.unit, b.start, b.end) for b in blocks] == [
        ("a.obj", 0x1000, 0x1020),
        ("b.obj", 0x1020, 0x1030),
        ("a.obj", 0x1030, 0x1040),
    ]


def test_our_functions_from_map_filters_non_code_and_computes_sizes():
    map_text = """ locator

 Preferred load address is 10000000

 Start         Length     Name                   Class
 0001:00000000 00000100H .text                   CODE
 0002:00000000 00000010H .rdata                  DATA

  Address         Publics by Value              Rva+Base     Lib:Object

 0000:00000000       __except_list              00000000     <absolute>
 0001:00000000       ?A@@YAXXZ                  10000000 f   a.obj
 0001:00000040       ?B@@YAXXZ                  10000040 f   b.obj
 0002:00000000       ?data@@3HA                 10000100     b.obj

  entry point at        0001:00000000
"""
    funcs = order.our_functions_from_map(map_text, code_ranges=[(0x10000000, 0x10000100)])
    assert [(f.addr, f.size, f.unit) for f in funcs] == [
        (0x10000000, 0x40, "a.obj"),
        (0x10000040, 0xC0, "b.obj"),
    ]


def test_our_functions_from_map_keeps_aliases():
    map_text = """ x

 Preferred load address is 10000000

  Address         Publics by Value              Rva+Base     Lib:Object

 0001:00000000       ?A@@YAXXZ                  10000000 f   a.obj
 0001:00000000       ?Alias@@YAXXZ              10000000 f   a.obj
 0001:00000020       ?B@@YAXXZ                  10000020 f   b.obj

  entry point at        0001:00000000
"""
    funcs = order.our_functions_from_map(map_text, code_ranges=[(0x10000000, 0x10000040)])
    assert funcs[0].names == ("?A@@YAXXZ", "?Alias@@YAXXZ")
    assert funcs[0].size == 0x20


def test_ref_functions_prefers_procedures_files_without_asm(tmp_path):
    (tmp_path / "procedures.json").write_text(json.dumps([
        {"addr": "0x10001000", "size": 4, "name": "sub_10001000",
         "files": ["touch"]}]), encoding="utf-8")
    funcs = order.ref_functions(tmp_path)
    assert funcs[0].files == frozenset({"touch"})


def test_ref_functions_falls_back_to_asm(tmp_path):
    (tmp_path / "asm").mkdir()
    (tmp_path / "procedures.json").write_text(json.dumps([
        {"addr": "0x10001000", "size": 4, "name": "sub_10001000"}]),
        encoding="utf-8")
    (tmp_path / "asm" / "10001000.asm").write_text(
        '0x10001000: push offset aTouchCpp ; ".\\\\touch.cpp"\\n',
        encoding="utf-8")
    assert order.ref_functions(tmp_path)[0].files == frozenset({"touch"})


def test_align_matches_a_ghidra_alias():
    ref = [RefFunc(0x10001000, 0x10, "sub_10001000", names=("Touch::IsSinked",))]
    ours = [OurFunc(0x10001000, 0x10, ("Touch::IsSinked",), "touch.obj")]
    assert order.match_exact(ref, ours)[0].by == "name"


def test_ref_functions_reads_ghidra_aliases(tmp_path):
    (tmp_path / "procedures.json").write_text(json.dumps([
        {"addr": "0x10001000", "size": 4, "name": "sub_10001000",
         "files": []}]), encoding="utf-8")
    (tmp_path / "crosscheck.json").write_text(json.dumps({
        "name_aliases": [{"address": "0x10001000", "ida": "sub_10001000",
                          "ghidra": "Touch::IsSinked"}]}), encoding="utf-8")
    assert order.ref_functions(tmp_path)[0].names == ("Touch::IsSinked",)


def test_align_labels_an_alias_match_by_name():
    ref = [RefFunc(0x10001000, 0x20, "sub_10001000",
                   names=("Touch::IsSinked",))]
    ours = [OurFunc(0x10001000, 0x10, ("Touch::IsSinked",), "touch.obj")]
    pairs = order.align_functions(ref, ours)
    assert len(pairs) == 1
    assert pairs[0].by == "name"
