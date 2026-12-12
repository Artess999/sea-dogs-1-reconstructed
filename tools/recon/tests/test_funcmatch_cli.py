import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import pytest

import compare
import order
from funcmatch import cli, coverage, datasig, inventory, report
from funcmatch.errors import SetupError

#: The verified bases of the four 2019 targets.
RECOVERED_BASES = {
    "ENGINE": 0x00400000,
    "LOCATION": 0x04410000,
    "XINTERFACE": 0x04D90000,
    "SOUNDSERVICE": 0x04A30000,
}


def _result(module="touch", closed=True):
    row = report.FunctionRow(
        ref_addr=0x10001000, ref_name="a", ref_size=8,
        our_addr=0x20002000, our_name="a", our_size=8,
        status="EXACT", pair_by="name", pair_score=100,
        first_diff_ref=None, first_diff_off=None, first_diff_our=None,
        first_diff_kind="", masks=0, uncertain=(), note="",
    )
    return report.ModuleResult(module, (row,), (), (), 1, closed)


def test_main_exit_zero_when_closed(monkeypatch, tmp_path):
    monkeypatch.setattr(cli, "resolve_target", lambda name, **kw: _target(name))
    monkeypatch.setattr(cli, "run_module", lambda target, out_dir, **kwargs: _result())
    assert cli.main(["--module", "touch", "--out", str(tmp_path)]) == 0


def test_main_exit_one_when_not_closed(monkeypatch, tmp_path):
    monkeypatch.setattr(cli, "resolve_target", lambda name, **kw: _target(name))
    monkeypatch.setattr(cli, "run_module", lambda target, out_dir, **kwargs: _result(closed=False))
    assert cli.main(["--module", "touch", "--out", str(tmp_path)]) == 1


def test_single_module_run_writes_its_summary_row_from_the_csv(
    monkeypatch, tmp_path
):
    out = tmp_path / "reports" / "functions"
    out.mkdir(parents=True)
    # A module measured earlier, present only as its committed CSV and MD.
    earlier = _result("touch")
    report.write_module_csv(earlier, out)
    report.write_module_md(earlier, out)

    def fake_run(target, out_dir, **kwargs):
        result = _result(target.name)
        report.write_module_csv(result, Path(out_dir))
        report.write_module_md(result, Path(out_dir))
        return result

    monkeypatch.setattr(cli, "resolve_target", lambda name, **kw: _target(name))
    monkeypatch.setattr(cli, "run_module", fake_run)
    assert cli.main(["--module", "battle_interface", "--out", str(out)]) == 0

    summary = (tmp_path / "reports" / "functions.md").read_text(
        encoding="utf-8"
    )
    assert "| touch | 1 | 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | - | yes |" in summary
    assert (
        "| battle_interface | 1 | 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | - | yes |"
        in summary
    )


def test_main_exit_two_on_setup_error(monkeypatch, tmp_path):
    from funcmatch.errors import SetupError
    def fail(target, out_dir, **kwargs):
        raise SetupError("no dump")
    monkeypatch.setattr(cli, "resolve_target", lambda name, **kw: _target(name))
    monkeypatch.setattr(cli, "run_module", fail)
    assert cli.main(["--module", "touch", "--out", str(tmp_path)]) == 2


def test_main_exit_two_on_input_error(monkeypatch, tmp_path):
    def fail(target, out_dir, **kwargs):
        raise FileNotFoundError("procedures.json")
    monkeypatch.setattr(cli, "resolve_target", lambda name, **kw: _target(name))
    monkeypatch.setattr(cli, "run_module", fail)
    assert cli.main(["--module", "touch", "--out", str(tmp_path)]) == 2


def test_show_requires_an_address(monkeypatch, tmp_path):
    monkeypatch.setattr(cli, "resolve_target", lambda name, **kw: _target(name))
    assert cli.main(["--module", "touch", "--show"]) == 2


def test_all_marks_unavailable_and_exits_one(monkeypatch, tmp_path):
    calls = []
    def fake(target, out_dir, **kwargs):
        calls.append(target.name)
        if target.name == "DIALOG":
            raise SetupError("stale dump")
        return _result(target.name)
    monkeypatch.setattr(cli, "run_module", fake)
    monkeypatch.setattr(cli, "all_targets", lambda **kw: [_target("touch"), _target("DIALOG")])
    out = tmp_path / "reports" / "functions"
    assert cli.main(["--all", "--out", str(out)]) == 1
    assert calls == ["touch", "DIALOG"]
    summary = (tmp_path / "reports" / "functions.md").read_text(encoding="utf-8")
    assert "DIALOG" in summary
    assert "UNAVAILABLE" in summary
    assert "stale dump" in summary


def test_all_continues_on_input_error(monkeypatch, tmp_path):
    calls = []
    def fake(target, out_dir, **kwargs):
        calls.append(target.name)
        if target.name == "DIALOG":
            raise json.JSONDecodeError("bad json", "{}", 0)
        return _result(target.name)
    monkeypatch.setattr(cli, "run_module", fake)
    monkeypatch.setattr(cli, "all_targets", lambda **kw: [_target("touch"), _target("DIALOG")])
    out = tmp_path / "reports" / "functions"
    assert cli.main(["--all", "--out", str(out)]) == 1
    assert calls == ["touch", "DIALOG"]
    summary = (tmp_path / "reports" / "functions.md").read_text(encoding="utf-8")
    assert "DIALOG" in summary
    assert "UNAVAILABLE" in summary
    assert "bad json" in summary


def test_all_with_no_targets_exits_two(monkeypatch, tmp_path):
    monkeypatch.setattr(cli, "all_targets", lambda **kw: [])
    assert cli.main(["--all", "--out", str(tmp_path)]) == 2


def test_all_targets_keeps_module_without_dumps(tmp_path):
    ref = tmp_path / "ref"
    (ref / "Modules").mkdir(parents=True)
    (ref / "Modules" / "foo.dll").write_bytes(b"ref")
    ref_dumps = tmp_path / "refdumps"
    our_dumps = tmp_path / "ourdumps"
    ref_dumps.mkdir()
    our_dumps.mkdir()
    ours = tmp_path / "ours"

    targets = cli.all_targets(
        ref_root=ref,
        ours_root=ours,
        ref_dump_root=ref_dumps,
        our_dump_root=our_dumps,
    )

    assert [target.name for target in targets] == ["foo"]
    target = targets[0]
    assert target.ref_path == ref / "Modules" / "foo.dll"
    assert target.our_path == ours / "ENGINE" / "modules" / "foo.dll"
    assert target.ref_dump == ref_dumps / "foo"
    assert target.our_dump == our_dumps / "foo"
    assert target.map_path is None


def test_load_inventory_wraps_corrupt_ref_procedures(monkeypatch, tmp_path):
    image = _image(0x10000000, b"")
    ref_dump = tmp_path / "refdump"
    our_dump = tmp_path / "ourdump"
    ref_dump.mkdir()
    our_dump.mkdir()
    (ref_dump / "procedures.json").write_text("{not json", encoding="utf-8")
    (our_dump / "procedures.json").write_text("[]", encoding="utf-8")
    target = inventory.Target(
        "touch", Path("r"), Path("o"), None, ref_dump, our_dump
    )
    monkeypatch.setattr(inventory, "validate_our_dump", lambda t: None)
    monkeypatch.setattr(inventory, "load_ref_image", lambda t: image)
    monkeypatch.setattr(inventory, "load_our_image", lambda t: image)

    with pytest.raises(SetupError):
        inventory.load_inventory(target)


def test_load_inventory_wraps_missing_image(monkeypatch, tmp_path):
    ref_dump = tmp_path / "refdump"
    our_dump = tmp_path / "ourdump"
    ref_dump.mkdir()
    our_dump.mkdir()
    (ref_dump / "procedures.json").write_text("[]", encoding="utf-8")
    (our_dump / "procedures.json").write_text("[]", encoding="utf-8")
    target = inventory.Target(
        "touch", Path("r"), Path("o"), None, ref_dump, our_dump
    )
    monkeypatch.setattr(inventory, "validate_our_dump", lambda t: None)

    def missing_image(target):
        raise FileNotFoundError("our.dll")

    monkeypatch.setattr(inventory, "load_ref_image", missing_image)
    monkeypatch.setattr(inventory, "load_our_image", missing_image)

    with pytest.raises(SetupError):
        inventory.load_inventory(target)


def test_empty_or_missing_body_is_diff():
    image = _image(0x10000000, b"")
    ref_func = order.RefFunc(0x10001000, 0, "a")
    our_func = order.OurFunc(0x20001000, 0, ("a",), "u")

    empty = _context(
        image,
        image,
        ref_starts=(ref_func.addr,),
        our_starts=(our_func.addr,),
        ref_bodies={ref_func.addr: b""},
        our_bodies={our_func.addr: b""},
    )
    row, _detail = cli._evaluate_pair(empty, ref_func, our_func, "name", 100)
    assert row.status == "DIFF"
    assert row.first_diff_kind == "body"
    assert "empty" in row.note

    missing = _context(
        image,
        image,
        ref_starts=(ref_func.addr,),
        our_starts=(our_func.addr,),
    )
    row, _detail = cli._evaluate_pair(missing, ref_func, our_func, "name", 100)
    assert row.status == "DIFF"
    assert row.first_diff_kind == "body"
    assert "missing" in row.note


def test_identical_body_with_a_different_logical_call_target_is_not_exact():
    # Identical bytes are not proof by themselves: the same rel32 in two images
    # must resolve to the same paired function. Here our target is paired to a
    # different ref function, so the mask is uncertain and the row is DIFF.
    body = bytes.fromhex("e805000000")  # call ref+0xA / our+0xA
    image = _image(0x10000000, body)
    ref_func = order.RefFunc(0x10001000, len(body), "a")
    our_func = order.OurFunc(0x20002000, len(body), ("a",), "u")
    context = _context(
        image,
        image,
        ref_starts=(ref_func.addr, 0x1000100A),
        our_starts=(our_func.addr, 0x2000200A),
        our_to_ref={0x2000200A: 0x10009999},
        ref_bodies={ref_func.addr: body},
        our_bodies={our_func.addr: body},
    )
    row, detail = cli._evaluate_pair(context, ref_func, our_func, "body", 100)
    assert row.status == "DIFF"
    assert row.first_diff_kind == "target"
    assert row.note.startswith("mask-uncertain")
    assert detail["masks_detail"][0]["confidence"] == "uncertain"


def test_identical_body_with_a_verified_call_target_is_exact():
    body = bytes.fromhex("e805000000")
    image = _image(0x10000000, body)
    ref_func = order.RefFunc(0x10001000, len(body), "a")
    our_func = order.OurFunc(0x20002000, len(body), ("a",), "u")
    context = _context(
        image,
        image,
        ref_starts=(ref_func.addr, 0x1000100A),
        our_starts=(our_func.addr, 0x2000200A),
        our_to_ref={0x2000200A: 0x1000100A},
        ref_bodies={ref_func.addr: body},
        our_bodies={our_func.addr: body},
    )
    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "body", 100)
    assert row.status == "EXACT"
    assert row.masks == 1


def test_unproven_data_target_with_equal_pseudo_is_diff_not_semantic():
    # Identical pseudocode cannot turn an unproven data extent into SEMANTIC.
    ref_code = bytes.fromhex("a110000010") + b"\x90" * 0x1B
    our_code = bytes.fromhex("a110000020") + b"\x90" * 0x1B
    ref_func = order.RefFunc(0x10001000, len(ref_code), "a")
    our_func = order.OurFunc(0x20002000, len(our_code), ("a",), "u")
    context = _context(
        _image(0x10000000, ref_code + b"\x00" * 0xE0),
        _image(0x20000000, our_code + b"\x01" * 0xE0),
        ref_starts=(ref_func.addr,),
        our_starts=(our_func.addr,),
        ref_bodies={ref_func.addr: ref_code},
        our_bodies={our_func.addr: our_code},
    )
    context.ref_relocs[0x10001001] = 0x10001080
    context.our_relocs[0x20002001] = 0x20001080
    pseudo = "int f() { return 0; }"
    context.ref_pseudo[ref_func.addr] = pseudo
    context.our_pseudo[our_func.addr] = pseudo

    row, detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)
    assert row.status == "DIFF"
    assert row.first_diff_kind == "target"
    assert row.note.startswith("data-uncertain")
    assert detail["problems"][0]["proven"] is False


