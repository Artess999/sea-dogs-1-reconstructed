import hashlib
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import pytest

import dmc_original
from funcmatch import inventory, masks
from funcmatch.errors import SetupError, StaleDumpError

#: The verified bases of the four 2019 targets.
RECOVERED_BASES = {
    "ENGINE": 0x00400000,
    "LOCATION": 0x04410000,
    "XINTERFACE": 0x04D90000,
    "SOUNDSERVICE": 0x04A30000,
}


def _sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def _make_target_tree(root: Path) -> Path:
    (root / "ref" / "Modules").mkdir(parents=True)
    (root / "ref" / "Modules" / "touch.dll").write_bytes(b"ref")
    (root / "ours" / "ENGINE" / "modules").mkdir(parents=True)
    (root / "ours" / "ENGINE" / "modules" / "touch.dll").write_bytes(b"ours")
    (root / "ours" / "Touch" / "Release").mkdir(parents=True)
    (root / "ours" / "Touch" / "Release" / "TOUCH.map").write_text("map", encoding="latin-1")
    (root / "refdumps" / "touch").mkdir(parents=True)
    (root / "ourdumps" / "touch").mkdir(parents=True)
    return root


def test_resolve_target_default_layout(tmp_path):
    root = _make_target_tree(tmp_path)
    target = inventory.resolve_target(
        "touch",
        ref_root=root / "ref",
        ours_root=root / "ours",
        ref_dump_root=root / "refdumps",
        our_dump_root=root / "ourdumps",
    )
    assert target.ref_path == root / "ref" / "Modules" / "touch.dll"
    assert target.our_path == root / "ours" / "ENGINE" / "modules" / "touch.dll"
    assert target.map_path == root / "ours" / "Touch" / "Release" / "TOUCH.map"
    assert target.ref_dump == root / "refdumps" / "touch"
    assert target.our_dump == root / "ourdumps" / "touch"


def test_resolve_target_engine_and_sea_operator(tmp_path):
    root = tmp_path
    (root / "ref").mkdir()
    (root / "ref" / "ENGINE.exe").write_bytes(b"ref")
    (root / "ref" / "Modules").mkdir()
    (root / "ref" / "Modules" / "SEA_OPERATOR.dll").write_bytes(b"ref")
    (root / "ours" / "ENGINE").mkdir(parents=True)
    (root / "ours" / "ENGINE" / "ENGINE.exe").write_bytes(b"ours")
    (root / "ours" / "ENGINE" / "Release").mkdir()
    (root / "ours" / "ENGINE" / "Release" / "ENGINE.map").write_text("map", encoding="latin-1")
    (root / "ours" / "Sea_operator" / "Debug").mkdir(parents=True)
    (root / "ours" / "Sea_operator" / "Debug" / "SEA_OPERATOR.map").write_text("map", encoding="latin-1")
    (root / "refdumps" / "ENGINE").mkdir(parents=True)
    (root / "refdumps" / "SEA_OPERATOR").mkdir()
    (root / "ourdumps" / "ENGINE").mkdir(parents=True)
    (root / "ourdumps" / "SEA_OPERATOR").mkdir()

    engine = inventory.resolve_target(
        "ENGINE", ref_root=root / "ref", ours_root=root / "ours",
        ref_dump_root=root / "refdumps", our_dump_root=root / "ourdumps",
        ref_set="patch2019",
    )
    assert engine.ref_path == root / "ref" / "ENGINE.exe"
    assert engine.our_path == root / "ours" / "ENGINE" / "ENGINE.exe"
    assert engine.map_path == root / "ours" / "ENGINE" / "Release" / "ENGINE.map"

    sea = inventory.resolve_target(
        "SEA_OPERATOR", ref_root=root / "ref", ours_root=root / "ours",
        ref_dump_root=root / "refdumps", our_dump_root=root / "ourdumps",
    )
    assert sea.map_path == root / "ours" / "Sea_operator" / "Debug" / "SEA_OPERATOR.map"
    assert sea.our_path == root / "ours" / "ENGINE" / "modules" / "SEA_OPERATOR.dll"


