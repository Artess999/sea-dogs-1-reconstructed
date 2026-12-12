"""Tests for metadata-only analysis copies of the recovered DMC originals."""

import hashlib
import json
import struct
import sys
from pathlib import Path

import pefile
import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import dmc_original  # noqa: E402

ROOT = Path(__file__).resolve().parents[3]
SOURCE_ROOT = ROOT / "ref" / "our-dump" / "K3_DMC_recovered"

IMAGE_SCN_MEM_EXECUTE = 0x20000000
IMAGE_SCN_MEM_READ = 0x40000000

SECTIONS = [
    (".sforce3", 0x60000040),
    (".RDATA", 0x60000040),
    (".sforce3", 0x60000040),
    (".rsrc", 0x40000040),
]
SECTION_SIZE = 0x200
HEADER_SIZE = 0x200


def _make_image(
    path: Path,
    base: int,
    code_byte: int,
    *,
    pointer_delta: int = 0,
    pointer_section: int = 1,
) -> None:
    """Write a minimal PE32 image whose section RVAs equal file offsets.

    ``pointer_delta`` shifts ``PointerToRawData`` for ``pointer_section`` only,
    producing an image that violates the ``RVA == file offset`` invariant.
    """
    header = bytearray(HEADER_SIZE)
    header[0:2] = b"MZ"
    struct.pack_into("<I", header, 0x3C, 0x40)
    header[0x40:0x44] = b"PE\0\0"
    coff = 0x44
    struct.pack_into(
        "<HHIIIHH",
        header,
        coff,
        0x14C,
        len(SECTIONS),
        0,
        0,
        0,
        224,
        0x0102,
    )
    optional = coff + 20
    struct.pack_into("<H", header, optional, 0x10B)
    struct.pack_into("<I", header, optional + 28, base)
    struct.pack_into("<I", header, optional + 32, SECTION_SIZE)
    struct.pack_into("<I", header, optional + 36, SECTION_SIZE)
    struct.pack_into("<I", header, optional + 56, HEADER_SIZE + SECTION_SIZE * len(SECTIONS))
    struct.pack_into("<I", header, optional + 60, HEADER_SIZE)
    struct.pack_into("<H", header, optional + 68, 3)
    struct.pack_into("<I", header, optional + 92, 16)
    table = optional + 224
    for index, (name, characteristics) in enumerate(SECTIONS):
        offset = table + index * 40
        encoded = name.encode("ascii")
        header[offset : offset + len(encoded)] = encoded
        rva = HEADER_SIZE + index * SECTION_SIZE
        raw_pointer = rva + (pointer_delta if index == pointer_section else 0)
        struct.pack_into(
            "<IIII", header, offset + 8, SECTION_SIZE, rva, SECTION_SIZE, raw_pointer
        )
        struct.pack_into("<I", header, offset + 36, characteristics)

    data = bytearray(header)
    for index, _ in enumerate(SECTIONS):
        rva = HEADER_SIZE + index * SECTION_SIZE
        if index == 0:
            content = bytes((code_byte + i) & 0xFF for i in range(SECTION_SIZE))
        else:
            content = bytes((index * 17 + i) & 0xFF for i in range(SECTION_SIZE))
        data[rva : rva + SECTION_SIZE] = content
    path.write_bytes(bytes(data))


def _write_source(root: Path, **image_kwargs) -> None:
    root.mkdir(parents=True, exist_ok=True)
    for index, module in enumerate(dmc_original.REFERENCE):
        filename, _ = dmc_original.REFERENCE[module]
        _make_image(root / filename, 0x10000000, 0x40 + index, **image_kwargs)


def _section_offset(path: Path, index: int, field: int) -> int:
    data = path.read_bytes()
    e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
    optional_size = struct.unpack_from("<H", data, e_lfanew + 20)[0]
    return e_lfanew + 24 + optional_size + index * 40 + field


def _image_base_offset(path: Path) -> int:
    data = path.read_bytes()
    e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
    return e_lfanew + 24 + 28


def _set_word(path: Path, offset: int, value: int) -> None:
    data = bytearray(path.read_bytes())
    struct.pack_into("<I", data, offset, value)
    path.write_bytes(bytes(data))


def _write_manifest(out: Path, manifest: dict) -> None:
    (out / "manifest.json").write_text(
        json.dumps(manifest, indent=2, ensure_ascii=False) + "\n",
        encoding="utf-8",
    )


@pytest.fixture()
def built(tmp_path):
    source = tmp_path / "source"
    out = tmp_path / "out"
    _write_source(source)
    manifest = dmc_original.build_reference(source, out)
    return source, out, manifest


def test_reference_bases_are_exact() -> None:
    assert dmc_original.REFERENCE == {
        "ENGINE": ("ENGINE_decrypted.exe", 0x00400000),
        "LOCATION": ("Location_decrypted.dll", 0x04410000),
        "XINTERFACE": ("XInterface_decrypted.dll", 0x04D90000),
        "SOUNDSERVICE": ("SoundService_decrypted.dll", 0x04A30000),
    }