def test_data_compare_treats_unequal_proven_extents_as_unproven():
    image = _image(0x10000000, b"\x11" * 0x100)
    context = _context(image, image)
    context.ref_globals[0x10001080] = datasig.Global(0x10001080, 8, "a", "data")
    context.our_globals[0x10001080] = datasig.Global(0x10001080, 4, "a", "data")
    status, _detail = cli._data_compare(context, 0x10001080, 0x10001080)
    assert status == "unproven"


def test_data_compare_pair_cache_short_circuits_a_decided_pair():
    # The N^2 candidate enumeration of a body-set class reaches the same
    # object pair from many function pairs.  The per-run cache must answer
    # from the decision, not re-walk the signatures: replace the our-side
    # signature with an obviously different one and check the cached answer
    # still comes back.
    context = _data_tree()
    first = cli._data_compare(context, 0x10001000, 0x10001000)
    assert context.data_compare_cache[(0x10001000, 0x10001000)] == first
    context.our_signature_cache[0x10001000] = datasig.DataSig(
        "bytes", 8, "0" * 64, ()
    )
    assert cli._data_compare(context, 0x10001000, 0x10001000) == first


def _data_tree(our_nested=b"\x11\x11\x11\x11", nested_global=False,
               pointer_offset=0):
    top = bytearray(b"\x22" * 8)
    top[pointer_offset:pointer_offset + 4] = (
        0x10001020
    ).to_bytes(4, "little")
    ref_data = bytearray(bytes(top) + b"\x00" * 0x20)
    our_data = bytearray(bytes(top) + b"\x00" * 0x20)
    ref_data[0x20:0x24] = b"\x11\x11\x11\x11"
    our_data[0x20:0x24] = our_nested
    context = _context(
        _image(0x10000000, bytes(ref_data)),
        _image(0x10000000, bytes(our_data)),
        ref_pointer_proof=(0x10001000 + pointer_offset,),
        our_pointer_proof=(0x10001000 + pointer_offset,),
    )
    context.ref_globals[0x10001000] = datasig.Global(0x10001000, 8, "top", "data")
    context.our_globals[0x10001000] = datasig.Global(0x10001000, 8, "top", "data")
    if nested_global:
        context.ref_globals[0x10001020] = datasig.Global(
            0x10001020, 4, "nested", "data"
        )
        context.our_globals[0x10001020] = datasig.Global(
            0x10001020, 4, "nested", "data"
        )
    return context


def test_nested_unproven_ref_keeps_the_comparison_unproven():
    context = _data_tree(our_nested=b"\x33\x33\x33\x33")
    assert cli._data_compare(context, 0x10001000, 0x10001000)[0] == "unproven"


def test_nested_unproven_equal_windows_are_same():
    # The design's same-length, same-content exception applies at any depth.
    context = _data_tree()
    assert cli._data_compare(context, 0x10001000, 0x10001000)[0] == "same"


def test_fully_proven_equal_tree_compares_same():
    context = _data_tree(nested_global=True)
    assert cli._data_compare(context, 0x10001000, 0x10001000)[0] == "same"


def test_proven_nested_difference_compares_different():
    context = _data_tree(our_nested=b"\x33\x33\x33\x33", nested_global=True)
    assert cli._data_compare(context, 0x10001000, 0x10001000)[0] == "differs"


def test_interior_offset_unproven_nested_ref_is_unproven():
    context = _data_tree(
        our_nested=b"\x33\x33\x33\x33", pointer_offset=4
    )
    assert cli._data_compare(context, 0x10001004, 0x10001004)[0] == "unproven"


def test_interior_offset_fully_proven_equal_tree_is_same():
    context = _data_tree(nested_global=True, pointer_offset=4)
    assert cli._data_compare(context, 0x10001004, 0x10001004)[0] == "same"


def test_interior_offset_proven_nested_difference_is_differs():
    context = _data_tree(
        our_nested=b"\x33\x33\x33\x33", nested_global=True, pointer_offset=4
    )
    assert cli._data_compare(context, 0x10001004, 0x10001004)[0] == "differs"


def _pointer_only_context(ref_target, our_target):
    def data(target):
        raw = bytearray(8)
        raw[0:4] = target.to_bytes(4, "little")
        raw[4:8] = b"\x22\x22\x22\x22"
        return bytes(raw)

    context = _context(
        _image(0x10000000, data(ref_target)),
        _image(0x10000000, data(our_target)),
        ref_pointer_proof=(0x10001000,),
        our_pointer_proof=(0x10001000,),
    )
    context.ref_globals[0x10001000] = datasig.Global(0x10001000, 8, "top", "data")
    context.our_globals[0x10001000] = datasig.Global(0x10001000, 8, "top", "data")
    return context


def test_two_unmapped_pointer_values_are_unproven():
    context = _pointer_only_context(0xDEADBEEF, 0xFEEDFACE)
    assert cli._data_compare(context, 0x10001000, 0x10001000)[0] == "unproven"


def test_one_mapped_one_unmapped_pointer_is_unproven():
    context = _pointer_only_context(0x10001004, 0xDEADBEEF)
    assert cli._data_compare(context, 0x10001000, 0x10001000)[0] == "unproven"


def test_identical_unmapped_raw_words_compare_as_bytes():
    # An arbitrary word is compared as raw bytes; identical values are equal
    # content even though the target is not an address.
    context = _pointer_only_context(0xDEADBEEF, 0xDEADBEEF)
    assert cli._data_compare(context, 0x10001000, 0x10001000)[0] == "same"


def test_identical_mapped_pointer_trees_are_same():
    context = _pointer_only_context(0x10001004, 0x10001004)
    assert cli._data_compare(context, 0x10001000, 0x10001000)[0] == "same"


def test_mixed_body_set_class_is_reported_ambiguous():
    def row(addr, status):
        return report.FunctionRow(
            ref_addr=addr, ref_name=f"f{addr:X}", ref_size=4,
            our_addr=addr + 0x1000, our_name="g", our_size=4,
            status=status, pair_by="body-set", pair_score=100,
            first_diff_ref=None, first_diff_off=None, first_diff_our=None,
            first_diff_kind="", masks=0, uncertain=(), note="",
        )

    rows = [row(0x10, "EXACT"), row(0x20, "DIFF"), row(0x30, "EXACT")]
    details = {r.ref_addr: {"status": r.status} for r in rows}
    result = cli._apply_body_set_policy(rows, details, ((0x10, 0x20), (0x30,)))
    by_addr = {r.ref_addr: r for r in result}
    assert by_addr[0x10].status == "AMBIGUOUS"
    assert by_addr[0x20].status == "AMBIGUOUS"
    assert by_addr[0x10].pair_by == "body-mixed"
    assert "class mixed" in by_addr[0x10].note
    assert "0x00000010" in by_addr[0x10].note
    assert by_addr[0x30].status == "EXACT"
    assert by_addr[0x30].pair_by == "body-set"
    assert details[0x10]["status"] == "AMBIGUOUS"


def test_touch_control_is_fully_exact(tmp_path):
    # Integration control: the exact 2007 module must close 276/276 when the
    # local ref/build/dump inputs are present.
    try:
        target = cli.resolve_target("touch")
    except SetupError as exc:
        pytest.skip(f"touch inputs unavailable: {exc}")
    if not target.our_path.is_file() or not target.our_dump.is_dir():
        pytest.skip("touch our build/dump unavailable")
    try:
        result = cli.run_module(target, out_dir=tmp_path)
    except SetupError as exc:
        pytest.skip(f"touch inputs stale: {exc}")
    # 274 after the ref-boundary repair: IDA had split TOUCH::Execute's epilogue
    # into two 7/8-byte "functions"; the compiler record and the bytes show one
    # 300-byte function, so the dump now has 274 and the module still closes.
    assert result.ref_count == 274
    assert result.closed
    assert all(row.status == "EXACT" for row in result.rows)


def test_closed_requires_rows_and_refs():
    assert not cli._closed((), 0, [], (), set(), 0)
    assert not cli._closed(_result().rows, 0, [], (), set(), 0)
    assert cli._closed(_result().rows, 0, [], (), set(), 1)
    assert not cli._closed(_result().rows, 1, [], (), set(), 1)


def test_show_rejects_missing_or_stale_cache(tmp_path, capsys):
    result = report.ModuleResult("touch", (), (), (), 0, False)
    assert cli._show(result, tmp_path, 0x10001000) is False

    cache = tmp_path / ".cache"
    cache.mkdir()
    (cache / "touch.json").write_text(
        json.dumps({"tool_version": "old", "functions": {}}),
        encoding="utf-8",
    )
    assert cli._show(result, tmp_path, 0x10001000) is False

    errors = capsys.readouterr().err
    assert "no cache" in errors
    assert "stale cache" in errors


def test_jump_table_extent_uses_all_sections(tmp_path):
    table = 0x10002000
    starts = [0x10001000, 0x10001010]
    text = b"\x00" * 0x10
    rdata = struct.pack("<III", *starts, 0xFFFFFFFF)
    image = compare.Image(
        path=Path("image.dll"),
        data=text + rdata,
        sections=[
            compare.Section(".text", 0x1000, 0x10, 0, 0x10),
            compare.Section(".rdata", 0x2000, len(rdata), 0x10, len(rdata)),
        ],
        image_base=0x10000000,
        ts_offset=0,
        checksum_offset=0,
        debug_dir=(0, 0),
        export_dir=(0, 0),
    )
    dump = tmp_path / "dump"
    dump.mkdir()
    (dump / "globals.json").write_text(
        json.dumps(
            {
                "globals": [
                    {"address": "0x10002000", "size": 8, "kind": "bytes"}
                ]
            }
        ),
        encoding="utf-8",
    )

    executable_only = coverage.load_data_ranges(dump, image)
    assert executable_only == []
    all_ranges = cli._all_data_ranges(datasig.load_globals(dump))
    assert all_ranges == ((table, table + 8),)

    entries, complete = datasig.jump_table(
        image,
        table,
        max_entries=8,
        function_starts=set(starts),
        pair_key=lambda value: f"ref:{value:X}",
        data_ranges=list(all_ranges),
    )
    assert complete
    assert entries == [f"ref:{value:X}" for value in starts]

    _entries, complete = datasig.jump_table(
        image,
        table,
        max_entries=8,
        function_starts=set(starts),
        pair_key=lambda value: f"ref:{value:X}",
        data_ranges=list(executable_only),
    )
    assert not complete


def test_all_data_ranges_merges_overlapping_globals():
    globals_by_addr = {
        0x1000: datasig.Global(0x1000, 8, "a", "bytes"),
        0x1004: datasig.Global(0x1004, 8, "b", "bytes"),
        0x2000: datasig.Global(0x2000, 4, "c", "bytes"),
    }
    assert cli._all_data_ranges(globals_by_addr) == (
        (0x1000, 0x100C),
        (0x2000, 0x2004),
    )


