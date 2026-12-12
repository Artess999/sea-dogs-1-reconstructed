from pathlib import Path

from dump import run_targets


def test_run_targets_processes_all_and_records_failure(tmp_path):
    targets = [tmp_path / f"m{i}.dll" for i in range(4)]

    def run_one(path: Path) -> dict:
        if path.stem == "m2":
            raise RuntimeError("boom")
        return {"module": path.stem, "status": "ok"}

    results = run_targets(targets, run_one, jobs=2)
    assert [r["module"] for r in results] == ["m0", "m1", "m2", "m3"]
    assert results[2]["status"] == "failed"
    assert "boom" in results[2]["error"]


def test_run_targets_calls_on_start(tmp_path):
    starts = []

    def run_one(path):
        return {"module": path.stem, "status": "ok"}

    run_targets(
        [tmp_path / "a.dll", tmp_path / "b.dll"],
        run_one,
        jobs=2,
        on_start=lambda path: starts.append(path.stem),
    )
    assert sorted(starts) == ["a", "b"]
