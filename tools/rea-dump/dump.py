"""Headless REA dump orchestration CLI.

Runs the IDA and/or Ghidra analysers over the reference binaries and publishes
the assembled contract trees under ``ref/rea/<provider>/<Module>/`` with atomic
publish. The thin ``dump-all.ps1`` / ``dump-pseudo.ps1`` wrappers forward onto
this entry point.

Usage::

    python tools/rea-dump/dump.py --provider both --only SCRIPT_LIBRIARY --force
"""

from __future__ import annotations

import argparse
import csv
import datetime as _dt
import os
import subprocess
import sys
import tempfile
import threading
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path
from typing import Callable

# The script runs from ``tools/rea-dump``; make ``dumpkit`` importable.
sys.path.insert(0, str(Path(__file__).resolve().parent))

from dumpkit.ghidra import run_ghidra
from dumpkit.orchestrator import discover_targets, run_module, select_targets
from dumpkit.status import (
    TargetStatus,
    from_result,
    load_statuses,
    merge_status,
    write_status,
)

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools" / "recon"))
import sd1_paths  # noqa: E402

#: Version recorded in every manifest; a change forces a re-dump via should_skip.
#:
#: Policy note: the executable-body filter (and its crosscheck rule) changed
#: only how an existing raw dump is classified and filtered during assembly.
#: The analysers, their recorded versions and the raw format are unchanged, so
#: ``TOOL_VERSION`` is not bumped: re-running the analysers would reproduce the
#: same raw data. The filter's new manifest warnings (dropped bodies, section
#: overruns) therefore appear only after a re-assemble/re-dump; existing
#: ``ref/`` trees remain valid old output. ``should_skip`` still uses this
#: version, so a deliberate future bump forces a full re-dump.
TOOL_VERSION = "1.1"

REPO_ROOT = Path(__file__).resolve().parents[2]
DEFAULT_OURS = sd1_paths.BUILD_ROOT / "game"
IDA_SCRIPT = Path(__file__).resolve().parent / "analysers" / "ida_dump.py"
GHIDRA_HOME = Path(
    os.environ.get("GHIDRA_HOME", r"C:\Users\Artem\ghidra_12.2_PUBLIC")
)

_TAIL_BYTES = 2000
_IDA_TIMEOUT = int(os.environ.get("REA_IDA_TIMEOUT", "600"))
_ALSO_FILE: Path | None = None
_FORCE_FILE: Path | None = None
#: ``auto`` derives the compiler extents for a module of our own build,
#: ``off`` disables the trim and a path names an explicit pair file. The
#: reference side is never trimmed: it has no compiler records.
_EXTENTS_MODE = "off"
_OURS_ROOT = DEFAULT_OURS
_SIDE = "ref"


def _extents_file(binary: Path, raw_dir: Path) -> Path | None:
    """Compiler extents for the module being dumped, when they are available.

    The trim is our-side only. ``our_extents`` reads the ``S_GPROC32`` records
    of the module's objects, which carry the exact code length (plus alignment
    padding, which the trim removes); modules built without ``/Zi`` simply
    produce nothing and the dump keeps IDA's boundaries.
    """
    if _EXTENTS_MODE == "off" or _SIDE != "ours":
        return None
    if _EXTENTS_MODE != "auto":
        return Path(_EXTENTS_MODE)
    if not str(binary).casefold().startswith(str(_OURS_ROOT).casefold()):
        return None
    try:
        import our_extents  # noqa: PLC0415
    except ImportError:
        return None
    try:
        target = sd1_paths.target_name(binary.stem)
        stem = Path(sd1_paths.target_filename(target)).stem
        analysis = sd1_paths.analysis_dir(target)
    except KeyError:
        return None
    map_path = analysis / f"{stem}.map"
    if not map_path.is_file():
        return None
    try:
        extents, _counters = our_extents.extents(
            map_path, analysis.parent / "obj_debug", binary
        )
    except (OSError, ValueError):
        return None
    if not extents:
        return None
    path = raw_dir.parent / "extents.txt"
    path.write_text(
        "".join(
            f"0x{addr:x} 0x{addr + size:x}\n"
            for addr, (size, _name) in sorted(extents.items())
        ),
        encoding="utf-8",
        newline="\n",
    )
    return path


