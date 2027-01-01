# Baseline Audits & Global Sweep Report

- **Date:** 2027-01-01
- **HEAD:** `901cec5fb5e5c0b6683d63331b333452833a8763`
- **Scope:** global read-only baseline of all 105 Sea Dogs 1 targets (104 DLLs in `ref/MODULES/` + `ref/ENGINE.exe`; `PLAYER` is the structural-empty target closed by `plan.md` decision 11), checked against `AGENTS.md`, `plan.md`, `docs/INDEX.md`, `docs/style-rules-audit.md` §9.4, `docs/unmarked-debt.md` and the live canonical `reports/reccmp/<T>.json` reports.
- **Artifact role:** baseline snapshot for the independent per-module review. Per-batch verdicts, findings and remediation live in `reviews/B*.md` and `docs/decompilation-review.md`; this file records the measured starting state, not the review verdicts.

## 1. Commands and tree state

All commands below were run from the repository root with system Python; no target was rebuilt and no tracked source/configuration file was changed by this sweep.

1. `python tools\recon\project_totals.py --no-readme --json <temp>` — exit 0, all 105 canonical reports read.
2. `python tools\recon\style_rules_scan.py --all --json <temp>` — exit 0.
3. `python tools\recon\marker_audit.py` — exit 0.
4. `python tools\recon\blindspots.py --all` — exit 0; refreshed git-ignored `reports/reccmp/blind-spots.*` and the review copies `docs/blind-spots.md` / `docs/blind-spots.csv` / `docs/structure-spans.csv`.
5. `python tools\recon\structure_audit.py --all --json <temp>` — exit 0.
6. `python tools\reccmp\annotations_lint.py --strict` — exit 0, no diagnostics.
7. `python tools\recon\ref_inventory.py --target <T> --check-catalogue reccmp\annotations\<T>.cpp` for all 105 targets — 105/105 exit 0; only git-ignored `reports/inventory/<T>.json` was refreshed.
8. Report freshness check over all 105 canonical `reports/reccmp/<T>.json` vs `reccmp/annotations/<T>.cpp` and `sd1_source/<T>/` mtimes — 0 missing reports, 0 stale reports.
9. `git status --short` / `git rev-parse HEAD` — HEAD is `901cec5fb5e5c0b6683d63331b333452833a8763`. Untracked review artifacts: `reviews/`, `docs/decompilation-review.md`, `docs/blind-spots.csv`, `docs/blind-spots.md`, `docs/structure-spans.csv`. The only tracked modification in the working tree is `M docs/original-engine-bugs.md` from concurrent bug-log work; no file under `sd1_source/`, `reccmp/`, `tools/`, `plan.md`, `docs/INDEX.md` or `README.md` was modified.

Not re-run in this global sweep: per-target rebuilds, `reccmp --nolib`, `datacmp`, `verexp` and `vtable` live runs. Those are owned by the per-batch reports and `notes/<T>.md`; the canonical reports and freshness check above are the baseline metrics source.

## 2. Project totals (live `project_totals.py`)

| measure | value |
|---|---:|
| targets / canonical reports | 105 / 105 |
| function_count / function rows | 4632 / 4632 |
| implemented | 4632 (100.000000%) |
| raw sum | 4602.258306 |
| effective sum | 4602.435299 |
| Accuracy (effective sum / rows) | 99.361729% |
| Progress (effective sum / function_count) | 99.361729% |
| deficit (rows - effective sum) | 29.564701 |
| raw deficit (rows - raw sum) | 29.741694 |
| below 100%, all rows (raw / effective) | 194 / 184 |
| below 100%, function rows (raw / effective) | 194 / 184 |
| closed targets | 50 (49 non-empty targets at 100.00% effective + `PLAYER` structural 0/0) |
| in-progress targets | 55 |

