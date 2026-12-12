"""Explain a low ``code_score`` by function-pair coverage.

``code_score`` (``tools/recon/codenorm.py``) is a positional byte match over
whole sections, so one size difference shifts every later byte.  This report
measures the other view: how much of ref ``.text`` is covered by the stable
function pairs from ``reports/layout/<module>.csv`` and how many bytes agree
inside those pairs.  It also counts ref functions that have no pair.

Usage:
    python tools/recon/analysis/text_pairs.py --module ENGINE
    python tools/recon/analysis/text_pairs.py --module ENGINE --json
"""

from __future__ import annotations

import argparse
import csv
import json
import sys
from collections import Counter
from pathlib import Path

_HERE = Path(__file__).resolve().parent
_RECON = _HERE.parent
if str(_RECON) not in sys.path:
    sys.path.insert(0, str(_RECON))

import compare  # noqa: E402


def _pairs(layout: Path, rbase: int, obase: int, rtext: bytes, otext: bytes):
    out = []
    with layout.open(encoding="utf-8") as handle:
        for row in csv.DictReader(handle):
            ref_addr = int(row["ref_addr"], 16)
            our_addr = int(row["our_addr"], 16)
            ref_size = int(row["ref_size"], 16)
            our_size = int(row["our_size"], 16)
            ro, oo = ref_addr - rbase, our_addr - obase
            if ref_size <= 0 or our_size <= 0:
                continue
            if not (0 <= ro < len(rtext) and 0 <= oo < len(otext)):
                continue
            out.append((ref_addr, our_addr, ref_size, our_size, ro, oo))
    return out


def report(module: str, ref_dir: Path, ours_dir: Path, layout: Path) -> dict:
    rules = compare.Rules.load(_RECON / "rules.json")
    ref_targets = compare._targets(ref_dir, ours_dir, module)
    target = next((t for t in ref_targets if t[1] is not None and t[2] is not None), None)
    if target is None:
        raise SystemExit(f"{module}: no ref/our pair")
    ref_img = compare.load_image(target[1])
    our_img = compare.load_image(target[2])
    rs = {s.name: s for s in ref_img.sections}
    os_ = {s.name: s for s in our_img.sections}
    ref_norm = bytes(compare.normalize(ref_img, rules))
    our_norm = bytes(compare.normalize(our_img, rules))
    rtext = compare._section_bytes(ref_norm, rs[".text"])
    otext = compare._section_bytes(our_norm, os_[".text"])
    rbase = ref_img.image_base + rs[".text"].va
    obase = our_img.image_base + os_[".text"].va

    pairs = _pairs(layout, rbase, obase, rtext, otext)
    matched = equal_size = 0
    for _, _, ref_size, our_size, ro, oo in pairs:
        n = min(ref_size, our_size, len(rtext) - ro, len(otext) - oo)
        matched += sum(1 for i in range(n) if rtext[ro + i] == otext[oo + i])
        equal_size += ref_size == our_size
    covered = sum(min(ref_size, len(rtext) - ro) for _, _, ref_size, _, ro, _ in pairs)

    ref_proc = json.loads((ref_dir / "rea" / "ida" / module / "procedures.json").read_text(encoding="utf-8"))
    paired_ref = {p[0] for p in pairs}
    unmatched = [(int(p["addr"], 16), int(p["size"])) for p in ref_proc]
    unmatched = [(a, s) for a, s in unmatched if a not in paired_ref]
    buckets = Counter()
    for _, size in unmatched:
        buckets["<16" if size < 16 else "16-63" if size < 64 else "64-255" if size < 256 else "256-1023" if size < 1024 else ">=1k"] += 1

    return {
        "module": module,
        "pairs": len(pairs),
        "equal_size_pairs": equal_size,
        "pair_coverage_pct": 100.0 * covered / len(rtext) if rtext else 0.0,
        "within_pair_match_pct": 100.0 * matched / covered if covered else 0.0,
        "ref_text": len(rtext),
        "our_text": len(otext),
        "unmatched_ref_functions": len(unmatched),
        "unmatched_ref_bytes": sum(size for _, size in unmatched),
        "unmatched_ref_buckets": dict(buckets),
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--module", default="ENGINE")
    parser.add_argument("--ref", type=Path, default=Path("ref"))
    parser.add_argument("--ours", type=Path, default=Path(r"d:\work\k3\drive_v2"))
    parser.add_argument("--layout", type=Path, default=None)
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args(argv)

    layout = args.layout or Path("reports/layout") / f"{args.module}.csv"
    data = report(args.module, args.ref, args.ours, layout)
    if args.json:
        print(json.dumps(data, indent=1))
    else:
        print(
            f"{data['module']}: {data['pairs']} pairs, {data['equal_size_pairs']} equal size; "
            f"coverage {data['pair_coverage_pct']:.2f}% of ref .text; "
            f"within-pair bytes {data['within_pair_match_pct']:.2f}%"
        )
        print(
            f"  ref .text {data['ref_text']} / our .text {data['our_text']}; "
            f"unmatched ref functions {data['unmatched_ref_functions']} "
            f"({data['unmatched_ref_bytes']} B, {data['unmatched_ref_buckets']})"
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