def _ida_runner(
    binary: Path, raw_dir: Path, hints: list[tuple[int, int]] | None
) -> str:
    """Run ``analysers/ida_dump.py`` in a subprocess, returning its log."""
    cmd = [sys.executable, str(IDA_SCRIPT), str(binary), str(raw_dir)]
    if hints:
        hints_file = raw_dir.parent / "hints.txt"
        hints_file.write_text(
            "".join(f"0x{addr:x} {size}\n" for addr, size in hints),
            encoding="utf-8",
            newline="\n",
        )
        cmd += ["--also", str(hints_file)]
    elif _ALSO_FILE is not None:
        cmd += ["--also", str(_ALSO_FILE)]
    if _FORCE_FILE is not None:
        cmd += ["--force-functions", str(_FORCE_FILE)]
    extents = _extents_file(Path(binary), Path(raw_dir))
    if extents is not None:
        cmd += ["--trim-extents", str(extents)]

    try:
        proc = subprocess.run(
            cmd,
            check=False,
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            timeout=_IDA_TIMEOUT,
        )
    except subprocess.TimeoutExpired as exc:
        raise RuntimeError(
            f"ida_dump.py timed out after {_IDA_TIMEOUT}s"
        ) from exc
    log = ((proc.stdout or "") + "\n" + (proc.stderr or "")).strip()
    if proc.returncode != 0:
        raise RuntimeError(
            f"ida_dump.py failed ({proc.returncode}):\n{log[-_TAIL_BYTES:]}"
        )
    return log


def _ghidra_runner(
    binary: Path, raw_dir: Path, hints: list[tuple[int, int]] | None
) -> str:
    """Run the analyzeHeadless analyser, returning its captured log."""
    project_dir = Path(tempfile.gettempdir()) / "rea-dump-ghidra"
    return run_ghidra(
        binary, raw_dir, ghidra_home=GHIDRA_HOME, project_dir=project_dir
    )


def _exact_stems() -> set[str]:
    """Return the module stems whose ``reports/current.csv`` verdict is exact."""
    csv_path = REPO_ROOT / "reports" / "current.csv"
    stems: set[str] = set()
    try:
        with csv_path.open(newline="", encoding="utf-8") as handle:
            for row in csv.DictReader(handle):
                if row.get("verdict") == "exact" and row.get("module"):
                    stems.add(row["module"])
    except OSError:
        print(f"warning: cannot read {csv_path}", file=sys.stderr)
    return stems


def _summarise(result: dict) -> None:
    """Print one module's outcome for the operator."""
    if result["status"] == "skipped":
        print(f"== {result['module']}: skipped (up to date)")
        return

    warnings = result.get("warnings") or []
    suffix = f" ({len(warnings)} warning(s))" if warnings else ""
    print(f"== {result['module']}: ok{suffix}")
    for provider, manifest in result["manifests"].items():
        counts = manifest.get("counts", {})
        print(
            f"   {provider}: procedures={counts.get('procedures')} "
            f"pseudocode_failed={counts.get('pseudocode_failed')} "
            f"recognized={counts.get('recognized')} "
            f"crosscheck={counts.get('crosscheck')}"
        )
    crosscheck_result = result.get("crosscheck")
    if crosscheck_result is not None:
        print(
            f"   crosscheck: ok={crosscheck_result['ok']} "
            f"same_start={crosscheck_result['same_start']} "
            f"ida_only={len(crosscheck_result['ida_only'])} "
            f"ghidra_only={len(crosscheck_result['ghidra_only'])} "
            f"unclassified={len(crosscheck_result['unclassified'])}"
        )
    for warning in warnings:
        print(f"   warning: {warning}")


def _execute_target(
    target: Path, run_one: Callable[[Path], dict]
) -> dict:
    """Run one target, turning an exception into a failed record."""
    # Flush the start line: with captured stdout a long module otherwise looks
    # like a stuck batch, and a re-dump of an existing status entry does not
    # increase the status count.
    print(f"== {target.stem}: start", flush=True)
    started = time.perf_counter()
    try:
        result = dict(run_one(target))
        result["_duration_s"] = time.perf_counter() - started
        return result
    except Exception as exc:  # noqa: BLE001 - one module must not sink the run
        return {
            "module": target.stem,
            "binary": target.name,
            "status": "failed",
            "error": str(exc),
            "_duration_s": time.perf_counter() - started,
        }


