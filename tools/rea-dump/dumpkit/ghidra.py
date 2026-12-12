"""Ghidra ``analyzeHeadless`` analyser: run the ``DumpModule.java`` post-script.

The Ghidra witness is independent of the idalib analyser (Task 5): the same
raw format is produced by ``analyzeHeadless`` running the Java post-script
``ghidra_scripts/DumpModule.java``, which writes ``meta.json`` and
``functions.jsonl`` itself (Ghidra's Java runtime owns JSON emission, so the
UTF-8/no-``\\u`` guarantees are enforced there, not in Python).

Each run uses a unique project name (pid + monotonic timestamp) so concurrent
runs never share a Ghidra project database; the database lives under
``project_dir`` (``%TEMP%/rea-dump-ghidra``), never next to the input binary or
in ``ref/``.
"""

from __future__ import annotations

import os
import subprocess
import time
from pathlib import Path

#: Tail of stdout/stderr kept in a non-zero-exit error message.
_TAIL_BYTES = 2000


def unique_project_name(binary: Path) -> str:
    """Return a project name unique per process and instant in time."""
    return f"{binary.stem}-{os.getpid()}-{time.perf_counter_ns()}"


def ghidra_command(
    binary: Path,
    raw_dir: Path,
    *,
    ghidra_home: Path,
    project_dir: Path,
    project_name: str,
) -> list[str]:
    """Return the ``analyzeHeadless`` argument list for one dump."""
    script_dir = Path(__file__).resolve().parents[1] / "ghidra_scripts"
    return [
        str(ghidra_home / "support" / "analyzeHeadless.bat"),
        str(project_dir),
        project_name,
        "-import",
        str(binary),
        "-scriptPath",
        str(script_dir),
        "-postScript",
        "DumpModule.java",
        str(raw_dir),
        "-deleteProject",
        "-analysisTimeoutPerFile",
        "900",
    ]


def run_ghidra(
    binary: Path,
    raw_dir: Path,
    *,
    ghidra_home: Path,
    project_dir: Path,
    env: dict | None = None,
    timeout: int = 900,
) -> str:
    """Run the Ghidra dump, returning the captured stdout+stderr tail.

    Creates both output directories, runs ``analyzeHeadless`` under a unique
    project name, and requires ``raw/functions.jsonl`` to exist afterwards.
    Raises :class:`RuntimeError` on failure.
    """
    raw_dir = Path(raw_dir)
    project_dir = Path(project_dir)
    raw_dir.mkdir(parents=True, exist_ok=True)
    project_dir.mkdir(parents=True, exist_ok=True)

    name = unique_project_name(binary)
    cmd = ghidra_command(
        binary,
        raw_dir,
        ghidra_home=ghidra_home,
        project_dir=project_dir,
        project_name=name,
    )

    try:
        proc = subprocess.run(
            cmd,
            check=False,
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            env=env,
            timeout=timeout,
        )
    except subprocess.TimeoutExpired as exc:
        raise RuntimeError(
            f"analyzeHeadless timed out after {timeout}s"
        ) from exc
    tail = ((proc.stdout or "") + "\n" + (proc.stderr or "")).strip()
    tail = tail[-_TAIL_BYTES:]
    if proc.returncode != 0:
        raise RuntimeError(f"analyzeHeadless failed ({proc.returncode}):\n{tail}")

    if not (raw_dir / "functions.jsonl").exists():
        raise RuntimeError("analyzeHeadless produced no functions.jsonl")
    return tail
