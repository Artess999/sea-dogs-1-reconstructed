"""Read-only health check for the Sea Dogs 3 reconstruction workspace.

One command answers "what is broken on this machine right now?" for the things
that silently distort a reccmp round:

  * the ``d:\\work\\k3\\drive_v2`` junction, which concurrent farms re-point at
    their own worktree mid-round (the most expensive recurring failure);
  * the pinned VC7/PSDK/DX8 toolchain;
  * ``tools/recon/header_variants`` (per-module header variants and their
    project targets);
  * the generated ``ref_pdb_paths.json`` map;
  * the reccmp virtualenv and its console scripts;
  * the three reccmp YAML configs and their target agreement;
  * the analysis (debug) builds the comparison needs;
  * cp1251 source encoding and line-ending composition of tracked sources;
  * working-tree contamination measured sources would carry into a round;
  * report staleness against the analysis builds;
  * free disk space and over-long tracked paths.

The report groups checks under headings, marks each ``OK``/``WARN``/``FAIL``
with a short evidence path, and ends with a "what to do next" list.  Nothing is
built, fixed, cached or logged: the tool only reads files, runs ``git ls-files``
/ ``git status --no-optional-locks`` and stats paths.

    python tools/recon/doctor.py                 # human report
    python tools/recon/doctor.py --json          # machine summary
    python tools/recon/doctor.py --quick         # skip sources + analysis builds
    python tools/recon/doctor.py --strict        # WARN also exits 1

Exit codes: 0 when no check FAILed, 1 when any FAILed (or any WARN with
``--strict``), 2 for a bad ``--root``.

YAML is read with PyYAML when importable (the repo venv has it) and with a
minimal indentation reader otherwise, so the tool stays stdlib-only.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import stat
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

OK = "OK"
WARN = "WARN"
FAIL = "FAIL"

CANONICAL_JUNCTION = r"d:\work\k3\drive_v2"
PROJECT_YML = "reccmp-project.yml"
BUILD_YML = "reccmp-build.yml"
USER_YML = "reccmp-user.yml"
CONFIG_NAMES = (PROJECT_YML, BUILD_YML, USER_YML)
VARIANTS_DIR = "tools/recon/header_variants"
VARIANTS_JSON = "variants.json"
PDB_MAP = "tools/recon/ref_pdb_paths.json"
REPORTS_DIR = "reports/reccmp"
SOURCE_TREE = "k3_source"
SOURCE_EXTS = {".cpp", ".h"}
SKIP_SOURCE_PARTS = {"BUILD", "TOOLCHAIN"}

GROUPS = [
    ("build-root", "Build root"),
    ("toolchain", "Toolchain"),
    ("headers", "Header variants"),
    ("pdb", "Reference PDB map"),
    ("reccmp", "reccmp toolchain"),
    ("configs", "reccmp configs"),
    ("builds", "Analysis builds"),
    ("sources", "Source hygiene"),
    ("worktree", "Working tree"),
    ("reports", "Reports"),
    ("disk", "Disk and paths"),
]

BOM_UTF8 = b"\xef\xbb\xbf"
BOM_UTF16 = (b"\xff\xfe", b"\xfe\xff")
GIGABYTE = 1_000_000_000


@dataclass
class Check:
    """One independently reported check."""

    id: str
    group: str
    status: str
    summary: str
    detail: str = ""
    advice: str = ""

    def as_dict(self) -> dict:
        return {
            "id": self.id,
            "group": self.group,
            "status": self.status,
            "summary": self.summary,
            "detail": self.detail,
        }


# --------------------------------------------------------------------------
# small helpers
# --------------------------------------------------------------------------


def _status(fails: list[str], warns: list[str]) -> str:
    if fails:
        return FAIL
    if warns:
        return WARN
    return OK


def _clip(items: list[str], limit: int = 10) -> list[str]:
    if len(items) <= limit:
        return list(items)
    return list(items[:limit]) + [f"... and {len(items) - limit} more"]


def _lines(*groups: list[str]) -> str:
    out: list[str] = []
    for group in groups:
        out.extend(line for line in group if line)
    return "\n".join(out)


def _targets(doc) -> dict:
    if isinstance(doc, dict) and isinstance(doc.get("targets"), dict):
        return doc["targets"]
    return {}


def _target_names(doc) -> set[str]:
    return set(_targets(doc))


def _find_key(mapping: dict, name: str) -> str | None:
    for key in mapping:
        if key.casefold() == name.casefold():
            return key
    return None


def _norm(path: str) -> str:
    """Case-insensitive full-path key (Windows drives are case-insensitive)."""
    return os.path.normcase(os.path.normpath(os.path.abspath(path))).casefold()


def _is_reparse_point(path: str) -> bool:
    try:
        info = os.lstat(path)
    except OSError:
        return False
    attributes = getattr(info, "st_file_attributes", 0)
    return bool(attributes & getattr(stat, "FILE_ATTRIBUTE_REPARSE_POINT", 0x400))


def _final_path(path: str) -> str | None:
    """Resolve a reparse point through GetFinalPathNameByHandleW (Windows)."""
    if os.name != "nt":
        return None
    try:
        import ctypes
        from ctypes import wintypes
    except Exception:  # pragma: no cover - a broken ctypes install
        return None
    handle = None
    try:
        kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
        create = kernel32.CreateFileW
        create.restype = wintypes.HANDLE
        create.argtypes = [
            wintypes.LPCWSTR,
            wintypes.DWORD,
            wintypes.DWORD,
            wintypes.LPVOID,
            wintypes.DWORD,
            wintypes.DWORD,
            wintypes.HANDLE,
        ]
        get_final = kernel32.GetFinalPathNameByHandleW
        get_final.restype = wintypes.DWORD
        get_final.argtypes = [
            wintypes.HANDLE,
            wintypes.LPWSTR,
            wintypes.DWORD,
            wintypes.DWORD,
        ]
        handle = create(path, 0, 0x00000007, None, 3, 0x02000000, None)
        if not handle or int(handle) in (-1, 0xFFFFFFFFFFFFFFFF):
            return None
        buffer = ctypes.create_unicode_buffer(32768)
        length = get_final(handle, buffer, len(buffer), 0)
        if not length or length >= len(buffer):
            return None
        value = buffer.value
    except Exception:  # pragma: no cover - defensive: any ctypes failure
        return None
    finally:
        if handle:
            try:
                ctypes.windll.kernel32.CloseHandle(handle)
            except Exception:  # pragma: no cover
                pass
    if value.startswith("\\\\?\\UNC\\"):
        value = "\\\\" + value[8:]
    elif value.startswith("\\\\?\\"):
        value = value[4:]
    return value or None


def resolve_path(path: str) -> str:
    """Best-effort final path: junctions, symlinks, subst and 8.3 names."""
    absolute = os.path.abspath(path)
    try:
        resolved = os.path.realpath(absolute)
    except OSError:
        resolved = absolute
    if _norm(resolved) == _norm(absolute) and _is_reparse_point(absolute):
        final = _final_path(absolute)
        if final:
            resolved = final
    return resolved


def _git(root: Path, *args: str) -> bytes | None:
    """Run git read-only; ``--no-optional-locks`` keeps the index untouched."""
    try:
        proc = subprocess.run(
            ["git", "--no-optional-locks", *args],
            cwd=str(root),
            capture_output=True,
        )
    except OSError:
        return None
    if proc.returncode != 0:
        return None
    return proc.stdout


def _git_ls_files(root: Path, *pathspec: str) -> list[str] | None:
    output = _git(root, "ls-files", "-z", *pathspec)
    if output is None:
        return None
    return [os.fsdecode(chunk) for chunk in output.split(b"\0") if chunk]


# --------------------------------------------------------------------------
# YAML (PyYAML when importable, minimal reader otherwise)
# --------------------------------------------------------------------------


def _strip_comment(line: str) -> str:
    quote = ""
    for index, char in enumerate(line):
        if quote:
            if char == quote:
                quote = ""
        elif char in "\"'":
            quote = char
        elif char == "#" and (index == 0 or line[index - 1] in " \t"):
            return line[:index]
    return line


def _scalar(value: str):
    value = value.strip()
    if len(value) >= 2 and value[0] == value[-1] and value[0] in "\"'":
        return value[1:-1]
    if value == "[]":
        return []
    if value == "{}":
        return {}
    return value


def _mini_yaml(text: str):
    """Indentation reader for the flat mappings/lists used by reccmp YAMLs."""
    rows: list[tuple[int, str]] = []
    for raw in text.splitlines():
        line = _strip_comment(raw).rstrip()
        if not line.strip():
            continue
        indent = len(line) - len(line.lstrip(" "))
        rows.append((indent, line.strip()))
    if not rows:
        return {}
    value, _index = _parse_yaml_block(rows, 0, rows[0][0])
    return value


def _parse_yaml_block(rows: list[tuple[int, str]], index: int, indent: int):
    if rows[index][1].startswith("- "):
        items = []
        while (
            index < len(rows)
            and rows[index][0] == indent
            and rows[index][1].startswith("- ")
        ):
            items.append(_scalar(rows[index][1][2:]))
            index += 1
        return items, index

    mapping: dict = {}
    while index < len(rows) and rows[index][0] == indent:
        content = rows[index][1]
        if content.startswith("- "):
            break
        key, separator, rest = content.partition(":")
        if not separator:
            raise ValueError(f"not a mapping entry: {content!r}")
        key = key.strip()
        index += 1
        if rest.strip():
            mapping[key] = _scalar(rest)
        elif index < len(rows) and rows[index][0] > indent:
            mapping[key], index = _parse_yaml_block(rows, index, rows[index][0])
        else:
            mapping[key] = None
    return mapping, index


def load_yaml(text: str):
    """Parse YAML with PyYAML if present, else with :func:`_mini_yaml`."""
    try:
        import yaml  # type: ignore
    except ImportError:
        return _mini_yaml(text)
    return yaml.safe_load(text)


def load_configs(root: Path) -> tuple[dict[str, object], dict[str, str]]:
    configs: dict[str, object] = {}
    errors: dict[str, str] = {}
    for name in CONFIG_NAMES:
        path = root / name
        try:
            text = path.read_text(encoding="utf-8")
        except (OSError, UnicodeError, ValueError) as exc:
            # A cp1251/UTF-16 config is an undecodable file, not a crash.
            errors[name] = f"cannot read {path}: {exc}"
            configs[name] = None
            continue
        try:
            configs[name] = load_yaml(text)
        except Exception as exc:  # yaml.YAMLError or ValueError
            errors[name] = str(exc).splitlines()[0] if str(exc) else type(exc).__name__
            configs[name] = None
    return configs, errors


# --------------------------------------------------------------------------
# 1. canonical build-root junction
# --------------------------------------------------------------------------


def check_build_root(root: Path, canonical: str = CANONICAL_JUNCTION) -> Check:
    expected = root / SOURCE_TREE
    # root/k3_source may itself be a junction/symlink (a farm worktree is), so
    # compare against its resolved target, not the literal path.
    expected_target = resolve_path(str(expected))
    if not os.path.exists(canonical):
        if os.path.lexists(canonical):
            return Check(
                "build-root.junction",
                "build-root",
                FAIL,
                f"{canonical} is a dangling junction; its target is gone "
                f"(expected {expected})",
                f"expected target: {expected}",
                "cmd /c rmdir "
                f'"{canonical}" && cmd /c mklink /J "{canonical}" "{expected}"',
            )
        return Check(
            "build-root.junction",
            "build-root",
            FAIL,
            f"{canonical} is missing; expected a junction to {expected}",
            f"expected target: {expected}",
            "cmd /c mklink /J "
            f'"{canonical}" "{expected}"',
        )

    target = resolve_path(canonical)
    if not os.path.isdir(canonical):
        return Check(
            "build-root.junction",
            "build-root",
            FAIL,
            f"{canonical} is not a directory (resolves to {target})",
            f"expected target: {expected}",
            "remove the file and re-create the junction to k3_source",
        )
    if _norm(target) != _norm(expected_target):
        return Check(
            "build-root.junction",
            "build-root",
            FAIL,
            f"{canonical} -> {target} (expected {expected})",
            _lines(
                ["another worktree or farm currently owns the junction"],
                [f"expected target: {expected}"],
                [f"resolved target: {expected_target}"]
                if _norm(expected_target) != _norm(str(expected))
                else [],
            ),
            "re-point it: cmd /c rmdir "
            f'"{canonical}" && cmd /c mklink /J "{canonical}" "{expected}"',
        )
    return Check(
        "build-root.junction",
        "build-root",
        OK,
        f"{canonical} -> {target}",
        f"expected target: {expected}",
    )


# --------------------------------------------------------------------------
# 2. toolchain
# --------------------------------------------------------------------------


def check_toolchain(root: Path) -> list[Check]:
    toolchain = root / SOURCE_TREE / "TOOLCHAIN"
    bins = ["cl.exe", "link.exe", "rc.exe"]
    missing_bins = [name for name in bins if not (toolchain / "VC7" / "bin" / name).is_file()]
    vc7 = Check(
        "toolchain.vc7",
        "toolchain",
        FAIL if missing_bins else OK,
        (
            f"{toolchain / 'VC7' / 'bin'}: missing {', '.join(missing_bins)}"
            if missing_bins
            else f"{toolchain / 'VC7' / 'bin'}: cl.exe, link.exe, rc.exe present"
        ),
        _lines([f"missing: {name}" for name in missing_bins]),
        "restore the pinned VC7 tool tree under k3_source/TOOLCHAIN "
        "(see k3_source/BUILDING.md); a newer MSVC changes the bytes",
    )

    psdk_header = toolchain / "PSDK" / "Include" / "windows.h"
    psdk = Check(
        "toolchain.psdk",
        "toolchain",
        OK if psdk_header.is_file() else FAIL,
        f"{psdk_header}: {'present' if psdk_header.is_file() else 'missing'}",
        "",
        "restore TOOLCHAIN/PSDK/Include/windows.h",
    )

    dx8_header = toolchain / "DX81SDK" / "include" / "d3d8.h"
    dx8 = Check(
        "toolchain.dx8",
        "toolchain",
        OK if dx8_header.is_file() else FAIL,
        f"{dx8_header}: {'present' if dx8_header.is_file() else 'missing'}",
        "",
        "restore TOOLCHAIN/DX81SDK/include/d3d8.h",
    )
    return [vc7, psdk, dx8]


# --------------------------------------------------------------------------
# 3. header variants
# --------------------------------------------------------------------------


def check_variants(root: Path, project_targets: set[str]) -> list[Check]:
    directory = root / VARIANTS_DIR
    path = directory / VARIANTS_JSON
    try:
        document = json.loads(path.read_text(encoding="utf-8"))
    except OSError as exc:
        fail = Check(
            "headers.variants",
            "headers",
            FAIL,
            f"{path}: cannot read",
            str(exc),
            "restore tools/recon/header_variants/variants.json",
        )
        return [fail]
    except ValueError as exc:
        fail = Check(
            "headers.variants",
            "headers",
            FAIL,
            f"{path}: invalid JSON",
            str(exc),
            "fix the JSON in variants.json",
        )
        return [fail]

    headers = document.get("headers") if isinstance(document, dict) else None
    if not isinstance(headers, list) or not headers:
        fail = Check(
            "headers.variants",
            "headers",
            FAIL,
            f"{path}: no 'headers' list",
            "expected a non-empty 'headers' array",
            "regenerate variants.json",
        )
        return [fail]

    fails: list[str] = []
    referenced: set[str] = set()
    assignments = 0
    variant_files = 0

    for entry in headers:
        if not isinstance(entry, dict):
            fails.append("entry is not an object")
            continue
        label = entry.get("canonical") or "?"
        variants = entry.get("variants")
        modules = entry.get("modules")
        if not isinstance(variants, dict) or not all(
            isinstance(key, str) and isinstance(value, str)
            for key, value in variants.items()
        ):
            fails.append(f"{label}: 'variants' must be a name -> filename object")
            continue
        if not isinstance(modules, dict) or not all(
            isinstance(key, str) and isinstance(value, str)
            for key, value in modules.items()
        ):
            fails.append(f"{label}: 'modules' must be a module -> variant object")
            continue
        for filename in variants.values():
            variant_files += 1
            header = directory / filename
            if not header.is_file():
                fails.append(f"{filename}: missing ({header})")
            elif header.stat().st_size == 0:
                fails.append(f"{filename}: empty")
        for module, variant in modules.items():
            assignments += 1
            if project_targets and module not in project_targets:
                fails.append(f"module {module}: not a target in {PROJECT_YML}")
            if variant not in variants:
                fails.append(f"module {module}: variant {variant!r} is not defined")
            else:
                referenced.add(variants[variant])

    on_disk = {item.name for item in directory.glob("*.h") if item.is_file()}
    unused = sorted(on_disk - referenced)
    warns = [f"unused variant file: {name}" for name in unused]

    status = _status(fails, warns)
    summary = (
        f"{len(headers)} headers, {variant_files} variant files, "
        f"{assignments} module assignments"
    )
    if fails:
        summary = f"{len(fails)} problem(s): " + summary
    elif unused:
        summary = (
            f"{len(unused)} unused variant file(s) "
            f"({', '.join(unused[:4])}): " + summary
        )
    return [
        Check(
            "headers.variants",
            "headers",
            status,
            summary,
            _lines(fails, warns),
            "restore the missing header or fix variants.json "
            "(module keys must be reccmp-project.yml targets)",
        )
    ]


# --------------------------------------------------------------------------
# 4. reference PDB path map
# --------------------------------------------------------------------------


def _is_absolute_source(value: str) -> bool:
    if re.match(r"^[A-Za-z]:[\\/]", value):
        return True
    return value.startswith("\\\\") or value.startswith("/")


def check_pdb_map(root: Path) -> Check:
    path = root / PDB_MAP
    try:
        document = json.loads(path.read_text(encoding="utf-8"))
    except OSError as exc:
        return Check(
            "pdb.paths",
            "pdb",
            FAIL,
            f"{path}: cannot read",
            str(exc),
            "regenerate tools/recon/ref_pdb_paths.json",
        )
    except ValueError as exc:
        return Check(
            "pdb.paths",
            "pdb",
            FAIL,
            f"{path}: invalid JSON",
            str(exc),
            "regenerate tools/recon/ref_pdb_paths.json",
        )

    modules = document.get("modules") if isinstance(document, dict) else None
    if not isinstance(modules, dict) or not modules:
        return Check(
            "pdb.paths",
            "pdb",
            FAIL,
            f"{path}: no modules",
            "the generated map must contain a non-empty 'modules' object",
            "regenerate tools/recon/ref_pdb_paths.json",
        )

    absolute = 0
    relative = 0
    for entry in modules.values():
        sources = entry.get("sources") if isinstance(entry, dict) else None
        for source in sources or []:
            if _is_absolute_source(str(source)):
                absolute += 1
            else:
                relative += 1

    generated = document.get("generated_from") if isinstance(document, dict) else None
    return Check(
        "pdb.paths",
        "pdb",
        OK,
        f"{path.name}: {len(modules)} modules, "
        f"{absolute} absolute / {relative} relative source paths",
        f"generated_from: {generated}" if generated else "",
    )


# --------------------------------------------------------------------------
# 5. reccmp toolchain
# --------------------------------------------------------------------------


def _find_console_script(venv: Path, name: str) -> str | None:
    for folder in ("Scripts", "bin"):
        for candidate in (venv / folder / f"{name}.exe", venv / folder / name):
            if candidate.is_file():
                return str(candidate)
    return shutil.which(name)


def check_reccmp_toolchain(root: Path) -> Check:
    venv = root / ".venv-reccmp"
    if not venv.is_dir():
        return Check(
            "reccmp.toolchain",
            "reccmp",
            FAIL,
            f"{venv}: missing",
            "",
            "create .venv-reccmp and install reccmp (see tools/reccmp/README.md)",
        )

    required = "reccmp-reccmp"
    optional = ["reccmp-datacmp", "reccmp-vtable", "reccmp-roadmap", "reccmp-verexp"]
    required_path = _find_console_script(venv, required)
    missing_optional = [
        name for name in optional if _find_console_script(venv, name) is None
    ]

    fails = [] if required_path else [f"{required}: not resolvable"]
    warns = [f"{name}: not resolvable" for name in missing_optional]
    status = _status(fails, warns)
    present = len(optional) - len(missing_optional) + (1 if required_path else 0)
    return Check(
        "reccmp.toolchain",
        "reccmp",
        status,
        f"{venv}: {present}/{len(optional) + 1} console scripts resolvable"
        + (f"; missing {required}" if not required_path else "")
        + (f"; optional missing: {', '.join(missing_optional)}" if missing_optional else ""),
        _lines(fails, warns),
        "recreate .venv-reccmp and reinstall the reccmp console scripts",
    )


# --------------------------------------------------------------------------
# 6. configs
# --------------------------------------------------------------------------


def check_configs(configs: dict[str, object], errors: dict[str, str]) -> Check:
    fails = [f"{name}: {errors[name]}" for name in CONFIG_NAMES if name in errors]
    sets = {name: _target_names(configs.get(name)) for name in CONFIG_NAMES}
    for name in CONFIG_NAMES:
        if name not in errors and not sets[name]:
            fails.append(f"{name}: no targets mapping")

    warns: list[str] = []
    known = [name for name in CONFIG_NAMES if sets[name]]
    if len(known) >= 2:
        union = set().union(*(sets[name] for name in known))
        for name in known:
            extra = sorted(sets[name] - sets[known[0]])
            missing = sorted(sets[known[0]] - sets[name])
            if extra:
                warns.append(f"{name}: only here: " + ", ".join(_clip(extra, 6)))
            if missing:
                warns.append(f"{name}: missing: " + ", ".join(_clip(missing, 6)))
        if len(union) != len(sets[known[0]]):
            warns.append(f"target sets disagree ({len(union)} distinct names)")

    summary = ", ".join(
        f"{name.replace('reccmp-', '').replace('.yml', '')} {len(sets[name])}"
        for name in CONFIG_NAMES
    )
    if fails:
        summary = f"{len(fails)} parse problem(s); {summary}"
    elif warns:
        summary = f"target sets disagree; {summary}"

    return Check(
        "configs.reccmp",
        "configs",
        _status(fails, warns),
        summary,
        _lines(fails, warns),
        "repair the YAML by hand: reccmp-project.yml is committed and the "
        "build/user files are local, with no generator today "
        "(see tools/reccmp/README.md, 'What reccmp needs')",
    )


# --------------------------------------------------------------------------
# 7. analysis builds
# --------------------------------------------------------------------------


def _resolve_config_path(root: Path, value: object) -> Path | None:
    if not value:
        return None
    path = Path(str(value))
    return path if path.is_absolute() else root / path


def check_builds(root: Path, build_doc) -> list[Check]:
    targets = _targets(build_doc)
    if not targets:
        return [
            Check(
                "builds.artifacts",
                "builds",
                FAIL,
                f"{BUILD_YML} has no targets mapping",
                "",
                "restore reccmp-build.yml (see tools/reccmp/README.md)",
            ),
            Check(
                "builds.engine",
                "builds",
                FAIL,
                "ENGINE target cannot be checked without reccmp-build.yml",
                "",
                "restore reccmp-build.yml",
            ),
        ]

    missing: list[str] = []
    for name, entry in targets.items():
        if not isinstance(entry, dict):
            missing.append(f"{name}: entry is not a mapping")
            continue
        for key, label in (("path", "binary"), ("pdb", "PDB")):
            path = _resolve_config_path(root, entry.get(key))
            if path is None:
                missing.append(f"{name}: {key} not set")
            elif not path.is_file():
                missing.append(f"{name}: {label} missing ({path})")

    artifacts = Check(
        "builds.artifacts",
        "builds",
        WARN if missing else OK,
        f"{len(targets)} targets, {len(missing)} missing artifact(s)"
        if missing
        else f"{len(targets)} targets, all binaries and PDBs present",
        _lines(_clip(missing)),
        "build the analysis (debug) targets for this machine "
        "(see tools/reccmp/README.md); missing builds are normal on a fresh clone",
    )

    engine_key = _find_key(targets, "ENGINE")
    if engine_key is None:
        engine = Check(
            "builds.engine",
            "builds",
            WARN,
            f"ENGINE target missing from {BUILD_YML}",
            "",
            "add the ENGINE target (it is ENGINE.EXE, not a DLL)",
        )
    else:
        entry = targets[engine_key] if isinstance(targets[engine_key], dict) else {}
        binary = _resolve_config_path(root, entry.get("path"))
        pdb = _resolve_config_path(root, entry.get("pdb"))
        fails = []
        if binary is None or binary.name.casefold() != "engine.exe":
            fails.append(f"ENGINE path: {binary.name if binary else 'not set'} (expected ENGINE.EXE)")
        if pdb is None or pdb.name.casefold() != "engine.pdb":
            fails.append(f"ENGINE pdb: {pdb.name if pdb else 'not set'} (expected ENGINE.pdb)")
        engine = Check(
            "builds.engine",
            "builds",
            FAIL if fails else OK,
            (
                "; ".join(fails)
                if fails
                else f"ENGINE -> {binary} (+ {pdb.name})"
            ),
            _lines(fails),
            "name the ENGINE analysis build ENGINE.EXE with ENGINE.pdb",
        )

    build_dir = root / SOURCE_TREE / "BUILD" / "reccmp"
    present: list[str] = []
    empty: list[str] = []
    for name in targets:
        ref = build_dir / name / "ref"
        if not ref.is_dir():
            continue
        if any(item.is_file() for item in ref.rglob("*")):
            present.append(name)
        else:
            empty.append(name)
    refs = Check(
        "builds.refs",
        "builds",
        WARN if empty else OK,
        (
            f"{len(present)} repaired ref dir(s)"
            + (f", {len(empty)} empty" if empty else "")
            + (f": {', '.join(_clip(present, 6))}" if present else " (none present)")
        ),
        _lines([f"empty ref dir: {build_dir / name / 'ref'}" for name in empty]),
        "fill or remove the empty repaired ref directory",
    )
    return [artifacts, engine, refs]


# --------------------------------------------------------------------------
# 8. source hygiene
# --------------------------------------------------------------------------


def _walk_sources(tree: Path) -> list[str]:
    found: list[str] = []
    for path in tree.rglob("*"):
        if not path.is_file():
            continue
        if path.suffix.casefold() not in SOURCE_EXTS:
            continue
        if SKIP_SOURCE_PARTS & {part.upper() for part in path.relative_to(tree).parts[:-1]}:
            continue
        found.append(f"{SOURCE_TREE}/{path.relative_to(tree).as_posix()}")
    return found


def tracked_sources(root: Path) -> list[str]:
    """Tracked k3_source C/C++ files, excluding BUILD/ and TOOLCHAIN/."""
    paths = _git_ls_files(root, SOURCE_TREE)
    if paths is None:
        paths = _walk_sources(root / SOURCE_TREE)
    selected: list[str] = []
    for rel in paths:
        rel = rel.replace("\\", "/")
        parts = rel.split("/")
        if Path(rel).suffix.casefold() not in SOURCE_EXTS:
            continue
        if SKIP_SOURCE_PARTS & {part.upper() for part in parts[:-1]}:
            continue
        selected.append(rel)
    return sorted(selected)


def _read_bytes(root: Path, rel: str) -> bytes:
    return (root / rel).read_bytes()


def check_source_encoding(root: Path, project_targets: set[str] | None = None) -> Check:
    paths = tracked_sources(root)
    if not paths:
        return Check(
            "sources.encoding",
            "sources",
            OK,
            f"no tracked C/C++ files under {SOURCE_TREE}",
            "",
        )

    undecodable: list[str] = []
    bom: list[str] = []
    for rel in paths:
        try:
            data = _read_bytes(root, rel)
        except OSError as exc:
            undecodable.append(f"{rel}: cannot read ({exc})")
            continue
        try:
            data.decode("cp1251")
        except UnicodeDecodeError as exc:
            window = data[max(0, exc.start - 2) : exc.start + 3]
            undecodable.append(f"{rel}: byte {exc.start} = {window!r}")
        if data.startswith(BOM_UTF8) or data.startswith(BOM_UTF16):
            bom.append(rel)

    fails = undecodable
    warns = [f"{rel}: byte-order mark" for rel in bom]
    status = _status(fails, warns)
    summary = (
        f"{len(paths)} files scanned; {len(undecodable)} undecodable, "
        f"{len(bom)} with BOM"
    )
    return Check(
        "sources.encoding",
        "sources",
        status,
        summary,
        _lines(_clip(undecodable), _clip(warns)),
        "re-save the listed files as cp1251 without BOM "
        "(tools/recon/edit1251.py); an editor wrote them as UTF-8",
    )


def _line_style(data: bytes) -> str:
    crlf = data.count(b"\r\n")
    lf = data.count(b"\n") - crlf
    if crlf and lf:
        return "mixed"
    if crlf:
        return "crlf"
    if lf:
        return "lf"
    return "none"


def _module_of(rel: str, target_by_folder: dict[str, str]) -> str | None:
    parts = rel.split("/")
    if len(parts) < 3 or parts[0] != SOURCE_TREE:
        return None
    return target_by_folder.get(parts[1].casefold())


def _majority(styles: list[str]) -> str | None:
    counts = {"crlf": styles.count("crlf"), "lf": styles.count("lf")}
    if not counts["crlf"] and not counts["lf"]:
        return None
    if counts["crlf"] >= counts["lf"]:
        return "crlf"
    return "lf"


def check_source_line_endings(
    root: Path, project_targets: set[str] | None = None
) -> Check:
    paths = tracked_sources(root)
    if not paths:
        return Check(
            "sources.line-endings",
            "sources",
            OK,
            f"no tracked C/C++ files under {SOURCE_TREE}",
            "",
        )

    target_by_folder = {
        name.casefold(): name for name in (project_targets or set())
    }
    styles: dict[str, str] = {}
    totals = {"crlf": 0, "lf": 0, "mixed": 0, "none": 0}
    for rel in paths:
        try:
            style = _line_style(_read_bytes(root, rel))
        except OSError:
            continue
        styles[rel] = style
        totals[style] += 1

    per_module: dict[str, list[str]] = {}
    for rel, style in styles.items():
        module = _module_of(rel, target_by_folder)
        if module is None:
            continue
        per_module.setdefault(module, []).append(rel)

    deviants: list[str] = []
    for module, files in per_module.items():
        majority = _majority([styles[rel] for rel in files])
        if majority is None:
            continue
        for rel in files:
            if styles[rel] in ("crlf", "lf") and styles[rel] != majority:
                deviants.append(
                    f"{rel}: {styles[rel]} vs module {module} majority {majority}"
                )

    summary = (
        f"{len(styles)} files: {totals['crlf']} CRLF, {totals['lf']} LF, "
        f"{totals['mixed']} mixed, {totals['none']} without newline; "
        f"{len(deviants)} differ from their module majority"
    )
    return Check(
        "sources.line-endings",
        "sources",
        OK,
        summary,
        _lines(_clip(sorted(deviants))),
        "no action: informational; some modules legitimately use LF",
    )


def check_source_hygiene(
    root: Path, project_targets: set[str] | None = None
) -> list[Check]:
    return [
        check_source_encoding(root, project_targets),
        check_source_line_endings(root, project_targets),
    ]


# --------------------------------------------------------------------------
# 9. working-tree contamination
# --------------------------------------------------------------------------


def check_worktree(root: Path) -> Check:
    output = _git(
        root,
        "status",
        "--porcelain",
        "--",
        SOURCE_TREE,
        "reccmp/annotations",
        PROJECT_YML,
        BUILD_YML,
        VARIANTS_DIR,
    )
    if output is None:
        return Check(
            "worktree.contamination",
            "worktree",
            OK,
            "git status unavailable; contamination not checked",
            "",
        )
    entries = [line for line in output.decode("utf-8", "replace").splitlines() if line.strip()]
    if not entries:
        return Check(
            "worktree.contamination",
            "worktree",
            OK,
            "measured paths are clean",
            "",
        )
    return Check(
        "worktree.contamination",
        "worktree",
        WARN,
        f"{len(entries)} dirty path(s) under measured sources",
        _lines(_clip(entries)),
        "commit or stash local edits before treating a measurement as accepted; "
        "rounds legitimately edit sources, so this is not a failure",
    )


# --------------------------------------------------------------------------
# 10. report freshness
# --------------------------------------------------------------------------


def check_reports(root: Path, build_doc) -> Check:
    targets = _targets(build_doc)
    reports = root / REPORTS_DIR
    if not targets:
        return Check(
            "reports.freshness",
            "reports",
            OK,
            f"no build targets to compare against {REPORTS_DIR}",
            "",
        )

    stale: list[str] = []
    missing = 0
    for name, entry in targets.items():
        report = reports / f"{name}.json"
        if not report.is_file():
            missing += 1
            continue
        binary = _resolve_config_path(
            root, entry.get("path") if isinstance(entry, dict) else None
        )
        if binary is None or not binary.is_file():
            continue
        if report.stat().st_mtime < binary.stat().st_mtime:
            stale.append(f"{name}: report older than {binary}")

    temp_reports = sorted(reports.glob("_tmp_*.json")) if reports.is_dir() else []
    warns = list(stale)
    if temp_reports:
        warns.append(
            f"{len(temp_reports)} stray _tmp_*.json file(s), e.g. "
            + ", ".join(item.name for item in temp_reports[:3])
        )

    summary = (
        f"{len(targets)} targets, {missing} without report, "
        f"{len(stale)} report(s) older than build"
    )
    if temp_reports:
        summary += f", {len(temp_reports)} stray _tmp_*.json"
    return Check(
        "reports.freshness",
        "reports",
        WARN if warns else OK,
        summary,
        _lines(_clip(stale), [
            f"stray: {item}" for item in temp_reports[:10]
        ]),
        "re-run the comparison after the build; delete stray _tmp_*.json",
    )


# --------------------------------------------------------------------------
# 11. disk and paths
# --------------------------------------------------------------------------


def check_disk_free(root: Path) -> Check:
    try:
        usage = shutil.disk_usage(str(root))
    except OSError as exc:
        return Check(
            "disk.free",
            "disk",
            WARN,
            f"cannot measure free space for {root}",
            str(exc),
        )
    free = usage.free / GIGABYTE
    if free < 1.0:
        status = FAIL
    elif free < 5.0:
        status = WARN
    else:
        status = OK
    return Check(
        "disk.free",
        "disk",
        status,
        f"{free:.1f} GB free on {Path(root).anchor or root}",
        f"total {usage.total / GIGABYTE:.1f} GB",
        "free space on the repo volume (builds and reports need room)",
    )


def check_path_lengths(root: Path, paths: list[str] | None = None) -> Check:
    if paths is None:
        paths = _git_ls_files(root)
    if paths is None:
        return Check(
            "disk.path-length",
            "disk",
            OK,
            "git ls-files unavailable; path length not checked",
            "",
        )
    if not paths:
        return Check(
            "disk.path-length",
            "disk",
            OK,
            "no tracked paths",
            "",
        )
    longest = max(paths, key=len)
    status = WARN if len(longest) >= 240 else OK
    return Check(
        "disk.path-length",
        "disk",
        status,
        f"longest tracked path: {len(longest)} chars",
        f"{longest}",
        "shorten deep paths before enabling or relying on long-path support",
    )


def check_disk(root: Path) -> list[Check]:
    return [check_disk_free(root), check_path_lengths(root)]


# --------------------------------------------------------------------------
# orchestration and output
# --------------------------------------------------------------------------


def collect(
    root: Path,
    quick: bool = False,
    canonical: str = CANONICAL_JUNCTION,
) -> list[Check]:
    configs, errors = load_configs(root)
    project_targets = _target_names(configs.get(PROJECT_YML))
    build_doc = configs.get(BUILD_YML)

    checks: list[Check] = [check_build_root(root, canonical)]
    checks.extend(check_toolchain(root))
    checks.extend(check_variants(root, project_targets))
    checks.append(check_pdb_map(root))
    checks.append(check_reccmp_toolchain(root))
    checks.append(check_configs(configs, errors))
    if not quick:
        checks.extend(check_builds(root, build_doc))
        checks.extend(check_source_hygiene(root, project_targets))
    checks.append(check_worktree(root))
    checks.append(check_reports(root, build_doc))
    checks.extend(check_disk(root))
    return checks


def summarize(checks: list[Check]) -> dict:
    counts = {OK: 0, WARN: 0, FAIL: 0}
    for check in checks:
        counts[check.status] += 1
    next_steps: list[str] = []
    for wanted in (FAIL, WARN):
        for check in checks:
            if check.status == wanted and check.advice and check.advice not in next_steps:
                next_steps.append(check.advice)
    return {
        "checks": [check.as_dict() for check in checks],
        "counts": {
            "ok": counts[OK],
            "warn": counts[WARN],
            "fail": counts[FAIL],
        },
        "next": next_steps[:6],
    }


def format_human(checks: list[Check], root: Path, canonical: str) -> str:
    lines = [
        "recon doctor - read-only health check (nothing here changes anything)",
        f"repo     {root}",
        f"junction {canonical}",
        "",
    ]
    for group_id, title in GROUPS:
        group_checks = [check for check in checks if check.group == group_id]
        if not group_checks:
            continue
        lines.append(title.upper())
        for check in group_checks:
            lines.append(f"  {check.status:<4} {check.id:<24} {check.summary}")
            for detail_line in check.detail.splitlines():
                lines.append(f"         {detail_line}")
        lines.append("")

    counts = {OK: 0, WARN: 0, FAIL: 0}
    for check in checks:
        counts[check.status] += 1
    lines.append(
        f"{counts[OK]} OK, {counts[WARN]} WARN, {counts[FAIL]} FAIL "
        f"({len(checks)} checks)"
    )

    report = summarize(checks)
    if report["next"]:
        lines.append("")
        lines.append("What to do next")
        for number, step in enumerate(report["next"], 1):
            lines.append(f"  {number}. {step}")
    return "\n".join(lines)


def exit_code(report: dict, strict: bool = False) -> int:
    counts = report["counts"]
    if counts["fail"]:
        return 1
    if strict and counts["warn"]:
        return 1
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Read-only health check for the reconstruction workspace."
    )
    parser.add_argument(
        "--root",
        type=Path,
        default=None,
        help="repository root (default: two levels above this file)",
    )
    parser.add_argument(
        "--json", action="store_true", help="print the machine summary as JSON"
    )
    parser.add_argument(
        "--quick",
        action="store_true",
        help="skip the source scan and analysis-build checks",
    )
    parser.add_argument(
        "--strict", action="store_true", help="exit 1 on WARN as well as FAIL"
    )
    parser.add_argument(
        "--junction",
        default=CANONICAL_JUNCTION,
        help=f"canonical build-root junction (default: {CANONICAL_JUNCTION})",
    )
    args = parser.parse_args(argv)

    root = (args.root or Path(__file__).resolve().parents[2]).resolve()
    if not root.is_dir():
        print(f"doctor: --root is not a directory: {root}", file=sys.stderr)
        return 2

    checks = collect(root, quick=args.quick, canonical=args.junction)
    report = summarize(checks)
    if args.json:
        print(json.dumps(report, ensure_ascii=False, indent=2, sort_keys=False))
    else:
        print(format_human(checks, root, args.junction))
    return exit_code(report, strict=args.strict)


if __name__ == "__main__":
    raise SystemExit(main())