def run_targets(
    targets: list[Path],
    run_one: Callable[[Path], dict],
    *,
    jobs: int = 1,
    on_result: Callable[[dict], None] | None = None,
    on_start: Callable[[Path], None] | None = None,
) -> list[dict]:
    """Run every target, returning records in input order.

    ``jobs <= 1`` runs inline. A larger value uses a thread pool: the work is
    subprocess-bound, and each module already has its own temp and Ghidra
    project directories. A failure is recorded, never raised to the caller.
    """
    if jobs <= 1:
        results: list[dict] = []
        for target in targets:
            if on_start:
                on_start(target)
            record = _execute_target(target, run_one)
            results.append(record)
            if on_result:
                on_result(record)
        return results

    def task(target: Path) -> dict:
        if on_start:
            on_start(target)
        return _execute_target(target, run_one)

    results = [{} for _ in targets]
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        futures = {
            pool.submit(task, target): index
            for index, target in enumerate(targets)
        }
        for future in as_completed(futures):
            index = futures[future]
            record = future.result()
            results[index] = record
            if on_result:
                on_result(record)
    return results


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        prog="dump.py",
        description="Dump reference or our-build binaries with IDA and/or Ghidra.",
    )
    parser.add_argument(
        "--side",
        choices=["ref", "ours"],
        default="ref",
        help="ref: ref/MODULES + ref/ENGINE.exe; ours: staged overlay (default: ref)",
    )
    parser.add_argument(
        "--provider",
        choices=["ida", "ghidra", "both"],
        default=None,
        help="which analyser(s) to run (default: both for ref, ida for ours)",
    )
    parser.add_argument(
        "--only",
        action="append",
        default=[],
        help="module stem to dump (repeatable; comma-separated values accepted)",
    )
    parser.add_argument(
        "--max-modules",
        type=int,
        default=0,
        help="limit the target list after filtering (0 = all)",
    )
    parser.add_argument(
        "--exact",
        action="store_true",
        help="only dump modules whose reports/current.csv verdict is exact",
    )
    parser.add_argument(
        "--force", action="store_true", help="re-dump even when up to date"
    )
    parser.add_argument(
        "--resume",
        action="store_true",
        help="skip targets whose status.json entry is ok",
    )
    parser.add_argument(
        "--ref-root",
        default=None,
        help=(
            "binary root for --side (default: repo ref/ for ref, "
            f"{DEFAULT_OURS} for ours)"
        ),
    )
    parser.add_argument(
        "--out-root",
        default=None,
        help="output root (default: <side-root>/rea for ref, ref/rea-ours for ours)",
    )
    parser.add_argument(
        "--jobs",
        type=int,
        default=1,
        help="number of modules to dump concurrently (default: 1)",
    )
    parser.add_argument(
        "--also",
        type=Path,
        default=None,
        help="file of 'address size' hints for IDA cross-provider recovery",
    )
    parser.add_argument(
        "--force-functions",
        type=Path,
        default=None,
        help="file of 'start end' hex pairs for explicit IDA function recovery",
    )
    parser.add_argument(
        "--extents",
        default="auto",
        metavar="{auto,off,FILE}",
        help=(
            "our-side function ends from the compiler records: 'auto' (the "
            "default) derives them from the module's objects, 'off' keeps "
            "IDA's boundaries, or name an explicit 'start end' pair file"
        ),
    )
    parser.add_argument(
        "--strict",
        action="store_true",
        help=(
            "make decompiler failures and crosscheck gaps fatal "
            "(default: recorded and warned)"
        ),
    )
    args = parser.parse_args(argv)
    global _ALSO_FILE, _FORCE_FILE, _EXTENTS_MODE, _OURS_ROOT, _SIDE
    _ALSO_FILE = args.also
    _FORCE_FILE = args.force_functions
    _EXTENTS_MODE = args.extents
    _SIDE = args.side

    if args.ref_root:
        side_root = Path(args.ref_root)
    elif args.side == "ref":
        side_root = REPO_ROOT / "ref"
    else:
        side_root = DEFAULT_OURS
    _OURS_ROOT = side_root

    if args.out_root:
        out_root = Path(args.out_root)
    elif args.side == "ref":
        out_root = side_root / "rea"
    else:
        out_root = REPO_ROOT / "ref" / "rea-ours"

    if args.provider == "both":
        providers = ["ida", "ghidra"]
    elif args.provider:
        providers = [args.provider]
    else:
        providers = ["ida", "ghidra"] if args.side == "ref" else ["ida"]

    targets = discover_targets(side_root, side=args.side)

    if args.exact:
        if args.side != "ref":
            parser.error("--exact is only meaningful for --side ref")
        exact = _exact_stems()
        targets = [t for t in targets if t.stem in exact]

    targets = select_targets(targets, args.only)

    if args.max_modules and args.max_modules > 0:
        targets = targets[: args.max_modules]

    if not targets:
        if args.side == "ours" and not side_root.is_dir():
            print(
                f"no build root at {side_root}; pass --ref-root <build-root>",
                file=sys.stderr,
            )
            return 1
        print("no targets to dump")
        return 0

    runners = {"ida": _ida_runner, "ghidra": _ghidra_runner}

    status_path = out_root / "status.json"
    started_at = _dt.datetime.now(_dt.timezone.utc).replace(microsecond=0).isoformat()
    statuses = load_statuses(status_path)
    previous_status = {entry.module: entry.status for entry in statuses}
    completed = {
        entry.module: set(entry.providers)
        for entry in statuses
        if entry.status == "ok"
    }
    status_lock = threading.Lock()
    active: dict[str, dict] = {}

    def write_current() -> None:
        """Write the status file; caller holds ``status_lock``."""
        write_status(
            status_path,
            started_at=started_at,
            targets=statuses,
            running=list(active.values()),
        )

    def on_start(binary: Path) -> None:
        with status_lock:
            active[binary.stem] = {
                "module": binary.stem,
                "binary": binary.name,
                "providers": list(providers),
                "started_at": _dt.datetime.now(_dt.timezone.utc)
                .replace(microsecond=0)
                .isoformat(),
                "pid": os.getpid(),
            }
            write_current()

    pending: list[Path] = []
    for binary in targets:
        providers_done = completed.get(binary.stem, set())
        dumps_present = all(
            (out_root / provider / binary.stem).is_dir()
            for provider in providers
        )
        if (
            args.resume
            and set(providers) <= providers_done
            and dumps_present
            and not args.force
        ):
            with status_lock:
                merge_status(
                    statuses,
                    TargetStatus(
                        binary.stem, binary.name, "skipped", providers, 0.0
                    ),
                )
                write_current()
            print(f"== {binary.stem}: skipped (resume)")
        else:
            pending.append(binary)

    def run_one(binary: Path) -> dict:
        return run_module(
            binary,
            out_root,
            providers,
            runners,
            tool_version=TOOL_VERSION,
            # A warning is a published-but-incomplete dump; re-run it on
            # resume rather than letting should_skip call it up to date.
            force=args.force or previous_status.get(binary.stem) == "warning",
            strict=args.strict,
        )

    def record(result: dict) -> None:
        if result.get("status") == "failed":
            print(
                f"== {result['module']}: FAILED: {result.get('error')}",
                file=sys.stderr,
            )
            status = TargetStatus(
                result["module"],
                result.get("binary", result["module"]),
                "failed",
                providers,
                result.get("_duration_s", 0.0),
                error=result.get("error"),
            )
        else:
            _summarise(result)
            status = from_result(
                result, result.get("_duration_s", 0.0)
            )
        with status_lock:
            active.pop(result.get("module", ""), None)
            merge_status(statuses, status)
            write_current()

    run_targets(
        pending,
        run_one,
        jobs=args.jobs,
        on_result=record,
        on_start=on_start,
    )
    with status_lock:
        active.clear()
        write_current()

    counts = {"ok": 0, "warning": 0, "failed": 0, "skipped": 0}
    for status in statuses:
        counts[status.status] = counts.get(status.status, 0) + 1
    print(
        "status: "
        f"ok={counts['ok']} warning={counts['warning']} "
        f"failed={counts['failed']} skipped={counts['skipped']}"
    )

    batch_modules = {binary.stem for binary in targets}
    return 1 if any(
        status.status == "failed" and status.module in batch_modules
        for status in statuses
    ) else 0


if __name__ == "__main__":
    raise SystemExit(main())
