#!/usr/bin/env python3
"""Gate the reccmp row ledger: one command, stored baseline, no row may go down.

The measurement is the same pair ``tools/reccmp/update_html.py`` makes: a
``--nolib`` run (game functions only) and a full run (with LIBRARY/CRT rows).
This tool adds a stored baseline and a gate on top of it:

* every baseline address must still exist - a missing row is ``LOST``;
* its name must not change - a changed name is a ``MISPAIR`` unless
  ``--allow-rename`` is given;
* its entity type must not change - a function/vtable retype is ``TYPE``;
* a row whose ``recomp`` was non-null must not become null - ``UNMATCHED``;
* an effective match must not be lost - ``EFFECTIVE`` (raw matching may be
  unchanged; reccmp's Progress still drops);
* its effective accuracy must not fall by more than ``--epsilon`` - ``DOWN``;
* new addresses are reported, never silently added;
* a score drop with no down/lost/retype/effective-loss row is a failure on its
  own.

The score is reccmp's own Progress: ``sum(1.0 if effective else matching over
function rows) / max(function_count, function_rows)``.  reccmp's functions are
``FUNCTION`` and ``VTORDISP`` only (not ``THUNK``); vtable/data rows are gated
by address but do not enter the score.  A baseline stores the raw matching, the
``effective`` flag and the entity type, so the same formula can be rechecked
with ``--check-json``.  It remains compact: no diff hunks are kept.

Baselines are schema 2 and record the analysis build identity (path, size,
mtime, sha256), the reference image hash when reachable, and the reccmp
version.  A gate on a different analysis relink prints a ``WARN`` (``INFO``
with ``--allow-relink``) because a ``DOWN`` may be relink drift; the epsilon is
never widened.  Baselines must come from the canonical analysis build.

Usage (from the repository root, with ``.venv-reccmp`` installed)::

    python tools/recon/regress.py --module WorldMap
    python tools/recon/regress.py --module WorldMap --set-baseline
    python tools/recon/regress.py --module WorldMap --build
    python tools/recon/regress.py --module A --module B --nolib
    python tools/recon/regress.py --all
    python tools/recon/regress.py --check-json BASE.json CUR.json [--scope nolib]
    python tools/recon/regress.py --module WorldMap --json
    python tools/recon/regress.py --module WorldMap --allow-relink

Exit codes: 0 every gate passed, 1 a gate failed, 2 usage or configuration
error (missing baseline, unknown module, wrong junction for ``--build``, ...).
Measurements go to ``k3_source/BUILD/reccmp/regress/<module>/`` and this tool
never writes into ``reports/reccmp/``.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import math
import os
import re
import shutil
import subprocess
import sys
from datetime import datetime, timezone
from pathlib import Path

SCHEMA_VERSION = 2
SCORE_FORMULA = (
    "sum(effective_accuracy over non-stub FUNCTION/VTORDISP rows)"
    "/max(function_count,function_rows)"
)
DEFAULT_EPSILON = 1e-9
DEFAULT_BASELINE_DIR = Path("tools") / "recon" / "regress"
DEFAULT_MEASURE_ROOT = Path("k3_source") / "BUILD" / "reccmp" / "regress"
BUILD_YML = Path("reccmp-build.yml")
REPORTS = Path("reports") / "reccmp"
CANONICAL_JUNCTION = Path(r"d:\work\k3\drive_v2")

FUNCTION_TYPES = (1, 10)  # 1 FUNCTION, 10 VTORDISP; reccmp's is_function()
ENTITY_VTABLE = 5


class ConfigError(RuntimeError):
    """Bad arguments, missing files or an unusable environment (exit 2)."""


class MeasureError(RuntimeError):
    """reccmp could not produce a usable JSON report (exit 1)."""


def repo_root() -> Path:
    return Path(__file__).resolve().parents[2]


# --------------------------------------------------------------------------
# Reading reports and baselines


def address_key(address: str) -> tuple[int, object]:
    """Sort 0x-prefixed addresses numerically, anything else lexically."""
    try:
        return (0, int(address, 16))
    except (TypeError, ValueError):
        return (1, address)


def normalize_address(value: object) -> str:
    if isinstance(value, int):
        return f"0x{value:x}"
    text = str(value or "").strip().lower()
    if not text:
        raise ConfigError("row without an address")
    if text.startswith("0x"):
        return text
    if re.fullmatch(r"[0-9a-f]+", text):
        return "0x" + text
    return text


def is_function(row: dict) -> bool:
    """reccmp's progress includes FUNCTION and VTORDISP, not THUNK."""
    return row.get("type") in FUNCTION_TYPES


def effective_value(row: dict) -> float:
    """reccmp counts an effective match as 1.0 regardless of raw matching."""
    return 1.0 if row.get("effective") else row["matching"]


def _resolve_type(raw_type: object, name: str) -> int:
    """Normalize an entity type, applying reccmp's name heuristic for old reports."""
    if raw_type is None:
        if "`vftable" in name:
            return ENTITY_VTABLE
        if "`vtordisp" in name:
            return 10
        return 1
    try:
        return int(raw_type)
    except (TypeError, ValueError):
        return 1


def _number(value: object, what: str) -> float:
    try:
        result = float(value)
    except (TypeError, ValueError) as error:
        raise ConfigError(f"{what}: not a number: {value!r}") from error
    if not math.isfinite(result):
        raise ConfigError(f"{what}: not finite: {value!r}")
    return result


def score_of(rows: dict[str, dict], function_count: int | None) -> float:
    """reccmp's progress: sum(effective_accuracy over functions) / function_count.

    An effective match contributes 1.0 even when raw ``matching`` is lower.
    Stubs do not contribute to the sum, but they do count in the denominator
    through ``function_count``/the number of function rows, exactly like
    ``report_function_accuracy`` and reccmp-asmcmp's Progress.
    """
    functions = [row for row in rows.values() if is_function(row)]
    denominator = max(int(function_count or 0), len(functions)) or 1
    total = math.fsum(effective_value(row) for row in functions if not row.get("stub"))
    return total / denominator


def below_100(rows: dict[str, dict]) -> int:
    return sum(1 for row in rows.values() if row["matching"] < 1.0)


def _module_from_document(document: dict, source: Path) -> str:
    name = document.get("file")
    stem = Path(str(name)).stem if name else Path(source).stem
    for suffix in (".nolib", ".full", "_nolib", "_full", "-nolib", "-full", "_all"):
        if stem.lower().endswith(suffix):
            stem = stem[: -len(suffix)]
            break
    return stem or "unknown"


