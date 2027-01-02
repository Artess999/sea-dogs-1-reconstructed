# WATER TRAIL - reconstruction record

Status: **IN PROGRESS** (2027-01-01). First pass complete: **45/45**
inventory module bodies implemented and matched, plus the two
IDA-misnamed scalar deleting destructors (`TRAIL_POINT` `0x100017a0` and
`TRAIL_PARTICLE` `0x10001c40`) and the IDA-merged `WATER_TRAIL`
constructor at `0x10003160` (split from `CreateEntity`) = **48/48**
catalogued module `FUNCTION` rows (`Implemented == function_count`);
`datacmp` **31 variables / 0 issues**; `verexp` empty; all **6 vtables
100%**; PE structural audit clean in the module code range. Original-engine
bugs recorded: #6, #58, #120, #130, #131, #451, #452 (behavior preserved).
Forty-five
function rows are exact; three rows are open source-form/scheduling/
register-allocation residues. No raw pointer arithmetic, dummy variables,
artificial volatility, cast chains or `COMMON_H` edits were added. The only
inline assembly is the user-approved `__asm int 3` in `BuildStrip` that
reproduces the reference debug trap at `0x10002500`.
Two of the extra `FUNCTION` markers correspond to library-class inventory
bodies whose IDA names are the CRT facet signature; they are the
module's scalar deleting destructors. The third extra marker is the
split `WATER_TRAIL` constructor (`0x10003160`).

The three scalar deleting destructors (`WATER_TRAIL_CORE` `0x100011a0`,
`TRAIL_POINT` `0x100017a0`, `TRAIL_PARTICLE` `0x10001c40`) are now exact.
They require target flag `/Ob2` (the reference inlines the out-of-line
virtual destructors into `??_G`) plus the reference's five-TU split so
cross-class calls stay out-of-line: `a_base.cpp` (base + data), `b_core.cpp`
(`WATER_TRAIL_CORE`), `c_points.cpp` (`TRAIL_POINT`, `TRAIL_PARTICLE`,
`BuildStrip`), `d_helpers.cpp` (clip/line/projection helpers), `e_entity.cpp`
(`WATER_TRAIL` + `CreateEntity`). With `/Ob2` in one combined TU the compiler
also inlined `TRAIL_POINT::Update`/the destructors into their cross-class
callers and emptied several helper bodies; splitting the TUs restores every
reference symbol. After the move the ICF survivor names changed:
`0x10001050` is `??_EGAME_ENTITY@@UAEPAXI@Z` and `0x10001090` is
`?ProcessMessage@Entity@@UAEJPAE@Z` in our PDB, and the catalogue
uses those folded names. `CreateEntity` splits the IDA-merged reference
body at the out-of-line constructor entry `0x10003160` (`??0WATER_TRAIL@@QAE@XZ`);
the constructor body and factory stub are exact. `#pragma inline_depth(0)`
scoped to `CreateEntity` keeps the header-inline constructor out-of-line,
which also preserves the folded `Entity::ProcessMessage` survivor name
(without it the extra constructor COMDAT flips ICF to `Entity::Execute`).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.898165%**, Progress **98.898165%**, Implemented **100.00% (48 / 48)** |
| exact rows | **45 / 48** function rows at 100% + **6 / 6** vtables at 100% (51 / 54 JSON function+vtable rows); 3 open function rows listed below |
| `reccmp-datacmp --all --verbose` | **31 variables, 0 issues** (all MATCH; 31 `GLOBAL` variables and 5 `STRING` literals) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **6 tables, 100%**: `GAME_ENTITY` `0x1000a0a0`, `Entity` `0x1000a0cc`, `WATER_TRAIL_CORE` `0x1000a0f0`, `TRAIL_POINT` `0x1000a10c`, `TRAIL_PARTICLE` `0x1000a168`, `WATER_TRAIL` `0x1000a180` |
| `.text` | ref **`0x8e12`**, accepted/analysis **`0x8dd2`** (-`0x40`); analysis parity `.text 0x8dd2 bytes on both sides` |
| `.rdata` | ref **`0xaa3`**, accepted **`0xa93`**, analysis **`0xab3`** (debug-directory shift on analysis) |
| `.data` | ref **`0x4d260`**, accepted/analysis **`0x4d460`** (+`0x200`; BSS/linker layout differs, data matches by name via `datacmp`) |
| `.reloc` | ref **`0xd58`**, ours **`0xd4c`** |
| toolchain | VS6 SP3 (`0x0b/8447` module objects x5) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`COMPILER-MATCH`** (all 7 entries identical, 0 ref-only/ours-only) |
| target row | `tools/recon/targets.json`: DLL `WaterTrail.dll`, `libs` `[]`, `/Ow /Ob2`; five translating units `a_base.cpp`, `b_core.cpp`, `c_points.cpp`, `d_helpers.cpp`, `e_entity.cpp` keep the reference 5 Rich module objects |
| analysis parity | `.text 0x8dd2 bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target WaterTrail`) |
| structure audit | module code range `0x10001000..0x10003e10` = first module `FUNCTION` to first `LIBRARY` (`??3`): **1** span, `0x10002501` size 47, class **padding** (`gap immediately after a walked body`); **0** code/unclassified spans in the module range; `structure_only_strong` empty, one weak outside-IDA start `0x10009118` (CRT; 0 strong). All other 47 audit spans are above the module range (first at `0x10006f57`; `padding=803B/30s`, `data=62B/2s`, `code=2024B/4s`, `unclassified=720B/12s`). `blindspots`: 54 annotated at start, 0 interior only, 201 blind procedures (CRT/library), `gap-unexplained: 1 (0 with non-padding bytes)`, Ghidra 162 procedures / 160 same-start / 95 IDA-only / 0 Ghidra-only |
| catalogue | `ref_inventory --check-catalogue`: **45 module bodies, all marked, no missing body**; annotation has **48 FUNCTION**, **7 LIBRARY**, **31 GLOBAL**, **5 STRING**, **6 VTABLE** markers; `annotations_lint.py` clean (exit 0). The 48 `FUNCTION` markers are 45 inventory module bodies + 2 scalar deleting destructors (`0x100017a0`, `0x10001c40`) + the split `WATER_TRAIL` constructor (`0x10003160`); `ref_inventory` lists those two destructors as library-class `??_Gfacet@locale@std@@UAEPAXI@Z_0/_1` (expected review entries) |

