"""SQLite FTS5 index over the published dump tree.

The index is a local cache: it never replaces the JSON contract, and a failed
rebuild leaves the previous database in place. It answers the questions the
filesystem cannot answer cheaply: which function contains an address, which
functions reference a source file, and which functions mention a string.
"""

from __future__ import annotations

import argparse
import datetime as _dt
import json
import os
import re
import sqlite3
import sys
from pathlib import Path

from .contract import source_stems_from_text

_REPO_ROOT = Path(__file__).resolve().parents[3]
_SCHEMA_VERSION = 1

_SCHEMA = """
CREATE TABLE meta (key TEXT PRIMARY KEY, value TEXT);
CREATE TABLE modules (
    name TEXT, provider TEXT, binary TEXT, procedures INTEGER,
    failed INTEGER, gaps INTEGER, generated_at TEXT,
    PRIMARY KEY (name, provider)
);
CREATE TABLE functions (
    id INTEGER PRIMARY KEY, module TEXT, provider TEXT, addr INTEGER,
    size INTEGER, name TEXT, files TEXT, alias TEXT,
    pseudo_path TEXT, asm_path TEXT
);
CREATE TABLE strings (
    id INTEGER PRIMARY KEY, module TEXT, provider TEXT, function INTEGER,
    addr INTEGER, value TEXT
);
CREATE TABLE lines (
    module TEXT, provider TEXT, file TEXT, line INTEGER, address INTEGER
);
CREATE TABLE xrefs (
    module TEXT, provider TEXT, src INTEGER, dst INTEGER, kind TEXT
);
CREATE TABLE vtables (
    id INTEGER PRIMARY KEY, module TEXT, provider TEXT, addr INTEGER, name TEXT
);
CREATE TABLE vtable_entries (
    vtable INTEGER, slot INTEGER, addr INTEGER
);
CREATE TABLE globals (
    module TEXT, provider TEXT, addr INTEGER, size INTEGER, name TEXT, kind TEXT
);
CREATE VIRTUAL TABLE functions_fts USING fts5(name, files, alias, module);
CREATE VIRTUAL TABLE strings_fts USING fts5(value, module);
"""


