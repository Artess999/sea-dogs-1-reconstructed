"""Orchestrate one module's headless IDA + Ghidra dump with atomic publish.

The orchestrator is the single place that knows how a *module* becomes a
published contract tree under ``ref/rea/<provider>/<Module>/``:

* :func:`discover_targets` lists the reference binaries (``Modules/*.dll``
  plus ``ENGINE.exe``).
* :func:`should_skip` decides whether an existing tree is already complete for
  the requested providers.
* :func:`run_module` drives the analyser runners, assembles their raw output,
  folds in the cross-check (Task 4), and publishes atomically.
* :func:`publish` swaps a freshly assembled tree into place without ever
  leaving a half-written module directory.

A runner is ``Callable[[Path, Path, list[int] | None], str]``: it is given the
binary, the raw output directory and an optional list of hint addresses, and it
returns the captured stdout+stderr log (written to ``analysis.log``). It raises
on failure.
"""

from __future__ import annotations

import hashlib
import json
import os
import shutil
import tempfile
import time
from pathlib import Path

from .assemble import assemble_module
from .contract import write_json
from .crosscheck import crosscheck
from .raw import read_raw

#: Provider processing order for a module: IDA first (authority), Ghidra
#: second (witness).
_PROVIDER_ORDER = ("ida", "ghidra")

_TAIL_BYTES = 2000


def _sha256(path: Path) -> str:
    """Return the lowercase hex SHA-256 of *path*'s bytes."""
    digest = hashlib.sha256()
    with Path(path).open("rb") as handle:
        for chunk in iter(lambda: handle.read(1 << 20), b""):
            digest.update(chunk)
    return digest.hexdigest()


def discover_targets(ref_root: Path, side: str = "ref") -> list[Path]:
    """Return the binaries for one side: DLLs first, then ``ENGINE.exe``.

    ``side="ref"`` reads ``<root>/Modules/*.dll`` and ``<root>/ENGINE.exe``.
    ``side="ours"`` reads the build layout ``<root>/ENGINE/modules/*.dll``
    (falling back to ``<root>/Modules``) and the first existing engine
    candidate ``ENGINE/Release/ENGINE.exe``, ``ENGINE/ENGINE.exe``,
    ``<root>/ENGINE.exe``. DLLs are sorted; the engine is appended last.
    """
    ref_root = Path(ref_root)
    if side not in ("ref", "ours"):
        raise ValueError(f"unknown side: {side}")

    targets: list[Path] = []
    seen: set[str] = set()
    module_dirs = (
        [ref_root / "Modules"]
        if side == "ref"
        else [ref_root / "ENGINE" / "modules", ref_root / "Modules"]
    )
    for modules in module_dirs:
        if not modules.is_dir():
            continue
        for path in sorted(modules.glob("*.dll"), key=lambda item: item.name.lower()):
            key = path.stem.lower()
            if key in seen:
                continue
            seen.add(key)
            targets.append(path)

    engine_names = (
        ("ENGINE.exe", "ENGINE.EXE")
        if side == "ref"
        else (
            "ENGINE/Release/ENGINE.exe",
            "ENGINE/ENGINE.exe",
            "ENGINE.exe",
        )
    )
    for name in engine_names:
        engine = ref_root / name
        if engine.is_file() and engine.stem.lower() not in seen:
            targets.append(engine)
            break
    return targets


def select_targets(targets: list[Path], only: list[str]) -> list[Path]:
    """Filter *targets* by module stem.

    ``only`` accepts repeated values and comma-separated values. A trailing
    ``.dll``/``.exe`` is ignored and matching is case-insensitive, so
    ``--only soundservice.DLL`` finds ``SOUNDSERVICE.DLL``. An empty list
    returns every target unchanged.
    """
    wanted: set[str] = set()
    for value in only:
        for part in str(value).split(","):
            name = part.strip()
            if not name:
                continue
            if name.lower().endswith((".dll", ".exe")):
                name = name.rsplit(".", 1)[0]
            wanted.add(name.lower())
    if not wanted:
        return list(targets)
    return [target for target in targets if target.stem.lower() in wanted]


def should_skip(
    module_dir: Path,
    binary: Path,
    tool_version: str,
    providers: list[str],
) -> bool:
    """Return whether the existing dump under *module_dir* is up to date.

    True only when the manifest records the same ``sha256`` and ``tool_version``,
    contains every requested provider in its ``providers`` list, every artifact
    path it references still exists on disk, ``analysis.log`` is present, and —
    when both providers are requested — ``crosscheck.json`` is present too.
    """
    module_dir = Path(module_dir)
    manifest_path = module_dir / "manifest.json"
    if not manifest_path.is_file():
        return False
    try:
        manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return False

    if manifest.get("sha256") != _sha256(binary):
        return False
    if manifest.get("tool_version") != tool_version:
        return False
    recorded = set(manifest.get("providers", []))
    if not set(providers) <= recorded:
        return False
    for rel in manifest.get("artifacts", {}).values():
        if not (module_dir / rel).exists():
            return False
    if not (module_dir / "analysis.log").exists():
        return False
    if {"ida", "ghidra"} <= set(providers) and not (
        module_dir / "crosscheck.json"
    ).exists():
        return False
    return True


