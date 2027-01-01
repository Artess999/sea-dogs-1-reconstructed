# Tools — what decides what

> **Status: REFERENCE (2026-12-22).** The working loop is **reccmp**:
> catalogue + analysis build + `reccmp --nolib`. Everything else is
> verification, a diagnostic, or a helper.

## 1. The loop

| Tool | Role |
|---|---|
| `reccmp-reccmp --target <T> --nolib` | **the measurement**: instruction diff, `Accuracy`, `Progress`; metadata is `reccmp/annotations/<T>.cpp`. |
| `tools/recon/build.ps1 -Target <T>` | accepted + analysis builds from the same sources (`sd1_source/BUILD/<T>/`); the analysis compile uses `/Zi` so the PDB has friendly names. Accepted outputs are staged into the game-ready overlay `sd1_source/BUILD/game/`. |
| `tools/recon/build_all.ps1` | builds accepted outputs for every target (or `-Target <list>`) and stages the overlay. |
| `tools/reccmp/build_debug_vc6.py --target <T>` | VC6 analysis build with `/Zi` + `/DEBUG` and `.text` parity check against accepted. |
| `reccmp-datacmp --target <T> --all --verbose` | data acceptance. |
| `reccmp-verexp --target <T>` | export names/ordinals; EXE has none. |
| `reccmp-vtable --target <T>` | slot-by-slot vtable audit. |
| `tools/recon/project_totals.py` | the project ledger from the canonical `--nolib` reports. |
| `tools/recon/method_queue.py` | below-100 method queue in `reports/method-queue.json` + `reports/method-queue.md`, sorted by match percentage with persistent `taken`/`done` flags and one active method per module. |
| `tools/recon/regress.py` | row-ledger gate with stored baselines; no row may go down. |
| `tools/reccmp/update_html.py` | regenerate report HTML+JSON and `reports/reccmp/index.html`. |
| `tools/reccmp/precommit_reports.py` | pre-commit refresh of touched targets and the index. |
| `tools/recon/format_staged_cpp.py` | pre-commit `clang-format` pass over staged C/C++ under `sd1_source/`; restages changes and pauses the commit for rebuild/re-run. |

## 2. Reference evidence

| Tool | Role |
|---|---|
| `tools/rea-dump/dump.py` | offline IDA + Ghidra dump into `ref/rea/` (procedures, asm, pseudocode, vtables, xrefs, coverage). |
| `tools/rea-dump/show.py` | print one reference function from the dump. |
| `tools/recon/ref_inventory.py` | merged inventory, CRT/module split (export-reachability walk over xrefs), catalogue coverage check. |
| `tools/recon/toolchain_fingerprint.py` | per-module compiler/library fingerprints (Rich header). |
| `tools/recon/ref_weight.py` | module-code volume per target, Rich-header unit count, and the ordered queue. |
| `tools/recon/blindspots.py`, `tools/recon/marker_audit.py`, `tools/recon/structure_audit.py` | coverage audits and the PE structural witness (entry, exports, relocations, `.rdata`/`.data` pointers, code immediates, recursive capstone flow). |
| `tools/recon/crt_check.py` | which VC6 static CRT defines a `LIBRARY` symbol. |

## 3. Build and catalogue support

| Tool | Role |
|---|---|
| `tools/reccmp/annotations_lint.py` | static lint of the catalogue (markers, addresses, duplicates, UTF-8). |
| `tools/reccmp/add_source.py` | attach the recompiled source to report rows. |
| `tools/reccmp/vtable_coverage.py` | vtable match/unmatched coverage per target. |
| `tools/recon/doctor.py` | read-only workspace health check. |
| `tools/recon/bootstrap_targets.py` | regenerate the target table and reccmp YAML template (explicit use only). |
| `tools/recon/style_rules_scan.py` | read-only deterministic scanner for `AGENTS.md` matching style rules 1–8 (candidate / likely_exempt / approved_exception by module and rule; `--module`, `--rule`, `--json`, `--include-exempt`, `--fail-on candidate`). Run it before and after a module style audit and when closing a module; checklist and workflow are in [`style-rules-audit.md`](style-rules-audit.md). |

## 4. Diagnostics (never accept a module on their word)

`binequiv.py` (relocation-normalised equivalence), `vtables_full.py`,
`byte_attribution.py`, `order.py`, `lines.py`, `explain.py`, `diff_asm.py`,
`compare_pseudo.py`, `our_extents.py`, `ref_extents.py`.

The byte-level diagnostics never decide a commit; they explain a difference.
