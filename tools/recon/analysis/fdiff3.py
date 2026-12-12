"""List our functions whose whole normalized instruction sequence is not
present anywhere in the ref .text.

Unlike fdiff2 this compares instruction text with every address-like
immediate (including branch targets) normalized, so short/near jump
encoding differences do not produce false positives.

usage: fdiff3.py Module
"""
import re
import sys
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

from peutil import text_image

mod = sys.argv[1]
root = Path("k3_source")
mp = list((root / mod).rglob("*.map"))[0]
rows = []
for line in mp.read_bytes().decode("cp1251", "replace").splitlines():
    m = re.match(r"\s+0001:([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})\s+(.*)", line)
    if m:
        rows.append((int(m.group(1), 16) + 0x1000, m.group(2)))
rows.sort()
uniq, seen = [], set()
for a, n in rows:
    if a in seen:
        continue
    seen.add(a)
    uniq.append((a, n))

our, OB = text_image(root / "ENGINE/modules" / f"{mod}.dll")
ref, RB = text_image(Path("ref/Modules") / f"{mod}.dll")
md = Cs(CS_ARCH_X86, CS_MODE_32)


def norm(s):
    s = re.sub(r"0x[0-9a-f]{6,10}", "ADDR", s)
    return s


def seq(buf, base, start, size):
    out = []
    for i in md.disasm(buf[start - base:start - base + size], start):
        if i.mnemonic in ("int3", "db"):
            break
        out.append(norm(i.mnemonic + " " + i.op_str))
    return out


R = []
for i in md.disasm(ref, RB):
    R.append(norm(i.mnemonic + " " + i.op_str))
idx = {}
N = 6
for k in range(len(R) - N + 1):
    idx.setdefault("|".join(R[k:k + N]), []).append(k)

items = []
for k, (a, n) in enumerate(uniq):
    nxt = uniq[k + 1][0] if k + 1 < len(uniq) else a + 0x80
    size = min(nxt - a, 0x2000)
    if size < 8 or a - OB + size > len(our):
        continue
    O = seq(our, OB, a, size)
    if len(O) < N:
        continue
    key = "|".join(O[:N])
    hits = idx.get(key, [])
    ok = False
    for h in hits:
        if R[h:h + len(O)] == O:
            ok = True
            break
    if not ok:
        items.append((len(O), a, n))
items.sort(reverse=True)
total = 0
for cnt, a, n in items:
    total += cnt
    print("%06x insns=%4d %s" % (a - 0x1000, cnt, n[:70]))
print("# different functions %d, insns %d" % (len(items), total))
