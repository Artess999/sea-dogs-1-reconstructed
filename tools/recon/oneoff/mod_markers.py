"""Сводка маркеров аддона (`boal`, `eddy`) по модулям.

    python tools/recon/mod_markers.py
"""

from __future__ import annotations

import sys
from pathlib import Path

EXTS = {".cpp", ".h", ".c", ".inl"}
MARKS = {"boal": b"boal", "eddy": b"eddy"}


def main() -> int:
    root = Path("k3_source")
    per: dict[str, dict[str, int]] = {}
    for path in root.rglob("*"):
        if path.suffix.lower() not in EXTS:
            continue
        data = path.read_bytes().lower()
        top = path.relative_to(root).parts[0]
        for name, mark in MARKS.items():
            n = data.count(mark)
            if n:
                per.setdefault(top, {})[name] = per.setdefault(top, {}).get(name, 0) + n
    for top in sorted(per, key=lambda t: -sum(per[t].values())):
        print(f"{top:22s} {per[top]}")
    print(f"# модулей с маркерами: {len(per)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
