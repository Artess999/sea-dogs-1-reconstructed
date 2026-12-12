"""Aligned instruction diff between a ref function and our same function.

usage: adiff.py Module ref_start_hex our_start_hex [count]
Addresses normalized; stack/constant immediates preserved.
"""
import re
import sys
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

from peutil import text_image

mod, rstart, ostart = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
count = int(sys.argv[4]) if len(sys.argv) > 4 else 300
md = Cs(CS_ARCH_X86, CS_MODE_32)
ref = Path("ref/Modules") / f"{mod}.dll"
our = Path("k3_source/ENGINE/modules") / f"{mod}.dll"
rd, rd_base = text_image(ref)
od, od_base = text_image(our)


def dis(d, base, start, n):
    out = []
    off = start - base
    for i in md.disasm(d[off:off + n], start):
        s = i.mnemonic + " " + i.op_str
        s = re.sub(r"0x1[0-9a-f]{5}", "ADDR", s)
        out.append((i.address, i.mnemonic + " " + i.op_str, s))
    return out


A = dis(rd, rd_base, rstart, 0x600)[:count]
B = dis(od, od_base, ostart, 0x600)[:count]


def show(tag, ins):
    print("   %s %-50s" % (tag, ins[1][:50]))


i = j = 0
while i < len(A) and j < len(B):
    if A[i][2] == B[j][2]:
        i += 1
        j += 1
        continue
    # find next sync within a small window
    best = None
    for di in range(0, 6):
        for dj in range(0, 6):
            if di == dj == 0:
                continue
            ni, nj = i + di, j + dj
            if ni < len(A) and nj < len(B) and A[ni][2] == B[nj][2]:
                score = di + dj
                if best is None or score < best[0]:
                    best = (score, di, dj)
    if best is None:
        print("=== unsynced at %d/%d" % (i, j))
        for k in range(i, min(i + 6, len(A))):
            show("R", A[k])
        for k in range(j, min(j + 6, len(B))):
            show("O", B[k])
        break
    _, di, dj = best
    print("=== ref[%d]+%d ours[%d]+%d" % (i, di, j, dj))
    for k in range(i, i + di):
        show("R", A[k])
    for k in range(j, j + dj):
        show("O", B[k])
    i += di
    j += dj
print("# ref %d instrs, ours %d instrs shown" % (len(A), len(B)))
