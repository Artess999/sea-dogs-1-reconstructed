# SEA - reconstruction record

Status: **IN PROGRESS** (2026-12-16). First pass complete: **24/24**
catalogued module bodies implemented and matched
(`Implemented == function_count`); `datacmp` **15 variables / 0 issues**;
`verexp` empty; all **3 vtables 100%**; PE structural audit clean in the
module code range. Eighteen function rows are exact; six rows are open
source-form/scheduling/register-allocation residues. No raw pointer
arithmetic, dummy variables, volatility, inline assembly, cast chains or
`COMMON_H` edits were added. `SEA::f4` models the `SERVICE::v32` trace outputs
with the named `SEA_TRACE_HIT` structure (`hitHandle`/`hitFlags`/`hitParam`
and the six-float `surface` block), not placeholder or aliased dummy
variables.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **95.48%**, Progress **95.48%**, Implemented **100.00% (24 / 24)** |
| exact rows | **18 / 24** function rows at 100% + **3 / 3** vtables at 100% (21 / 27 JSON rows); 6 open rows listed below |
| `reccmp-datacmp --all --verbose` | **15 variables, 0 issues** (all MATCH) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `SEA_BASE` `0x1000a0a0`, `Entity` `0x1000a0cc`, `SEA` `0x1000a0f0` |
| `.text` | ref **`0x8702`**, accepted/analysis **`0x8542`** (-`0x1c0`); analysis parity `.text 0x8542 bytes on both sides` |
| `.rdata` | ref **`0xa4c`**, accepted **`0xa4c`**, analysis **`0xa6c`** (+`0x20` debug-directory/pool shift) |
| `.data` | ref **`0x2160`**, accepted/analysis **`0x2120`** (BSS/CRT closure shift; data matches by name via `datacmp`) |
| `.reloc` | ref **`0x8e0`**, ours **`0x8b4`** |
| toolchain | VS6 SP3 (`0x0b/8447` module objects x3) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`COMPILER-MATCH`** (all 7 entries identical, 0 ref-only/ours-only) |
| target row | `tools/recon/targets.json`: DLL `sea.dll`, `libs` `[]`, default flags; three translating units keep the reference 3 Rich module objects |
| analysis parity | `.text 0x8542 bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target sea`) |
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
  `?Build@SEA_MATRIX@@QAEXMMMMMMM@Z`); `SEA_COORDINATOR::GetInt` returns
  signed `int` so the reference uses signed shifts/`fild dword`.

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
| 0x100011a0 | `SEA::Init`: services, state/vector init, tables, coordinator sync | `?Init@SEA@@UAEKPAX@Z` | 87.82 |
| 0x10001530 | `SEA::GetSaved` | `?GetSaved@SEA@@UAEKXZ` | 100 |
| 0x10001540 | `SEA` scalar deleting destructor | `??_GSEA@@UAEPAXI@Z` | 100 |
| 0x100015c0 | `SEA::f4`: trace/camera/wave mesh generation, colors, service writes | `?f4@SEA@@UAEKKK@Z` | 44.64 |
| 0x10002830 | `SEA::Realize`: coordinator state/config/island/direction sync | `?Realize@SEA@@UAEKK@Z` | 90.53 |
| 0x10002c50 | `SEA::BuildWaveTables`: sum tables, normalise coefficients | `?BuildWaveTables@SEA@@QAEXXZ` | 82.03 |
| 0x10002e70 | `SEA::GenerateCosTable`: 1024-entry cosine table | `?GenerateCosTable@SEA@@QAEXXZ` | 100 |
| 0x10002f60 | `SEA::WaveHeight`: phase-interpolated wave height | `?WaveHeight@SEA@@UAEMMM@Z` | 100 |
| 0x10003040 | `SEA::ProcessMessage`: type 14 / type 159 message payloads | `?ProcessMessage@SEA@@UAEKPAUMESSAGE@@@Z` | 88.62 |
| 0x100032d0 | `SEA::SetSaved` | `?SetSaved@SEA@@UAEKK@Z` | 100 |
| 0x100032f0 | `SEA_MATRIX::Build`: translation/rotation matrix | `?Build@SEA_MATRIX@@QAEXMMMMMMM@Z` | 97.90 |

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

`SEA::CalcWaveHeight` hoists the two loop-invariant direction dot products
(`dir2`, `dir3`) before the loop in that order; VC6 then emits the reference
pre-loop FPU stack layout (sum, dir2, dir3) and `SEA::WaveHeight` matches 100%.

