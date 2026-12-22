"""Read-only health check for the Sea Dogs 1 reconstruction workspace.

One command answers "what is broken on this machine right now?" without
building or modifying anything:

  * the VC6 toolchain under ``sd1_source/TOOLCHAIN``;
  * ``tools/recon/targets.json`` and the three reccmp YAML files;
  * the reccmp virtualenv and its console scripts;
  * the analysis builds and canonical reports;
  * UTF-8 source hygiene and line endings under ``sd1_source``;
  * working-tree contamination, report freshness, disk space and path lengths.

    python tools/recon/doctor.py                 # human report
    python tools/recon/doctor.py --json          # machine summary
    python tools/recon/doctor.py --quick         # skip sources + analysis builds
    python tools/recon/doctor.py --strict        # WARN also exits 1

Exit codes: 0 when no check FAILed, 1 when any FAILed (or any WARN with
``--strict``), 2 for a bad ``--root``.
"""

from __future__ import annotations

import argparse
import json
import os
import shutil
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

OK = "OK"
WARN = "WARN"
FAIL = "FAIL"

PROJECT_YML = "reccmp-project.yml"
BUILD_YML = "reccmp-build.yml"
USER_YML = "reccmp-user.yml"
CONFIG_NAMES = (PROJECT_YML, BUILD_YML, USER_YML)
TARGETS_JSON = "tools/recon/targets.json"
REPORTS_DIR = "reports/reccmp"
SOURCE_TREE = "sd1_source"
TOOLCHAIN = "TOOLCHAIN"
SOURCE_EXTS = {".c", ".cc", ".cpp", ".cxx", ".h", ".hh", ".hpp", ".hxx", ".inl"}
SKIP_SOURCE_PARTS = {"BUILD", "TOOLCHAIN"}

