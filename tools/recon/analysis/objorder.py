import re, sys
from pathlib import Path
from collections import defaultdict, OrderedDict

mapfile, refp, ourp = sys.argv[1], sys.argv[2], sys.argv[3]
lim = int(sys.argv[4], 16)

def parse(path):
    out = []
    for l in Path(path).read_text(encoding="utf-8", errors="replace").splitlines():
        m = re.match(r"^([0-9a-f]{6}) +(\S+)\s*(.*)$", l.strip())
        if not m: continue
        a = int(m.group(1), 16)
        if a >= lim: continue
        mn, op = m.group(2), m.group(3).strip()
        if mn in ("int3", "db"): continue
        out.append((a, mn, op))
    return out

ref = parse(refp); our = parse(ourp)
def norm(mn, op):
    return mn + " " + re.sub(r"\b0x[0-9a-f]{2,10}\b", "A", op)
R = [norm(mn, op) for _, mn, op in ref]
O = [norm(mn, op) for _, mn, op in our]
N = 8
ridx = defaultdict(list)
for k in range(len(R) - N + 1):
    ridx["|".join(R[k:k+N])].append(k)
uniq = {w: v[0] for w, v in ridx.items() if len(v) == 1}

rows = []
for l in Path(mapfile).read_bytes().decode("cp1251", "replace").splitlines():
    m = re.match(r"^\s+0001:([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})\s+(.*)$", l)
    if m:
        rows.append((int(m.group(3), 16) - 0x10000000, m.group(2), m.group(4).strip().split()[-1]))
rows.sort()
addr_count = defaultdict(int)
for a, n, o in rows: addr_count[a] += 1
ours_by_addr = {}
for a, mn, op in our: ours_by_addr[a] = (mn, op)

matched = []
for a, name, obj in rows:
    if addr_count[a] > 1: continue
    # gather instructions at this address in our asm
    k = None
    for i, (aa, mn, op) in enumerate(our):
        if aa == a: k = i; break
    if k is None: continue
    seq = [O[i] for i in range(k, min(k + N, len(O)))]
    if len(seq) < N: continue
    cand = uniq.get("|".join(seq))
    if cand is None: continue
    matched.append((ref[cand][0], a, name, obj))

matched.sort()
seq = []
for raddr, a, name, obj in matched:
    if not seq or seq[-1][0] != obj:
        seq.append((obj, raddr, a, name))
print("object transitions in ref order:")
prev = None
for obj, raddr, a, name in seq:
    print("  ref %06x our %06x  %-22s %s" % (raddr, a, obj, name[:40]))