`Accuracy` equals `Progress` for every target because `function_rows == function_count` in all 105 reports. The live exact project value is `99.361729%`; the rounded `99.36% / 99.36%` row in `README.md` and `docs/INDEX.md` matches it, as does the `docs/style-rules-audit.md` §9.4 snapshot (`4632/4632`, `99.361729%`).

## 3. Per-target baseline metrics and audit flags

Columns: `rows` = function rows, `impl` = implemented functions, `raw/eff below` = rows with `matching < 1.0` / effective value `< 1.0`, `style cand` = `style_rules_scan.py` candidate count for the target's source directory (0 when the directory has no findings; `Fire2` maps to `sd1_source/FIRE2`), `marker off` = code markers not on an IDA procedure start, `blind gap (real)` = coverage gap rows (of which non-padding real gaps) from `blindspots.py --all`. `struct strong` is 0 for every module (global structure audit: 0 strong; see §4D) and is omitted as a column.

| target | rows | impl | raw sum | effective sum | Acc = Prog % | raw/eff below | style cand | marker off | blind gap (real) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `ABORDAGE_LOADER` | 50 | 50 | 50.000000 | 50.000000 | 100.000000 | 0/0 | 0 | 2 | 1 (0) |
| `ACTION_EDITOR` | 47 | 47 | 46.933333 | 46.933333 | 99.858156 | 1/1 | 0 | 0 | 1 (0) |
| `ADDRESS_MAKER` | 24 | 24 | 24.000000 | 24.000000 | 100.000000 | 0/0 | 0 | 0 | 1 (0) |
| `AlphaBlender` | 37 | 37 | 36.790248 | 36.790248 | 99.433102 | 3/3 | 0 | 1 | 1 (0) |
| `BALLISTIC` | 24 | 24 | 24.000000 | 24.000000 | 100.000000 | 0/0 | 0 | 0 | 2 (0) |
| `Binokular` | 9 | 9 | 9.000000 | 9.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `Blood` | 19 | 19 | 18.833766 | 18.833766 | 99.125085 | 2/2 | 0 | 1 | 2 (0) |
| `Boarding` | 115 | 115 | 114.737101 | 114.737101 | 99.771392 | 2/2 | 6 | 0 | 0 (0) |
| `CAMERA_FOLLOW` | 21 | 21 | 20.777439 | 20.777439 | 98.940187 | 2/2 | 1 | 0 | 3 (1) |
| `CANCLOUDS` | 10 | 10 | 9.879004 | 9.879004 | 98.790036 | 1/1 | 0 | 0 | 0 (0) |
| `CANNON` | 70 | 70 | 69.235924 | 69.235924 | 98.908463 | 6/6 | 5 | 0 | 3 (0) |
| `CHARACTER_EDITOR` | 44 | 44 | 43.918919 | 43.918919 | 99.815725 | 1/1 | 22 | 0 | 1 (0) |
| `CORE` | 114 | 114 | 112.720206 | 112.720206 | 98.877374 | 13/13 | 26 | 8 | 0 (0) |
| `Cinema` | 39 | 39 | 39.000000 | 39.000000 | 100.000000 | 0/0 | 1 | 1 | 0 (0) |
| `CinemaSun` | 17 | 17 | 16.973615 | 16.973615 | 99.844793 | 1/1 | 1 | 0 | 1 (0) |
| `DAMAGE` | 25 | 25 | 25.000000 | 25.000000 | 100.000000 | 0/0 | 2 | 0 | 1 (0) |
| `DIALOG_EDITOR` | 13 | 13 | 13.000000 | 13.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `DIALOG_TERMINAL` | 50 | 50 | 49.748965 | 49.748965 | 99.497930 | 4/4 | 0 | 9 | 3 (1) |
| `DemoLogic` | 20 | 20 | 19.960000 | 19.960000 | 99.800000 | 1/1 | 1 | 0 | 2 (0) |
| `ENGINE` | 545 | 545 | 539.651321 | 539.680078 | 99.023867 | 34/30 | 96 | 8 | 0 (0) |
| `EXPLOSION` | 10 | 10 | 10.000000 | 10.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `EXPLOSION_X` | 46 | 46 | 46.000000 | 46.000000 | 100.000000 | 0/0 | 0 | 23 | 0 (0) |
| `FALL` | 15 | 15 | 14.566154 | 14.566154 | 97.107692 | 1/1 | 0 | 0 | 1 (0) |
| `FANTOMS` | 42 | 42 | 41.815024 | 41.815024 | 99.559582 | 2/2 | 0 | 0 | 2 (0) |
| `FIRE` | 16 | 16 | 16.000000 | 16.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `FIRE1` | 17 | 17 | 16.988950 | 17.000000 | 100.000000 | 1/0 | 1 | 0 | 1 (0) |
| `FLAG` | 24 | 24 | 23.419126 | 23.419126 | 97.579694 | 2/2 | 3 | 0 | 0 (0) |
| `FORT` | 21 | 21 | 20.797766 | 20.797766 | 99.036982 | 2/2 | 0 | 0 | 2 (0) |
| `FORT_CANNON` | 35 | 35 | 34.532665 | 34.545610 | 98.701744 | 4/3 | 0 | 0 | 2 (0) |
| `FOUNTAIN` | 23 | 23 | 23.000000 | 23.000000 | 100.000000 | 0/0 | 2 | 0 | 1 (0) |
| `Fakel` | 16 | 16 | 16.000000 | 16.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `Fakel2` | 17 | 17 | 17.000000 | 17.000000 | 100.000000 | 0/0 | 0 | 0 | 1 (0) |
| `Fakels_Group` | 18 | 18 | 18.000000 | 18.000000 | 100.000000 | 0/0 | 0 | 0 | 1 (0) |
| `Fire2` | 16 | 16 | 16.000000 | 16.000000 | 100.000000 | 0/0 | 1 | 0 | 0 (0) |
| `FirePlace2` | 18 | 18 | 18.000000 | 18.000000 | 100.000000 | 0/0 | 0 | 0 | 1 (0) |
| `Fire_Candle2` | 18 | 18 | 18.000000 | 18.000000 | 100.000000 | 0/0 | 0 | 0 | 1 (0) |
| `Fish` | 27 | 27 | 27.000000 | 27.000000 | 100.000000 | 0/0 | 0 | 1 | 2 (0) |
| `Fly` | 17 | 17 | 17.000000 | 17.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `INTRODUCTION` | 81 | 81 | 80.911981 | 80.911981 | 99.891335 | 2/2 | 0 | 1 | 0 (0) |
| `INTRODUCTION_NEW` | 78 | 78 | 77.939130 | 77.939130 | 99.921962 | 1/1 | 1 | 1 | 2 (0) |
| `ISLAND` | 40 | 40 | 40.000000 | 40.000000 | 100.000000 | 0/0 | 1 | 0 | 2 (0) |
| `ITEM` | 16 | 16 | 16.000000 | 16.000000 | 100.000000 | 0/0 | 0 | 0 | 1 (0) |
| `Lightning` | 20 | 20 | 20.000000 | 20.000000 | 100.000000 | 0/0 | 2 | 0 | 1 (0) |
| `Linker` | 16 | 16 | 16.000000 | 16.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `MAN` | 32 | 32 | 31.678988 | 31.678988 | 98.996839 | 1/1 | 5 | 4 | 0 (0) |
| `MAP` | 199 | 199 | 198.788506 | 198.788506 | 99.893722 | 4/4 | 20 | 1 | 0 (0) |
| `MENU` | 241 | 241 | 240.739169 | 240.739169 | 99.891771 | 3/3 | 1 | 1 | 0 (0) |
| `MESSAGE_TERMINAL` | 20 | 20 | 20.000000 | 20.000000 | 100.000000 | 0/0 | 0 | 0 | 4 (0) |
| `MODEL` | 15 | 15 | 15.000000 | 15.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `MODULE_LOADER` | 11 | 11 | 11.000000 | 11.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `Make_Light` | 15 | 15 | 15.000000 | 15.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `Marker` | 21 | 21 | 21.000000 | 21.000000 | 100.000000 | 0/0 | 0 | 1 | 0 (0) |
| `NAVIGATOR` | 97 | 97 | 93.455764 | 93.455764 | 96.346148 | 16/16 | 9 | 1 | 0 (0) |
| `PLANE` | 43 | 43 | 42.960784 | 43.000000 | 100.000000 | 1/0 | 0 | 0 | 1 (0) |
| `PLAYER` | 0 | 0 | 0.000000 | 0.000000 | 0.000000 | 0/0 | 0 | 0 | 0 (0) |
| `QUEST_EDITOR` | 49 | 49 | 48.647477 | 48.647477 | 99.280565 | 5/5 | 2 | 0 | 2 (0) |
| `RANSACK` | 196 | 196 | 195.752622 | 195.752622 | 99.873787 | 2/2 | 3 | 1 | 0 (0) |
| `Rain` | 18 | 18 | 18.000000 | 18.000000 | 100.000000 | 0/0 | 2 | 0 | 1 (0) |
| `SAIL` | 86 | 86 | 85.993862 | 85.993862 | 99.992862 | 1/1 | 4 | 1 | 0 (0) |
| `SHADER` | 17 | 17 | 17.000000 | 17.000000 | 100.000000 | 0/0 | 0 | 0 | 1 (0) |
| `SHIP` | 59 | 59 | 56.746391 | 56.772032 | 96.223783 | 7/6 | 5 | 1 | 0 (0) |
| `SKIP_TIME` | 37 | 37 | 36.997608 | 36.997608 | 99.993534 | 1/1 | 0 | 0 | 2 (0) |
| `SPYGLASS` | 18 | 18 | 18.000000 | 18.000000 | 100.000000 | 0/0 | 0 | 0 | 1 (0) |
| `SQUAD_CONTROL` | 84 | 84 | 83.911554 | 83.911554 | 99.894707 | 2/2 | 0 | 0 | 0 (0) |
| `STATUS` | 229 | 229 | 228.921060 | 228.921060 | 99.965528 | 2/2 | 63 | 3 | 0 (0) |
| `SUN` | 13 | 13 | 12.300837 | 12.300837 | 94.621823 | 3/3 | 0 | 0 | 0 (0) |
| `Shadow` | 10 | 10 | 10.000000 | 10.000000 | 100.000000 | 0/0 | 1 | 0 | 0 (0) |
| `Smoke` | 35 | 35 | 34.743154 | 34.743154 | 99.266153 | 2/2 | 0 | 0 | 3 (0) |
| `TARGET` | 56 | 56 | 55.719834 | 55.719834 | 99.499704 | 3/3 | 1 | 0 | 2 (0) |
| `TOOLS_LAUNCHER` | 13 | 13 | 12.874404 | 12.874404 | 99.033876 | 2/2 | 0 | 0 | 0 (0) |
| `TOOLS_SHIPEDITOR` | 53 | 53 | 53.000000 | 53.000000 | 100.000000 | 0/0 | 0 | 0 | 2 (0) |
| `TOOLS_TACTIC` | 41 | 41 | 40.810245 | 40.810245 | 99.537183 | 2/2 | 0 | 0 | 1 (0) |
| `TOUCH` | 9 | 9 | 9.000000 | 9.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `TOWN` | 210 | 210 | 209.832330 | 209.832330 | 99.920157 | 3/3 | 4 | 1 | 0 (0) |
| `Tornado` | 27 | 27 | 27.000000 | 27.000000 | 100.000000 | 0/0 | 1 | 1 | 3 (0) |
| `VideoCamera` | 32 | 32 | 31.929017 | 31.929017 | 99.778179 | 2/2 | 4 | 1 | 4 (1) |
| `WSPOPUP` | 39 | 39 | 39.000000 | 39.000000 | 100.000000 | 0/0 | 0 | 0 | 1 (0) |
| `WS_BACKGROUND` | 19 | 19 | 18.552632 | 18.552632 | 97.645429 | 1/1 | 0 | 0 | 0 (0) |
| `WS_BUTTON` | 16 | 16 | 16.000000 | 16.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `WS_EDITSTRING` | 18 | 18 | 17.983333 | 17.983333 | 99.907407 | 1/1 | 0 | 1 | 2 (2) |
| `WS_HMENU` | 15 | 15 | 15.000000 | 15.000000 | 100.000000 | 0/0 | 0 | 0 | 1 (0) |
| `WS_LIST` | 18 | 18 | 18.000000 | 18.000000 | 100.000000 | 0/0 | 0 | 1 | 2 (0) |
| `WS_PROGRESS` | 16 | 16 | 16.000000 | 16.000000 | 100.000000 | 0/0 | 1 | 0 | 0 (0) |
| `WS_SLIDER` | 19 | 19 | 18.858788 | 18.868992 | 99.310484 | 3/2 | 1 | 0 | 0 (0) |
| `WS_SPIN` | 13 | 13 | 13.000000 | 13.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `WS_VCHECK` | 13 | 13 | 13.000000 | 13.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `WS_VMENU` | 13 | 13 | 13.000000 | 13.000000 | 100.000000 | 0/0 | 0 | 1 | 0 (0) |
| `WS_VRADIO` | 13 | 13 | 13.000000 | 13.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `WaterTrail` | 48 | 48 | 47.471119 | 47.471119 | 98.898165 | 3/3 | 2 | 1 | 1 (0) |
| `XWINDOWS` | 38 | 38 | 37.399922 | 37.399922 | 98.420846 | 2/2 | 0 | 1 | 3 (1) |
| `animal` | 15 | 15 | 15.000000 | 15.000000 | 100.000000 | 0/0 | 0 | 0 | 0 (0) |
| `cam_twn` | 21 | 21 | 20.687293 | 20.736473 | 98.745110 | 4/3 | 11 | 0 | 2 (0) |
| `coordinator` | 24 | 24 | 24.000000 | 24.000000 | 100.000000 | 0/0 | 1 | 7 | 1 (0) |
| `drunkard` | 28 | 28 | 27.956124 | 27.956124 | 99.843301 | 1/1 | 2 | 0 | 2 (0) |
| `exp_piece` | 15 | 15 | 14.622155 | 14.622155 | 97.481032 | 1/1 | 0 | 0 | 0 (0) |
| `l_flare` | 17 | 17 | 16.661635 | 16.661635 | 98.009619 | 1/1 | 0 | 0 | 0 (0) |
| `land_sector` | 41 | 41 | 40.399425 | 40.399425 | 98.535183 | 7/7 | 4 | 1 | 4 (1) |
| `nsea` | 69 | 69 | 64.669748 | 64.669748 | 93.724272 | 11/11 | 17 | 2 | 1 (0) |
| `sea` | 24 | 24 | 23.535211 | 23.535211 | 98.063380 | 1/1 | 2 | 0 | 2 (0) |
| `sea_sector` | 14 | 14 | 13.960317 | 13.960317 | 99.716553 | 1/1 | 2 | 0 | 1 (0) |
| `shelf` | 13 | 13 | 12.135328 | 12.135328 | 93.348680 | 2/2 | 3 | 2 | 1 (0) |
| `sky` | 11 | 11 | 10.926978 | 10.926978 | 99.336161 | 1/1 | 1 | 2 | 1 (0) |
| `tacticlogic` | 38 | 38 | 37.898451 | 37.898451 | 99.732766 | 1/1 | 2 | 0 | 3 (0) |
| `twn_fontoms` | 36 | 36 | 36.000000 | 36.000000 | 100.000000 | 0/0 | 2 | 5 | 1 (0) |
| `zombi` | 42 | 42 | 41.605604 | 41.605604 | 99.060962 | 5/5 | 3 | 5 | 2 (0) |

