"""Гейт verify.ps1: сверка reports/final.csv с tools/recon/accepted.json.

Правила:
  * отчёт обязан содержать `--expect` целей, если число задано: частичный
    отчёт (например, после `-Project`) не должен выглядеть полным;
  * цель из ref, которой нет в сборке (`verdict=missing`), — провал, если у неё
    нет `"missing_ok": true` в accepted.json; такие цели печатаются отдельно;
  * лишняя цель (`verdict=extra`) — провал;
  * модуль вне accepted.json обязан совпасть на 100% и иметь 0 различающихся
    байт PE-заголовка;
  * модуль из accepted.json не ниже `min_score` и не более `max_header_diff`
    (по умолчанию 0) различающихся байт PE-заголовка; если у правила задан
    `header_fields`, различаться могут только перечисленные поля заголовка
    (например, `.reloc.VirtualSize` у battle_interface);
  * расхождение Rich-заголовка (`rich=diff`) в score не входит — только warning.

Гейт ничего не собирает и не меняет: только читает CSV и JSON.

    python tools/recon/gate.py --csv reports/final.csv \
        --accepted tools/recon/accepted.json --expect 46
"""

from __future__ import annotations

import argparse
import csv
import json
from pathlib import Path


def load_rows(path: Path) -> list[dict]:
    with path.open(encoding="utf-8") as handle:
        return list(csv.DictReader(handle))


def load_accepted(path: Path) -> dict[str, dict]:
    document = json.loads(path.read_text(encoding="utf-8"))
    return document.get("modules", {})


def check(
    rows: list[dict], accepted: dict[str, dict], expect: int | None = None
) -> dict:
    failures: list[str] = []
    pending: list[str] = []
    rich_diff: list[str] = []
    compared = 0
    exact = 0

    if expect is not None and len(rows) != expect:
        failures.append(
            f"report has {len(rows)} targets, expected {expect}: "
            "stale or partial report (use a full verify.ps1 run)"
        )

    for row in rows:
        name = row.get("module", "?")
        verdict = row.get("verdict", "")
        rule = accepted.get(name)

        if verdict == "missing":
            if rule and rule.get("missing_ok"):
                pending.append(name)
            else:
                failures.append(
                    f"{name}: target from ref was not built/compared"
                )
            continue
        if verdict == "extra":
            failures.append(f"{name}: target is not present in ref")
            continue

        compared += 1
        score = float(row["score"])
        if score >= 100.0:
            exact += 1
        if row.get("rich") == "diff":
            rich_diff.append(name)

        # PE-заголовок проверяется всегда: у модуля вне accepted.json допуск 0.
        allowed_header = int(rule.get("max_header_diff", 0)) if rule else 0
        header_diff = int(row.get("header_diff") or 0)
        if header_diff > allowed_header:
            failures.append(
                f"{name}: PE header differs in {header_diff} B, "
                f"accepted at most {allowed_header}"
            )

        # Допуск привязан к конкретным полям: иначе «один любой байт» заголовка
        # мог бы сместиться в другое поле незаметно для гейта.
        allowed_fields = rule.get("header_fields") if rule else None
        if allowed_fields is not None:
            fields = [
                field
                for field in (row.get("header_fields") or "").split(";")
                if field
            ]
            unexpected = [field for field in fields if field not in allowed_fields]
            if unexpected:
                failures.append(
                    f"{name}: PE header differs in unexpected field(s): "
                    + ", ".join(unexpected)
                    + "; accepted only " + ", ".join(allowed_fields)
                )

        if rule is None:
            if score < 100.0:
                failures.append(
                    f"{name}: {score}% - not in accepted.json, expected 100% "
                    f"({row.get('diff_bytes', '?')} B)"
                )
            continue

        min_score = rule.get("min_score")
        if min_score is not None and score < float(min_score):
            failures.append(
                f"{name}: {score}% < accepted {min_score}% "
                f"({row.get('diff_bytes', '?')} B)"
            )

    if compared == 0 and not pending:
        failures.append("no targets to compare")

    return {
        "compared": compared,
        "exact": exact,
        "pending": pending,
        "rich_diff": rich_diff,
        "failures": failures,
    }


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--csv", type=Path, required=True)
    parser.add_argument("--accepted", type=Path, required=True)
    parser.add_argument(
        "--expect",
        type=int,
        default=None,
        help="expected number of targets in the report (partial report guard)",
    )
    args = parser.parse_args()

    result = check(load_rows(args.csv), load_accepted(args.accepted), args.expect)
    failures = result["failures"]

    if result["pending"]:
        print("PENDING (not built, accepted): " + ", ".join(result["pending"]))
    if result["rich_diff"]:
        print(
            "NOTE (rich header differs, not in score): "
            + ", ".join(result["rich_diff"])
        )
    if not failures:
        print(
            f"OK: {result['compared']} targets checked, "
            f"{result['exact']} exact, rest within accepted.json"
        )
        return 0
    print("FAIL:")
    for failure in failures:
        print(f"  {failure}")
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
