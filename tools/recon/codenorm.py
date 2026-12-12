"""Code score for the four 2019 targets (B6).

``code_score`` is the normalized byte match over ``.text``, ``.rdata`` and
``.data`` (plan.md, Appendix A).  The tool also reports an address-agnostic
instruction parity (capstone linear sweep, the same instruction shape as
``analysis/drift.py``), so a layout/codegen difference can be told apart from
missing code.

Usage:
    python tools/recon/codenorm.py --module ENGINE
    python tools/recon/codenorm.py --module XINTERFACE --json
    python tools/recon/codenorm.py --all
"""

from __future__ import annotations

import argparse
import collections
import json
import re
import sys
from pathlib import Path

_HERE = Path(__file__).resolve().parent
if str(_HERE) not in sys.path:
    sys.path.insert(0, str(_HERE))

import compare  # noqa: E402

try:
    from capstone import CS_ARCH_X86, CS_MODE_32, Cs
except ImportError:  # pragma: no cover - capstone is in the repo environment
    Cs = None

CODE_SECTIONS = (".text", ".rdata", ".data")
_HEX = re.compile(r"\b0x[0-9a-f]{2,10}\b")


def _section_match(ref_img, our_img, rules) -> dict[str, dict[str, float]]:
    ref_norm = compare.normalize(ref_img, rules)
    our_norm = compare.normalize(our_img, rules)
    ref_by_name = {s.name: s for s in ref_img.sections}
    our_by_name = {s.name: s for s in our_img.sections}
    out: dict[str, dict[str, float]] = {}
    for name in CODE_SECTIONS:
        a = compare._section_bytes(bytes(ref_norm), ref_by_name[name]) if name in ref_by_name else b""
        b = compare._section_bytes(bytes(our_norm), our_by_name[name]) if name in our_by_name else b""
        size = max(len(a), len(b))
        if not size:
            out[name] = {"size": 0, "matched": 0, "pct": 100.0}
            continue
        matched, _ = compare._section_compare(a, b)
        out[name] = {"size": size, "matched": matched, "pct": 100.0 * matched / size}
    return out


def _norm_instruction(mnemonic: str, operands: str) -> str:
    """Drift-style shape: every hex operand becomes ``A`` (addresses and constants)."""
    return mnemonic + " " + _HEX.sub("A", operands)


def _disassemble_text(img, section) -> collections.Counter:
    """Linear sweep of one section; on an undecodable byte advance by one."""
    out: collections.Counter = collections.Counter()
    if Cs is None:
        return out

    md = Cs(CS_ARCH_X86, CS_MODE_32)
    raw = img.pe.get_data(section.va, section.vsize)
    base = img.image_base + section.va
    offset = 0
    while offset < len(raw):
        for ins in md.disasm(raw[offset:offset + 16], base + offset):
            if ins.mnemonic not in ("int3", "db"):
                out[_norm_instruction(ins.mnemonic, ins.op_str)] += 1
            offset += len(ins.bytes)
            break
        else:
            offset += 1
    return out


def instruction_parity(ref_img, our_img) -> dict[str, int]:
    ref_text = next(s for s in ref_img.sections if s.name == ".text")
    our_text = next(s for s in our_img.sections if s.name == ".text")
    ref_count = _disassemble_text(ref_img, ref_text)
    our_count = _disassemble_text(our_img, our_text)
    only_ref = sum((ref_count - our_count).values())
    only_our = sum((our_count - ref_count).values())
    overlap = sum(min(ref_count[k], our_count[k]) for k in ref_count)
    union = sum(max(ref_count.get(k, 0), our_count.get(k, 0)) for k in set(ref_count) | set(our_count))
    return {
        "ref": sum(ref_count.values()),
        "our": sum(our_count.values()),
        "only_ref": only_ref,
        "only_our": only_our,
        "union": union,
        "pct": (100.0 * overlap / union) if union else 100.0,
    }


def module_report(ref_path: Path, our_path: Path, rules, module: str) -> dict:
    ref_img = compare.load_image(ref_path)
    our_img = compare.load_image(our_path)
    sections = _section_match(ref_img, our_img, rules)
    matched = sum(v["matched"] for v in sections.values())
    size = sum(v["size"] for v in sections.values())
    insn = instruction_parity(ref_img, our_img)
    return {
        "name": module,
        "code_score": (100.0 * matched / size) if size else 100.0,
        "sections": sections,
        "instructions": insn,
        "ref_size": len(ref_img.data),
        "our_size": len(our_img.data),
    }


def _fmt(report: dict) -> str:
    sec = report["sections"]
    insn = report["instructions"]
    return (
        f"{report['name']:16} code_score={report['code_score']:7.3f}  "
        f"text={sec['.text']['pct']:6.2f} rdata={sec['.rdata']['pct']:6.2f} "
        f"data={sec['.data']['pct']:6.2f}  "
        f"insn={insn.get('pct', 0):6.2f} "
        f"({insn['ref']}/{insn['our']}, only {insn['only_ref']}/{insn['only_our']})"
    )


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--ref", type=Path, default=Path("ref"))
    parser.add_argument("--ours", type=Path, default=Path(r"d:\work\k3\drive_v2"))
    parser.add_argument("--rules", type=Path, default=_HERE / "rules.json")
    parser.add_argument("--module", action="append", default=[])
    parser.add_argument("--all", action="store_true", help="the four 2019 targets")
    parser.add_argument("--json", action="store_true")
    parser.add_argument(
        "--min-insn-pct",
        type=float,
        default=None,
        help="fail (exit 2) when instruction parity is below this percentage",
    )
    args = parser.parse_args(argv)

    modules = args.module or (["ENGINE", "LOCATION", "XINTERFACE", "SOUNDSERVICE"] if args.all else [])
    if not modules:
        parser.error("one of --module or --all is required")
    rules = compare.Rules.load(args.rules)
    reports = []
    for name in modules:
        targets = compare._targets(args.ref, args.ours, name)
        target = next((t for t in targets if t[1] is not None and t[2] is not None), None)
        if target is None:
            print(f"{name}: no ref/our pair", file=sys.stderr)
            continue
        reports.append(module_report(target[1], target[2], rules, name))
    failed = False
    for report in reports:
        if args.min_insn_pct is not None:
            report["parity_ok"] = report["instructions"]["pct"] >= args.min_insn_pct
            failed = failed or not report["parity_ok"]
    if args.json:
        print(json.dumps(reports, indent=1))
    else:
        for report in reports:
            suffix = ""
            if args.min_insn_pct is not None:
                suffix = "  %s (>= %.2f)" % (
                    "PASS" if report["parity_ok"] else "FAIL",
                    args.min_insn_pct,
                )
            print(_fmt(report) + suffix)
    return 2 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
