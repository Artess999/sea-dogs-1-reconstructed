from pathlib import Path

import pytest

import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import edit1251  # noqa: E402


def test_roundtrip_cp1251(tmp_path: Path) -> None:
    path = tmp_path / "sample.cpp"
    text = 'const char *s = "Привет";\r\n'
    edit1251.write_text(path, text)
    assert edit1251.read_text(path) == text
    assert b"\xcf\xf0\xe8\xe2\xe5\xf2" in path.read_bytes()


def test_rejects_utf8_bom(tmp_path: Path) -> None:
    path = tmp_path / "bom.cpp"
    path.write_bytes(b"\xef\xbb\xbfint x;")
    assert "UTF-8 BOM" in edit1251.validate(path.read_bytes())


def test_detects_utf8_cyrillic(tmp_path: Path) -> None:
    path = tmp_path / "utf8.cpp"
    path.write_bytes('const char *s = "Привет";'.encode("utf-8"))
    assert "UTF-8 Cyrillic (must be cp1251)" in edit1251.validate(path.read_bytes())


def test_rejects_replacement_character(tmp_path: Path) -> None:
    path = tmp_path / "bad.cpp"
    path.write_bytes(b'const char *s = "bad \xef\xbf\xbd char";')
    assert "U+FFFD replacement character" in edit1251.validate(path.read_bytes())


def test_replace_requires_exactly_one_match(tmp_path: Path) -> None:
    path = tmp_path / "sample.cpp"
    edit1251.write_text(path, "a\r\nb\r\n")
    old = tmp_path / "old.txt"
    new = tmp_path / "new.txt"
    old.write_text("a", encoding="utf-8")
    new.write_text("c", encoding="utf-8")
    assert edit1251._replace(path, old, new) == 0
    assert edit1251.read_text(path) == "c\r\nb\r\n"
    assert edit1251._replace(path, old, new) == 2
