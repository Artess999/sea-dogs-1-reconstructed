import hashlib
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from funcmatch import coverage
from order import RefFunc


def _image(text: bytes, va=0x1000, base=0x10000000, raw=0x200):
    import compare
    data = bytearray(raw + len(text))
    data[raw:] = text
    return compare.Image(
        path=Path("x.dll"), data=bytes(data),
        sections=[compare.Section(".text", va, len(text), raw, len(text))],
        image_base=base, ts_offset=0, checksum_offset=0,
        debug_dir=(0, 0), export_dir=(0, 0),
    )


def test_padding_and_data_are_not_gaps():
    image = _image(b"\x90\x90" + b"\x01\x02\x03\x04" + b"\xcc")
    funcs = [RefFunc(0x10001000, 2, "a")]
    gaps = coverage.text_gaps(image, funcs, [(0x10001002, 0x10001006)])
    assert gaps == []


def test_unexplained_run_is_a_gap():
    image = _image(b"\x90\x90" + b"\x01\x02\x03\x04")
    funcs = [RefFunc(0x10001000, 2, "a")]
    gaps = coverage.text_gaps(image, funcs, [])
    assert len(gaps) == 1
    assert gaps[0].kind == "gap"
    assert gaps[0].addr == 0x10001002
    assert gaps[0].size == 4


def test_unclassifiable_run_is_uncertain():
    image = _image(b"\x90" + b"\xff\xff")
    funcs = [RefFunc(0x10001000, 1, "a")]
    gaps = coverage.text_gaps(image, funcs, [])
    assert gaps[0].kind == "uncertain"


def test_load_data_ranges_reads_globals(tmp_path):
    (tmp_path / "globals.json").write_text(
        '[{"address": "0x10001000", "size": 4, "name": "x", "kind": "data"}]',
        encoding="utf-8",
    )
    image = _image(b"\x00" * 4)
    assert coverage.load_data_ranges(tmp_path, image) == [(0x10001000, 0x10001004)]


def test_load_data_ranges_reads_dump_coverage(tmp_path):
    (tmp_path / "globals.json").write_text(
        '[{"address": "0x10001000", "size": 4, "name": "x", "kind": "data"}]',
        encoding="utf-8",
    )
    image = _image(b"\x00" * 8)
    digest = hashlib.sha256(image.data).hexdigest()
    (tmp_path / "coverage.json").write_text(
        '{"sha256": "' + digest + '", "data_ranges": '
        '[["0x10001004", "0x10001008"], ["0x20000000", "0x20000010"]]}',
        encoding="utf-8",
    )
    assert coverage.load_data_ranges(tmp_path, image) == [
        (0x10001000, 0x10001004),
        (0x10001004, 0x10001008),
    ]


def test_load_data_ranges_ignores_coverage_from_another_build(tmp_path):
    (tmp_path / "globals.json").write_text("[]", encoding="utf-8")
    (tmp_path / "coverage.json").write_text(
        '{"sha256": "0000", "data_ranges": [["0x10001000", "0x10001004"]]}',
        encoding="utf-8",
    )
    image = _image(b"\x00" * 8)
    assert coverage.load_data_ranges(tmp_path, image) == []


def test_load_data_ranges_ignores_bad_coverage(tmp_path):
    (tmp_path / "globals.json").write_text("[]", encoding="utf-8")
    (tmp_path / "coverage.json").write_text("{not json", encoding="utf-8")
    image = _image(b"\x00" * 4)
    assert coverage.load_data_ranges(tmp_path, image) == []
