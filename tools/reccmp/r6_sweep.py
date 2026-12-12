#!/usr/bin/env python3
"""R6 sweep: run the per-target acceptance checks and write one summary table.

For every target in reccmp-project.yml:
  reccmp --nolib            Implemented / Accuracy / Progress
  reccmp-datacmp --all      Variables / Issues
  reccmp-verexp             empty output + exit 0 (no-op where the image has no
                            readable export table; recorded as SKIP with reason)
  reccmp-vtable             found / matching percentage
  reccmp-roadmap --csv      written under reports/reccmp/roadmap/

The four 2019 targets are compared through --paths against the repaired
fan-patch copy under k3_source/BUILD/reccmp/<M>/ref/ (see
tools/reccmp/repair_fanpatch.py and the README section "The 2019 fan-patch
images"); `reccmp --target` cannot read those images.

Output: reports/reccmp/r6-summary.csv and reports/reccmp/r6-summary.md.
Nothing is rebuilt: the analysis build must already exist.

Usage:  python tools/reccmp/r6_sweep.py [--only M1,M2] [--skip-roadmap]
"""

import argparse
import csv
import io
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SCRIPTS = os.path.join(ROOT, ".venv-reccmp", "Scripts")
REPORTS = os.path.join(ROOT, "reports", "reccmp")
BUILD = os.path.join(ROOT, "k3_source", "BUILD", "reccmp")

# 2019 targets: module -> (repaired ref, our dll, our pdb)
PATHS_2019 = {
    "SOUNDSERVICE": ("SoundService.dll", "SoundService.pdb"),
    "LOCATION": ("Location.dll", "Location.pdb"),
    "ENGINE": ("ENGINE.EXE", "ENGINE.pdb"),
    "XINTERFACE": ("XINTERFACE.dll", "XINTERFACE.pdb"),
}
REF_NAME_2019 = {
    "SOUNDSERVICE": "SOUNDSERVICE.dll",
    "LOCATION": "LOCATION.dll",
    "ENGINE": "ENGINE.EXE",
    "XINTERFACE": "XINTERFACE.dll",
}


def run(exe, args, timeout=1800):
    cmd = [os.path.join(SCRIPTS, exe)] + args
    env = dict(os.environ, PYTHONIOENCODING="utf-8")
    try:
        p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True,
                           encoding="utf-8", errors="replace", timeout=timeout, env=env)
    except subprocess.TimeoutExpired:
        return None, "TIMEOUT"
    except FileNotFoundError:
        return None, "MISSING " + exe
    return p.returncode, p.stdout + p.stderr


def parse_reccmp(out):
    impl = acc = prog = ""
    for line in out.splitlines():
        if line.startswith("Implemented:"):
            impl = line.split(":", 1)[1].strip()
        elif line.startswith("Accuracy:"):
            acc = line.split(":", 1)[1].strip()
        elif line.startswith("Progress:"):
            prog = line.split(":", 1)[1].strip()
    return impl, acc, prog


def parse_vtable(out):
    """`reccmp-vtable` prints 'Vtables found: N.' and, when any differ,
    'Vtables not matching: M.'; a clean run additionally says '100% match'."""
    found = matching = None
    m = re.search(r"Vtables found:\s*(\d+)", out or "")
    if m:
        found = int(m.group(1))
    m = re.search(r"Vtables not matching:\s*(\d+)", out or "")
    if m:
        matching = found - int(m.group(1))
    elif found is not None:
        matching = found
    if found is None:
        return None
    return "%d found, %d matching (%d not)" % (found, matching, found - matching)


def write_md(rows):
    md = ["# R6 sweep", "",
          "| target | implemented | accuracy | progress | datacmp | verexp | vtable | roadmap |",
          "| --- | --- | --- | --- | --- | --- | --- | --- |"]
    for r in rows:
        md.append("| `%s` | %s | %s | %s | %s / %s | %s | %s | %s |" % (
            r["target"], r["implemented"], r["accuracy"], r["progress"],
            r["variables"], r["issues"], r["verexp"], r["vtable"], r["roadmap"]))
    io.open(os.path.join(REPORTS, "r6-summary.md"), "w", encoding="utf-8", newline="\n").write("\n".join(md) + "\n")


