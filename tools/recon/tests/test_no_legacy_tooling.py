"""Guard: tooling and active tool docs contain no K3/DMC legacy markers."""

from __future__ import annotations

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]

TEXT_SUFFIXES = {".py", ".ps1", ".md", ".json", ".yml", ".cmd"}
LEGACY_PATTERNS = [
    re.compile(r"k3_source", re.IGNORECASE),
    re.compile(r"drive_v2", re.IGNORECASE),
    re.compile(r"rea-dmc", re.IGNORECASE),
    re.compile(r"ref[/\\]Modules"),
    re.compile(r"\bVC7\b"),
    re.compile(r"\bDMC\b"),
    re.compile(r"WorldMap"),
    re.compile(r"header_variants"),
    re.compile(r"ref_pdb_paths"),
    re.compile(r"build_debug\.py"),
    re.compile(r"sea-dogs-3", re.IGNORECASE),
    re.compile(r"Sea Dogs 3"),
    re.compile(r"fan-patch"),
    re.compile(r"\bK3\b"),
    re.compile(r"edit1251"),
    re.compile(r"build_net_e"),
    re.compile(r"candidates\.ps1"),
    re.compile(r"verify\.ps1"),
]


def checked_files() -> list[Path]:
    files = [
        path
        for path in (ROOT / "tools").rglob("*")
        if path.is_file()
        and path.suffix.lower() in TEXT_SUFFIXES
        and "patches" not in path.parts
        and path.name != Path(__file__).name
    ]
    files.append(ROOT / "docs" / "TOOLS.md")
    return sorted(files)


def test_no_legacy_markers_in_tooling():
    failures: list[str] = []
    for path in checked_files():
        text = path.read_text(encoding="utf-8", errors="replace")
        for number, line in enumerate(text.splitlines(), 1):
            for pattern in LEGACY_PATTERNS:
                if pattern.search(line):
                    rel = path.relative_to(ROOT).as_posix()
                    failures.append(f"{rel}:{number}: {line.strip()[:160]}")
                    break
    assert not failures, "legacy K3/DMC markers remain:\n" + "\n".join(failures)