def parse_document(
    document: object, source: Path | str = "<memory>", module: str | None = None
) -> dict:
    """Turn a reccmp JSON document into the internal ledger shape.

    ``rows`` maps normalized address -> ``{name, matching, effective, recomp,
    type, stub, library}``.  The parser rejects malformed documents and
    duplicate addresses; a baseline made from a bad parse would be worse than
    no baseline.
    """
    if not isinstance(document, dict):
        raise ConfigError(f"{source}: top-level JSON is not an object")
    data = document.get("data")
    if not isinstance(data, list):
        raise ConfigError(f"{source}: no 'data' array")

    rows: dict[str, dict] = {}
    for index, raw in enumerate(data):
        if not isinstance(raw, dict):
            raise ConfigError(f"{source}: row {index} is not an object")
        address = normalize_address(raw.get("address"))
        if address in rows:
            raise ConfigError(f"{source}: duplicate address {address}")
        name = "" if raw.get("name") is None else str(raw.get("name"))
        matching = raw.get("matching", 0.0)
        if matching is None:  # an unmatched row in some reccmp versions
            matching = 0.0
        rows[address] = {
            "name": name,
            "matching": _number(matching, f"{source}: {address}: matching"),
            "recomp": raw.get("recomp") not in (None, ""),
            "type": _resolve_type(raw.get("type"), name),
            "stub": bool(raw.get("stub", False)),
            "library": bool(raw.get("library", False)),
            "effective": bool(raw.get("effective", False)),
        }

    counted_functions = sum(1 for row in rows.values() if is_function(row))
    declared = document.get("function_count")
    if declared is None:
        function_count = counted_functions
    else:
        try:
            function_count = int(declared)
        except (TypeError, ValueError) as error:
            raise ConfigError(f"{source}: bad function_count {declared!r}") from error
        if function_count < 0:
            raise ConfigError(f"{source}: negative function_count {function_count}")
        # reccmp's deserializer takes the higher value so progress cannot
        # exceed 100%; match that here.
        function_count = max(function_count, counted_functions)

    return {
        "module": module or _module_from_document(document, Path(source)),
        "target": module or _module_from_document(document, Path(source)),
        "scope": None,
        "head": "",
        "created": "",
        "rows": rows,
        "function_count": function_count,
        "score": score_of(rows, function_count),
        "below100": below_100(rows),
        "function_rows": sum(1 for row in rows.values() if is_function(row)),
        "build": None,
    }


def parse_report(path: Path) -> dict:
    try:
        text = path.read_text(encoding="utf-8")
    except OSError as error:
        raise ConfigError(f"cannot read report {path}: {error}") from error
    try:
        document = json.loads(text)
    except ValueError as error:
        raise ConfigError(f"{path}: invalid JSON: {error}") from error
    return parse_document(document, path)


def load_baseline(path: Path, expected_scope: str | None = None) -> dict:
    """Read a schema-2 compact baseline.

    ``rows`` is ``{address: [name, matching, recomp, effective, type]}``.
    A baseline without the effective/type facts cannot gate them, so a legacy
    or hand-edited file is rejected rather than silently trusted.
    """
    try:
        text = path.read_text(encoding="utf-8")
    except OSError as error:
        raise ConfigError(f"cannot read baseline {path}: {error}") from error
    try:
        document = json.loads(text)
    except ValueError as error:
        raise ConfigError(f"{path}: invalid JSON: {error}") from error
    if not isinstance(document, dict):
        raise ConfigError(f"{path}: baseline is not an object")
    schema = document.get("schema")
    if schema != SCHEMA_VERSION:
        raise ConfigError(
            f"{path}: baseline schema {schema!r}, expected {SCHEMA_VERSION}; "
            "re-record it with --set-baseline"
        )
    formula = document.get("score_formula")
    if formula != SCORE_FORMULA:
        raise ConfigError(
            f"{path}: baseline score_formula {formula!r}, expected {SCORE_FORMULA!r}; "
            "re-record it with --set-baseline"
        )
    scope = document.get("scope")
    if scope not in ("nolib", "full"):
        raise ConfigError(f"{path}: baseline scope {scope!r}, expected nolib or full")
    if expected_scope is not None and scope != expected_scope:
        raise ConfigError(
            f"{path}: baseline scope is {scope!r}, but the run is {expected_scope!r}; "
            "pass the matching scope or use a baseline with that scope"
        )

    raw_rows = document.get("rows")
    if not isinstance(raw_rows, dict):
        raise ConfigError(f"{path}: baseline has no 'rows' object")

    rows: dict[str, dict] = {}
    for raw_address, value in raw_rows.items():
        address = normalize_address(raw_address)
        if address in rows:
            raise ConfigError(f"{path}: duplicate address {address}")
        if not isinstance(value, (list, tuple)) or len(value) != 5:
            raise ConfigError(
                f"{path}: {address}: expected "
                "[name, matching, recomp, effective, type]"
            )
        try:
            row_type = int(value[4])
        except (TypeError, ValueError) as error:
            raise ConfigError(f"{path}: {address}: bad type {value[4]!r}") from error
        rows[address] = {
            "name": "" if value[0] is None else str(value[0]),
            "matching": _number(value[1], f"{path}: {address}: matching"),
            "recomp": bool(value[2]),
            "effective": bool(value[3]),
            "type": row_type,
            "stub": False,
            "library": False,
        }

    try:
        function_count = int(document.get("function_count", 0))
    except (TypeError, ValueError) as error:
        raise ConfigError(f"{path}: bad function_count") from error
    function_count = max(
        function_count, sum(1 for row in rows.values() if is_function(row))
    )
    score = _number(document.get("score", 0.0), f"{path}: score")
    computed = score_of(rows, function_count)
    if abs(computed - score) > 1e-9:
        raise ConfigError(
            f"{path}: stored score {score!r} does not match the rows/formula "
            f"({computed!r}); re-record it with --set-baseline"
        )
    module = str(document.get("module") or _module_from_document(document, path))
    build = document.get("build")
    if build is not None and not isinstance(build, dict):
        raise ConfigError(f"{path}: baseline 'build' is not an object")
    return {
        "module": module,
        "target": str(document.get("target") or module),
        "scope": scope,
        "head": str(document.get("head") or ""),
        "created": str(document.get("created") or ""),
        "rows": rows,
        "function_count": function_count,
        "score": score,
        "below100": below_100(rows),
        "function_rows": sum(1 for row in rows.values() if is_function(row)),
        "build": build,
    }


def load_any(
    path: Path, module: str | None = None, expected_scope: str | None = None
) -> dict:
    """Load either a full reccmp report or a compact baseline."""
    try:
        text = path.read_text(encoding="utf-8")
    except OSError as error:
        raise ConfigError(f"cannot read {path}: {error}") from error
    try:
        document = json.loads(text)
    except ValueError as error:
        raise ConfigError(f"{path}: invalid JSON: {error}") from error
    if isinstance(document, dict) and "rows" in document and "data" not in document:
        return load_baseline(path, expected_scope)
    return parse_document(document, path, module)


