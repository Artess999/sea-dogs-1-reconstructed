"""Показать в исходниках модуля строки с маркерами поздних правок аддона.

    python tools/recon/showmark.py Location          # по умолчанию шаблон "boal"
    python tools/recon/showmark.py Location eddy
    python tools/recon/showmark.py Sea_ai boal 5     # контекст 5 строк

Маркеры `boal` и `eddy` — правки аддона (см. docs/reconstruction.md).
"""

from __future__ import annotations

import sys
from pathlib import Path

EXTS = {".cpp", ".h", ".c", ".inl"}


def main() -> int:
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    module = sys.argv[1]
    pattern = sys.argv[2] if len(sys.argv) > 2 else "boal"
    ctx = int(sys.argv[3]) if len(sys.argv) > 3 else 3
    root = Path("k3_source") / module
    if not root.is_dir():
        print(f"нет каталога {root}")
        return 1
    total = 0
    for path in sorted(root.rglob("*")):
        if path.suffix.lower() not in EXTS:
            continue
        data = path.read_bytes()
        if pattern.encode("ascii", "ignore").lower() not in data.lower():
            continue
        lines = data.decode("cp1251", "replace").splitlines()
        for i, line in enumerate(lines):
            if pattern.lower() in line.lower():
                total += 1
                print(f"--- {path.name}:{i + 1}")
                for j in range(max(0, i - ctx), min(len(lines), i + ctx + 1)):
                    mark = ">" if j == i else " "
                    print(f" {mark} {j + 1:5d} {lines[j][:150]}")
    print(f"# всего {total}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
