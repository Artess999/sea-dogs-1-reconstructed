import struct, sys
from pathlib import Path

path = sys.argv[1]
d = Path(path).read_bytes()
mach, nsec, ts, psym, nsym, optsz, chars = struct.unpack_from('<HHIIIHH', d, 0)
strtab_off = psym + nsym * 18
if strtab_off < len(d):
    strsz = struct.unpack_from('<I', d, strtab_off)[0]
    strtab = d[strtab_off:strtab_off + strsz]
else:
    strtab = b''

def sname(o):
    e = strtab.index(b'\x00', o)
    return strtab[o:e].decode('latin1')

secs = [None]
off = 20 + optsz
for i in range(nsec):
    b = d[off + i * 40:off + (i + 1) * 40]
    raw = b[:8]
    if raw[:4] == b'\x00\x00\x00\x00':
        nm = sname(struct.unpack_from('<I', raw, 4)[0])
    else:
        nm = raw.rstrip(b'\x00').decode('latin1')
    vsize, va, rawsize, rawptr, relptr, reln, lnptr, lnn, nrel = struct.unpack_from('<IIIIIIHHI', b, 8)
    secs.append([nm, vsize, rawsize, rawptr, relptr, reln])

i = 0
recs = []
while i < nsym:
    b = d[psym + i * 18:psym + (i + 1) * 18]
    raw = b[:8]
    if raw[:4] == b'\x00\x00\x00\x00':
        nm = sname(struct.unpack_from('<I', raw, 4)[0])
    else:
        nm = raw.rstrip(b'\x00').decode('latin1')
    val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', b, 8)
    if sec > 0 and val == 0 and sec < len(secs):
        recs.append((sec, nm, cls))
    i += 1 + naux

recs.sort()
for s, nm, cls in recs:
    print('%4d %-60s %s' % (s, nm, secs[s][0]))

print('--- text sections in order ---')
for s in range(1, len(secs)):
    if secs[s][0].startswith('.text'):
        print('%4d %-12s size=%d' % (s, secs[s][0], secs[s][2]))