def target_base(target):
    """The CLI selector for a target: --target normally, --paths for 2019."""
    if target in PATHS_2019:
        ref = os.path.join(BUILD, target, "ref", REF_NAME_2019[target])
        dll = os.path.join(BUILD, target, PATHS_2019[target][0])
        pdb = os.path.join(BUILD, target, PATHS_2019[target][1])
        return ["--paths", ref, dll, pdb, os.path.join(ROOT, "reccmp", "annotations")]
    return ["--target", target]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--only", default="")
    ap.add_argument("--skip-roadmap", action="store_true")
    ap.add_argument("--vtable-only", action="store_true",
                    help="recompute only the vtable column of an existing summary")
    ap.add_argument("--datacmp-only", action="store_true",
                    help="recompute only the datacmp columns of an existing summary")
    args = ap.parse_args()

    import yaml  # reccmp's venv has PyYAML; fall back to a regex if absent
    proj = yaml.safe_load(io.open(os.path.join(ROOT, "reccmp-project.yml"), encoding="utf-8"))
    targets = list(proj["targets"].keys())
    if args.only:
        targets = [t for t in targets if t in args.only.split(",")]

    os.makedirs(os.path.join(REPORTS, "roadmap"), exist_ok=True)
    csv_path = os.path.join(REPORTS, "r6-summary.csv")

    if args.vtable_only or args.datacmp_only:
        rows = list(csv.DictReader(io.open(csv_path, encoding="utf-8")))
        for row in rows:
            target = row["target"]
            if args.only and target not in args.only.split(","):
                continue
            base = target_base(target)
            if args.datacmp_only:
                rc, dout = run("reccmp-datacmp.exe", base + ["--all", "--no-color"])
                m = re.search(r"Variables:\s*(\d+)\.\s*Issues:\s*(\d+)", dout or "")
                if m:
                    row["variables"], row["issues"] = m.group(1), m.group(2)
                else:
                    row["issues"] = "UNPARSED"
            if args.vtable_only:
                rc, tout = run("reccmp-vtable.exe", base + ["--no-color"])
                row["vtable"] = parse_vtable(tout) or "UNPARSED"
            print("%-18s datacmp %s/%s | vtable %s"
                  % (target, row["variables"], row["issues"], row["vtable"]), flush=True)
        with io.open(csv_path, "w", encoding="utf-8", newline="") as fh:
            w = csv.DictWriter(fh, fieldnames=list(rows[0].keys()))
            w.writeheader()
            w.writerows(rows)
        write_md(rows)
        print("updated", csv_path)
        return 0

    rows = []
    for i, target in enumerate(targets, 1):
        print("[%d/%d] %s" % (i, len(targets), target), flush=True)
        base = target_base(target)

        rc, out = run("reccmp-reccmp.exe", base + ["--nolib", "--no-color"])
        impl, acc, prog = parse_reccmp(out) if out else ("", "", "")
        if rc is None:
            impl = acc = prog = out

        rc, dout = run("reccmp-datacmp.exe", base + ["--all", "--no-color"])
        variables = issues = ""
        if dout:
            m = re.search(r"Variables:\s*(\d+)\.\s*Issues:\s*(\d+)", dout)
            if m:
                variables, issues = m.group(1), m.group(2)
            else:
                issues = "UNPARSED"

        if target == "ENGINE":
            verexp = "SKIP (EXE has no exports)"
        elif target in PATHS_2019:
            # The fan-patch images have a non-linker export table: verexp raises
            # on the pristine image, and the repaired copy used for --paths has
            # its export directory zeroed (SOUNDSERVICE) or is unreadable.
            # Documented 2019 exception; see plan.md R6d.
            verexp = "SKIP (2019 fan image exception)"
        else:
            rc, vout = run("reccmp-verexp.exe", base + ["--no-color"])
            if rc is None:
                verexp = vout
            elif rc == 0 and not (vout or "").strip():
                verexp = "OK"
            else:
                first = [l for l in (vout or "").splitlines() if l.strip()]
                verexp = ("DIFF: " + first[0][:120]) if first else ("EXIT %d" % rc)

        rc, tout = run("reccmp-vtable.exe", base + ["--no-color"])
        vtable = parse_vtable(tout) or "UNPARSED"

        roadmap = ""
        if not args.skip_roadmap:
            csv_path = os.path.join(REPORTS, "roadmap", target + "-roadmap.csv")
            rc, rout = run("reccmp-roadmap.exe", base + ["--csv", csv_path])
            roadmap = "OK" if rc == 0 else (rout or "").splitlines()[0][:120] if rout else "FAIL"

        rows.append(dict(target=target, implemented=impl, accuracy=acc, progress=prog,
                         variables=variables, issues=issues, verexp=verexp,
                         vtable=vtable, roadmap=roadmap))
        print("    impl=%s acc=%s | datacmp %s/%s | verexp %s | vtable %s"
              % (impl, acc, variables, issues, verexp, vtable), flush=True)

    csv_path = os.path.join(REPORTS, "r6-summary.csv")

    with io.open(csv_path, "w", encoding="utf-8", newline="") as fh:
        w = csv.DictWriter(fh, fieldnames=list(rows[0].keys()))
        w.writeheader()
        w.writerows(rows)

    write_md(rows)
    print("wrote", csv_path)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
