import re, sys
from pathlib import Path

mapf, objname = sys.argv[1], sys.argv[2]
rows = []
for l in Path(mapf).read_bytes().decode('cp1251', 'replace').splitlines():
    m = re.match(r'^\s+0001:([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})\s+(.*)$', l)
    if not m:
        continue
    off = int(m.group(1), 16)
    va = int(m.group(3), 16)
    rest = m.group(4).strip()
    obj = rest.split()[-1]
    if obj == objname:
        rows.append((va, m.group(2), rest))
rows.sort()
for va, n, rest in rows:
    print('%08x %-60s %s' % (va - 0x10000000, n[:60], rest))
print('count', len(rows))