def test_jump_table_compare_matches_logical_entries():
    ref_entries = [0x10001000, 0x10001010]
    our_entries = [0x10002000, 0x10002010]
    ref_image = _image(0x10000000, struct.pack("<III", *ref_entries, 0xFFFFFFFF))
    our_image = _image(0x10000000, struct.pack("<III", *our_entries, 0xFFFFFFFF))
    table = 0x10001000
    ranges = [(table, table + 8)]
    context = _context(
        ref_image,
        our_image,
        ref_starts=ref_entries,
        our_starts=our_entries,
        our_to_ref={0x10002000: 0x10001000, 0x10002010: 0x10001010},
        ref_jump_ranges=ranges,
        our_jump_ranges=ranges,
    )

    assert cli._jump_table_compare(context, table, table) == (True, "entries=2")


def test_jump_table_compare_reports_mismatch_and_incomplete():
    ref_entries = [0x10001000, 0x10001010]
    our_entries = [0x10002000, 0x10002010]
    ref_image = _image(0x10000000, struct.pack("<III", *ref_entries, 0xFFFFFFFF))
    our_image = _image(0x10000000, struct.pack("<III", *our_entries, 0xFFFFFFFF))
    table = 0x10001000
    ranges = [(table, table + 8)]

    mismatch = _context(
        ref_image,
        our_image,
        ref_starts=ref_entries,
        our_starts=our_entries,
        our_to_ref={0x10002000: 0x10001000, 0x10002010: 0x10001000},
        ref_jump_ranges=ranges,
        our_jump_ranges=ranges,
    )
    same, evidence = cli._jump_table_compare(mismatch, table, table)
    assert not same
    assert evidence.startswith("mismatch")

    incomplete = _context(
        ref_image,
        our_image,
        ref_starts=ref_entries,
        our_starts=our_entries,
        our_to_ref={0x10002000: 0x10001000, 0x10002010: 0x10001010},
    )
    same, evidence = cli._jump_table_compare(incomplete, table, table)
    assert not same
    assert evidence.startswith("incomplete")


def test_evaluate_pair_wires_jump_table_callback(monkeypatch):
    ref_body = bytes.fromhex("8b048d00100010")
    our_body = bytes.fromhex("8b048d00100020")
    ref_image = _image(0x10000000, ref_body)
    our_image = _image(0x20000000, our_body)
    ref_func = order.RefFunc(0x10001000, len(ref_body), "a")
    our_func = order.OurFunc(0x20001000, len(our_body), ("a",), "u")
    context = _context(
        ref_image,
        our_image,
        ref_starts=(ref_func.addr,),
        our_starts=(our_func.addr,),
        ref_bodies={ref_func.addr: ref_body},
        our_bodies={our_func.addr: our_body},
    )
    captured = {}

    def fake_build(*args, **kwargs):
        captured.update(kwargs)
        return cli.masks.MaskBuild((), ())

    monkeypatch.setattr(cli.masks, "build_masks", fake_build)
    cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert callable(captured.get("jump_table_compare"))


def _image(image_base, data, *, section_name=".text"):
    return compare.Image(
        path=Path("image.dll"),
        data=data,
        sections=[
            compare.Section(section_name, 0x1000, len(data), 0, len(data))
        ],
        image_base=image_base,
        ts_offset=0,
        checksum_offset=0,
        debug_dir=(0, 0),
        export_dir=(0, 0),
    )


def _context(
    ref_image,
    our_image,
    *,
    ref_starts=(),
    our_starts=(),
    our_to_ref=None,
    ref_bodies=None,
    our_bodies=None,
    ref_jump_ranges=(),
    our_jump_ranges=(),
    ref_pointer_proof=(),
    our_pointer_proof=(),
    witness=None,
):
    ref_bodies = dict(ref_bodies or {})
    our_bodies = dict(our_bodies or {})
    target = inventory.Target(
        "touch", Path("r"), Path("o"), None, Path("rd"), Path("od")
    )
    ref_funcs = [
        order.RefFunc(addr, len(ref_bodies.get(addr, b"")), f"sub_{addr:X}")
        for addr in ref_starts
    ]
    our_funcs = [
        order.OurFunc(
            addr,
            len(our_bodies.get(addr, b"")),
            (f"sub_{addr:X}",),
            "u",
        )
        for addr in our_starts
    ]
    result = inventory.Inventory(
        target,
        ref_image,
        our_image,
        ref_funcs,
        our_funcs,
        ref_bodies,
        our_bodies,
    )
    return cli._Context(
        inventory=result,
        ref_relocs={},
        our_relocs={},
        ref_imports={},
        our_imports={},
        ref_globals={},
        our_globals={},
        ref_ranges=(),
        our_ranges=(),
        ref_jump_ranges=tuple(ref_jump_ranges),
        our_jump_ranges=tuple(our_jump_ranges),
        ref_starts=frozenset(ref_starts),
        our_starts=frozenset(our_starts),
        our_to_ref=dict(our_to_ref or {}),
        ref_pseudo={},
        our_pseudo={},
        ref_pointer_proof=frozenset(ref_pointer_proof),
        our_pointer_proof=frozenset(our_pointer_proof),
        witness=witness,
    )


def _target(name, ref_set="recovered"):
    from funcmatch.inventory import Target
    return Target(
        name, Path("r"), Path("o"), None, Path("rd"), Path("od"),
        ref_set=ref_set,
    )


def test_accepted_json_is_valid_and_empty_by_default():
    data = json.loads((Path(__file__).resolve().parents[1] / "funcmatch" / "accepted.json").read_text(encoding="utf-8"))
    assert data["modules"] == {}


def test_accepted_validation_accepts_well_formed_entries(tmp_path):
    path = tmp_path / "accepted.json"
    path.write_text(
        json.dumps({
            "modules": {
                "touch": {
                    "extras": [
                        {"addr": "0x10001000", "kind": "extra-toolchain",
                         "reason": "CRT artifact"}
                    ],
                    "identical-comdat": [
                        {"ref": "0x10002000", "our": "0x20002000",
                         "kind": "identical-comdat", "reason": "ICF alias"}
                    ],
                }
            }
        }),
        encoding="utf-8",
    )
    modules = cli._load_accepted(path)
    extras, comdat = cli._accepted_for("touch", modules)
    assert extras == {0x10001000}
    assert comdat == {0x10002000: 0x20002000}


def test_accepted_validation_rejects_an_unresolved_symbol(tmp_path):
    path = tmp_path / "accepted.json"
    path.write_text(
        json.dumps({"modules": {"touch": {"extras": ["?foo@@YAXXZ"]}}}),
        encoding="utf-8",
    )
    with pytest.raises(SetupError):
        cli._load_accepted(path)


def test_accepted_validation_rejects_bad_kind_or_reason(tmp_path):
    for entry in (
        {"addr": "0x1000", "kind": "wrong", "reason": "x"},
        {"addr": "0x1000", "kind": "extra-icf", "reason": ""},
    ):
        path = tmp_path / "accepted.json"
        path.write_text(
            json.dumps({"modules": {"touch": {"extras": [entry]}}}),
            encoding="utf-8",
        )
        with pytest.raises(SetupError):
            cli._load_accepted(path)


def test_unlisted_extra_blocks_closed():
    rows = (_result().rows[0],)
    assert cli._closed(rows, 0, [], (0x1000,), {0x1000}, 1)
    assert not cli._closed(rows, 0, [], (0x1000,), set(), 1)


# ---------------------------------------------------------------------------
# Reference sets: recovered originals (default) vs the 2019 fan-patch witness


def _make_ref_tree(root: Path) -> Path:
    """A ref tree with the patch enumeration and the recovered originals."""
    ref = root / "ref"
    (ref / "Modules").mkdir(parents=True)
    (ref / "ENGINE.exe").write_bytes(b"patch")
    recovered = ref / "dmc-original"
    (recovered / "Modules").mkdir(parents=True)
    (recovered / "ENGINE.exe").write_bytes(b"recovered")
    for module in RECOVERED_BASES:
        if module != "ENGINE":
            (ref / "Modules" / f"{module}.dll").write_bytes(b"patch")
            (recovered / "Modules" / f"{module}.dll").write_bytes(b"recovered")
        (ref / "rea" / "ida" / module).mkdir(parents=True)
        (ref / "rea-dmc" / "ida" / module).mkdir(parents=True)
        (root / "ourdumps" / module).mkdir(parents=True)
    (ref / "Modules" / "touch.dll").write_bytes(b"ref")
    (ref / "rea" / "ida" / "touch").mkdir()
    (root / "ourdumps" / "touch").mkdir()
    return ref


def _targets(root: Path, **kwargs):
    ref = root / "ref"
    return cli.all_targets(
        ref_root=ref,
        ours_root=root / "ours",
        ref_dump_root=ref / "rea" / "ida",
        our_dump_root=root / "ourdumps",
        **kwargs,
    )


def test_parser_ref_set_defaults_to_recovered_and_accepts_patch2019():
    parser = cli._parser()
    assert parser.parse_args(["--module", "touch"]).ref_set == "recovered"
    assert (
        parser.parse_args(["--module", "touch", "--ref-set", "patch2019"]).ref_set
        == "patch2019"
    )


def test_main_passes_the_ref_set_to_resolution(monkeypatch, tmp_path):
    seen = []

    def resolve(name, **kwargs):
        seen.append(kwargs.get("ref_set"))
        return _target(name)

    monkeypatch.setattr(cli, "resolve_target", resolve)
    monkeypatch.setattr(cli, "run_module", lambda target, out_dir, **kwargs: _result())
    assert cli.main(
        ["--module", "touch", "--ref-set", "patch2019", "--out", str(tmp_path)]
    ) == 0
    assert seen == ["patch2019"]


def test_all_targets_uses_the_recovered_mapping_for_the_2019_modules(tmp_path):
    _make_ref_tree(tmp_path)
    targets = _targets(tmp_path)
    names = [target.name for target in targets]
    assert names == [
        "ENGINE", "LOCATION", "SOUNDSERVICE", "touch", "XINTERFACE"
    ]
    by_name = {target.name: target for target in targets}
    ref = tmp_path / "ref"
    for module, base in RECOVERED_BASES.items():
        target = by_name[module]
        assert names.count(module) == 1
        assert target.base_override == base
        assert target.ref_dump == ref / "rea-dmc" / "ida" / module
        if module == "ENGINE":
            assert target.ref_path == ref / "dmc-original" / "ENGINE.exe"
        else:
            assert (
                target.ref_path
                == ref / "dmc-original" / "Modules" / f"{module}.dll"
            )

    touch = by_name["touch"]
    assert touch.ref_path == ref / "Modules" / "touch.dll"
    assert touch.ref_dump == ref / "rea" / "ida" / "touch"
    assert touch.base_override is None


def test_all_targets_patch2019_keeps_the_2007_and_patch_paths(tmp_path):
    _make_ref_tree(tmp_path)
    recovered = {target.name: target for target in _targets(tmp_path)}
    patch = {
        target.name: target
        for target in _targets(tmp_path, ref_set="patch2019")
    }

    assert patch["touch"].ref_path == recovered["touch"].ref_path
    assert patch["touch"].ref_dump == recovered["touch"].ref_dump
    assert patch["touch"].base_override is None
    assert patch["touch"].ref_set == "patch2019"
    ref = tmp_path / "ref"
    assert patch["ENGINE"].ref_path == ref / "ENGINE.exe"
    assert patch["ENGINE"].ref_dump == ref / "rea" / "ida" / "ENGINE"
    assert patch["ENGINE"].base_override is None
    assert patch["ENGINE"].ref_set == "patch2019"


def test_all_targets_rejects_an_unknown_ref_set(tmp_path):
    with pytest.raises(SetupError):
        cli.all_targets(
            ref_root=tmp_path / "ref",
            ours_root=tmp_path / "ours",
            ref_set="bogus",
        )


def test_print_result_witness_label_is_scoped_to_the_2019_targets(capsys):
    for module, expected in (("ENGINE", True), ("touch", False)):
        result = report.ModuleResult(
            module, (), (), (), 0, False, ref_set="patch2019"
        )
        cli._print_result(result)
        output = capsys.readouterr().out
        assert ("diagnostic witness" in output.lower()) is expected



