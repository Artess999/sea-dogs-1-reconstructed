# SEA - reconstruction record

Status: **IN PROGRESS** (2026-12-27). First pass complete: **24/24**
catalogued module bodies implemented and matched
(`Implemented == function_count`); `datacmp` **12 variables / 0 issues**;
`verexp` empty; all **3 vtables 100%**; PE structural audit clean in the
module code range. Twenty-three function rows are raw 1.0; one row
(`SEA::Realize`) is an open source-form/scheduling/register-allocation
residue. No raw
pointer arithmetic, dummy variables, volatility or cast
chains were added; the only inline assembly is the
user-approved 2026-12-26 `rdtsc` timing read in `SEA::Realize`. `SEA::Realize`
uses the reference `float probe; float traceOut[6]` trace outputs (as in the
other trace callers) instead of the earlier separate trace-hit model.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.06%** (98.063380%), Progress **98.06%**, Implemented **100.00% (24 / 24)** (raw sum 23.535211) |
| exact rows | **23 / 24** function rows at raw 1.0 + **3 / 3** vtables at 100% (26 / 27 JSON rows); 1 raw open row listed below |
| `reccmp-datacmp --all --verbose` | **12 variables, 0 issues** (all MATCH) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `GAME_ENTITY` `0x1000a0a0`, `Entity` `0x1000a0cc`, `SEA` `0x1000a0f0` |
| `.text` | ref **`0x8702`**, accepted/analysis **`0x86c2`** (-`0x40`); analysis parity `.text 0x86c2 bytes on both sides` |
| `.rdata` | ref **`0xa4c`**, accepted **`0xa4c`**, analysis **`0xa5c`** (+`0x10` debug-directory shift) |
| `.data` | ref **`0x2160`**, accepted/analysis **`0x2120`** (BSS/CRT closure shift; data matches by name via `datacmp`) |
| `.reloc` | ref **`0x8e0`**, ours **`0x89e`** |
| toolchain | VS6 SP3 (`0x0b/8447` module objects x3) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`COMPILER-MATCH`** (all 7 entries identical, 0 ref-only/ours-only) |
| target row | `tools/recon/targets.json`: DLL `sea.dll`, `libs` `[]`, `/Ow`; three translating units keep the reference 3 Rich module objects |
| analysis parity | `.text 0x86c2 bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target sea`) |
| structure audit | module code range `0x10001000..0x100033c0` = first module `FUNCTION` to first `LIBRARY`: **0** spans. All 47 audit spans are above the module range (first at `0x10003629`; `padding=2578B/29s`, `data=62B/2s`, `code=2024B/4s`, `unclassified=720B/12s`); `structure_only_strong` empty, only weak outside-IDA start `0x10008f98` (0 strong). `blindspots`: 36 annotated at start, 0 interior only, 202 blind procedures (CRT/library), `gap-unexplained: 2 (0 with non-padding bytes)`, Ghidra 144 procedures / 142 same-start / 96 IDA-only / 0 Ghidra-only |
| catalogue | `ref_inventory --check-catalogue`: **24 module bodies, all marked, no missing body**; annotation has **24 FUNCTION**, **12 LIBRARY**, **12 GLOBAL**, **3 STRING**, **3 VTABLE** markers; `annotations_lint.py` clean (exit 0) |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target sea`: **240** bodies, **24
module**, **216 library**, **0 unknown**; export `0x10001150` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`.

All 24 inventory module bodies are catalogued `FUNCTION` with our PDB symbol
names. The 12 `LIBRARY` markers cover the first library body and the CRT
helpers pulled in (`??3`, `??2`, `_floor`, `_ceil`, `__ftol`, `_rand`,
`__CIpow`, `_pow`, `__CRT_INIT@12`, `__DllMainCRTStartup@12` at ref
`0x100038e5` / inventory `DllEntryPoint`, `_DllMain@12`, `_memset`).

The class hierarchy matches the reference vtables and slots:

- `Entity` (9 slots) / `GAME_ENTITY : Entity` (11 slots: adds `SetValue`,
  `SetAllValues`) / `SEA : GAME_ENTITY` (15 slots: adds `WaveHeight`,
  `SetSaved`, `f9`, `GetSaved`).
- `GAME_ENTITY` is 0x158 bytes; `SEA` is 0x382FC bytes (block array at
  +0x180, 4096 `SEA_BLOCK` of 0x10; vertex array at +0x10180, 4096
  `SEA_VERTEX` of 0x28; service/api state and wave state after +0x38180).
