"""Diff ref and our-side pseudocode for one function.

The ref side comes from ``ref/rea/ida`` and our side from
``ref/rea-ours/ida`` (produced by ``dump.py --side ours``). If only a ref
address is given, the ref-vs-ours pair is found through ``order.py`` and the
build map/DLL.
"""

from __future__ import annotations

import argparse
import difflib
import json
import sys
from pathlib import Path

_REPO_ROOT = Path(__file__).resolve().parents[2]
_RECON_DIR = _REPO_ROOT / "tools" / "recon"
_DUMP_DIR = _REPO_ROOT / "tools" / "rea-dump"
for _path in (_RECON_DIR, _DUMP_DIR):
    if str(_path) not in sys.path:
        sys.path.insert(0, str(_path))

DEFAULT_REF_ROOT = _REPO_ROOT / "ref" / "rea" / "ida"
DEFAULT_OURS_ROOT = _REPO_ROOT / "ref" / "rea-ours" / "ida"
DEFAULT_OURS_BUILD = Path(r"D:\work\k3\drive_v2")


def _read_json(path: Path):
    return json.loads(Path(path).read_text(encoding="utf-8"))


def _addr(value) -> int:
    return value if isinstance(value, int) else int(str(value), 16)


def _addr_text(value: int) -> str:
    return f"0x{value:08X}"


def _module_dir(root: Path, module: str) -> Path:
    root = Path(root)
    direct = root / module
    if direct.is_dir():
        return direct
    if root.is_dir():
        for child in root.iterdir():
            if child.is_dir() and child.name.lower() == module.lower():
                return child
    raise LookupError(f"no dump for {module} under {root}")


def _find(procedures: list[dict], address: int) -> dict:
    for entry in procedures:
        start = _addr(entry["addr"])
        if start <= address < start + int(entry.get("size", 0)):
            return entry
    raise LookupError(f"no function contains {_addr_text(address)}")


def _pseudo_text(module_dir: Path, address: int) -> str:
    functions = module_dir / "pseudocode" / "functions"
    for name in (f"{address:X}.c", f"{address:X}.c.error.txt"):
        path = functions / name
        if path.is_file():
            return path.read_text(encoding="utf-8", errors="replace")
    raise LookupError(
        f"no pseudocode for {_addr_text(address)} under {module_dir}"
    )


def _body(text: str) -> list[str]:
    """Drop the rea-dump header comments and leading blank lines."""
    lines = text.splitlines()
    index = 0
    while index < len(lines) and (
        lines[index].startswith("//") or not lines[index].strip()
    ):
        index += 1
    return lines[index:]


def _pair_for_ref(
    module: str,
    ref_addr: int,
    ref_root: Path,
    ours_build: Path,
    map_path: Path | None,
    dll: Path | None,
) -> int:
    import order  # noqa: PLC0415 - imported only when a pair lookup is needed

    try:
        map_file = Path(map_path) if map_path else order._load_map_for(module, Path(ours_build))
        dll_file = Path(dll) if dll else order._dll_for(module, Path(ours_build))
        dump_dir = order._dump_for(module, Path(ref_root))
        result = order.analyse(module, dump_dir, order.our_functions(map_file, dll_file))
    except FileNotFoundError as exc:
        raise LookupError(
            f"cannot match our side: {exc}; pass --our-addr"
        ) from exc
    for pair in result["pairs"]:
        if pair.ref.addr <= ref_addr < pair.ref.addr + pair.ref.size:
            return pair.our.addr
    raise LookupError(f"no our-side pair for ref {_addr_text(ref_addr)}")


def compare_pseudo(
    module: str,
    ref_addr: int,
    our_addr: int | None = None,
    *,
    ref_root: Path = DEFAULT_REF_ROOT,
    ours_root: Path = DEFAULT_OURS_ROOT,
    ours_build: Path = DEFAULT_OURS_BUILD,
    map_path: Path | None = None,
    dll: Path | None = None,
    context: int = 3,
) -> str:
    """Return a Markdown block with the ref/our pseudocode diff."""
    ref_dir = _module_dir(ref_root, module)
    ours_dir = _module_dir(ours_root, module)
    ref_fns = _read_json(ref_dir / "procedures.json")
    ours_fns = _read_json(ours_dir / "procedures.json")
    ref_fn = _find(ref_fns, ref_addr)
    if our_addr is None:
        our_addr = _pair_for_ref(
            module, ref_addr, Path(ref_root), Path(ours_build), map_path, dll
        )
    our_fn = _find(ours_fns, our_addr)

    ref_body = _body(_pseudo_text(ref_dir, _addr(ref_fn["addr"])))
    our_body = _body(_pseudo_text(ours_dir, _addr(our_fn["addr"])))
    ref_start = _addr(ref_fn["addr"])
    our_start = _addr(our_fn["addr"])
    diff = list(
        difflib.unified_diff(
            ref_body,
            our_body,
            fromfile=f"ref/{module} {_addr_text(ref_start)} {ref_fn.get('name', '')}",
            tofile=f"ours/{module} {_addr_text(our_start)} {our_fn.get('name', '')}",
            n=context,
            lineterm="",
        )
    )
    lines = [
        f"## {module}",
        "",
        f"- ref: {_addr_text(ref_start)} {ref_fn.get('name', '')} "
        f"size 0x{int(ref_fn.get('size', 0)):X}",
        f"- ours: {_addr_text(our_start)} {our_fn.get('name', '')} "
        f"size 0x{int(our_fn.get('size', 0)):X}",
        "",
    ]
    if diff:
        lines.extend(["```diff", *diff, "```"])
    else:
        lines.append("pseudocode identical")
    return "\n".join(lines) + "\n"


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        prog="compare_pseudo.py",
        description="Diff ref and our-side pseudocode for one function.",
    )
    parser.add_argument("--module", required=True)
    parser.add_argument("--ref-addr", required=True)
    parser.add_argument("--our-addr", default=None)
    parser.add_argument("--ref-root", type=Path, default=DEFAULT_REF_ROOT)
    parser.add_argument("--ours-root", type=Path, default=DEFAULT_OURS_ROOT)
    parser.add_argument("--ours", type=Path, default=DEFAULT_OURS_BUILD)
    parser.add_argument("--map", type=Path, default=None)
    parser.add_argument("--dll", type=Path, default=None)
    parser.add_argument("--context", type=int, default=3)
    args = parser.parse_args(argv)

    try:
        print(
            compare_pseudo(
                args.module,
                int(args.ref_addr, 16),
                int(args.our_addr, 16) if args.our_addr else None,
                ref_root=args.ref_root,
                ours_root=args.ours_root,
                ours_build=args.ours,
                map_path=args.map,
                dll=args.dll,
                context=args.context,
            )
        )
    except LookupError as exc:
        print(f"compare_pseudo: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
