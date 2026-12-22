# reccmp integration

reccmp is the working surface of the Sea Dogs 1 reconstruction: it disassembles
a function from the reference DLL and from our build, diffs them instruction by
instruction, and writes a searchable HTML/JSON report with `Accuracy` and
`Progress`.

The loop is three things: **annotations**, **an analysis build**, **reccmp**.
The offline IDA/Ghidra dump under `ref/rea/` is reference evidence; the
canonical measurement is always `reccmp --target <T> --nolib`.

## What reccmp needs

| Piece | Where it comes from |
|---|---|
| original binary | `ref/MODULES/<file>` and `ref/ENGINE.exe` (`reccmp-user.yml`, local) |
| rebuilt binary + PDB | `sd1_source/BUILD/<T>/analysis/<file>` and `.pdb` (`reccmp-build.yml`, local) |
| original-side names | committed `reccmp/annotations/<T>.cpp` |
| project config | committed `reccmp-project.yml` |

There are 105 targets: 104 DLLs in `ref/MODULES/` plus `ENGINE.exe`. Target
names are the shipped DLL/EXE stems (`TOUCH`, `SHIP`, `sea`, `ENGINE`).

## Setup

```powershell
.\tools\reccmp\setup.ps1
```

This creates `.venv-reccmp` (git-ignored) and installs the local patched
checkout `D:\reccmp` editable. The console scripts live in
`.venv-reccmp\Scripts\` (`reccmp-reccmp.exe`, `reccmp-datacmp.exe`,
`reccmp-verexp.exe`, `reccmp-vtable.exe`).

## Builds

```powershell
.\tools\recon\build.ps1 -Target TOUCH                    # accepted + analysis
.\tools\recon\build.ps1 -Target TOUCH -Phase analysis    # analysis only
python tools\reccmp\build_debug_vc6.py --target TOUCH    # analysis + .text parity
```

`build.ps1` compiles every `.cpp` in `sd1_source/<T>/` with VC6 (`/ML /W3 /O2
/GX- /FD`, analysis compile adds `/Zi`) and links with `/DEBUG` for the
analysis output. Accepted outputs are staged into `sd1_source/BUILD/game/`
(`ENGINE.exe` + `MODULES/*.dll`).

The toolchain is `sd1_source/TOOLCHAIN` (VC6 SP3 + RTM `VC98\LIB`); see
`AGENTS.md` for the per-module RTM exceptions and `tools/recon/build.ps1`.

## Measurement

```powershell
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target TOUCH --nolib `
    --json reports\reccmp\TOUCH.json --html reports\reccmp\TOUCH.html
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target TOUCH --all --verbose
.\.venv-reccmp\Scripts\reccmp-verexp.exe --target TOUCH
.\.venv-reccmp\Scripts\python.exe tools\reccmp\update_html.py TOUCH
```

`update_html.py` regenerates `<Target>.html` (`--nolib`) and
`<Target>_full.html` (full run) plus `reports/reccmp/index.html` for every
target in `reccmp-build.yml`.

Reports are generated, never hand-edited. The pre-commit hook runs
`format_staged_cpp.py`, `annotations_lint.py` and `precommit_reports.py` on
touched targets.

## Catalogue

`reccmp/annotations/<T>.cpp` is **not compiled** and uses reccmp's marker
format. Annotation files are UTF-8; engine sources under `sd1_source/` are
ASCII/UTF-8.

```cpp
// FUNCTION: TOUCH 0x10001000
// Touch::Init

// LIBRARY: TOUCH 0x10001030 SYMBOL
// ??3@YAXPAXPADK@Z

// GLOBAL: TOUCH 0x10091640
// g_someGlobal

// VTABLE: TOUCH 0x1000b170
class TOUCH {};
```

Rules:

* `FUNCTION`/`LIBRARY`/`STUB` match by symbol when `SYMBOL` is given, otherwise
  by source-level name.
* `--nolib` excludes `LIBRARY`; `STUB` is counted but not compared.
* Every real reference function gets a marker, whether or not our build has a
  counterpart. An unmatched marker is implementation debt, not a reason to omit
  it (see `docs/unmarked-debt.md`).
* `VTABLE` classes with a namespace qualifier need a namespace block around the
  marker; `tools/reccmp/annotations_lint.py` checks this and other silent
  annotation mistakes.
* `tools/reccmp/add_source.py` embeds the matching C++ source into report JSON
  and HTML for the Copy button.
* `tools/reccmp/vtable_coverage.py` reports matched, reference-unmatched and
  recomp-unmatched vtables per target.

## Health check and ledger

```powershell
python tools\recon\doctor.py             # read-only workspace health check
python tools\recon\doctor.py --json
python tools\recon\project_totals.py     # project ledger from reports/reccmp/*.json
python tools\recon\regress.py --module TOUCH
python tools\recon\regress.py --module TOUCH --set-baseline
```

`regress.py` compares the measured row ledger against a compact schema-2
baseline under `tools/recon/regress/`. A lost row, changed name, type change,
lost recomp/effective match or lowered accuracy fails; new rows and rises are
reported. `--check-json BASE.json CUR.json` is offline and writes nothing.

## Local reccmp patch

`D:\reccmp` is used editable and carries local patches; the snapshot lives at
`tools/reccmp/patches/reccmp-local-full.patch`. `snapshot_local_patch.ps1`
rewrites it and `-Check` verifies the snapshot against upstream `HEAD`.
Reinstalling unpatched reccmp lowers the affected rows again.

## Commands

```powershell
# analysis build
python tools\reccmp\build_debug_vc6.py --target TOUCH

# reccmp
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target TOUCH --nolib
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target TOUCH --nolib --verbose 0x10002860

# regenerate all reports
python tools\reccmp\update_html.py
python tools\reccmp\update_html.py TOUCH SHIP
python tools\reccmp\update_html.py --dry-run

# embed source in report pairs
python tools\reccmp\add_source.py
python tools\reccmp\add_source.py TOUCH
```