def baseline_payload(
    *,
    module: str,
    target: str,
    scope: str,
    head: str,
    created: str,
    rows: dict[str, dict],
    function_count: int,
    score: float,
    build: dict | None = None,
) -> dict:
    return {
        "schema": SCHEMA_VERSION,
        "module": module,
        "target": target,
        "scope": scope,
        "head": head,
        "created": created,
        "score_formula": SCORE_FORMULA,
        "build": build,
        "rows": {
            address: [
                rows[address]["name"],
                rows[address]["matching"],
                bool(rows[address]["recomp"]),
                bool(rows[address].get("effective", False)),
                int(rows[address]["type"]),
            ]
            for address in sorted(rows, key=address_key)
        },
        "function_count": int(function_count),
        "score": float(score),
    }


def write_baseline_file(path: Path, payload: dict) -> None:
    text = json.dumps(payload, separators=(",", ":"), ensure_ascii=True)
    temporary = path.with_name(path.name + ".tmp")
    try:
        path.parent.mkdir(parents=True, exist_ok=True)
        temporary.write_text(text + "\n", encoding="utf-8")
        os.replace(temporary, path)
    except OSError as error:
        try:
            temporary.unlink(missing_ok=True)
        except OSError:
            pass
        raise ConfigError(f"cannot write baseline {path}: {error}") from error


# --------------------------------------------------------------------------
# Comparison


def _display(row: dict) -> str:
    """Effective accuracy with a star, so an effective 100 is distinguishable."""
    return f"{effective_value(row):.6f}{'*' if row.get('effective') else ''}"


def _row_failure(kind: str, address: str, old: dict, new: dict | None) -> dict:
    old_matching = old["matching"]
    new_matching = new["matching"] if new else None
    old_value = effective_value(old)
    new_value = effective_value(new) if new else None
    delta = None if new is None else new_value - old_value
    if kind == "down":
        line = (
            f"{address} {old['name']} {_display(old)} -> {_display(new)} "
            f"({delta:+.6f}) DOWN"
        )
    elif kind == "lost":
        line = f"{address} {old['name']} {_display(old)} -> - LOST"
    elif kind == "mispair":
        line = f"{address} {old['name']} -> {new['name']} MISPAIR"
    elif kind == "type":
        line = f"{address} {new['name']} type {old['type']} -> {new['type']} TYPE"
    elif kind == "effective":
        line = (
            f"{address} {new['name']} {_display(old)} -> {_display(new)} "
            "EFFECTIVE MATCH LOST"
        )
    elif kind == "unmatched":
        line = (
            f"{address} {new['name']} {_display(old)} -> {_display(new)} "
            "UNMATCHED (recomp lost)"
        )
    else:  # pragma: no cover - guarded by callers
        line = f"{address} {old['name']} {kind.upper()}"
    return {
        "kind": kind,
        "address": address,
        "name": new["name"] if new else old["name"],
        "baseline_name": old["name"],
        "current_name": new["name"] if new else None,
        "baseline": old_value,
        "current": new_value,
        "baseline_matching": old_matching,
        "current_matching": new_matching,
        "baseline_effective": bool(old.get("effective")),
        "current_effective": bool(new.get("effective")) if new else None,
        "baseline_type": old.get("type"),
        "current_type": new.get("type") if new else None,
        "delta": delta,
        "line": line,
    }


def _new_info(address: str, row: dict) -> dict:
    return {
        "kind": "new",
        "address": address,
        "name": row["name"],
        "matching": row["matching"],
        "effective": bool(row.get("effective")),
        "line": f"{address} {row['name']} - -> {_display(row)} NEW",
    }


def _rename_info(address: str, old: dict, new: dict) -> dict:
    return {
        "kind": "rename",
        "address": address,
        "name": new["name"],
        "baseline_name": old["name"],
        "current_name": new["name"],
        "line": f"{address} {old['name']} -> {new['name']} RENAME (allowed)",
    }


def _up_info(address: str, old: dict, new: dict, delta: float) -> dict:
    return {
        "kind": "up",
        "address": address,
        "name": new["name"],
        "baseline": effective_value(old),
        "current": effective_value(new),
        "delta": delta,
        "line": (
            f"{address} {new['name']} {_display(old)} -> "
            f"{_display(new)} ({delta:+.6f}) UP"
        ),
    }


def _effective_info(address: str, old: dict, new: dict) -> dict:
    return {
        "kind": "effective",
        "address": address,
        "name": new["name"],
        "line": (
            f"{address} {new['name']} {_display(old)} -> {_display(new)} "
            "EFFECTIVE MATCH GAINED"
        ),
    }


