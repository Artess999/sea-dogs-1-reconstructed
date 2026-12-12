"""Tests for the reccmp row-ledger gate (all synthetic, no build, no reccmp)."""

import copy
import json
import sys
from pathlib import Path
from types import SimpleNamespace

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

import regress  # noqa: E402
from regress import (  # noqa: E402
    ConfigError,
    baseline_payload,
    compare,
    load_baseline,
    main,
    parse_document,
    write_baseline_file,
)


def document(*rows, function_count=None):
    """Build a reccmp-shaped document from (addr, name, matching, recomp[, type[, effective]])."""
    data = []
    for row in rows:
        address, name, matching, recomp, *rest = row
        row_type = rest[0] if rest else 1
        effective = rest[1] if len(rest) > 1 else False
        entry = {
            "address": address,
            "name": name,
            "matching": matching,
            "recomp": "0x1" if recomp else None,
            "type": row_type,
        }
        if effective:
            entry["effective"] = True
        data.append(entry)
    if function_count is None:
        function_count = sum(1 for row in data if row["type"] in (1, 10))
    return {"file": "M.dll", "format": 1, "timestamp": 0, "data": data,
            "function_count": function_count}


def parsed(*rows, function_count=None):
    return parse_document(document(*rows, function_count=function_count), "<test>", "M")


def kinds(result):
    return [failure["kind"] for failure in result["failures"]]


def test_equal_rows_pass_with_zero_counts():
    baseline = parsed(("0x1000", "A", 1.0, True), ("0x1010", "B", 0.5, True))
    result = compare(baseline, parsed(("0x1000", "A", 1.0, True), ("0x1010", "B", 0.5, True)))
    assert result["ok"] is True
    assert result["failures"] == []
    assert result["infos"] == []
    assert result["counts"] == {
        "up": 0, "down": 0, "new": 0, "lost": 0, "renamed": 0, "unmatched": 0,
        "effective_lost": 0, "effective_gained": 0, "type_changed": 0,
    }


def test_up_is_info_and_moves_the_score():
    result = compare(
        parsed(("0x1000", "A", 0.5, True)),
        parsed(("0x1000", "A", 0.75, True)),
    )
    assert result["ok"] is True
    assert result["counts"]["up"] == 1
    assert result["score_delta"] == pytest.approx(0.25)
    assert [info["kind"] for info in result["infos"]] == ["up"]


def test_down_fails_and_prints_the_delta():
    result = compare(
        parsed(("0x10022510", "BI_BuffLineNode::Relayout", 0.957746, True)),
        parsed(("0x10022510", "BI_BuffLineNode::Relayout", 0.297872, True)),
    )
    assert result["ok"] is False
    assert kinds(result) == ["down"]
    failure = result["failures"][0]
    assert failure["delta"] == pytest.approx(0.297872 - 0.957746)
    assert failure["line"] == (
        "0x10022510 BI_BuffLineNode::Relayout 0.957746 -> 0.297872 (-0.659874) DOWN"
    )


def test_lost_row_fails():
    result = compare(
        parsed(("0x1000", "A", 1.0, True), ("0x1010", "B", 1.0, True)),
        parsed(("0x1000", "A", 1.0, True)),
    )
    assert result["ok"] is False
    assert result["counts"]["lost"] == 1
    assert kinds(result) == ["lost"]
    assert result["failures"][0]["line"].endswith("LOST")


def test_new_row_is_info_only():
    result = compare(
        parsed(("0x1000", "A", 1.0, True)),
        parsed(("0x1000", "A", 1.0, True), ("0x1010", "B", 1.0, True)),
    )
    assert result["ok"] is True
    assert result["counts"]["new"] == 1
    assert [info["kind"] for info in result["infos"]] == ["new", "function_count"]
    assert result["infos"][0]["line"].endswith("NEW")


def test_new_below_100_row_drops_the_score_and_fails():
    result = compare(
        parsed(("0x1000", "A", 1.0, True)),
        parsed(("0x1000", "A", 1.0, True), ("0x1010", "B", 0.5, True)),
    )
    assert result["ok"] is False
    assert result["counts"]["new"] == 1
    assert kinds(result) == ["score"]