def test_validate_ref_dump_sha_mismatch_is_setup_error(tmp_path):
    _make_target_tree(tmp_path)
    target = inventory.resolve_target(
        "touch", ref_root=tmp_path / "ref", ours_root=tmp_path / "ours",
        ref_dump_root=tmp_path / "refdumps", our_dump_root=tmp_path / "ourdumps",
    )
    ref_manifest = {
        "tool_version": "1.1",
        "analyser": {"version": "9.3"},
        "sha256": "deadbeef",
    }
    (target.ref_dump / "manifest.json").write_text(
        json.dumps(ref_manifest), encoding="utf-8"
    )
    (target.our_dump / "manifest.json").write_text(
        json.dumps({
            "tool_version": "1.1",
            "analyser": {"version": "9.3"},
            "sha256": _sha(target.our_path),
        }),
        encoding="utf-8",
    )
    with pytest.raises(SetupError):
        inventory.validate_our_dump(target)


def test_validate_our_dump_rejects_stale_binary(tmp_path):
    _make_target_tree(tmp_path)
    target = inventory.resolve_target(
        "touch", ref_root=tmp_path / "ref", ours_root=tmp_path / "ours",
        ref_dump_root=tmp_path / "refdumps", our_dump_root=tmp_path / "ourdumps",
    )
    ref_manifest = {"tool_version": "1.1", "analyser": {"version": "9.3"}}
    (target.ref_dump / "manifest.json").write_text(
        json.dumps(ref_manifest), encoding="utf-8"
    )
    manifest = target.our_dump / "manifest.json"
    manifest.write_text(
        json.dumps({**ref_manifest, "sha256": "deadbeef"}), encoding="utf-8"
    )
    with pytest.raises(StaleDumpError):
        inventory.validate_our_dump(target)

    manifest.write_text(
        json.dumps({**ref_manifest, "sha256": _sha(target.our_path)}),
        encoding="utf-8",
    )
    inventory.validate_our_dump(target)

    manifest.write_text(
        json.dumps({
            "tool_version": "1.0",
            "analyser": {"version": "9.3"},
            "sha256": _sha(target.our_path),
        }),
        encoding="utf-8",
    )
    with pytest.raises(SetupError):
        inventory.validate_our_dump(target)

    manifest.unlink()
    with pytest.raises(SetupError):
        inventory.validate_our_dump(target)


def test_witness_functions_reads_ghidra_only_addresses(tmp_path):
    ida = tmp_path / "ref" / "rea" / "ida" / "touch"
    ghidra = tmp_path / "ref" / "rea" / "ghidra" / "touch"
    ida.mkdir(parents=True)
    ghidra.mkdir(parents=True)
    (ida / "procedures.json").write_text(
        json.dumps([{"addr": "0x10001000", "size": 8, "name": "a"}]),
        encoding="utf-8",
    )
    (ghidra / "procedures.json").write_text(
        json.dumps([
            {"addr": "0x10001000", "size": 8, "name": "a"},
            {"addr": "0x10002000", "size": 4, "name": "b"},
        ]),
        encoding="utf-8",
    )
    target = inventory.Target("touch", Path("r"), Path("o"), None, ida, Path("od"))
    assert inventory.witness_functions(target) == (0x10002000,)


def test_witness_inside_an_ida_body_is_not_a_gap(tmp_path):
    ida = tmp_path / "ref" / "rea" / "ida" / "touch"
    ghidra = tmp_path / "ref" / "rea" / "ghidra" / "touch"
    ida.mkdir(parents=True)
    ghidra.mkdir(parents=True)
    (ida / "procedures.json").write_text(
        json.dumps([{"addr": "0x10001000", "size": 16, "name": "a"}]),
        encoding="utf-8",
    )
    (ghidra / "procedures.json").write_text(
        json.dumps([
            {"addr": "0x10001000", "size": 16, "name": "a"},
            {"addr": "0x10001008", "size": 8, "name": "tail"},
            {"addr": "0x10002000", "size": 4, "name": "missing"},
        ]),
        encoding="utf-8",
    )
    target = inventory.Target("touch", Path("r"), Path("o"), None, ida, Path("od"))
    assert inventory.witness_functions(target) == (0x10002000,)


def test_load_pseudocode_handles_error_file(tmp_path):
    dump = tmp_path / "d"
    functions = dump / "pseudocode" / "functions"
    functions.mkdir(parents=True)
    (functions / "10001000.c").write_text("int f(){}", encoding="utf-8")
    (functions / "10002000.c.error.txt").write_text("failed", encoding="utf-8")
    assert inventory.load_pseudocode(dump, 0x10001000) == "int f(){}"
    assert inventory.load_pseudocode(dump, 0x10002000) is None