## 4. Audit suite results

### A. Style rules scan (`style_rules_scan.py --all`)

- Scanned 748 files in 106 modules (105 target directories + `COMMON_H`), rules 1–8.
- Total findings 4733: **413 candidate**, 4287 likely_exempt, 33 approved_exception.
- Rule breakdown:

| rule | description | candidate | likely_exempt | approved_exception | total |
|---:|---|---:|---:|---:|---:|
| 1 | raw pointer arithmetic | 2 | 0 | 0 | 2 |
| 2 | dummy variables / artificial volatility | 3 | 0 | 0 | 3 |
| 3 | cast chains | 1 | 0 | 0 | 1 |
| 4 | inline assembly / intrinsics | 0 | 0 | 33 | 33 |
| 5 | goto / labels | 36 | 332 | 0 | 368 |
| 6 | semantic names | 270 | 2625 | 0 | 2895 |
| 7 | array byte-walking / byte offsets | 7 | 0 | 0 | 7 |
| 8 | magic numbers / capacity constants | 94 | 1330 | 0 | 1424 |

- The 33 approved rule-4 exceptions are the unchanged `AGENTS.md` asm allowlist.
- The 413 candidates are documented exceptions ledgered in `docs/style-rules-audit.md` §8/§9.4 (413/413 covered, 0 undocumented), spread over 48 modules; 58 modules have zero candidates (56 only likely_exempt/approved findings; `MODEL` and `Marker` have no findings). Of the 413, 351 belong to the 105 target directories and 62 to `COMMON_H`. Candidate counts per target are in §3; they are audit inputs, not automatic failures.