def test_rename_is_mispair_unless_allowed():
    baseline = parsed(("0x1000", "Old", 1.0, True))
    current = parsed(("0x1000", "New", 1.0, True))
    failed = compare(baseline, current)
    assert failed["ok"] is False
    assert kinds(failed) == ["mispair"]
    assert "MISPAIR" in failed["failures"][0]["line"]

    allowed = compare(baseline, current, allow_rename=True)
    assert allowed["ok"] is True
    assert allowed["counts"]["renamed"] == 1
    assert [info["kind"] for info in allowed["infos"]] == ["rename"]


def test_lost_recomp_is_unmatched():
    result = compare(
        parsed(("0x1000", "A", 1.0, True)),
        parsed(("0x1000", "A", 1.0, False)),
    )
    assert result["ok"] is False
    assert kinds(result) == ["unmatched"]
    assert "UNMATCHED" in result["failures"][0]["line"]


def test_epsilon_boundary_is_inclusive():
    baseline = parsed(("0x1000", "A", 0.5, True))
    within = compare(baseline, parsed(("0x1000", "A", 0.5 - 4e-10, True)), epsilon=1e-9)
    beyond = compare(baseline, parsed(("0x1000", "A", 0.5 - 2e-9, True)), epsilon=1e-9)
    assert within["ok"] is True
    assert beyond["ok"] is False
    assert kinds(beyond) == ["down"]


def test_score_drop_without_a_down_row_fails():
    baseline = parsed(
        *((f"0x{0x1000 + i * 0x10:x}", f"F{i}", 1.0, True) for i in range(10)),
        function_count=10,
    )
    current = parse_document(
        document(
            *((f"0x{0x1000 + i * 0x10:x}", f"F{i}", 1.0, True) for i in range(10)),
            function_count=11,
        ),
        "<test>",
        "M",
    )
    result = compare(baseline, current)
    assert result["ok"] is False
    assert result["counts"]["down"] == 0
    assert kinds(result) == ["score"]
    assert "no row moved down" in result["failures"][0]["line"]


def test_function_count_drop_fails():
    baseline = parsed(("0x1000", "A", 1.0, True), ("0x1010", "B", 1.0, True),
                      function_count=3)
    current = parsed(("0x1000", "A", 1.0, True), ("0x1010", "B", 1.0, True),
                     function_count=2)
    result = compare(baseline, current)
    assert result["ok"] is False
    assert "function_count" in kinds(result)


def test_vtable_rows_are_gated_but_excluded_from_score():
    baseline = parsed(("0x1000", "A", 1.0, True), ("0x2000", "V::`vftable'", 0.8, True, 5))
    current = parsed(("0x1000", "A", 1.0, True), ("0x2000", "V::`vftable'", 0.5, True, 5))
    result = compare(baseline, current)
    assert result["ok"] is False
    assert result["counts"]["down"] == 1
    assert result["score"] == pytest.approx(1.0)
    assert result["score_delta"] == pytest.approx(0.0)


def test_lost_and_new_vtable_rows_are_counted():
    baseline = parsed(("0x1000", "A", 1.0, True), ("0x2000", "V::`vftable'", 1.0, True, 5))
    current = parsed(("0x1000", "A", 1.0, True), ("0x3000", "W::`vftable'", 1.0, True, 5))
    result = compare(baseline, current)
    assert result["ok"] is False
    assert result["counts"]["lost"] == 1
    assert result["counts"]["new"] == 1
    assert kinds(result) == ["lost"]


def test_empty_baseline_treats_every_row_as_new():
    empty = parse_document({"data": [], "function_count": 0}, "<empty>", "M")
    result = compare(empty, parsed(("0x1000", "A", 1.0, True)))
    assert result["ok"] is True
    assert result["counts"]["new"] == 1
    assert result["baseline_score"] == pytest.approx(0.0)


def test_score_uses_function_count_and_ignores_vtables():
    ledger = parse_document(
        {
            "file": "M.dll",
            "function_count": 2,
            "data": [
                {"address": "0x1000", "name": "A", "matching": 1.0, "recomp": "0x1", "type": 1},
                {"address": "0x1010", "name": "B", "matching": 0.5, "recomp": "0x2", "type": 1},
                {"address": "0x2000", "name": "V", "matching": 0.0, "recomp": None, "type": 5},
            ],
        },
        "<test>",
        "M",
    )
    assert ledger["score"] == pytest.approx(0.75)
    assert ledger["below100"] == 2


