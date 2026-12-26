# SEA - reconstruction record

Status: **IN PROGRESS** (2026-12-26). First pass complete: **24/24**
catalogued module bodies implemented and matched
(`Implemented == function_count`); `datacmp` **15 variables / 0 issues**;
`verexp` empty; all **3 vtables 100%**; PE structural audit clean in the
module code range. Twenty-two function rows are raw 1.0; two rows are open
source-form/scheduling/register-allocation residues, and one of those
(`SEA::BuildWaveTables`) is effective 100%. No raw
pointer arithmetic, dummy variables, volatility, cast
chains or `COMMON_H` edits were added; the only inline assembly is the
user-approved 2026-12-26 `rdtsc` timing read in `SEA::Realize`. `SEA::Realize`
uses the reference `float probe; float traceOut[6]` trace outputs (as in the
other trace callers) instead of the earlier separate trace-hit model.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.04%**, Progress **98.04%**, Implemented **100.00% (24 / 24)** (raw sum 23.385742) |
| exact rows | **22 / 24** function rows at raw 1.0 + **3 / 3** vtables at 100% (25 / 27 JSON rows; `SEA::BuildWaveTables` raw `0.85616` displays as `100.00%*`); 2 raw open rows listed below |
| `reccmp-datacmp --all --verbose` | **15 variables, 0 issues** (all MATCH) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `SEA_BASE` `0x1000a0a0`, `Entity` `0x1000a0cc`, `SEA` `0x1000a0f0` |
| `.text` | ref **`0x8702`**, accepted/analysis **`0x86b2`** (-`0x50`); analysis parity `.text 0x86b2 bytes on both sides` |
| `.rdata` | ref **`0xa4c`**, accepted **`0xa4c`**, analysis **`0xa5c`** (+`0x10` debug-directory shift) |
| `.data` | ref **`0x2160`**, accepted/analysis **`0x2120`** (BSS/CRT closure shift; data matches by name via `datacmp`) |
| `.reloc` | ref **`0x8e0`**, ours **`0x89e`** |
| toolchain | VS6 SP3 (`0x0b/8447` module objects x3) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`COMPILER-MATCH`** (all 7 entries identical, 0 ref-only/ours-only) |
| target row | `tools/recon/targets.json`: DLL `sea.dll`, `libs` `[]`, `/Ow`; three translating units keep the reference 3 Rich module objects |
| analysis parity | `.text 0x86b2 bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target sea`) |
| structure audit | module code range `0x10001000..0x100033c0` = first module `FUNCTION` to first `LIBRARY`: **0** spans. All 47 audit spans are above the module range (first at `0x10003629`; `padding=2578B/29s`, `data=62B/2s`, `code=2024B/4s`, `unclassified=720B/12s`); `structure_only_strong` empty, only weak outside-IDA start `0x10008f98` (0 strong). `blindspots`: 36 annotated at start, 0 interior only, 202 blind procedures (CRT/library), `gap-unexplained: 2 (0 with non-padding bytes)`, Ghidra 144 procedures / 142 same-start / 96 IDA-only / 0 Ghidra-only |
| catalogue | `ref_inventory --check-catalogue`: **24 module bodies, all marked, no missing body**; annotation has **24 FUNCTION**, **12 LIBRARY**, **15 GLOBAL**, **3 VTABLE** markers; `annotations_lint.py` clean (exit 0) |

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

- `Entity` (9 slots) / `SEA_BASE : Entity` (11 slots: adds `SetValue`,
  `Set6`) / `SEA : SEA_BASE` (15 slots: adds `WaveHeight`, `SetSaved`, `f9`,
  `GetSaved`).
- `SEA_BASE` is 0x158 bytes; `SEA` is 0x38300 bytes (block array at
  +0x180, 4096 `SEA_BLOCK` of 0x10; vertex array at +0x10180, 4096
  `SEA_VERTEX` of 0x28; service/api state and wave state after +0x38180).
- `SEA_MATRIX::Build` takes 7 float args and returns `void` (PDB
  `?Build@SEA_MATRIX@@QAEXMMMMMMM@Z`); the shared `COORDINATOR_API::GetInt`
  returns `dword` and the reference uses signed shifts/`fild dword` on it.

