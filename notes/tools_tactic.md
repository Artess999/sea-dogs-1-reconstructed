# TOOLS_TACTIC - first-pass record

Status: **IN PROGRESS** (2027-01-01; reccmp closure pending).
All 41 module bodies and the module's `.data`/`.bss` globals are reconstructed
in clean VC6 C++; `reccmp --nolib` reports **Implemented 100.00% (41/41)**,
Accuracy and Progress **99.537183%**. Thirty-nine rows plus three vtables are
exact; the two remaining rows are compiler tie-breaks (scheduling/register/
stack-slot choices), not missing statements, handlers or bodies.
Original-engine bugs recorded: #223, #224, #453-#456 (behavior preserved).

## Numbers

| check | result |
|---|---|
| `reccmp --nolib` | Implemented **100.00% (41/41)**; Accuracy **99.537183%**; Progress **99.537183%** |
| `reccmp-datacmp --all --verbose` | **37 variables, 0 issues** (37 `GLOBAL` variables; 315 module string literals are `STRING` markers; `asc_1000EE48` is a `STRING` marker for the `.dlt` literal at 0x1000ee48) |
| `reccmp-verexp` | empty (no version-export mismatches) |
| `reccmp-vtable` | **3 vtables, 100% match** (`IDF` 0x1000d0c8, `TACTIC` 0x1000d0d0, `Entity` 0x1000d120) |
| `build_debug_vc6.py` | `.text 0xb0f0 bytes on both sides` (accepted/analysis logical parity; module `.text` vsize `0xb0f0` vs ref `0xb0fc`) |
| `ref_inventory --check-catalogue` | exit 0; no missing module body (207 dumped bodies: 1 module, 181 library, 25 IDA-unknown module bodies; catalogue marks all 41 module addresses) |
| `blindspots.py` | 207 procedures: 207 at start, 0 interior-only, blind 0; gap-unexplained 1 (0 non-padding bytes); 3 outside-IDA, 0 strong |
| `structure_audit.py` | 203 IDA starts reached and confirmed; `structure_only_strong` empty; in the module range `0x10001000..0x10004be0` the only unexplained spans are alignment padding `0x10003781` (3 B) and `0x10003786` (2 B) |
| toolchain | VS6 SP3 (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472) + RTM `VC98\LIB`, `/ML`; Rich verdict **LIB-DIFF**: the 5 module objects `0x0b/8447` match; ref-only `0xc1c7b` x2 and expected CRT/count differences (`0x10000` 49/51, `0xa1fe8` 75/85) |

`.text` module code range is `0x10001000..0x10004bb0` (41 bodies; first
library body at `0x100053f0`).

## Build layout

Split into five translation units to match the reference's five `0x0b/8447`
module objects:

- `sd1_source/TOOLS_TACTIC/TOOLS_TACTIC.h` - interfaces, structs/class layout,
  globals
- `sd1_source/TOOLS_TACTIC/TOOLS_TACTIC_strings.h` - generated extern data
  declarations
- `sd1_source/TOOLS_TACTIC/a_data.cpp` - generated initialized module data,
  strings/tables, BSS globals
- `sd1_source/TOOLS_TACTIC/b_ui.cpp` - 11 widget builders, `RECT_F::IsInside`,
  `InitQuad`, constants
- `sd1_source/TOOLS_TACTIC/c_idf.cpp` - `IDF` (all rows 100%)
- `sd1_source/TOOLS_TACTIC/d_entity.cpp` - `CreateEntity`, `Init`, `Execute`,
  `Realize`, `OnMouseMove`, `ProcessMessage(dword, dword, dword)`,
  `BuildSaveBlock`, `SaveTactic`, `LoadTactic`, `RefreshShipMenus`, `LoadMap`,
  `ProcessMessage(unsigned char *)`
- `sd1_source/TOOLS_TACTIC/e_draw.cpp` - `LoadIslands`, `DrawShips`, `Realize`,
  `BuildUI`

Cflags added for `TOOLS_TACTIC` in `tools/recon/targets.json`:
`/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`.