def test_missing_recovered_reference_is_a_setup_error(tmp_path):
    ref = tmp_path / "ref"
    (ref / "Modules").mkdir(parents=True)
    (ref / "ENGINE.exe").write_bytes(b"patch")
    (ref / "rea" / "ida" / "ENGINE").mkdir(parents=True)
    (tmp_path / "ourdumps" / "ENGINE").mkdir(parents=True)

    # The patch image exists, so a silent patch fallback would succeed.
    with pytest.raises(SetupError):
        cli.resolve_target(
            "ENGINE",
            ref_root=ref,
            ours_root=tmp_path / "ours",
            ref_dump_root=ref / "rea" / "ida",
            our_dump_root=tmp_path / "ourdumps",
        )


def test_default_missing_recovered_reference_exits_two():
    # The default ref set must report a setup error, not fall back to the patch.
    assert cli.main(
        ["--module", "ENGINE", "--ref", "does-not-exist", "--ours", "nope"]
    ) == 2


def test_patch2019_run_is_labelled_as_a_diagnostic_witness(
    monkeypatch, tmp_path, capsys
):
    def fake_run(target, out_dir, **kwargs):
        result = report.ModuleResult(
            target.name, (), (), (), 0, False, ref_set=target.ref_set
        )
        report.write_module_md(result, Path(out_dir))
        return result

    monkeypatch.setattr(cli, "run_module", fake_run)
    monkeypatch.setattr(
        cli, "all_targets", lambda **kwargs: [_target("ENGINE", "patch2019")]
    )
    out = tmp_path / "reports" / "functions"
    assert cli.main(["--all", "--ref-set", "patch2019", "--out", str(out)]) == 1

    summary = (tmp_path / "reports" / "functions.md").read_text(encoding="utf-8")
    assert "patch2019" in summary and "diagnostic" in summary
    module_md = (out / "ENGINE.md").read_text(encoding="utf-8")
    assert "**Diagnostic (patch2019):**" in module_md
    assert "diagnostic" in capsys.readouterr().out.lower()


def test_recovered_run_is_not_labelled_as_patch2019(monkeypatch, tmp_path):
    def fake_run(target, out_dir, **kwargs):
        result = report.ModuleResult(
            target.name, (), (), (), 0, False, ref_set=target.ref_set
        )
        report.write_module_md(result, Path(out_dir))
        return result

    monkeypatch.setattr(cli, "run_module", fake_run)
    monkeypatch.setattr(
        cli, "all_targets", lambda **kwargs: [_target("ENGINE")]
    )
    out = tmp_path / "reports" / "functions"
    assert cli.main(["--all", "--out", str(out)]) == 1

    summary = (tmp_path / "reports" / "functions.md").read_text(encoding="utf-8")
    assert report.PATCH2019_NOTE not in summary
    assert f"> {report.RECOVERED_NOTE}" in summary
    module_md = (out / "ENGINE.md").read_text(encoding="utf-8")
    assert "Diagnostic" not in module_md
    assert "> Reference set: recovered" in module_md


def test_parser_choices_come_from_the_inventory_ref_set_list(monkeypatch):
    monkeypatch.setattr(inventory, "REF_SETS", ("recovered",))
    with pytest.raises(SystemExit):
        cli._parser().parse_args(
            ["--module", "touch", "--ref-set", "patch2019"]
        )


def _write_show_cache(out_dir: Path, module: str, address: int) -> None:
    cache = out_dir / ".cache"
    cache.mkdir(parents=True, exist_ok=True)
    (cache / f"{module}.json").write_text(
        json.dumps(
            {
                "tool_version": cli.TOOL_VERSION,
                "functions": {
                    f"0x{address:08X}": {
                        "ref_addr": address,
                        "ref_name": f"sub_{address:X}",
                        "ref_size": 8,
                        "our_addr": None,
                        "status": "DIFF",
                        "pair_by": "",
                        "pair_score": 0,
                        "masks_detail": [],
                        "masks": 0,
                        "first_diff_kind": "unpaired",
                        "uncertain": [],
                        "note": "",
                    }
                },
            }
        ),
        encoding="utf-8",
    )


def test_show_prints_the_reference_set_and_witness_marker(tmp_path, capsys):
    address = 0x10001000
    _write_show_cache(tmp_path, "ENGINE", address)
    _write_show_cache(tmp_path, "touch", address)

    witness = report.ModuleResult(
        "ENGINE", (), (), (), 0, False, ref_set="patch2019"
    )
    assert cli._show(witness, tmp_path, address)
    output = capsys.readouterr().out
    assert output.splitlines()[0] == "reference set: patch2019"
    assert "diagnostic witness" in output.lower()

    recovered = report.ModuleResult("touch", (), (), (), 0, False)
    assert cli._show(recovered, tmp_path, address)
    output = capsys.readouterr().out
    assert output.splitlines()[0] == "reference set: recovered"
    assert "diagnostic witness" not in output.lower()


# ---------------------------------------------------------------------------
# The 2019 witness wiring


class _Proof:
    """A stand-in for ``witness.WitnessOperand``."""

    def __init__(
        self,
        kind="address",
        name="",
        evidence="witness-reloc rva 0x1001",
        patch_va=0,
    ):
        self.kind = kind
        self.name = name
        self.evidence = evidence
        self.patch_va = patch_va


class _StubWitness:
    def __init__(self, proof, dwords=None):
        self.proof = proof
        self.patch_sha256 = "ab" * 32
        self.indexed = 7
        self.calls = []
        self.dwords = dict(dwords or {})
        self.dword_calls = []

    def operand(self, ref_addr, ref_body, ref_insns, off):
        self.calls.append((ref_addr, off))
        return self.proof

    def dword(self, va):
        self.dword_calls.append(va)
        return self.dwords.get(va)

    def executable(self, va):
        return False


def _witness_pair(ref_body, our_body, proof, *, ref_relocs=(), our_relocs=()):
    ref_func = order.RefFunc(0x10001000, len(ref_body), "a")
    our_func = order.OurFunc(0x20001000, len(our_body), ("a",), "u")
    context = _context(
        _image(0x10000000, ref_body),
        _image(0x20000000, our_body),
        ref_starts=(ref_func.addr,),
        our_starts=(our_func.addr,),
        ref_bodies={ref_func.addr: ref_body},
        our_bodies={our_func.addr: our_body},
        witness=_StubWitness(proof),
    )
    context.ref_relocs.update(ref_relocs)
    context.our_relocs.update(our_relocs)
    return context, ref_func, our_func


def test_witness_proven_relocation_makes_the_row_exact():
    ref_body = bytes.fromhex("a100100000")
    our_body = bytes.fromhex("a100200000")
    context, ref_func, our_func = _witness_pair(
        ref_body,
        our_body,
        _Proof("iat", "KERNEL32.dll!Sleep"),
        ref_relocs={0x10001001: 0x1000},
    )
    context.ref_imports[0x1000] = "KERNEL32.dll!Sleep"
    context.our_imports[0x2000] = "KERNEL32.dll!Sleep"

    row, detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "EXACT"
    assert row.masks == 1
    assert row.witness == "iat:1"
    assert detail["masks_detail"][0]["kind"] == "iat"
    assert detail["masks_detail"][0]["origin"] == "witness"
    assert detail["witness_masks"] == [
        {
            "off": 1,
            "kind": "iat",
            "label": "iat",
            "name": "KERNEL32.dll!Sleep",
            "evidence": "witness-reloc rva 0x1001; iat KERNEL32.dll!Sleep",
            "patch_va": 0,
        }
    ]


def test_witness_iat_name_mismatch_keeps_the_row_diff():
    ref_body = bytes.fromhex("a100100000")
    our_body = bytes.fromhex("a100200000")
    context, ref_func, our_func = _witness_pair(
        ref_body,
        our_body,
        _Proof("iat", "KERNEL32.dll!Sleep"),
        ref_relocs={0x10001001: 0x1000},
    )
    context.ref_imports[0x1000] = "KERNEL32.dll!Sleep"
    context.our_imports[0x2000] = "USER32.dll!MessageBoxA"

    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "DIFF"
    assert row.first_diff_kind == "target"
    assert row.note.startswith("iat-mismatch")
    assert row.witness == ""


def _witness_data_pair(
    ref_bytes, our_bytes, *, witness=None, section_name=".text"
):
    ref_target = 0x10001020
    our_target = 0x20001020
    ref_body = b"\xa1" + ref_target.to_bytes(4, "little")
    our_body = b"\xa1" + our_target.to_bytes(4, "little")
    ref_data = bytearray(0x40)
    our_data = bytearray(0x40)
    ref_data[:len(ref_body)] = ref_body
    our_data[:len(our_body)] = our_body
    ref_data[0x20:0x24] = ref_bytes
    our_data[0x20:0x24] = our_bytes
    ref_func = order.RefFunc(0x10001000, len(ref_body), "a")
    our_func = order.OurFunc(0x20001000, len(our_body), ("a",), "u")
    context = _context(
        _image(0x10000000, bytes(ref_data), section_name=section_name),
        _image(0x20000000, bytes(our_data), section_name=section_name),
        ref_starts=(ref_func.addr,),
        our_starts=(our_func.addr,),
        ref_bodies={ref_func.addr: ref_body},
        our_bodies={our_func.addr: our_body},
        witness=(
            _StubWitness(
                _Proof("address", evidence="witness-abs rva 0x1020")
            )
            if witness is None
            else witness
        ),
    )
    context.ref_globals[ref_target] = datasig.Global(
        ref_target, 4, "g", "data"
    )
    context.our_globals[our_target] = datasig.Global(
        our_target, 4, "g", "data"
    )
    return context, ref_func, our_func


def test_witness_s_extent_makes_an_equal_data_row_exact():
    context, ref_func, our_func = _witness_data_pair(
        b"\x11\x11\x11\x11", b"\x11\x11\x11\x11"
    )

    row, detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "EXACT"
    assert row.witness == "data-sig:1"
    assert detail["masks_detail"][0]["origin"] == "witness"


def test_witness_data_pointer_slot_with_an_equal_object_is_same():
    # The design's data-pointer class of S: the slot's own four bytes differ
    # (two builds, two addresses) but both point at equal content.
    ref_target, our_target = 0x10001020, 0x20001020
    ref_nested, our_nested = 0x10001030, 0x20001030
    ref_body = b"\xa1" + ref_target.to_bytes(4, "little")
    our_body = b"\xa1" + our_target.to_bytes(4, "little")
    ref_data = bytearray(0x40)
    our_data = bytearray(0x40)
    ref_data[:5] = ref_body
    our_data[:5] = our_body
    ref_data[0x20:0x24] = ref_nested.to_bytes(4, "little")
    our_data[0x20:0x24] = our_nested.to_bytes(4, "little")
    ref_data[0x30:0x34] = b"\x11\x11\x11\x11"
    our_data[0x30:0x34] = b"\x11\x11\x11\x11"
    ref_func = order.RefFunc(0x10001000, len(ref_body), "a")
    our_func = order.OurFunc(0x20001000, len(our_body), ("a",), "u")
    context = _context(
        _image(0x10000000, bytes(ref_data)),
        _image(0x20000000, bytes(our_data)),
        ref_starts=(ref_func.addr,),
        our_starts=(our_func.addr,),
        ref_bodies={ref_func.addr: ref_body},
        our_bodies={our_func.addr: our_body},
        ref_pointer_proof=(ref_target,),
        our_pointer_proof=(our_target,),
        witness=_StubWitness(
            _Proof("address", evidence="witness-abs rva 0x1020")
        ),
    )
    for target in (ref_target, ref_nested):
        context.ref_globals[target] = datasig.Global(
            target, 4, "g", "data"
        )
    for target in (our_target, our_nested):
        context.our_globals[target] = datasig.Global(
            target, 4, "g", "data"
        )

    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "EXACT"
    assert row.witness == "data-sig:1"


