"""Re-classify published coverage gaps with the PE section offset mapping.

The original coverage code assumed ``file_offset = VA - image_base``. That is
wrong for the Debug builds whose ``.text`` has RVA ``0x1000`` and raw offset
``0x200``, so gaps that were pure ``0xCC`` padding were reported as code. This
repairs the existing ``coverage.json`` files without reopening IDA or Ghidra.
"""

from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from dumpkit.assemble import _binary_image, enrich_gaps  # noqa: E402
from dumpkit.contract import write_json  # noqa: E402
from dumpkit.coverage import classify_gaps  # noqa: E402

_REPO_ROOT = Path(__file__).resolve().parents[2]


def _read(path: Path) -> dict:
    return json.loads(Path(path).read_text(encoding="utf-8"))


def repair_module(module_dir: Path, bin_root: Path) -> bool:
    """Recompute one module's coverage document; return whether it changed."""
    module_dir = Path(module_dir)
    coverage_path = module_dir / "coverage.json"
    if not coverage_path.is_file():
        return False
    coverage = _read(coverage_path)
    manifest = _read(module_dir / "manifest.json")
    overview = _read(module_dir / "overview.json")

    binary = Path(bin_root) / "Modules" / manifest["binary"]
    if not binary.is_file():
        binary = Path(bin_root) / manifest["binary"]
    if not binary.is_file():
        return False

    image_base = int(overview["image_base"])
    data, offset_of = _binary_image(
        {"binary_path": str(binary), "image_base": image_base}, module_dir
    )
    if data is None or offset_of is None:
        return False

    procedures = _read(module_dir / "procedures.json")
    intervals = sorted(
        (int(item["addr"], 16), int(item["addr"], 16) + int(item["size"]))
        for item in procedures
    )
    data_ranges = [
        (int(start, 16), int(end, 16))
        for start, end in coverage.get("data_ranges", [])
    ]

    for phase in ("before", "after"):
        gaps = [
            (int(entry["start"], 16), int(entry["end"], 16))
            for entry in coverage.get(phase, {}).get("gaps", [])
        ]
        classified = classify_gaps(
            data, image_base, gaps, data_ranges, offset_of
        )
        enriched = enrich_gaps(
            classified, data, image_base, intervals, offset_of
        )
        coverage[phase] = {
            "gaps": enriched,
            "gap_count": len(enriched),
            "unexplained": [
                gap["start"] for gap in enriched
                if gap.get("status") == "unexplained"
            ],
        }

    write_json(coverage_path, coverage)
    return True


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="repair_coverage.py")
    parser.add_argument("--rea-root", type=Path, default=_REPO_ROOT / "ref" / "rea")
    parser.add_argument("--bin-root", type=Path, default=_REPO_ROOT / "ref")
    parser.add_argument("--provider", choices=["ida", "ghidra", "both"], default="both")
    args = parser.parse_args(argv)

    providers = ["ida", "ghidra"] if args.provider == "both" else [args.provider]
    changed = 0
    for provider in providers:
        base = args.rea_root / provider
        if not base.is_dir():
            continue
        for module_dir in sorted(base.iterdir(), key=lambda item: item.name.lower()):
            if not module_dir.is_dir() or module_dir.name.startswith("."):
                continue
            if repair_module(module_dir, args.bin_root):
                changed += 1
    print(f"repaired {changed} module tree(s)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
