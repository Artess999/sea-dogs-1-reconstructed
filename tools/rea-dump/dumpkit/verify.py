"""Acceptance checks for an assembled module dump tree.

:func:`verify_module` is the gate that decides whether one provider's dump is
trustworthy. It is read-only: it never modifies a dump. The checks, in order:

* ``manifest`` — the ``manifest.json`` counts match the files on disk and there
  are no ``asm_errors``.
* ``pseudocode`` — a decompiler failure is recorded (``<ADDR>.c.error.txt``)
  and reported as informational; it does not fail the module.  Hex-Rays cannot
  decompile the x87 CRT math helpers statically linked into the Debug build
  (``_cos``/``_sin``/``_sqrt``/``__math_exit``/``__check_range_exit``), so a
  failed decompilation is a known analyser limit, never a silent empty ``.c``.
  The completeness gate is ``coverage`` and ``crosscheck``.
* ``procedures`` — every ``procedures.json`` entry has ``asm/<ADDR>.asm`` and
  either ``pseudocode/functions/<ADDR>.c`` or ``<ADDR>.c.error.txt``, and the
  asm listing has ``0x``-prefixed instruction lines.
* ``coverage`` — IDA only: ``coverage.json.after.unexplained`` must be empty.
  Ghidra's gaps are informational and the check is skipped.
* ``crosscheck`` — ``crosscheck.json.ok`` must be true; a missing crosscheck is
  skipped unless ``require_both``.
* ``order`` — IDA only: ``order.ref_functions`` returns the same count as
  ``procedures.json`` and at least one function has a non-empty ``files`` set.
  Ghidra is skipped (its analysis can miss the only ``.cpp``-referencing body).
* ``baseline`` — only ``SCRIPT_LIBRIARY``/IDA: at least 184 procedures and a
  body at ``0x100012B0``.

The provider for the provider-specific checks is ``manifest["provider"]["id"]``,
falling back to the parent directory name.
"""

from __future__ import annotations

import argparse
import csv
import json
import sys
from dataclasses import dataclass, replace
from pathlib import Path

#: Repository root (``tools/rea-dump/dumpkit/verify.py`` -> parents[3]).
_REPO_ROOT = Path(__file__).resolve().parents[3]
#: Directory containing ``order.py``, added to ``sys.path`` lazily.
_RECON_DIR = _REPO_ROOT / "tools" / "recon"

#: Baseline thresholds for the ``SCRIPT_LIBRIARY`` IDA dump.
_BASELINE_MODULE = "SCRIPT_LIBRIARY"
_BASELINE_MIN_PROCEDURES = 184
_BASELINE_ADDR = "0x100012b0"


@dataclass(frozen=True)
class Check:
    """One acceptance check result."""

    name: str
    ok: bool
    detail: str
    skipped: bool = False
    label: str = ""


def _read_json(path: Path):
    """Read a JSON file, raising a clear error on absence or bad content."""
    return json.loads(Path(path).read_text(encoding="utf-8"))


def _provider(module_dir: Path, manifest: dict) -> str:
    """Return the provider id from the manifest, else the parent dir name.

    The id is lower-cased so every downstream ``provider == "ida"`` comparison
    is case-insensitive regardless of manifest or directory spelling.
    """
    value = (manifest.get("provider") or {}).get("id")
    if value:
        return str(value).lower()
    return module_dir.parent.name.lower()


def _load_procedures(module_dir: Path) -> tuple[list | None, str | None]:
    """Return ``(entries, error)`` for ``procedures.json``.

    ``error`` is a non-``None`` failure description when the file is unreadable
    or the document is not a JSON list; the entries are returned verbatim
    otherwise (callers validate each entry).
    """
    try:
        procedures = _read_json(module_dir / "procedures.json")
    except Exception as exc:  # noqa: BLE001 - any read error is a failure
        return None, f"cannot read procedures.json: {exc}"
    if not isinstance(procedures, list):
        return None, (
            f"procedures.json is not a list (got {type(procedures).__name__})"
        )
    return procedures, None


def _files_under(directory: Path, pattern: str) -> list[Path]:
    if not directory.is_dir():
        return []
    return list(directory.glob(pattern))


