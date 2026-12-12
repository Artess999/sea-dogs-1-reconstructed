import re, sys, difflib
from pathlib import Path
refp, ourp = sys.argv[1], sys.argv[2]
lim = int(sys.argv[3], 16)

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
    def f(m):
        v = int(m.group(0), 16)
        return m.group(0) if v >= 0x10000000 else "A"
    return mn + " " + re.sub(r"\b0x[0-9a-f]{2,10}\b", f, op)
A = [norm(mn, op) for _, mn, op in ref]
B = [norm(mn, op) for _, mn, op in our]
sm = difflib.SequenceMatcher(None, ["-" if x is None else x for x in A], ["-" if x is None else x for x in B], autojunk=False)
cnt = 0
for tag, i1, i2, j1, j2 in sm.get_opcodes():
    if tag == "equal": continue
    sa, sb = A[i1:i2], B[j1:j2]
    if len(sa) == len(sb) and all(x is not None for x in sa):
        shown = 0
        for k in range(len(sa)):
            if sa[k] != sb[k]:
                if shown < 3:
                    print("ref %06x %-14s %-40s | our %06x %-14s %s" % (ref[i1+k][0], ref[i1+k][1], ref[i1+k][2], our[j1+k][0], our[j1+k][1], our[j1+k][2]))
                shown += 1; cnt += 1
        if shown > 3: print("   ... %d diffs in block" % shown)
        continue
    print("%s ref %s..%s (%d) our %s..%s (%d)" % (tag,
        "%06x"%ref[i1][0] if i1<len(ref) else "-", "%06x"%ref[i2-1][0] if i2>i1 else "-", i2-i1,
        "%06x"%our[j1][0] if j1<len(our) else "-", "%06x"%our[j2-1][0] if j2>j1 else "-", j2-j1))
print("value diffs", cnt)