## Rows below 100% (tie-break residues)

| ref address | body | score | residue |
|---|---|---|---|
| 0x10003210 | `TACTIC::DrawShips` | 90.66% | Source uses `float gridX/gridY` (the reference consumes the grid x87 registers destructively in `rotatedX`), `pixelX/pixelY` variables for the quad coordinates with inline rotated bounds expressions, and x-then-y marker assignments. Remaining differences are compiler tie-breaks: prologue `fld st(0)` copy and centerY `fadd`/`fld` shape, CSE duplicate `pixelY` spill in the inner transform, `InitQuad` by-value copy register order, marker `rotatedY` spill/reload order, and the cos/sin equal-density stack-slot tie (all other scalar slots match the reference). Behavior is complete and function body matches the reference operations. |
| 0x100037a0 | `TACTIC::Realize` | 90.36% | x87 expression/store scheduling in the wind-quad transform (`x` evaluated before the `rotatedY` spill/reload in our build) and register order in the outgoing `g_mapRect` by-value copy for `InitQuad`; array stack-slot order, initialization/reset/loop and function body match; behavior complete. |

## `TACTIC::Realize` residue check (2026-12-26)

Functional identity rechecked against the IDA dump (`ref/rea/ida/TOOLS_TACTIC/asm/100037A0.asm`):
all render-state save/restore calls, wind-quad initialization/reset/transform,
sector-map loop, `DrawShips` call and the two `InitQuad`/`DrawProjectedTriangles`
pairs are present and in the reference field/call order. Only two codegen
residues remain:

- Wind-quad transform loop (`0x1000392b..0x10003974`): the reference computes
  `rotatedY = offsetY * cosAngle - offsetX * sinAngle`, stores it with
  `fstp dword ptr [esp+0x38]` before `x`, then reloads it for `y` (`fld`). Our
  `/Og` build evaluates the `x` chain before `rotatedY` and keeps the value in
  x87 (`fst`, no reload). Under `/Od` alone the same source emits the reference
  order `rotatedY, x, y`, so this is C2's `/Og` x87 live-range/scheduling
  decision, not a missing statement. The reference and our build have the same
  frame slots (`cornerXOffsets` 0x10, `cornerYOffsets` 0x20, `rotatedY` 0x38,
  `screenHeight` 0x40, `screenWidth` 0x48) and identical setup/teardown code.
- `InitQuad(mapBorder, g_mapRect)` by-value copy (`0x10003a9c..0x10003ac7`):
  reference uses `edx` as the outgoing stack destination, `eax` as the dword
  source temp, and sets `ecx = mapBorder` before the stores; our build uses
  `ecx` as destination with `edx`/`eax` temps and sets `ecx` after. A local
  `RECT_F` copy variant produced an `edi`/`esi` four-dword copy (not reference)
  and was reverted.

Compiler-source checks (`D:\msvc6-research`): `c2/x87/x87_score_live_ranges.c`,
`x87_queue_live_ranges.c` (queue tie is the tuple ordinal),
`c2/regalloc/allocate_x87_live_ranges.c`, `build_live_ranges.c`,
`c2/frame/sort_stack_slots_by_density.c` and the `MSVC6-tooling` `/Od`
name-hash/density probes. Source variants tried without matching the reference:
reordered offsets/statements, uninitialized vs initialized declarations,
function-scope hoisting of locals, explicit casts, float/double offset types,
const/register, inline `rotatedY` cast, pointer/array/struct wrappers, array
declaration swaps, moved declarations/functions, and `/O`/`/G` flag subsets and
CPU targets. Any extra float cast or wrapper changes the stack-slot density
sort and shifts the otherwise matching frame; no clean source form produced the
reference `fstp`/`fld` schedule while keeping the reference frame and block 1.
The row remains a VC6 compiler scheduling/register-allocation tie-break at
90.36% (`Implemented` stays 100%, `datacmp` 0 issues).

