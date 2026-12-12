"""Instruction-level diff of two whole functions via difflib.

usage: pdiff.py Module ref_start_hex ref_size_hex our_start_hex our_size_hex
"""
import re
import sys
from difflib import SequenceMatcher
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

from peutil import text_image

mod = sys.argv[1]
rstart, rsize = int(sys.argv[2], 16), int(sys.argv[3], 16)
ostart, osize = int(sys.argv[4], 16), int(sys.argv[5], 16)
ref, RB = text_image(Path("ref/Modules") / f"{mod}.dll")
our, OB = text_image(Path("k3_source/ENGINE/modules") / f"{mod}.dll")
md = Cs(CS_ARCH_X86, CS_MODE_32)


def insns(buf, base, start, size):
    out = []
    for i in md.disasm(buf[start - base:start - base + size], start):
        s = i.mnemonic + " " + i.op_str
        s = re.sub(r"0x1[0-9a-f]{5,6}", "ADDR", s)
        out.append((i.address, s))
    return out


R = insns(ref, RB, rstart, rsize)
O = insns(our, OB, ostart, osize)
sm = SequenceMatcher(None, [s for _, s in R], [s for _, s in O], autojunk=False)
print("ref %d insns, ours %d insns" % (len(R), len(O)))
for tag, i1, i2, j1, j2 in sm.get_opcodes():
    if tag == "equal":
        continue
    print("=== %s ref[%d:%d]@%06x ours[%d:%d]@%06x" % (tag, i1, i2, R[i1][0] if i1 < len(R) else 0, j1, j2, O[j1][0] if j1 < len(O) else 0))
    for k in range(i1, min(i2, i1 + 14)):
        print("   R %s" % R[k][1])
    if i2 - i1 > 14:
        print("   R ... (%d more)" % (i2 - i1 - 14))
    for k in range(j1, min(j2, j1 + 14)):
        print("   O %s" % O[k][1])
    if j2 - j1 > 14:
        print("   O ... (%d more)" % (j2 - j1 - 14))
