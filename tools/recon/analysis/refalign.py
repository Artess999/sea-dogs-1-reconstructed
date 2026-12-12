"""Align one of our functions to the ref function that contains it.

usage: refalign.py Module our_start_hex our_size_hex

Builds 8-instruction windows from our function, normalizes address-like
immediates, and reports the ref offsets where those windows occur.  The
ref function start is derived from the most common (our_offset - ref_offset)
delta across non-unique-in-ref windows.
"""
import re
import sys
from collections import Counter
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

from peutil import text_image

mod = sys.argv[1]
ostart = int(sys.argv[2], 16)
osize = int(sys.argv[3], 16)
root = Path("k3_source")
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

our, OBASE = text_image(root / "ENGINE/modules" / f"{mod}.dll")
ref, RBASE = text_image(Path("ref/Modules") / f"{mod}.dll")

LO, HI = 0x1000, 0x11000000


def addrlike(v):
    return LO <= v < HI


def norm_text(ins):
    s = ins.mnemonic + " " + ins.op_str
    return re.sub(r"\b0x[0-9a-f]{2,10}\b", "A", s)


def insns(buf, base, start, size):
    off = start - base
    out = []
    for ins in md.disasm(buf[off:off + size], start):
        out.append((ins.address, norm_text(ins)))
    return out


O = insns(our, OBASE, ostart, osize)
R = insns(ref, RBASE, RBASE, len(ref))
ridx = {}
N = 8
for k in range(len(R) - N + 1):
    ridx.setdefault("|".join(t for _, t in R[k:k + N]), []).append(R[k][0])

deltas = Counter()
for k in range(len(O) - N + 1):
    key = "|".join(t for _, t in O[k:k + N])
    hits = ridx.get(key)
    if hits and len(hits) == 1:
        deltas[O[k][0] - hits[0]] += 1

if not deltas:
    print("no anchored windows")
    raise SystemExit(1)
for delta, cnt in deltas.most_common(5):
    print("delta %+x count %d -> ref %08x" % (delta, cnt, ostart - delta))