def _check_manifest(module_dir: Path, manifest: dict) -> Check:
    """Verify the manifest counts against the files on disk."""
    counts = manifest.get("counts") or {}
    problems: list[str] = []

    procedures, err = _load_procedures(module_dir)
    if err:
        return Check("manifest", False, err)

    expected = {
        "procedures": len(procedures),
        "asm_files": len(_files_under(module_dir / "asm", "*.asm")),
        "pseudocode_files": len(
            _files_under(module_dir / "pseudocode" / "functions", "*.c")
        ),
        "pseudocode_failed": len(
            _files_under(module_dir / "pseudocode" / "functions", "*.c.error.txt")
        ),
    }
    for field, actual in expected.items():
        declared = counts.get(field)
        if declared != actual:
            problems.append(f"{field}: manifest {declared} != disk {actual}")

    if counts.get("asm_errors", 0) != 0:
        problems.append(f"asm_errors: {counts.get('asm_errors')}")

    if problems:
        return Check("manifest", False, "; ".join(problems))
    return Check(
        "manifest",
        True,
        f"counts match disk ({len(procedures)} procedures)",
    )


def _check_pseudocode(module_dir: Path, provider: str) -> Check:
    """Decompiler failures are recorded and informational, never fatal.

    A function the decompiler could not handle still has its ``asm/<ADDR>.asm``
    and an explicit ``<ADDR>.c.error.txt``; the error is never silent.  Hex-Rays
    in particular cannot decompile the x87 CRT math helpers statically linked
    into the Debug build, so a non-zero ``failed`` count is reported rather than
    failing the module.
    """
    index_path = module_dir / "pseudocode" / "index.json"
    if not index_path.exists():
        return Check("pseudocode", False, "pseudocode/index.json missing")
    try:
        index = _read_json(index_path)
    except Exception as exc:  # noqa: BLE001
        return Check("pseudocode", False, f"cannot read pseudocode/index.json: {exc}")
    failed = (index.get("counts") or {}).get("failed", 0)
    if failed:
        return Check(
            "pseudocode",
            True,
            f"{failed} failed decompilation(s) recorded in .c.error.txt",
        )
    return Check("pseudocode", True, "all functions decompiled")


def _asm_has_instructions(asm_path: Path) -> bool:
    """True when the asm listing has at least one ``0xADDR:`` instruction line."""
    try:
        text = asm_path.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return False
    return any(line.lstrip().startswith("0x") for line in text.splitlines())


def _check_procedures(module_dir: Path) -> Check:
    """Every procedure has an asm listing and a pseudocode (or error) file."""
    procedures, err = _load_procedures(module_dir)
    if err:
        return Check("procedures", False, err)

    asm_dir = module_dir / "asm"
    functions_dir = module_dir / "pseudocode" / "functions"
    problems: list[str] = []

    for index, entry in enumerate(procedures):
        if not isinstance(entry, dict):
            problems.append(f"entry[{index}] is {type(entry).__name__}, not an object")
            continue
        if "addr" not in entry:
            problems.append(f"entry[{index}] missing 'addr'")
            continue
        addr = str(entry["addr"])
        stem = addr[2:].upper() if addr.startswith("0x") else addr.upper()
        asm_path = asm_dir / f"{stem}.asm"
        if not asm_path.exists():
            problems.append(f"missing asm/{stem}.asm")
        elif not _asm_has_instructions(asm_path):
            problems.append(f"no instructions: asm/{stem}.asm")
        if not (functions_dir / f"{stem}.c").exists() and not (
            functions_dir / f"{stem}.c.error.txt"
        ).exists():
            problems.append(f"missing pseudocode/functions/{stem}.c")

    if problems:
        return Check("procedures", False, "; ".join(problems))
    return Check(
        "procedures",
        True,
        f"{len(procedures)} procedure(s) have asm + pseudocode",
    )


def _accepted_entry(accepted: dict | None, module_name: str) -> dict | None:
    """Return the accepted-gap entry for *module_name*, case-insensitively."""
    if not accepted:
        return None
    for name, entry in (accepted.get("modules") or {}).items():
        if str(name).lower() == module_name.lower():
            return entry
    return None


