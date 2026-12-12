"""Sanity check for the committed DMC baseline (reports/baseline.csv)."""

import csv
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[3]
BASELINE = ROOT / "reports" / "baseline.csv"


@pytest.mark.skipif(not BASELINE.exists(), reason="reports/baseline.csv is committed")
def test_baseline_file():
    # 45 DLL + ENGINE; SEA_OPERATOR is a Debug build and included.
    with BASELINE.open(encoding="utf-8") as handle:
        rows = {row["module"]: row for row in csv.DictReader(handle)}
    assert len(rows) == 46, f"expected 46 targets in baseline, got {len(rows)}"
    assert "ENGINE" in rows
    assert "SEA_OPERATOR" in rows
    assert all(0.0 <= float(row["score"]) <= 100.0 for row in rows.values())
    # COLLIDE was already identical in the K3 tree.
    assert float(rows["COLLIDE"]["score"]) > 99.9