def _os_replace(src: Path, dst: Path) -> None:
    """``os.replace``, retrying a transient Windows file lock.

    Ghidra/idalib subprocesses can leave a handle open just long enough for a
    rename to fail with access denied (``winerror 5`` / ``errno 13``); retry a
    few times so a single stale handle does not sink a batch.
    """
    for attempt in range(3):
        try:
            os.replace(src, dst)
            return
        except OSError as exc:
            transient = getattr(exc, "winerror", None) == 5 or getattr(
                exc, "errno", None
            ) == 13
            if not transient or attempt == 2:
                raise
            time.sleep(0.5)


def publish(tmp_dir: Path, dest: Path) -> None:
    """Atomically replace *dest* with *tmp_dir*.

    An existing ``dest`` is first renamed to ``.old-<pid>``, then *tmp_dir* is
    moved into place with :func:`os.replace`; only then is the backup deleted.
    On failure the old dump is restored, so a crash cannot leave a partial tree.
    """
    tmp_dir = Path(tmp_dir)
    dest = Path(dest)
    pid = str(os.getpid())
    backup = dest.parent / f".old-{pid}-{dest.name}"

    dest.parent.mkdir(parents=True, exist_ok=True)
    if backup.exists():
        shutil.rmtree(backup, ignore_errors=True)
        if backup.exists():
            backup.unlink()

    had_old = dest.exists()
    if had_old:
        _os_replace(dest, backup)

    try:
        _os_replace(tmp_dir, dest)
    except BaseException:
        if had_old and backup.exists() and not dest.exists():
            _os_replace(backup, dest)
        raise

    if backup.exists():
        shutil.rmtree(backup, ignore_errors=True)


def publish_many(items: list[tuple[Path, Path]]) -> None:
    """Publish several trees with rollback across the whole set.

    Each destination gets its own backup (``.old-<pid>-<name>``); if a later
    item fails, every already-published destination is removed and every old
    tree is restored. This keeps a two-provider module from ending up with one
    new tree and one old one.
    """
    pid = str(os.getpid())
    backups: list[tuple[Path, Path]] = []
    published: list[Path] = []
    try:
        for tmp_dir, dest in items:
            tmp_dir = Path(tmp_dir)
            dest = Path(dest)
            dest.parent.mkdir(parents=True, exist_ok=True)
            backup = dest.parent / f".old-{pid}-{dest.name}"
            if backup.exists():
                shutil.rmtree(backup, ignore_errors=True)
            if dest.exists():
                _os_replace(dest, backup)
                backups.append((dest, backup))
            _os_replace(tmp_dir, dest)
            published.append(dest)
    except BaseException:
        for dest in published:
            if dest.exists():
                shutil.rmtree(dest, ignore_errors=True)
        for dest, backup in backups:
            if backup.exists():
                _os_replace(backup, dest)
        raise
    for _, backup in backups:
        if backup.exists():
            shutil.rmtree(backup, ignore_errors=True)


def _finalize_manifest(
    tree: Path,
    providers: list[str],
    crosscheck_result: dict | None,
    recognized_count: int | None,
    warnings: list[str] | None = None,
) -> dict:
    """Record providers and cross-check outcome in the assembled manifest."""
    manifest_path = tree / "manifest.json"
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    manifest["providers"] = list(providers)
    if crosscheck_result is not None:
        manifest["counts"]["crosscheck"] = (
            "ok" if crosscheck_result["ok"] else "warning"
        )
        manifest["counts"]["recognized"] = recognized_count
    if warnings:
        manifest.setdefault("warnings", []).extend(warnings)
    write_json(manifest_path, manifest)
    return manifest


def _crosscheck_raw(ida_ws: dict, ghidra_ws: dict) -> tuple[dict, dict]:
    """Read both raw inventories and return ``(crosscheck, ida_meta)``."""
    ida_meta, ida_fns = read_raw(ida_ws["raw"])
    ghidra_meta, ghidra_fns = read_raw(ghidra_ws["raw"])
    return crosscheck(ida_meta, ida_fns, ghidra_meta, ghidra_fns), ida_meta


