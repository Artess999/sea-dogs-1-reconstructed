"""Tests for the per-method queue (synthetic reports, no reccmp run)."""

import json
import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import method_queue  # noqa: E402
from method_queue import QueueError  # noqa: E402


def row(address, name, matching, row_type=1, effective=False):
    entry = {
        "address": address,
        "name": name,
        "matching": matching,
        "recomp": "0x1",
        "type": row_type,
    }
    if effective:
        entry["effective"] = True
    return entry


def write_report(reports_dir, module, rows):
    reports_dir.mkdir(parents=True, exist_ok=True)
    functions = sum(1 for item in rows if item.get("type") in (1, 10))
    document = {
        "file": f"{module}.dll",
        "format": 1,
        "timestamp": 0,
        "data": rows,
        "function_count": functions,
    }
    (reports_dir / f"{module}.json").write_text(
        json.dumps(document), encoding="utf-8"
    )


def seed_reports(reports_dir):
    write_report(
        reports_dir,
        "A",
        [
            row("0x1000", "A::High", 0.95),
            row("0x1010", "A::Low", 0.50),
            row("0x1020", "A::Done", 1.0),
            row("0x1030", "A::Effective", 0.99, effective=True),
            row("0x1040", "A::`vftable'", 0.5, row_type=5),
            row("0x1050", "A::Data", 0.5, row_type=2),
        ],
    )
    write_report(
        reports_dir,
        "B",
        [
            row("0x2000", "B::Mid", 0.90, row_type=10),
            row("0x2010", "B::Thunk", 0.5, row_type=3),
        ],
    )


def load_queue(path):
    return json.loads(path.read_text(encoding="utf-8"))


def test_refresh_keeps_below_100_functions_sorted_by_matching(tmp_path):
    reports = tmp_path / "reports"
    queue = tmp_path / "method-queue.json"
    seed_reports(reports)

    result = method_queue.refresh(reports, queue, ["A", "B"])

    assert result["version"] == 1
    assert result["metric"] == "matching"
    assert load_queue(queue) == result
    assert [item["id"] for item in result["items"]] == [
        "A:0x1030",
        "A:0x1000",
        "B:0x2000",
        "A:0x1010",
    ]
    assert all(item["taken"] is False for item in result["items"])
    assert all(item["done"] is False for item in result["items"])
    assert all("effective" not in item for item in result["items"])
    assert result["items"][1] == {
        "id": "A:0x1000",
        "module": "A",
        "address": "0x1000",
        "name": "A::High",
        "matching": 0.95,
        "taken": False,
        "done": False,
    }


def test_refresh_writes_markdown_table(tmp_path):
    reports = tmp_path / "reports"
    queue = tmp_path / "method-queue.json"
    seed_reports(reports)

    method_queue.refresh(reports, queue, ["A", "B"])

    markdown = queue.with_suffix(".md").read_text(encoding="utf-8")
    assert markdown.splitlines() == [
        "| module | name | matching | taken |",
        "|---|---|---:|---|",
        "| A | A::Effective | 99.00% | no |",
        "| A | A::High | 95.00% | no |",
        "| B | B::Mid | 90.00% | no |",
        "| A | A::Low | 50.00% | no |",
    ]


def test_effective_rows_are_included_as_raw_matching(tmp_path):
    reports = tmp_path / "reports"
    queue = tmp_path / "method-queue.json"
    seed_reports(reports)

    result = method_queue.refresh(reports, queue, ["A", "B"])

    assert result["metric"] == "matching"
    assert result["items"][0]["id"] == "A:0x1030"
    assert "effective" not in result["items"][0]
    lines = queue.with_suffix(".md").read_text(encoding="utf-8").splitlines()
    assert lines[2] == "| A | A::Effective | 99.00% | no |"


def test_refresh_preserves_taken_for_survivors_and_drops_finished(tmp_path):
    reports = tmp_path / "reports"
    queue = tmp_path / "method-queue.json"
    seed_reports(reports)
    method_queue.refresh(reports, queue, ["A", "B"])
    method_queue.mark(queue, "A:0x1010", taken=True)

    write_report(
        reports,
        "A",
        [
            row("0x1000", "A::High", 1.0),
            row("0x1010", "A::Low", 0.80),
            row("0x1020", "A::Done", 1.0),
            row("0x1060", "A::New", 0.60),
            row("0x1030", "A::Effective", 0.99, effective=True),
        ],
    )
    (reports / "B.json").unlink()

    result = method_queue.refresh(reports, queue, ["A", "B"])

    assert [item["id"] for item in result["items"]] == [
        "A:0x1030",
        "A:0x1010",
        "A:0x1060",
    ]
    low = next(item for item in result["items"] if item["id"] == "A:0x1010")
    assert low["matching"] == 0.80
    assert low["taken"] is True
    new = next(item for item in result["items"] if item["id"] == "A:0x1060")
    assert new["taken"] is False


def test_regressed_method_returns_unmarked(tmp_path):
    reports = tmp_path / "reports"
    queue = tmp_path / "method-queue.json"
    write_report(reports, "A", [row("0x1000", "A::Work", 0.5)])
    method_queue.refresh(reports, queue, ["A"])
    method_queue.mark(queue, "A:0x1000", taken=True)

    write_report(reports, "A", [row("0x1000", "A::Work", 1.0)])
    method_queue.refresh(reports, queue, ["A"])
    assert load_queue(queue)["items"] == []

    write_report(reports, "A", [row("0x1000", "A::Work", 0.4)])
    result = method_queue.refresh(reports, queue, ["A"])
    assert result["items"][0]["taken"] is False