def test_load_inventory_reads_procedures_and_bodies(monkeypatch, tmp_path):
    image = inventory.compare.Image(
        path=Path("x.dll"),
        data=bytes(0x300),
        sections=[inventory.compare.Section(".text", 0x1000, 0x100, 0x200, 0x100)],
        image_base=0x10000000,
        ts_offset=0,
        checksum_offset=0,
        debug_dir=(0, 0),
        export_dir=(0, 0),
    )
    data = bytearray(image.data)
    data[0x200:0x208] = b"\x90" * 8
    image = inventory.compare.Image(
        path=image.path, data=bytes(data), sections=image.sections,
        image_base=image.image_base, ts_offset=0, checksum_offset=0,
        debug_dir=(0, 0), export_dir=(0, 0),
    )
    ref_dump = tmp_path / "refdump"
    our_dump = tmp_path / "ourdump"
    procedures = [{"addr": "0x10001000", "size": 8, "name": "sub_10001000"}]
    ref_dump.mkdir()
    our_dump.mkdir()
    (ref_dump / "procedures.json").write_text(json.dumps(procedures), encoding="utf-8")
    (our_dump / "procedures.json").write_text(json.dumps(procedures), encoding="utf-8")

    target = inventory.Target("touch", Path("ref.dll"), Path("our.dll"), None, ref_dump, our_dump)
    monkeypatch.setattr(inventory, "validate_our_dump", lambda t: None)
    monkeypatch.setattr(inventory, "load_ref_image", lambda t: image)
    monkeypatch.setattr(inventory, "load_our_image", lambda t: image)

    result = inventory.load_inventory(target)
    assert [f.addr for f in result.ref] == [0x10001000]
    assert [f.addr for f in result.our] == [0x10001000]
    assert result.ref_body[0x10001000] == b"\x90" * 8
    assert result.our_body[0x10001000] == b"\x90" * 8


# ---------------------------------------------------------------------------
# Recovered originals (2019 targets) and the base override


def _make_recovered_tree(root: Path) -> Path:
    """A ref tree with both the recovered originals and the 2019 fan-patch."""
    ref = root / "ref"
    recovered = ref / "dmc-original"
    (recovered / "Modules").mkdir(parents=True)
    (recovered / "ENGINE.exe").write_bytes(b"recovered")
    (ref / "Modules").mkdir()
    (ref / "ENGINE.exe").write_bytes(b"patch")
    for module in RECOVERED_BASES:
        if module != "ENGINE":
            (recovered / "Modules" / f"{module}.dll").write_bytes(b"recovered")
            (ref / "Modules" / f"{module}.dll").write_bytes(b"patch")
        (ref / "rea-dmc" / "ida" / module).mkdir(parents=True)
        (ref / "rea" / "ida" / module).mkdir(parents=True)
        (root / "ourdumps" / module).mkdir(parents=True)
    return ref


def _resolve(module: str, ref: Path, root: Path, **kwargs):
    return inventory.resolve_target(
        module,
        ref_root=ref,
        ours_root=root / "ours",
        ref_dump_root=ref / "rea" / "ida",
        our_dump_root=root / "ourdumps",
        **kwargs,
    )


def test_recovered_resolution_for_the_2019_modules(tmp_path):
    ref = _make_recovered_tree(tmp_path)
    for module, base in RECOVERED_BASES.items():
        target = _resolve(module, ref, tmp_path)
        if module == "ENGINE":
            expected = ref / "dmc-original" / "ENGINE.exe"
        else:
            expected = ref / "dmc-original" / "Modules" / f"{module}.dll"
        assert target.ref_path == expected
        assert target.ref_dump == ref / "rea-dmc" / "ida" / module
        assert target.base_override == base
        assert target.ref_set == "recovered"
        assert target.our_dump == tmp_path / "ourdumps" / module


def test_patch2019_resolution_keeps_the_patch_tree(tmp_path):
    ref = _make_recovered_tree(tmp_path)
    for module in RECOVERED_BASES:
        target = _resolve(module, ref, tmp_path, ref_set="patch2019")
        if module == "ENGINE":
            expected = ref / "ENGINE.exe"
        else:
            expected = ref / "Modules" / f"{module}.dll"
        assert target.ref_path == expected
        assert target.ref_dump == ref / "rea" / "ida" / module
        assert target.base_override is None
        assert target.ref_set == "patch2019"


def test_2007_module_resolution_is_identical_under_both_ref_sets(tmp_path):
    ref = _make_recovered_tree(tmp_path)
    (ref / "Modules" / "touch.dll").write_bytes(b"ref")
    (ref / "rea" / "ida" / "touch").mkdir()
    (tmp_path / "ourdumps" / "touch").mkdir()

    recovered = _resolve("touch", ref, tmp_path)
    patch = _resolve("touch", ref, tmp_path, ref_set="patch2019")

    assert recovered.ref_path == patch.ref_path == ref / "Modules" / "touch.dll"
    assert recovered.our_path == patch.our_path
    assert recovered.map_path == patch.map_path
    assert recovered.ref_dump == patch.ref_dump == ref / "rea" / "ida" / "touch"
    assert recovered.our_dump == patch.our_dump
    assert recovered.base_override is None
    assert patch.base_override is None