GROUPS = [
    ("source", "Source tree"),
    ("toolchain", "Toolchain"),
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
        if str(key).lower() == name.lower():
            return key
    return None


def _git(root: Path, *args: str) -> bytes | None:
    try:
        result = subprocess.run(
            ["git", *args],
            cwd=str(root),
            capture_output=True,
            timeout=30,
        )
    except (OSError, subprocess.TimeoutExpired):
        return None
    if result.returncode != 0:
        return None
    return result.stdout


def _git_ls_files(root: Path, *pathspec: str) -> list[str] | None:
    data = _git(root, "ls-files", "-z", "--", *pathspec)
    if data is None:
        return None
    return [item.decode("utf-8", "replace") for item in data.split(b"\0") if item]


def _strip_comment(line: str) -> str:
    quote = None
    for index, char in enumerate(line):
        if char in ("'", '"'):
            if quote is None:
                quote = char
            elif quote == char:
                quote = None
        elif char == "#" and quote is None:
            return line[:index]
    return line


def _scalar(value: str):
    value = value.strip()
    if len(value) >= 2 and value[0] == value[-1] and value[0] in ("'", '"'):
        return value[1:-1]
    return value


def _mini_yaml(text: str):
    rows: list[tuple[int, str]] = []
    for raw in text.splitlines():
        cleaned = _strip_comment(raw).rstrip()
        if not cleaned.strip():
            continue
        indent = len(cleaned) - len(cleaned.lstrip(" "))
        rows.append((indent, cleaned.strip()))
    if not rows:
        return {}
    value, _ = _parse_yaml_block(rows, 0, rows[0][0])
    return value


def _parse_yaml_block(rows: list[tuple[int, str]], index: int, indent: int):
    mapping: dict = {}
    while index < len(rows):
        row_indent, content = rows[index]
        if row_indent < indent:
            break
        if row_indent > indent:
            raise ValueError(f"unexpected indentation at {content!r}")
        if content.startswith("- "):
            items = []
            while index < len(rows) and rows[index][0] == indent and rows[index][1].startswith("- "):
                items.append(_scalar(rows[index][1][2:]))
                index += 1
            return items, index
        if ":" not in content:
            raise ValueError(f"expected key: value, got {content!r}")
        key, rest = content.split(":", 1)
        key = key.strip()
        rest = rest.strip()
        index += 1
        if rest:
            mapping[key] = _scalar(rest)
            continue
        if index < len(rows) and rows[index][0] > indent:
            value, index = _parse_yaml_block(rows, index, rows[index][0])
            mapping[key] = value
        else:
            mapping[key] = ""
    return mapping, index


def load_yaml(text: str):
    try:
        import yaml  # type: ignore

        if yaml is not None:
            document = yaml.safe_load(text)
            return document if document is not None else {}
    except Exception:
        pass
    return _mini_yaml(text)


def load_configs(root: Path):
    configs: dict[str, object] = {}
    errors: dict[str, str] = {}
    for name in CONFIG_NAMES:
        path = root / name
        try:
            text = path.read_text(encoding="utf-8")
            configs[name] = load_yaml(text)
        except Exception as exc:
            errors[name] = str(exc).splitlines()[0] if str(exc) else type(exc).__name__
            configs[name] = None
    return configs, errors


# --------------------------------------------------------------------------
# checks


def check_source_tree(root: Path) -> Check:
    source = root / SOURCE_TREE
    if not source.is_dir():
        return Check(
            "source.tree",
            "source",
            FAIL,
            f"{source}: missing",
            "",
            "check out the repository with sd1_source/ present",
        )
    modules = sorted(
        path.name
        for path in source.iterdir()
        if path.is_dir() and path.name.upper() not in ("BUILD", "TOOLCHAIN")
    )
    if not modules:
        return Check(
            "source.tree",
            "source",
            WARN,
            f"{source}: no module directories",
            "",
            "restore the sd1_source module directories",
        )
    return Check(
        "source.tree",
        "source",
        OK,
        f"{len(modules)} module directories",
        ", ".join(modules[:8]) + (" ..." if len(modules) > 8 else ""),
    )


def check_toolchain(root: Path) -> list[Check]:
    toolchain = root / SOURCE_TREE / TOOLCHAIN
    required = [
        toolchain / "setenv.cmd",
        toolchain / "vc6-sp3" / "VC98" / "BIN" / "C1.DLL",
        toolchain / "vc6-sp3" / "VC98" / "BIN" / "C1XX.DLL",
        toolchain / "vc6-sp3" / "VC98" / "BIN" / "C2.DLL",
        toolchain / "VC98" / "BIN" / "CL.EXE",
        toolchain / "VC98" / "BIN" / "LINK.EXE",
        toolchain / "VC98" / "BIN" / "CVTRES.EXE",
    ]
    missing = [str(path.relative_to(root)) for path in required if not path.is_file()]
    vc6 = Check(
        "toolchain.vc6",
        "toolchain",
        FAIL if missing else OK,
        (
            f"{toolchain}: missing {', '.join(missing)}"
            if missing
            else f"{toolchain}: VC6 SP3 command-line toolchain present"
        ),
        _lines(missing),
        "restore sd1_source/TOOLCHAIN (VC6 SP3 + RTM VC98 LIB)",
    )
    lib_dir = toolchain / "VC98" / "LIB"
    libs = ["kernel32.lib", "user32.lib", "libc.lib"]
    missing_libs = [name for name in libs if not (lib_dir / name).is_file()]
    lib = Check(
        "toolchain.lib",
        "toolchain",
        FAIL if missing_libs else OK,
        (
            f"{lib_dir}: missing {', '.join(missing_libs)}"
            if missing_libs
            else f"{lib_dir}: static CRT and Win32 libraries present"
        ),
        _lines(missing_libs),
        "restore the VC98/LIB libraries under sd1_source/TOOLCHAIN",
    )
    return [vc6, lib]


def check_targets(root: Path) -> Check:
    path = root / TARGETS_JSON
    try:
        document = json.loads(path.read_text(encoding="utf-8"))
    except OSError as exc:
        return Check(
            "targets.table",
            "source",
            FAIL,
            f"{path}: cannot read",
            str(exc),
            f"restore {TARGETS_JSON}",
        )
    except ValueError as exc:
        return Check(
            "targets.table",
            "source",
            FAIL,
            f"{path}: invalid JSON",
            str(exc),
            f"fix the JSON in {TARGETS_JSON}",
        )
    if not isinstance(document, dict) or not document:
        return Check(
            "targets.table",
            "source",
            FAIL,
            f"{path}: empty target table",
            "",
            f"restore the target table in {TARGETS_JSON}",
        )
    problems: list[str] = []
    for name, entry in document.items():
        if not isinstance(entry, dict):
            problems.append(f"{name}: entry is not an object")
            continue
        if entry.get("kind") not in ("dll", "exe"):
            problems.append(f"{name}: kind must be dll or exe")
        if not entry.get("filename"):
            problems.append(f"{name}: filename missing")
        folder = root / SOURCE_TREE / name
        if not folder.is_dir():
            problems.append(f"{name}: source directory {folder} missing")
    engine = _find_key(document, "ENGINE")
    if engine is None:
        problems.append("ENGINE target missing")
    else:
        entry = document[engine]
        if isinstance(entry, dict):
            if entry.get("kind") != "exe":
                problems.append("ENGINE: kind must be exe")
            if str(entry.get("filename", "")).lower() != "engine.exe":
                problems.append("ENGINE: filename must be ENGINE.exe")
    fails = [item for item in problems if "missing" in item or "must" in item or "not an object" in item]
    warns = [item for item in problems if item not in fails]
    return Check(
        "targets.table",
        "source",
        _status(fails, warns),
        f"{len(document)} targets" + (f"; {len(problems)} issue(s)" if problems else ""),
        _lines(_clip(problems)),
        "repair tools/recon/targets.json",
    )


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
    required = ["reccmp-reccmp", "reccmp-datacmp", "reccmp-verexp", "reccmp-vtable"]
    optional = ["reccmp-roadmap", "reccmp-cvdump"]
    missing_required = [name for name in required if not _find_console_script(venv, name)]
    missing_optional = [name for name in optional if not _find_console_script(venv, name)]
    found = len(required) + len(optional) - len(missing_required) - len(missing_optional)
    if missing_required:
        return Check(
            "reccmp.toolchain",
            "reccmp",
            FAIL,
            f"missing required: {', '.join(missing_required)}",
            _lines(missing_required, missing_optional),
            "recreate .venv-reccmp and reinstall the reccmp console scripts",
        )
    warns = [f"optional missing: {', '.join(missing_optional)}"] if missing_optional else []
    return Check(
        "reccmp.toolchain",
        "reccmp",
        WARN if warns else OK,
        f"{found}/{len(required) + len(optional)} console scripts present",
        _lines(warns),
        "recreate .venv-reccmp and reinstall the reccmp console scripts",
    )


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
        "build/user files are local",
    )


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
                "restore reccmp-build.yml",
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
        "build the analysis targets for this machine (see AGENTS.md)",
    )

    engine_key = _find_key(targets, "ENGINE")
    if engine_key is None:
        engine = Check(
            "builds.engine",
            "builds",
            WARN,
            f"ENGINE target missing from {BUILD_YML}",
            "",
            "add the ENGINE target (it is ENGINE.exe, not a DLL)",
        )
    else:
        entry = targets[engine_key] if isinstance(targets[engine_key], dict) else {}
        binary = _resolve_config_path(root, entry.get("path"))
        pdb = _resolve_config_path(root, entry.get("pdb"))
        fails = []
        if binary is None or binary.name.casefold() != "engine.exe":
            fails.append(
                f"ENGINE path: {binary.name if binary else 'not set'} (expected ENGINE.exe)"
            )
        if pdb is None or pdb.name.casefold() != "engine.pdb":
            fails.append(
                f"ENGINE pdb: {pdb.name if pdb else 'not set'} (expected ENGINE.pdb)"
            )
        engine = Check(
            "builds.engine",
            "builds",
            FAIL if fails else OK,
            "; ".join(fails) if fails else f"ENGINE -> {binary} (+ {pdb.name})",
            _lines(fails),
            "name the ENGINE analysis build ENGINE.exe with ENGINE.pdb",
        )
    return [artifacts, engine]


