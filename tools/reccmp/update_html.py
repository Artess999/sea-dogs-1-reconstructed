#!/usr/bin/env python3
"""Regenerate every searchable reccmp HTML report in reports/reccmp.

The reports are produced by reccmp's own ``--html`` output from the *analysis*
builds listed in ``reccmp-build.yml``.  Every target is measured twice:

* ``--nolib`` (game functions only) - the canonical ``<Target>.html``;
* the full run (with LIBRARY/CRT rows) - ``<Target>_full.html``.

Reports use one canonical naming scheme for every target:
``<Target>.html`` is the ``--nolib`` run and ``<Target>_full.html`` the full one.
The script writes that pair and removes the legacy variants it supersedes
(``X_full.html``, ``X-full.html``, ``X_all.html``, ``X.full.html``,
``X-nolib.html``, ...).  Historical snapshots whose name contains ``baseline`` or
``playerupdate`` are left untouched.

A report whose visible diff is empty (every compared entity matches exactly,
not merely a 100% that rounds) is skipped and any stale canonical file for it
is removed; pass ``--include-exact`` to generate those anyway.

Usage (from the repository root, with .venv-reccmp installed):

    python tools/reccmp/update_html.py
    python tools/reccmp/update_html.py LOCATION battle_interface
    python tools/reccmp/update_html.py --dry-run

Requires ``reccmp-user.yml`` (reference binaries), ``reccmp-build.yml``
(analysis builds) and ``reccmp-project.yml``, all at the repository root.
"""

from __future__ import annotations

import argparse
import html
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

# The script is normally run as `python tools\reccmp\update_html.py`; make the
# sibling import work under `python -P` and from another working directory too.
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

HISTORICAL = ("baseline", "playerupdate")


def repo_root() -> str:
    return os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def find_reccmp(root: str, override: str | None) -> str:
    if override:
        return override
    candidates = [
        os.path.join(root, ".venv-reccmp", "Scripts", "reccmp-reccmp.exe"),
        os.path.join(root, ".venv-reccmp", "bin", "reccmp-reccmp"),
    ]
    for c in candidates:
        if os.path.exists(c):
            return c
    found = shutil.which("reccmp-reccmp")
    if found:
        return found
    raise SystemExit("reccmp-reccmp not found; pass --reccmp or install .venv-reccmp")


def read_builds(root: str) -> dict[str, dict[str, str]]:
    """Targets in file order, with their analysis build paths from reccmp-build.yml."""
    builds: dict[str, dict[str, str]] = {}
    current = None
    with open(os.path.join(root, "reccmp-build.yml"), encoding="utf-8") as fh:
        for line in fh:
            m = re.match(r"^  (\w+):\s*$", line)
            if m:
                current = m.group(1)
                builds[current] = {}
                continue
            m = re.match(r"^\s+(path|pdb):\s*(\S+)\s*$", line)
            if m and current:
                builds[current][m.group(1)] = m.group(2)
    builds = {k: v for k, v in builds.items() if "path" in v and "pdb" in v}
    if not builds:
        raise SystemExit("no targets found in reccmp-build.yml")
    return builds


def repaired_ref(root: str, target: str, build_path: str) -> str | None:
    """The repaired fan-patch copy of the reference, if one exists for this target."""
    refdir = os.path.join(root, "sd1_source", "BUILD", "reccmp", target, "ref")
    if not os.path.isdir(refdir):
        return None
    ext = os.path.splitext(build_path)[1].lower()
    preferred = os.path.splitext(os.path.basename(build_path))[0].lower()
    candidates = [f for f in os.listdir(refdir) if f.lower().endswith(ext)]
    for f in candidates:
        if os.path.splitext(f)[0].lower() == preferred:
            return os.path.join(refdir, f)
    return os.path.join(refdir, candidates[0]) if candidates else None


def run(reccmp: str, root: str, target: str, build: dict[str, str], nolib: bool,
        out: str) -> tuple[bool, str]:
    json_out = out[:-5] + ".json"

    def invoke(extra: list[str]) -> tuple[bool, str]:
        cmd = [reccmp] + extra + ["--html", out, "--json", json_out, "--silent"]
        if nolib:
            cmd.append("--nolib")
        proc = subprocess.run(cmd, cwd=root, capture_output=True, text=True)
        ok = os.path.exists(out) and os.path.getsize(out) > 10_000
        detail = "" if ok else (proc.stderr or proc.stdout or "").strip()[-400:]
        return ok, detail

    ok, detail = invoke(["--target", target])
    if ok:
        return ok, detail

    # Some reference images (the fan-patch 2019 modules) have a degenerate import
    # table and cannot be opened through --target.  Fall back to --paths with the
    # repaired copy under BUILD/reccmp/<Target>/ref.
    ref = repaired_ref(root, target, build["path"])
    if ref and "InvalidVirtualAddressError" in detail:
        annotations = os.path.join(root, "reccmp", "annotations")
        return invoke(["--paths", ref, build["path"], build["pdb"], annotations])
    return ok, detail


