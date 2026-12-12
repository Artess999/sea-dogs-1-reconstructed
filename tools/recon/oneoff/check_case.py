"""Проверка регистра имён файлов в проектах против эталонных списков исходников.

Windows не различает регистр, поэтому проект собирается, но строка __FILE__
получает написание из .vcproj. Здесь сравниваем написание в .vcproj с
написанием в ref_pdb_paths.json (списки из отладочной информации эталона).
"""

from __future__ import annotations

import argparse
import json
import re
from pathlib import Path


def ref_sources(path: Path) -> dict[str, list[str]]:
    data = json.loads(path.read_text(encoding="utf-8"))["modules"]
    return {name: [s for s in info["sources"]] for name, info in data.items()}


def project_files(vcproj: Path) -> list[str]:
    text = vcproj.read_text(encoding="latin1")
    return [m.group(1) for m in re.finditer(r'RelativePath="([^"]+)"', text)]


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--root", type=Path, default=Path("k3_source"))
    parser.add_argument("--ref-json", type=Path, default=Path("tools/recon/ref_pdb_paths.json"))
    parser.add_argument("--module", default=None)
    parser.add_argument("--all", action="store_true", help="показать и совпадающие")
    args = parser.parse_args()

    refs = ref_sources(args.ref_json)
    total = 0
    for vcproj in sorted(args.root.rglob("*.vcproj")):
        module = vcproj.stem
        if args.module and module.lower() != args.module.lower():
            continue
        ref = refs.get(module)
        if ref is None:
            continue
        ref_by_name = {Path(s.replace("\\", "/")).name.lower(): Path(s.replace("\\", "/")).name for s in ref}
        rows = []
        for rel in project_files(vcproj):
            norm = rel.replace("\\", "/")
            name = Path(norm).name
            if not name:
                continue
            want = ref_by_name.get(name.lower())
            if want is None:
                continue
            if want != name:
                rows.append((rel, want))
        if rows or args.all:
            print(f"{module}: {len(rows)} mismatches")
            for rel, want in rows:
                print(f"  {rel}  ->  {want}")
            total += len(rows)
    print(f"total mismatches: {total}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