def test_below100_change_is_reported():
    baseline = parsed(("0x1000", "A", 0.9, True), ("0x1010", "B", 1.0, True))
    current = parsed(("0x1000", "A", 1.0, True), ("0x1010", "B", 1.0, True))
    result = compare(baseline, current)
    assert result["baseline_below100"] == 1
    assert result["below100"] == 0
    assert "below100" in [info["kind"] for info in result["infos"]]


def test_header_matches_the_round_note_shape():
    result = compare(
        parsed(("0x1000", "A", 0.5, True)),
        parsed(("0x1000", "A", 1.0, True)),
    )
    assert regress.format_header(result, "WorldMap") == (
        "WorldMap: 1 rows, 50.000000 -> 100.000000 (+50.000000), "
        "1 up, 0 down, 0 new, 0 lost"
    )


def test_parse_rejects_duplicate_addresses():
    bad = document(("0x1000", "A", 1.0, True), ("0x1000", "B", 1.0, True))
    with pytest.raises(ConfigError):
        parse_document(bad, "<test>", "M")


def test_baseline_payload_is_compact_and_has_no_hunks(tmp_path):
    ledger = parse_document(
        {
            "file": "M.dll",
            "function_count": 1,
            "data": [
                {
                    "address": "0x1000",
                    "name": "A",
                    "matching": 1.0,
                    "recomp": "0x1",
                    "type": 1,
                    "diff": [["@@ -1 +1 @@", []]],
                }
            ],
        },
        "<test>",
        "M",
    )
    payload = baseline_payload(
        module="M",
        target="M",
        scope="nolib",
        head="abc1234",
        created="2026-01-01T00:00:00Z",
        rows=ledger["rows"],
        function_count=ledger["function_count"],
        score=ledger["score"],
    )
    assert list(payload) == [
        "schema", "module", "target", "scope", "head", "created", "score_formula",
        "build", "rows", "function_count", "score",
    ]
    assert payload["schema"] == regress.SCHEMA_VERSION
    assert payload["score_formula"] == regress.SCORE_FORMULA
    assert payload["rows"] == {"0x1000": ["A", 1.0, True, False, 1]}
    path = tmp_path / "M.nolib.json"
    write_baseline_file(path, payload)
    text = path.read_text(encoding="utf-8")
    assert "diff" not in text
    loaded = load_baseline(path)
    assert loaded["score"] == pytest.approx(ledger["score"])
    assert compare(loaded, ledger)["ok"] is True


def write_json(path: Path, document_dict: dict) -> Path:
    path.write_text(json.dumps(document_dict), encoding="utf-8")
    return path


def good_document():
    return document(
        ("0x1000", "Alpha", 1.0, True),
        ("0x1010", "Beta", 1.0, True),
        ("0x1020", "Gamma", 0.5, True),
    )


def doctored_document():
    doctored = copy.deepcopy(good_document())
    rows = {row["address"]: row for row in doctored["data"]}
    rows["0x1010"]["matching"] = 0.25
    doctored["data"].remove(rows["0x1020"])
    rows["0x1000"]["name"] = "Renamed"
    return doctored


def test_check_json_pass_and_three_distinct_failures(tmp_path, capsys):
    good = write_json(tmp_path / "good.json", good_document())
    doctored = write_json(tmp_path / "doctored.json", doctored_document())

    assert main(["--check-json", str(good), str(good)]) == 0
    assert "0 down, 0 new, 0 lost" in capsys.readouterr().out

    assert main(["--check-json", str(good), str(doctored)]) == 1
    output = capsys.readouterr().out
    assert output.count("DOWN") == 1
    assert output.count("LOST") == 1
    assert output.count("MISPAIR") == 1
    assert "Renamed" in output


