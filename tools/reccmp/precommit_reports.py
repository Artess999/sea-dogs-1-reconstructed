#!/usr/bin/env python3
"""Regenerate JSON+HTML reccmp reports for modules touched by a commit.

The hook passes ``--staged``; a developer can also name targets explicitly:

    python tools/reccmp/precommit_reports.py --staged
    python tools/reccmp/precommit_reports.py LOCATION
"""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import update_html  # noqa: E402


def staged_targets(root: str) -> list[str]:
    proc = subprocess.run(
        ["git", "diff", "--cached", "--name-only", "-z"],
        cwd=root,
        capture_output=True,
        check=True,
    )
    builds = update_html.read_builds(root)
    by_lower = {name.lower(): name for name in builds}
    found: list[str] = []
    for raw in proc.stdout.split(b"\0"):
        if not raw:
            continue
        path = raw.decode("utf-8", "replace").replace("\\", "/")
        parts = path.split("/")
        if len(parts) >= 3 and parts[0] == "sd1_source":
            target = by_lower.get(parts[1].lower())
        elif len(parts) >= 3 and parts[0] == "reccmp" and parts[1] == "annotations":
            target = by_lower.get(Path(parts[2]).stem.lower())
        else:
            continue
        if target and target not in found:
            found.append(target)
    return sorted(found)


def embed_source(root: str, target: str, reports: Path) -> None:
    """Run add_source.py with the reccmp venv, where the package is installed."""
    candidate = Path(root) / ".venv-reccmp" / "Scripts" / "python.exe"
    if not candidate.exists():
        candidate = Path(root) / ".venv-reccmp" / "bin" / "python"
    add_source = Path(__file__).with_name("add_source.py")
    if not candidate.exists():
        print(
            "pre-commit report: .venv-reccmp python not found; C++ source not embedded",
            file=sys.stderr,
        )
        return
    subprocess.run(
        [str(candidate), "-P", str(add_source), "--reports", str(reports), target],
        cwd=root,
        check=False,
    )


def generate(root: str, target: str, build: dict[str, str], reports: Path) -> bool:
    reccmp = update_html.find_reccmp(root, None)
    reports.mkdir(parents=True, exist_ok=True)
    ok = True
    for suffix, nolib in (("", True), ("_full", False)):
        html = reports / f"{target}{suffix}.html"
        passed, detail = update_html.run(
            reccmp, root, target, build, nolib, str(html)
        )
        if passed:
            print(f"pre-commit report: {html.name} + {html.with_suffix('.json').name}")
        else:
            print(f"pre-commit report FAILED: {html.name}: {detail}", file=sys.stderr)
            ok = False
    if ok:
        embed_source(root, target, reports)
    return ok


def refresh_toolchain(root: str) -> None:
    """Regenerate reports/toolchain.md from the reference and the analysis builds.

    The report is tracked, so it is re-staged when its content changes. The hook
    reaches this only for commits that touch a module, which is when a build and
    therefore the fingerprint can have moved. Without the reference tree (fresh
    clone, `ref/` is not committed) the report cannot be measured; say so and
    leave it alone instead of writing an empty table.
    """
    if not (Path(root) / "ref" / "MODULES").is_dir():
        print(
            "pre-commit report: ref/MODULES missing; reports/toolchain.md not refreshed",
            file=sys.stderr,
        )
        return

    script = Path(root) / "tools" / "recon" / "toolchain_fingerprint.py"
    report = Path(root) / "reports" / "toolchain.md"
    before = report.read_bytes() if report.exists() else b""
    proc = subprocess.run([sys.executable, str(script), "--all"], cwd=root)
    if proc.returncode != 0:
        print("pre-commit report: toolchain fingerprint failed", file=sys.stderr)
        return
    after = report.read_bytes() if report.exists() else b""
    if after == before:
        return
    subprocess.run(
        ["git", "add", str(report.relative_to(root))], cwd=root, check=True
    )
    print(f"pre-commit report: refreshed {report.relative_to(root)}")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("targets", nargs="*", help="target names; default: staged modules")
    ap.add_argument("--staged", action="store_true", help="derive targets from the index")
    args = ap.parse_args()

    root = update_html.repo_root()
    builds = update_html.read_builds(root)
    target_names = list(builds)
    if args.staged or not args.targets:
        targets = staged_targets(root)
    else:
        by_lower = {name.lower(): name for name in target_names}
        targets = []
        for name in args.targets:
            target = by_lower.get(name.lower())
            if not target:
                print(f"pre-commit report: unknown target {name!r}", file=sys.stderr)
                return 1
            targets.append(target)

    if not targets:
        print("pre-commit report: no staged module target")
        return 0

    reports = Path(root) / "reports" / "reccmp"
    ok = True
    for target in targets:
        print(f"pre-commit report: {target}")
        if not generate(root, target, builds[target], reports):
            ok = False
    update_html.write_index(reports, target_names)
    print(f"pre-commit report: wrote {reports / 'index.html'}")
    refresh_toolchain(root)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