All other bodies are raw 100% in the current report (`BuildSaveBlock` and
`LoadTactic` both match 1.0; the earlier 0.9960 / 0.9971 figures are
superseded).

## Historical pass log (not current state)

> The dated pass records below are historical; the current state is the
> Numbers and Rows-below-100 sections above (Accuracy 99.537183%, 41/41,
> datacmp 37/0).

### Current pass changes

- `TACTIC::DrawShips` 81.41% -> 90.66%: changed the cell grid intermediates to `float`, kept `pixelX/pixelY` variables for the quad fields while the bounds test uses inline rotated expressions (matching the reference slot density/order for all scalar slots except the cos/sin tie), and reordered the marker corner writes to X before Y so the generated stores match the reference order. Rebuild/measure confirmed `datacmp` 37 variables/0 issues (the 351 figure in this historical line is superseded), `verexp` empty, vtables 3/100%, Accepted/analysis `.text` parity `0xb0f0`.
- `TACTIC::DrawShips` 77.30% -> 81.41%: moved the zero-initialised ship
  counts after the two formation VAPI calls (matching the reference zero-store
  schedule), wrote the bounds test as `> radiusSq` with `outOfBounds = 1`
  first (matching the reference `jne`/fallthrough block layout), and changed
  the marker offsets to `float` locals assigned from the double literals (the
  x87 marker transform then emits the reference `fld st(0)`/`fmul` schedule).
- `InitQuad` now takes `RECT_F rect` by value (symbol
  `?InitQuad@@YIXPAUTEXTURED_FACE@@URECT_F@@@Z`) instead of four float
  parameters; both callers pass the 16-byte aggregate, matching the
  reference's `sub esp,0x10` outgoing stack copy. `TACTIC::DrawShips`
  improved from 71.27% to 77.30%; `TACTIC::Realize` call setup is now the
  same by-value copy shape.
- `TACTIC::Realize` 87.68% -> 90.36%: array initializer/declaration order,
  reset order and offset evaluation order now match the reference stack
  layout (`cornerXOffsets` at `[esp+0x10]`, `cornerYOffsets` at
  `[esp+0x20]`, init Y then X, reset X then Y, loop/transform order) and the
  `InitQuad` annotation symbol was updated to the PDB name. The remaining
  diff is the x87 scheduling of the transform (`rotatedY` computation/store
  order) plus register allocation of the `g_mapRect` argument copy; all
  statements, calls and field updates match.

## Follow-up review changes

- `DrawShips`: 59.13% -> 71.35% by using double intermediates for the cell
  transform, explicit `qpts[4]` quad coordinates, reference marker array
  order/transform (Y before X), and reference ternary branch direction; local
  declaration/early-zero order was aligned for the `shipCount`/formation registers.
- `Realize`: 86.46% -> 87.68% by fixing the two marker corner arrays' orientation
  and declaration/source order; `Realize` now uses unnamed parameters
  instead of `(void)` statements (codegen and PDB symbols unchanged).
- `ProcessMessage`: 98.46% -> 99.39% by writing the menu bounds condition as
  `reserved == 0 || reserved == 1`; removed an unused `int right` local in
  `OnMouseMove`.
- `LoadMap`: tried the `.data` symbol `asc_1000EE48` (direct `strcat` and
  explicit `strlen`+`memcpy` variants); both changed the inlined copy shape
  and scored below the literal form, so reverted to `strcat(FileName, ".dlt")`.

## Second rework pass changes (98.33 -> 98.52)

- `BuildSaveBlock` and `LoadTactic` closed to 100 by using implicit
  double-to-float assignment for the compass angle (`m_save.compassAngle = m_compassAngle + pi`
  / `m_compassAngle = m_save.compassAngle - pi`), which fixes the FPU store/load
  schedule.
- `ProcessMessage` closed to 100 by holding `m_selectedName` in a local
  `const char * selName` in both the our-menu and enemy-menu blocks, which
  schedules the `lea` before the `jl` test.