def test_check_json_accepts_a_compact_baseline(tmp_path, capsys):
    good = write_json(tmp_path / "good.json", good_document())
    baseline_dir = tmp_path / "baselines"
    assert main(
        ["--check-json", str(good), str(good), "--set-baseline",
         "--baseline-dir", str(baseline_dir)]
    ) == 0
    capsys.readouterr()
    baseline = baseline_dir / "M.nolib.json"
    assert baseline.exists()

    assert main(["--check-json", str(baseline), str(good)]) == 0
    assert "0 down, 0 new, 0 lost" in capsys.readouterr().out


def test_set_baseline_refuses_to_lower_and_force_overrides(tmp_path, capsys):
    good = write_json(tmp_path / "good.json", good_document())
    bad = write_json(tmp_path / "bad.json", doctored_document())
    baseline_dir = tmp_path / "baselines"
    command = ["--check-json", str(good), str(good), "--set-baseline",
               "--baseline-dir", str(baseline_dir)]
    assert main(command) == 0
    capsys.readouterr()
    baseline = baseline_dir / "M.nolib.json"
    original = json.loads(baseline.read_text(encoding="utf-8"))["score"]

    refused = [*command[:2], str(bad), *command[3:]]
    assert main(refused) == 1
    output = capsys.readouterr().out
    assert "REFUSED" in output
    assert "--force" in output
    assert json.loads(baseline.read_text(encoding="utf-8"))["score"] == pytest.approx(original)

    assert main([*refused, "--force"]) == 0
    assert "baseline written (forced)" in capsys.readouterr().out
    assert json.loads(baseline.read_text(encoding="utf-8"))["score"] < original


def test_set_baseline_refuses_a_same_score_gate_failure(tmp_path, capsys):
    good = write_json(tmp_path / "good.json", good_document())
    renamed_doc = copy.deepcopy(good_document())
    renamed_doc["data"][0]["name"] = "Renamed"
    renamed = write_json(tmp_path / "renamed.json", renamed_doc)
    baseline_dir = tmp_path / "baselines"

    command = ["--check-json", str(good), str(good), "--set-baseline",
               "--baseline-dir", str(baseline_dir)]
    assert main(command) == 0
    capsys.readouterr()

    refused = [*command[:2], str(renamed), *command[3:]]
    assert main(refused) == 1
    output = capsys.readouterr().out
    assert "REFUSED" in output
    assert "gate failure" in output

    assert main([*refused, "--allow-rename"]) == 0
    assert "baseline written" in capsys.readouterr().out


def test_json_summary_is_machine_readable(tmp_path, capsys):
    good = write_json(tmp_path / "good.json", good_document())
    assert main(["--check-json", str(good), str(good), "--json"]) == 0
    summary = json.loads(capsys.readouterr().out)
    assert summary["ok"] is True
    assert summary["modules"][0]["module"] == "M"
    scope = summary["modules"][0]["scopes"][0]
    assert scope["rows"] == 3
    assert scope["counts"]["down"] == 0
    assert scope["failures"] == []


def test_check_json_rejects_module_arguments(tmp_path, capsys):
    good = write_json(tmp_path / "good.json", good_document())
    assert main(["--check-json", str(good), str(good), "--module", "M"]) == 2
    assert "--check-json does not take" in capsys.readouterr().err


def test_measurement_dir_refuses_reports_reccmp(tmp_path):
    args = SimpleNamespace(out="reports/reccmp")
    with pytest.raises(ConfigError):
        regress.measurement_dir(tmp_path, args, "M")


def test_baseline_dir_refuses_reports_reccmp(tmp_path):
    with pytest.raises(ConfigError):
        regress.baseline_dir(tmp_path, "reports/reccmp")


def test_missing_baseline_is_a_config_error(tmp_path, capsys):
    assert main(["--module", "WorldMap", "--baseline-dir", str(tmp_path)]) == 2
    assert "missing baseline" in capsys.readouterr().err


def test_build_refuses_multiple_modules_without_jobs(capsys):
    assert main(["--module", "WorldMap", "--module", "touch", "--build"]) == 2
    assert "--jobs 1" in capsys.readouterr().err


def test_junction_missing_is_a_config_error(tmp_path):
    with pytest.raises(ConfigError):
        regress.assert_canonical_junction(tmp_path, junction=tmp_path / "nope")


