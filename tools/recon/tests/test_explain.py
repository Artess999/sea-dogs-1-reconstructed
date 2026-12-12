import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from explain import explain


def test_explain_without_build_reports_ref_only(tmp_path):
    mod = tmp_path / "rea" / "ida" / "touch"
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
        "0x10001000: ret\n", encoding="utf-8"
    )
    (mod / "pseudocode" / "functions" / "10001000.c").write_text(
        "int sub_10001000() { return 0; }\n", encoding="utf-8"
    )
    text = explain(
        "touch",
        0x10001000,
        ref_root=tmp_path / "rea" / "ida",
        ours=tmp_path / "missing",
    )
    assert "sub_10001000" in text
    assert "our side unavailable" in text
