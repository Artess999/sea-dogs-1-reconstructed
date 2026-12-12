"""Согласование регистра путей в .vcproj с эталонными строками DLL.

Для каждой цели берём строки-пути из ref и наших DLL. Если строки совпадают
без учёта регистра, но различаются им, правим RelativePath в .vcproj на
эталонное написание. Компилятор получает имя файла из .vcproj, поэтому именно
это написание попадает в __FILE__.
"""

from __future__ import annotations

import argparse
import re
from pathlib import Path

PATH_RE = re.compile(rb"[ -~]{2,240}?\.(?:cpp|h|inl|rc)", re.IGNORECASE)


def dll_paths(path: Path) -> set[str]:
    data = path.read_bytes()
    out = set()
    for m in PATH_RE.finditer(data):
        text = m.group(0).decode("latin1")
        if "\\" not in text:
            continue
        out.add(text.replace("/", "\\"))
    return out


def _core(path: str) -> str:
    return path[2:] if path.startswith(".\\") else path


def collect_pairs(ref_dir: Path, our_dir: Path, module: str | None) -> dict[str, str]:
    pairs: dict[str, str] = {}
    for ref_path in sorted(ref_dir.glob("*.dll")):
        if module and ref_path.stem.lower() != module.lower():
            continue
        our_path = our_dir / ref_path.name
        if not our_path.exists():
            continue
        ref_lower = {_core(s).lower(): _core(s) for s in dll_paths(ref_path)}
        for s in dll_paths(our_path):
            want = ref_lower.get(_core(s).lower())
            if want and want != _core(s):
                pairs[_core(s).lower()] = want
    return pairs


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--ref", type=Path, default=Path("ref/Modules"))
    parser.add_argument("--ours", type=Path, default=Path("k3_source/ENGINE/modules"))
    parser.add_argument("--root", type=Path, default=Path("k3_source"))
    parser.add_argument("--module", default=None)
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()

    pairs = collect_pairs(args.ref, args.ours, args.module)
    changes = 0
    for vcproj in sorted(args.root.rglob("*.vcproj")):
        text = vcproj.read_text("latin1")
        new = text
        for m in re.finditer(r'RelativePath="([^"]+)"', text):
            value = m.group(1)
            v = value.replace("/", "\\")
            lead = ".\\" if v.startswith(".\\") else ""
            core = v[2:] if lead else v
            want = pairs.get(core.lower())
            if not want:
                continue
            want_core = want[2:] if want.startswith(".\\") else want
            replacement = lead + want_core
            if replacement != value:
                print(f"{vcproj.name}: {value} -> {replacement}")
                new = new.replace(f'RelativePath="{value}"', f'RelativePath="{replacement}"')
                changes += 1
        if new != text and args.apply:
            vcproj.write_text(new, encoding="latin1", newline="")
    print(f"changes: {changes}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