def compare(
    baseline: dict,
    current: dict,
    *,
    epsilon: float = DEFAULT_EPSILON,
    allow_rename: bool = False,
    scope: str | None = None,
) -> dict:
    """Compare two parsed ledgers.  Baseline is the reference, current is new."""
    failures: list[dict] = []
    infos: list[dict] = []
    counts = {
        "up": 0,
        "down": 0,
        "new": 0,
        "lost": 0,
        "renamed": 0,
        "unmatched": 0,
        "effective_lost": 0,
        "effective_gained": 0,
        "type_changed": 0,
    }

    for address in sorted(baseline["rows"], key=address_key):
        old = baseline["rows"][address]
        new = current["rows"].get(address)
        if new is None:
            counts["lost"] += 1
            failures.append(_row_failure("lost", address, old, None))
            continue

        delta = effective_value(new) - effective_value(old)
        renamed = old["name"] != new["name"]
        type_changed = old["type"] != new["type"]
        effective_lost = bool(old.get("effective")) and not bool(new.get("effective"))
        effective_gained = bool(new.get("effective")) and not bool(old.get("effective"))
        if type_changed:
            counts["type_changed"] += 1
        if effective_lost:
            counts["effective_lost"] += 1
        if effective_gained:
            counts["effective_gained"] += 1

        hard: list[str] = []
        if renamed and not allow_rename:
            hard.append("mispair")
        if type_changed:
            hard.append("type")
        if old["recomp"] and not new["recomp"]:
            counts["unmatched"] += 1
            hard.append("unmatched")
        if effective_lost:
            hard.append("effective")
        if delta < -epsilon:
            counts["down"] += 1
            hard.append("down")
        elif delta > epsilon:
            counts["up"] += 1

        if hard:
            failures.append(_row_failure(hard[0], address, old, new))
            continue
        if renamed:
            counts["renamed"] += 1
            infos.append(_rename_info(address, old, new))
        if effective_gained:
            infos.append(_effective_info(address, old, new))
        if delta > epsilon:
            infos.append(_up_info(address, old, new, delta))

    for address in sorted(current["rows"], key=address_key):
        if address not in baseline["rows"]:
            counts["new"] += 1
            infos.append(_new_info(address, current["rows"][address]))

    score_delta = current["score"] - baseline["score"]
    function_count_delta = current["function_count"] - baseline["function_count"]

    # A lost row or a function/vtable retype already explains its own
    # function_count change; report a bare drop only when nothing row-level
    # covers it.
    if (
        function_count_delta < 0
        and counts["lost"] == 0
        and counts["type_changed"] == 0
    ):
        failures.append(
            {
                "kind": "function_count",
                "address": None,
                "name": None,
                "baseline": baseline["function_count"],
                "current": current["function_count"],
                "delta": function_count_delta,
                "line": (
                    f"function_count {baseline['function_count']} -> "
                    f"{current['function_count']} DOWN"
                ),
            }
        )
    elif function_count_delta > 0:
        infos.append(
            {
                "kind": "function_count",
                "address": None,
                "name": None,
                "baseline": baseline["function_count"],
                "current": current["function_count"],
                "delta": function_count_delta,
                "line": (
                    f"function_count {baseline['function_count']} -> "
                    f"{current['function_count']} UP"
                ),
            }
        )

    if (
        score_delta < -epsilon
        and counts["down"] == 0
        and counts["lost"] == 0
        and counts["type_changed"] == 0
        and counts["effective_lost"] == 0
        and function_count_delta >= 0
    ):
        failures.append(
            {
                "kind": "score",
                "address": None,
                "name": None,
                "baseline": baseline["score"],
                "current": current["score"],
                "delta": score_delta,
                "line": (
                    f"score {baseline['score'] * 100:.6f} -> "
                    f"{current['score'] * 100:.6f} "
                    f"({score_delta * 100:+.6f}) DOWN (no row moved down)"
                ),
            }
        )

    if current["below100"] != baseline["below100"]:
        infos.append(
            {
                "kind": "below100",
                "address": None,
                "name": None,
                "baseline": baseline["below100"],
                "current": current["below100"],
                "delta": current["below100"] - baseline["below100"],
                "line": (
                    f"below100 {baseline['below100']} -> {current['below100']}"
                ),
            }
        )

    return {
        "module": current["module"] or baseline["module"],
        "scope": scope or current.get("scope") or baseline.get("scope") or "nolib",
        "rows": current["function_rows"],
        "ledger_rows": len(current["rows"]),
        "baseline_rows": baseline["function_rows"],
        "baseline_ledger_rows": len(baseline["rows"]),
        "baseline_score": baseline["score"],
        "score": current["score"],
        "score_delta": score_delta,
        "baseline_function_count": baseline["function_count"],
        "function_count": current["function_count"],
        "baseline_below100": baseline["below100"],
        "below100": current["below100"],
        "counts": counts,
        "failures": failures,
        "infos": infos,
        "ok": not failures,
    }


def format_header(result: dict, label: str | None = None) -> str:
    counts = result["counts"]
    return (
        f"{label or result['module']}: {result['rows']} rows, "
        f"{result['baseline_score'] * 100:.6f} -> {result['score'] * 100:.6f} "
        f"({result['score_delta'] * 100:+.6f}), "
        f"{counts['up']} up, {counts['down']} down, "
        f"{counts['new']} new, {counts['lost']} lost"
    )


def scope_label(module: str, scope: str) -> str:
    return f"{module} full" if scope == "full" else module


def print_result(result: dict, *, verbose: bool = False, label: str | None = None) -> None:
    print(format_header(result, label))
    for failure in result["failures"]:
        print("  " + failure["line"])
    for info in result["infos"]:
        if info["kind"] in ("new", "rename", "function_count"):
            print("  " + info["line"])
        elif verbose and info["kind"] in ("up", "below100", "effective"):
            print("  " + info["line"])


# --------------------------------------------------------------------------
# Measurement and builds


# The same minimal YAML reader as tools/recon/doctor.py, so regress.py stays
# stdlib-only while accepting quoted paths, hyphens in target names and comments.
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


def _target_entry(document: object, target: str) -> dict | None:
    if not isinstance(document, dict):
        return None
    targets = document.get("targets")
    if not isinstance(targets, dict):
        return None
    for name, value in targets.items():
        if str(name).lower() == target.lower() and isinstance(value, dict):
            return value
    return None


def read_builds(root: Path) -> dict[str, dict[str, str]]:
    path = root / BUILD_YML
    if not path.exists():
        raise ConfigError(f"{path} not found")
    try:
        document = load_yaml(path.read_text(encoding="utf-8"))
    except Exception as error:  # OSError, or PyYAML's YAMLError
        raise ConfigError(f"cannot read {path}: {error}") from error
    targets = document.get("targets") if isinstance(document, dict) else None
    if not isinstance(targets, dict):
        raise ConfigError(f"{path}: no targets mapping")
    builds: dict[str, dict[str, str]] = {}
    for name, value in targets.items():
        if not isinstance(value, dict):
            continue
        build_path = value.get("path")
        pdb = value.get("pdb")
        if build_path is None or pdb is None:
            continue
        builds[str(name)] = {"path": str(build_path), "pdb": str(pdb)}
    if not builds:
        raise ConfigError(f"{path}: no targets with path and pdb")
    return builds


def resolve_modules(args: argparse.Namespace, builds: dict[str, dict[str, str]]) -> list[str]:
    if args.all:
        return list(builds)
    lookup = {name.lower(): name for name in builds}
    modules: list[str] = []
    unknown: list[str] = []
    for wanted in args.module or []:
        canonical = lookup.get(wanted.lower())
        if canonical is None:
            unknown.append(wanted)
        elif canonical not in modules:
            modules.append(canonical)
    if unknown:
        raise ConfigError(
            "unknown module(s): " + ", ".join(unknown) + "; reccmp-build.yml has: "
            + ", ".join(list(builds)[:10])
            + (" ..." if len(builds) > 10 else "")
        )
    return modules


def find_reccmp(root: Path, override: str | None) -> str:
    if override:
        return override
    candidates = [
        root / ".venv-reccmp" / "Scripts" / "reccmp-reccmp.exe",
        root / ".venv-reccmp" / "bin" / "reccmp-reccmp",
    ]
    for candidate in candidates:
        if candidate.exists():
            return str(candidate)
    found = shutil.which("reccmp-reccmp")
    if found:
        return found
    raise ConfigError(
        "reccmp-reccmp not found; install .venv-reccmp or pass --reccmp"
    )


