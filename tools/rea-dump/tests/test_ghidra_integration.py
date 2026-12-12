import json
import os
import subprocess
import sys
from pathlib import Path

import pytest

from dumpkit.ghidra import ghidra_command, run_ghidra

ROOT = Path(__file__).resolve().parents[3]
BIN = ROOT / "ref" / "Modules" / "SCRIPT_LIBRIARY.dll"
GHIDRA = Path(os.environ.get("GHIDRA_HOME",
                             r"C:\Users\Artem\ghidra_12.1.4_PUBLIC"))

pytestmark = pytest.mark.skipif(BIN.exists() is False, reason="ref/ missing")


def test_command_has_import_and_postscript(tmp_path):
    cmd = ghidra_command(BIN, tmp_path / "raw", ghidra_home=GHIDRA,
                         project_dir=tmp_path / "proj", project_name="p1")
    assert any("-import" == c for c in cmd)
    assert any("-postScript" == c for c in cmd)
    assert str(BIN) in cmd


@pytest.mark.skipif(os.environ.get("REA_DUMP_INTEGRATION") != "1",
                    reason="set REA_DUMP_INTEGRATION=1")
def test_ghidra_dump_script_libriary(tmp_path):
    raw = tmp_path / "raw"
    run_ghidra(BIN, raw, ghidra_home=GHIDRA, project_dir=tmp_path / "proj")
    meta = json.loads((raw / "meta.json").read_text(encoding="utf-8"))
    fns = [json.loads(line) for line in
           (raw / "functions.jsonl").read_text(encoding="utf-8").splitlines()]
    assert meta["provider"] == "ghidra"
    assert len(fns) >= 175
    assert all(isinstance(f["addr"], int) for f in fns)

    # String references must keep the quoted form order.py attributes units by.
    comments = [i["comment"] for f in fns for i in f["insns"] if i.get("comment")]
    assert comments, "no string comments emitted"
    assert any(c.startswith('"') and c.endswith('"') for c in comments)

    # Externals are listed in meta and never emitted as body functions.
    externals = meta["externals"]
    assert isinstance(externals, list) and externals
    assert all(isinstance(e, int) for e in externals)
    assert not ({f["addr"] for f in fns} & set(externals))
