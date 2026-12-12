"""Build metadata-only analysis copies of the recovered DMC original images.

The recovered images under ``ref/our-dump/K3_DMC_recovered`` keep the PE
preferred ``ImageBase`` while their code contains absolute addresses based at
the runtime load base.  They also mark every section executable.  This module
copies the four images byte-for-byte and patches only header metadata:
``ImageBase`` and section characteristics.  Every code byte stays unchanged.
"""

from __future__ import annotations

import hashlib
import json
import struct
from pathlib import Path

import pefile

REFERENCE = {
    "ENGINE": ("ENGINE_decrypted.exe", 0x00400000),
    "LOCATION": ("Location_decrypted.dll", 0x04410000),
    "XINTERFACE": ("XInterface_decrypted.dll", 0x04D90000),
    "SOUNDSERVICE": ("SoundService_decrypted.dll", 0x04A30000),
}

IMAGE_SCN_MEM_EXECUTE = 0x20000000
IMAGE_SCN_MEM_READ = 0x40000000

_PE32_MAGIC = 0x10B
_IMAGE_BASE_OFFSET = 28
_SECTION_CHARACTERISTICS_OFFSET = 36
_SECTION_HEADER_SIZE = 40


def _output_path(module: str) -> str:
    """Return the manifest-relative output path for a module."""
    return "ENGINE.exe" if module == "ENGINE" else f"Modules/{module}.dll"


def _header_layout(data: bytes) -> tuple[int, int, int]:
    """Return (optional-header offset, optional-header size, section count)."""
    if len(data) < 0x40 or data[:2] != b"MZ":
        raise ValueError("not a PE image (missing MZ header)")
    e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
    if data[e_lfanew : e_lfanew + 4] != b"PE\0\0":
        raise ValueError("not a PE image (missing PE signature)")
    coff = e_lfanew + 4
    section_count = struct.unpack_from("<H", data, coff + 2)[0]
    optional_size = struct.unpack_from("<H", data, coff + 16)[0]
    optional = coff + 20
    if struct.unpack_from("<H", data, optional)[0] != _PE32_MAGIC:
        raise ValueError("only PE32 images are supported")
    return optional, optional_size, section_count


def _patch_metadata(data: bytearray, base: int) -> tuple[list[dict], int, int]:
    """Patch ImageBase and executable flags; return sections and code range."""
    optional, optional_size, section_count = _header_layout(data)
    struct.pack_into("<I", data, optional + _IMAGE_BASE_OFFSET, base)

    table = optional + optional_size
    sections: list[dict] = []
    code_rva: int | None = None
    code_size = 0
    for index in range(section_count):
        offset = table + index * _SECTION_HEADER_SIZE
        name = data[offset : offset + 8].split(b"\0", 1)[0].decode("latin-1")
        _virtual_size, rva, raw_size, raw_pointer = struct.unpack_from(
            "<IIII", data, offset + 8
        )
        if raw_size > 0 and raw_pointer != rva:
            raise ValueError(
                f"section {name} has PointerToRawData 0x{raw_pointer:X} != "
                f"VirtualAddress 0x{rva:X}; code hashing treats RVA as a file offset"
            )
        characteristics = struct.unpack_from(
            "<I", data, offset + _SECTION_CHARACTERISTICS_OFFSET
        )[0]
        if name == ".sforce3" and code_rva is None:
            code_rva = rva
            code_size = raw_size
            characteristics |= IMAGE_SCN_MEM_EXECUTE | IMAGE_SCN_MEM_READ
        else:
            characteristics &= ~IMAGE_SCN_MEM_EXECUTE
            characteristics |= IMAGE_SCN_MEM_READ
        struct.pack_into("<I", data, offset + _SECTION_CHARACTERISTICS_OFFSET, characteristics)
        sections.append(
            {
                "name": name,
                "rva": rva,
                "size": raw_size,
                "executable": bool(characteristics & IMAGE_SCN_MEM_EXECUTE),
            }
        )

    if code_rva is None:
        raise ValueError("no .sforce3 section")
    if code_rva + code_size > len(data):
        raise ValueError(f"code range 0x{code_rva:X}+0x{code_size:X} extends past end of file")
    return sections, code_rva, code_size


def code_sha256(path: Path, rva: int, size: int) -> str:
    """Return the SHA-256 of ``size`` bytes at RVA ``rva``.

    The recovered images keep ``RVA == file offset``; the analysis copies
    preserve that invariant so the code range is read at the same offset.
    """
    with Path(path).open("rb") as handle:
        handle.seek(rva)
        data = handle.read(size)
    if len(data) != size:
        raise ValueError(f"{path}: code range 0x{rva:X}+0x{size:X} extends past end of file")
    return hashlib.sha256(data).hexdigest()