### B. Marker audit (`marker_audit.py`)

- Totals: **105 modules, 10363 markers, 10261 on a reference procedure start, 102 not on a start, 0 data-side markers in the wrong section**.
- The 102 off-start markers are interior markers in 35 modules (folded/merged or adjacent reference bodies split by our `FUNCTION` markers); the other 70 modules have 0 off-start markers. Per-module off-start counts are in §3.
- `docs/unmarked-debt.md` still describes an earlier count (`10,354` code markers, `10,260` on start, `94` not on start). Its live conclusion (`Current debt: None`) is supported by the 105/105 `ref_inventory` check below, but its marker counts are stale against the live 10,363 / 10,261 / 102 audit.

### C. Blindspots (`blindspots.py --all`) and structural witness

Source: refreshed `docs/blind-spots.md` / `docs/blind-spots.csv`.

- Inventory procedures: **20,669**.
- Annotated at procedure start: **10,262**; annotated only through an interior marker: **19**; documented-unannotated: **134**; **blind: 10,254 (1,469,695 bytes)** in 85 modules; 20 modules have no blind procedure.
- Coverage gaps passing the literal filter: **101**, of which **7 contain non-padding bytes**:

| module | start | size | evidence |
|---|---|---:|---|
| `XWINDOWS` | `0x10002d21` | 1887 | coverage.before gap `0x10002d21..0x10003480` unexplained; non-padding bytes at start; not a proc start; absent from catalogue |
| `VideoCamera` | `0x10002e84` | 1548 | coverage.before gap `0x10002e84..0x10003490` unexplained; non-padding bytes at start; not a proc start; absent from catalogue |
| `land_sector` | `0x10003fd0` | 1248 | coverage.before gap `0x10003fd0..0x100044b0` unexplained; non-padding bytes at start; not a proc start; absent from catalogue |
| `DIALOG_TERMINAL` | `0x100036c1` | 735 | coverage.before gap `0x100036c1..0x100039a0` unexplained; non-padding bytes at start; not a proc start; absent from catalogue |
| `WS_EDITSTRING` | `0x10001ed9` | 311 | coverage.before gap `0x10001ed9..0x10002010` unexplained; non-padding bytes at start; not a proc start; absent from catalogue |
| `WS_EDITSTRING` | `0x10001ab5` | 267 | coverage.before gap `0x10001ab5..0x10001bc0` unexplained; non-padding bytes at start; not a proc start; absent from catalogue |
| `CAMERA_FOLLOW` | `0x10003cc0` | 128 | coverage.before gap `0x10003cc0..0x10003d40` unexplained; non-padding bytes at start; not a proc start; absent from catalogue |