The 48 `FUNCTION` markers are UTF-8 and not compiled. The 7 `LIBRARY`
markers cover first library body `??3` at `0x10003e10`, `_rand`, `__ftol`,
`__CIpow`, `_pow`, `??2` at `0x100040dd`, and the startup helper
`__DllMainCRTStartup@12` at `0x100041a3` (reference inventory names it
`DllEntryPoint`). Excluding the startup helper and the seven library rows
from `--nolib` leaves the 48 function rows: 45 module bodies + 2 scalar
deleting destructors + the split constructor.

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target WaterTrail`: **257** bodies,
**45 module**, **212 library**, **0 unknown**; export `0x10003140` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`.

Module layout recovered from the reference:

- `GAME_ENTITY : Entity`, size `0x158` (matrix, 6-float value array,
  id/handle/flags fields); 10 virtual slots (base slots plus `SetValue`,
  `SetAllValues`), vtable `0x1000a0a0`.
- `WATER_TRAIL_CORE`, size `0x411c` (`m_counts[64]`, `TRAIL_POINT
  m_points[128]` at `+0x104`, 256 `TRAIL_CORE_VERTEX` at `+0x2104`,
  threshold/timing fields), vtable `0x1000a0f0`.
- `TRAIL_POINT`, size `0x40`, virtual vtable `0x1000a10c`; `TRAIL_PARTICLE`,
  size `0x50`, vtable `0x1000a168`.
- `WATER_TRAIL : GAME_ENTITY`, size `0x4ccc` (`m_core` at `+0x164`,
  `TRAIL_PARTICLE m_particles[32]` at `+0x4280`, world/trail state at
  `+0x4c80..+0x4cc8`), vtable `0x1000a180`.
