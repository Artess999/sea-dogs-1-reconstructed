import json

from dumpkit.report import build_report, render_markdown


def test_report_lists_missing_target_and_gap(tmp_path):
    rea = tmp_path / "rea"
    (rea / "ida" / "touch").mkdir(parents=True)
    (rea / "ida" / "touch" / "manifest.json").write_text(
        '{"module":"touch","counts":{"procedures":276,"pseudocode_failed":0,'
        '"gaps_unexplained":0},"generated_at":"2026-11-05T00:00:00+00:00"}',
        encoding="utf-8",
    )
    bins = tmp_path / "Modules"
    bins.mkdir()
    (bins / "touch.dll").write_bytes(b"x")
    (bins / "SOUNDSERVICE.DLL").write_bytes(b"x")
    csv = tmp_path / "current.csv"
    csv.write_text("module,verdict\n touch,exact\n", encoding="utf-8")
    report = build_report(rea, csv, bin_roots=[tmp_path])
    text = render_markdown(report)
    assert "SOUNDSERVICE" in text
    assert "| touch | exact | 276 |" in text
    assert any("SOUNDSERVICE" in problem for problem in report["problems"])


def test_ghidra_gaps_are_informational(tmp_path):
    rea = tmp_path / "rea"
    (rea / "ghidra" / "touch").mkdir(parents=True)
    (rea / "ghidra" / "touch" / "manifest.json").write_text(
        '{"module":"tree","counts":{"procedures":1}}', encoding="utf-8")
    (rea / "ghidra" / "touch" / "coverage.json").write_text(
        '{"after":{"unexplained":["0x10001010"]}}', encoding="utf-8")
    csv = tmp_path / "current.csv"
    csv.write_text("module,verdict\ntouch,exact\n", encoding="utf-8")
    report = build_report(rea, csv, bin_roots=[tmp_path])
    assert report["problems"] == []
    assert report["rows"][0]["module"] == "touch"


def test_report_does_not_flag_accepted_gaps(tmp_path):
    rea = tmp_path / "rea"
    mod = rea / "ida" / "touch"
    mod.mkdir(parents=True)
    (mod / "manifest.json").write_text(
        json.dumps({"counts": {"procedures": 1}}), encoding="utf-8")
    (mod / "coverage.json").write_text(
        json.dumps({"after": {"unexplained": ["0x10001010"]}}),
        encoding="utf-8")
    csv = tmp_path / "current.csv"
    csv.write_text("module,verdict\ntouch,exact\n", encoding="utf-8")
    report = build_report(
        rea, csv, bin_roots=[tmp_path],
        accepted={"modules": {"touch": {
            "allow_unexplained": ["0x10001010"], "reason": "string"}}},
    )
    assert report["problems"] == []
    assert report["totals"]["accepted"] == 1
    assert report["totals"]["unaccepted"] == 0


def test_report_shows_a_running_target(tmp_path):
    rea = tmp_path / "rea"
    rea.mkdir()
    (rea / "status.json").write_text(
        '{"running":[{"module":"ENGINE","providers":["ida"],'
        '"started_at":"2026-11-05T00:00:00+00:00","pid":7}]}',
        encoding="utf-8",
    )
    csv = tmp_path / "current.csv"
    csv.write_text("module,verdict\n", encoding="utf-8")
    report = build_report(rea, csv, bin_roots=[tmp_path])
    text = render_markdown(report)
    assert "## Running" in text
    assert "ENGINE (ida)" in text