- `SEA_MATRIX::Build` takes 7 float args and returns `void` (PDB
  `?Build@SEA_MATRIX@@QAEXMMMMMMM@Z`); the shared `COORDINATOR::GetInt`
  returns `dword` and the reference uses signed shifts/`fild dword` on it.

| ref address | body | catalogue symbol | row |
|---|---|---:|---:|
| 0x10001000 | `GAME_ENTITY` ctor (zero `unk_84`/`unk_104`/`m_value`, init vectors) | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | folded Entity stub (report `Entity::Realize`) | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001060 | folded Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001070 | folded Entity stub (report `Entity::ProcessMessage(unsigned char *)`) | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x10001080 | folded Entity stub (report `Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001090 | `GAME_ENTITY`/Entity scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100010b0 | `GAME_ENTITY::Init`: `m_0C=0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | folded `GAME_ENTITY::ProcessMessage` stub | `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z` | 100 |
| 0x100010d0 | `GAME_ENTITY::SetAllValues`: six floats into `m_value` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001120 | `GAME_ENTITY::SetValue`: indexed `m_value` store, return 1 | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001140 | `GAME_ENTITY::Realize`: return 1 | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | export `CreateEntity`: `new SEA`, table scale | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001190 | `SEA::f9`: set saved/message fields | `?f9@SEA@@UAEXKKKKK@Z` | 100 |
| 0x100011a0 | `SEA::Init`: services, state/vector init, tables, coordinator sync | `?Init@SEA@@UAEHPAX@Z` | 100 |
| 0x10001530 | `SEA::GetSaved` | `?GetSaved@SEA@@UAEKXZ` | 100 |
| 0x10001540 | `SEA` scalar deleting destructor | `??_GSEA@@UAEPAXI@Z` | 100 |
| 0x100015c0 | `SEA::Realize`: trace/camera/wave mesh generation, colors, service writes | `?Realize@SEA@@UAEJKJ@Z` | 53.52 |
| 0x10002830 | `SEA::Execute`: coordinator state/config/island/direction sync | `?Execute@SEA@@UAEJK@Z` | 100 |
| 0x10002c50 | `SEA::BuildWaveTables`: sum tables, normalise coefficients | `?BuildWaveTables@SEA@@QAEXXZ` | 100 |
| 0x10002e70 | `SEA::GenerateCosTable`: 1024-entry cosine table | `?GenerateCosTable@SEA@@QAEXXZ` | 100 |
| 0x10002f60 | `SEA::WaveHeight`: phase-interpolated wave height | `?WaveHeight@SEA@@UAEMMM@Z` | 100 |
| 0x10003040 | `SEA::ProcessMessage`: type 14 / type 159 message payloads | `?ProcessMessage@SEA@@UAEJPAE@Z` | 100 |
| 0x100032d0 | `SEA::SetSaved` | `?SetSaved@SEA@@UAEKK@Z` | 100 |
| 0x100032f0 | `SEA_MATRIX::Build`: translation/rotation matrix | `?Build@SEA_MATRIX@@QAEXMMMMMMM@Z` | 100 |

## Source and data layout

Three translation units match the reference Rich `0x0b/8447` x3 module
objects: `SEA.cpp` (all module code, globals and `CreateEntity`),
`SEA_TU2.cpp` and `SEA_TU3.cpp` (empty TUs preserving the object count).
The canonical `SEA : public GAME_ENTITY` declaration and its by-value
`SEA_BLOCK`/`SEA_VERTEX` records live in `COMMON_H/sea_entity.h`; `SEA.h`
includes it and keeps the module-local `SEA_MESSAGE_VALUE` and `SEA_MATRIX`
types; the island entity is viewed as the canonical `GAME_ENTITY`
(`m_matrix.m30`/`m_matrix.m32`, `m_boundsB.x`/`m_boundsB.z`); the `v75` camera
descriptor is the canonical `ENGINE_CAMERA_RECORD` (`m_fov`, `m_vecA`,
`m_vecB`). `SEA::Realize` reads the
two camera vectors through their layout-compatible `CVECTOR` view to keep the
reference schedule. Consumer modules include `sea_entity.h` and use `SEA *`;
WaterTrail reads the mesh descriptor from `GAME_ENTITY::m_handle` at +0x10.

Globals are annotated and laid out in the reference order:

- strings: `g_coordinatorInit` `0x1000b030`, `g_coordinator` `0x1000b03c`,
  `g_island` `0x1000b048` (bytes match ref `.data`);
- wave state: `g_waveCoef[14]` `0x1000bb14`, `g_ampSq[4]` `0x1000bb50`,
  `g_amp[4]` `0x1000bb60`, `g_waveTime` `0x1000bb70`, `g_cosTable[1023]`
  `0x1000bb74`, `g_sinWave[4]` `0x1000cb70`, `g_heightAbs` `0x1000cb84`,
  `g_heightSum` `0x1000cb8c`, `g_heightInv` `0x1000cba0`,
  `g_phaseData[14]` `0x1000cba8`, `g_cosWave[4]` `0x1000cbe0`,
  `g_tableScale` `0x1000cbf4`. Explicit zero initializers keep the wave
  state in declaration order, so `g_sinWave` follows `g_cosTable[1023]`
  and the loop bound `g_cosTable + 1024` lands on `g_sinWave[1]` in both
  images (`GenerateCosTable` 100%).

`SEA::ProcessMessage` keeps the type 14 config path in the `head.type != 0x0E`
else branch and advances the payload cursor before reading the three type 159
payload words back through the previous offsets. That form reproduces the
reference two-epilogue layout, immediate field store and `add ebx, 4` cursor
bump; the whole function matches.

`SEA::BuildWaveTables` matches raw 100: the phase fill uses a `phaseBase`
row pointer with indexed `phaseIndex` writes, and the coefficient loop keeps
`coefBase`/`dirIndex` with a `const float &spectrumScale` alias so VC6 colours
the phase/coefficient pointers to `ebx` and the inner cursors to `edi` and
emits the reference `m_spectrumScale^4` schedule.

`SEA::CalcWaveHeight` hoists the two loop-invariant direction dot products
(`dir2`, `dir3`) before the loop in that order; VC6 then emits the reference
pre-loop FPU stack layout (sum, dir2, dir3). Inlining `g_waveTime * g_amp[...]`
into both table-index expressions (rather than caching `amplitude` in a local)
lets VC6's CSE keep the single reference amplitude load and create the
phase/coefficient induction variable before the amplitude one, reproducing the
reference `xor edi, edi` / `xor esi, esi` preheader order. `SEA::WaveHeight`
matches 100% raw.

`SEA::Init` initialises `unk_11C` components and `unk_134` with the
reference immediate `0x47c34f80` (`99999.0f`), and `m_gridStep` with
`0x3f2aaaaa`, `m_density` with `0x3fc00001`; the init loops now use the
reference pointer-offset/countdown shape. Assigning `m_flags`,
`m_meshBlockCount` and `unk_134` before `unk_11C` and the island handles
reproduces the reference VC6 scheduler placement of the `unk_11C.z` store
after `unk_134`. `CVECTOR` models the engine
three-float vector used by view/color/direction/offset fields.
`SEA::Realize` uses local `float probe; float out[6];` trace outputs passed as
`&probe` three times, matching the reference `SERVICE::v32` caller shape
(the same form used by `L_FLARE`/`EXP_PIECE`). The shoreline trace result
drives `m_pMap`; the remaining outputs are kept as the reference's six-float
surface block. The target row carries `/Ow` (with the default `/O2`), which
also improved `SEA::Init` and `SEA::Realize` while keeping the
Rich `COMPILER-MATCH` fingerprint.

`SEA::Realize` is wrapped by `#pragma optimize("y", off)` / `#pragma optimize("y",
on)` at `sd1_source/sea/SEA.cpp:532`/`:964` (B09-N2). The reference
`100015C0.asm` has an EBP frame (`push ebp; mov ebp,esp; sub esp,17Ch`), and the
user-approved `rdtsc` asm also forces an EBP frame. The pragma is present in the
current source and documented in `docs/style-rules-audit.md` §8.25 (B09-N2).

## Open rows and residues

The remaining raw-open row is complete functionally: every reference call,
branch handler and store has a recompiled counterpart; only source-form
scheduling, register choice or stack-slot layout differs.

1. **`SEA::Realize` 53.52** - largest residue. The trace/camera/radial/vertex
   paths follow the reference source forms: `float probe; float traceOut[6];`,
   `CVECTOR` operator-= camera shift, signed height-loop counters,
   `CVECTOR tx/tz` constant assignment before the fused normal loop,
   `sqrt(normal.x^2 + normal.y^2 + normal.z^2)` order, single-expression
   bilinear terrain interpolation, duplicate `invSqrtZ`, `++first` radial
   setup, two-pointer block generation, and the post-loop y/color smoothing
   with integer mask sums. The build-ring radial pass indexes
   `m_pSteps`/`m_pCounts` directly with a `float` accumulator compared against
   float zero, the scroll sum is evaluated as two ordered terms, the phase wrap
   stores `phaseValue` back to the array before computing `doubleStep`, and the
   wave height/normal passes inline `g_waveTime * g_amp[...]` instead of a
   local `amplitude`; the smoothing pass indexes `m_vertices[...]` directly and
   the terrain fallback indexes `m_pMap[...]` directly. User-approved
   2026-12-26 inline asm restores the reference timing read after
   `brightScale`: `dword timingStamp; __asm { rdtsc; mov timingStamp, eax }`.
   VC6 colours `timingStamp` into the dead `viewIndex` parameter slot and emits
   the reference `rdtsc` / `mov [ebp+arg_4], eax` pair (both instructions match
   at 0x10001c36/0x10001c38). Remaining differences are stack-slot colouring
   and FPU/register scheduling across the large mesh loop (frame 0x17c vs
   0x174; `probe` shares the parameter slot instead of `var_C`, shifting the
   trace/vector slot merge; phase-wrap `phaseValue` kept in x87 rather than
   spilled/reloaded; radial `m_pSteps` pointer induction occupying `edi` while
   `radialTotal` spills; normalX/Y not spilled; diffuse/specular packing
   register roles). Every call, branch and field access is present and
   matched.

## Audit notes

- PE structural audit (`structure_audit --module sea`, JSON): module code range
  `0x10001000..0x100033c0` has **no** spans; every audit span starts at or above
  `0x10003629` (CRT/library). `structure_only_strong` empty; only weak
  structure-only start `0x10008f98`.
- `blindspots --module sea`: 202 blind procedures are all in the CRT/library
  region; `gap-unexplained: 2 (0 with non-padding bytes)`; no Ghidra-only
  procedures.
- No `__FILE__`/`__LINE__` literals; log/string bytes match the reference.
- Reports were regenerated (`reports/reccmp/sea.json`, `sea.html`,
  `sea_full.html`, `index.html`) after the final build.

- All sea vectors use the original common `CVECTOR` (`COMMON_H/cvector.h`);
  the local `SEA_VEC3` clone was removed. `SEA::Realize` keeps its source shape
  plus the user-approved 2026-12-26 `rdtsc` timing asm; its remaining
  stack-slot and x87 scheduling residue is described in open row 1 above.

## Array-offset cleanup H4 (2026-12-30)

- `SEA::GenerateCosTable` (A23): pointer-cursor do/while replaced by
  `for (int tableIndex = 0; tableIndex < 1024; ++tableIndex)` writing
  `g_cosTable[tableIndex]`; raw matching remains 100% (1.0). The original engine writes
  the 1024th slot (`g_cosTable[1023]`, one past the declared `[1023]` array) into
  `g_sinWave[0]` at `0x1000cb70`; layout and behavior are preserved and recorded as bug
  #54 in `docs/original-engine-bugs.md`.
- `SEA::BuildWaveTables` (A24): clean loop-1 rewrite stays; Batch P3 cleaned loops 2
  and 3 while keeping 1.0: loop 2 is `for (rowIndex ...)` with `rowIndex != 1` and
  direct `g_phaseData[rowIndex * 4 + phaseIndex - 1]` indexing (no `phaseBase` pointer);
  loop 3 uses `float (*coefRow)[4]` over `&g_waveCoef[4]` (`++coefRow`),
  `m_angles[dirIndex + 1]` instead of `angleCursor`, and direct `m_spectrumScale`
  instead of the `spectrumScale` reference alias. Reverted candidates: the full
  explicit-index rewrite dropped 1.0 -> 0.871622; removing `phaseBase` before the
  loop-3 cleanup changed the x87 spectrum schedule to 0.972602; converting `ampCursor`
  to an integer index (`g_amp[ampCursor]`) dropped 1.0 -> 0.958905. Remaining loop-3
  cursor is the clean element pointer `float *ampCursor = &g_amp[1]` with `++ampCursor`.
  Function bytes/relocs and 1.0 match baseline; `sea` reccmp --nolib all rows unchanged
  vs baseline-batchH6.

## Style-rule audit (sea)

- Tree state: branch `main`, HEAD `d16d90a1`; unstaged batch S-1 edits (SM-01).
- Scanner: `python tools\recon\style_rules_scan.py --module sea --include-exempt --json %TEMP%\opencode\style-audit-after-s1.json`
- Summary: before candidate=12 (r6 10, r8 2) -> after candidate=2 (r6 2); fixed 10, retained documented exceptions 2; likely_exempt/approved unchanged. Final global scan `%TEMP%\opencode\style-audit-after-s1.json`: candidate 549 = baseline 638 - 89 fixed; sea candidate 2.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 0 | 0 | - | - |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 0 | 0 | - | - |
| 4 asm/intrinsics | 0 | 0 | - | - |
| 5 goto | 0 | 0 | - | - |
| 6 names | 10 | 10 | fixed 8, exceptions 2 (`SEA.h:28` matrix `m`, `SEA.cpp:403` `f9`) | `SEA.cpp:804-835` wave locals -> `dirWaveZ2/Z3/X2/X3`, `phaseIndexZ2/Z3/X2/X3` (same name-hash buckets); `SEA.cpp:403` `f9` virtual slot (§8.1/§8.25); `SEA.h:28` matrix `m` (§8.25); `ref/rea/ida/sea/asm/100015C0.asm` |
| 7 byte-walking | 0 | 0 | - | - |
| 8 magic/capacity | 2 | 2 | fixed 2 | `SEA.h:18-19` `SEA_MATRIX_ELEMENT_COUNT 16`, `SEA_COS_TABLE_CAPACITY 1023`; `SEA.cpp:12` `g_cosTable[SEA_COS_TABLE_CAPACITY]`; original bug #54 (`docs/original-engine-bugs.md`, `10002E70.asm`) preserved |

- Retained exceptions (documented in `docs/style-rules-audit.md` §8.25):
  - `SEA.cpp:403` `SEA::f9` virtual-slot PDB/catalogue identity `?f9@SEA@@UAEXKKKKK@Z` (§8.1/§8.25).
  - `SEA.h:28` conventional 4x4 matrix field `m[SEA_MATRIX_ELEMENT_COUNT]` (§8.1/§8.7/§8.21/§8.25).
- Original-engine bug references: `docs/original-engine-bugs.md` #54 (`SEA::GenerateCosTable` 1024-iteration write past 1023-entry `g_cosTable`, declaration/loop preserved).
- GOG patches: none; no new original-engine bug identified.
- Cross-module checks: `SEA.h` included only by `sea/SEA.cpp`; `COMMON_H/sea_entity.h` unchanged; only sea rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x86c2` bytes on both sides.
  - reccmp --nolib: 24/24 implemented, Accuracy/Progress 98.06% (before/after equal; `SEA::Realize` 53.52% residue unchanged); canonical JSON matches baseline semantically.
  - datacmp: 12 variables / 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing `SEA::Realize` 53.52% source-form residue; no new questions.

## R-016 develop cleanup (2027-01-02)

- Dead `rdtsc` `timingStamp` read in `SEA::Realize` removed. `sea` rebuilt clean.

## Original bug fixes in touched functions (2027-01-02)

- #434: `SEA::Realize` returns 0 when `GetCamera(viewportId)` is NULL at both lookups; covered by `test/behavior/test_sea_realize.cpp`. `sea` rebuilt clean.
- #54: `SEA::GenerateCosTable` now fills the 1024-entry `g_cosTable` (`SEA_COS_TABLE_CAPACITY`) and all lookups use `SEA_COS_TABLE_INDEX_MASK`, leaving `g_sinWave[0]` untouched; covered by `test/behavior/test_sea_cos_table.cpp`. `sea` rebuilt clean.

## Original bug fixes (2027-01-02)

- #230: `SEA::Execute` and `SEA::ProcessMessage` validate the island entity and allocate the new map before committing `m_islandHandle`/deleting the old map; `SEA::Realize` checks `m_pMap` before indexing it.
- #244: `GAME_VECTOR_COMPONENT_COUNT` (3) and `GAME_ENTITY_VALUE_COUNT` (6) constants added; all `GAME_ENTITY::SetValue` implementations reject out-of-range indices returning 0; `ENGINE_API_OBJECT::SetValue` bounds camera params.
- `Init` initializes sun/sky/direct fields and `Execute`/`Realize` guard zero sun length (#229).
