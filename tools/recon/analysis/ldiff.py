import re, sys, difflib
from pathlib import Path
refp, ourp, lo, hi = sys.argv[1], sys.argv[2], int(sys.argv[3],16), int(sys.argv[4],16)
def load(path):
    out = []
    for l in Path(path).read_text(encoding="utf-8", errors="replace").splitlines():
        m = re.match(r"^([0-9a-f]{6}) +(.*)$", l.strip())
        if m:
            a = int(m.group(1), 16)
            if lo <= a < hi: out.append((a, m.group(2).strip()))
    return out
a = load(refp); b = load(ourp)
def norm(t):
    return re.sub(r"\b0x[0-9a-f]{3,10}\b", "A", t)
sm = difflib.SequenceMatcher(None, [norm(x[1]) for x in a], [norm(x[1]) for x in b], autojunk=False)
for tag, i1, i2, j1, j2 in sm.get_opcodes():
    if tag == "equal": continue
    print("--- %s ref %s..%s our %s..%s" % (tag, "%06x"%a[i1][0] if i1<len(a) else "-", "%06x"%a[i2-1][0] if i2>i1 else "-", "%06x"%b[j1][0] if j1<len(b) else "-", "%06x"%b[j2-1][0] if j2>j1 else "-"))
    for x in a[i1:i2]: print("  -", "%06x %s" % x)
    for x in b[j1:j2]: print("  +", "%06x %s" % x)