def test_unknown_module_is_a_config_error(capsys):
    assert main(["--module", "NotARealModule"]) == 2
    assert "unknown module" in capsys.readouterr().err


# --------------------------------------------------------------------------
# Effective accuracy, type handling and schema 2


def test_effective_match_loss_fails_without_a_raw_drop():
    baseline = parsed(("0x1000", "A", 0.9736842105263158, True, 1, True))
    current = parsed(("0x1000", "A", 0.9736842105263158, True, 1))
    result = compare(baseline, current)
    assert result["ok"] is False
    assert kinds(result) == ["effective"]
    assert result["counts"]["effective_lost"] == 1
    assert result["baseline_score"] == pytest.approx(1.0)
    assert result["score"] == pytest.approx(0.9736842105263158)
    assert "EFFECTIVE MATCH LOST" in result["failures"][0]["line"]


def test_effective_match_gain_is_info_and_raises_the_score():
    baseline = parsed(("0x1000", "A", 0.97, True, 1))
    current = parsed(("0x1000", "A", 0.97, True, 1, True))
    result = compare(baseline, current)
    assert result["ok"] is True
    assert result["counts"]["effective_gained"] == 1
    assert result["score"] == pytest.approx(1.0)
    assert "effective" in [info["kind"] for info in result["infos"]]


def test_thunk_is_not_a_function_but_vtordisp_is():
    thunk = parsed(("0x1000", "T", 1.0, True, 9), function_count=0)
    vtordisp = parsed(("0x1000", "V", 1.0, True, 10), function_count=1)
    assert thunk["function_rows"] == 0
    assert thunk["score"] == pytest.approx(0.0)
    assert vtordisp["function_rows"] == 1
    assert vtordisp["score"] == pytest.approx(1.0)


def test_type_change_is_a_failure():
    baseline = parsed(("0x1000", "A", 1.0, True, 9), function_count=0)
    current = parsed(("0x1000", "A", 1.0, True, 10), function_count=1)
    result = compare(baseline, current)
    assert result["ok"] is False
    assert kinds(result) == ["type"]
    assert result["counts"]["type_changed"] == 1
    assert "TYPE" in result["failures"][0]["line"]


def test_old_report_without_type_uses_the_name_heuristic():
    ledger = parse_document(
        {
            "file": "M.dll",
            "function_count": 2,
            "data": [
                {"address": "0x1000", "name": "A", "matching": 1.0, "recomp": "0x1"},
                {"address": "0x2000", "name": "V::`vftable'", "matching": 1.0, "recomp": "0x2"},
                {"address": "0x3000", "name": "V::`vtordisp", "matching": 0.5, "recomp": "0x3"},
            ],
        },
        "<test>",
        "M",
    )
    assert ledger["rows"]["0x1000"]["type"] == 1
    assert ledger["rows"]["0x2000"]["type"] == 5
    assert ledger["rows"]["0x3000"]["type"] == 10
    assert ledger["function_rows"] == 2
    assert ledger["score"] == pytest.approx(0.75)


def test_compensated_regression_fails_even_though_the_score_rises():
    baseline = parsed(("0x1000", "A", 1.0, True), ("0x1010", "B", 0.5, True))
    current = parsed(("0x1000", "A", 0.9, True), ("0x1010", "B", 0.9, True))
    result = compare(baseline, current)
    assert result["score_delta"] > 0
    assert result["ok"] is False
    assert kinds(result) == ["down"]
    assert result["failures"][0]["address"] == "0x1000"


def test_baseline_stores_effective_and_type(tmp_path):
    ledger = parsed(("0x1000", "A", 0.97, True, 10, True))
    payload = baseline_payload(
        module="M",
        target="M",
        scope="nolib",
        head="h",
        created="c",
        rows=ledger["rows"],
        function_count=ledger["function_count"],
        score=ledger["score"],
    )
    assert payload["rows"]["0x1000"] == ["A", 0.97, True, True, 10]
    path = tmp_path / "M.nolib.json"
    write_baseline_file(path, payload)
    loaded = load_baseline(path)
    assert loaded["rows"]["0x1000"]["effective"] is True
    assert loaded["rows"]["0x1000"]["type"] == 10