def _read_json(path: Path) -> dict:
    try:
        value = json.loads(Path(path).read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return {}
    return value if isinstance(value, dict) else {}


def _addr(value) -> int:
    return value if isinstance(value, int) else int(str(value), 16)


def _files_text(values) -> str:
    stems = set()
    for value in values or []:
        name = re.split(r"[\\/]", str(value))[-1]
        stems.add(name.rsplit(".", 1)[0].lower())
    return " ".join(sorted(stems))


def _pseudo_path(module_dir: Path, provider: str, address: int) -> str:
    for suffix in (".c", ".c.error.txt"):
        path = (
            module_dir
            / "pseudocode"
            / "functions"
            / f"{address:X}{suffix}"
        )
        if path.is_file():
            return path.relative_to(module_dir).as_posix()
    return ""


def _asm_path(module_dir: Path, provider: str, address: int) -> str:
    path = module_dir / "asm" / f"{address:X}.asm"
    if path.is_file():
        return path.relative_to(module_dir).as_posix()
    return ""


def _create(connection: sqlite3.Connection) -> None:
    connection.executescript(_SCHEMA)


def _insert_module(
    connection: sqlite3.Connection,
    rea_root: Path,
    provider: str,
    module_dir: Path,
    counts: dict,
) -> None:
    procedures = json.loads(
        (module_dir / "procedures.json").read_text(encoding="utf-8")
    )
    manifest = _read_json(module_dir / "manifest.json")
    xrefs = _read_json(module_dir / "xrefs.json")
    lines = _read_json(module_dir / "lines.json")
    vtables = _read_json(module_dir / "vtables.json")
    globals_doc = _read_json(module_dir / "globals.json")
    crosscheck = _read_json(module_dir / "crosscheck.json")

    aliases_by_addr: dict[int, list[str]] = {}
    for entry in crosscheck.get("name_aliases", []):
        try:
            address = _addr(entry["address"])
        except (KeyError, TypeError, ValueError):
            continue
        name = entry.get("ghidra")
        if name:
            aliases_by_addr.setdefault(address, []).append(str(name))

    name = module_dir.name
    counts["modules"] += 1
    manifest_counts = manifest.get("counts") or {}
    connection.execute(
        "INSERT INTO modules VALUES (?,?,?,?,?,?,?)",
        (
            name,
            provider,
            manifest.get("binary", ""),
            manifest_counts.get("procedures", len(procedures)),
            manifest_counts.get("pseudocode_failed", 0),
            manifest_counts.get("gaps_unexplained", 0),
            manifest.get("generated_at", ""),
        ),
    )

    xref_by_addr = {
        _addr(entry["address"]): entry
        for entry in xrefs.get("functions", [])
    }

    for procedure in procedures:
        address = _addr(procedure["addr"])
        files = _files_text(procedure.get("files"))
        if not files:
            asm_path = module_dir / "asm" / f"{address:X}.asm"
            if asm_path.is_file():
                files = " ".join(
                    source_stems_from_text(
                        asm_path.read_text(encoding="utf-8", errors="replace")
                    )
                )
        names = list(procedure.get("names") or [])
        for alias_name in aliases_by_addr.get(address, []):
            if alias_name not in names:
                names.append(alias_name)
        alias = " | ".join(names)
        cursor = connection.execute(
            "INSERT INTO functions "
            "(module, provider, addr, size, name, files, alias, pseudo_path, asm_path) "
            "VALUES (?,?,?,?,?,?,?,?,?)",
            (
                name,
                provider,
                address,
                int(procedure.get("size", 0)),
                procedure.get("name", ""),
                files,
                alias,
                _pseudo_path(module_dir, provider, address),
                _asm_path(module_dir, provider, address),
            ),
        )
        connection.execute(
            "INSERT INTO functions_fts(rowid, name, files, alias, module) "
            "VALUES (?,?,?,?,?)",
            (cursor.lastrowid, procedure.get("name", ""), files, alias, name),
        )
        counts["functions"] += 1

        xref = xref_by_addr.get(address)
        if not xref:
            continue
        for item in xref.get("strings", []):
            string_cursor = connection.execute(
                "INSERT INTO strings "
                "(module, provider, function, addr, value) VALUES (?,?,?,?,?)",
                (
                    name,
                    provider,
                    address,
                    _addr(item["address"]),
                    str(item["value"]),
                ),
            )
            connection.execute(
                "INSERT INTO strings_fts(rowid, value, module) VALUES (?,?,?)",
                (string_cursor.lastrowid, str(item["value"]), name),
            )
            counts["strings"] += 1
        for caller in xref.get("callers", []):
            connection.execute(
                "INSERT INTO xrefs VALUES (?,?,?,?,?)",
                (name, provider, address, _addr(caller), "caller"),
            )
        for callee in xref.get("callees", []):
            connection.execute(
                "INSERT INTO xrefs VALUES (?,?,?,?,?)",
                (name, provider, address, _addr(callee), "callee"),
            )

    for hint in lines.get("hints", []):
        connection.execute(
            "INSERT INTO lines VALUES (?,?,?,?,?)",
            (
                name,
                provider,
                str(hint.get("file", "")),
                int(hint.get("line", 0)),
                _addr(hint.get("address", 0)),
            ),
        )
    for vtable in vtables.get("vtables", []):
        vtable_cursor = connection.execute(
            "INSERT INTO vtables (module, provider, addr, name) VALUES (?,?,?,?)",
            (
                name,
                provider,
                _addr(vtable["address"]),
                vtable.get("name", ""),
            ),
        )
        for entry in vtable.get("entries", []):
            connection.execute(
                "INSERT INTO vtable_entries VALUES (?,?,?)",
                (
                    vtable_cursor.lastrowid,
                    int(entry.get("slot", 0)),
                    _addr(entry["address"]),
                ),
            )
    for item in globals_doc.get("globals", []):
        connection.execute(
            "INSERT INTO globals VALUES (?,?,?,?,?,?)",
            (
                name,
                provider,
                _addr(item["address"]),
                int(item.get("size", 0)),
                item.get("name", ""),
                item.get("kind", ""),
            ),
        )


def build_index(
    rea_root: Path, out_path: Path, *, provider: str = "ida"
) -> dict:
    """Build the index atomically; return the row counts."""
    rea_root = Path(rea_root)
    out_path = Path(out_path)
    providers = ["ida", "ghidra"] if provider == "both" else [provider]
    tmp = out_path.with_name(out_path.name + ".tmp")
    if tmp.exists():
        tmp.unlink()
    out_path.parent.mkdir(parents=True, exist_ok=True)

    counts = {"modules": 0, "functions": 0, "strings": 0}
    connection = sqlite3.connect(tmp)
    try:
        _create(connection)
        for current in providers:
            base = rea_root / current
            if not base.is_dir():
                continue
            for module_dir in sorted(
                base.iterdir(), key=lambda item: item.name.lower()
            ):
                if not module_dir.is_dir() or module_dir.name.startswith("."):
                    continue
                _insert_module(
                    connection, rea_root, current, module_dir, counts
                )
        connection.execute(
            "INSERT INTO meta VALUES (?,?)",
            ("schema_version", str(_SCHEMA_VERSION)),
        )
        connection.execute(
            "INSERT INTO meta VALUES (?,?)",
            ("built_at", _dt.datetime.now(_dt.timezone.utc)
             .replace(microsecond=0).isoformat()),
        )
        connection.execute(
            "INSERT INTO meta VALUES (?,?)", ("rea_root", str(rea_root))
        )
        for key, value in counts.items():
            connection.execute(
                "INSERT INTO meta VALUES (?,?)", (key, str(value))
            )
        connection.commit()
    except BaseException:
        connection.close()
        try:
            tmp.unlink()
        except OSError:
            pass
        raise
    connection.close()
    os.replace(tmp, out_path)
    counts["built_at"] = _dt.datetime.now(_dt.timezone.utc).replace(
        microsecond=0
    ).isoformat()
    return counts


def _fts_query(text: str) -> str:
    tokens = re.findall(r"[A-Za-z0-9_]+", text)
    return " ".join(f"{token}*" for token in tokens)


def search(
    out_path: Path,
    *,
    module: str | None = None,
    addr: int | None = None,
    name: str | None = None,
    string: str | None = None,
    file: str | None = None,
    limit: int = 20,
) -> list[dict]:
    """Query the index; a missing database raises ``FileNotFoundError``."""
    out_path = Path(out_path)
    if not out_path.is_file():
        raise FileNotFoundError(out_path)
    connection = sqlite3.connect(f"file:{out_path}?mode=ro", uri=True)
    connection.row_factory = sqlite3.Row
    try:
        params: list = []
        conditions: list[str] = []
        if name:
            query = _fts_query(name)
            if not query:
                return []
            source = (
                "FROM functions_fts "
                "JOIN functions f ON f.id = functions_fts.rowid"
            )
            conditions.append("functions_fts MATCH ?")
            params.append(query)
            distinct = ""
        elif string:
            query = _fts_query(string)
            if not query:
                return []
            source = (
                "FROM strings_fts "
                "JOIN strings st ON st.id = strings_fts.rowid "
                "JOIN functions f ON f.addr = st.function "
                "AND f.module = st.module AND f.provider = st.provider"
            )
            conditions.append("strings_fts MATCH ?")
            params.append(query)
            distinct = "DISTINCT "
        else:
            source = "FROM functions f"
            distinct = ""

        if module:
            conditions.append("lower(f.module) = lower(?)")
            params.append(module)
        if file:
            stem = re.split(r"[\\/]", file)[-1].rsplit(".", 1)[0].lower()
            conditions.append("(' ' || lower(f.files) || ' ') LIKE ?")
            params.append(f"% {stem} %")

        if addr is None:
            where = f"WHERE {' AND '.join(conditions)}" if conditions else ""
            sql = (
                f"SELECT {distinct}f.* {source} {where} "
                "ORDER BY f.module, f.addr LIMIT ?"
            )
            return [
                dict(row)
                for row in connection.execute(sql, [*params, limit]).fetchall()
            ]

        conditions_with_addr = conditions + [
            "f.addr <= ? AND ? < f.addr + f.size"
        ]
        where = f"WHERE {' AND '.join(conditions_with_addr)}"
        sql = (
            f"SELECT {distinct}f.* {source} {where} "
            "ORDER BY f.module, f.addr LIMIT ?"
        )
        rows = connection.execute(
            sql, [*params, addr, addr, limit]
        ).fetchall()
        if rows:
            return [dict(row) for row in rows]

        where = f"WHERE {' AND '.join(conditions)}" if conditions else ""
        sql = (
            f"SELECT {distinct}f.* {source} {where} "
            "ORDER BY abs(f.addr - ?) LIMIT ?"
        )
        rows = connection.execute(
            sql, [*params, addr, limit]
        ).fetchall()
        return [{**dict(row), "nearest": True} for row in rows]
    finally:
        connection.close()


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        prog="index.py", description="Build and query the dump index."
    )
    sub = parser.add_subparsers(dest="command", required=True)

    build = sub.add_parser("build")
    build.add_argument("--rea-root", type=Path, default=_REPO_ROOT / "ref" / "rea")
    build.add_argument(
        "--out", type=Path, default=_REPO_ROOT / "ref" / "rea" / "index.sqlite"
    )
    build.add_argument("--provider", choices=["ida", "ghidra", "both"], default="ida")

    find = sub.add_parser("find")
    find.add_argument(
        "--db", type=Path, default=_REPO_ROOT / "ref" / "rea" / "index.sqlite"
    )
    find.add_argument("--module", default=None)
    find.add_argument("--addr", default=None)
    find.add_argument("--name", default=None)
    find.add_argument("--string", default=None)
    find.add_argument("--file", default=None)
    find.add_argument("--limit", type=int, default=20)
    find.add_argument("--json", action="store_true")

    args = parser.parse_args(argv)
    if args.command == "build":
        counts = build_index(args.rea_root, args.out, provider=args.provider)
        print(f"{args.out}: {counts}")
        return 0

    try:
        addr = int(args.addr, 16) if args.addr else None
        rows = search(
            args.db,
            module=args.module,
            addr=addr,
            name=args.name,
            string=args.string,
            file=args.file,
            limit=args.limit,
        )
    except FileNotFoundError:
        print(f"no index at {args.db}; run: index.py build", file=sys.stderr)
        return 1
    if args.json:
        print(json.dumps(rows, ensure_ascii=False, indent=2))
        return 0
    for row in rows:
        print(
            f"{row['provider']}/{row['module']} "
            f"0x{row['addr']:08X} ({row['size']}) {row['name']} "
            f"files={row['files'] or '-'} alias={row['alias'] or '-'}"
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