| ref address | body | catalogue symbol | row |
|---|---|---:|---:|
| 0x10001000 | `SEA_BASE` ctor (zero `unk_84`/`unk_104`/`m_value`, init vectors) | `??0SEA_BASE@@QAE@XZ` | 100 |
| 0x10001050 | folded Entity `ret 4` stub | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x10001060 | folded Entity `mov eax,1; ret 4` stub | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001070 | folded Entity `ret 4` stub | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001080 | folded Entity `ret 0Ch` stub | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001090 | Entity/base scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100010b0 | base `Init`: `m_0C=0x10; return 1` | `?Init@SEA_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | folded base `ProcessMessage`/`Realize` stub | `?ProcessMessage@SEA_BASE@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x100010d0 | base `Set6`: six floats into `m_value` | `?Set6@SEA_BASE@@UAEKMMMMMM@Z` | 100 |
| 0x10001120 | base `SetValue`: indexed `m_value` store, return 1 | `?SetValue@SEA_BASE@@UAEKKM@Z` | 100 |
| 0x10001140 | base `f4`: return 1 | `?f4@SEA_BASE@@UAEKKK@Z` | 100 |
| 0x10001150 | export `CreateEntity`: `new SEA`, table scale | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001190 | `SEA::f9`: set saved/message fields | `?f9@SEA@@UAEXKKKKK@Z` | 100 |
| 0x100011a0 | `SEA::Init`: services, state/vector init, tables, coordinator sync | `?Init@SEA@@UAEKPAX@Z` | 100 |
| 0x10001530 | `SEA::GetSaved` | `?GetSaved@SEA@@UAEKXZ` | 100 |
| 0x10001540 | `SEA` scalar deleting destructor | `??_GSEA@@UAEPAXI@Z` | 100 |
| 0x100015c0 | `SEA::Realize`: trace/camera/wave mesh generation, colors, service writes | `?Realize@SEA@@UAEJKJ@Z` | 52.96 |
| 0x10002830 | `SEA::Execute`: coordinator state/config/island/direction sync | `?Execute@SEA@@UAEKK@Z` | 100 |
| 0x10002c50 | `SEA::BuildWaveTables`: sum tables, normalise coefficients | `?BuildWaveTables@SEA@@QAEXXZ` | 85.62* |
| 0x10002e70 | `SEA::GenerateCosTable`: 1024-entry cosine table | `?GenerateCosTable@SEA@@QAEXXZ` | 100 |
| 0x10002f60 | `SEA::WaveHeight`: phase-interpolated wave height | `?WaveHeight@SEA@@UAEMMM@Z` | 100 |
| 0x10003040 | `SEA::ProcessMessage`: type 14 / type 159 message payloads | `?ProcessMessage@SEA@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x100032d0 | `SEA::SetSaved` | `?SetSaved@SEA@@UAEKK@Z` | 100 |
| 0x100032f0 | `SEA_MATRIX::Build`: translation/rotation matrix | `?Build@SEA_MATRIX@@QAEXMMMMMMM@Z` | 100 |

## Source and data layout

Three translation units match the reference Rich `0x0b/8447` x3 module
objects: `SEA.cpp` (all module code, globals and `CreateEntity`),
`SEA_TU2.cpp` and `SEA_TU3.cpp` (empty TUs preserving the object count).
`SEA.h` is the local object/interface header; no `COMMON_H` header was
changed.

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
`SEA::f4` uses local `float probe; float out[6];` trace outputs passed as
`&probe` three times, matching the reference `SERVICE::v32` caller shape
(the same form used by `L_FLARE`/`EXP_PIECE`). The shoreline trace result
drives `m_pMap`; the remaining outputs are kept as the reference's six-float
surface block. The target row carries `/Ow` (with the default `/O2`), which
also improved `SEA::Init`, `SEA::Realize` and `SEA::f4` while keeping the
Rich `COMPILER-MATCH` fingerprint.

## Open rows and residues

Both raw-open rows are complete functionally: every reference call,
branch handler and store has a recompiled counterpart; only source-form
scheduling, register choice, stack-slot layout or one global-layout symbol
name differ. `SEA::BuildWaveTables` is effective 100% (`100.00%*`).

1. **`SEA::Realize` 52.96** - largest residue. The trace/camera/radial/vertex
   paths follow the reference source forms: `float probe; float traceOut[6];`,
   `CVECTOR` operator-= camera shift, signed height-loop counters,
   `CVECTOR tx/tz` constant assignment before the fused normal loop,
   `sqrt(normal.x^2 + normal.y^2 + normal.z^2)` order, single-expression
   bilinear terrain interpolation, duplicate `invSqrtZ`, `++first` radial
   setup, two-pointer block generation, and the reworked post-loop y/color
   smoothing with integer mask sums. The build-ring radial pass now indexes
   `m_pSteps`/`m_pCounts` directly with a `float` accumulator compared against
   float zero, the scroll sum is evaluated as two ordered terms, and the phase
   wrap reads/writes keep the reference array-then-local order. User-approved
   2026-12-26 inline asm restores the reference timing read after
   `brightScale`: `dword timingStamp; __asm { rdtsc; mov timingStamp, eax }`.
   VC6 colours `timingStamp` into the dead `viewIndex` parameter slot and emits
   the reference `rdtsc` / `mov [ebp+arg_4], eax` pair (both instructions now
   match at 0x10001c36/0x10001c38). Remaining differences are stack-slot
   colouring and FPU/register scheduling across the large mesh loop (frame
   0x17c vs 0x174; normalX/Y not spilled; phase-wrap `val` kept in x87;
   diffuse/specular packing register roles). Every call, branch and field
   access is present and matched.

2. **`SEA::BuildWaveTables` 85.62* (effective 100.00%)** - the coefficient sum
   uses the stored cursor value (`g_heightSum += *coefCursor`) and the row
   pointer advances before the cursor reset, reproducing the reference
   `fst [reg]` / `fadd [g_heightSum]` sequence and epilogue store order. All
   calls, branches, stores and stack slots match; the only raw difference is a
   VC6 register-allocation swap (`ebx`/`edi`) between the phase/coefficient
   walk pointers and the inner phase/angle cursors in two loops. Compiler-source
   check (`c2/regalloc/build_live_ranges.c`,
   `insert_live_range_by_priority.c`, `choose_register_for_live_range.c`,
   `score_live_ranges.c`): the colour queue keys on each web's `tie` (tuple
   ordinal from the reverse tuple walk) and the class register order, and the
   swap is a priority tie between the outer pointer's latch-block web and the
   inner loop cursor. Source-shape probes (declaration order/scope/names,
   aliases, pointer-reset assignment forms, statement-order permutations,
   `do`/`while`/`for` spellings, redundant casts, and function-scoped `/Ow`
   pragmas) either compile to the same register choice or change the
   instruction stream; no clean form moves only the `ebx`/`edi` roles. Functional
   identity is complete; this is an effective-100% register-colouring
   tie-break residue.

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