# --------------------------------------------------------------------------
# source hygiene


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
    """Tracked sd1_source C/C++ files, excluding BUILD/ and TOOLCHAIN/."""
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
            data = (root / rel).read_bytes()
        except OSError as exc:
            undecodable.append(f"{rel}: cannot read ({exc})")
            continue
        try:
            data.decode("utf-8")
        except UnicodeDecodeError as exc:
            window = data[max(0, exc.start - 2) : exc.start + 3]
            undecodable.append(f"{rel}: byte {exc.start} = {window!r}")
        if data.startswith(BOM_UTF8) or data.startswith(BOM_UTF16):
            bom.append(rel)

    fails = undecodable
    warns = [f"{rel}: byte-order mark" for rel in bom]
    return Check(
        "sources.encoding",
        "sources",
        _status(fails, warns),
        f"{len(paths)} files scanned; {len(undecodable)} not UTF-8, "
        f"{len(bom)} with BOM",
        _lines(_clip(undecodable), _clip(warns)),
        "re-save the listed files as UTF-8 without BOM",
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
    return "crlf" if counts["crlf"] >= counts["lf"] else "lf"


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

    target_by_folder = {name.casefold(): name for name in (project_targets or set())}
    styles: dict[str, str] = {}
    totals = {"crlf": 0, "lf": 0, "mixed": 0, "none": 0}
    for rel in paths:
        try:
            style = _line_style((root / rel).read_bytes())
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

    return Check(
        "sources.line-endings",
        "sources",
        OK,
        f"{len(styles)} files: {totals['crlf']} CRLF, {totals['lf']} LF, "
        f"{totals['mixed']} mixed, {totals['none']} without newline; "
        f"{len(deviants)} differ from their module majority",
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
# worktree, reports, disk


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
        "commit or stash local edits before treating a measurement as accepted",
    )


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
        _lines(_clip(stale), [f"stray: {item}" for item in temp_reports[:10]]),
        "re-run the comparison after the build; delete stray _tmp_*.json",
    )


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
        "shorten deep paths before relying on long-path support",
    )