- Module data in `a_base.cpp`: 31 `GLOBAL` variables + 5 `STRING` literals (texture ids/names, coordinator
  strings, line/clip buffers, candidate indices, 2048-entry triangle/index
  buffers, render descriptor, trail matrix and color pointer). Reference
  addresses are kept in the catalogue; BSS symbol order is linker-dependent
  and matches by name through `datacmp` (0 issues). `g_renderDesc` is the
  `0x20`-byte mesh descriptor (`0x10057C80`) and the 4x4 transform matrix
  is the separate global `g_trailMatrix[16]` immediately after it at
  `0x10057CA0`; `TRAIL_PARTICLE::Render` zeroes it with `memset` while VC6
  schedules `rep stosd` before the independent descriptor field stores.

## Non-exact function rows

All 45 other function rows are exact 100% (base/Entity folded stubs, core
ctor/destructor/render/field setters, `WATER_TRAIL_CORE::Spawn`,
point/particle ctor/destructor/update,
`TRAIL_PARTICLE::Render`, `TRAIL_POINT::Reset`, `TRAIL_POINT::Append`, clip/line/projection helpers, `CopyXYZ`, `Eval` overloads,
`IntersectClipVertices`, `ProjectVertexToLines`, `ProjectVertexToEdges`,
`FinishVertexUV`, `ClipPolygon`, `CreateEntity`, `WATER_TRAIL::WATER_TRAIL`,
`WATER_TRAIL_CORE`/`TRAIL_POINT`/`TRAIL_PARTICLE`/`WATER_TRAIL` scalar
deleting destructors, `WATER_TRAIL::ProcessMessage` and all six vtables). Remaining rows:

| ref address | body | row | reason / status |
|---|---|---:|---|
| 0x10001210 | `WATER_TRAIL_CORE::Update` | 79.49 | Shared `CVECTOR mid` reused by the 8-step WaveHeight bisection and the final midpoint, `memcpy` endpoint copies (`rangeStart`/`rangeEnd`) and an explicit `CVECTOR diff` feeding scalar step fields reproduce the reference `sub esp,0x3c` frame, endpoint register allocation (`edi`/`ebp`/`ebx`), arithmetic, midpoint loop, frame division and spawn loop. The `memcpy` copies compile to the reference interleaved field loads/stores without a pointer cast. Remaining differences are compiler stack-slot/register-allocation tie-breaks: the reference orders the `CVECTOR` endpoint/step slots as `A [0x28]`, `B/step [0x34]` while ours places `B [0x10]` and `A [0x34]` with the step/diff temporaries shifted, and the remaining `fdiv`/`fxch` scheduling differs slightly. All arithmetic, bisection, spawn loop and state writes match; no missing handler/statement. |
| 0x10002130 | `BuildStrip` | 80.36 | Source-form alignment matches the reference branch layout: shared edge `invLen`, `<=`/`!=` condition orientation, `dword` loops, clipping reconvergence and swap order, reference operand/declaration order for edge `dz`/`dx`, fallback `g_edgeLengthScale` checks (one fallback keeps a named reciprocal temporary so the compiler does not cross-jump the two fallback blocks), the clipping loop without a redundant outer `g_polyCount` guard, named `dist`/`vValue` temporaries around `sqrt` so x87 stack cleanup matches, lineA-before-lineB setup order, split mode-1 `g_centerDistanceA/B` and edge2 `d` temporaries for reference operand order, and the shared inline `SetVertexDiffuse` helper so all three diffuse packs evaluate colors `0,1,2` in reference order. The degenerate mode-5 fallback carries the user-approved `__asm int 3` matching reference `0x10002500`; it also forces the reference EBP frame, so `#pragma optimize("y", off)` is no longer needed or present. Remaining differences are compiler register-allocation/scheduling tie-breaks: `prevParticle` keeps a stack home and reloads instead of staying in the reference `ebx` holder (shifting its own and the A-projection temp stack slots), constants `0`/`1` are locally rematerialized instead of hoisted to `edi`/`esi`, edge-1 `invLen` keeps an x87 register copy (`fst`/`fmul st`) instead of the reference memory spill (`fstp`/`fmul [mem]`), and color accumulators, clipping-loop temporaries and `g_dropCandidate` use different registers. All geometry, line clipping, candidate drop/swap, fan triangulation, projections and diffuse packing follow the reference; no missing handler or statement. |
| 0x100038a0 | `WATER_TRAIL::UpdateTrail` | 87.27 | Compute `dz` before `dx`, read `m_particles[i].prev` directly in the candidate test (so the loop induction pointer targets `&m_particles[i].prev` as in the reference), and order the chosen-particle field stores `dirSin`, `x`, `z`, `dirCos`, `next` before `prev`/`next` so VC6 schedules the spawn block and the final `WATER_TRAIL_CORE::Update` call arguments/registers as in the reference (the tail now matches exactly). Remaining differences are compiler tie-breaks: `delta` is still preloaded into `ebp` at entry instead of reloaded into `edx` at the spawn-elapsed add, the spawn-threshold `timeScale` read uses `[edi+0x2c]` instead of `[esi+0x42ac]`, the loop-exit branch orientation and fallback chosen-null check differ, a few spawn-block field load/store slots are reordered, and the matrix accumulators still differ in six `fld`/`fmul` operand-order pairs (A1/A2/B0/B1). All arithmetic, list links, state writes and calls match. |

