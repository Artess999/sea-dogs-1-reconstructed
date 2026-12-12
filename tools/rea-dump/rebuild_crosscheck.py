"""Rebuild ``crosscheck.json`` from existing IDA and Ghidra procedure lists.

An IDA-only refresh replaces the IDA tree and drops its crosscheck. The Ghidra
inventory is already on disk, so the crosscheck can be recomputed without
re-running Ghidra. This writes the same document into both provider trees.

A missing ``overview.json`` is treated as an empty overview (no section list),
so ``crosscheck`` keeps its documented no-sections fallback instead of
raising.
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from dumpkit.contract import write_json  # noqa: E402
from dumpkit.crosscheck import crosscheck  # noqa: E402
from dumpkit.raw import RawFunction  # noqa: E402

_REPO_ROOT = Path(__file__).resolve().parents[2]


def _read(path: Path) -> dict:
    return json.loads(Path(path).read_text(encoding="utf-8"))


def _functions(module_dir: Path) -> list[RawFunction]:
    procedures = _read(module_dir / "procedures.json")
    functions = []
    for item in procedures:
        address = int(str(item["addr"]), 16)
        pseudocode = module_dir / "pseudocode" / "functions" / f"{address:X}.c"
        functions.append(
            RawFunction(
                addr=address,
                size=int(item.get("size", 0)),
                name=str(item.get("name", "")),
                insns=[],
                pseudocode="x" if pseudocode.is_file() else None,
            )
        )
    return functions


def _meta(module_dir: Path, provider: str) -> dict:
    manifest = _read(module_dir / "manifest.json")
    survey = _read(module_dir / "survey.json")
    overview_path = module_dir / "overview.json"
    overview = _read(overview_path) if overview_path.is_file() else {}
    return {
        "binary": manifest["binary"],
        "sha256": manifest["sha256"],
        "provider": provider,
        "sections": overview.get("sections", []),
        "externals": [int(str(a), 16) for a in survey.get("externals", [])],
        "thunks": [int(str(a), 16) for a in survey.get("thunks", [])],
    }


def rebuild_module(ida_dir: Path, ghidra_dir: Path) -> dict:
    """Recompute one crosscheck and write it into both trees."""
    ida_dir = Path(ida_dir)
    ghidra_dir = Path(ghidra_dir)
    document = crosscheck(
        _meta(ida_dir, "ida"),
        _functions(ida_dir),
        _meta(ghidra_dir, "ghidra"),
        _functions(ghidra_dir),
    )
    write_json(ida_dir / "crosscheck.json", document)
    write_json(ghidra_dir / "crosscheck.json", document)
    return document


def _find(base: Path, module: str) -> Path | None:
    direct = base / module
    if direct.is_dir():
        return direct
    if base.is_dir():
        for child in base.iterdir():
            if child.is_dir() and child.name.lower() == module.lower():
                return child
    return None


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="rebuild_crosscheck.py")
    parser.add_argument("--rea-root", type=Path, default=_REPO_ROOT / "ref" / "rea")
    parser.add_argument("--only", default="")
    parser.add_argument(
        "--hints",
        type=Path,
        default=None,
        help="write ghidra_only entries as an --also hints file (requires --only)",
    )
    args = parser.parse_args(argv)

    ida_root = args.rea_root / "ida"
    ghidra_root = args.rea_root / "ghidra"
    modules = sorted(
        child.name
        for child in ida_root.iterdir()
        if child.is_dir() and not child.name.startswith(".")
    )
    if args.only:
        wanted = args.only.lower()
        modules = [name for name in modules if name.lower() == wanted]

    rebuilt = 0
    failed = 0
    for module in modules:
        ida_dir = _find(ida_root, module)
        ghidra_dir = _find(ghidra_root, module)
        if ida_dir is None or ghidra_dir is None:
            continue
        try:
            document = rebuild_module(ida_dir, ghidra_dir)
        except Exception as exc:  # noqa: BLE001 - one module must not sink the run
            failed += 1
            print(f"== {module}: FAILED: {exc}", file=sys.stderr)
            continue
        rebuilt += 1
        print(
            f"== {module}: ok={document['ok']} "
            f"same_start={document['same_start']} "
            f"ghidra_only={len(document['ghidra_only'])}"
        )
    if args.hints:
        if len(modules) != 1:
            parser.error("--hints requires exactly one module (--only)")
        ida_dir = _find(ida_root, modules[0])
        document = _read(ida_dir / "crosscheck.json")
        lines = [
            f"{entry['address']} {entry.get('size', 0)}"
            for entry in document.get("ghidra_only", [])
        ]
        args.hints.write_text(
            "\n".join(lines) + ("\n" if lines else ""),
            encoding="utf-8",
            newline="\n",
        )
        print(f"wrote {len(lines)} hint(s) to {args.hints}")

    print(f"rebuilt={rebuilt} failed={failed}")
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