- `BuildUI` closed to 100 by restoring the reference geometry-before-text/style
  parameter order on `CreateRadioControl`, `CreateButtonControl`,
  `CreateCheckControl`, `CreateEditControl`, and `CreateBackgroundControl`
  (the mapped `__fastcall` register/stack homes are unchanged; PDB symbol
  names were updated in the catalogue), and adding the inline
  `LoadNationsInto(TACTIC *)` helper for the `IDF` failure-path
  destructor layout.
- `LoadMap` closed to 100 by relocating the string definitions after `.dlt`
  (`aT256x256Tf_0` through `asc_1000EEE0`) from `a_data.cpp` to `e_draw.cpp`;
  the `".dlt"` literal from `d_entity.cpp` now lands at `0x1000ee48`, matching
  the reference `.data` symbol, and the annotation at that address became
  `// STRING: TOOLS_TACTIC 0x1000ee48`. `datacmp` is 37 variables / 0 issues
  in the current report (the historical 351 count included converted strings).
- `Init` closed to 100 by replacing the individual zero stores with
  `memset(&g_mapPixelDataSize, 0, 20)` (the five globals are explicitly
  zero-initialized in `a_data.cpp` so VC6 lays them out contiguously in
  reference order), reproducing the `xor eax, eax` global-zero register, and
  by using direct `m_sectors[sectorIndex * 3 + ...]` indexing with the
  reference field store order (`color, back, v, u`). This reproduces the
  vertex-loop pointer anchor at `[ecx+0xc]` and the outer `inc edi` /
  `add ecx, 0x60` update order.
- Tried and reverted: swapping the local array declarations/roles in `Realize`
  (stack-slot permutation not resolved) and per-flag variations.
- `OnMouseMove` closed to 100 by storing the `(long)x`/`(long)y` casts in a
  `POINT` (`mousePos.x`/`mousePos.y`) before the `IsInside` call, which keeps the
  reference x-then-y `__ftol` order and early `edi` save, and by moving
  `atan(slope)` inside the `x > centerX` branches, which matches the reference
  `fcomp`/`fld1`/`fpatan` scheduling and epilogue `edi` restores.

## Notable contract facts

- `Entity` has 9 virtual slots with slot 0 as the virtual destructor
  (`??_GEntity@@UAEPAXI@Z`); the folded Entity stubs are catalogued with our
  current PDB names: `0x10002140 ?Init@Entity@@UAEHPAX@Z`,
  `0x10002150 ?ProcessMessage@Entity@@UAEJPAE@Z`,
  `0x10002160 ?Realize@Entity@@UAEJKJ@Z`,
  `0x10002170 ?ProcessMessage@Entity@@UAEJKKK@Z` and
  `0x10002180 ??_GEntity@@UAEPAXI@Z`.
- `IDF` scalar deleting destructor is catalogued as
  `??_GIDF@@UAEPAXI@Z`.
- Module data layout follows the reference: initialized data/strings at the
  reference addresses (`0x1000e030..0x1000eee0`), BSS globals live after the
  initialized block; `g_eventOwner = -1`, `g_compassTexture = -1`,
  `g_mapScale = 0.2f`.
- Library-call markers include `_fsopen` 0x10005727, `_fopen` 0x10005747,
  `__chkstk` 0x10005850.
- `LoadTactic` strips the tactic extension by truncating at end until the last
  character is `.`, then removes the dot; the `while` loop shape reproduces the
  reference's repeated `strlen` code.
- `LoadMap` appends `.dlt`, opens via `CreateFileA`, checks texture index
  `s01`, allocates pixels `s03`, reads the 0x14-byte header into
  `g_state_fbe0` then the pixel block, and installs it with `s04`/`s05`.
- `BuildUI` loads nation names from `worlds.idf` inside an `idf` scope and
  assigns `m_nationCount` after the `idf` destructor; map rectangle comes
  directly from screen width/height constants.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **2** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 2

Changed rows: `0x10009d6e` ___crtGetStringTypeA, `0x1000b2ce` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Array-offset cleanup H1 (2026-12-30)