def check_disk(root: Path) -> list[Check]:
    return [check_disk_free(root), check_path_lengths(root)]


# --------------------------------------------------------------------------
# orchestration and output


def collect(root: Path, quick: bool = False) -> list[Check]:
    configs, errors = load_configs(root)
    project_targets = _target_names(configs.get(PROJECT_YML))
    build_doc = configs.get(BUILD_YML)

    checks: list[Check] = [check_source_tree(root), check_targets(root)]
    checks.extend(check_toolchain(root))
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


def format_human(checks: list[Check], root: Path) -> str:
    lines = [
        "recon doctor - read-only health check (nothing here changes anything)",
        f"repo     {root}",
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
        description="Read-only health check for the SD1 reconstruction workspace."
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
    args = parser.parse_args(argv)

    root = (args.root or Path(__file__).resolve().parents[2]).resolve()
    if not root.is_dir():
        print(f"doctor: --root is not a directory: {root}", file=sys.stderr)
        return 2

    checks = collect(root, quick=args.quick)
    report = summarize(checks)
    if args.json:
        print(json.dumps(report, ensure_ascii=False, indent=2, sort_keys=False))
    else:
        print(format_human(checks, root))
    return exit_code(report, strict=args.strict)


if __name__ == "__main__":
    raise SystemExit(main())
