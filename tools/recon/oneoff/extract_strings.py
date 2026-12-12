"""Извлекает эталонные строки путей из ref/*.dll и ref/ENGINE.exe.

Результат — tools/recon/ref_pdb_paths.json: для каждой цели точная PDB-строка,
все исходные пути и их стиль (relative / absolute / mixed).
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from strings_util import classify, source_prefix


def targets(ref: Path) -> list[Path]:
    files = sorted((ref / "Modules").glob("*.dll"))
    engine = ref / "ENGINE.exe"
    if engine.exists():
        files.append(engine)
    return files


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--ref", type=Path, default=Path("ref"))
    parser.add_argument("--out", type=Path, default=Path("tools/recon/ref_pdb_paths.json"))
    args = parser.parse_args()

    modules: dict[str, dict] = {}
    for path in targets(args.ref):
        strings = classify(path.read_bytes())
        modules[path.stem] = {
            "binary": str(path.relative_to(args.ref)).replace("\\", "/"),
            "size": path.stat().st_size,
            "style": strings.style,
            "source_prefix": source_prefix(strings.sources),
            "pdb": list(strings.pdb),
            "sources": list(strings.sources),
        }

    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(
        json.dumps({"generated_from": str(args.ref), "modules": modules}, indent=1, ensure_ascii=False),
        encoding="utf-8",
    )

    styles: dict[str, int] = {}
    for info in modules.values():
        styles[info["style"]] = styles.get(info["style"], 0) + 1
    print(f"targets: {len(modules)}  styles: {styles}")
    for name, info in modules.items():
        if info["style"] != "relative":
            print(f"  {name:22} {info['style']:8} prefix={info['source_prefix']!r} pdb={info['pdb'][:1]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