def test_baseline_scope_is_validated(tmp_path, capsys):
    ledger = parse_document(good_document(), "<g>", "M")
    payload = baseline_payload(
        module="M",
        target="M",
        scope="full",
        head="h",
        created="c",
        rows=ledger["rows"],
        function_count=ledger["function_count"],
        score=ledger["score"],
    )
    path = tmp_path / "M.full.json"
    write_baseline_file(path, payload)
    report = write_json(tmp_path / "good.json", good_document())

    assert main(["--check-json", str(path), str(report)]) == 2
    assert "scope" in capsys.readouterr().err
    assert main(["--check-json", str(path), str(report), "--scope", "full"]) == 0
    assert "M full:" in capsys.readouterr().out


def test_legacy_baseline_schema_is_rejected(tmp_path):
    path = tmp_path / "M.nolib.json"
    path.write_text(
        json.dumps(
            {
                "module": "M",
                "target": "M",
                "scope": "nolib",
                "rows": {"0x1000": ["A", 1.0, True]},
                "function_count": 1,
                "score": 1.0,
            }
        ),
        encoding="utf-8",
    )
    with pytest.raises(ConfigError):
        load_baseline(path)


def test_build_identity_comparison():
    same = regress.compare_build_identity(
        {"sha256": "a" * 64, "reference_sha256": "r" * 64},
        {"sha256": "a" * 64, "reference_sha256": "r" * 64},
    )
    assert same["same"] is True

    different = regress.compare_build_identity(
        {"sha256": "a" * 64, "reference_sha256": "r" * 64},
        {"sha256": "b" * 64, "reference_sha256": "r" * 64},
    )
    assert different["same"] is False
    assert "different analysis relink" in different["line"]
    assert "canonical analysis build" in different["line"]

    missing = regress.compare_build_identity(None, {"sha256": "b" * 64})
    assert missing["same"] is None
    assert "no analysis build identity" in missing["line"]


def test_reference_change_is_reported():
    result = regress.compare_build_identity(
        {"sha256": "a" * 64, "reference_sha256": "r" * 64},
        {"sha256": "a" * 64, "reference_sha256": "s" * 64},
    )
    assert result["same"] is False
    assert "reference image sha256" in result["changes"]


# --------------------------------------------------------------------------
# Stale output, corrupt baselines, no-write guarantees, YAML edges


def test_stale_json_is_removed_before_a_run(tmp_path):
    json_path = tmp_path / "out.json"
    html_path = tmp_path / "out.html"
    json_path.write_text('{"data": [], "function_count": 0}', encoding="utf-8")
    html_path.write_text("<html></html>", encoding="utf-8")
    ok, _detail = regress._invoke(
        [sys.executable, "-c", "pass"], tmp_path, json_path, html_path
    )
    assert ok is False
    assert not json_path.exists()
    assert not html_path.exists()


def test_corrupt_baseline_can_be_replaced_with_force(tmp_path, capsys):
    good = write_json(tmp_path / "good.json", good_document())
    baseline_dir = tmp_path / "baselines"
    baseline_dir.mkdir()
    baseline = baseline_dir / "M.nolib.json"
    baseline.write_text("{not json", encoding="utf-8")

    command = ["--check-json", str(good), str(good), "--set-baseline",
               "--baseline-dir", str(baseline_dir)]
    assert main(command) == 2
    assert main([*command, "--force"]) == 0
    output = capsys.readouterr().out
    assert "unusable" in output or "forced" in output
    loaded = load_baseline(baseline)
    assert loaded["score"] == pytest.approx(parse_document(good_document(), "<g>", "M")["score"])


def test_check_json_writes_nothing(tmp_path, capsys):
    good = write_json(tmp_path / "good.json", good_document())
    before = {path.name for path in tmp_path.iterdir()}
    assert main(["--check-json", str(good), str(good)]) == 0
    capsys.readouterr()
    assert {path.name for path in tmp_path.iterdir()} == before