def has_diffs(json_path: str) -> bool:
    """True if the report shows any difference at all.

    Uses the per-entity data rather than the rounded percentage, so a module
    that prints 100% but keeps a micro-diff (a diff key, an unmatched row or a
    row below 1.0) still produces a report.
    """
    try:
        with open(json_path, encoding="utf-8") as fh:
            data = json.load(fh)
    except (OSError, ValueError):
        return True
    def differing(node: object) -> bool:
        # A hunk entry is a dict with 'both' (matched instructions) and,
        # only when something differs, 'orig'/'recomp'.  A 100% row can still
        # carry a hunk made entirely of 'both' entries, which is not a diff.
        if isinstance(node, dict):
            if "orig" in node or "recomp" in node:
                return True
            return any(differing(v) for v in node.values())
        if isinstance(node, list):
            return any(differing(v) for v in node)
        return False

    for row in data.get("data", []):
        if row.get("recomp") in (None, ""):
            return True
        matching = row.get("matching")
        if matching is not None and matching < 1.0:
            return True
        if row.get("diff") and differing(row["diff"]):
            return True
    return False


def report_accuracy(json_path: str) -> float | None:
    """Effective accuracy: effective sum / function rows.

    This is the accounting ``tools/recon/module_percent_csv.py`` and the
    per-module table in ``docs/INDEX.md`` use, so the index agrees with them.
    (reccmp's own "Progress" divides by ``function_count`` instead, which is
    why ``LOCATION`` and ``net`` show a lower Progress than Accuracy.)
    """
    try:
        with open(json_path, encoding="utf-8") as fh:
            data = json.load(fh)
    except (OSError, ValueError):
        return None

    function_types = {None, 1, 10}  # undefined, FUNCTION, VTORDISP
    functions = [
        row
        for row in data.get("data", [])
        if isinstance(row, dict) and row.get("type") in function_types
    ]
    total = 0.0
    for row in functions:
        if row.get("stub"):
            continue
        total += 1.0 if row.get("effective") else float(row.get("matching") or 0.0)

    denominator = len(functions)
    if denominator == 0:
        return 0.0
    return total / denominator * 100.0