def test_witness_data_row_with_different_content_is_diff():
    # The rejected mirror tier would have said "patch == our"; the recovered
    # content differs, so the row must stay DIFF.
    context, ref_func, our_func = _witness_data_pair(
        b"\x11\x11\x11\x11", b"\x22\x22\x22\x22"
    )

    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "DIFF"
    assert row.first_diff_kind == "target"
    assert row.note.startswith("data-mismatch")
    assert row.witness == ""


# ---------------------------------------------------------------------------
# W5: the staticness witness at the resolved data target


#: The patch-side target of the same operand field in the W5 tests.
PATCH_TARGET = 0x30003020


def _static_pair(ref_value, our_value, patch_value, *, with_globals=True):
    """A ``mov eax, [target]`` pair whose witness target reads *patch_value*.

    With *with_globals* the our-side dump declares a four-byte extent on both
    sides (strict S answers); without it the extent is unproven and only the
    static/window rules can answer.
    """
    stub = _StubWitness(
        _Proof(
            "address",
            evidence="witness-abs rva 0x3020",
            patch_va=PATCH_TARGET,
        ),
        dwords={PATCH_TARGET: patch_value},
    )
    context, ref_func, our_func = _witness_data_pair(
        struct.pack("<I", ref_value),
        struct.pack("<I", our_value),
        witness=stub,
        section_name=".data",
    )
    if not with_globals:
        context.ref_globals.clear()
        context.our_globals.clear()
    return context, ref_func, our_func, stub


def test_static_witness_makes_an_equal_static_value_exact():
    context, ref_func, our_func, stub = _static_pair(
        0x11223344, 0x11223344, 0x11223344
    )

    row, detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "EXACT"
    assert row.witness == "static-witness:1"
    assert detail["masks_detail"][0]["label"] == "static-witness"
    assert detail["masks_detail"][0]["patch_va"] == PATCH_TARGET
    assert detail["witness_masks"] == [
        {
            "off": 1,
            "kind": "data",
            "label": "static-witness",
            "name": "",
            "evidence": (
                "witness-abs rva 0x3020; data static ref=patch 0x11223344"
            ),
            "patch_va": PATCH_TARGET,
        }
    ]
    assert stub.dword_calls == [PATCH_TARGET]


def test_static_witness_mismatch_is_a_proven_diff():
    # recovered == patch, so the value is compile-time static; our build does
    # not reproduce it. With no proven extent this is a data gap, never
    # "uncertain".
    context, ref_func, our_func, _stub = _static_pair(
        0x11223344, 0x55667788, 0x11223344, with_globals=False
    )

    row, detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "DIFF"
    assert row.first_diff_kind == "target"
    assert row.note.startswith("data-mismatch")
    assert "data static mismatch" in row.note
    assert "0x11223344" in row.note and "0x55667788" in row.note
    assert row.witness == "static-mismatch:1"
    assert row.witness_evidence[0].startswith("0x1 static-mismatch ")
    assert detail["problems"][0]["proven"] is True
    assert detail["problems"][0]["label"] == "static-mismatch"
    assert detail["witness_masks"] == []


def test_static_witness_never_overrides_a_proven_extent_difference():
    # The first dword is equal and static (ref == patch == our), but the
    # declared eight-byte extent differs in its upper dword. Strict S proves
    # the object unequal; the static dword must not mask it or narrow it.
    ref_dword, our_tail = 0x11223344, 0x55667788
    stub = _StubWitness(
        _Proof(
            "address",
            evidence="witness-abs rva 0x3020",
            patch_va=PATCH_TARGET,
        ),
        dwords={PATCH_TARGET: ref_dword},
    )
    context, ref_func, our_func = _witness_data_pair(
        struct.pack("<II", ref_dword, ref_dword),
        struct.pack("<II", ref_dword, our_tail),
        witness=stub,
        section_name=".data",
    )
    for image_globals, target in (
        (context.ref_globals, 0x10001020),
        (context.our_globals, 0x20001020),
    ):
        image_globals[target] = datasig.Global(target, 8, "g", "data")

    assert cli._witness_data_compare(
        context, 0x10001020, 0x20001020, 4, PATCH_TARGET
    ) == ("differs", "")

    row, detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "DIFF"
    assert row.first_diff_kind == "target"
    assert row.note.startswith("data-mismatch")
    assert "static" not in row.note
    assert row.witness == ""
    assert detail["witness_masks"] == []
    assert detail["masks_detail"] == []


def test_static_witness_falls_through_when_recovered_differs_from_patch():
    # The recovered value is not the patch's initializer, so it may be
    # runtime-mutated; only the existing rules may decide.
    context, ref_func, our_func, stub = _static_pair(
        0x11111111, 0x11111111, 0x99999999
    )

    row, detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert stub.dword_calls == [PATCH_TARGET]
    assert row.status == "EXACT"
    assert row.witness == "data-sig:1"
    assert detail["masks_detail"][0]["label"] == "data-sig"


def test_static_witness_abstains_when_the_patch_target_is_unreadable():
    context, ref_func, our_func, stub = _static_pair(
        0x11111111, 0x11111111, 0x11111111
    )
    stub.dwords.clear()

    row, detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert stub.dword_calls == [PATCH_TARGET]
    assert row.status == "EXACT"
    assert row.witness == "data-sig:1"
    assert detail["masks_detail"][0]["label"] == "data-sig"


def test_static_witness_never_uses_the_patch_value_as_a_reference():
    # patch == our but != recovered: if the patch were a reference this could
    # look like a match. It must stay a proven recovered-vs-our difference.
    context, ref_func, our_func, _stub = _static_pair(
        0x11111111, 0x22222222, 0x22222222
    )

    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "DIFF"
    assert row.note.startswith("data-mismatch")
    assert "static" not in row.note
    assert row.witness == ""


def test_static_witness_verifies_only_up_to_a_dword():
    # A static first dword does not prove the bytes beyond it: a wider access
    # is left to the extent/window rules. Unequal dwords prove a difference at
    # any width.
    context, _ref_func, _our_func, _stub = _static_pair(
        0x11111111, 0x11111111, 0x11111111
    )
    ref_target, our_target = 0x10001020, 0x20001020
    assert cli._witness_static_compare(
        context, ref_target, our_target, 4, PATCH_TARGET
    ) == ("same-static", "0x11111111")
    assert cli._witness_static_compare(
        context, ref_target, our_target, 8, PATCH_TARGET
    ) is None

    context, _ref_func, _our_func, _stub = _static_pair(
        0x11111111, 0x22222222, 0x11111111
    )
    assert cli._witness_static_compare(
        context, ref_target, our_target, 8, PATCH_TARGET
    ) is not None


def test_static_witness_abstains_on_a_code_target():
    # A target in an executable section holds instruction bytes (or a
    # code-embedded table), not a data initializer: even when the recovered
    # dword equals the patch's, it must not be called static data.
    stub = _StubWitness(
        _Proof("address", evidence="witness-abs rva 0x1020",
               patch_va=0x30001020),
        dwords={0x30001020: 0x11223344},
    )
    context, ref_func, our_func = _witness_data_pair(
        struct.pack("<I", 0x11223344),
        struct.pack("<I", 0x11223344),
        witness=stub,
    )

    assert cli._witness_static_compare(
        context, 0x10001020, 0x20001020, 4, 0x30001020
    ) is None
    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)
    assert row.status == "EXACT"
    assert row.witness == "data-sig:1"


def test_static_witness_defers_an_address_valued_dword():
    # A static pointer's file value moves with the layout; the existing
    # data-pointer rule must judge what it names, not W5.
    context, ref_func, our_func, _stub = _static_pair(
        0x10001020, 0x20001020, 0x10001020
    )

    assert cli._witness_static_compare(
        context, 0x10001020, 0x20001020, 4, PATCH_TARGET
    ) is None
    row, detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)
    assert row.status == "DIFF"
    assert "static" not in row.note
    assert detail["problems"][0]["label"] == ""


def test_static_witness_flag_off_keeps_the_extent_rule(monkeypatch):
    context, ref_func, our_func, stub = _static_pair(
        0x11223344, 0x11223344, 0x11223344
    )
    monkeypatch.setattr(cli.config, "STATIC_WITNESS", False)

    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert stub.dword_calls == []
    assert row.status == "EXACT"
    assert row.witness == "data-sig:1"


def test_patch2019_run_never_loads_the_staticness_witness():
    assert cli._witness_for_target(_target("ENGINE", ref_set="patch2019")) is None


def _witness_window_pair(
    ref_window: bytes, our_window: bytes, *, with_witness: bool = True
):
    """A ``mov cx, word ptr [target]`` pair with no declared object extent.

    The instruction accesses two bytes at the target; the four bytes of the
    encoded displacement differ between the images, as usual. No globals are
    declared, so strict S has no extent and only rule W can answer.
    """
    ref_target = 0x10001020
    our_target = 0x20001020
    ref_body = b"\x66\x8b\x0d" + ref_target.to_bytes(4, "little")
    our_body = b"\x66\x8b\x0d" + our_target.to_bytes(4, "little")
    ref_data = bytearray(0x40)
    our_data = bytearray(0x40)
    ref_data[:len(ref_body)] = ref_body
    our_data[:len(our_body)] = our_body
    ref_data[0x20:0x20 + len(ref_window)] = ref_window
    our_data[0x20:0x20 + len(our_window)] = our_window
    ref_func = order.RefFunc(0x10001000, len(ref_body), "a")
    our_func = order.OurFunc(0x20001000, len(our_body), ("a",), "u")
    context = _context(
        _image(0x10000000, bytes(ref_data)),
        _image(0x20000000, bytes(our_data)),
        ref_starts=(ref_func.addr,),
        our_starts=(our_func.addr,),
        ref_bodies={ref_func.addr: ref_body},
        our_bodies={our_func.addr: our_body},
        witness=(
            _StubWitness(
                _Proof("address", evidence="witness-abs rva 0x1020")
            )
            if with_witness
            else None
        ),
    )
    return context, ref_func, our_func, ref_target, our_target


def test_access_window_equal_bytes_make_the_row_exact():
    # The instruction reads two bytes; the bytes beyond the access width
    # differ and must not matter (the amendment makes no claim beyond it).
    context, ref_func, our_func, _ref, _our = _witness_window_pair(
        b"\x34\x12\xAA\xBB", b"\x34\x12\xCC\xDD"
    )

    row, detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "EXACT"
    assert row.witness == "data-window:1"
    assert detail["masks_detail"][0]["kind"] == "data"
    assert detail["masks_detail"][0]["label"] == "data-window"
    assert detail["witness_masks"] == [
        {
            "off": 3,
            "kind": "data",
            "label": "data-window",
            "name": "",
            "evidence": "witness-abs rva 0x1020; data-window 2B",
            "patch_va": 0,
        }
    ]


def test_access_window_unequal_accessed_byte_keeps_the_row_diff():
    context, ref_func, our_func, _ref, _our = _witness_window_pair(
        b"\x34\x12", b"\x35\x12"
    )

    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "DIFF"
    assert row.first_diff_kind == "target"
    assert row.note.startswith("data-mismatch")
    assert "data-window 2B differs" in row.note
    assert row.witness == ""


def test_access_window_unknown_width_stays_uncertain():
    context, _ref_func, _our_func, ref_target, our_target = (
        _witness_window_pair(b"\x34\x12", b"\x34\x12")
    )

    # A positive width outside the x86 access sizes is missing evidence.
    assert cli._access_window_compare(
        context, ref_target, our_target, 3
    ) == ("unproven", "access width unknown")
    status, _detail = cli._witness_data_compare(
        context, ref_target, our_target, 3
    )
    assert status == "unproven"
    # A zero width is the caller saying "the window is not offered".
    status, detail = cli._witness_data_compare(
        context, ref_target, our_target, 0
    )
    assert status == "unproven"
    assert "no known our-side extent" in detail