def run_module(
    binary: Path,
    out_root: Path,
    providers: list[str],
    runners: dict,
    *,
    tool_version: str,
    force: bool = False,
    strict: bool = False,
) -> dict:
    """Dump one module for the requested providers and publish each tree.

    Providers run in a fixed order (IDA first, then Ghidra). All providers are
    assembled into per-provider ``.tmp-<pid>`` workspaces before any destination
    is touched, so a failure in any provider or in the cross-check leaves an
    existing dump untouched. When both IDA and Ghidra ran, the cross-check is
    written into both trees; a ``ghidra_only`` result re-runs IDA with
    ``--also`` hints once. A gap that remains after the retry is recorded as a
    warning in the result and each manifest and the dump is still published;
    ``strict=True`` makes it fatal instead.
    """
    binary = Path(binary)
    out_root = Path(out_root)
    stem = binary.stem

    requested = list(providers)
    ordered = [p for p in _PROVIDER_ORDER if p in requested]
    ordered += [p for p in sorted(requested) if p not in _PROVIDER_ORDER]
    if not ordered:
        raise ValueError("no providers requested")

    missing = [p for p in ordered if p not in runners]
    if missing:
        raise ValueError(f"no runner for provider(s): {', '.join(missing)}")

    if not force:
        if all(
            should_skip(out_root / p / stem, binary, tool_version, ordered)
            for p in ordered
        ):
            return {
                "module": stem,
                "binary": binary.name,
                "status": "skipped",
                "providers": ordered,
                "crosscheck": None,
                "warnings": [],
                "manifests": {},
            }

    workspaces: dict[str, dict] = {}
    for p in ordered:
        provider_dir = out_root / p
        provider_dir.mkdir(parents=True, exist_ok=True)
        # A unique directory per module and provider: two modules dumped in
        # parallel share the process id, so a pid-only name would clobber one
        # module's raw output with the other's.
        tmp = Path(
            tempfile.mkdtemp(
                prefix=f".tmp-{os.getpid()}-", dir=provider_dir
            )
        )
        workspaces[p] = {
            "provider_dir": provider_dir,
            "tmp": tmp,
            "raw": tmp / "raw",
            "tree": tmp / "tree",
        }

    logs: dict[str, str] = {p: "" for p in ordered}
    try:
        for p in ordered:
            ws = workspaces[p]
            logs[p] = runners[p](binary, ws["raw"], None) or ""
            assemble_module(
                ws["raw"],
                ws["tree"],
                tool_version=tool_version,
                strict_pseudo=strict,
                module=stem,
            )

        crosscheck_result: dict | None = None
        warnings: list[str] = []
        if "ida" in requested and "ghidra" in requested:
            crosscheck_result, ida_meta = _crosscheck_raw(
                workspaces["ida"], workspaces["ghidra"]
            )
            if crosscheck_result["ghidra_only"]:
                hints = [
                    (
                        int(entry["address"], 16),
                        int(entry.get("size", 0)),
                    )
                    for entry in crosscheck_result["ghidra_only"]
                ]
                retry_log = runners["ida"](
                    binary, workspaces["ida"]["raw"], hints
                ) or ""
                logs["ida"] = (
                    logs["ida"] + "\n--- --also retry ---\n" + retry_log
                ).strip("\n")
                assemble_module(
                    workspaces["ida"]["raw"],
                    workspaces["ida"]["tree"],
                    tool_version=tool_version,
                    strict_pseudo=strict,
                    module=stem,
                )
                crosscheck_result, ida_meta = _crosscheck_raw(
                    workspaces["ida"], workspaces["ghidra"]
                )
            if not crosscheck_result["ok"]:
                message = (
                    f"crosscheck incomplete: "
                    f"{len(crosscheck_result['ghidra_only'])} ghidra_only / "
                    f"{len(crosscheck_result['unclassified'])} unclassified "
                    "(see crosscheck.json)"
                )
                if strict:
                    raise RuntimeError(f"module {stem}: {message}")
                warnings.append(message)

        recognized_counts: dict[str, int] = {}
        for p in ordered:
            p_meta, _ = read_raw(workspaces[p]["raw"])
            recognized_counts[p] = len(p_meta.get("recognized", []))

        # analysis.log and the cross-check (when present) land in every tree.
        for p in ordered:
            ws = workspaces[p]
            (ws["tree"] / "analysis.log").write_text(
                logs[p], encoding="utf-8", newline="\n"
            )
        if crosscheck_result is not None:
            for p in ordered:
                write_json(
                    workspaces[p]["tree"] / "crosscheck.json", crosscheck_result
                )

        manifests = {}
        for p in ordered:
            manifests[p] = _finalize_manifest(
                workspaces[p]["tree"],
                ordered,
                crosscheck_result,
                recognized_counts[p],
                warnings,
            )

        publish_many(
            [
                (workspaces[p]["tree"], out_root / p / stem)
                for p in ordered
            ]
        )

        return {
            "module": stem,
            "binary": binary.name,
            "status": "ok",
            "providers": ordered,
            "crosscheck": crosscheck_result,
            "warnings": warnings,
            "manifests": manifests,
        }
    finally:
        for p in ordered:
            shutil.rmtree(workspaces[p]["tmp"], ignore_errors=True)