def test_malformed_report_leaves_existing_queue_untouched(tmp_path):
    reports = tmp_path / "reports"
    queue = tmp_path / "method-queue.json"
    seed_reports(reports)
    method_queue.refresh(reports, queue, ["A", "B"])
    method_queue.mark(queue, "A:0x1000", taken=True)
    before = queue.read_bytes()
    (reports / "B.json").write_text("{not json", encoding="utf-8")

    with pytest.raises(QueueError):
        method_queue.refresh(reports, queue, ["A", "B"])

    assert queue.read_bytes() == before


def test_take_next_and_mark(tmp_path):
    reports = tmp_path / "reports"
    queue = tmp_path / "method-queue.json"
    seed_reports(reports)
    method_queue.refresh(reports, queue, ["A", "B"])

    first = method_queue.take_next(queue)
    assert first["id"] == "A:0x1030"
    assert first["taken"] is True
    markdown = queue.with_suffix(".md").read_text(encoding="utf-8")
    assert "| A | A::Effective | 99.00% | yes |" in markdown

    remaining = method_queue.next_item(load_queue(queue))
    assert remaining["id"] == "B:0x2000"

    method_queue.mark(queue, "A:0x1030", taken=False)
    assert "| A | A::Effective | 99.00% | no |" in queue.with_suffix(".md").read_text(
        encoding="utf-8"
    )
    assert method_queue.next_item(load_queue(queue))["id"] == "A:0x1030"

    with pytest.raises(QueueError):
        method_queue.mark(queue, "A:0xffff", taken=True)


def test_next_skips_module_with_active_taken_method(tmp_path):
    reports = tmp_path / "reports"
    queue = tmp_path / "method-queue.json"
    write_report(
        reports,
        "A",
        [
            row("0x1000", "A::First", 0.95),
            row("0x1010", "A::Second", 0.94),
        ],
    )
    write_report(reports, "B", [row("0x2000", "B::First", 0.90)])
    method_queue.refresh(reports, queue, ["A", "B"])

    first = method_queue.take_next(queue)
    assert first["id"] == "A:0x1000"

    second = method_queue.take_next(queue)
    assert second["id"] == "B:0x2000"

    with pytest.raises(QueueError):
        method_queue.take_next(queue)

    method_queue.mark_done(queue, "A:0x1000")
    third = method_queue.take_next(queue)
    assert third["id"] == "A:0x1010"


def test_done_hides_markdown_and_survives_refresh(tmp_path):
    reports = tmp_path / "reports"
    queue = tmp_path / "method-queue.json"
    seed_reports(reports)
    method_queue.refresh(reports, queue, ["A", "B"])
    method_queue.take_next(queue)

    finished = method_queue.mark_done(queue, "A:0x1000")
    assert finished["taken"] is True
    assert finished["done"] is True
    markdown = queue.with_suffix(".md").read_text(encoding="utf-8")
    assert "A::High" not in markdown
    assert "B::Mid" in markdown
    state = load_queue(queue)
    high_state = next(item for item in state["items"] if item["id"] == "A:0x1000")
    assert high_state["done"] is True
    assert method_queue.next_item(state)["id"] == "B:0x2000"

    write_report(
        reports,
        "A",
        [row("0x1000", "A::High", 0.97), row("0x1010", "A::Low", 0.5)],
    )
    result = method_queue.refresh(reports, queue, ["A", "B"])
    high = next(item for item in result["items"] if item["id"] == "A:0x1000")
    assert high["matching"] == 0.97
    assert high["taken"] is True
    assert high["done"] is True
    assert "A::High" not in queue.with_suffix(".md").read_text(encoding="utf-8")

    write_report(reports, "A", [row("0x1000", "A::High", 1.0)])
    result = method_queue.refresh(reports, queue, ["A", "B"])
    assert all(item["id"] != "A:0x1000" for item in result["items"])

    write_report(reports, "A", [row("0x1000", "A::High", 0.5)])
    result = method_queue.refresh(reports, queue, ["A", "B"])
    high = next(item for item in result["items"] if item["id"] == "A:0x1000")
    assert high["taken"] is False
    assert high["done"] is False


def test_cli_refresh_take_next_and_next(tmp_path):
    root = tmp_path / "repo"
    annotations = root / "reccmp" / "annotations"
    annotations.mkdir(parents=True)
    (annotations / "A.cpp").write_text("", encoding="utf-8")
    write_report(
        root / "reports" / "reccmp",
        "A",
        [row("0x1000", "A::One", 0.5), row("0x1010", "A::Two", 0.7)],
    )

    assert method_queue.main(["refresh"], root=root) == 0
    queue = root / "reports" / "method-queue.json"
    assert [item["id"] for item in load_queue(queue)["items"]] == [
        "A:0x1010",
        "A:0x1000",
    ]

    assert method_queue.main(["take-next"], root=root) == 0
    assert load_queue(queue)["items"][0]["taken"] is True
    assert method_queue.main(["done", "A:0x1010"], root=root) == 0
    assert load_queue(queue)["items"][0]["done"] is True
    assert "A::Two" not in queue.with_suffix(".md").read_text(encoding="utf-8")
    assert method_queue.main(["next"], root=root) == 0
    assert method_queue.main(["take-next"], root=root) == 0
    assert method_queue.main(["next"], root=root) == 1

    assert method_queue.main(["mark", "A:0x1010", "--untaken"], root=root) == 0
    assert load_queue(queue)["items"][0]["taken"] is False
    assert method_queue.main(["mark", "A:0xffff"], root=root) == 1
    assert method_queue.main(["done", "A:0xffff"], root=root) == 1
