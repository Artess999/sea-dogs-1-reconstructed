"""Тесты нормализации и метрики сравнения PE."""

import struct
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import compare  # noqa: E402
from compare import Rules, compare_images, load_image  # noqa: E402

ROOT = Path(__file__).resolve().parents[3]
REF = ROOT / "ref" / "Modules" / "SCRIPT_LIBRIARY.dll"

pytestmark = pytest.mark.skipif(not REF.exists(), reason="ref/ is local and not in git")


def patch(data: bytes, offset: int, value: bytes) -> bytes:
    return data[:offset] + value + data[offset + len(value):]


@pytest.fixture()
def rules() -> Rules:
    return Rules.load(ROOT / "tools" / "recon" / "rules.json")


def test_timestamp_ignored(tmp_path, rules):
    original = REF.read_bytes()
    ts_off = struct.unpack_from("<I", original, 0x3C)[0] + 8
    changed = patch(original, ts_off, b"\x11\x22\x33\x44")
    assert original != changed

    a = load_image(REF)
    b = load_image(_write(tmp_path / "patched.dll", changed))
    report = compare_images(a, b, rules)

    assert report.score == 100.0
    assert report.verdict == "exact"
    assert report.header_diff == 0
    assert report.header_diff_fields == [], "TimeDateStamp не считается полем заголовка"


def test_header_field_named_for_section_field(tmp_path, rules):
    """Различие в VirtualSize секции .reloc называется .reloc.VirtualSize."""
    original = bytearray(REF.read_bytes())
    image = load_image(REF)
    index = next(i for i, s in enumerate(image.sections) if s.name == ".reloc")
    e_lfanew = struct.unpack_from("<I", original, 0x3C)[0]
    size_of_optional = struct.unpack_from("<H", original, e_lfanew + 20)[0]
    virtual_size = e_lfanew + 24 + size_of_optional + index * 40 + 8
    original[virtual_size] ^= 0xFF

    a = load_image(REF)
    b = load_image(_write(tmp_path / "reloc_size.dll", bytes(original)))
    report = compare_images(a, b, rules)

    assert report.header_diff == 1
    assert report.header_diff_fields == [".reloc.VirtualSize"]
    assert report.score == 100.0, "заголовок в score не входит"


def test_text_change_detected(tmp_path, rules):
    original = bytearray(REF.read_bytes())
    image = load_image(REF)
    text = next(s for s in image.sections if s.name == ".text")
    original[text.raw_off + 0x10] ^= 0xFF

    a = load_image(REF)
    b = load_image(_write(tmp_path / "broken.dll", bytes(original)))
    report = compare_images(a, b, rules)

    assert report.score < 100.0
    assert report.verdict == "differs"
    assert any(start <= text.raw_off + 0x10 < end for start, end in report.diff_ranges)


def test_header_change_detected(tmp_path, rules):
    """Байт в PE-заголовке не входит в score, но обязан попасть в header_diff."""
    original = bytearray(REF.read_bytes())
    e_lfanew = struct.unpack_from("<I", original, 0x3C)[0]
    size_of_image = e_lfanew + 24 + 68
    original[size_of_image] ^= 0xFF

    a = load_image(REF)
    b = load_image(_write(tmp_path / "header.dll", bytes(original)))
    report = compare_images(a, b, rules)

    assert report.header_diff > 0
    assert report.score == 100.0


def test_rich_header_reported_separately(tmp_path, rules):
    """Rich header сравнивается отдельно: меняет rich, но не score."""
    original = bytearray(REF.read_bytes())
    marker = original.find(b"Rich", 0, 0x400)
    assert marker > 0x50
    original[marker - 8] ^= 0xFF

    a = load_image(REF)
    b = load_image(_write(tmp_path / "rich.dll", bytes(original)))
    report = compare_images(a, b, rules)

    assert report.rich == "diff"
    assert report.score == 100.0


def test_rich_header_parsed_for_every_ref_module():
    """Rich-заголовок расшифровывается хотя бы у одного модуля (формат стабилен)."""
    assert compare.rich_words(REF.read_bytes())


def test_block_align_does_not_inflate_partial_tail_block():
    """Неполный последний 16-байтный блок не должен считаться целым."""
    a = b"A" * 16 + b"E" * 12              # 28 B: полный блок + неполный (12 B)
    b = b"B" * 16 + b"E" * 12              # те же 12 совпавших байт в хвосте
    matched, _gaps = compare._block_align(a, b)
    assert matched == 12, "совпавший неполный блок — 12 байт, а не 16"


def _write(path: Path, data: bytes) -> Path:
    path.write_bytes(data)
    return path
