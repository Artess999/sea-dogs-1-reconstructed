"""Извлечение и классификация строк путей из PE-файлов."""

from __future__ import annotations

import re
from dataclasses import dataclass

PRINTABLE = re.compile(rb"[\x20-\x7e]{4,}")

SOURCE_EXT = (".c", ".cpp", ".cxx", ".cc", ".h", ".hpp", ".inl", ".asm", ".rc")


@dataclass(frozen=True)
class PathStrings:
    pdb: tuple[str, ...]
    sources: tuple[str, ...]

    @property
    def style(self) -> str:
        if not self.sources:
            return "none"
        absolute = [s for s in self.sources if len(s) > 1 and s[1] == ":"]
        relative = [s for s in self.sources if s not in absolute]
        if absolute and relative:
            return "mixed"
        return "absolute" if absolute else "relative"


def printable_strings(data: bytes) -> list[str]:
    return [m.group().decode("latin-1") for m in PRINTABLE.finditer(data)]


def _is_path(value: str) -> bool:
    return "\\" in value or "/" in value


def classify(data: bytes) -> PathStrings:
    pdb: list[str] = []
    sources: list[str] = []
    for text in printable_strings(data):
        lowered = text.lower()
        if not _is_path(text):
            continue
        if lowered.endswith(".pdb"):
            pdb.append(text)
        elif lowered.endswith(SOURCE_EXT):
            sources.append(text)
    return PathStrings(tuple(pdb), tuple(sources))


def source_prefix(paths: tuple[str, ...]) -> str | None:
    """Общий префикс абсолютных исходных путей (до последней обратной косой черты)."""
    absolute = [p for p in paths if len(p) > 1 and p[1] == ":"]
    if not absolute:
        return None
    parts = [p.rsplit("\\", 1)[0].split("\\") for p in absolute]
    common: list[str] = []
    for columns in zip(*parts):
        if len(set(columns)) != 1:
            break
        common.append(columns[0])
    return "\\".join(common) if common else None