def test_module_gate_does_not_write_the_baseline(tmp_path, monkeypatch, capsys):
    ledger = parse_document(good_document(), "<g>", "touch")
    payload = baseline_payload(
        module="touch",
        target="touch",
        scope="nolib",
        head="h",
        created="c",
        rows=ledger["rows"],
        function_count=ledger["function_count"],
        score=ledger["score"],
    )
    baseline_dir = tmp_path / "baselines"
    baseline_dir.mkdir()
    baseline = baseline_dir / "touch.nolib.json"
    write_baseline_file(baseline, payload)
    before = baseline.read_bytes()

    def fake_measure(*_args, **_kwargs):
        return parse_document(good_document(), "<fake>", "touch")

    monkeypatch.setattr(regress, "measure", fake_measure)
    assert main(
        ["--module", "touch", "--nolib", "--baseline-dir", str(baseline_dir),
         "--out", str(tmp_path / "out")]
    ) == 0
    assert baseline.read_bytes() == before
    assert not list(baseline_dir.glob("*.tmp"))
    capsys.readouterr()


def test_read_builds_handles_quotes_hyphens_and_comments(tmp_path):
    text = (
        "targets:\n"
        '  ball-splash:\n'
        '    path: "D:/build/a-b.dll"  # quoted, hyphen\n'
        "    pdb: 'D:/build/a-b.pdb'\n"
        "  plain:\n"
        "    path: D:/build/plain.dll\n"
        "    pdb: D:/build/plain.pdb\n"
    )
    (tmp_path / "reccmp-build.yml").write_text(text, encoding="utf-8")
    builds = regress.read_builds(tmp_path)
    assert builds["ball-splash"]["path"] == "D:/build/a-b.dll"
    assert builds["ball-splash"]["pdb"] == "D:/build/a-b.pdb"
    mini = regress._mini_yaml(text)
    assert mini["targets"]["ball-splash"]["path"] == "D:/build/a-b.dll"


def test_junction_failure_does_not_mask_a_build_error(tmp_path, monkeypatch, capsys):
    calls = {"junction": 0}

    def fake_build(_root, _module):
        raise regress.MeasureError("original build error")

    def fake_junction(_root, junction=None):
        calls["junction"] += 1
        if calls["junction"] == 1:
            return "fake expected k3_source"
        raise ConfigError("junction moved during the build")

    monkeypatch.setattr(regress, "build_module", fake_build)
    monkeypatch.setattr(regress, "assert_canonical_junction", fake_junction)
    code = main(
        ["--module", "touch", "--build", "--set-baseline",
         "--baseline-dir", str(tmp_path / "baselines"),
         "--out", str(tmp_path / "out")]
    )
    captured = capsys.readouterr()
    assert code == 1
    assert "original build error" in captured.err
    assert "junction check after a failed build" in captured.err


def test_preflight_rejects_a_corrupt_baseline_before_building(tmp_path, capsys):
    directory = tmp_path / "baselines"
    directory.mkdir()
    (directory / "touch.nolib.json").write_text("{bad", encoding="utf-8")
    with pytest.raises(ConfigError):
        regress.preflight_baselines(directory, ["touch"], ["nolib"], force=False)
    regress.preflight_baselines(directory, ["touch"], ["nolib"], force=True)
    assert "will replace unusable baseline" in capsys.readouterr().err


def test_write_baseline_cleans_the_tmp_file_on_failure(tmp_path, monkeypatch):
    payload = baseline_payload(
        module="M",
        target="M",
        scope="nolib",
        head="h",
        created="c",
        rows=parsed(("0x1000", "A", 1.0, True))["rows"],
        function_count=1,
        score=1.0,
    )
    path = tmp_path / "M.nolib.json"

    def fail_replace(*_args, **_kwargs):
        raise OSError("replace failed")

    monkeypatch.setattr(regress.os, "replace", fail_replace)
    with pytest.raises(ConfigError):
        write_baseline_file(path, payload)
    assert not path.exists()
    assert not (tmp_path / "M.nolib.json.tmp").exists()


def test_wrong_farm_junction_is_rejected(tmp_path):
    root = tmp_path / "repo"
    (root / "k3_source").mkdir(parents=True)
    farm = tmp_path / "farm"
    farm.mkdir()
    with pytest.raises(ConfigError):
        regress.assert_canonical_junction(root, junction=farm)