- `TACTIC::RefreshShipMenus` (A03): replaced `shipName += 0x100` / countdown loops with
  `shipIndex` loops over `m_ourShipNames[shipIndex]` / `m_enemyShipNames[shipIndex]`.
- Build: TOOLS_TACTIC analysis rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `TOOLS_TACTIC.h`, `b_ui.cpp`, `c_idf.cpp`, `d_entity.cpp`, `e_draw.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-07: `TACTIC::Init`/`LoadMap` (`0x100021a0`/`0x10004a30`, `0x10004b46`) zero/read 20 bytes into five contiguous globals; introduced `TACTIC_MAP_FILE_HEADER` and replaced `20`/`0x14` with `sizeof(TACTIC_MAP_FILE_HEADER)` (same layout/size, zero metric change).


## P5 named constants

- Touched files: `e_draw.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (TOOLS_TACTIC)

- Tree state: HEAD `050e9e95` on `main`; unstaged changes in `sd1_source/TOOLS_TACTIC/TOOLS_TACTIC.h`, `b_ui.cpp`, `d_entity.cpp`, `e_draw.cpp`, `docs/style-rules-audit.md`, `notes/tools_tactic.md`; no index changes.
- Scanner: `python tools\recon\style_rules_scan.py --module TOOLS_TACTIC --include-exempt --json %TEMP%\opencode\TOOLS_TACTIC-style-after.json` (fresh before: `%TEMP%\opencode\style-audit-before-tools-tactic.json`; after full: `%TEMP%\opencode\style-audit-after-tools-tactic.json`).
- Summary: before candidate=43 (r6 42, r7 1), likely_exempt=77, approved_exception=0; after candidate=0, likely_exempt=77, approved_exception=0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---:|---|---|
| 1 raw pointer | 0 | 0 | none | - |
| 2 dummy/volatile | 0 | 0 | none | - |
| 3 cast chains | 0 | 0 | none | - |
| 4 asm/intrinsics | 0 | 0 | none | - |
| 5 goto | 0 | 0 | none | - |
| 6 names | 42 | 42 | fixed: 40 control-factory `w`/`h` -> `width`/`height`; `TACTIC::Realize` `a`/`b` -> `DeltaTime`/`viewportCode` | `TOOLS_TACTIC.h:81,203-214`, `b_ui.cpp:15,43,74,102,133,161-162,192,220,248-249,278`, `e_draw.cpp:175`, `COMMON_H/entity.h:33`; 0 row diffs |
| 7 byte-walking | 1 | 1 | fixed: `sector += 3` -> `sector += TACTIC_SECTOR_TRIANGLE_FACE_COUNT` | `TOOLS_TACTIC.h:24`, `e_draw.cpp:237,241`, `d_entity.cpp:41,45,47-72`, `ref/rea/ida/TOOLS_TACTIC/asm/100037A0.asm`; 0 row diffs |
| 8 magic/capacity | 0 | 0 | none | - |

