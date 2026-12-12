"""Fail-closed build-root preflight for the gate and ``funcover``.

    python tools/recon/preflight.py --only battle_interface
    python tools/recon/preflight.py --all

Compares the absolute ``__FILE__`` literals of the our-side image with the
reference image by logical path (after ``d:\\work\\k3\\drive_v2``) and length.
Any our-side literal without a ref counterpart at the same logical path and
length refuses the run with a ``SetupError`` naming both lengths.
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import compare  # noqa: E402
from funcmatch import inventory, preflight  # noqa: E402
from funcmatch.errors import SetupError  # noqa: E402

REPO_ROOT = Path(__file__).resolve().parents[2]


def check_images(ref_image, our_image, module: str) -> None:
    """Raise ``SetupError`` when *our_image* drifted from the build root."""
    preflight.check_images(ref_image, our_image, module)


def check_pair(ref_path: Path, our_path: Path, module: str) -> None:
    """Run the preflight on two image files, without dumps or verdicts."""
    try:
        ref_image = compare.load_image(Path(ref_path))
        our_image = compare.load_image(Path(our_path))
    except (OSError, ValueError) as exc:
        raise SetupError(f"{module}: preflight cannot read images: {exc}") from exc
    check_images(ref_image, our_image, module)


def _ref_path(module: str, ref_root: Path) -> Path:
    recovered = ref_root / "dmc-original" / "Modules" / f"{module}.dll"
    if recovered.is_file():
        return recovered
    if module.casefold() == "engine":
        return ref_root / "ENGINE.exe"
    return ref_root / "Modules" / f"{module}.dll"


def _our_path(module: str, ours_root: Path) -> Path:
    if module.casefold() == "engine":
        return ours_root / "ENGINE" / "ENGINE.exe"
    return ours_root / "ENGINE" / "modules" / f"{module}.dll"


def _module_names(ref_root: Path) -> list[str]:
    modules = ref_root / "Modules"
    names = [path.stem for path in sorted(modules.glob("*.dll"))] if modules.is_dir() else []
    return names


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Refuse a build whose __FILE__ literals drifted from the build root."
    )
    parser.add_argument("--ref", type=Path, default=REPO_ROOT / "ref")
    parser.add_argument("--ours", type=Path, default=inventory.DEFAULT_OURS)
    parser.add_argument("--only", action="append", default=[])
    parser.add_argument("--all", action="store_true")
    args = parser.parse_args(argv)

    if not args.only and not args.all:
        parser.error("either --only MODULE or --all is required")

    modules = list(args.only) if args.only else _module_names(args.ref)
    failures = 0
    for module in modules:
        our_path = _our_path(module, args.ours)
        if not our_path.is_file():
            continue
        try:
            check_pair(_ref_path(module, args.ref), our_path, module)
            print(f"{module}: OK")
        except SetupError as exc:
            failures += 1
            print(f"{module}: {exc}", file=sys.stderr)
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