def test_base_is_patched(built) -> None:
    source, out, manifest = built
    for module, (_, base) in dmc_original.REFERENCE.items():
        path = out / manifest["modules"][module]["path"]
        image = pefile.PE(str(path))
        try:
            assert image.OPTIONAL_HEADER.ImageBase == base
        finally:
            image.close()
        source_image = pefile.PE(str(source / manifest["modules"][module]["source"]))
        try:
            assert source_image.OPTIONAL_HEADER.ImageBase == 0x10000000
        finally:
            source_image.close()


def test_code_bytes_unchanged(built) -> None:
    source, out, manifest = built
    for module, module_manifest in manifest["modules"].items():
        source_path = source / module_manifest["source"]
        output_path = out / module_manifest["path"]
        source_hash = dmc_original.code_sha256(
            source_path, module_manifest["code_rva"], module_manifest["code_size"]
        )
        output_hash = dmc_original.code_sha256(
            output_path, module_manifest["code_rva"], module_manifest["code_size"]
        )
        assert source_hash == output_hash, module
        assert output_hash == module_manifest["output_code_sha256"]


def test_only_first_sforce3_is_executable(built) -> None:
    _, out, manifest = built
    for module, module_manifest in manifest["modules"].items():
        path = out / module_manifest["path"]
        image = pefile.PE(str(path))
        try:
            sections = list(image.sections)
            names = [s.Name.rstrip(b"\0").decode("latin-1") for s in sections]
            first_code = names.index(".sforce3")
            for index, section in enumerate(sections):
                executable = bool(section.Characteristics & IMAGE_SCN_MEM_EXECUTE)
                readable = bool(section.Characteristics & IMAGE_SCN_MEM_READ)
                assert readable, (module, names[index])
                assert executable == (index == first_code), (module, names[index])
        finally:
            image.close()


def test_section_layout_unchanged(built) -> None:
    source, out, manifest = built
    for module, module_manifest in manifest["modules"].items():
        source_image = pefile.PE(str(source / module_manifest["source"]))
        output_image = pefile.PE(str(out / module_manifest["path"]))
        try:
            source_sections = [
                (s.Name, s.VirtualAddress, s.Misc_VirtualSize, s.SizeOfRawData, s.PointerToRawData)
                for s in source_image.sections
            ]
            output_sections = [
                (s.Name, s.VirtualAddress, s.Misc_VirtualSize, s.SizeOfRawData, s.PointerToRawData)
                for s in output_image.sections
            ]
            assert output_sections == source_sections, module
        finally:
            source_image.close()
            output_image.close()


def test_manifest_records_source_and_code(built) -> None:
    source, out, manifest = built
    assert manifest["source_root"] == source.as_posix()
    assert list(manifest["modules"]) == sorted(dmc_original.REFERENCE)
    for module, (filename, base) in dmc_original.REFERENCE.items():
        entry = manifest["modules"][module]
        source_path = source / filename
        expected_path = "ENGINE.exe" if module == "ENGINE" else f"Modules/{module}.dll"
        assert entry["source"] == filename
        assert entry["source_md5"] == hashlib.md5(source_path.read_bytes()).hexdigest()
        assert entry["path"] == expected_path
        assert entry["output_md5"] == hashlib.md5((out / expected_path).read_bytes()).hexdigest()
        assert entry["base"] == base
        assert entry["code_rva"] == HEADER_SIZE
        assert entry["code_size"] == SECTION_SIZE
        assert entry["source_code_sha256"] == entry["output_code_sha256"]
        assert [section["name"] for section in entry["sections"]] == [
            name for name, _ in SECTIONS
        ]
        assert [section["rva"] for section in entry["sections"]] == [
            HEADER_SIZE + index * SECTION_SIZE for index in range(len(SECTIONS))
        ]
        assert [section["size"] for section in entry["sections"]] == [
            SECTION_SIZE for _ in SECTIONS
        ]
        assert [section["executable"] for section in entry["sections"]] == [
            True,
            False,
            False,
            False,
        ]

    text = (out / "manifest.json").read_text(encoding="utf-8")
    assert text == json.dumps(manifest, indent=2, ensure_ascii=False) + "\n"
    positions = [text.index(f'"{module}"') for module in sorted(dmc_original.REFERENCE)]
    assert positions == sorted(positions)


def test_verify_reference_accepts_fresh_build(built) -> None:
    _, out, _ = built
    assert dmc_original.verify_reference(out) == []


def test_verify_reference_reports_executable_data_section(built) -> None:
    _, out, manifest = built
    path = out / manifest["modules"]["ENGINE"]["path"]
    _set_word(path, _section_offset(path, 3, 36), 0x60000040)
    problems = dmc_original.verify_reference(out)
    assert problems
    assert any("ENGINE" in problem and ".rsrc" in problem for problem in problems)


