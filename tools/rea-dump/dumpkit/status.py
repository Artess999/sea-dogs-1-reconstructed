"""Per-target status for one dump batch.

The status file is the record a failed or incomplete target leaves behind. It
is written after every target, so a crashed batch still says what happened to
the targets it reached. ``dump.py --resume`` reads it back and skips only
targets whose status is ``"ok"``; ``"warning"`` is re-run because a published
dump with a cross-check gap is not a finished dump.
"""

from __future__ import annotations

import datetime as _dt
import json
import os
from dataclasses import asdict, dataclass, field
from pathlib import Path


@dataclass
class TargetStatus:
    """One target's outcome in a dump batch."""

    module: str
    binary: str
    status: str
    providers: list[str]
    duration_s: float
    error: str | None = None
    counts: dict | None = None
    warnings: list[str] = field(default_factory=list)


def _summary(targets: list[TargetStatus]) -> dict:
    """Count outcomes; keep the legacy ok/failed/skipped keys always present."""
    counts = {"ok": 0, "failed": 0, "skipped": 0}
    for target in targets:
        if target.status in counts:
            counts[target.status] += 1
    warnings = sum(1 for target in targets if target.status == "warning")
    if warnings:
        counts["warning"] = warnings
    return counts


def write_status(
    path: Path,
    *,
    started_at: str,
    targets: list[TargetStatus],
    running: list[dict] | None = None,
) -> None:
    """Write the status document atomically (temp file, then replace)."""
    document = {
        "version": 1,
        "started_at": started_at,
        "finished_at": _dt.datetime.now(_dt.timezone.utc)
        .replace(microsecond=0)
        .isoformat(),
        "targets": [asdict(target) for target in targets],
        "counts": _summary(targets),
        "running": list(running or []),
    }
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(path.name + ".tmp")
    tmp.write_text(
        json.dumps(document, ensure_ascii=False, indent=2) + "\n",
        encoding="utf-8",
        newline="\n",
    )
    os.replace(tmp, path)


def read_status(path: Path) -> dict:
    """Read a status document; a missing or unreadable file is an empty batch."""
    try:
        return json.loads(Path(path).read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return {"version": 1, "targets": []}


def load_statuses(path: Path) -> list[TargetStatus]:
    """Read the status file into entries, skipping unknown fields."""
    statuses: list[TargetStatus] = []
    for entry in read_status(path).get("targets", []):
        try:
            statuses.append(TargetStatus(**entry))
        except TypeError:
            continue
    return statuses


def merge_status(
    statuses: list[TargetStatus], status: TargetStatus
) -> list[TargetStatus]:
    """Replace the entry for *status.module*, keeping every other target."""
    statuses[:] = [
        entry for entry in statuses if entry.module != status.module
    ]
    statuses.append(status)
    return statuses


def from_result(result: dict, duration_s: float) -> TargetStatus:
    """Convert one ``run_module`` result into a status entry."""
    manifests = result.get("manifests") or {}
    counts: dict | None = None
    for manifest in manifests.values():
        counts = dict(manifest.get("counts") or {})
        break

    warnings = list(result.get("warnings") or [])
    status = str(result.get("status") or "ok")
    if status == "ok" and warnings:
        status = "warning"

    return TargetStatus(
        module=str(result["module"]),
        binary=str(result["binary"]),
        status=status,
        providers=list(result.get("providers") or []),
        duration_s=duration_s,
        counts=counts,
        warnings=warnings,
    )
