# K3/DMC tooling cleanup implementation plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Remove K3/DMC-specific tools, data, paths and documentation from `tools/`, leaving a working SD1-only tooling set with green tests.

**Architecture:** Delete the obsolete K3/DMC-only pipeline and its tests. Port the documented SD1 loop, health check and diagnostics from `k3_source`/`drive_v2`/`ref/Modules`/`rea-dmc`/VC7 assumptions to `sd1_source/BUILD/<T>/{accepted,analysis}`, `ref/MODULES`, `sd1_source/TOOLCHAIN` and `targets.json`. Rewrite the stale tool READMEs and add a guard test that forbids legacy markers in `tools/`.

**Tech Stack:** Python 3, pytest, PowerShell, reccmp, VC6 toolchain.

**Spec:** Approved in-session cleanup design (2026-12-22): delete dead K3/DMC layer; port live tools; update tests/docs; add legacy-marker guard.

## Global Constraints

- Do not touch user source edits under `sd1_source/` outside the cleanup scope.
- `ref/` is the only oracle; tooling must read `ref/MODULES/` and `ref/ENGINE.exe`.
- SD1 build layout is `sd1_source/BUILD/<T>/accepted/<filename>` and `sd1_source/BUILD/<T>/analysis/<filename>` (+ `.pdb`).
- SD1 toolchain is `sd1_source/TOOLCHAIN`; sources are ASCII/UTF-8, no cp1251 requirement.
- `python -m pytest tools/recon/tests -q` must pass after the change.
- No `k3_source`, `d:\work\k3\drive_v2`, `rea-dmc`, `VC7`, `DMC`, `WorldMap` or `touch` legacy markers in `tools/` or active tool docs.

## Review Focus

- A live tool still resolving `k3_source` or lowercase `ref/Modules` will silently act on the wrong tree; each resolver gets a direct test or is deleted.
- `doctor.py` must stay read-only and not fail on a fresh clone without local builds/reports (missing analysis builds are WARN).
- `regress.py` `--build` must invoke `build.ps1`/`build_debug_vc6.py`, not the removed K3 scripts; `--check-json` stays write-free.
- Deleting a tool must delete its tests and update `docs/TOOLS.md` so no dangling names remain.
- Source-encoding checks must target UTF-8/ASCII sources under `sd1_source`, not cp1251.

---

### Task 1: Delete dead K3/DMC tools, data and tests

**Files:**
- Delete: `tools/recon/{dmc_original.py,dmc_patch_diff.py,gate.py,compare.py,preflight.py,edit1251.py,provenance.py,search_files.py,refmeta.py,attributes_sites.py,byte_attribution.py}`
- Delete: `tools/recon/{build_net_e.ps1,candidates.ps1,get_psdk2002_libs.ps1,verify.ps1,accepted.json,rules.json,ref_pdb_paths.json}`
- Delete: `tools/recon/{funcmatch/,funcover/,funcover_cli.py,funcmatch_cli.py,oneoff/,analysis/,header_variants/}`
- Delete tests for removed tools: `test_dmc_*`, `test_gate.py`, `test_compare.py`, `test_preflight.py`, `test_edit1251.py`, `test_provenance.py`, `test_targets.py`, `test_funcmatch_*`, `test_funcover_*`, `test_baseline.py`, `test_paths_location.py`, `test_pdb_location.py`, `test_crt_check.py`
- Delete reccmp extras: `tools/reccmp/{build_debug.py,repair_fanpatch.py,r6_sweep.py}`

- [x] Delete files/directories and remove corresponding references from `docs/TOOLS.md`.
- [x] Verify `python -m pytest tools/recon/tests -q` only fails for remaining tests that need porting.

### Task 2: Shared SD1 path helper and live tool ports

**Files:**
- Create: `tools/recon/sd1_paths.py`
- Modify: `tools/reccmp/add_source.py`, `tools/reccmp/update_html.py`, `tools/reccmp/annotations_lint.py`, `tools/reccmp/precommit_reports.py`, `tools/reccmp/build_debug_vc6.py`, `tools/reccmp/vtable_coverage.py`
- Modify: `tools/recon/order.py`, `explain.py`, `compare_pseudo.py`, `structure_audit.py`, `blindspots.py`, `binequiv.py`, `vtables_full.py`, `our_extents.py`, `tools/rea-dump/dump.py`

**Interfaces:**
- Produces: `sd1_paths` constants `ROOT`, `SOURCE_ROOT`, `BUILD_ROOT`, `REF_ROOT`, `MODULES_DIR`; helpers `target_entry(name)`, `target_filename(name)`, `accepted_image(name)`, `analysis_image(name)`, `analysis_pdb(name)`.

- [x] Add helper tests in `test_sd1_paths.py` (target lookup by case-insensitive name, filename from `targets.json`, accepted/analysis paths).
- [x] Replace `k3_source`/`drive_v2`/`ref/Modules`/`rea-dmc`/header-variant logic with SD1 paths; remove `--ref-dump rea-dmc`, DMC special-module branches and variant loading.
- [x] Run affected tests.

### Task 3: Port `regress.py` and fix `test_regress.py`

**Files:**
- Modify: `tools/recon/regress.py`, `tools/recon/tests/test_regress.py`

**Interfaces:**
- Consumes: `sd1_paths` build/analysis paths.

- [x] Change `DEFAULT_MEASURE_ROOT` to `sd1_source/BUILD/reccmp`; drop `repaired_ref` k3 lookup; `build_module` calls `tools/recon/build.ps1` + `tools/reccmp/build_debug_vc6.py`; remove junction helpers and calls.
- [x] Replace `WorldMap`/`touch` fixtures with SD1 targets (`TOUCH`, `SHIP`), remove junction/farm tests, add test for `build_module` command construction.
- [x] Run `pytest tools/recon/tests/test_regress.py -q`; all pass.

### Task 4: Rewrite `doctor.py` for SD1 and its tests

**Files:**
- Modify: `tools/recon/doctor.py`, `tools/recon/tests/test_doctor.py`

**Interfaces:**
- Checks: source tree/toolchain (`sd1_source/TOOLCHAIN/setenv.cmd`, `VC98/BIN/{cl,link}.exe`, `VC98/LIB`), `targets.json`, reccmp venv/scripts, three YAML target agreement, analysis builds + reports, UTF-8 source hygiene, worktree, disk/paths.

- [x] Implement SD1 checks without K3 junction, header variants, PDB map, VC7, cp1251.
- [x] Rewrite `test_doctor.py` against temporary SD1-shaped trees; keep JSON/STRICT/root-error behavior covered.
- [x] Run `pytest tools/recon/tests/test_doctor.py -q`; all pass.

### Task 5: Documentation and legacy-guard test

**Files:**
- Rewrite: `tools/reccmp/README.md`, `tools/rea-dump/README.md`
- Update: `docs/TOOLS.md`, `AGENTS.md` (remove old known-failure note, describe tooling cleanup if needed)
- Create: `tools/recon/tests/test_no_legacy_tooling.py`
- Modify: `tools/recon/tests/test_order.py` if its sample path mentions `k3`.

- [x] Rewrite READMEs for 105 SD1 targets, `sd1_source`, VC6, `ref/MODULES`, UTC-8/no cp1251, current commands.
- [x] Add guard scanning tracked `tools/**` and `docs/TOOLS.md` for legacy markers (`k3_source`, `drive_v2`, `rea-dmc`, `VC7`, `DMC`, `WorldMap`).
- [x] Run `python -m pytest tools/recon/tests -q` and `python tools/recon/doctor.py --quick`; verify clean.

