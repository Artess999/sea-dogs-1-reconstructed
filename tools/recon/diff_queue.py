"""Rank a module's DIFF rows by how close the two bodies are.

The metric is the one the DIFF queue has used since 2026-11-14:
``funcover.pairing.block_lcs_bytes(ref_body, our_body) / len(ref_body)``, where
the bodies are the exact bytes the gate compares (read from each PE image, no
dump needed). Rows are sorted by closeness descending, then by ``ref_size``
descending, then by CSV order.

    python tools/recon/diff_queue.py --module battle_interface --top 20
    python tools/recon/diff_queue.py --module battle_interface \
        --markdown docs/battle_interface-diff-queue.md

Only rows with both addresses and both bodies are ranked; an ``unpaired`` row
has no closeness and is reported separately.
"""

from __future__ import annotations

import argparse
import csv
import sys
from dataclasses import dataclass
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from funcmatch import cli, disasm, inventory  # noqa: E402
from funcover.pairing import block_lcs_bytes  # noqa: E402


@dataclass(frozen=True)
class Entry:
    """One rankable DIFF row and its measured closeness."""

    ref: int
    our: int
    ref_size: int
    our_size: int
    closeness: float
    first_index: int | None
    first_ref: str
    first_our: str
    note: str
    derived: str
    order: int


def closeness(ref_body: bytes, our_body: bytes) -> float:
    """Matched share of the reference body at the block-LCS granularity."""
    if not ref_body:
        return 0.0
    return block_lcs_bytes(ref_body, our_body) / len(ref_body)


def rank(entries: list[Entry]) -> list[Entry]:
    """Closeness descending, then size descending, then CSV order."""
    return sorted(entries, key=lambda e: (-e.closeness, -e.ref_size, e.order))


def _first_divergence(ref_body: bytes, our_body: bytes, ref_addr: int, our_addr: int):
    try:
        ref_insns = disasm.decode_body(ref_body, ref_addr)
        our_insns = disasm.decode_body(our_body, our_addr)
    except disasm.DecodeError:
        return None, "", ""
    pairs = disasm.pair_instructions(ref_insns, our_insns)
    mismatch = pairs.first_mismatch
    index = mismatch[0] if mismatch is not None else None
    if index is None:
        for position, (left, right) in enumerate(pairs.pairs):
            if left.bytes != right.bytes:
                index = position
                break
    if index is None:
        return None, "", ""

    def text(insn: disasm.Insn | None) -> str:
        return "<end>" if insn is None else f"{insn.mnemonic} {insn.op_str}".strip()

    ref_text = text(ref_insns[index] if index < len(ref_insns) else None)
    our_text = text(our_insns[index] if index < len(our_insns) else None)
    return index, ref_text, our_text


def collect(module: str, out_dir: Path) -> tuple[list[Entry], list[dict], int]:
    target = next(
        (t for t in cli.all_targets() if t.name.casefold() == module.casefold()), None
    )
    if target is None:
        raise SystemExit(f"unknown module: {module}")
    inv = inventory.load_inventory(target)
    rows = list(
        csv.DictReader(open(out_dir / f"{module}.csv", encoding="utf-8"))
    )
    entries: list[Entry] = []
    unpaired: list[dict] = []
    for order, row in enumerate(rows):
        if row["status"] != "DIFF":
            continue
        if not row["our_addr"]:
            unpaired.append(row)
            continue
        ref = int(row["ref_addr"], 16)
        our = int(row["our_addr"], 16)
        ref_body = inv.ref_body.get(ref)
        our_body = inv.our_body.get(our)
        if ref_body is None or our_body is None:
            unpaired.append(row)
            continue
        index, first_ref, first_our = _first_divergence(ref_body, our_body, ref, our)
        entries.append(
            Entry(
                ref=ref,
                our=our,
                ref_size=int(row["ref_size"]),
                our_size=int(row["our_size"]),
                closeness=closeness(ref_body, our_body),
                first_index=index,
                first_ref=first_ref,
                first_our=first_our,
                note=row.get("note") or "",
                derived=row.get("derived") or "",
                order=order,
            )
        )
    return entries, unpaired, len(rows)


def _row_markdown(number: int, e: Entry) -> str:
    first = (
        f"i{e.first_index} `{e.first_ref}` -> `{e.first_our}`"
        if e.first_index is not None
        else "decode unavailable"
    )
    first = first.replace("|", "\\|")
    note = (e.note or "-").replace("|", "\\|")
    return (
        f"| {number} | 0x{e.ref:08X} | {e.ref_size} | 0x{e.our:08X} | "
        f"{e.our_size} | {e.closeness * 100:.2f}% | {first} | "
        f"{e.derived or '-'} | {note} |"
    )


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--module", required=True)
    parser.add_argument("--functions", type=Path, default=Path("reports/functions"))
    parser.add_argument("--top", type=int, default=20)
    parser.add_argument("--markdown", type=Path, default=None)
    args = parser.parse_args(argv)

    entries, unpaired, total = collect(args.module, args.functions)
    ranked = rank(entries)
    print(
        f"{args.module}: {total} rows, {len(entries)} DIFF with both bodies, "
        f"{len(unpaired)} unranked"
    )
    header = (
        "| # | ref | size | our | size | closeness | first divergence | "
        "derived | gate note |\n"
        "|---|-----|------|-----|------|-----------|------------------|"
        "---------|-----------|\n"
    )
    body = "\n".join(
        _row_markdown(number, entry)
        for number, entry in enumerate(ranked[: args.top], start=1)
    )
    table = header + body + "\n"
    print(table)
    if args.markdown is not None:
        args.markdown.write_text(table, encoding="utf-8")
        print(f"written: {args.markdown}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
