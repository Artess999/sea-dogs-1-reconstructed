"""Disassemble the same window from the reference and our build side by side.

    python tools/recon/diff_asm.py --module TOUCH --start 0x10001000 --end 0x10001060
    python tools/recon/diff_asm.py --module TOUCH --start 0x10001000 --count 40
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

sys.path.insert(0, str(Path(__file__).resolve().parent))

import sd1_paths  # noqa: E402


def load(module: str, ref: bool) -> bytes:
    if ref:
        path = sd1_paths.reference_image(module)
    else:
        path = sd1_paths.accepted_image(module)
        if not path.exists():
            path = sd1_paths.analysis_image(module)
    return path.read_bytes()


def render(data: bytes, start: int, end: int) -> list[str]:
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    return [
        f"{i.address:08x}  {i.bytes.hex():<20} {i.mnemonic:<7} {i.op_str}"
        for i in md.disasm(data[start:end], start)
    ]


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--module", required=True)
    parser.add_argument("--start", type=lambda s: int(s, 0), required=True)
    parser.add_argument("--end", type=lambda s: int(s, 0))
    parser.add_argument("--count", type=int, default=60, help="instruction count without --end")
    args = parser.parse_args()

    if args.end is not None:
        left = render(load(args.module, True), args.start, args.end)
        right = render(load(args.module, False), args.start, args.end)
    else:
        left = render(load(args.module, True), args.start, args.start + 0x1000)[: args.count]
        right = render(load(args.module, False), args.start, args.start + 0x1000)[: args.count]

    width = max(len(x) for x in left) if left else 0
    for index in range(max(len(left), len(right))):
        a = left[index] if index < len(left) else ""
        b = right[index] if index < len(right) else ""
        mark = " " if a == b else "!"
        print(f"{mark} {a:<{width}} | {b}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
