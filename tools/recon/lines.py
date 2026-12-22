"""Compare Assert line numbers between reference and our build (file from .rdata)."""

import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import sd1_paths  # noqa: E402

mod = sys.argv[1]
ref = sd1_paths.reference_image(mod).read_bytes()
our_path = sd1_paths.accepted_image(mod)
if not our_path.exists():
    our_path = sd1_paths.analysis_image(mod)
our = our_path.read_bytes()


def img(v):
    return 0x10000000 <= v < 0x10100000


def name_of(data, ptr):
    off = ptr - 0x10000000
    end = data.find(b"\0", off, off + 200)
    if end < 0:
        return None
    try:
        return data[off:end].decode("utf-8")
    except Exception:
        return None


def collect(data):
    out = []
    i = 0x1000
    while i < len(data) - 24:
        if data[i] == 0x68:
            expr = int.from_bytes(data[i + 1:i + 5], "little")
            if img(expr):
                j = i + 5
                if data[j] == 0x6A:
                    line = data[j + 1]
                    j += 2
                elif data[j] == 0x68:
                    line = int.from_bytes(data[j + 1:j + 5], "little")
                    j += 5
                else:
                    i += 1
                    continue
                if data[j] == 0x68:
                    fptr = int.from_bytes(data[j + 1:j + 5], "little")
                    if img(fptr) and line < 0x20000:
                        nm = name_of(data, fptr)
                        ex = name_of(data, expr)
                        if nm:
                            out.append((nm, ex, line))
                        i = j + 5
                        continue
        i += 1
    return out


a, b = collect(ref), collect(our)
ga, gb = defaultdict(list), defaultdict(list)
for nm, ex, line in a:
    ga[nm].append(line)
for nm, ex, line in b:
    gb[nm].append(line)
for nm in sorted(set(ga) | set(gb)):
    la, lb = sorted(ga.get(nm, [])), sorted(gb.get(nm, []))
    if la != lb:
        print(f"{nm}:")
        print(f"   ref {la}")
        print(f"   our {lb}")