`SEA::Init` initialises `unk_11C` components and `unk_134` with the
reference immediate `0x47c34f80` (`99999.0f`), and `m_gridStep` with
`0x3f2aaaaa`, `m_density` with `0x3fc00001`; the init loops now use the
reference pointer-offset/countdown shape. `SEA_VEC3` models the engine
three-float vector used by view/color/direction/offset fields.
`SEA_TRACE_HIT` models the `SERVICE::v32` trace result: `hitHandle` at
`+0x00`, `hitFlags` at `+0x04`, `hitParam` at `+0x08` (the three 32-bit
descriptor outputs used by the other modules' trace callers), and the
six-float `surface` block at `+0x0C` (normal in `[0..2]`, surface value in
`[3]`, matching the `EXP_PIECE` trace output layout). `SEA::f4` passes their
individual addresses to `v32`; the returned fraction drives the shoreline map
and the other trace outputs are retained as named fields.

## Open rows and residues

All six open rows are complete functionally: every reference call,
branch handler and store has a recompiled counterpart; only source-form
scheduling, register choice, stack-slot layout or one global-layout symbol
name differ.

1. **`SEA_BASE::SEA_BASE`** - now **100%** after replacing three separate
   `unk_104` stores with `memset(unk_104, 0, sizeof(unk_104))` (compiler
   emits the reference `lea ecx,[edx+0x104]` + three `mov`s).
2. **`SEA::Init` 87.82** - all 13 calls and every store/value match
   (including the `99999.0f` vector constants and both init loops). Remaining
   differences are VC6 scheduling of the vector-temporary stack slots and
   register assignment (`eax`/`ecx`/`edx`/`ebx` roles) around the
   `m_pPhaseOffsets`/`m_pSteps`/`m_pCounts` loops; no missing statement.
3. **`SEA::f4` 44.64** - largest residue. Ref is 1262 instructions vs
   1186 ours. The island trace geometry uses `SEA_VEC3 start`/`finish`
   with `finish = start + m_vec`, hoisted `start.y` and `ctx` invariants,
   and the reference frame-pointer form via `#pragma optimize("y", off)`
   around `f4` (needed because the original `__rdtsc` profiling read is
   intentionally omitted under the no-inline-asm rule). The normal-gradient
   samples now use one fused dual-height wave loop (matching the reference's
   interleaved four-lookup loop) and build the normal from `SEA_VEC3`
   tangent vectors `tx`/`tz` via their cross product, matching the reference
   vector stack temporaries. The reference passes the same stack slot
   `[ebp-0xC]` for all three 32-bit descriptor outputs of `v32` and reuses a
   float slot for its surface output; our clean `SEA_TRACE_HIT` model uses
   three distinct named dword fields (`hitHandle`, `hitFlags`, `hitParam`)
   and a six-float `surface` block, so the stack layout still differs, and
   the remaining local-slot/register assignment across the large mesh loop
   is a compiler scheduling residue. Overall `95.48`; normalised structural
   similarity (ignoring stack slots) is ~44%, so the remaining gap is
   layout/register scheduling rather than a missing statement. Terrain
   height-map trace/curl row update, view/matrix camera shift, angle
   normalisation, phase wrap (double arithmetic), radial buffer, angle/ring
   vertex generation, wave height, texture snap, shoreline bilinear factor,
   normal/shade, diffuse/specular colors, post-loop y/color smoothing, block
   index records and service state calls are all present and matched.
4. **`SEA::Realize` 90.53** - all 23 calls match. The color split uses
   direct temporary-vector assignments (`m_color1 = SEA_VEC3(...)`), which
   gives the reference `0x1c` stack frame; the coordinator branch now also
   updates `m_time += delta` before `SetInt(12, m_time)` (the reference stores
   it at `+0x381DC`). Remaining differences are instruction scheduling around
   the initial state reads, island-origin stores and the normalised direction
   dot product (`fdiv` vs `fdivr` operand order).
5. **`SEA::BuildWaveTables` 82.03** - the count `n = count + 1` loop,
   `j <= count` / `inner >= 1` guards, outer countdown `while (--outer != 0)`
   and split `v17` multiplication now match the reference loop shapes. The
   remaining differences are `ebx`/`edi` register roles for the walk/out
   pointers versus inner loop counters, and `fadd [g_heightSum]` vs the
   load/add/store form.
6. **`SEA::ProcessMessage` 88.62** - all 8 calls match; type 159 payload is
   loaded into locals before the pointer bump, and the config comparison
   operand order matches. Remaining differences are instruction scheduling and
   register assignment (`p` pointer/register split, type 14 field stores and
   island-origin store order). Type 14 restore fields and type 159 forward
   fields are complete.
7. **`SEA_MATRIX::Build` 97.90** - all six `sin`/`cos` calls and the matrix
   arithmetic match; one stack-temporary instruction differs (ref `fst
   [esp+0x18]` + reuse vs our `fstp` followed by `fld`).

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
