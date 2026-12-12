from pathlib import Path
import sys
from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

from peutil import text_image

mod, rstart, ostart, size = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16), int(sys.argv[4], 16)
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True
LO, HI = 0x1000, 0x11000000

ref, ref_base = text_image(Path("ref/Modules") / f"{mod}.dll")
our, our_base = text_image(Path("k3_source/ENGINE/modules") / f"{mod}.dll")
A = ref[rstart - ref_base:rstart - ref_base + size]
B = our[ostart - our_base:ostart - our_base + size]


def norm(buf, base):
    out = bytearray(buf)
    for ins in md.disasm(buf, base):
        zero = False
        for op in ins.operands:
            if op.type == X86_OP_IMM and LO <= op.imm < HI:
                zero = True
            elif op.type == X86_OP_MEM and LO <= op.mem.disp < HI:
                zero = True
        if zero:
            n = len(ins.bytes)
            s = ins.address - base
            if (ins.mnemonic in ("call", "jmp") or ins.mnemonic.startswith("j")) and n <= 2:
                out[s + n - 1:s + n] = b"\xfe"
            else:
                out[s + n - 4:s + n] = b"\0\0\0\0"
    return bytes(out)


na, nb = norm(A, rstart), norm(B, ostart)
d = next((i for i in range(min(len(na), len(nb))) if na[i] != nb[i]), None)
print("first norm diff at", d, "of", len(na), len(nb))
if d is not None:
    lo = max(0, d - 40)
    print("ref", na[lo:d + 24].hex(" "))
    print("our", nb[lo:d + 24].hex(" "))
