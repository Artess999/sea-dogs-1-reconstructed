"""Tests for the report index written by tools/reccmp/update_html.py."""

from __future__ import annotations

import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import update_html  # noqa: E402


def write_report(path: Path, rows: list[dict], function_count: int) -> None:
    path.write_text(
        json.dumps({"data": rows, "function_count": function_count}),
        encoding="utf-8",
    )


def test_report_accuracy_divides_by_function_rows(tmp_path: Path) -> None:
    report = tmp_path / "A.json"
    write_report(
        report,
        [
            {"type": 1, "matching": 1.0},
            {"type": 1, "matching": 0.5},
            {"type": 1, "stub": True},
            {"type": 1, "effective": True, "matching": 0.25},
            {"type": 2, "matching": 0.0},
        ],
        function_count=5,
    )

    # (1.0 + 0.5 + 1.0) / 4 function rows * 100 - same accounting as
    # tools/recon/module_percent_csv.py (not reccmp's function_count Progress).
    assert update_html.report_accuracy(str(report)) == 62.5


def test_write_index_links_module_and_prints_both_percentages(
    tmp_path: Path,
) -> None:
    write_report(
        tmp_path / "A.json",
        [{"type": 1, "matching": 1.0}],
        function_count=1,
    )
    write_report(
        tmp_path / "A_full.json",
        [{"type": 1, "matching": 0.5}],
        function_count=1,
    )
    (tmp_path / "A.html").write_text("nolib", encoding="utf-8")
    (tmp_path / "A_full.html").write_text("full", encoding="utf-8")

    update_html.write_index(tmp_path, ["A", "Missing"])

    index = (tmp_path / "index.html").read_text(encoding="utf-8")
    assert (
        '<a href="A.html" target="_blank" rel="noopener noreferrer">A</a>'
        ' / '
        '<a href="A_full.html" target="_blank" rel="noopener noreferrer">A_full</a>'
        in index
    )
    assert "100.00%" in index
    assert "50.00%" in index
    assert "Missing" not in index
    assert 'data-sort="name"' in index
    assert 'data-sort="nolib"' in index
    assert 'data-nolib="100.0"' in index
    assert 'data-lib="50.0"' in index


def test_index_sorted_by_nolib_ascending(tmp_path: Path) -> None:
    for name, nolib in (("High", 1.0), ("Low", 0.5), ("Mid", 0.75)):
        write_report(
            tmp_path / f"{name}.json",
            [{"type": 1, "matching": nolib}],
            function_count=1,
        )
        (tmp_path / f"{name}.html").write_text("report", encoding="utf-8")

    update_html.write_index(tmp_path, ["High", "Low", "Mid"])

    index = (tmp_path / "index.html").read_text(encoding="utf-8")
    positions = [
        index.index(f'data-name="{name}"') for name in ("Low", "Mid", "High")
    ]
    assert positions == sorted(positions)


def test_partial_update_does_not_remove_prefix_sibling_target_reports() -> None:
    targets = ["FORT", "FORT_CANNON", "DAMAGE"]
    existing = [
        "FORT.html",
        "FORT_full.html",
        "FORT_CANNON.html",
        "FORT_CANNON_full.html",
        "FORT_old.html",
        "DAMAGE.html",
    ]
    made = {"FORT": {"nolib": "FORT.html", "full": "FORT_full.html"}}

    assert update_html.report_owner("FORT_CANNON.html", targets) == "FORT_CANNON"
    assert update_html.report_owner("FORT_CANNON_full.html", targets) == "FORT_CANNON"
    assert update_html.report_owner("FORT_old.html", targets) == "FORT"
    assert update_html.legacy_report_files(existing, targets, made) == ["FORT_old.html"]
