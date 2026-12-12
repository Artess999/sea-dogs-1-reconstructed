"""Сверяет строки путей собранной DLL с эталоном из ref_pdb_paths.json."""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from strings_util import classify


def load_ref(path: Path) -> dict:
    return json.loads(path.read_text(encoding="utf-8"))["modules"]


def diff_sets(want: list[str], got: list[str]) -> tuple[list[str], list[str]]:
    want_set, got_set = set(want), set(got)
    return sorted(want_set - got_set), sorted(got_set - want_set)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--dll", type=Path, required=True)
    parser.add_argument("--module", default=None)
    parser.add_argument("--ref-json", type=Path, default=Path("tools/recon/ref_pdb_paths.json"))
    parser.add_argument("--max", type=int, default=12)
    parser.add_argument("--ignore-case", action="store_true", help="диагностика: сравнивать без учёта регистра")
    args = parser.parse_args()
    norm = str.lower if args.ignore_case else (lambda s: s)

    module = args.module or args.dll.stem
    modules = load_ref(args.ref_json)
    if module not in modules:
        print(f"unknown module: {module}")
        return 2

    ref = modules[module]
    ours = classify(args.dll.read_bytes())
    ref_sources = [norm(s) for s in ref["sources"]]
    our_sources = [norm(s) for s in ours.sources]

    missing, extra = diff_sets(ref_sources, our_sources)
    pdb_missing, pdb_extra = diff_sets([norm(p) for p in ref["pdb"]], [norm(p) for p in ours.pdb])

    print(f"{module}: ref_style={ref['style']} pdb={len(ref['pdb'])} sources={len(ref['sources'])}")
    print(f"  sources: missing={len(missing)} extra={len(extra)}")
    for item in missing[: args.max]:
        print(f"    - {item}")
    for item in extra[: args.max]:
        print(f"    + {item}")
    print(f"  pdb: missing={len(pdb_missing)} extra={len(pdb_extra)}")
    for item in pdb_missing[: args.max]:
        print(f"    - {item}")
    for item in pdb_extra[: args.max]:
        print(f"    + {item}")

    return 0 if not (missing or extra or pdb_missing or pdb_extra) else 1


if __name__ == "__main__":
    raise SystemExit(main())