- Retained exceptions (with justification and AGENTS/notes/ref link): none; all 43 candidates fixed and no blanket suppression was added. Existing `likely_exempt` rows (`conventional_coordinate_name` x/y, `unk_*`/layout placeholders, local scratch arrays, cleanup goto/labels) are unchanged and covered by `docs/style-rules-audit.md` section 4.
- New constants: `TACTIC_SECTOR_TRIANGLE_FACE_COUNT 3` (`TOOLS_TACTIC.h:24`, decimal UPPER_SNAKE).
- Renames: `TACTIC::Realize(dword DeltaTime, long viewportCode)` (`TOOLS_TACTIC.h:81`, `e_draw.cpp:175`); ten `Create*Control` factory parameters `w`/`h` -> `width`/`height` (declarations `TOOLS_TACTIC.h:203-214`, definitions `b_ui.cpp:15,43,74,102,133,161-162,192,220,248-249,278`).
- Original-engine bug references (docs/original-engine-bugs.md): existing #223/#224 and review entries #453-#456 preserved; no new original-engine bug identified by this style-only batch.
- GOG patches (docs/gog-binary-patches.md): none.
- Cross-module checks (COMMON_H/extern vs definition/shared constants): `TOOLS_TACTIC.h` and `TOOLS_TACTIC_strings.h` are not included by any external module; no `COMMON_H` or shared-header changes.
- Mandatory checks after edits:
  - build.ps1 (pwsh 7): accepted + analysis OK; `.text 0xb0f0` bytes on both sides.
  - build_debug_vc6.py --skip-build: parity OK.
  - reccmp --nolib: Implemented 41/41 (100.00%), Accuracy 99.537183%, Progress 99.537183%; all 44 rows equal baseline (41 functions + 3 vtables; `TACTIC::DrawShips` 90.66%, `TACTIC::Realize` 90.36% tie-break residues unchanged); overall 4632/4632, 99.361729%.
  - datacmp: 37 variables / 0 issues; verexp: empty; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL: C/C++ CRLF, docs/notes LF.
  - update_html.py --include-exact TOOLS_TACTIC + index; all 210 canonical JSON reports match `baseline-style-audit` semantically (0 row/matching/diff differences ignoring timestamp/source; only the changed `TACTIC::Realize` residue source snippet updated, other 208 canonical JSON untouched).
- Open questions/residues: none new; existing `TACTIC::DrawShips` 90.66% and `TACTIC::Realize` 90.36% tie-break residues unchanged.

## Original bug fixes (2027-01-02)

- #223: `LoadMap` closes the file and releases texture slots on every failure path, checks header/pixel read byte counts, reads texture dimensions/`mipCount` from `GetTextureInfo`, and validates `g_mapPixelDataSize` against the overflow-safe full mip-chain capacity (`mipCount > 0`); 256x256/6 = 174720-byte stock maps pass and 174721 is rejected; covered by `tactic_load_map_cleanup_and_bounds`; `TOOLS_TACTIC` built clean.
- #224: LoadTactic bounds fileName/path formatting, zeroes m_save and rejects short reads, and scans the extension with a lower bound so empty/extensionless names cannot underrun or hang.
- #453: IDF Open closes previous/partial handles on all failure paths, normalizes `INVALID_HANDLE_VALUE`, bounds filename copy, frees partial allocations, Close skips invalid handles, LoadRecord rejects negative indices and updates `m_currentRecord` on cache hits, FindField validates load; `LoadIndex` checks `LoadRecord(record)` result and `m_fieldCount != 0` and frees partial arrays on failure; covered by `tactic_idf_failure_and_cache` (including truncated/empty-record cases).
- #454: Bound ship-name copies in BuildSaveBlock to 64-byte save slots, bound tactic name/path buffers in SaveTactic, and abort overlong profile paths instead of overflowing.
- #455: Cap `LoadIslands` at `TACTIC_FORT_COUNT` and `LoadNationsInto` at `TACTIC_NATION_CAPACITY`, bound string copies and guard null class/nation fields; reference field mapping is preserved (`className <- FindField("name")`, `name <- FindField("class")`), not swapped; `tactic_load_islands_and_nations_caps` asserts `className == "island0"`, `name == "class0"`.
- #456: Range-check weather/fort/nation/ship-menu payload indices in ProcessMessage and fort index in BuildSaveBlock; bounded menu string copies.
- `islands.idf` columns are named "in reverse": column `name` holds the technical map name/class (for example `avilia`, `Caimano`, `Kerrat`, matching `RESOURCE\DGLMAPS\*.dlt`), while column `class` holds the display name (`Grand Avilia`, `El Caimano`, `Tel-Kerrat`). Reference and reconstruction map `name` -> `className` (used by `LoadMap` and stored as `islandClass`) and `class` -> `name` (text shown in `m_fortSpin`); the field names in `TACTIC_FORT` are semantically correct and there is no swap (checked against installed `C:\Program Files (x86)\1C\Sea Dogs\RESOURCE\WORLDS\islands.idf` and `ref/rea/ida/TOOLS_TACTIC/asm/10003B50.asm`).