def repaired_ref(root: Path, target: str, build_path: str) -> Path | None:
    refdir = root / "k3_source" / "BUILD" / "reccmp" / target / "ref"
    if not refdir.is_dir():
        return None
    extension = Path(build_path).suffix.lower()
    preferred = Path(build_path).stem.lower()
    candidates = [entry for entry in refdir.iterdir() if entry.suffix.lower() == extension]
    for candidate in candidates:
        if candidate.stem.lower() == preferred:
            return candidate
    return candidates[0] if candidates else None


def _resolve_build_path(root: Path, value: str) -> Path:
    path = Path(value)
    return path if path.is_absolute() else root / path


def sha256_file(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def reccmp_version(reccmp: str | None) -> str | None:
    if not reccmp:
        return None
    try:
        process = subprocess.run(
            [reccmp, "--version"],
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
        )
    except OSError:
        return None
    text = (process.stdout or process.stderr or "").strip().splitlines()
    return text[0] if process.returncode == 0 and text else None


def reference_identity(root: Path, target: str) -> dict:
    """Best-effort reference image identity from the local reccmp YAMLs.

    The hash in reccmp-project.yml is the committed reference hash; the local
    path in reccmp-user.yml lets us hash the actual image when it is present.
    """
    identity: dict = {
        "reference_path": None,
        "reference_sha256": None,
        "reference_project_sha256": None,
    }
    user_path = root / "reccmp-user.yml"
    if user_path.exists():
        try:
            entry = _target_entry(load_yaml(user_path.read_text(encoding="utf-8")), target)
        except Exception:
            entry = None
        if entry:
            raw_path = entry.get("path")
            if raw_path:
                path = _resolve_build_path(root, str(raw_path))
                identity["reference_path"] = str(path)
                if path.exists():
                    try:
                        identity["reference_sha256"] = sha256_file(path)
                    except OSError:
                        pass

    project_path = root / "reccmp-project.yml"
    if project_path.exists():
        try:
            entry = _target_entry(
                load_yaml(project_path.read_text(encoding="utf-8")), target
            )
        except Exception:
            entry = None
        if entry:
            hashes = entry.get("hash")
            if isinstance(hashes, dict) and hashes.get("sha256"):
                identity["reference_project_sha256"] = str(hashes["sha256"])
    return identity


def build_identity(
    root: Path,
    module: str,
    target: str,
    build: dict[str, str],
    reccmp: str | None,
) -> dict:
    path = _resolve_build_path(root, build["path"])
    identity: dict = {
        "module": module,
        "target": target,
        "path": str(path),
        "size": None,
        "mtime": None,
        "sha256": None,
        "reccmp_version": reccmp_version(reccmp),
    }
    try:
        stat = path.stat()
        identity["size"] = stat.st_size
        identity["mtime"] = stat.st_mtime
        identity["sha256"] = sha256_file(path)
    except OSError:
        pass
    identity.update(reference_identity(root, target))
    return identity


def compare_build_identity(
    baseline_build: dict | None, current_build: dict | None
) -> dict:
    """Report whether the analysis relink (or reference) behind a baseline differs."""
    if not baseline_build:
        return {
            "same": None,
            "changes": ["baseline has no analysis build identity"],
            "line": (
                "baseline has no analysis build identity; cannot distinguish "
                "relink drift"
            ),
        }
    if not current_build:
        return {"same": None, "changes": ["no current build identity"], "line": None}

    changes: list[str] = []
    baseline_sha = baseline_build.get("sha256")
    current_sha = current_build.get("sha256")
    if baseline_sha and current_sha:
        if baseline_sha != current_sha:
            changes.append("analysis binary sha256")
    elif (
        baseline_build.get("size") != current_build.get("size")
        or baseline_build.get("mtime") != current_build.get("mtime")
    ):
        changes.append("analysis binary size/mtime")

    baseline_ref = baseline_build.get("reference_sha256") or baseline_build.get(
        "reference_project_sha256"
    )
    current_ref = current_build.get("reference_sha256") or current_build.get(
        "reference_project_sha256"
    )
    if baseline_ref and current_ref and baseline_ref != current_ref:
        changes.append("reference image sha256")

    if (
        baseline_build.get("reccmp_version")
        and current_build.get("reccmp_version")
        and baseline_build.get("reccmp_version")
        != current_build.get("reccmp_version")
    ):
        changes.append("reccmp version")

    if not changes:
        return {"same": True, "changes": [], "line": None}

    def short(value: str | None) -> str:
        return (value or "?")[:12]

    line = (
        "baseline came from a different analysis relink "
        f"({', '.join(changes)}; baseline {short(baseline_sha)}, "
        f"current {short(current_sha)}); a DOWN may be drift; baselines must come "
        "from the canonical analysis build"
    )
    return {"same": False, "changes": changes, "line": line}


def measurement_dir(root: Path, args: argparse.Namespace, module: str) -> Path:
    if args.out:
        directory = Path(args.out)
        if not directory.is_absolute():
            directory = root / directory
    else:
        directory = root / DEFAULT_MEASURE_ROOT / module
    directory = directory.resolve()
    reports = (root / REPORTS).resolve()
    if _is_inside(directory, reports):
        raise ConfigError(
            f"refusing to write measurements into {reports}; pass --out outside it"
        )
    try:
        directory.mkdir(parents=True, exist_ok=True)
    except OSError as error:
        raise ConfigError(f"cannot create measurement directory {directory}: {error}") from error
    return directory


def _remove_if_present(path: Path) -> None:
    try:
        path.unlink()
    except FileNotFoundError:
        pass
    except OSError as error:
        raise ConfigError(f"cannot remove stale {path}: {error}") from error


def _invoke(
    command: list[str],
    root: Path,
    json_path: Path,
    html_path: Path,
) -> tuple[bool, str]:
    # A stale valid JSON must never be accepted as this run's output.
    _remove_if_present(json_path)
    _remove_if_present(html_path)
    try:
        process = subprocess.run(
            command,
            cwd=str(root),
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
        )
    except OSError as error:
        return False, f"cannot run {command[0]}: {error}"
    detail = (process.stderr or process.stdout or "").strip()[-800:]
    if process.returncode != 0:
        return False, detail or f"exit code {process.returncode}"
    if not json_path.exists() or json_path.stat().st_size == 0:
        return False, detail or "reccmp wrote no JSON"
    try:
        document = json.loads(json_path.read_text(encoding="utf-8"))
    except (OSError, ValueError) as error:
        return False, f"unreadable JSON: {error}"
    if not isinstance(document, dict) or not isinstance(document.get("data"), list):
        return False, "JSON has no data array"
    return True, detail


def measure(
    root: Path,
    module: str,
    target: str,
    build: dict[str, str],
    *,
    scope: str,
    directory: Path,
    reccmp: str,
) -> dict:
    nolib = scope == "nolib"
    json_path = directory / f"{module}.{scope}.json"
    html_path = directory / f"{module}.{scope}.html"
    build_path = str(_resolve_build_path(root, build["path"]))
    pdb_path = str(_resolve_build_path(root, build["pdb"]))

    def command(extra: list[str]) -> list[str]:
        result = [reccmp] + extra
        if nolib:
            result.append("--nolib")
        result.extend(["--json", str(json_path), "--html", str(html_path), "--silent"])
        return result

    ok, detail = _invoke(command(["--target", target]), root, json_path, html_path)
    if ok:
        return _finish_measurement(json_path, module, target, scope)

    ref = repaired_ref(root, target, build_path)
    if ref is not None and "InvalidVirtualAddressError" in detail:
        annotations = root / "reccmp" / "annotations"
        fallback = command(["--paths", str(ref), build_path, pdb_path, str(annotations)])
        ok, fallback_detail = _invoke(fallback, root, json_path, html_path)
        if ok:
            return _finish_measurement(json_path, module, target, scope)
        detail = f"{detail}\n--paths fallback: {fallback_detail}"

    raise MeasureError(f"{module} [{scope}] measurement failed: {detail}")


def _finish_measurement(path: Path, module: str, target: str, scope: str) -> dict:
    measurement = parse_report(path)
    measurement["module"] = module
    measurement["target"] = target
    measurement["scope"] = scope
    return measurement


def junction_state(junction: Path = CANONICAL_JUNCTION) -> tuple[bool, str]:
    if not junction.exists():
        return False, str(junction)
    return True, os.path.realpath(str(junction))


def assert_canonical_junction(
    root: Path, junction: Path = CANONICAL_JUNCTION
) -> str:
    exists, resolved = junction_state(junction)
    expected = os.path.realpath(str(root / "k3_source"))
    if not exists:
        raise ConfigError(
            f"canonical junction {junction} is missing; expected it to resolve to "
            f"{expected} (another farm may hold it). Refusing to build."
        )
    if os.path.normcase(resolved) != os.path.normcase(expected):
        raise ConfigError(
            f"canonical junction {junction} resolves to {resolved}, expected "
            f"{expected}; another farm holds it. Refusing to build."
        )
    return resolved


def print_junction(prefix: str, resolved: str) -> None:
    print(f"{prefix} {CANONICAL_JUNCTION} -> {resolved}", file=sys.stderr)


def build_module(root: Path, module: str) -> None:
    command = [
        "powershell",
        "-File",
        "k3_source/tools/build_all.ps1",
        "-BuildRoot",
        r"d:\work\k3\drive_v2",
        "-Project",
        module,
        "-Rebuild",
        "-Map",
        "-PdbPathMap",
        r"tools\recon\ref_pdb_paths.json",
        "-HeaderVariantDir",
        r"tools\recon\header_variants",
        "-HeaderVariantMap",
        r"tools\recon\header_variants\variants.json",
    ]
    print("[build] " + subprocess.list2cmdline(command), file=sys.stderr)
    try:
        process = subprocess.run(
            command,
            cwd=str(root),
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
        )
    except OSError as error:
        raise MeasureError(f"{module}: cannot run build_all.ps1: {error}") from error
    if process.returncode != 0:
        detail = (process.stderr or process.stdout or "").strip()[-2000:]
        raise MeasureError(f"{module}: build_all.ps1 failed ({process.returncode}):\n{detail}")

    debug_command = [
        sys.executable,
        "tools/reccmp/build_debug.py",
        "--module",
        module,
    ]
    print("[build] " + subprocess.list2cmdline(debug_command), file=sys.stderr)
    try:
        process = subprocess.run(
            debug_command,
            cwd=str(root),
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
        )
    except OSError as error:
        raise MeasureError(f"{module}: cannot run build_debug.py: {error}") from error
    if process.returncode != 0:
        detail = (process.stderr or process.stdout or "").strip()[-2000:]
        raise MeasureError(f"{module}: build_debug.py failed ({process.returncode}):\n{detail}")
    print(f"[build] {module}: ok", file=sys.stderr)


# --------------------------------------------------------------------------
# Baseline location, git metadata


def baseline_dir(root: Path, override: str | None) -> Path:
    directory = Path(override) if override else root / DEFAULT_BASELINE_DIR
    if not directory.is_absolute():
        directory = root / directory
    directory = directory.resolve()
    reports = (root / REPORTS).resolve()
    if _is_inside(directory, reports):
        raise ConfigError(f"refusing to keep baselines under {reports}")
    return directory


def _is_inside(path: Path, parent: Path) -> bool:
    """Case-insensitive containment check (Windows paths are case-insensitive)."""
    path_text = os.path.normcase(str(path.resolve()))
    parent_text = os.path.normcase(str(parent.resolve()))
    return path_text == parent_text or path_text.startswith(parent_text + os.sep)


def baseline_path(directory: Path, module: str, scope: str) -> Path:
    return directory / f"{module}.{scope}.json"


def git_head(root: Path) -> str:
    try:
        process = subprocess.run(
            ["git", "rev-parse", "--short", "HEAD"],
            cwd=str(root),
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
        )
    except OSError:
        return ""
    return process.stdout.strip() if process.returncode == 0 else ""


def now_utc() -> str:
    return datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")


def display_path(path: Path, root: Path) -> str:
    try:
        return str(path.relative_to(root))
    except ValueError:
        return str(path)


# --------------------------------------------------------------------------
# Recording a baseline


def record_baseline(
    *,
    path: Path,
    current: dict,
    module: str,
    target: str,
    scope: str,
    root: Path,
    force: bool,
    epsilon: float,
    allow_rename: bool,
    display_result: dict | None,
    verbose: bool,
    label: str,
    quiet: bool = False,
    build: dict | None = None,
) -> tuple[bool, bool, str]:
    """Write ``current`` as the baseline.  Returns (wrote, refused, reason)."""
    existing = None
    corrupt_error = None
    if path.exists():
        try:
            existing = load_baseline(path, expected_scope=scope)
        except ConfigError as error:
            corrupt_error = str(error)
            if not force:
                raise ConfigError(
                    f"existing baseline cannot be used and --force was not given: "
                    f"{corrupt_error}"
                ) from error
            if not quiet:
                print(
                    "WARNING: existing baseline is unusable; replacing under "
                    f"--force: {corrupt_error}"
                )
    guard = None
    if existing is not None:
        guard = compare(
            existing,
            current,
            epsilon=epsilon,
            allow_rename=allow_rename,
            scope=scope,
        )
        if display_result is None:
            display_result = guard

    if not quiet:
        if display_result is not None:
            print_result(display_result, verbose=verbose, label=label)
        else:
            print(
                f"{label}: {current['function_rows']} rows, baseline created at "
                f"{current['score'] * 100:.6f}"
            )

    refused = False
    reason = ""
    needs_force = corrupt_error is not None
    if existing is not None:
        score_below = existing["score"] > current["score"] + epsilon
        gate_failed = guard is not None and not guard["ok"]
        needs_force = score_below or gate_failed
        if not force and needs_force:
            refused = True
            if score_below:
                reason = (
                    f"baseline score {existing['score'] * 100:.6f} is above measured "
                    f"{current['score'] * 100:.6f} (use --force to overwrite)"
                )
            else:
                reason = (
                    f"measured run has {len(guard['failures'])} gate failure(s) "
                    "(use --force to overwrite)"
                )

    if refused:
        if not quiet:
            print(f"REFUSED: {reason}")
        return False, True, reason

    payload = baseline_payload(
        module=module,
        target=target,
        scope=scope,
        head=git_head(root),
        created=now_utc(),
        rows=current["rows"],
        function_count=current["function_count"],
        score=current["score"],
        build=build,
    )
    write_baseline_file(path, payload)
    if not quiet:
        prefix = "baseline written (forced)" if needs_force else "baseline written"
        print(f"{prefix}: {display_path(path, root)}")
    return True, False, ""


def preflight_baselines(
    directory: Path,
    modules: list[str],
    scopes: list[str],
    *,
    force: bool,
) -> None:
    """Catch unusable baselines before a build, so no build is wasted."""
    for module in modules:
        for scope in scopes:
            path = baseline_path(directory, module, scope)
            if not path.exists():
                continue
            try:
                load_baseline(path, expected_scope=scope)
            except ConfigError as error:
                if not force:
                    raise ConfigError(
                        "refusing to build with an unusable baseline "
                        f"(no --force): {error}"
                    ) from error
                print(
                    f"WARNING: will replace unusable baseline under --force: {error}",
                    file=sys.stderr,
                )


# --------------------------------------------------------------------------
# Commands


def run_check_json(args: argparse.Namespace) -> int:
    root = repo_root()
    base_path = Path(args.check_json[0])
    current_path = Path(args.check_json[1])
    scope = args.scope or "nolib"
    baseline = load_any(base_path, expected_scope=scope)
    current = load_any(current_path, expected_scope=scope)
    module = current["module"] or baseline["module"]
    label = scope_label(module, scope)

    result = compare(
        baseline,
        current,
        epsilon=args.epsilon,
        allow_rename=args.allow_rename,
        scope=scope,
    )
    entry = {
        "module": module,
        "scope": scope,
        "ok": result["ok"],
        "baseline_source": str(base_path),
        "current_source": str(current_path),
        "scopes": [result],
    }

    refused = False
    wrote = False
    if args.set_baseline:
        directory = baseline_dir(root, args.baseline_dir)
        path = baseline_path(directory, module, scope)
        wrote, refused, reason = record_baseline(
            path=path,
            current=current,
            module=module,
            target=module,
            scope=scope,
            root=root,
            force=args.force,
            epsilon=args.epsilon,
            allow_rename=args.allow_rename,
            display_result=result,
            verbose=args.verbose,
            label=label,
            quiet=args.json,
            build=None,
        )
        entry["baseline_written"] = wrote
        entry["baseline_refused"] = refused
        entry["gate_ok"] = result["ok"]
        if refused:
            entry["baseline_refusal"] = reason
        entry["ok"] = wrote and not refused
    else:
        entry["ok"] = result["ok"]

    if args.json:
        summary = {"ok": entry["ok"], "modules": [entry], "errors": []}
        print(json.dumps(summary, indent=2))
    elif not args.set_baseline:
        print_result(result, verbose=args.verbose, label=label)

    return 0 if entry["ok"] else 1


def run_modules(args: argparse.Namespace) -> int:
    root = repo_root()
    builds = read_builds(root)
    modules = resolve_modules(args, builds)

    if args.build and len(modules) > 1 and args.jobs != 1:
        raise ConfigError(
            f"--build with {len(modules)} modules would run builds concurrently; "
            "pass --jobs 1 to serialize them"
        )

    directory = baseline_dir(root, args.baseline_dir)
    scopes = ["nolib"] if args.nolib else ["nolib", "full"]

    # Structural baseline problems are checked before a build; the score
    # refusal itself necessarily waits for the post-build measurement.
    if args.build and args.set_baseline:
        preflight_baselines(directory, modules, scopes, force=args.force)

    if args.build:
        resolved = assert_canonical_junction(root)
        print_junction("junction before:", resolved)

    if not args.set_baseline:
        missing = [
            str(display_path(baseline_path(directory, module, scope), root))
            for module in modules
            for scope in scopes
            if not baseline_path(directory, module, scope).exists()
        ]
        if missing:
            raise ConfigError(
                "missing baseline(s): "
                + ", ".join(missing)
                + "; record one with --set-baseline"
            )

    reccmp = None
    if not args.build:
        # Resolve only when the measurement is about to happen; --build also
        # needs it, but the junction check comes first so a wrong farm aborts
        # before anything else.
        reccmp = find_reccmp(root, args.reccmp)

    summary_modules: list[dict] = []
    errors: list[str] = []
    any_failure = False
    build_failed = False

    for module in modules:
        target = module
        build = builds[module]
        module_entry: dict = {"module": module, "ok": True, "scopes": []}
        summary_modules.append(module_entry)

        if args.build:
            build_error: MeasureError | None = None
            try:
                build_module(root, module)
            except MeasureError as error:
                build_error = error
            try:
                resolved = assert_canonical_junction(root)
                print_junction("junction after: ", resolved)
            except ConfigError as error:
                if build_error is None:
                    raise
                print(
                    f"[build] {module}: junction check after a failed build: {error}",
                    file=sys.stderr,
                )
            if build_error is not None:
                build_failed = True
                module_entry["ok"] = False
                module_entry["error"] = str(build_error)
                errors.append(str(build_error))
                print(f"[build] {module}: FAILED: {build_error}", file=sys.stderr)
                any_failure = True
                continue

        if reccmp is None:
            reccmp = find_reccmp(root, args.reccmp)

        current_build = build_identity(root, module, target, build, reccmp)
        module_entry["analysis_build"] = {
            key: current_build.get(key)
            for key in ("path", "size", "mtime", "sha256", "reccmp_version")
        }

        out_dir = measurement_dir(root, args, module)
        for scope in scopes:
            label = scope_label(module, scope)
            try:
                current = measure(
                    root,
                    module,
                    target,
                    build,
                    scope=scope,
                    directory=out_dir,
                    reccmp=reccmp,
                )
            except MeasureError as error:
                module_entry["ok"] = False
                module_entry["error"] = str(error)
                errors.append(str(error))
                print(f"{label}: measure failed: {error}", file=sys.stderr)
                any_failure = True
                continue

            path = baseline_path(directory, module, scope)
            if args.set_baseline:
                existing = None
                if path.exists():
                    try:
                        existing = load_baseline(path, expected_scope=scope)
                    except ConfigError:
                        if not args.force:
                            raise
                if existing is not None:
                    build_check = compare_build_identity(
                        existing.get("build"), current_build
                    )
                    if build_check["same"] is not True and build_check["line"]:
                        severity = "INFO" if args.allow_relink else "WARN"
                        print(
                            f"{severity}: {label}: {build_check['line']}",
                            file=sys.stderr,
                        )
                empty = parse_document(
                    {"data": [], "function_count": 0}, "<empty>", module
                )
                gate = compare(
                    existing or empty,
                    current,
                    epsilon=args.epsilon,
                    allow_rename=args.allow_rename,
                    scope=scope,
                )
                wrote, refused, reason = record_baseline(
                    path=path,
                    current=current,
                    module=module,
                    target=target,
                    scope=scope,
                    root=root,
                    force=args.force,
                    epsilon=args.epsilon,
                    allow_rename=args.allow_rename,
                    display_result=gate if existing is not None else None,
                    verbose=args.verbose,
                    label=label,
                    quiet=args.json,
                    build=current_build,
                )
                gate["build"] = current_build
                gate["baseline_written"] = wrote
                gate["baseline_refused"] = refused
                gate["gate_ok"] = gate["ok"]
                gate["ok"] = wrote and not refused
                if refused:
                    gate["baseline_refusal"] = reason
                    any_failure = True
                module_entry["scopes"].append(gate)
                continue

            baseline = load_baseline(path, expected_scope=scope)
            result = compare(
                baseline,
                current,
                epsilon=args.epsilon,
                allow_rename=args.allow_rename,
                scope=scope,
            )
            build_check = compare_build_identity(
                baseline.get("build"), current_build
            )
            result["build_check"] = build_check
            if build_check["same"] is not True and build_check["line"]:
                severity = "INFO" if args.allow_relink else "WARN"
                print(f"{severity}: {label}: {build_check['line']}", file=sys.stderr)
            module_entry["scopes"].append(result)
            if not result["ok"]:
                any_failure = True
                module_entry["ok"] = False
            if not args.json:
                print_result(result, verbose=args.verbose, label=label)

        if module_entry["scopes"] and not all(
            scope_result["ok"] for scope_result in module_entry["scopes"]
        ):
            module_entry["ok"] = False

    if args.build:
        try:
            resolved = assert_canonical_junction(root)
            print_junction("junction final: ", resolved)
        except ConfigError as error:
            if not build_failed:
                raise
            print(
                f"[build] junction check after a failed build: {error}",
                file=sys.stderr,
            )

    if args.json:
        print(
            json.dumps(
                {"ok": not any_failure, "modules": summary_modules, "errors": errors},
                indent=2,
            )
        )
    return 0 if not any_failure else 1


# --------------------------------------------------------------------------
# CLI


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description="Gate the reccmp row ledger against a stored baseline.",
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument(
        "--module",
        action="append",
        metavar="NAME",
        help="measure this analysis build (repeatable)",
    )
    parser.add_argument("--all", action="store_true", help="every target in reccmp-build.yml")
    parser.add_argument("--nolib", action="store_true", help="nolib scope only")
    parser.add_argument("--build", action="store_true", help="build the module first")
    parser.add_argument(
        "--jobs",
        type=int,
        metavar="N",
        help="builds are serial; more than one module needs --jobs 1",
    )
    parser.add_argument(
        "--set-baseline",
        action="store_true",
        help="record the measured ledger as the baseline",
    )
    parser.add_argument(
        "--force",
        action="store_true",
        help="overwrite a baseline even when it is better or the gate fails",
    )
    parser.add_argument(
        "--allow-rename",
        action="store_true",
        help="a changed name is not a mispair (still reported)",
    )
    parser.add_argument(
        "--allow-relink",
        action="store_true",
        help="print the different-analysis-build warning as INFO (still reported)",
    )
    parser.add_argument(
        "--epsilon",
        type=float,
        default=DEFAULT_EPSILON,
        help=f"matching tolerance (default {DEFAULT_EPSILON})",
    )
    parser.add_argument("--json", action="store_true", help="print a summary JSON")
    parser.add_argument("--verbose", action="store_true", help="also print up/below100 rows")
    parser.add_argument(
        "--out",
        metavar="DIR",
        help="measurement directory (default k3_source/BUILD/reccmp/regress/<module>)",
    )
    parser.add_argument(
        "--baseline-dir",
        metavar="DIR",
        help="baseline directory (default tools/recon/regress)",
    )
    parser.add_argument(
        "--reccmp",
        metavar="PATH",
        help="path to reccmp-reccmp",
    )
    parser.add_argument(
        "--check-json",
        nargs=2,
        metavar=("BASE.json", "CUR.json"),
        help="offline compare; either side may be a compact baseline",
    )
    parser.add_argument(
        "--scope",
        choices=("nolib", "full"),
        default=None,
        help="scope label for --check-json (default nolib)",
    )
    return parser


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = build_parser()
    args = parser.parse_args(argv)

    if args.epsilon < 0:
        raise ConfigError("--epsilon must be >= 0")
    if args.jobs is not None and args.jobs < 1:
        raise ConfigError("--jobs must be >= 1")

    if args.check_json:
        if args.module or args.all or args.build or args.out:
            raise ConfigError(
                "--check-json does not take --module/--all/--build/--out "
                "(it neither builds nor measures)"
            )
        if args.scope is None:
            args.scope = "nolib"
    else:
        if args.scope is not None:
            raise ConfigError("--scope only applies to --check-json")
        if args.all and args.module:
            raise ConfigError("use either --module or --all, not both")
        if not args.all and not args.module:
            raise ConfigError("give --module, --all, or --check-json")
    return args


def main(argv: list[str] | None = None) -> int:
    try:
        args = parse_args(argv)
        if args.check_json:
            return run_check_json(args)
        return run_modules(args)
    except ConfigError as error:
        print(f"error: {error}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