def test_access_window_is_not_used_for_a_non_witness_data_operand():
    # Same equal two bytes at the target, but without the witness the
    # differing displacement stays a raw byte difference: the window is
    # scoped to address-bearing operands the witness proved.
    context, ref_func, our_func, _ref, _our = _witness_window_pair(
        b"\x34\x12", b"\x34\x12", with_witness=False
    )

    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "DIFF"
    assert row.first_diff_kind == "byte"
    assert row.masks == 0
    assert row.witness == ""
    assert "data-window" not in row.note


def test_access_window_does_not_override_a_proven_extent_difference():
    # Both sides declare the same four-byte extent and differ outside the two
    # accessed bytes. Strict S proves a difference; the window must not narrow
    # a proven unequal object back to a match.
    context, ref_func, our_func, ref_target, our_target = (
        _witness_window_pair(b"\x34\x12\xAA\xBB", b"\x34\x12\xCC\xDD")
    )
    context.ref_globals[ref_target] = datasig.Global(
        ref_target, 4, "g", "data"
    )
    context.our_globals[our_target] = datasig.Global(
        our_target, 4, "g", "data"
    )

    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "DIFF"
    assert row.note.startswith("data-mismatch")
    assert "data-window" not in row.note
    assert row.witness == ""


def test_access_window_flag_off_leaves_a_window_row_diff(monkeypatch):
    context, ref_func, our_func, _ref, _our = _witness_window_pair(
        b"\x34\x12", b"\x34\x12"
    )
    monkeypatch.setattr(cli.config, "ACCESS_WINDOW", False)

    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "DIFF"
    assert row.note.startswith("data-uncertain")
    assert row.witness == ""


def test_witness_cannot_make_exact_when_a_byte_outside_the_mask_differs():
    # The 4-byte operand is witnessed and masked; a differing byte elsewhere
    # in the body still decides the verdict.
    ref_body = bytes.fromhex("a10010000080c301")
    our_body = bytes.fromhex("a10020000080c302")
    context, ref_func, our_func = _witness_pair(
        ref_body,
        our_body,
        _Proof("iat", "KERNEL32.dll!Sleep"),
        ref_relocs={0x10001001: 0x1000},
    )
    context.ref_imports[0x1000] = "KERNEL32.dll!Sleep"
    context.our_imports[0x2000] = "KERNEL32.dll!Sleep"

    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "DIFF"
    assert row.first_diff_kind == "byte"
    assert row.first_diff_off == 7
    assert row.masks == 1
    assert row.witness == "iat:1"


def test_evaluate_pair_passes_a_gapless_witness_decode(monkeypatch):
    # The patch index is gapless, so a body decoded with a skipped inline
    # data range needs a second, gapless decode for witness identity. Mask
    # pairing must keep using the skip-aware stream.
    ref_body = bytes.fromhex("909090" "e800000000" "909090")
    our_body = bytes.fromhex("909090" "e800000000" "909090")
    ref_func = order.RefFunc(0x10001000, len(ref_body), "a")
    our_func = order.OurFunc(0x20001000, len(our_body), ("a",), "u")
    context = _context(
        _image(0x10000000, ref_body),
        _image(0x20000000, our_body),
        ref_starts=(ref_func.addr,),
        our_starts=(our_func.addr,),
        ref_bodies={ref_func.addr: ref_body},
        our_bodies={our_func.addr: our_body},
        ref_jump_ranges=((ref_func.addr, ref_func.addr + 3),),
        witness=_StubWitness(_Proof("address")),
    )
    captured = {}

    def fake_build(*args, **kwargs):
        captured["args"] = args
        captured.update(kwargs)
        return cli.masks.MaskBuild((), ())

    monkeypatch.setattr(cli.masks, "build_masks", fake_build)
    cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert captured["witness_ref_insns"][0].addr == ref_func.addr
    assert len(captured["witness_ref_insns"]) == 7
    # Pairing still sees the skip-aware decode (the 3 leading nops are data).
    assert len(captured["args"][0]) == 4


def test_one_sided_relocation_without_import_agreement_stays_diff():
    ref_body = bytes.fromhex("a100100000")
    our_body = bytes.fromhex("a100200000")

    def pair(ref_name, our_name):
        context, ref_func, our_func = _witness_pair(
            ref_body,
            our_body,
            None,
            ref_relocs={0x10001001: 0x1000},
        )
        context.ref_imports[0x1000] = ref_name
        context.our_imports[0x2000] = our_name
        return cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    without = pair("KERNEL32.dll!Sleep", "USER32.dll!Sleep")[0]
    assert without.status == "DIFF"
    assert without.note.startswith("reloc-one-sided")
    assert without.witness == ""


def test_one_sided_relocation_with_the_same_import_is_exact():
    ref_body = bytes.fromhex("a100100000")
    our_body = bytes.fromhex("a100200000")
    context, ref_func, our_func = _witness_pair(
        ref_body,
        our_body,
        None,
        ref_relocs={0x10001001: 0x1000},
    )
    context.ref_imports[0x1000] = "kernel32.dll!Sleep"
    context.our_imports[0x2000] = "KERNEL32.dll!Sleep"

    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "EXACT"
    assert row.masks == 1


# W3: witness-identified data pointer tables


def _table_image(image_base, entries, filler=0xFFFFFFFF):
    """An image whose table starts at ``image_base + 0x1100``."""
    data = bytearray(0x200)
    payload = list(entries) + [filler]
    struct.pack_into(f"<{len(payload)}I", data, 0x100, *payload)
    return _image(image_base, bytes(data))


def _table_context(ref_entries, our_entries, our_to_ref):
    ref_starts = (0x10001000, 0x10001010, 0x10001020)
    our_starts = (0x20001000, 0x20001010, 0x20001020)
    return _context(
        _table_image(0x10000000, ref_entries),
        _table_image(0x20000000, our_entries),
        ref_starts=ref_starts,
        our_starts=our_starts,
        our_to_ref=our_to_ref,
    )


def test_witness_table_pairs_every_entry():
    ref_entries = (0x10001000, 0x10001010, 0x10001020)
    our_entries = (0x20001000, 0x20001010, 0x20001020)
    context = _table_context(
        ref_entries,
        our_entries,
        {0x20001000: 0x10001000, 0x20001010: 0x10001010,
         0x20001020: 0x10001020},
    )

    assert cli._witness_table_compare(
        context, 0x10001100, 0x20001100
    ) == (True, "table entries=3 paired")


def test_witness_table_entry_that_does_not_pair_is_a_mismatch():
    ref_entries = (0x10001000, 0x10001010, 0x10001020)
    our_entries = (0x20001000, 0x20001010, 0x20001020)
    context = _table_context(
        ref_entries,
        our_entries,
        {0x20001000: 0x10001000, 0x20001010: 0x10001020,
         0x20001020: 0x10001020},
    )

    same, evidence = cli._witness_table_compare(
        context, 0x10001100, 0x20001100
    )

    assert not same
    assert evidence == (
        "mismatch: entry 1 ref:10001010 vs ref:10001020"
    )


def test_witness_table_entry_that_is_not_a_code_address_abstains():
    # Both sides stop at the same non-code word after one entry: too short to
    # be a table, so W3 proves nothing.
    context = _table_context(
        (0x10001000, 0xDEADBEEF),
        (0x20001000, 0xDEADBEEF),
        {0x20001000: 0x10001000},
    )

    same, evidence = cli._witness_table_compare(
        context, 0x10001100, 0x20001100
    )

    assert not same
    assert evidence == "not-a-table: fewer than two paired entries"


def test_witness_table_one_sided_end_abstains():
    context = _table_context(
        (0x10001000, 0x10001010, 0x10001020),
        (0x20001000, 0x20001010),
        {0x20001000: 0x10001000, 0x20001010: 0x10001010},
    )

    same, evidence = cli._witness_table_compare(
        context, 0x10001100, 0x20001100
    )

    assert not same
    assert evidence == "ambiguous: entry 2 ends one side only"


def test_witness_table_unmapped_base_abstains():
    context = _table_context(
        (0x10001000, 0x10001010),
        (0x20001000, 0x20001010),
        {0x20001000: 0x10001000, 0x20001010: 0x10001010},
    )

    same, evidence = cli._witness_table_compare(
        context, 0x10008000, 0x20001100
    )

    assert not same
    assert evidence == "ambiguous: entry 0 is not mapped"


def _witness_table_row(*, pair_entries=True, proof=None, witness=True):
    """A `push imm32` row whose operand points at a two-entry table."""
    table_ref, table_our = 0x10001100, 0x20001100
    ref_body = b"\x68" + table_ref.to_bytes(4, "little")
    our_body = b"\x68" + table_our.to_bytes(4, "little")
    ref_data = bytearray(0x200)
    our_data = bytearray(0x200)
    ref_data[:5] = ref_body
    our_data[:5] = our_body
    struct.pack_into("<II", ref_data, 0x100, 0x10001010, 0x10001020)
    struct.pack_into("<II", our_data, 0x100, 0x20001010, 0x20001020)
    ref_func = order.RefFunc(0x10001000, len(ref_body), "a")
    our_func = order.OurFunc(0x20001000, len(our_body), ("a",), "u")
    mapping = {0x20001010: 0x10001010, 0x20001020: 0x10001020}
    if not pair_entries:
        mapping[0x20001020] = 0x10001010
    context = _context(
        _image(0x10000000, bytes(ref_data)),
        _image(0x20000000, bytes(our_data)),
        ref_starts=(ref_func.addr, 0x10001010, 0x10001020),
        our_starts=(our_func.addr, 0x20001010, 0x20001020),
        ref_bodies={ref_func.addr: ref_body},
        our_bodies={our_func.addr: our_body},
        our_to_ref=mapping,
        witness=_StubWitness(
            _Proof("address", evidence="witness-abs rva 0x1100")
        )
        if witness
        else None,
    )
    return context, ref_func, our_func


def test_witness_table_makes_the_row_exact():
    context, ref_func, our_func = _witness_table_row()

    row, detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "EXACT"
    assert row.masks == 1
    assert row.witness == "data-table:1"
    assert detail["masks_detail"][0]["origin"] == "witness"
    assert detail["witness_masks"] == [
        {
            "off": 1,
            "kind": "data",
            "label": "data-table",
            "name": "",
            "evidence": "witness-abs rva 0x1100; table entries=2 paired",
            "patch_va": 0,
        }
    ]


def test_witness_table_mismatch_keeps_the_row_diff():
    context, ref_func, our_func = _witness_table_row(pair_entries=False)

    row, detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "DIFF"
    assert row.witness == ""
    assert not any(item["kind"] == "data" for item in detail["witness_masks"])
    assert row.note.startswith("data-uncertain")


def test_witness_table_without_an_address_proof_keeps_the_row_diff():
    # The patch does not prove the operand is an address: W3 is not consulted
    # and the differing immediate stays a raw byte difference.
    context, ref_func, our_func = _witness_table_row(witness=False)

    row, _detail = cli._evaluate_pair(context, ref_func, our_func, "name", 100)

    assert row.status == "DIFF"
    assert row.first_diff_kind == "byte"
    assert row.masks == 0
    assert row.witness == ""


def test_companion_image_only_for_the_recovered_2019_modules(monkeypatch):
    def fail(*args, **kwargs):
        pytest.fail("no companion lookup for this target")

    monkeypatch.setattr(inventory, "resolve_target", fail)
    assert cli._companion_image(_target("ENGINE", "patch2019")) is None
    assert cli._companion_image(_target("touch")) is None


