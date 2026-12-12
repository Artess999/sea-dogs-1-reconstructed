"""Tests for the fail-closed ref extension used by the inventory."""

from __future__ import annotations

import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import compare  # noqa: E402
from funcmatch.inventory import _extend_ref_from_our  # noqa: E402
from order import OurFunc, RefFunc  # noqa: E402
from our_extents import records_from_bytes  # noqa: E402

BASE = 0x10000000
SECTION_VA = 0x1000
RAW_OFF = 0x400
CODE_ADDR = BASE + SECTION_VA


def _image(code: bytes, raw_size: int = 0x1000) -> compare.Image:
    data = b'\x00' * RAW_OFF + code + b'\x00' * 0x100
    return compare.Image(
        path=Path('synthetic.dll'),
        data=data,
        sections=[compare.Section('.text', SECTION_VA, 0x1000, RAW_OFF, raw_size)],
        image_base=BASE,
        ts_offset=0,
        checksum_offset=0,
        debug_dir=(0, 0),
        export_dir=(0, 0),
    )


def _ref(addr: int, size: int) -> list[RefFunc]:
    return [RefFunc(addr=addr, size=size, name='ref')]


def _our(addr: int, size: int) -> list[OurFunc]:
    return [OurFunc(addr=addr, size=size, names=('our',), unit='u.obj')]


def test_extends_when_every_condition_holds():
    code = bytes(range(0x20))
    adjusted, bodies = _extend_ref_from_our(
        _ref(CODE_ADDR, 0x10), {CODE_ADDR: code[:0x10]},
        _our(CODE_ADDR, 0x20), {CODE_ADDR: code}, _image(code), {CODE_ADDR},
    )
    assert adjusted[0].size == 0x20
    assert bodies[CODE_ADDR] == code


def test_no_extension_without_an_object_record():
    code = bytes(range(0x20))
    adjusted, _ = _extend_ref_from_our(
        _ref(CODE_ADDR, 0x10), {CODE_ADDR: code[:0x10]},
        _our(CODE_ADDR, 0x20), {CODE_ADDR: code}, _image(code), set(),
    )
    assert adjusted[0].size == 0x10


def test_no_extension_when_it_would_reach_the_next_function():
    code = bytes(range(0x20))
    adjusted, _ = _extend_ref_from_our(
        _ref(CODE_ADDR, 0x10) + _ref(CODE_ADDR + 0x18, 0x8),
        {CODE_ADDR: code[:0x10], CODE_ADDR + 0x18: code[0x18:]},
        _our(CODE_ADDR, 0x20), {CODE_ADDR: code}, _image(code), {CODE_ADDR},
    )
    assert adjusted[0].size == 0x10


def test_no_extension_when_only_the_tail_differs():
    # The prefix matches byte for byte, so this fails only if the tail bytes
    # are actually compared.
    code = bytes(range(0x20))
    our_body = code[:0x10] + b'\xEE' * 0x10
    adjusted, _ = _extend_ref_from_our(
        _ref(CODE_ADDR, 0x10), {CODE_ADDR: code[:0x10]},
        _our(CODE_ADDR, 0x20), {CODE_ADDR: our_body}, _image(code), {CODE_ADDR},
    )
    assert adjusted[0].size == 0x10


def test_no_extension_past_the_section_raw_end():
    # raw_size covers only 0x18 bytes from the function start, while our record
    # claims 0x20.
    code = bytes(range(0x20))
    adjusted, _ = _extend_ref_from_our(
        _ref(CODE_ADDR, 0x10), {CODE_ADDR: code[:0x10]},
        _our(CODE_ADDR, 0x20), {CODE_ADDR: code}, _image(code, raw_size=0x18),
        {CODE_ADDR},
    )
    assert adjusted[0].size == 0x10


def _record(kind: int, name: bytes, size: int = 20) -> bytes:
    payload = (
        b'\x00' * 12
        + struct.pack('<I', size)
        + struct.pack('<I', 0)
        + struct.pack('<I', size - 1)
        + struct.pack('<I', 0x189F)
        + struct.pack('<I', 0)
        + struct.pack('<H', 0)
        + b'\x00'
        + name + b'\x00'
    )
    return struct.pack('<HH', len(payload), kind) + payload


def test_lproc32_records_are_read():
    assert records_from_bytes(_record(0x110F, b'A::Static')) == [('A::Static', 20)]


def test_non_printable_names_are_skipped():
    assert records_from_bytes(_record(0x1110, b'\xff\xfe')) == []


def _load(monkeypatch, tmp_path, procedures, extents):
    """Run _load_our_functions against synthetic dump procedures and extents."""
    from funcmatch import inventory

    dump = tmp_path / "dump"
    dump.mkdir(exist_ok=True)
    marker = dump / "boundary-corrections.txt"
    marker.write_text("0x1000 0x10\n", encoding="utf-8")
    map_path = tmp_path / "proj" / "Release" / "M.map"
    map_path.parent.mkdir(parents=True)
    map_path.write_text("map", encoding="utf-8")

    target = inventory.Target(
        "touch", tmp_path / "ref.dll", tmp_path / "our.dll", map_path, dump, dump
    )
    monkeypatch.setattr(inventory, "_procedures", lambda path, what: procedures)
    monkeypatch.setattr(inventory.order, "our_functions", lambda *args: [])
    monkeypatch.setattr(inventory.our_extents, "extents", lambda *args: (extents, {}))
    result, evidenced = inventory._load_our_functions(target)
    return {func.addr: func.size for func in result}, evidenced


