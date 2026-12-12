"""Explain one reference function against our build.

The ref block always works from the offline dump. When a ``.map`` and DLL are
available it adds the matched our-side function and the ``pdiff2`` output;
without them it says so and still succeeds.
"""

from __future__ import annotations

import argparse
import subprocess
import sys
from pathlib import Path

_REPO_ROOT = Path(__file__).resolve().parents[2]
_RECON_DIR = _REPO_ROOT / "tools" / "recon"
_DUMP_DIR = _REPO_ROOT / "tools" / "rea-dump"
for _path in (_RECON_DIR, _DUMP_DIR):
    if str(_path) not in sys.path:
        sys.path.insert(0, str(_path))

import order  # noqa: E402
from show import DEFAULT_REF_ROOT, show  # noqa: E402


def _pair_for(pairs, address: int):
    for pair in pairs:
        if pair.ref.addr <= address < pair.ref.addr + pair.ref.size:
            return pair
    return None


def explain(
    module: str,
    address: int,
    *,
    ref_root: Path = DEFAULT_REF_ROOT,
    ours: Path = Path(r"D:\work\k3\drive_v2"),
    map_path: Path | None = None,
    dll: Path | None = None,
) -> str:
    """Return a Markdown explanation of the reference function."""
    try:
        lines = [show(module, address, ref_root=ref_root)]
    except LookupError as exc:
        return f"ref side unavailable: {exc}"

    try:
        map_file = (
            Path(map_path) if map_path else order._load_map_for(module, Path(ours))
        )
        dll_file = Path(dll) if dll else order._dll_for(module, Path(ours))
        dump_dir = order._dump_for(module, Path(ref_root))
        our_funcs = order.our_functions(map_file, dll_file)
        result = order.analyse(module, dump_dir, our_funcs)
    except FileNotFoundError as exc:
        lines.append(f"our side unavailable: {exc}")
        return "\n".join(lines)
    except Exception as exc:  # noqa: BLE001 - a missing build is not fatal
        lines.append(f"our side unavailable: {exc}")
        return "\n".join(lines)

    pair = _pair_for(result["pairs"], address)
    if pair is None:
        lines.append("our side: no matched function for this ref address")
        return "\n".join(lines)

    lines.append(
        f"our side: {pair.our.unit} {pair.our.names[0]} "
        f"0x{pair.our.addr:08X} size 0x{pair.our.size:X} "
        f"(matched by {pair.by})"
    )
    diff = subprocess.run(
        [
            sys.executable,
            str(_RECON_DIR / "analysis" / "pdiff2.py"),
            module,
            hex(pair.ref.addr),
            hex(pair.ref.size),
            hex(pair.our.addr),
            hex(pair.our.size),
        ],
        cwd=_REPO_ROOT,
        capture_output=True,
        text=True,
    )
    if diff.stdout.strip():
        lines.extend(["", "### pdiff2", "", diff.stdout.strip()])
    if diff.returncode:
        lines.append(f"pdiff2 failed ({diff.returncode}): {diff.stderr.strip()}")
    return "\n".join(lines)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        prog="explain.py", description="Explain one ref function against our build."
    )
    parser.add_argument("--module", required=True)
    parser.add_argument("--addr", required=True)
    parser.add_argument("--ref-root", type=Path, default=DEFAULT_REF_ROOT)
    parser.add_argument(
        "--ours", type=Path, default=Path(r"D:\work\k3\drive_v2")
    )
    parser.add_argument("--map", type=Path, default=None)
    parser.add_argument("--dll", type=Path, default=None)
    args = parser.parse_args(argv)
    print(
        explain(
            args.module,
            int(args.addr, 16),
            ref_root=args.ref_root,
            ours=args.ours,
            map_path=args.map,
            dll=args.dll,
        )
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
