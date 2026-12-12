import sys
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

from peutil import text_image

path = Path(sys.argv[1])
out = Path(sys.argv[2])
md = Cs(CS_ARCH_X86, CS_MODE_32)
buf, base = text_image(path)
n = len(buf)
with out.open("w", encoding="utf-8") as f:
    pos = 0
    while pos < n:
        got = False
        for ins in md.disasm(buf[pos:], base + pos):
            got = True
            f.write("%06x %-8s %s\n" % (ins.address, ins.mnemonic, ins.op_str))
            pos = ins.address - base + len(ins.bytes)
            if pos >= n:
                break
        if not got:
            f.write("%06x %-8s %s\n" % (base + pos, "db", "0x%02x" % buf[pos]))
            pos += 1
print(out, n)
