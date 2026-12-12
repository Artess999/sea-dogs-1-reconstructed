"""Разбор linker-generated .map: имена функций и их RVA."""

from __future__ import annotations

import re
from dataclasses import dataclass
from pathlib import Path

_LINE = re.compile(
    r"^\s+([0-9a-fA-F]{4}):([0-9a-fA-F]{8})\s+(\S+)\s+([0-9a-fA-F]{8})"
    r"(?:\s+([a-zA-Z])(?=\s))?"
)
_BASE = re.compile(r"Preferred load address is ([0-9a-fA-F]+)")


@dataclass(frozen=True)
class Symbol:
    rva: int
    name: str
    unit: str
    # Section index and one-letter map flag ("f" marks a function).  Kept
    # optional so existing callers that only need rva/name/unit are unaffected.
    section: int = 0
    flag: str = ""


def load_map(path: Path) -> list[Symbol]:
    symbols: list[Symbol] = []
    base = None
    in_publics = False
    for line in path.read_text(encoding="latin-1", errors="replace").splitlines():
        if base is None:
            match = _BASE.search(line)
            if match:
                base = int(match.group(1), 16)
        if "Publics by Value" in line or "Static symbols" in line:
            in_publics = True
            continue
        if not in_publics:
            continue
        if line.strip().startswith("entry point at"):
            break
        match = _LINE.match(line)
        if not match:
            continue
        rva_base = int(match.group(4), 16)
        if base is None:
            continue
        rest = line[match.end():].strip().split()
        unit = rest[-1] if rest else "?"
        symbols.append(
            Symbol(
                rva_base - base,
                match.group(3),
                unit,
                section=int(match.group(1), 16),
                flag=match.group(5) or "",
            )
        )
    symbols.sort(key=lambda s: s.rva)
    return symbols


def find_symbol(symbols: list[Symbol], rva: int) -> Symbol | None:
    best = None
    for symbol in symbols:
        if symbol.rva > rva:
            break
        best = symbol
    return best


def load_maps(root: Path) -> dict[str, list[Symbol]]:
    index: dict[str, list[Symbol]] = {}
    for pattern in ("*/Release/*.map", "*/Debug/*.map"):
        for path in root.glob(pattern):
            index[path.stem.lower()] = load_map(path)
    return index