def test_missing_recovered_image_is_a_setup_error(tmp_path):
    ref = _make_recovered_tree(tmp_path)
    (ref / "dmc-original" / "ENGINE.exe").unlink()
    with pytest.raises(SetupError):
        _resolve("ENGINE", ref, tmp_path)


def test_missing_recovered_dump_is_a_setup_error(tmp_path):
    ref = _make_recovered_tree(tmp_path)
    (ref / "rea-dmc" / "ida" / "LOCATION").rmdir()
    with pytest.raises(SetupError):
        _resolve("LOCATION", ref, tmp_path)


def _write_pe(path: Path, base: int) -> None:
    """Write a minimal PE32 with one ``.text`` section at RVA 0x200."""
    header = bytearray(0x200)
    header[0:2] = b"MZ"
    struct.pack_into("<I", header, 0x3C, 0x40)
    header[0x40:0x44] = b"PE\0\0"
    coff = 0x44
    struct.pack_into("<HHIIIHH", header, coff, 0x14C, 1, 0, 0, 0, 224, 0x0102)
    optional = coff + 20
    struct.pack_into("<H", header, optional, 0x10B)
    struct.pack_into("<I", header, optional + 28, base)
    struct.pack_into("<I", header, optional + 32, 0x200)
    struct.pack_into("<I", header, optional + 36, 0x200)
    struct.pack_into("<I", header, optional + 56, 0x400)
    struct.pack_into("<I", header, optional + 60, 0x200)
    struct.pack_into("<H", header, optional + 68, 3)
    struct.pack_into("<I", header, optional + 92, 16)
    section = optional + 224
    header[section : section + 6] = b".text"
    struct.pack_into("<IIII", header, section + 8, 0x200, 0x200, 0x200, 0x200)
    struct.pack_into("<I", header, section + 36, 0x60000020)
    path.write_bytes(bytes(header) + b"\x90" * 0x200)


def _pe_target(path: Path, base_override: int | None) -> inventory.Target:
    return inventory.Target(
        "XINTERFACE",
        path,
        Path("our.dll"),
        None,
        Path("refdump"),
        Path("ourdump"),
        base_override=base_override,
    )


def test_load_ref_image_applies_the_base_override(tmp_path):
    path = tmp_path / "image.dll"
    _write_pe(path, 0x10000000)
    header_image = inventory.compare.load_image(path)

    overridden = inventory.load_ref_image(_pe_target(path, 0x04D90000))
    assert overridden.image_base == 0x04D90000
    assert overridden.data == header_image.data
    assert [
        (section.name, section.va, section.vsize, section.raw_off, section.raw_size)
        for section in overridden.sections
    ] == [
        (section.name, section.va, section.vsize, section.raw_off, section.raw_size)
        for section in header_image.sections
    ]

    plain = inventory.load_ref_image(_pe_target(path, None))
    assert plain.image_base == 0x10000000


def test_absolute_operand_resolves_against_the_overridden_base(tmp_path):
    path = tmp_path / "image.dll"
    _write_pe(path, 0x10000000)
    override = 0x04410000
    absolute = override + 0x200

    overridden = inventory.load_ref_image(_pe_target(path, override))
    offset = inventory.compare._rva_to_offset(
        overridden, absolute - overridden.image_base
    )
    assert offset == 0x200
    assert masks._mapped(overridden, absolute)

    header_image = inventory.load_ref_image(_pe_target(path, None))
    assert (
        inventory.compare._rva_to_offset(
            header_image, absolute - header_image.image_base
        )
        is None
    )
    assert not masks._mapped(header_image, absolute)

    # Displacement proof, not magnitude: an absolute operand that maps under
    # the header base must not map under the override (and vice versa).
    header_absolute = header_image.image_base + 0x200
    assert (
        inventory.compare._rva_to_offset(
            header_image, header_absolute - header_image.image_base
        )
        == 0x200
    )
    assert masks._mapped(header_image, header_absolute)
    assert (
        inventory.compare._rva_to_offset(
            overridden, header_absolute - overridden.image_base
        )
        is None
    )
    assert not masks._mapped(overridden, header_absolute)
