"""Rank our functions by the number of genuinely differing instructions
against their ref counterpart.

Only self-relative branch/call targets and absolute (image-based) data
addresses are normalized, so real constant differences stay visible.

usage: fdiff4.py Module [limit]
"""
import re
import sys
from collections import defaultdict
from difflib import SequenceMatcher
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

from peutil import text_image

mod = sys.argv[1]
limit = int(sys.argv[2]) if len(sys.argv) > 2 else 25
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


def norm(mnemonic, op):
    if mnemonic.startswith("j") or mnemonic in ("call", "loop"):
        op = re.sub(r"0x[0-9a-f]+", "ADDR", op)
    op = re.sub(r"0x10[0-9a-f]{6}", "ADDR", op)
    return mnemonic + " " + op


def seq(buf, base, start, size):
    out = []
    for i in md.disasm(buf[start - base:start - base + size], start):
        if i.mnemonic in ("int3", "db"):
            break
        out.append(norm(i.mnemonic, i.op_str))
    return out


R = []
for i in md.disasm(ref, RB):
    R.append(norm(i.mnemonic, i.op_str))
N = 6
idx = defaultdict(list)
for k in range(len(R) - N + 1):
    idx["|".join(R[k:k + N])].append(k)

res = []
for k, (a, n) in enumerate(uniq):
    nxt = uniq[k + 1][0] if k + 1 < len(uniq) else a + 0x80
    size = min(nxt - a, 0x2000)
    if size < 8 or a - OB + size > len(our):
        continue
    O = seq(our, OB, a, size)
    if len(O) < N:
        continue
    best = None
    for w in range(0, min(len(O) - N, 24) + 1):
        hits = idx.get("|".join(O[w:w + N]), [])
        if len(hits) != 1:
            continue
        h = hits[0]
        head = min(len(O) - w, 30)
        if head <= 0:
            continue
        eq = sum(1 for x, y in zip(R[h:h + head], O[w:w + head]) if x == y)
        score = eq / head
        if score >= 0.7 and (best is None or score > best[0]):
            best = (score, h, w)
    if best is None:
        continue
    _, h, w = best
    Rl = R[max(0, h - w):h - w + len(O) + 40]
    sm = SequenceMatcher(None, Rl, O, autojunk=False)
    diff = 0
    first = None
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        diff += max(i2 - i1, j2 - j1)
        if first is None and abs((j1 - i1)) <= 30:
            first = (tag, i1, i2, j1, j2)
    if diff and first:
        res.append((diff, len(O), a, n, h, Rl, O, first, w))
res.sort(reverse=True)
for diff, cnt, a, n, h, Rl, O, first, w in res[:limit]:
    tag, i1, i2, j1, j2 = first
    print("%06x diff=%4d/%4d ref=%06x %s" % (a - 0x1000, diff, cnt, h - w, n[:56]))
    if tag == "replace":
        print("    R %s" % " | ".join(Rl[i1:i2][:5]))
        print("    O %s" % " | ".join(O[j1:j2][:5]))
    elif tag == "delete":
        print("    R only %s" % " | ".join(Rl[i1:i2][:6]))
    else:
        print("    O only %s" % " | ".join(O[j1:j2][:6]))
print("# functions %d" % len(res))
