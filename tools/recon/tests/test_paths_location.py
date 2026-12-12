"""Проверка, что собранный модуль не содержит чужих корневых путей."""

import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from strings_util import classify  # noqa: E402

ROOT = Path(__file__).resolve().parents[3]
DLL = ROOT / "k3_source" / "ENGINE" / "modules" / "Location.dll"

FOREIGN = ("e:", "e:\\", "workspace", "sea-dogs")


@pytest.mark.skipif(not DLL.exists(), reason="Location.dll is a build artifact")
def test_no_foreign_paths_in_location():
    strings = classify(DLL.read_bytes())
    bad = [
        s
        for s in (*strings.sources, *strings.pdb)
        if s.lower().startswith(FOREIGN[:2]) or any(f in s.lower() for f in FOREIGN[2:])
    ]
    assert not bad, f"foreign paths in {DLL}: {bad}"