def _check_coverage(
    module_dir: Path, provider: str, accepted: dict | None = None
) -> Check:
    """IDA only: no unexplained executable-section gaps remain."""
    if provider != "ida":
        return Check(
            "coverage",
            True,
            "skipped (ghidra gaps are informational)",
            skipped=True,
        )
    cov_path = module_dir / "coverage.json"
    if not cov_path.exists():
        return Check("coverage", False, "coverage.json missing")
    try:
        cov = _read_json(cov_path)
    except Exception as exc:  # noqa: BLE001
        return Check("coverage", False, f"cannot read coverage.json: {exc}")

    unexplained = (cov.get("after") or {}).get("unexplained") or []
    if unexplained:
        entry = _accepted_entry(accepted, module_dir.name)
        allowed = {
            str(address).lower()
            for address in (entry or {}).get("allow_unexplained", [])
        }
        extra = [
            address for address in unexplained
            if str(address).lower() not in allowed
        ]
        if not extra:
            reason = (entry or {}).get("reason") or "documented"
            return Check(
                "coverage",
                True,
                f"accepted: {reason} ({len(unexplained)} gap(s))",
            )
        return Check(
            "coverage",
            False,
            f"{len(extra)} unexplained gap(s): {', '.join(extra)}",
        )
    return Check("coverage", True, "no unexplained gaps")


def _check_crosscheck(module_dir: Path, require_both: bool) -> Check:
    """``crosscheck.json.ok`` must be true; absence is skipped unless required."""
    cc_path = module_dir / "crosscheck.json"
    if not cc_path.exists():
        if require_both:
            return Check("crosscheck", False, "crosscheck.json missing (required)")
        return Check("crosscheck", True, "skipped (no crosscheck.json)", skipped=True)
    try:
        cc = _read_json(cc_path)
    except Exception as exc:  # noqa: BLE001
        return Check("crosscheck", False, f"cannot read crosscheck.json: {exc}")
    if cc.get("ok") is True:
        return Check("crosscheck", True, "ok")
    return Check(
        "crosscheck",
        False,
        f"ghidra_only={len(cc.get('ghidra_only') or [])} "
        f"unclassified={len(cc.get('unclassified') or [])}",
    )


def _import_order():
    """Import ``tools/recon/order`` by adding ``tools/recon`` to ``sys.path``."""
    if str(_RECON_DIR) not in sys.path:
        sys.path.insert(0, str(_RECON_DIR))
    import order  # noqa: PLC0415 - imported lazily; requires the recon tree

    return order


def _check_order(module_dir: Path, provider: str) -> Check:
    """IDA only: the ref side of ``order.py`` loads and attributes units."""
    if provider != "ida":
        return Check("order", True, "skipped (ghidra: no unit attribution)", skipped=True)
    try:
        order = _import_order()
    except Exception as exc:  # noqa: BLE001
        return Check("order", False, f"cannot import order: {exc}")
    procedures, err = _load_procedures(module_dir)
    if err:
        return Check("order", False, err)
    try:
        ref = order.ref_functions(module_dir)
    except Exception as exc:  # noqa: BLE001
        return Check("order", False, f"ref_functions failed: {exc}")

    problems: list[str] = []
    if len(ref) != len(procedures):
        problems.append(
            f"ref_functions count {len(ref)} != procedures.json {len(procedures)}"
        )
    if not any(func.files for func in ref):
        problems.append("no function has a non-empty source-file set")

    if problems:
        return Check("order", False, "; ".join(problems))
    return Check(
        "order",
        True,
        f"{len(ref)} ref function(s), unit attribution present",
    )


def _check_baseline(module_dir: Path, module_name: str, provider: str) -> Check:
    """Only ``SCRIPT_LIBRIARY``/IDA: enforce the known-good baseline."""
    if module_name.upper() != _BASELINE_MODULE or provider != "ida":
        return Check(
            "baseline",
            True,
            "skipped (not SCRIPT_LIBRIARY IDA)",
            skipped=True,
        )
    procedures, err = _load_procedures(module_dir)
    if err:
        return Check("baseline", False, err)

    addresses: set[str] = set()
    malformed: list[str] = []
    for index, entry in enumerate(procedures):
        if not isinstance(entry, dict):
            malformed.append(f"entry[{index}] is {type(entry).__name__}, not an object")
            continue
        if "addr" not in entry:
            malformed.append(f"entry[{index}] missing 'addr'")
            continue
        addresses.add(str(entry["addr"]).lower())

    if malformed:
        return Check("baseline", False, "; ".join(malformed))

    problems: list[str] = []
    if len(procedures) < _BASELINE_MIN_PROCEDURES:
        problems.append(
            f"{len(procedures)} procedures < baseline {_BASELINE_MIN_PROCEDURES}"
        )
    if _BASELINE_ADDR not in addresses:
        problems.append(f"{_BASELINE_ADDR} not present")

    if problems:
        return Check("baseline", False, "; ".join(problems))
    return Check(
        "baseline",
        True,
        f"{len(procedures)} procedures, {_BASELINE_ADDR} present",
    )


