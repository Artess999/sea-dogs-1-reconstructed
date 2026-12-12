"""Сводный отчёт по результатам compare.py."""

from __future__ import annotations

import argparse
import csv
from pathlib import Path


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--in", dest="src", type=Path, required=True)
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()

    with args.src.open(encoding="utf-8") as handle:
        rows = list(csv.DictReader(handle))
    if not rows:
        raise SystemExit(f"no rows in {args.src}")

    compared = [r for r in rows if r.get("verdict") not in ("missing", "extra")]
    pending = [r for r in rows if r.get("verdict") == "missing"]
    extra = [r for r in rows if r.get("verdict") == "extra"]
    compared.sort(key=lambda r: float(r["score"]))
    exact = [r for r in compared if r["verdict"] == "exact"]
    mean = sum(float(r["score"]) for r in compared) / len(compared) if compared else 0.0

    lines = [
        "# Состояние реконструкции",
        "",
        f"Целей в ref: {len(rows)}; сравнено: {len(compared)}; точно совпало: {len(exact)}; "
        f"средний score: {mean:.2f}%"
        + (f"; не собрано: {len(pending)}" if pending else "")
        + (f"; лишних: {len(extra)}" if extra else ""),
        "",
        "| Модуль | Score | .text | Diff, B | Заголовок | Rich | Размер (наш/ref) | PDB |",
        "|---|---:|---:|---:|---:|---|---|---|",
    ]
    for row in compared:
        header = row.get("header_diff") or "0"
        rich = row.get("rich") or "—"
        lines.append(
            f"| {row['module']} | {float(row['score']):.2f} | {float(row['text_pct']):.2f} | "
            f"{row['diff_bytes']} | {header} | {rich} | "
            f"{row['our_size']}/{row['ref_size']} | {'ok' if row['pdb_match'] == '1' else '—'} |"
        )
    if pending:
        lines += ["", "## Не собраны (есть в ref)", ""]
        lines += [f"- `{row['module']}`" for row in pending]
    if extra:
        lines += ["", "## Лишние (нет в ref)", ""]
        lines += [f"- `{row['module']}`" for row in extra]
    lines += [
        "",
        "`Score` — доля совпавших байт по секциям; PE-заголовок и Rich-заголовок в него не входят",
        "и приведены отдельными колонками. Пороги — `tools/recon/accepted.json`.",
    ]
    args.out.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"{args.out}: {len(rows)} targets, {len(compared)} compared, {len(exact)} exact")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