- **Resolution (AUDIT-GAPS-P0, post-baseline; details in `docs/decompilation-review.md` §6.7):**
  all 7 rows above are non-code switch-table blocks (alignment padding +
  jump table + byte-index table, followed in four cases by an already annotated
  and matched body):
  - `XWINDOWS 0x10002d21..0x10003480`: 3 B pad + 9-dword jump `jpt_10002899`
    `0x10002d24` + 20-byte index `0x10002d48` + 4 B `0x90` +
    `WS_LIST::ProcessMessage(dword,dword,dword)` `0x10002d60..0x10003472`
    (100%) + 14 B `0x90`.
  - `VideoCamera 0x10002e84..0x10003490`: jump `jpt_10002408` `0x10002e84` +
    index `loc_10002E9C` `0x10002e9c` + jump `jpt_100024AE` `0x10002ef4` +
    index `sub_10002F24` `0x10002f24` (100 B + 8 B `0x90`) +
    `ProcessMessage(unsigned char *)` `0x10002f90..0x1000348e` (100%) + 2 B
    `0x90`.
  - `land_sector 0x10003fd0..0x100044b0`: 5-dword jump `jpt_10003C5A`
    `0x10003fd0` + 11-byte index `0x10003fe4` + 1 B `0x90` + `LoadLocation`
    `0x10003ff0..0x10004454` (95.44%) + EH funclets `0x10004455..0x100044a2` +
    14 B `0x90`.
  - `DIALOG_TERMINAL 0x100036c1..0x100039a0`: 3 B pad + 6-dword jump
    `jpt_1000334E` `0x100036c4` + 28-byte index `0x100036dc` + 8 B `0x90` +
    `WrapText` `0x10003700..0x10003997` (100%) + 9 B `0x90`.
  - `WS_EDITSTRING 0x10001ab5..0x10001bc0`: 3 B pad + 6-dword jump
    `jpt_100019B7` `0x10001ab8` + 15-byte index `0x10001ad0` + 1 B `0x90` +
    `AdjustScroll` `0x10001ae0..0x10001bb5` (100%) + 11 B `0x90`.
  - `WS_EDITSTRING 0x10001ed9..0x10002010`: 3 B pad + 9-dword jump
    `jpt_10001CDD` `0x10001edc` + 39-byte index `0x10001f00` + 9 B `0x90` +
    `ProcessMessage(dword,dword,dword)` `0x10001f30..0x10002002` (100%) + 14 B
    `0x90`.
  - `CAMERA_FOLLOW 0x10003cc0..0x10003d40`: jump `jpt_10003717`
    `0x10003cc0` + index `loc_10003CDC` `0x10003cdc` + jump `jpt_10003BAC`
    `0x10003cf8` + index `sub_10003D18` `0x10003d18` + 9 B `0x90`.
  Starts/tables were added to the catalogues' `// Not functions` comments and
  `notes/<T>.md`; a re-run of `blindspots.py --all` reports 94 gap rows with
  0 non-padding bytes (down from 101/7), with the remaining rows alignment
  padding before known starts. No missing body was found; `structure_only_strong`
  stays empty (`0 strong`).