def verify_module(
    module_dir: Path,
    *,
    require_both: bool = False,
    accepted: dict | None = None,
) -> list[Check]:
    """Run every acceptance check against one provider's module tree.

    ``module_dir`` is the provider-specific tree (e.g. ``ref/rea/ida/Module``).
    Returns the checks in a fixed order; a check with ``ok is False`` and
    ``skipped is False`` is a gate failure.
    """
    module_dir = Path(module_dir)
    module_name = module_dir.name

    manifest_path = module_dir / "manifest.json"
    if not manifest_path.exists():
        return [Check("manifest", False, "manifest.json missing")]

    try:
        manifest = _read_json(manifest_path)
    except Exception as exc:  # noqa: BLE001
        return [Check("manifest", False, f"cannot read manifest.json: {exc}")]

    provider = _provider(module_dir, manifest)

    return [
        _check_manifest(module_dir, manifest),
        _check_pseudocode(module_dir, provider),
        _check_procedures(module_dir),
        _check_coverage(module_dir, provider, accepted),
        _check_crosscheck(module_dir, require_both),
        _check_order(module_dir, provider),
        _check_baseline(module_dir, module_name, provider),
    ]


def _provider_dir(ref_root: Path, provider: str, module: str) -> Path | None:
    """Return ``<ref_root>/<provider>/<module>``, case-insensitive, or ``None``."""
    base = ref_root / provider
    direct = base / module
    if direct.is_dir():
        return direct
    if not base.is_dir():
        return None
    for child in base.iterdir():
        if child.is_dir() and child.name.lower() == module.lower():
            return child
    return None


def _exact_modules(csv_path: Path) -> list[str]:
    """Return module names whose ``reports/current.csv`` verdict is ``exact``."""
    modules: list[str] = []
    with csv_path.open(newline="", encoding="utf-8") as handle:
        for row in csv.DictReader(handle):
            if row.get("verdict") == "exact" and row.get("module"):
                modules.append(row["module"])
    return modules


def _render_checks(label: str, checks: list[Check]) -> None:
    """Print one provider's per-check results."""
    print(label)
    for check in checks:
        if check.skipped:
            mark = "[skip]"
        elif check.ok:
            mark = "[ok]  "
        else:
            mark = "[FAIL]"
        print(f"  {mark} {check.name:<11} {check.detail}")


def _render_grouped(checks: list[Check]) -> None:
    """Render checks grouped by their label, preserving first-seen order."""
    groups: dict[str, list[Check]] = {}
    for check in checks:
        groups.setdefault(check.label or "dump", []).append(check)
    for label, group in groups.items():
        _render_checks(label, group)


def _all_pass(checks: list[Check]) -> bool:
    """True when no check is a non-skipped failure."""
    return all(check.ok or check.skipped for check in checks)


def _expected_targets(bin_roots: list[Path]) -> list[str]:
    """Return the module stems present in the reference binary roots."""
    stems: list[str] = []
    seen: set[str] = set()
    for root in bin_roots:
        root = Path(root)
        modules = root / "Modules"
        if modules.is_dir():
            for path in sorted(modules.iterdir(), key=lambda item: item.name.lower()):
                if path.suffix.lower() != ".dll":
                    continue
                if path.stem.lower() not in seen:
                    seen.add(path.stem.lower())
                    stems.append(path.stem)
        for name in ("ENGINE.exe", "ENGINE.EXE"):
            engine = root / name
            if engine.is_file():
                if engine.stem.lower() not in seen:
                    seen.add(engine.stem.lower())
                    stems.append(engine.stem)
                break
    return stems


