import re, sys, difflib
from pathlib import Path
from collections import defaultdict

mapfile, refp, ourp = sys.argv[1], sys.argv[2], sys.argv[3]
lim = int(sys.argv[4], 16)

def parse(path):
    out = []
    for l in Path(path).read_text(encoding="utf-8", errors="replace").splitlines():
        m = re.match(r"^([0-9a-f]{6}) +(\S+)\s*(.*)$", l.strip())
        if not m: continue
        a = int(m.group(1), 16)
        if a >= lim: continue
        out.append((a, m.group(2), m.group(3).strip()))
    return out

ref = parse(refp); our = parse(ourp)
def norm(mn, op):
    if mn in ("int3", "db"): return None
    return mn + " " + re.sub(r"\b0x[0-9a-f]{2,10}\b", "A", op)
R = [norm(mn, op) for _, mn, op in ref]
O = [norm(mn, op) for _, mn, op in our]
N = 8
ridx = defaultdict(list)
for k in range(len(R) - N + 1):
    w = R[k:k+N]
    if None in w: continue
    ridx["|".join(w)].append(k)
uniq = {w: v[0] for w, v in ridx.items() if len(v) == 1}

rows = []
for l in Path(mapfile).read_bytes().decode("cp1251", "replace").splitlines():
    m = re.match(r"^\s+0001:([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})\s+(.*)$", l)
    if m:
        rows.append((int(m.group(3), 16) - 0x10000000, m.group(2), m.group(4).strip().split()[-1]))
rows.sort()
nxt = {}
for i, (a, n, o) in enumerate(rows):
    nxt[a] = rows[i + 1][0] if i + 1 < len(rows) else lim

oh = {a: k for k, (a, mn, op) in enumerate(our)}
res = []
for a, name, obj in rows:
    if a not in oh: continue
    k = oh[a]
    end = nxt[a]
    seq = [x for x in O[k:] if our[k + O[k:].index(x)][0] < end] if False else None
    # simpler: slice by address
    idxs = [i for i in range(k, len(our)) if our[i][0] < end]
    if len(idxs) < 4: continue
    seq = [O[i] for i in idxs]
    if None in seq: continue
    cand = uniq.get("|".join(seq[:N]))
    if cand is None: continue
    rseq = []
    for t in range(len(seq)):
        if cand + t >= len(R): break
        rseq.append(R[cand + t])
    sm = difflib.SequenceMatcher(None, rseq, seq, autojunk=False)
    diff = [op for op in sm.get_opcodes() if op[0] != "equal"]
    if diff:
        res.append((len(diff), a, name, obj, ref[cand][0], ref, our, cand, idxs, sm))
print("funcs matched with diffs:", len(res))
res.sort(key=lambda x: x[0])
for nd, a, name, obj, raddr, ref_, our_, cand, idxs, sm in res:
    print("=== our %06x ref %06x %-46s %s  hunks=%d" % (a, raddr, name[:46], obj, nd))
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal": continue
        print("   %s ref %s our %s" % (tag,
            " ".join("%06x:%s" % (ref_[cand+t][0], ref_[cand+t][2]) for t in range(i1, i2))[:150],
            " ".join("%06x:%s" % (our_[idxs[t]][0], our_[idxs[t]][2]) for t in range(j1, j2))[:150]))