- Ghidra crosscheck: 17,174 Ghidra procedures; 16,553 `same_start`; 3,748 IDA-only; **0 Ghidra-only**.
- Exact IDA/Ghidra intersection: 16,678 of 20,669 inventory starts.
- Neutral PE structural sweep: 3,915,776 `.text` bytes, 3,558,426 walked as instructions; 74,247 starts; 19,386 IDA starts reached at an instruction boundary; 19,146 IDA starts confirmed as structural starts; **249 starts outside every IDA interval (0 strong / 249 weak)**, of which 186 are not mentioned in the catalogue and emitted as `structure-only` rows; **306,651 unexplained `.text` bytes in 3,973 spans**.
- RTTI/type_info class witness: 34 class names found; 9 have no catalogue mention (`type_info` x8 and `streambuf` x1).
- Bound recorded by `blindspots.py`: at most 25,324 bytes / 181 spans remain candidates for hidden code after excluding padding, referenced data, reachable code, wholly IDA-covered ranges and matched bodies.

### D. Structure audit (`structure_audit.py --all`)

- **105 modules, 3,915,776 `.text` bytes, 306,651 unexplained bytes, 249 structure-only starts outside IDA (0 strong / 249 weak)**.
- Unexplained span classes: padding/alignment 235,049 bytes / 2,413 spans; referenced data 11,221 / 355; code 22,436 / 153; unclassified residual 37,945 / 1,052. These global classes cover the whole binaries (including CRT/library and residual ranges); the `gap-unexplained: 0`, no `code`/`unclassified` module-range and no strong miss criteria are checked per target in the per-batch reviews via `structure_audit.py --module <T>`.