## Verification notes

- `python tools\reccmp\build_debug_vc6.py --target WaterTrail --skip-build`
  reports `.text 0x8dd2 bytes on both sides` and the accepted/analysis PDB
  agrees.
- `CreateEntity` (`0x10003140`) is split from the IDA-merged
  `WATER_TRAIL::WATER_TRAIL` constructor (`0x10003160`) by a catalogue marker;
  both rows are 100%. `#pragma inline_depth(0)` is scoped to the final
  `CreateEntity` definition in `e_entity.cpp`; resetting is unnecessary
  because no code follows it, and it preserves the reference ICF survivor
  name for the folded `Entity` stubs.
- `reccmp-datacmp --target WaterTrail --all --verbose` reports
  `WaterTrail.dll - Variables: 31. Issues: 0`; every variable MATCH
  (including BSS globals with identical uninitialised reference bytes).
- `reccmp-verexp --target WaterTrail` emits no lines and exits 0.
- `reccmp-vtable --target WaterTrail` reports `Vtables found: 6. 100% match.`
- `ref_inventory --check-catalogue` reports no missing module body; the
  only non-module markers are the two intentional scalar destructors and
  the library markers (all listed as review entries).
- `structure_audit.py --module WaterTrail` and
  `blindspots.py --module WaterTrail` outputs are summarised in the table
  above; the module code range has no code/unclassified span and no strong
  structure-only start. The sole in-range span is the reference `int3`
  padding gap in `BuildStrip`, detailed in the row note.
- Rebuild with `.\tools\recon\build.ps1 -Target WaterTrail` and measure
  with the venv `reccmp-reccmp.exe --target WaterTrail --nolib` commands;
  the VC6 build is serialized.

- The coordinator color local in Realize is a `CVECTOR`
  (`COMMON_H/cvector.h`) passed directly to GetVec3 and `.v` to the render helpers.
- `WATER_TRAIL::Realize` matches after naming the fade factor
  (`float fade = distanceFactor * 0.0000125f; float alpha = 1.0f - fade;`),
  which makes VC6 schedule the `fsubr` after the render-service vtable load as
  in the reference.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **1** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- singleton int3 continuation: 1

Changed rows: `0x10002130` BuildStrip.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_core.cpp`, `c_points.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-WATERTRAIL-SPAWN: `WATER_TRAIL_CORE::Update` (`0x10001210`, `0x1000159e` push `80h`) calls `Spawn(128, ...)` while `m_points[128]` ends at `m_vertices` start (+0x104 + 0x2000 = +0x2104); verified original OOB write, preserved and recorded as bug #58 in `docs/original-engine-bugs.md`.

## Style-rule audit (WaterTrail)

