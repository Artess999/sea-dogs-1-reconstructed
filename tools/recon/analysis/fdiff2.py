"""Like fdiff but normalizes relative branch immediates too.

usage: fdiff2.py Module
"""
import re
import sys
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

from peutil import text_image

mod = sys.argv[1]
root = Path("k3_source")
mp = list((root / mod).rglob("*.map"))[0]
rows = []
for l in mp.read_bytes().decode("cp1251", "replace").splitlines():
    m = re.match(r"\s+0001:([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})\s+(.*)$", l)
    if m:
        rows.append((int(m.group(1), 16), m.group(2)))
rows.sort()
uniq, seen = [], set()
for a, n in rows:
    if a in seen:
        continue
    seen.add(a)
    uniq.append((a, n))

our, OUR_BASE = text_image(root / "ENGINE/modules" / f"{mod}.dll")
ref, REF_BASE = text_image(Path("ref/Modules") / f"{mod}.dll")
md = Cs(CS_ARCH_X86, CS_MODE_32)
md.detail = True

LO, HI = 0x1000, 0x11000000


def addrlike(v):
    return LO <= v < HI


def norm(buf, base):
    out = bytearray(buf)
    for ins in md.disasm(buf, base):
        zero = False
        for op in ins.operands:
            if op.type == X86_OP_IMM and addrlike(op.imm):
                zero = True
            elif op.type == X86_OP_MEM and addrlike(op.mem.disp):
                zero = True
        if zero:
            n = len(ins.bytes)
            s = ins.address - base
            if (ins.mnemonic == "call" or ins.mnemonic == "jmp" or ins.mnemonic.startswith("j")) and n <= 2:
                out[s + n - 1:s + n] = b"\xfe"
            else:
                out[s + n - 4:s + n] = b"\0\0\0\0"
    return bytes(out)


nref = norm(ref, REF_BASE)
items = []
for i, (a, n) in enumerate(uniq):
    off = a - OUR_BASE
    nxt = uniq[i + 1][0] if i + 1 < len(uniq) else a + 0x100
    size = nxt - a
    if size < 8 or off < 0 or off + size > len(our):
        continue
    raw = our[off:off + size]
    last = 0
    for ins in md.disasm(raw, a):
        if ins.mnemonic == "ret":
            last = ins.address - a + len(ins.bytes)
    if last < 8:
        continue
    body = norm(raw[:last], a)
    h = nref.find(body)
    hits = []
    while h >= 0 and len(hits) < 3:
        hits.append(h + REF_BASE)
        h = nref.find(body, h + 1)
    if not hits:
        items.append((size, a, n))
    elif len(hits) > 1:
        items.append((-size, a, "AMB " + n))

items.sort(reverse=True)
total = 0
for size, a, n in items:
    if size > 0:
        total += size
    print(f"{a:06x} size={abs(size):5x} {'' if size > 0 else 'AMB'} {n[:70]}")
print(f"# unknown {len(items)} bytes~{total}")
