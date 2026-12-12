import re, sys
from pathlib import Path
from collections import defaultdict, Counter
refp, ourp = sys.argv[1], sys.argv[2]
lim = int(sys.argv[3], 16) if len(sys.argv) > 3 else 1 << 30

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
print("insns ref", len(R), "our", len(O))
cr, co = Counter(R), Counter(O)
onlyr = cr - co; onlyo = co - cr
print("only in ref", sum(onlyr.values()), "only in our", sum(onlyo.values()))
for k, v in list(onlyr.items())[:15]: print("  -", v, k)
for k, v in list(onlyo.items())[:15]: print("  +", v, k)
N = 16
ridx = defaultdict(list)
for k in range(len(R) - N + 1):
    ridx["|".join(R[k:k+N])].append(k)
uniq = {w: v[0] for w, v in ridx.items() if len(v) == 1}
pairs = []
k = 0
while k < len(O) - N:
    r = uniq.get("|".join(O[k:k+N]))
    if r is not None:
        pairs.append((our[k][0], ref[r][0])); k += N // 2
    else:
        k += 1
print("confident pairs", len(pairs))
prev = None; run = []
for oa, ra in pairs:
    d = oa - ra
    if d != prev:
        if prev is not None and len(run) >= 4:
            print("drift %+5d our %06x..%06x (%d)" % (prev, run[0][0], run[-1][0], len(run)))
        run = []; prev = d
    run.append((oa, ra))
if len(run) >= 4:
    print("drift %+5d our %06x..%06x (%d)" % (prev, run[0][0], run[-1][0], len(run)))