- Tree state: branch `main`, HEAD `d16d90a1`; unstaged batch S-1 edits (SM-02).
- Scanner: `python tools\recon\style_rules_scan.py --module WaterTrail --include-exempt --json %TEMP%\opencode\style-audit-after-s1.json`
- Summary: before candidate=10 (r2 2, r6 6, r8 2) -> after candidate=2 (r6 2); fixed 8, retained documented exceptions 2. Final global scan candidate 549; WaterTrail candidate 2.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1,3,4,5,7 | 0 | 0 | - | - |
| 2 dummy/volatile | 2 | 2 | fixed 2 | `b_core.cpp:71`, `e_entity.cpp:119` removed `(void)` discard from reference-required `WaveHeight`/`GetFloat(3)` calls (plain calls; codegen unchanged) |
| 6 names | 6 | 6 | fixed 4, exception 2 (`TRAIL_MESH_VERTEX::u/v`) | `WATER_TRAIL.h:92` `TRAIL_LINE::d` -> `offset` (all uses); `WATER_TRAIL.h:105-107` `TRAIL_INDEX::i0/i1/i2` -> `index0/index1/index2` (`c_points.cpp:254-256`); `WATER_TRAIL.h:34-35` UV exception §8.30 |
| 8 magic/capacity | 2 | 2 | fixed 2 | `e_entity.cpp:57,72` `head.id - 0x10 != 8/0x18` -> `sizeof(MESSAGE_HEAD)`/`sizeof(TRAIL_*_MESSAGE) - sizeof(MESSAGE_HEAD)` (same constants) |

- Retained exceptions (documented in §8.30):
  - `WATER_TRAIL.h:34-35` `TRAIL_MESH_VERTEX::u/v` conventional D3D UV coordinates (§8.1/§8.7/§8.12/§8.23/§8.30).
- Original-engine bug references: existing #58 preserved; no new bug identified; GOG patches: none.
- Cross-module checks: `WATER_TRAIL.h` included only by WaterTrail sources; `sea_entity.h`/`coordinator.h` untouched; only WaterTrail rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x8dd2` bytes on both sides.
  - reccmp --nolib: 48/48 implemented, Accuracy/Progress 98.898165% (equal baseline; pre-existing `WATER_TRAIL_CORE::Update` 79.49%, `BuildStrip` 80.36%, `WATER_TRAIL::UpdateTrail` 87.27% unchanged); canonical JSON matches baseline semantically: 0 row/matching/name/recomp differences; `BuildStrip` diff annotation symbol text now renders renamed `g_indices[0].index2` instead of `g_indices[0].i2` (same offset/instructions/matching; recorded in §8.30).
  - datacmp: 31 variables / 0 issues; verexp: empty; reccmp-vtable: 6/6 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing three residues unchanged; field-rename PDB annotation noted above.

## R-016 develop cleanup (2027-01-02)

- `BuildStrip` `int 3` replaced with `TriggerDebugBreak` (`COMMON_H/debug_break.h`). `WaterTrail` rebuilt clean.

## Original bug fixes in touched functions (2027-01-02)

- #6: `BuildStrip` debugger trap removed; the degenerate zero-length edge branch now takes its fallback path. `WaterTrail` rebuilt clean.
- #58: `WATER_TRAIL_CORE::Update` first-spawn branch selects the first inactive `m_points` slot instead of indexing 128; covered by `test/behavior/test_watertrail_core.cpp`. `WaterTrail` rebuilt clean.

## Original bug fixes (2027-01-02)

- #120: every listed ProcessMessage guards NULL pData before dereferencing it; Shadow also guards missing api, Tornado guards missing coordinator/smoke, FOUNTAIN guards missing sound service.
- #130: ResetTrail returns immediately when shipEntity is null, so reset before first Execute is safe.
- #131: Execute requires both shipEntity and emitterEntity; Realize requires both plus service/api; UpdateTrail guards both pointers consistently.
- #451: WATER_TRAIL constructor initializes m_coordinator (and api/renderer pointers); Init clears coordinator before lookup.
- #452: WATER_TRAIL::Realize returns 0 when GetCamera(viewId) returns null before using view fields.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