def write_index(
    reports: Path,
    targets: list[str],
    sources: dict[str, dict[str, str]] | None = None,
) -> None:
    """Write reports/index.html with a link and both percentages per module.

    ``sources`` maps a target to the temporary HTML paths from the current run
    (``{"nolib": ..., "full": ...}``).  Using them keeps an exact module in the
    table (100.00%) even when its canonical report is skipped and removed.
    """
    def source_json(target: str, mode: str) -> Path:
        if sources is not None:
            temp_html = sources.get(target, {}).get(mode)
            if temp_html:
                candidate = Path(temp_html[:-5] + ".json")
                if candidate.exists():
                    return candidate
        suffix = "" if mode == "nolib" else "_full"
        return reports / f"{target}{suffix}.json"

    rows = []
    for target in targets:
        nolib_json = source_json(target, "nolib")
        full_json = source_json(target, "full")
        nolib = report_accuracy(str(nolib_json)) if nolib_json.exists() else None
        full = report_accuracy(str(full_json)) if full_json.exists() else None
        if nolib is None and full is None:
            continue

        nolib_html = reports / f"{target}.html"
        full_html = reports / f"{target}_full.html"
        links = []
        if nolib_html.exists():
            links.append((nolib_html.name, target))
        if full_html.exists():
            links.append((full_html.name, f"{target}_full"))

        rows.append((target, nolib, full, links))

    # Smallest "No lib" percentage first; modules without a report go last.
    rows.sort(
        key=lambda row: (
            row[1] is None,
            row[1] if row[1] is not None else 0.0,
            row[0].lower(),
        )
    )

    def percent(value: float | None) -> str:
        return "&mdash;" if value is None else f"{value:.2f}%"

    body = []
    for target, nolib, full, links in rows:
        if links:
            cell = " / ".join(
                f'<a href="{html.escape(href)}" target="_blank" '
                f'rel="noopener noreferrer">{html.escape(label)}</a>'
                for href, label in links
            )
        else:
            cell = html.escape(target)
        body.append(
            f'<tr data-name="{html.escape(target, quote=True)}"'
            f' data-nolib="{"" if nolib is None else repr(nolib)}"'
            f' data-lib="{"" if full is None else repr(full)}">'
            f"<td>{cell}</td>"
            f'<td class="pct">{percent(nolib)}</td>'
            f'<td class="pct">{percent(full)}</td>'
            "</tr>"
        )

    document = """<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<title>reccmp reports</title>
<style>
  body {
    background: #202020;
    color: #f0f0f0;
    font-family: sans-serif;
  }
  h1 {
    text-align: center;
  }
  .main {
    width: 800px;
    max-width: 100%;
    margin: auto;
  }
  table {
    width: 100%;
    border-collapse: collapse;
    font-family: monospace;
  }
  table, th, td {
    border: 1px #f0f0f0 solid;
  }
  th, td {
    padding: 0.45em 0.7em;
  }
  th {
    background: #282828;
    text-align: left;
  }
  th.pct {
    text-align: right;
  }
  button.sort {
    background: none;
    border: 0;
    color: inherit;
    cursor: pointer;
    font: inherit;
    padding: 0;
    width: 100%;
    text-align: inherit;
  }
  button.sort:hover {
    text-decoration: underline;
  }
  button.sort.active {
    color: #8cc4ff;
  }
  button.sort .arrow {
    margin-left: 0.35em;
  }
  tbody tr:nth-child(odd) {
    background: #282828;
  }
  tbody tr:nth-child(even) {
    background: #383838;
  }
  tbody tr:hover {
    background: #404040;
  }
  td.pct {
    text-align: right;
    width: 10ch;
    font-variant-numeric: tabular-nums;
  }
  a {
    color: #8cc4ff;
  }
</style>
</head>
<body>
<div class="main">
<h1>reccmp reports</h1>
<table>
<thead>
<tr>
<th><button type="button" class="sort" data-sort="name">Module<span class="arrow"></span></button></th>
<th class="pct"><button type="button" class="sort" data-sort="nolib">No lib<span class="arrow"></span></button></th>
<th class="pct"><button type="button" class="sort" data-sort="lib">Lib<span class="arrow"></span></button></th>
</tr>
</thead>
<tbody>
__ROWS__
</tbody>
</table>
</div>
<script>
(() => {
  const tbody = document.querySelector('table tbody');
  const rows = Array.from(tbody.rows);
  let sortKey = 'nolib';
  let sortDir = 'asc';

  const nameOf = (row) => row.dataset.name;
  const valueOf = (row, key) => {
    if (key === 'name') {
      return nameOf(row).toLowerCase();
    }
    const raw = row.dataset[key];
    return raw === '' ? null : Number(raw);
  };

  function compare(a, b) {
    const av = valueOf(a, sortKey);
    const bv = valueOf(b, sortKey);
    if (av === null && bv === null) {
      return nameOf(a).localeCompare(nameOf(b), undefined, { sensitivity: 'base' });
    }
    if (av === null) return 1;
    if (bv === null) return -1;

    let result;
    if (typeof av === 'string') {
      result = av.localeCompare(bv, undefined, { sensitivity: 'base' });
    } else {
      result = av - bv;
    }
    if (result === 0) {
      result = nameOf(a).localeCompare(nameOf(b), undefined, { sensitivity: 'base' });
    }
    return sortDir === 'asc' ? result : -result;
  }

  function updateArrows() {
    document.querySelectorAll('button.sort').forEach((button) => {
      const active = button.dataset.sort === sortKey;
      button.classList.toggle('active', active);
      button.querySelector('.arrow').textContent = active
        ? (sortDir === 'asc' ? '\\u25b2' : '\\u25bc')
        : '';
    });
  }

  document.querySelectorAll('button.sort').forEach((button) => {
    button.addEventListener('click', () => {
      const key = button.dataset.sort;
      if (key === sortKey) {
        sortDir = sortDir === 'asc' ? 'desc' : 'asc';
      } else {
        sortKey = key;
        sortDir = 'asc';
      }
      rows.sort(compare);
      rows.forEach((row) => tbody.appendChild(row));
      updateArrows();
    });
  });

  updateArrows();
})();
</script>
</body>
</html>
"""
    document = document.replace("__ROWS__", "\n".join(body))
    (reports / "index.html").write_text(document, encoding="utf-8", newline="")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("targets", nargs="*", help="only these targets (default: all)")
    ap.add_argument("--reccmp", help="path to reccmp-reccmp")
    ap.add_argument("--reports", help="report directory (default reports/reccmp)")
    ap.add_argument("--dry-run", action="store_true", help="measure but do not write")
    ap.add_argument("--keep-temp", action="store_true", help="keep the generated files")
    ap.add_argument("--include-exact", action="store_true",
                    help="also write reports whose diff is empty (skipped by default)")
    ap.add_argument("--no-source", action="store_true",
                    help="do not embed the C++ source in the report")
    args = ap.parse_args()

    root = repo_root()
    reccmp = find_reccmp(root, args.reccmp)
    reports = args.reports or os.path.join(root, "reports", "reccmp")
    if not os.path.isdir(reports):
        raise SystemExit(f"report directory not found: {reports}")

    builds = read_builds(root)
    # Imported lazily: precommit_reports.py imports this module with the
    # system Python, where the reccmp package is not installed.
    add_source_to_files = None
    source_context = None
    if not args.no_source and not args.dry_run:
        from add_source import add_source_to_files, make_source_context

        source_context = make_source_context()
    targets = list(builds)
    if args.targets:
        wanted = {t.lower() for t in args.targets}
        unknown = wanted - {t.lower() for t in targets}
        if unknown:
            raise SystemExit("unknown targets: " + ", ".join(sorted(unknown)))
        targets = [t for t in targets if t.lower() in wanted]

    existing = sorted(f for f in os.listdir(reports) if f.lower().endswith(".html"))

    def owner(fname: str) -> str | None:
        base = fname[:-5].lower()
        for t in sorted(targets, key=len, reverse=True):
            tl = t.lower()
            if base == tl or base.startswith(tl + "_") or base.startswith(tl + "-") \
               or base.startswith(tl + "."):
                return t
        return None

    tmp = tempfile.mkdtemp(prefix="reccmp-html-")
    made: dict[str, dict[str, str]] = {}
    failures: list[tuple[str, str]] = []
    try:
        for i, target in enumerate(targets, 1):
            outs = {}
            for mode, nolib in (("nolib", True), ("full", False)):
                out = os.path.join(tmp, f"{target}_{mode}.html")
                ok, detail = run(reccmp, root, target, builds[target], nolib, out)
                if ok and source_context is not None and not args.dry_run:
                    add_source_to_files(
                        Path(out[:-5] + ".json"), Path(out), source_context
                    )
                print(f"[{i}/{len(targets)}] {target:<28} {mode:<5} {'ok' if ok else 'FAIL'}"
                      + ("" if ok else f"  {detail}"), flush=True)
                if ok:
                    outs[mode] = out
                else:
                    failures.append((target, f"{mode}: {detail}"))
            made[target] = outs

        written = []
        skipped = []
        for t in targets:
            outs = made.get(t)
            if not outs:
                continue
            for suffix, mode in (("", "nolib"), ("_full", "full")):
                src = outs.get(mode)
                if not src:
                    continue
                fname = t + suffix + ".html"
                if not args.include_exact and not has_diffs(src[:-5] + ".json"):
                    skipped.append((fname, mode))
                    for stale_name in (fname, t + suffix + ".json"):
                        stale = os.path.join(reports, stale_name)
                        if not args.dry_run and os.path.exists(stale):
                            os.remove(stale)
                    continue
                if not args.dry_run:
                    with open(os.path.join(reports, fname), "wb") as dst, \
                            open(src, "rb") as srch:
                        dst.write(srch.read())
                    json_src = src[:-5] + ".json"
                    json_dst = os.path.join(reports, t + suffix + ".json")
                    if os.path.exists(json_src):
                        with open(json_dst, "wb") as dst, \
                                open(json_src, "rb") as srch:
                            dst.write(srch.read())
                written.append((fname, mode))

        # The canonical pair is <Target>.html (nolib) + <Target>_full.html.
        # Remove the legacy variants it supersedes (X_full, X-full, X_all,
        # X.full, X-nolib, ...); historical snapshots are kept.
        removed = []
        for fname in existing:
            if any(h in fname.lower() for h in HISTORICAL):
                continue
            t = owner(fname)
            if not t or not made.get(t):
                continue
            if fname in (t + ".html", t + "_full.html"):
                continue
            if not args.dry_run:
                os.remove(os.path.join(reports, fname))
            removed.append(fname)

        print(f"\n{'would write' if args.dry_run else 'wrote'} {len(written)} reports")
        for fname, mode in written:
            print(f"  {fname:<40} {mode}")
        if skipped:
            print(f"\nskipped {len(skipped)} exact reports (no diff)")
            for fname, mode in skipped:
                print(f"  {fname:<40} {mode}")
        if removed:
            print(f"\n{'would remove' if args.dry_run else 'removed'} {len(removed)} legacy names")
            for fname in removed:
                print(f"  {fname}")
        if not args.dry_run:
            write_index(Path(reports), list(builds), made)
            print(f"\nwrote {os.path.join(reports, 'index.html')}")
        if failures:
            print("\nfailures:")
            for target, detail in failures:
                print(f"  {target}: {detail}")
        return 1 if failures else 0
    finally:
        if args.keep_temp:
            print(f"\ntemp kept at {tmp}")
        else:
            shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__":
    sys.exit(main())
