"""Тесты гейта accepted.json: missing, extra, score и PE-заголовок."""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from gate import check, load_accepted  # noqa: E402


def row(
    module,
    verdict="exact",
    score="100.0",
    header_diff="0",
    header_fields="",
    rich="ok",
    diff_bytes="0",
):
    return {
        "module": module,
        "verdict": verdict,
        "score": score,
        "header_diff": header_diff,
        "header_fields": header_fields,
        "rich": rich,
        "diff_bytes": diff_bytes,
    }


def test_missing_target_fails_without_missing_ok():
    result = check([row("SEA_OPERATOR", verdict="missing", score="")], {})
    assert result["failures"]
    assert "SEA_OPERATOR" in result["failures"][0]


def test_missing_target_pending_when_allowed():
    result = check(
        [row("SEA_OPERATOR", verdict="missing", score="")],
        {"SEA_OPERATOR": {"missing_ok": True}},
    )
    assert result["failures"] == []
    assert result["pending"] == ["SEA_OPERATOR"]


def test_extra_target_fails():
    result = check([row("Setup", verdict="extra", score="")], {})
    assert result["failures"]


def test_unknown_module_must_be_100():
    result = check([row("sea", score="99.9")], {})
    assert result["failures"]
    ok = check([row("sea")], {})
    assert ok["failures"] == []


def test_accepted_module_below_min_score_fails():
    accepted = {"sea_ai": {"min_score": 86.18}}
    assert check([row("sea_ai", verdict="differs", score="86.0")], accepted)["failures"]
    assert check([row("sea_ai", verdict="differs", score="86.2")], accepted)["failures"] == []


def test_header_diff_above_allowance_fails():
    accepted = {"Location": {"min_score": 92.73, "max_header_diff": 6}}
    assert check([row("Location", verdict="differs", score="92.74", header_diff="6")], accepted)["failures"] == []
    assert check([row("Location", verdict="differs", score="92.74", header_diff="7")], accepted)["failures"]


def test_every_header_allowance_names_its_fields():
    """max_header_diff без header_fields — допуск «на любой байт», его быть не должно."""
    accepted = load_accepted(Path(__file__).resolve().parents[1] / "accepted.json")
    for name, rule in accepted.items():
        if int(rule.get("max_header_diff", 0)) > 0:
            fields = rule.get("header_fields")
            assert fields, f"{name}: max_header_diff задан без header_fields"
            assert isinstance(fields, list) and all(isinstance(f, str) for f in fields)


def test_header_fields_pinned_for_accepted_module():
    """Допуск в 1 байт привязан к полю: другое поле заголовка валит гейт."""
    accepted = {
        "battle_interface": {
            "min_score": 100.0,
            "max_header_diff": 1,
            "header_fields": [".reloc.VirtualSize"],
        }
    }
    ok = check(
        [row("battle_interface", header_diff="1", header_fields=".reloc.VirtualSize")],
        accepted,
    )
    assert ok["failures"] == []

    bad = check(
        [row("battle_interface", header_diff="1", header_fields=".text.VirtualSize")],
        accepted,
    )
    assert bad["failures"]
    assert "unexpected field" in bad["failures"][0]

    extra = check(
        [
            row(
                "battle_interface",
                header_diff="1",
                header_fields=".reloc.VirtualSize;OptionalHeader.SizeOfImage",
            )
        ],
        accepted,
    )
    assert extra["failures"], "лишнее поле в том же допуске не должно проходить"


def test_header_diff_on_module_outside_accepted_fails():
    """Заголовок проверяется и без записи в accepted.json: допуск там 0."""
    result = check([row("sea", header_diff="4")], {})
    assert result["failures"], "1 байт заголовка у незнакомого модуля обязан валить гейт"
    assert "header" in result["failures"][0]


def test_partial_report_fails_expected_count():
    """Отчёт по одной цели (-Project) не должен проходить как полный."""
    rows = [row("a"), row("b")]
    assert check(rows, {}, expect=2)["failures"] == []
    for bad in (check(rows, {}, expect=46), check([row("a")], {}, expect=46)):
        assert bad["failures"], "число целей в отчёте обязано совпадать с ожидаемым"


def test_rich_diff_is_warning_only():
    result = check([row("ship", rich="diff")], {})
    assert result["failures"] == []
    assert result["rich_diff"] == ["ship"]


def test_empty_report_fails():
    assert check([], {})["failures"]