def test_recovered_2019_target_uses_the_unpacked_companion(monkeypatch, tmp_path):
    companion = tmp_path / "ENGINE.EXE"
    companion.write_bytes(b"MZ")
    seen = {}

    def resolve(module, **kwargs):
        seen["module"] = module
        seen.update(kwargs)
        return inventory.Target(
            module, companion, Path("o"), None, Path("rd"), Path("od")
        )

    sentinel = object()
    monkeypatch.setattr(inventory, "resolve_target", resolve)
    monkeypatch.setattr(cli.compare, "load_image", lambda path: sentinel)

    result = cli._companion_image(
        _target("ENGINE"),
        ref_root=Path("r"),
        ours_root=Path("o"),
        ref_dump_root=Path("rd"),
        our_dump_root=Path("od"),
    )

    assert result is sentinel
    assert seen == {
        "module": "ENGINE",
        "ref_root": Path("r"),
        "ours_root": Path("o"),
        "ref_dump_root": Path("rd"),
        "our_dump_root": Path("od"),
        "ref_set": "patch2019",
    }


def test_companion_image_is_skipped_when_it_is_the_ref_itself(monkeypatch):
    def resolve(module, **kwargs):
        return inventory.Target(
            module, Path("r"), Path("o"), None, Path("rd"), Path("od")
        )

    monkeypatch.setattr(inventory, "resolve_target", resolve)
    monkeypatch.setattr(
        cli.compare, "load_image", lambda path: pytest.fail("must not load")
    )
    assert cli._companion_image(_target("ENGINE")) is None


def test_patch2019_and_2007_targets_never_load_the_witness(monkeypatch):
    def fail(*args, **kwargs):
        pytest.fail("the witness must not load for this target")

    monkeypatch.setattr(cli.witness.Witness, "load", fail)
    assert cli._witness_for_target(_target("ENGINE", "patch2019")) is None
    assert cli._witness_for_target(_target("touch")) is None
    assert cli._witness_for_target(_target("touch", "patch2019")) is None


def test_recovered_2019_target_loads_the_witness(monkeypatch):
    sentinel = object()
    seen = {}

    def load(module, **kwargs):
        seen["module"] = module
        seen.update(kwargs)
        return sentinel

    monkeypatch.setattr(cli.witness.Witness, "load", load)
    target = _target("ENGINE")

    result = cli._witness_for_target(
        target,
        ref_root=Path("r"),
        ours_root=Path("o"),
        ref_dump_root=Path("rd"),
        our_dump_root=Path("od"),
    )

    assert result is sentinel
    assert seen == {
        "module": "ENGINE",
        "ref_root": Path("r"),
        "ours_root": Path("o"),
        "ref_dump_root": Path("rd"),
        "our_dump_root": Path("od"),
    }


def test_print_result_prints_the_witness_patch(capsys):
    sha = "ab" * 32
    result = report.ModuleResult(
        "ENGINE", (), (), (), 0, False, witness_patch=sha
    )
    cli._print_result(result)
    assert f"witness=on (patch {sha})" in capsys.readouterr().out

    patch = report.ModuleResult(
        "ENGINE", (), (), (), 0, False, ref_set="patch2019"
    )
    cli._print_result(patch)
    output = capsys.readouterr().out
    assert "witness=on" not in output
    assert "diagnostic witness" in output.lower()


def test_cache_records_the_witness_block(tmp_path):
    from funcmatch import pairing

    sha = "ab" * 32
    target = _target("ENGINE")
    context = _context(
        _image(0x00400000, b"\x90"),
        _image(0x00400000, b"\x90"),
        witness=_StubWitness(_Proof("iat", "KERNEL32.dll!Sleep")),
    )
    result = report.ModuleResult(
        "ENGINE", (), (), (), 0, False, witness_patch=sha
    )
    details = {
        0x00401160: {
            "witness": "iat:1",
            "witness_masks": [
                {
                    "off": 13,
                    "kind": "iat",
                    "name": "KERNEL32.dll!Sleep",
                    "evidence": "witness-iat KERNEL32.dll!Sleep",
                }
            ],
        }
    }
    path = cli._write_cache(
        target,
        context,
        result,
        details,
        pairing.Pairing({}, {}, {}, {}),
        {},
        set(),
        "full",
        "full",
        tmp_path,
        "K",
    )
    document = json.loads(path.read_text(encoding="utf-8"))
    assert document["witness"] == {
        "patch_sha256": sha,
        "identical_bodies": 7,
        "masks": [
            {
                "row": 0x00401160,
                "off": 13,
                "kind": "iat",
                "name": "KERNEL32.dll!Sleep",
                "evidence": "witness-iat KERNEL32.dll!Sleep",
            }
        ],
    }
    assert document["cache_key"].endswith(sha)
    assert document["tool_version"] == cli.TOOL_VERSION


def test_show_prints_the_witness_patch(tmp_path, capsys):
    address = 0x10001000
    sha = "cd" * 32
    _write_show_cache(tmp_path, "ENGINE", address)
    cache = tmp_path / ".cache" / "ENGINE.json"
    document = json.loads(cache.read_text(encoding="utf-8"))
    document["witness"] = {"patch_sha256": sha, "identical_bodies": 0, "masks": []}
    cache.write_text(json.dumps(document), encoding="utf-8")

    result = report.ModuleResult("ENGINE", (), (), (), 0, False)
    assert cli._show(result, tmp_path, address)
    assert f"witness=on (patch {sha})" in capsys.readouterr().out


def test_cache_records_the_ref_set(tmp_path):
    from funcmatch import pairing

    target = _target("ENGINE", "patch2019")
    context = _context(
        _image(0x00400000, b"\x90"), _image(0x00400000, b"\x90")
    )
    result = report.ModuleResult(
        "ENGINE", (), (), (), 0, False, ref_set="patch2019"
    )
    path = cli._write_cache(
        target,
        context,
        result,
        {},
        pairing.Pairing({}, {}, {}, {}),
        {},
        set(),
        "full",
        "full",
        tmp_path,
        "K",
    )
    document = json.loads(path.read_text(encoding="utf-8"))
    assert document["ref_set"] == "patch2019"


# ---------------------------------------------------------------------------
# Derived wiring: a synthetic module carries one row of each derived status.

_BASE = 0x10000000


def _va_offset(addr):
    return addr - _BASE - 0x1000


def _put(buffer, addr, data):
    start = _va_offset(addr)
    buffer[start:start + len(data)] = data


def _call(addr, target):
    return b"\xe8" + struct.pack("<i", target - (addr + 5))


def _thunk(addr, table, handler):
    return b"\xb8" + struct.pack("<I", table) + b"\xe9" + struct.pack(
        "<i", handler - (addr + 10)
    )


def _eh_table():
    header = struct.pack("<IIIIIIIII", 0x19930520, 1, 0, 0, 0, 0, 0, 0, 0)
    # A following magic exactly one header away delimits the table.
    return header + header


def _derived_row(addr, status, our_addr):
    return report.FunctionRow(
        ref_addr=addr, ref_name=f"f{addr:X}", ref_size=4,
        our_addr=our_addr, our_name="g", our_size=4,
        status=status, pair_by="body-set", pair_score=100,
        first_diff_ref=None, first_diff_off=None, first_diff_our=None,
        first_diff_kind="", masks=0, uncertain=(), note="",
    )


def _synthetic_derived_context():
    ref = bytearray(0x8000)
    our = bytearray(0x8000)

    # accepted-order: the only difference is a call target the map proves.
    _put(ref, 0x10001000, _call(0x10001000, 0x10003000))
    _put(our, 0x10002000, _call(0x10002000, 0x10004100))
    # blocked-by-callee: the call lands on an unpaired target while the ref
    # callee's own gate row is DIFF.
    _put(ref, 0x10001100, _call(0x10001100, 0x10003200))
    _put(our, 0x10002100, _call(0x10002100, 0x10004400))
    # one proven SEH thunk and one whose handler has no pair.
    _put(ref, 0x10001200, _thunk(0x10001200, 0x10006000, 0x10003300))
    _put(our, 0x10002200, _thunk(0x10002200, 0x10007000, 0x10004300))
    _put(ref, 0x10001300, _thunk(0x10001300, 0x10006400, 0x10003400))
    _put(our, 0x10002300, _thunk(0x10002300, 0x10007400, 0x10004400))
    for addr in (0x10003000, 0x10003300, 0x10003400):
        _put(ref, addr, b"\xc3")
    for addr in (0x10004100, 0x10004300):
        _put(our, addr, b"\xc3")
    # The blocked callee exists on both sides, but its body differs and the
    # map does not pair it to the call's actual our-side target.
    _put(ref, 0x10003200, b"\x90\xc3")
    _put(our, 0x10004400, b"\x90\x90\xc3")
    for addr in (0x10006000, 0x10006400):
        _put(ref, addr, _eh_table())
    for addr in (0x10007000, 0x10007400):
        _put(our, addr, _eh_table())

    ref_image = _image(_BASE, bytes(ref))
    our_image = _image(_BASE, bytes(our))
    ref_bodies = {
        0x10001000: bytes(ref[_va_offset(0x10001000):_va_offset(0x10001000) + 5]),
        0x10001100: bytes(ref[_va_offset(0x10001100):_va_offset(0x10001100) + 5]),
        0x10001200: bytes(ref[_va_offset(0x10001200):_va_offset(0x10001200) + 10]),
        0x10001300: bytes(ref[_va_offset(0x10001300):_va_offset(0x10001300) + 10]),
    }
    our_bodies = {
        0x10002000: bytes(our[_va_offset(0x10002000):_va_offset(0x10002000) + 5]),
        0x10002100: bytes(our[_va_offset(0x10002100):_va_offset(0x10002100) + 5]),
        0x10002200: bytes(our[_va_offset(0x10002200):_va_offset(0x10002200) + 10]),
        0x10002300: bytes(our[_va_offset(0x10002300):_va_offset(0x10002300) + 10]),
    }
    for addr in (0x10003000, 0x10003300, 0x10003400):
        ref_bodies[addr] = b"\xc3"
    for addr in (0x10004100, 0x10004300):
        our_bodies[addr] = b"\xc3"
    ref_bodies[0x10003200] = b"\x90\xc3"
    our_bodies[0x10004400] = b"\x90\x90\xc3"

    context = _context(
        ref_image,
        our_image,
        ref_starts=ref_bodies,
        our_starts=our_bodies,
        ref_bodies=ref_bodies,
        our_bodies=our_bodies,
        our_to_ref={
            0x10002000: 0x10001000,
            0x10002100: 0x10001100,
            0x10002200: 0x10001200,
            0x10002300: 0x10001300,
            0x10004100: 0x10003000,
            0x10004300: 0x10003300,
            0x10005200: 0x10003200,
        },
    )
    rows = [
        _derived_row(0x10001000, "DIFF", 0x10002000),
        _derived_row(0x10001100, "DIFF", 0x10002100),
        _derived_row(0x10001200, "DIFF", 0x10002200),
        _derived_row(0x10001300, "DIFF", 0x10002300),
        _derived_row(0x10003200, "DIFF", None),
    ]
    return context, rows


def test_derive_rows_labels_one_row_of_each_status():
    context, rows = _synthetic_derived_context()
    derived_rows = cli._derive_rows(context, rows)
    by_ref = {row.ref_addr: row for row in derived_rows}

    assert by_ref[0x10001000].derived == "accepted-order"
    assert by_ref[0x10001100].derived == "blocked-by-callee"
    assert by_ref[0x10001200].derived == "EXACT-SEH"
    assert by_ref[0x10001300].derived == "UNVERIFIED-SEH"
    assert by_ref[0x10003200].derived == ""

    counts = {status: 0 for status in (
        "accepted-order", "blocked-by-callee", "UNVERIFIED-SEH", "EXACT-SEH"
    )}
    for row in derived_rows:
        if row.derived:
            counts[row.derived] += 1
    assert counts == {
        "accepted-order": 1,
        "blocked-by-callee": 1,
        "UNVERIFIED-SEH": 1,
        "EXACT-SEH": 1,
    }

    # The base verdicts are untouched; the derived pass never edits EXACT.
    assert [row.status for row in derived_rows] == [
        "DIFF", "DIFF", "DIFF", "DIFF", "DIFF"
    ]
    assert "accepted-order" not in {row.status for row in derived_rows}


