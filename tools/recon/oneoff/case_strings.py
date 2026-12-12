"""Поиск строк путей, которые отличаются только регистром.

Сравниваем пары DLL из ref и наших сборок: если нормализованные по регистру
наборы строк совпадают, то расхождение — это регистр в __FILE__/PDB-пути.
"""

from __future__ import annotations

import argparse
import re
from collections import Counter
from pathlib import Path

PATH_RE = re.compile(rb"[ -~]{2,240}?\.(?:cpp|h|inl|rc)", re.IGNORECASE)


def paths(data: bytes) -> Counter[bytes]:
    found = (m.group(0) for m in PATH_RE.finditer(data))
    return Counter(item for item in found if b"\\" in item or b"/" in item)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--ref", type=Path, default=Path("ref/Modules"))
    parser.add_argument("--ours", type=Path, default=Path("k3_source/ENGINE/modules"))
    parser.add_argument("--module", default=None)
    args = parser.parse_args()

    total = 0
    for ref_path in sorted(args.ref.glob("*.dll")):
        module = ref_path.stem
        if args.module and module.lower() != args.module.lower():
            continue
        our_path = args.ours / ref_path.name
        if not our_path.exists():
            continue
        ref_lower = {k.lower(): k for k in paths(ref_path.read_bytes())}
        our_lower = {k.lower(): k for k in paths(our_path.read_bytes())}
        rows = []
        for key in sorted(set(ref_lower) & set(our_lower)):
            if ref_lower[key] != our_lower[key]:
                rows.append((ref_lower[key], our_lower[key]))
        if rows:
            print(f"{module}: {len(rows)}")
            for ref_s, our_s in rows:
                print(f"  ref {ref_s!r}")
                print(f"  our {our_s!r}")
            total += len(rows)
    print(f"total: {total}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
