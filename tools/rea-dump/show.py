"""Print one reference function: metadata, xrefs, asserts, asm and pseudocode.

``show`` is the ref-only half of ``tools/recon/explain.py``. It needs only the
published dump, so it works on a machine without a build tree.
"""

from __future__ import annotations

import argparse
import json
from pathlib import Path

_REPO_ROOT = Path(__file__).resolve().parents[2]
DEFAULT_REF_ROOT = _REPO_ROOT / "ref" / "rea" / "ida"


def _read_json(path: Path):
    try:
        return json.loads(Path(path).read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return None


def _addr(value) -> int:
    return value if isinstance(value, int) else int(str(value), 16)


def _addr_text(value: int) -> str:
    return f"0x{value:08X}"


def _module_dir(module: str, ref_root: Path) -> Path:
    ref_root = Path(ref_root)
    direct = ref_root / module
    if direct.is_dir():
        return direct
    if ref_root.is_dir():
        for child in ref_root.iterdir():
            if child.is_dir() and child.name.lower() == module.lower():
                return child
    raise LookupError(f"no dump for {module} under {ref_root}")


def show(
    module: str,
    address: int,
    *,
    ref_root: Path = DEFAULT_REF_ROOT,
    provider: str = "ida",
) -> str:
    """Return a Markdown block for the function containing *address*."""
    if ref_root == DEFAULT_REF_ROOT and provider != "ida":
        ref_root = _REPO_ROOT / "ref" / "rea" / provider
    module_dir = _module_dir(module, Path(ref_root))
    procedures = _read_json(module_dir / "procedures.json")
    if not isinstance(procedures, list):
        raise LookupError(f"no procedures.json under {module_dir}")

    match = None
    for procedure in procedures:
        start = _addr(procedure["addr"])
        size = int(procedure.get("size", 0))
        if start <= address < start + size:
            match = procedure
            break
    if match is None:
        raise LookupError(
            f"no function contains {_addr_text(address)} in {module_dir}"
        )

    start = _addr(match["addr"])
    address_text = _addr_text(start)
    files = ", ".join(match.get("files") or []) or "-"
    lines = [
        f"## {provider}/{module_dir.name} {address_text} "
        f"{match.get('name', '')}",
        "",
        f"- size: {match.get('size')}",
        f"- files: {files}",
    ]

    xrefs = _read_json(module_dir / "xrefs.json") or {}
    for entry in xrefs.get("functions", []):
        if _addr(entry.get("address", 0)) != start:
            continue
        callers = ", ".join(entry.get("callers") or []) or "-"
        callees = ", ".join(entry.get("callees") or []) or "-"
        lines.append(f"- callers: {callers}")
        lines.append(f"- callees: {callees}")
        for item in entry.get("strings") or []:
            lines.append(f"- string {item.get('address')}: {item.get('value')}")
        break

    hints = _read_json(module_dir / "lines.json") or {}
    for hint in hints.get("hints", []):
        if str(hint.get("function", "")).lower() == address_text.lower():
            lines.append(
                f"- assert {hint.get('file')} line {hint.get('line')}"
            )

    asm_path = module_dir / "asm" / f"{start:X}.asm"
    if asm_path.is_file():
        lines.extend(["", "### asm", "", asm_path.read_text(encoding="utf-8")])

    pseudo_path = module_dir / "pseudocode" / "functions" / f"{start:X}.c"
    if not pseudo_path.is_file():
        pseudo_path = (
            module_dir / "pseudocode" / "functions" / f"{start:X}.c.error.txt"
        )
    if pseudo_path.is_file():
        lines.extend(
            ["", "### pseudocode", "", pseudo_path.read_text(encoding="utf-8")]
        )
    else:
        lines.extend(["", "### pseudocode", "", "(missing)"])
    return "\n".join(lines)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        prog="show.py", description="Print one reference function."
    )
    parser.add_argument("--module", required=True)
    parser.add_argument("--addr", required=True)
    parser.add_argument("--provider", default="ida")
    parser.add_argument("--ref-root", type=Path, default=DEFAULT_REF_ROOT)
    args = parser.parse_args(argv)
    try:
        print(
            show(
                args.module,
                int(args.addr, 16),
                ref_root=args.ref_root,
                provider=args.provider,
            )
        )
    except LookupError as exc:
        print(f"show: {exc}", flush=True)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
