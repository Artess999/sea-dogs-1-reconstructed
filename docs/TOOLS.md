# Tools — what decides what

> **Status: REFERENCE (2026-12-12).** The working loop is **reccmp**:
> catalogue + analysis build + `reccmp --nolib`. Everything else is
> verification, a diagnostic, or history.

## 1. The loop

| Tool | Role |
|---|---|
| `reccmp-reccmp --target <T> --nolib` | **the measurement**: instruction diff, `Accuracy`, `Progress`; metadata is `reccmp/annotations/<T>.cpp`. |
| `tools/recon/build.ps1 -Target <T>` | accepted + analysis builds from the same sources (`sd1_source/BUILD/<T>/`); the analysis compile uses `/Zi` so the PDB has friendly names. Accepted outputs are also staged into the game-ready overlay `sd1_source/BUILD/game/` (`ENGINE.exe` + `MODULES/*.dll`). |
| `tools/recon/build_all.ps1` | builds accepted outputs for every target (or `-Target <list>`) and stages the overlay; copy the contents of `sd1_source/BUILD/game/` into the game directory. |
| `tools/reccmp/build_debug_vc6.py --target <T>` | VC6 analysis relink with `/DEBUG` (PDB for reccmp). |
| `reccmp-datacmp --target <T> --all --verbose` | data acceptance. |
| `reccmp-verexp --target <T>` | export names/ordinals; EXE has none. |
| `reccmp-vtable --target <T>` | slot-by-slot vtable audit. |
| `tools/recon/project_totals.py` | the project ledger from the canonical `--nolib` reports. |
| `tools/recon/regress.py` | row-ledger gate with stored baselines; no row may go down. |
| `tools/reccmp/update_html.py` | regenerate report HTML+JSON and `reports/reccmp/index.html`. |
| `tools/reccmp/precommit_reports.py` | pre-commit refresh of touched targets and the index. |
| `tools/recon/format_staged_cpp.py` | pre-commit `clang-format` pass over staged C/C++ lines under `sd1_source/` using `.clang-format`; restages changed files and pauses the commit for review/rebuild. |
| `tools/reccmp/snapshot_local_patch.ps1` | write `patches/reccmp-local-full.patch` from `D:\reccmp`; `-Check` re-applies it to upstream `HEAD` and compares hashes. |

## 2. Reference evidence

| Tool | Role |
|---|---|
| `tools/rea-dump/dump.py` | offline IDA + Ghidra dump into `ref/rea/` (procedures, asm, pseudocode, vtables, xrefs, coverage). |
| `tools/rea-dump/show.py` | print one reference function from the dump. |
| `tools/recon/ref_inventory.py` | merged inventory, CRT/module split (export-reachability walk over xrefs), catalogue coverage check. |
| `tools/recon/toolchain_fingerprint.py` | per-module compiler/library fingerprints (Rich header). |
| `tools/recon/ref_weight.py` | module-code volume per target (the `.text` prefix before the first CRT body), Rich-header unit count, and the ordered queue for `plan.md`. |
| `tools/recon/blindspots.py`, `marker_audit.py` | coverage audits adapted from DMC; `blindspots.py` consumes the PE structural sweep (entry, exports, relocations, `.rdata`/`.data` pointers, code immediates, and recursive capstone call/jmp flow from `structure_audit.py`). |
| `tools/recon/crt_check.py` | which static CRT defines a `LIBRARY` symbol. |

## 3. Build and catalogue support

| Tool | Role |
|---|---|
| `tools/reccmp/annotations_lint.py` | static lint of the catalogue (markers, addresses, duplicates). |
| `tools/reccmp/add_source.py` | attach the recompiled source to report rows. |
| `tools/recon/doctor.py` | read-only workspace health check. |
| `tools/recon/edit1251.py` | legacy cp1251 editor (not required for SD1; sources are ASCII/UTF-8). |

## 4. Diagnostics (never accept a module on their word)

`binequiv.py` (relocation-normalised equivalence), `vtables_full.py`,
`byte_attribution.py`, `structure_audit.py`, `order.py`, `codenorm.py`,
`lines.py`, `explain.py`, `diff_asm.py`, `compare_pseudo.py`, `diff_queue.py`,
`our_extents.py`, `ref_extents.py`, `compare.py`, `gate.py`,
`funcover_cli.py`, `funcmatch_cli.py`, `reccmp-roadmap`.

The byte flow and the former gate never decide a commit; they explain a
difference.
