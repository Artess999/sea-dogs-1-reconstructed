import json
from pathlib import Path

import pytest

from show import show


def _dump(tmp_path: Path) -> Path:
    mod = tmp_path / "ida" / "touch"
    (mod / "asm").mkdir(parents=True)
    (mod / "pseudocode" / "functions").mkdir(parents=True)
    (mod / "procedures.json").write_text(
        json.dumps(
            [
                {
                    "addr": "0x10001000",
                    "size": 0x20,
                    "name": "sub_10001000",
                    "files": ["touch"],
                }
            ]
        ),
        encoding="utf-8",
    )
    (mod / "asm" / "10001000.asm").write_text(
        '0x10001000: push offset aTouchCpp ; ".\\\\touch.cpp"\n',
        encoding="utf-8",
    )
    (mod / "pseudocode" / "functions" / "10001000.c").write_text(
        "int sub_10001000() { return 0; }\n", encoding="utf-8"
    )
    (mod / "lines.json").write_text(json.dumps({"hints": []}), encoding="utf-8")
    return tmp_path / "ida"


def test_show_prints_function_asm_and_pseudocode(tmp_path):
    root = _dump(tmp_path)
    text = show("touch", 0x10001010, ref_root=root)
    assert "sub_10001000" in text
    assert "touch" in text
    assert "return 0" in text


def test_show_unknown_address_raises(tmp_path):
    root = _dump(tmp_path)
    with pytest.raises(LookupError):
        show("touch", 0x20000000, ref_root=root)


def test_show_matches_lowercase_assert_hints(tmp_path):
    root = _dump(tmp_path)
    mod = root / "touch"
    (mod / "procedures.json").write_text(json.dumps([
        {"addr": "0x100010d0", "size": 0x20, "name": "sub_100010D0",
         "files": ["touch"]}]), encoding="utf-8")
    (mod / "asm" / "100010D0.asm").write_text(
        '0x100010D0: ret\n', encoding="utf-8")
    (mod / "pseudocode" / "functions" / "100010D0.c").write_text(
        "int sub_100010D0() { return 0; }\n", encoding="utf-8")
    (mod / "lines.json").write_text(json.dumps({"hints": [{
        "function": "0x100010d0", "file": '".\\\\touch.cpp"',
        "line": 126, "address": "0x10001010"}]}), encoding="utf-8")
    text = show("touch", 0x100010D0, ref_root=root)
    assert "line 126" in text