def test_gate_target_records_an_unavailable_module(monkeypatch, tmp_path):
    def failing(target, out_dir, **kwargs):
        raise SetupError("stale dump")

    monkeypatch.setattr(cli, "run_module", failing)
    result = cli._gate_target(_target("DIALOG"), tmp_path, Path("ref"), Path("ours"))
    assert result.module == "DIALOG"
    assert "stale dump" in result.unavailable
    assert (tmp_path / "DIALOG.csv").is_file()


def test_gate_target_returns_the_module_result(monkeypatch, tmp_path):
    def fake(target, out_dir, **kwargs):
        result = _result(target.name)
        report.write_module_csv(result, Path(out_dir))
        return result

    monkeypatch.setattr(cli, "run_module", fake)
    result = cli._gate_target(_target("touch"), tmp_path, Path("ref"), Path("ours"))
    assert result.module == "touch"
    assert not result.unavailable


def test_module_result_survives_pickling():
    """The --all worker returns ModuleResult through a process pool."""
    import pickle

    original = _result("touch")
    restored = pickle.loads(pickle.dumps(original))
    assert restored == original


def test_all_uses_the_parallel_path_when_jobs_is_above_one(monkeypatch, tmp_path):
    targets = [_target("touch"), _target("DIALOG")]
    seen = {}

    def fake_parallel(got_targets, out_dir, args, jobs):
        seen["names"] = [target.name for target in got_targets]
        seen["jobs"] = jobs
        return results

    results = [_result("touch"), _result("DIALOG")]
    monkeypatch.setattr(cli, "all_targets", lambda **kw: targets)
    monkeypatch.setattr(cli, "_run_all_parallel", fake_parallel)
    out = tmp_path / "reports" / "functions"
    assert cli.main(["--all", "--jobs", "4", "--out", str(out)]) == 0
    assert seen == {"names": ["touch", "DIALOG"], "jobs": 4}
    summary = (tmp_path / "reports" / "functions.md").read_text(encoding="utf-8")
    assert "| DIALOG |" in summary


def test_run_module_reuses_a_matching_cache(monkeypatch, tmp_path):
    monkeypatch.setattr(cli, "_cache_key_for", lambda target, inputs: "K")
    monkeypatch.setattr(cli.cache, "lookup", lambda path, key: {"rows": []})
    sentinel = _result("touch")
    monkeypatch.setattr(cli, "recompute_derived", lambda target, **kw: sentinel)

    def forbidden(*args, **kwargs):
        raise AssertionError("a cache hit must not load the inventory")

    monkeypatch.setattr(cli, "load_inventory", forbidden)
    result = cli.run_module(_target("touch"), out_dir=tmp_path)
    assert result is sentinel


def test_run_module_no_reuse_skips_the_cache(monkeypatch, tmp_path):
    def forbidden_lookup(path, key):
        raise AssertionError("--no-reuse must not consult the cache")

    monkeypatch.setattr(cli.cache, "lookup", forbidden_lookup)
    monkeypatch.setattr(
        cli, "load_inventory", lambda target: (_ for _ in ()).throw(SetupError("stop"))
    )
    with pytest.raises(SetupError):
        cli.run_module(_target("touch"), out_dir=tmp_path, reuse=False)


def _inputs_target(tmp_path):
    ref_dump = tmp_path / "ref" / "rea" / "ida" / "touch"
    our_dump = tmp_path / "ref" / "rea-ours" / "ida" / "touch"
    ref_dump.mkdir(parents=True)
    our_dump.mkdir(parents=True)
    for dump in (ref_dump, our_dump):
        (dump / "procedures.json").write_text("[]", encoding="utf-8")
    ref = tmp_path / "ref" / "Modules" / "touch.dll"
    ref.parent.mkdir(parents=True)
    ref.write_bytes(b"MZref")
    our = tmp_path / "ours" / "engine" / "modules" / "touch.dll"
    our.parent.mkdir(parents=True)
    our.write_bytes(b"MZour")
    release = tmp_path / "proj" / "Release"
    release.mkdir(parents=True)
    map_path = release / "TOUCH.map"
    map_path.write_text("map", encoding="utf-8")
    (release / "touch.obj").write_bytes(b"obj")
    ghidra = tmp_path / "ref" / "rea" / "ghidra" / "touch"
    ghidra.mkdir(parents=True)
    (ghidra / "procedures.json").write_text("[]", encoding="utf-8")
    from funcmatch.inventory import Target

    target = Target("touch", ref, our, map_path, ref_dump, our_dump)
    return target, {
        "ref image": ref,
        "our image": our,
        "ref dump": ref_dump / "procedures.json",
        "our dump": our_dump / "procedures.json",
        "map": map_path,
        "object": release / "touch.obj",
        "ghidra": ghidra / "procedures.json",
    }


def _gate_inputs(target):
    return cli._gate_inputs(
        target,
        ref_root=Path("ref"),
        ours_root=Path("ours"),
        ref_dump_root=Path("ref/rea/ida"),
        our_dump_root=Path("ref/rea-ours/ida"),
    )


def test_gate_inputs_cover_every_external_input(tmp_path):
    """The cache-key contract: each of these must change the key."""
    target, files = _inputs_target(tmp_path)
    base = cli._cache_key_for(target, _gate_inputs(target))

    for name, path in files.items():
        original = path.read_bytes()
        path.write_bytes(original + b"x")
        changed = cli._cache_key_for(target, _gate_inputs(target))
        assert changed != base, name
        path.write_bytes(original)

    marker = target.ref_dump / "boundary-corrections.txt"
    marker.write_text("0x10001000 0x20\n", encoding="utf-8")
    assert cli._cache_key_for(target, _gate_inputs(target)) != base
    marker.write_text("0x10001000 0x30\n", encoding="utf-8")
    assert cli._cache_key_for(target, _gate_inputs(target)) != base
    marker.unlink()

    assert cli._cache_key_for(target, _gate_inputs(target)) == base


def test_gate_inputs_include_the_patch_binary_and_dump(tmp_path, monkeypatch):
    target, files = _inputs_target(tmp_path)
    patch = tmp_path / "patch" / "touch_patch.dll"
    patch.parent.mkdir()
    patch.write_bytes(b"MZpatch")
    dump = tmp_path / "patch" / "rea" / "ida" / "touch"
    dump.mkdir(parents=True)
    (dump / "procedures.json").write_text("[]", encoding="utf-8")
    from funcmatch.inventory import Target

    patch_target = Target(
        "touch", patch, patch, None, dump, dump, ref_set="patch2019"
    )
    monkeypatch.setattr(
        cli.inventory, "PATCH2019_MODULES", {"touch"} | set(cli.inventory.PATCH2019_MODULES)
    )
    monkeypatch.setattr(
        cli.inventory, "resolve_target", lambda *args, **kwargs: patch_target
    )

    inputs = _gate_inputs(target)
    assert inputs["patch_sha"] and inputs["patch_dump"]
    base = cli._cache_key_for(target, inputs)
    patch.write_bytes(b"MZpatch2")
    assert cli._cache_key_for(target, _gate_inputs(target)) != base

    base = cli._cache_key_for(target, _gate_inputs(target))
    (dump / "procedures.json").write_text("[1]", encoding="utf-8")
    assert cli._cache_key_for(target, _gate_inputs(target)) != base


def test_gate_inputs_include_accepted_json(tmp_path, monkeypatch):
    target, _files = _inputs_target(tmp_path)
    accepted = tmp_path / "accepted.json"
    accepted.write_text('{"modules": {}}', encoding="utf-8")
    monkeypatch.setattr(cli, "_ACCEPTED_PATH", accepted)
    base = cli._cache_key_for(target, _gate_inputs(target))
    accepted.write_text('{"modules": {"touch": [1]}}', encoding="utf-8")
    assert cli._cache_key_for(target, _gate_inputs(target)) != base


def test_cache_write_failure_does_not_fail_the_gate(monkeypatch, capsys):
    def failing(*args, **kwargs):
        raise OSError(28, "No space left on device")

    monkeypatch.setattr(cli, "_write_cache", failing)
    cli._write_cache_best_effort(_target("touch"), object(), object(), {}, object(),
                                 {}, set(), "full", "full", Path("out"), "K")
    captured = capsys.readouterr()
    assert "cache not written" in captured.err


class _FixedPool:
    """A pool whose single future yields a prepared outcome, for abort paths."""

    def __init__(self, outcome):
        import concurrent.futures as cf

        self.future = cf.Future()
        if isinstance(outcome, BaseException):
            self.future.set_exception(outcome)
        else:
            self.future.set_result(outcome)
        self.terminated = []
        self.shutdown_calls = []
        class _Process:
            def __init__(self, sink):
                self._sink = sink

            def terminate(self):
                self._sink.append(True)

        self._processes = {"worker": _Process(self.terminated)}

    def submit(self, *args, **kwargs):
        return self.future

    def shutdown(self, wait=True, cancel_futures=False):
        self.shutdown_calls.append((wait, cancel_futures))


def _run_parallel_with(monkeypatch, outcome, targets):
    import concurrent.futures as cf
    from types import SimpleNamespace

    pool = _FixedPool(outcome)
    monkeypatch.setattr(cf, "ProcessPoolExecutor", lambda **kwargs: pool)
    args = SimpleNamespace(ref="ref", ours="ours", no_reuse=False)
    return pool, args


def test_parallel_worker_bug_aborts_and_terminates(monkeypatch, tmp_path):
    pool, args = _run_parallel_with(monkeypatch, RuntimeError("boom"), [])
    with pytest.raises(SetupError):
        cli._run_all_parallel([_target("touch")], tmp_path, args, 2)
    assert pool.shutdown_calls == [(False, True)]
    assert len(pool.terminated) == 1


def test_parallel_keyboard_interrupt_terminates(monkeypatch, tmp_path):
    pool, args = _run_parallel_with(monkeypatch, KeyboardInterrupt(), [])
    with pytest.raises(KeyboardInterrupt):
        cli._run_all_parallel([_target("touch")], tmp_path, args, 2)
    assert pool.shutdown_calls == [(False, True)]
    assert len(pool.terminated) == 1


def test_run_module_reuses_the_parsed_document(monkeypatch, tmp_path):
    document = {"rows": []}
    monkeypatch.setattr(cli, "_cache_key_for", lambda target, inputs: "K")
    monkeypatch.setattr(cli.cache, "lookup", lambda path, key: document)
    seen = {}
    monkeypatch.setattr(
        cli, "recompute_derived",
        lambda target, **kw: seen.update(kw) or _result("touch"),
    )
    cli.run_module(_target("touch"), out_dir=tmp_path)
    assert seen["document"] is document


def test_cached_rows_keep_the_witness_evidence(tmp_path):
    """A hit must publish the same witness block as the full run."""
    row = report.FunctionRow(
        ref_addr=0x10001000, ref_name="a", ref_size=8,
        our_addr=0x20002000, our_name="a", our_size=8,
        status="EXACT", pair_by="name", pair_score=100,
        first_diff_ref=None, first_diff_off=None, first_diff_our=None,
        first_diff_kind="", masks=1, uncertain=(), note="",
        witness="data:1",
        witness_evidence=("data-window:1 - 0x4 data-window (witness-reloc rva 0x10)",),
    )
    document = cli._row_detail(row)
    assert document["witness_evidence"] == list(row.witness_evidence)
    restored = cli._row_from_cache(document)
    assert restored.witness_evidence == row.witness_evidence
    assert restored.witness == row.witness
