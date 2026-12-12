#!/usr/bin/env python3
"""Report vtable-match coverage per reccmp target.

``reccmp-vtable`` prints only the tables it managed to match: before the R6
rounds, LOCATION printed "Vtables found: 48, 100% match" while eight more
tables were referenced by code and never matched, because the annotation name
was wrong.  This script reports the other side of the ledger:

    target        matched  orig-unmatched  recomp-unmatched

``orig-unmatched`` counts VTABLE entities in the reference annotations that
failed to match a recompiled PDB vtable.  A nonzero value is always worth a
look: the usual causes are a namespaced ``class A::B {};`` annotation (the
parser drops the qualifier - use a namespace block) or a LIBRARY/FUNCTION
marker that took precedence over the VTABLE marker at the same address.

``recomp-unmatched`` counts our own PDB vtables with no reference match; some
of those are legitimate (the linker or COMDAT folding removed the table), so
the script treats them as information only.

Usage::

    python tools/reccmp/vtable_coverage.py                 # all targets
    python tools/reccmp/vtable_coverage.py LOCATION net
    python tools/reccmp/vtable_coverage.py --json reports/reccmp/vtable-coverage.json
    python tools/reccmp/vtable_coverage.py --fail-on-unmatched

The four fan-patch modules (LOCATION, SOUNDSERVICE, XINTERFACE, ENGINE) are
measured through their repaired reference under
``k3_source/BUILD/reccmp/<Target>/ref``; the others use ``ref/Modules``.
"""

from __future__ import annotations

import argparse
import json
import logging
import os
import sys

from reccmp.compare import Compare
from reccmp.project.detect import RecCmpPathsAction
from reccmp.types import EntityType, ImageId

import update_html


def read_user_paths(root: str) -> dict[str, str]:
    """target -> original binary path from reccmp-user.yml."""
    out: dict[str, str] = {}
    current = None
    path = os.path.join(root, "reccmp-user.yml")
    with open(path, encoding="utf-8") as fh:
        for line in fh:
            stripped = line.rstrip()
            if not stripped or stripped.lstrip().startswith("#"):
                continue
            if current is None:
                continue
            if stripped.startswith("    path:"):
                out[current] = stripped.split(":", 1)[1].strip()
                current = None
            elif not stripped.startswith(" "):
                current = None
            elif stripped.startswith("  ") and not stripped.startswith("    "):
                key = stripped.strip().rstrip(":")
                if key and ":" not in key:
                    current = key
    # The simple state machine above is deliberate: reccmp-user.yml has exactly
    # `  <target>:` followed by `    path: ...`.
    if not out:
        # Fall back to a key/value scan that ignores the indentation rules.
        target = None
        for line in open(path, encoding="utf-8"):
            if line.startswith("  ") and line.strip().endswith(":"):
                target = line.strip()[:-1]
            elif target and line.strip().startswith("path:"):
                out[target] = line.split(":", 1)[1].strip()
                target = None
    return out


def make_target(ref: str, build: dict[str, str], annotations: str):
    paths = [ref, build["path"], build["pdb"], annotations]
    action = RecCmpPathsAction(option_strings=["--paths"], dest="target")
    namespace = type("Namespace", (), {})()
    action(None, namespace, paths, "--paths")
    return namespace.target


def is_vtable(entity) -> bool:
    kind = entity.get("type")
    return kind in (EntityType.VTABLE, EntityType.VTABLE.value)


def unmatched_vtables(engine, image: ImageId) -> list[tuple[int, str | None]]:
    return [
        (entity.addr(image), entity.best_name())
        for entity in engine._db.unmatched(image)
        if is_vtable(entity)
    ]


def main() -> int:
    # The compare logger's ambiguity warnings are noise for a coverage table.
    logging.disable(logging.WARNING)

    root = update_html.repo_root()
    builds = update_html.read_builds(root)
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("targets", nargs="*", help="target ids (default: all)")
    parser.add_argument("--json", help="write the details to this path")
    parser.add_argument(
        "--fail-on-unmatched",
        action="store_true",
        help="exit 1 if any reference vtable stays unmatched",
    )
    parser.add_argument(
        "--list", action="store_true", help="list the unmatched entity names"
    )
    args = parser.parse_args()

    wanted = {t.lower() for t in args.targets}
    unknown = wanted - {t.lower() for t in builds}
    if unknown:
        raise SystemExit("unknown targets: " + ", ".join(sorted(unknown)))
    targets = [t for t in builds if not wanted or t.lower() in wanted]

    user_paths = read_user_paths(root)
    annotations = os.path.join(root, "reccmp", "annotations")
    report: dict[str, dict] = {}
    failures = 0

    print(f"{'target':<20} {'matched':>8} {'orig-unm':>9} {'recomp-unm':>11}")
    for target in targets:
        build = builds[target]
        ref = update_html.repaired_ref(root, target, build["path"])
        if ref is None:
            ref = user_paths.get(target)
        if not ref or not os.path.isfile(ref):
            print(f"{target:<20} {'-':>8} {'-':>9} {'-':>11}  (no reference)")
            continue

        try:
            engine = Compare.from_target(make_target(ref, build, annotations))
            matched = list(engine.get_vtables())
            orig_unmatched = unmatched_vtables(engine, ImageId.ORIG)
            recomp_unmatched = unmatched_vtables(engine, ImageId.RECOMP)
        except Exception as error:  # noqa: BLE001 - report, do not abort the sweep
            print(f"{target:<20} {'-':>8} {'-':>9} {'-':>11}  ({error})")
            continue

        report[target] = {
            "matched": len(matched),
            "orig_unmatched": [
                {"address": hex(addr), "name": name} for addr, name in orig_unmatched
            ],
            "recomp_unmatched": [
                {"address": hex(addr), "name": name} for addr, name in recomp_unmatched
            ],
        }
        if orig_unmatched:
            failures += 1
        print(
            f"{target:<20} {len(matched):>8} {len(orig_unmatched):>9} "
            f"{len(recomp_unmatched):>11}"
        )
        if args.list:
            for addr, name in orig_unmatched:
                print(f"    orig unmatched {addr:#x} {name or '<no name>'}")
            for addr, name in recomp_unmatched:
                print(f"    recomp only   {addr:#x} {name or '<no name>'}")

    if args.json:
        with open(args.json, "w", encoding="utf-8") as fh:
            json.dump(report, fh, indent=2)
            fh.write("\n")
        print(f"\nwrote {args.json}")

    if failures:
        print(f"\n{failures} target(s) have unmatched reference vtables.", file=sys.stderr)
    if args.fail_on_unmatched and failures:
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