def test_rejected_parent_extent_keeps_its_fragments(monkeypatch, tmp_path):
    """A refused extent must not delete the only cover its holes had."""
    procedures = [
        {"addr": "0x1000", "size": 130},
        {"addr": "0x1082", "size": 910},
    ]
    extents = {0x1000: (3696, "SAIL::Execute")}
    sizes, evidenced = _load(monkeypatch, tmp_path, procedures, extents)
    assert sizes == {0x1000: 130, 0x1082: 910}
    # A refused extent keeps the dump size, so it is not compiler-backed.
    assert evidenced == set()


def test_applied_parent_extent_drops_interior_fragments(monkeypatch, tmp_path):
    procedures = [
        {"addr": "0x1000", "size": 130},
        {"addr": "0x1082", "size": 910},
    ]
    extents = {0x1000: (0x100, "SAIL::Execute")}
    sizes, _ = _load(monkeypatch, tmp_path, procedures, extents)
    assert sizes == {0x1000: 0x100}


def test_function_with_its_own_record_survives_an_applied_parent(monkeypatch, tmp_path):
    """A body the compiler named is never an IDA fragment of its neighbour."""
    procedures = [
        {"addr": "0x1000", "size": 0x1000},
        {"addr": "0x2000", "size": 0x84},
    ]
    extents = {
        0x1000: (0x2000, "VANT::ProcessMessage"),
        0x2000: (0x84, "_funcGetSailSpeed"),
    }
    sizes, evidenced = _load(monkeypatch, tmp_path, procedures, extents)
    assert 0x2000 in sizes
    assert sizes[0x2000] == 0x84
    # Both extents are plausible for their bodies, so both were applied.
    assert evidenced == {0x1000, 0x2000}


def test_a_body_without_its_own_record_inside_an_applied_parent_is_dropped(
    monkeypatch, tmp_path
):
    """The IDA fragment the applied parent now covers is not a function."""
    procedures = [
        {"addr": "0x1000", "size": 0x1000},
        {"addr": "0x2000", "size": 0x84},
    ]
    extents = {0x1000: (0x2000, "VANT::ProcessMessage")}
    sizes, _ = _load(monkeypatch, tmp_path, procedures, extents)
    assert sizes == {0x1000: 0x2000}


def test_without_the_marker_nothing_is_dropped_and_sizes_stay(monkeypatch, tmp_path):
    procedures = [
        {"addr": "0x1000", "size": 130},
        {"addr": "0x1082", "size": 910},
    ]
    extents = {0x1000: (0x100, "SAIL::Execute")}
    from funcmatch import inventory

    _load(monkeypatch, tmp_path, procedures, extents)
    marker = tmp_path / "dump" / "boundary-corrections.txt"
    marker.unlink()
    result, _ = inventory._load_our_functions(
        inventory.Target(
            "touch", tmp_path / "ref.dll", tmp_path / "our.dll",
            tmp_path / "proj" / "Release" / "M.map",
            tmp_path / "dump", tmp_path / "dump",
        )
    )
    assert {func.addr: func.size for func in result} == {0x1000: 130, 0x1082: 910}
    # Without the marker no extent is applied, so nothing is compiler-backed.
    assert inventory._load_our_functions(
        inventory.Target(
            "touch", tmp_path / "ref.dll", tmp_path / "our.dll",
            tmp_path / "proj" / "Release" / "M.map",
            tmp_path / "dump", tmp_path / "dump",
        )
    )[1] == set()


def test_a_body_four_bytes_inside_an_applied_parent_is_dropped(monkeypatch, tmp_path):
    """Only an exact record protects a body: four bytes in is still a fragment."""
    procedures = [
        {"addr": "0x1000", "size": 0x80},
        {"addr": "0x1004", "size": 0x10},
    ]
    extents = {0x1000: (0x80, "parent")}
    sizes, _ = _load(monkeypatch, tmp_path, procedures, extents)
    assert sizes == {0x1000: 0x80}


def test_a_shifted_record_is_kept_and_its_neighbour_fragment_is_not(monkeypatch, tmp_path):
    """The rigging shape: a record one byte before IDA's start, and a real fragment."""
    procedures = [
        {"addr": "0x1001", "size": 0x84},
        {"addr": "0x2000", "size": 0x40},
        {"addr": "0x2004", "size": 0x10},
    ]
    extents = {
        0x1000: (0x84, "_funcGetSailSpeed"),
        0x2000: (0x40, "parent"),
    }
    sizes, _ = _load(monkeypatch, tmp_path, procedures, extents)
    assert sizes == {0x1001: 0x84, 0x2000: 0x40}
