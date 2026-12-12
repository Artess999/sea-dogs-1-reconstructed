"""Проверка точного совпадения PDB-строки собранного модуля с эталоном."""

import json
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from strings_util import classify  # noqa: E402

ROOT = Path(__file__).resolve().parents[3]
DLL = ROOT / "k3_source" / "ENGINE" / "modules" / "Location.dll"
REF = ROOT / "tools" / "recon" / "ref_pdb_paths.json"


@pytest.mark.skipif(not DLL.exists() or not REF.exists(), reason="needs ref/ and a build")
def test_location_pdb_path_exact():
    want = json.loads(REF.read_text(encoding="utf-8"))["modules"]["Location"]["pdb"]
    got = list(classify(DLL.read_bytes()).pdb)
    assert sorted(want) == sorted(got), f"want {want}, got {got}"
