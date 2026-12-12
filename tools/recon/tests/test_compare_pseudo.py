import json
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from compare_pseudo import compare_pseudo


def _dump(root: Path, provider: str, name: str, body: str, address: int) -> None:
    module = root / provider / name
    (module / "pseudocode" / "functions").mkdir(parents=True)
    (module / "procedures.json").write_text(
        json.dumps([
            {"addr": f"0x{address:x}", "size": 0x20, "name": f"sub_{address:X}"}
        ]),
        encoding="utf-8",
    )
    (module / "pseudocode" / "functions" / f"{address:X}.c").write_text(
        "// rea-dump ida\n// name: sub\n// address: 0x0\n"
        "// size: 1\n// provider: x\n// pseudocode: provider-specific\n\n"
        + body
        + "\n",
        encoding="utf-8",
    )


def test_compare_pseudo_shows_the_body_diff(tmp_path):
    ref_root = tmp_path / "ref"
    ours_root = tmp_path / "ours"
    _dump(ref_root, "ida", "touch", "int ref_fn() { return 1; }", 0x10001000)
    _dump(ours_root, "ida", "touch", "int our_fn() { return 2; }", 0x10001000)

    text = compare_pseudo(
        "touch",
        0x10001000,
        0x10001000,
        ref_root=ref_root / "ida",
        ours_root=ours_root / "ida",
    )
    assert "int ref_fn() { return 1; }" in text
    assert "int our_fn() { return 2; }" in text
    assert text.count("---") >= 1


def test_compare_pseudo_missing_side_raises(tmp_path):
    ref_root = tmp_path / "ref"
    _dump(ref_root, "ida", "touch", "int ref_fn() { return 1; }", 0x10001000)
    with pytest.raises(LookupError):
        compare_pseudo(
            "touch",
            0x10001000,
            0x10001000,
            ref_root=ref_root / "ida",
            ours_root=tmp_path / "missing",
        )