def verify_targets(
    rea_root: Path,
    bin_roots: list[Path],
    *,
    require_both: bool = False,
    require_targets: bool = False,
    accepted: dict | None = None,
) -> list[Check]:
    """Verify every provider/module directory, optionally requiring targets."""
    rea_root = Path(rea_root)
    checks: list[Check] = []
    present: dict[str, set[str]] = {"ida": set(), "ghidra": set()}

    for provider in ("ida", "ghidra"):
        base = rea_root / provider
        if not base.is_dir():
            continue
        for module_dir in sorted(base.iterdir(), key=lambda item: item.name.lower()):
            if not module_dir.is_dir() or module_dir.name.startswith("."):
                continue
            present[provider].add(module_dir.name.lower())
            for check in verify_module(
                module_dir, require_both=require_both, accepted=accepted
            ):
                checks.append(replace(check, label=f"{provider}/{module_dir.name}"))

    if require_targets:
        for stem in _expected_targets(bin_roots):
            if stem.lower() not in present["ida"]:
                checks.append(
                    Check(
                        "target",
                        False,
                        f"{stem} has no IDA dump",
                        label=f"ida/{stem}",
                    )
                )
            if require_both and stem.lower() not in present["ghidra"]:
                checks.append(
                    Check(
                        "target",
                        False,
                        f"{stem} has no Ghidra dump",
                        label=f"ghidra/{stem}",
                    )
                )

    return checks


def main(argv: list[str] | None = None) -> int:
    """CLI entry point: verify a module, or every exact module, and exit 0/1."""
    parser = argparse.ArgumentParser(
        prog="verify.py",
        description="Acceptance-check an assembled module dump tree.",
    )
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--module", help="module to verify (e.g. SCRIPT_LIBRIARY)")
    mode.add_argument(
        "--all-exact",
        action="store_true",
        help="verify every module whose reports/current.csv verdict is exact",
    )
    mode.add_argument(
        "--all",
        action="store_true",
        help="verify every provider/module directory under --ref-root",
    )
    parser.add_argument(
        "--ref-root",
        type=Path,
        default=_REPO_ROOT / "ref" / "rea",
        help="root of ida/ and ghidra/ trees (default: ref/rea)",
    )
    parser.add_argument(
        "--require-both",
        action="store_true",
        help="make a missing provider or crosscheck a failure",
    )
    parser.add_argument(
        "--require-targets",
        action="store_true",
        help="fail when a ref binary has no dump (use with --all)",
    )
    parser.add_argument(
        "--bin-root",
        action="append",
        default=[],
        help="reference binary root (repeatable; default: repo ref/)",
    )
    parser.add_argument(
        "--accepted",
        type=Path,
        default=_REPO_ROOT / "tools" / "rea-dump" / "dump-accepted.json",
        help="documented gap exceptions (default: tools/rea-dump/dump-accepted.json)",
    )
    args = parser.parse_args(argv)

    if not args.module and not args.all_exact and not args.all:
        parser.error("one of --module, --all-exact or --all is required")

    accepted: dict | None = None
    if args.accepted.is_file():
        try:
            accepted = _read_json(args.accepted)
        except Exception as exc:  # noqa: BLE001
            parser.error(f"cannot read {args.accepted}: {exc}")

    if args.all:
        bin_roots = [Path(root) for root in (args.bin_root or [_REPO_ROOT / "ref"])]
        checks = verify_targets(
            args.ref_root,
            bin_roots,
            require_both=args.require_both,
            require_targets=args.require_targets,
            accepted=accepted,
        )
        _render_grouped(checks)
        return 0 if _all_pass(checks) else 1

    module_names = _exact_modules(_REPO_ROOT / "reports" / "current.csv") \
        if args.all_exact else [args.module]

    failed = False
    for module in module_names:
        for provider in ("ida", "ghidra"):
            module_dir = _provider_dir(args.ref_root, provider, module)
            if module_dir is None:
                if provider == "ghidra" and not args.require_both:
                    continue
                print(f"{provider}/{module}: no dump")
                failed = True
                continue
            checks = verify_module(
                module_dir,
                require_both=args.require_both,
                accepted=accepted,
            )
            _render_checks(f"{provider}/{module}", checks)
            if not _all_pass(checks):
                failed = True

    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
