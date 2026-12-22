"""SD1 workspace layout and target lookup shared by the recon tools."""

from __future__ import annotations

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SOURCE_ROOT = ROOT / "sd1_source"
BUILD_ROOT = SOURCE_ROOT / "BUILD"
REF_ROOT = ROOT / "ref"
MODULES_DIR = REF_ROOT / "MODULES"
TARGETS_JSON = ROOT / "tools" / "recon" / "targets.json"

_targets: dict[str, dict] | None = None
_by_lower: dict[str, str] | None = None


def _load() -> dict[str, dict]:
    global _targets, _by_lower
    if _targets is None:
        data = json.loads(TARGETS_JSON.read_text(encoding="utf-8"))
        if not isinstance(data, dict) or not data:
            raise ValueError(f"{TARGETS_JSON}: target table must be a non-empty object")
        _targets = data
        _by_lower = {name.lower(): name for name in data}
    return _targets


def target_name(name: str) -> str:
    """Return the canonical target spelling (case-insensitive lookup)."""
    _load()
    assert _by_lower is not None
    canonical = _by_lower.get(name.lower())
    if canonical is None:
        raise KeyError(f"unknown target {name!r}")
    return canonical


def target_entry(name: str) -> dict:
    _load()
    assert _targets is not None
    canonical = target_name(name)
    return _targets[canonical]


def target_filename(name: str) -> str:
    entry = target_entry(name)
    filename = entry.get("filename")
    if not filename:
        raise KeyError(f"target {name!r} has no filename in {TARGETS_JSON}")
    return str(filename)


def accepted_dir(name: str) -> Path:
    return BUILD_ROOT / target_name(name) / "accepted"


def analysis_dir(name: str) -> Path:
    return BUILD_ROOT / target_name(name) / "analysis"


def accepted_image(name: str) -> Path:
    return accepted_dir(name) / target_filename(name)


def analysis_image(name: str) -> Path:
    return analysis_dir(name) / target_filename(name)


def analysis_pdb(name: str) -> Path:
    filename = target_filename(name)
    return analysis_dir(name) / (Path(filename).stem + ".pdb")


def reference_image(name: str) -> Path:
    filename = target_filename(name)
    if Path(filename).suffix.lower() == ".exe":
        return REF_ROOT / filename
    return MODULES_DIR / filename


def all_targets() -> list[str]:
    return list(_load())