def test_verify_reference_reports_corrupt_code(built) -> None:
    _, out, manifest = built
    entry = manifest["modules"]["XINTERFACE"]
    path = out / entry["path"]
    data = bytearray(path.read_bytes())
    data[entry["code_rva"]] ^= 0xFF
    path.write_bytes(bytes(data))
    problems = dmc_original.verify_reference(out)
    assert problems
    assert any("XINTERFACE" in problem for problem in problems)


@pytest.mark.parametrize(
    "module, stale_base",
    [
        ("LOCATION", 0x04460000),
        ("XINTERFACE", 0x04E00000),
        ("SOUNDSERVICE", 0x04A40000),
    ],
)
def test_verify_reference_rejects_stale_base(built, module, stale_base) -> None:
    _, out, manifest = built
    path = out / manifest["modules"][module]["path"]
    _set_word(path, _image_base_offset(path), stale_base)
    problems = dmc_original.verify_reference(out)
    assert any(module in problem and "ImageBase" in problem for problem in problems)


def test_verify_reference_reports_missing_module_file(built) -> None:
    _, out, manifest = built
    (out / manifest["modules"]["SOUNDSERVICE"]["path"]).unlink()
    problems = dmc_original.verify_reference(out)
    assert problems
    assert any("SOUNDSERVICE" in problem for problem in problems)


def test_verify_reference_reports_missing_manifest(built) -> None:
    _, out, _ = built
    (out / "manifest.json").unlink()
    assert dmc_original.verify_reference(out) != []


def test_verify_reference_reports_non_object_manifest(built) -> None:
    _, out, _ = built
    (out / "manifest.json").write_text("[]\n", encoding="utf-8")
    problems = dmc_original.verify_reference(out)
    assert problems
    assert any("manifest" in problem for problem in problems)


def test_verify_reference_reports_undecodable_manifest(built) -> None:
    _, out, _ = built
    (out / "manifest.json").write_bytes(b"\xff\xfe\x00")
    problems = dmc_original.verify_reference(out)
    assert problems
    assert any("manifest" in problem for problem in problems)


def test_verify_reference_reports_non_object_modules(built) -> None:
    _, out, manifest = built
    manifest["modules"] = []
    _write_manifest(out, manifest)
    problems = dmc_original.verify_reference(out)
    assert problems
    assert any("modules" in problem for problem in problems)


def test_verify_reference_reports_non_object_module_entry(built) -> None:
    _, out, manifest = built
    manifest["modules"]["ENGINE"] = "not a module"
    _write_manifest(out, manifest)
    problems = dmc_original.verify_reference(out)
    assert problems
    assert any("ENGINE" in problem for problem in problems)


def test_verify_reference_reports_code_rva_mismatch(built) -> None:
    _, out, manifest = built
    entry = manifest["modules"]["ENGINE"]
    entry["code_rva"] = HEADER_SIZE + SECTION_SIZE
    _write_manifest(out, manifest)
    problems = dmc_original.verify_reference(out)
    assert problems
    assert any("ENGINE" in problem and "code RVA" in problem for problem in problems)


def test_verify_reference_reports_non_executable_code_section(built) -> None:
    _, out, manifest = built
    path = out / manifest["modules"]["LOCATION"]["path"]
    _set_word(path, _section_offset(path, 0, 36), 0x40000040)
    problems = dmc_original.verify_reference(out)
    assert problems
    assert any(
        "LOCATION" in problem and ".sforce3" in problem and "executable" in problem
        for problem in problems
    )


def test_verify_reference_reports_raw_pointer_mismatch(built) -> None:
    _, out, manifest = built
    path = out / manifest["modules"]["XINTERFACE"]["path"]
    _set_word(path, _section_offset(path, 2, 20), HEADER_SIZE + 3 * SECTION_SIZE)
    problems = dmc_original.verify_reference(out)
    assert problems
    assert any(
        "XINTERFACE" in problem and "PointerToRawData" in problem for problem in problems
    )


def test_build_reference_rejects_raw_pointer_mismatch(tmp_path) -> None:
    source = tmp_path / "source"
    out = tmp_path / "out"
    _write_source(source, pointer_delta=0x10, pointer_section=1)
    with pytest.raises(ValueError, match="PointerToRawData"):
        dmc_original.build_reference(source, out)


@pytest.mark.skipif(not SOURCE_ROOT.is_dir(), reason="recovered originals are local")
def test_real_recovered_images(tmp_path) -> None:
    out = tmp_path / "out"
    manifest = dmc_original.build_reference(SOURCE_ROOT, out)
    assert dmc_original.verify_reference(out) == []
    for module, (filename, base) in dmc_original.REFERENCE.items():
        entry = manifest["modules"][module]
        assert entry["source_md5"] == hashlib.md5((SOURCE_ROOT / filename).read_bytes()).hexdigest()
        assert entry["base"] == base
        assert (
            dmc_original.code_sha256(out / entry["path"], entry["code_rva"], entry["code_size"])
            == entry["source_code_sha256"]
        )