def build_reference(source_root: Path, out_root: Path) -> dict:
    """Copy the four recovered images, patch metadata only, write a manifest."""
    source_root = Path(source_root)
    out_root = Path(out_root)
    out_root.mkdir(parents=True, exist_ok=True)

    modules: dict[str, dict] = {}
    for module in sorted(REFERENCE):
        filename, base = REFERENCE[module]
        source = source_root / filename
        relative = _output_path(module)
        output = out_root / relative
        output.parent.mkdir(parents=True, exist_ok=True)

        source_bytes = source.read_bytes()
        data = bytearray(source_bytes)
        sections, code_rva, code_size = _patch_metadata(data, base)
        output.write_bytes(bytes(data))

        modules[module] = {
            "source": filename,
            "source_md5": hashlib.md5(source_bytes).hexdigest(),
            "path": relative,
            "output_md5": hashlib.md5(bytes(data)).hexdigest(),
            "base": base,
            "code_rva": code_rva,
            "code_size": code_size,
            "source_code_sha256": code_sha256(source, code_rva, code_size),
            "output_code_sha256": hashlib.sha256(
                data[code_rva : code_rva + code_size]
            ).hexdigest(),
            "sections": sections,
        }

    manifest = {"source_root": source_root.as_posix(), "modules": modules}
    (out_root / "manifest.json").write_text(
        json.dumps(manifest, indent=2, ensure_ascii=False) + "\n",
        encoding="utf-8",
    )
    return manifest


def _verify_image(
    module: str,
    path: Path,
    expected_base: int,
    entry: dict,
    image: pefile.PE,
    problems: list[str],
) -> None:
    actual_base = image.OPTIONAL_HEADER.ImageBase
    if actual_base != expected_base:
        problems.append(
            f"{module}: ImageBase 0x{actual_base:08X} does not match 0x{expected_base:08X}"
        )

    names = [section.Name.rstrip(b"\0").decode("latin-1") for section in image.sections]
    code_index = names.index(".sforce3") if ".sforce3" in names else None
    if code_index is None:
        problems.append(f"{module}: no .sforce3 section")
    else:
        for index, section in enumerate(image.sections):
            executable = bool(section.Characteristics & IMAGE_SCN_MEM_EXECUTE)
            if index == code_index and not executable:
                problems.append(f"{module}: first .sforce3 section is not executable")
            elif index != code_index and executable:
                problems.append(f"{module}: section {names[index]} is executable")

    for index, section in enumerate(image.sections):
        if section.SizeOfRawData > 0 and section.PointerToRawData != section.VirtualAddress:
            problems.append(
                f"{module}: section {names[index]} has PointerToRawData "
                f"0x{section.PointerToRawData:X} != VirtualAddress 0x{section.VirtualAddress:X}"
            )

    code_rva = entry.get("code_rva")
    code_size = entry.get("code_size")
    if not isinstance(code_rva, int) or not isinstance(code_size, int) or code_size <= 0:
        problems.append(f"{module}: manifest code RVA/size is invalid")
        return
    if code_index is not None:
        code_section = image.sections[code_index]
        if (
            code_rva != code_section.VirtualAddress
            or code_size != code_section.SizeOfRawData
        ):
            problems.append(
                f"{module}: manifest code RVA/size 0x{code_rva:X}+0x{code_size:X} "
                f"does not match first .sforce3 section "
                f"0x{code_section.VirtualAddress:X}+0x{code_section.SizeOfRawData:X}"
            )
    try:
        digest = code_sha256(path, code_rva, code_size)
    except (OSError, ValueError) as exc:
        problems.append(f"{module}: cannot hash output code range ({exc})")
        return
    if digest != entry.get("output_code_sha256"):
        problems.append(f"{module}: output code hash does not match the manifest")
    if entry.get("source_code_sha256") != entry.get("output_code_sha256"):
        problems.append(f"{module}: manifest source and output code hashes differ")


def verify_reference(out_root: Path) -> list[str]:
    """Return human-readable discrepancies; an empty list means valid."""
    out_root = Path(out_root)
    manifest_path = out_root / "manifest.json"
    if not manifest_path.is_file():
        return ["manifest.json: missing"]
    try:
        text = manifest_path.read_text(encoding="utf-8")
    except (OSError, UnicodeDecodeError) as exc:
        return [f"manifest.json: cannot read ({exc})"]
    try:
        manifest = json.loads(text)
    except json.JSONDecodeError as exc:
        return [f"manifest.json: cannot read ({exc})"]
    if not isinstance(manifest, dict):
        return ["manifest.json: top level is not a JSON object"]

    modules = manifest.get("modules")
    if not isinstance(modules, dict):
        return ["manifest.json: modules is missing or not an object"]

    problems: list[str] = []
    for module, (_, expected_base) in REFERENCE.items():
        entry = modules.get(module)
        if not isinstance(entry, dict):
            problems.append(f"{module}: manifest entry is missing or not an object")
            continue
        relative = entry.get("path")
        if not isinstance(relative, str) or not relative:
            problems.append(f"{module}: manifest has no output path")
            continue
        path = out_root / relative
        if not path.is_file():
            problems.append(f"{module}: output file is missing ({relative})")
            continue
        if entry.get("base") != expected_base:
            problems.append(
                f"{module}: manifest base {entry.get('base')!r} does not match "
                f"0x{expected_base:08X}"
            )
        try:
            image = pefile.PE(str(path))
        except pefile.PEFormatError as exc:
            problems.append(f"{module}: cannot parse output file ({exc})")
            continue
        try:
            _verify_image(module, path, expected_base, entry, image, problems)
        finally:
            image.close()
    return problems
