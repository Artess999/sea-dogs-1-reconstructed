import json
from pathlib import Path

from dumpkit.status import TargetStatus, from_result, read_status, write_status


def test_status_round_trip(tmp_path):
    path = tmp_path / "status.json"
    write_status(
        path,
        started_at="2026-11-05T00:00:00+00:00",
        targets=[
            TargetStatus(
                "touch", "touch.dll", "ok", ["ida", "ghidra"], 12.5,
                counts={"procedures": 276},
            ),
            TargetStatus(
                "net", "net.dll", "failed", ["ida"], 3.0,
                error="idalib exited 1",
            ),
        ],
    )
    data = read_status(path)
    assert data["targets"][0]["status"] == "ok"
    assert data["targets"][1]["error"] == "idalib exited 1"
    assert data["counts"] == {"ok": 1, "failed": 1, "skipped": 0}


def test_from_result_preserves_crosscheck_and_counts():
    result = {
        "module": "touch",
        "binary": "touch.dll",
        "status": "ok",
        "providers": ["ida", "ghidra"],
        "manifests": {"ida": {"counts": {"procedures": 276}}},
    }
    entry = from_result(result, duration_s=1.5)
    assert entry.module == "touch"
    assert entry.counts["procedures"] == 276


def test_from_result_marks_warnings(tmp_path):
    result = {
        "module": "net",
        "binary": "net.dll",
        "status": "ok",
        "providers": ["ida", "ghidra"],
        "warnings": ["crosscheck incomplete: 1 ghidra_only / 1 unclassified"],
        "manifests": {"ida": {"counts": {"procedures": 3646}}},
    }
    assert from_result(result, duration_s=1.0).status == "warning"


def test_read_status_missing_file_is_empty(tmp_path):
    assert read_status(tmp_path / "missing.json")["targets"] == []
from dumpkit.status import TargetStatus, load_statuses, merge_status


def test_merge_keeps_previous_targets(tmp_path):
    path = tmp_path / "status.json"
    write_status(path, started_at="2026-11-05T00:00:00+00:00", targets=[
        TargetStatus("a", "a.dll", "ok", ["ida"], 1.0),
        TargetStatus("b", "b.dll", "failed", ["ida"], 2.0, error="x"),
    ])
    statuses = load_statuses(path)
    merge_status(statuses, TargetStatus("b", "b.dll", "ok", ["ida"], 3.0))
    assert {entry.module for entry in statuses} == {"a", "b"}
    assert {entry.module: entry.status for entry in statuses} == {
        "a": "ok", "b": "ok"}


def test_status_round_trip_keeps_running_target(tmp_path):
    path = tmp_path / "status.json"
    write_status(
        path,
        started_at="2026-11-05T00:00:00+00:00",
        targets=[],
        running=[
            {"module": "ENGINE", "providers": ["ida"],
             "started_at": "2026-11-05T00:00:01+00:00", "pid": 123}
        ],
    )
    data = read_status(path)
    assert data["running"][0]["module"] == "ENGINE"