### E. Annotations lint and inventory coverage

- `annotations_lint.py --strict`: exit 0, clean.
- `ref_inventory.py --target <T> --check-catalogue reccmp/annotations/<T>.cpp`: **105/105 exit 0**, no missing module body reported.
- Canonical reports: 105/105 present; all newer than their target annotations and `sd1_source/<T>/` files.

## 5. Baseline observations / open items

1. **B19-01 (baseline finding in `FANTOMS`):** `reccmp/annotations/FANTOMS.cpp` omits the `LIBRARY` marker at `0x10005422` (`DllEntryPoint`, inventory class `library`), so `__DllMainCRTStartup@12` is counted as the 42nd function row; the live canonical report reads 42 rows/42 implemented and `notes/fantoms.md` relies on this for its score. This is a BLOCKER-class annotation issue for the B19 batch to remediate by adding the `LIBRARY` marker and re-measuring (expected `function_count` 41); baseline metrics above still quote the live 42-row report.
2. **Seven non-padding coverage gaps** exist in six targets (`XWINDOWS`, `VideoCamera`, `land_sector`, `DIALOG_TERMINAL`, `WS_EDITSTRING`, `CAMERA_FOLLOW`); see §4C. They are baseline facts for the owning batches to classify or document; the global structure audit reports 0 strong starts and 0 strong missed bodies. **Resolved by AUDIT-GAPS-P0:** all seven are padding + switch jump/byte-index tables or already annotated bodies (no missing code), documented in the catalogue comments and `notes/<T>.md`; re-run `blindspots.py --all` gives 94 gap rows, 0 non-padding; see §4C resolution and `docs/decompilation-review.md` §6.7.
3. **Documentation drift:** `docs/unmarked-debt.md` marker counts are stale (`10,354 / 10,260 / 94` vs live `10,363 / 10,261 / 102`), although its zero-debt conclusion agrees with the 105/105 inventory check. Per-module notes/folded-name/bug-log drift and missing original-engine bug entries are recorded by the individual batch reports, not in this baseline.
4. **No fixes were applied by this baseline.** All findings and remediation decisions belong to the owning batch/synthesis tasks; the numbers in §2–§4 are the unmodified starting state at `HEAD 901cec5f`.
