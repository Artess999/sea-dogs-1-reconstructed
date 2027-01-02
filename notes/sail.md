# SAIL - reconstruction record

Status: **IN PROGRESS** (2027-01-01). All **86/86** reccmp
function rows are implemented (`Implemented 100.00%`); reccmp `--nolib`
Accuracy/Progress is **99.992862%**, with `datacmp` **14 variables / 0 issues**,
empty `verexp`, all **9 vtables 100%**, and a clean PE missed-method audit
(0 blind, 0 unexplained gaps, 0 strong structure-only starts). 85 functions
are raw 100%; the remaining 1 row is a compiler/source-shape residue
(scheduling, x87 spill) with every branch, field offset, call, string and
data byte present. The target remains IN PROGRESS until reccmp closure.
Original-engine bugs recorded: #247-#251, #442 (behavior preserved). Open
source-hygiene finding: five BSS TUs are LF-only (SAIL-02).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.992862%**, Progress **99.992862%**, Implemented **100.00% (86 / 86)** |
| exact rows | **85 / 86** functions raw 100%; 9 / 9 vtables 100.00%; 1 open row listed below |
| `reccmp-datacmp --all --verbose` | **14 variables, 0 issues** (14 `GLOBAL` variables; the 20 module string literals are `STRING` markers) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **9 tables, 100%**: `GAME_ENTITY` `0x100100d0`, `Entity` `0x100100fc`, `SAIL` `0x10010124`, `SAIL_CLOTH` `0x1001023c`, `SAIL_MESH` `0x100102c0`, `SAIL_MESH_LOD0` `0x10010308`, `SAIL_MESH_LOD1` `0x10010370`, `SAIL_MESH_LOD1_LOW` `0x100103a4`, `ifstream` `0x100108ac` |
| `.text` | analysis parity `.text 0xe5be bytes on both sides` (`build_debug_vc6.py --target SAIL`) |
| toolchain | VS6 **SP3** `C2` 12.00.**8447**, `CL` 12.00.8168, `C1`/`C1XX` 12.00.8472, `LINK` 6.00.8447 + RTM `VC98\LIB`, `/ML`; Rich **LIB-DIFF** (ref 8 entries / ours 7; ref-only `0xc1c7b`; count diffs `0x10000` 52/51, `0xc1c7b` 1/0, `0x131f62` 5/3; module objects `0x0b/8447` 8 / 8) |
| target row | `tools/recon/targets.json` SAIL: `cflags` `["/Ow"]` (reference-required aliasing flag) |
| source layout | `SAIL.h` (typed module/engine interfaces and layouts), `0_data.cpp` (initialized module strings + month/date data), `a_sail.cpp` (`Entity` hierarchy, player helpers, SAIL lifecycle/resource/messages/realize), `b_mesh.cpp` (cloth/mesh LOD classes and mesh helpers), and BSS TU files `c0_noise.cpp`, `c1_noiseIndex.cpp`, `c2_colorScale.cpp` (`g_colorScale` + `g_scaleReady`), `c4_colorScaleLod1.cpp`, `c5_scaleReadyLod1.cpp` (8 module TUs; one-per-TU BSS preserves reference `.bss` order `g_noise`, `g_noiseIndex`, `g_colorScale`, `g_scaleReady`, `g_colorScaleLod1`, `g_scaleReadyLod1`) |
| catalogue | `reccmp/annotations/SAIL.cpp`: 86 FUNCTION, 258 LIBRARY, 14 GLOBAL, 20 STRING, 9 VTABLE markers; check-catalogue `module bodies: 84, marked: 344` with no missing module body |
| annotations lint | `tools\reccmp\annotations_lint.py reccmp\annotations\SAIL.cpp --strict` clean (exit 0) |
| structure audit | module code range `0x10001000..0x10007fe0` (first module `FUNCTION` to first `LIBRARY` `__CIacos` at `0x10007fe0`): only padding spans `0x10001aa9` (3 B) and `0x10007ff4` (9 B); no `code`/`unclassified` span in the module range; `structure_only_strong` empty. The two `code_span_starts` reported globally (`0x10009335`, `0x1000c739`) are CRT library-region code, not game bodies |
| `blindspots` | 351 procedures loaded, 342 annotated at start / 0 interior-only / 9 documented-unannotated, **0 blind**, **`gap-unexplained: 0` (0 with non-padding bytes)**, Ghidra 270 procedures / 269 same-start / 82 IDA-only / 0 Ghidra-only; 3 outside-IDA (0 strong) |

## Inventory and layout

`python tools\recon\ref_inventory.py --target SAIL`: **352 bodies, 84 module,
259 library, 9 unknown**; export `0x100012b0` is
`?CreateEntity@@YAPAVEntity@@XZ`. The 84 reference module bodies are marked
1:1; reccmp has 85 rows because the IDA-merged `CreateEntity` body
`0x100012b0` (194 bytes, including the inlined constructor body at
`0x100012d0`) is split at the reference constructor entry `0x100012d0` into
`CreateEntity` (tail-jump to the out-of-line constructor) and `SAIL::SAIL`.
The extra marker is accepted by `annotations_lint --strict` and
`ref_inventory --check-catalogue` (no missing module body).

Reverse-engineered layout:

- `Entity` base vtable (9 slots, `COMMON_H/entity.h`); `GAME_ENTITY : Entity`
  vtable `0x100100d0` (11 slots, adds `SetValue`/`SetAllValues`), size `0x158`;
  `SAIL : GAME_ENTITY` vtable `0x10010124` (11 slots), size `0x200`.
- `SAIL_CLOTH` abstract vtable `0x1001023c` size `0x84`; `SAIL_MESH` vtable
  `0x100102c0` size `0xA44`; `SAIL_MESH_LOD0` vtable `0x10010308` size
  `0xA64`; `SAIL_MESH_LOD1` vtable `0x10010370` size `0x6D8`;
  `SAIL_MESH_LOD1_LOW` vtable `0x100103a4` size `0x6EC`.
- The mesh classes use packed layouts with odd vertex/face offsets. The
  reference constructor aligns `m_render` up to 16 bytes inside the render
  storage (`(this + 0x93) & ~0xF`) and clears the aligned render array
  through that pointer. The reconstruction declares the storage as a byte
  buffer of `count * sizeof(SAIL_RENDER_VERTEX) + 15` bytes, aligns it with
  `AlignRenderStorage`, and keeps all render access through `m_render`.
  `SAIL_MESH::SAIL_MESH` and `SAIL_MESH_LOD1::SAIL_MESH_LOD1` both match
  100.00%.
- Group/tuple/vector tables are signed-byte lookup tables at
  `0x10010270` (`g_map32`), `0x10010290` (`g_group32`), `0x100102b0`
  (`g_group8Map`), `0x100102b8` (`g_group8`), `0x10010350` (`g_map16`),
  `0x10010360` (`g_group16`); BSS globals `g_noise[0x4000]`, `g_noiseIndex`,
  `g_colorScale[25]`, `g_scaleReady`, `g_colorScaleLod1[15]`,
  `g_scaleReadyLod1`.
- `SAIL` fields: `SAIL_DESC` at `+0x158` (64-byte file header), colors at
  `+0x198/+0x19C`, cloth pointer `+0x1A0`, section count/array
  `+0x1A4/+0x1A8`, handle `+0x1B4`, slot `+0x1B8`, timer constants
  `+0x1BC/+0x1C0`, timer `+0x1C4`, double accumulator `+0x1C8`, double date
  `+0x1D0`, service/API pointers `+0x1E8..+0x1F8`, flags `+0x1FC/+0x1FD`.
- Engine interfaces are local typed virtual classes in `SAIL.h` using the
  exact vtable offsets read by the module; `SAIL_PLAYER` has ratio `+0x530`,
  item counts `+0x560[128]`, stats `+0x83C[9]`, penalty `+0x860`, officers
  `+0xA40[6]`, item names `+0xA58`.
- The camera descriptor is the shared `ENGINE_CAMERA_RECORD` (`m_vecA.x`/`z`,
  `m_width`, `m_tan`), and the owner heading is `GAME_ENTITY::m_angles.y` at
  `+0x108`; the former local `SAIL_TARGET` view is removed.

## Semantic notes verified against `ref/`

- `SAIL::ProcessMessage`: type 14 loads descriptor/colors/flags/slot and
  builds the cloth, replays the stored 16-entry slot mask through
  `SAIL_CLOTH::Block`, repairs the player cloth value, sets geometry extent
  from `m_desc.c - m_desc.a`, stores the cloth angle and clears the 16-float
  matrix flag; type 21 handles `ChangeColors`, transitions, release,
  `0x101` double payload, `0x102` timer with random retry loop and `0x103`
  advance; type 25 sends `sail` service event with quadrant scale and retries
  blocking with the message index until the timer expires. The payload is
  walked with the typed `SAIL_MESSAGE_CURSOR` (`words`/`floats`) advancing
  cursor (message `+0x10`), reproducing the reference pointer increments;
  the `case 21` body is guarded by `if (m_cloth)`, the `0x2000` subcommand is
  part of its single switch, and both retry loops are `do/while` with
  `ReleaseCloth()` + `m_furlTimer = 0` inside the success branch. The
  diagonal uses the `SailEdgeLengthSquared` inline, which computes the three
  squared corner deltas into local `squaredZ`/`squaredY`/`squaredX` values
  before adding them; that keeps the reference x87 order and places the zero
  stores in the reference scheduler slots, so the row matches 100.00%.
  `LoadResource` returns `char` (`al`), matching the reference caller
  `test al, al`.
- `SAIL_CLOTH::GetAngle`: returns `float` (reference zero branch reloads the
  4-byte `0.0f` constant and the non-zero path tails into `acos` without a
  double conversion). Corrected the earlier `double` declaration and its
  redundant caller cast; the method now matches byte-for-byte.
- `SAIL_CLOTH::RandomWind` and the noise helper in `NoiseSum4(dword &)`:
  callers store `g_noiseIndex = noiseIndex + 1` after evaluating the wind
  expression and before the wind clamp; this reproduces the reference
  in-place `inc eax` and `mov [g_noiseIndex], eax` schedule (the earlier
  helper-updated-global form compiled the final index as `lea edx,[eax+1]`).
  `RandomWind` is 100.00%; `SAIL_CLOTH` and `UpdateWind` use the same
  turbulence formula and are 100.00% as well.
- `SAIL::Realize`: selects the cloth LOD from the viewport slot/camera
  distance, advances the cloth, cycles `m_context` through `m_next`/`m_active`
  and the section array, and sets the render states. It matches 100.00% when
  the furled branch is written `if (m_cloth->IsFurled()) UpdateLevel(2); else
  UpdateLevel(0);` and `dz` is computed before `dx`: VC6 `block_mover` then
  sinks both cold blocks (distance >= 100000 and viewport slot non-zero) after
  the function epilogue at `0x10001caf`/`0x10001cc3`, while the hot path falls
  through into the shared `UpdateLevel` call.
- `SAIL::Execute`: advances the two timers, decays the wind/event timer with
  float arithmetic when coordinator value > 1.4, updates cloth scale from
  player stat 0, computes the calendar date from the five time fields as a
  double in two separate branches (zero/non-zero previous date), accumulates
  wear `m_1C8`, and repairs masked cloth segments by `Release()` /
  `GetGoods("Sailcloth")` / `ConsumeItem("Sailcloth")`; then updates the
  target-relative wind angle (`+0x150` value clamped +0.5), calls
  `UpdateWind`, blends vectors from coordinator `GetVector`/`GetFloat`,
  updates section vertex colors and calls `ApplyColors`. The owner handle,
  wind update and color update are inside the `if (m_coordinator && m_cloth)`
  guard so a missing coordinator/cloth takes the reference early branch to
  the epilogue and returns 1. For the color gain/bias updates, reading each
  component through a local `channel` before the multiply/add makes VC6 keep
  the component as the left operand of the commutative operation
  (`fld [channel]; fmul st(1)` and `fld [channel]; fadd [bias]`) instead of
  copying the gain on the x87 stack (`fld st(0); fmul [channel]`), and also
  removes the trailing stack pop; with that source shape the row matches
  100.00%. Note the `UpdateWind` call passes `GetFloat(0)` directly,
  `windFactor = (float)rand() * windStrength` reproduces the reference
  `fmul windStrength` before `fimul delta`, and the date branch is written
  as `if (m_lastDate != 0.0)` with the zero-date path as a single expression.
- `SAIL_CLOTH::SAIL_CLOTH`: computes the cross product directly into
  `m_normalX/Y/Z`, accumulates `lenSq` in x/z/y order, scales the members in
  place, and invokes the virtual `Reset` through the inline `ResetCloth(this)`
  helper (reproducing the reference constant vtable-slot call).
- `SAIL::ReleaseCloth`: `m_player` is tested as the positive branch (`if
  (player)`) so the null `m_clothReleased = 1` tail lands at the function end;
  `clothValue` has no initializer and is assigned `0.0f` in the `else` branch
  so the x87 load is shared with the negative-clamp path; `m_clothMasks[slot] =
  m_cloth->m_mask` precedes `m_clothReleased = 1` so VC6 keeps the mask in
  `edx` and emits the reference store order. The row matches 100.00%.
- `SAIL::LoadResource`: reads `RESOURCE\DESC\<name>`, walks 64-byte headers
  and 40/28/32/16-byte records, matches `m_desc.m_key`, allocates 28-byte
  section records, maps material through `m_renderService->LoadTextureResource`, copies vertex
  dwords and face indices/texture; the reference overwrites vertex `+0x18`
  with the two per-face UV floats in order (`m_uv[1]`, `m_uv[3]`, `m_uv[5]`
  survive), reproduced faithfully. Second pass matches the stack frame
  (`0x1ac`), `memcpy(FileName, g_resourceDesc, 15)` + `memset` build-up,
  `while (f.peek() != -1)` header loop, member-indexed section accesses, and
  the reference `new[]` allocation shape (`SAIL_DESC_VERTEX` has an empty
  user-defined constructor so VC6 emits the `test/dec/mov` allocation
  sequence). The row is 100.00% in the current report (the earlier CRT
  `filebuf::openprot` relocation-label difference is closed).
- `CreateEntity` tail-jumps to the out-of-line `SAIL::SAIL` constructor; the
  separate catalogue marker at `0x100012d0` matches the reference split
  boundary and brings `CreateEntity` to 100%. `SAIL::SAIL` matches 100.00%
  when the two double zero initializers (`m_wearAccum`, `m_lastDate`) follow
  `m_clothReleased = 0` instead of appearing before the pointer fields: VC6
  hoists their low-dword zero stores to the first zero-store slot while the
  high-dword stores stay at the source position after the byte store, which
  reproduces the reference split exactly.
- `SAIL_MESH`/`SAIL_MESH_LOD1` constructors build vertices, face catalogs and
  initial `m_active = m_next` at the current LOD. `SAIL_MESH::SAIL_MESH`
  computes the two edge lengths through the `EdgeLengthSquared` inline
  expression and matches the reference schedule exactly.
  `SAIL_MESH_LOD1::SAIL_MESH_LOD1` computes the six signed edge components
  (parenthesized `(cornerX - cornerB)` form) before the two inverse lengths and
  stores `m_next.unk_18` before `m_next.unk_14`, matching the reference
  schedule exactly. `SAIL_MESH_LOD0::Advance`
  and `SAIL_MESH_LOD1_LOW::Advance` implement the staged V-ramp transitions
  (reference uses `0.05f` stage floor for LOD0 and `0.0004/0.001` ramp rates;
  LOD1_LOW uses `0.0002/0.0005`, `0.99` damping and `0.6` wind factor),
  per-level noise forcing (9 values for LOD1_LOW level 0, 18 for LOD0
  level 0, 2/4 for level 1), vertex commits and neighbor updates.
  `m_level` and `m_stepTimer` are unsigned (reference uses `jb`/`jbe`/`ja`
  and `>= 2` is written `> 1`), the physics passes index `m_render`/`m_verts`
  directly so stores reload the member pointers as in the reference (the
  level-1 interior rows 12 and 14 include their fourth neighbor and omit the
  velocity smoothing pass present on the edge rows), and the `> 100` branch
  is written first so VC6 lays out the scaled-helper blocks before the commit
  blocks. `SAIL_MESH_LOD0::Advance` is at 99.39%: level 0 stages `sample0`
  before loading `render`; level 1 declares `render` before the noise fetch
  (moving that declaration after `sample0` scores 98.72). The remaining
  divergence is level-1 scheduling/register choice (the render pointer load is
  hoisted before the mask/first sample, the first sample uses `edx`, and
  `inc ecx` precedes `fild`) plus the tail-merged final `g_noiseIndex` store
  in both branches and the resulting early-branch displacement. Moving the
  final `g_noiseIndex` update before the last force store regresses the whole
  function to ~89.4% through register reallocation. Level 0 matches every
  other instruction and register.
  `SAIL_MESH_LOD1_LOW::Advance` matches 100.00%: the
  transition condition is a bitwise `&` of three `== 0` comparisons (VC6
  emits `setcc`/`and`), the step gate is `m_stepTimer >= 100`, the level test
  is `if (m_level <= 1)` with `m_level == 1` falling through and `jnz` to the
  level-0 block, the inline physics bodies use one `velocity` local with
  `pos = velocity + pos; pos = pos + vel;`, the transition-dirty commit uses
  a local `SAIL_VERTEX *vertex`, the two level tests are separate `m_level`
  branches, level-1 noise computes both `sample` locals before the stores,
  and the offset multiply at the three sites is split into
  `offset = pos; offset = offset * normalOffset;` to reproduce the reference
  x87 operand order. The level-0 noise first sample keeps `noiseIndex` in
  `ecx` and loads the sample into `eax`, spills it to the `[esp+0xc]` arg
  home, then reuses `eax` for `m_render` (`mov eax,[esi+0x50]` after the
  spill), `inc ecx` after `fild`: declaring
  `int sample0 = g_noise[noiseIndex]` followed by
  `SAIL_RENDER_VERTEX *render = m_render` before the increment, then assigning
  `render[1].force = (float)sample0 * m_turbulence`, forces VC6 to
  materialize the sample before the pointer load and reproduces the reference
  register allocation/schedule exactly.
- `SAIL_MESH_LOD0::CommitVertex`: keeps the local `renderVertex` pointer for
  the base fields while computing `offset = scale * m_normalOffset *
  m_render[index].pos` directly; the unparenthesized direct operand reproduces
  the reference FPU order, register assignment and schedule exactly (100.00%).
  `SAIL_MESH_LOD1_LOW::CommitVertex` uses the same direct `m_render[index].pos`
  operand (rather than `renderVertex->pos`), which gives the reference index
  in `eax` and `m_render` in `edx` for the pointer add (100.00%).
- `SAIL_MESH::UpdateNeighbors`: matches 100.00% when the `group2` local is
  declared with a default `0` initializer at the top and assigned
  `g_group8Map[group]` after the first face-color pass; VC6 then encodes the
  tail stores with the pointer base as the SIB base (`[ecx+edx+0Ch]` /
  `[eax+edx+0Ch]`). Without the top initializer the same instructions encode
  base/index swapped (`[edx+ecx+0Ch]` / `[edx+eax+0Ch]`), 97.30% raw.
- `SAIL_MESH::ChangeColors`/`SAIL_MESH_LOD1::ChangeColors` follow the reference
  face-color propagation (each lower face whose color was `m_color2` updates
  the paired upper-slot face to `a`; non-matching lower face gets `b`), with
  `m_color1 = b`, `m_color2 = a`. Both match 100.00%; LOD1 initializes
  `upperFacePtr` from the first loop cursor before the first pass and advances
  it before `lowerFacePtr` in the second loop, matching the reference schedule.
- `SAIL_MESH::ApplyColors` and `SAIL_MESH_LOD1::ApplyColors` compute the three
  scaled channels into a local `CVECTOR channels` before packing; the local
  struct allocates the 12-byte home slot and reproduces the reference's two
  stack spills and x87 schedule (both 100.00%). Splitting the BSS definitions
  into separate TUs gives the reference `.bss` layout so the loop-end address
  resolves to `g_scaleReady` / `g_scaleReadyLod1` as in the reference.
- All raw-pointer arithmetic was kept out of source; binary records use typed
  `SAIL_FILE_*` structs in `SAIL.h`, and all fields are accessed through
  named struct/class members.

## Unknown / documented rows

`0x10007fda` is the 2-byte `pop ecx; ret` tail after `__purecall`
(`0x10007fd3`). The eight `0x1000f554..0x1000f5bc` rows are CRT
exception/unwind helper funclets in the library region. These nine rows are
documented (not marked) in `reccmp/annotations/SAIL.cpp`; `blindspots` reports
`0 blind`, `9 documented-unannotated`, `gap-unexplained: 0`.

## Residual rows (no missing statement / handler / body)

`reccmp --nolib` reports 86 function rows, 85 raw 100%; remaining
compiler/source-shape difference:

| reference | row | match |
|---|---|---|
| `0x10003eb0` | `SAIL_MESH_LOD0::Advance` | 99.39% |

Representative causes (all resolved to the same logic as `ref/`):

- ICF/folded stub names (`?Execute@Entity`, `?CreateState@Entity`,
  `??_GEntity`, `?ProcessMessage@GAME_ENTITY`, `??_GSAIL`) depend on link
  survivor order; the catalogue uses the names in the final analysis PDB,
  which keeps all 9 vtables at 100% and Implemented at 86/86.
- `CreateEntity`/`GAME_ENTITY::GAME_ENTITY`: the split constructor makes
  `CreateEntity` exact; `GAME_ENTITY::GAME_ENTITY` matches 100.00% after zeroing
  `unk_104` with `memset` (the reference forms `lea ecx, [edx+0x104]` and
  stores through it before setting the `m_value` dword count).
- `SAIL_MESH::BuildVertex` matches 100.00%: write `u`/`v`/`color`/`specular`
  directly through `m_verts[index]`, compute `int renderIndex = gx + gy * 5`
  after the weights and access `m_render[renderIndex]` directly, inline
  `(1.0f - curveY)` and `(1.0f - curveX)` in the bilinear corner weights,
  keep the shade `4.0f` inside the `(0.25f - ...)` factor before `* 3.0f`,
  and compute each vertex coordinate through a local `xValue`/`yValue`/
  `zValue` temporary before storing `vertex->x` and
  `m_render[renderIndex].baseX`. This reproduces the reference x87
  evaluation order, stack slots, GPR allocation and scheduling exactly.
- `SAIL_MESH_LOD1::BuildVertex` matches 100.00%: constants (including the
  `0.05f` ramp floor and `0.6/0.99` LOD1_LOW constants) and formulas match.
  It writes `u`/`v`/`color`/`specular` directly through `m_verts[clothIndex]`
  before taking the `vertex` pointer, indexes `m_render[renderIndex]`
  directly, computes each coordinate's `cornerC` mix as
  `blendA * cornerC + cornerA`, and splits the shade and colourScale
  `* 4.0f` from the following `* edgeFactor`/`* 0.1f` factors so VC6 does not
  fold `4.0f * 2.15f` / `4.0f * 0.1f` into one constant. The initial
  normalized-Y weight and the resulting first blend factor share one variable
  (`blendA = (float)gy * 0.25f;` then `blendA = (...) * blendA;`), which
  assigns the `(float)gy` conversion temporary to `[esp+0x24]` and the blend
  value to `[esp+0x18]` as in the reference; separate `normY`/`blendA` locals
  swapped those stack homes at 97.13%. All 174 instructions, registers,
  branches, calls and field offsets match.
  For `SAIL_MESH_LOD0::Advance` all statements, offsets, calls and data are
  present; the 99.39% diff is the level-1 noise fetch schedule
  (`mov eax,[esi+50]` hoisted above the mask/first sample, first sample temp
  in `edx` instead of `eax`, `inc ecx` before `fild`) and the common
  `g_noiseIndex` tail store merged after the branch in both branches instead
  of before the last `fmul`/`fstp`, plus the early `jne` displacement that
  depends on that block size. The source shape is load-bearing: level 1 keeps
  the `render` declaration before the noise fetch (98.72 when moved after
  `sample0`) and the `g_noiseIndex` update stays after the final force store
  (~89.4 when moved before it). Level 0 matches all other instructions and
  registers. `SAIL_MESH_LOD1_LOW::Advance` matches all 670 instructions at
  100.00%.
- `SAIL_MESH_LOD0::MoveVertexToward`: rewriting the target/source vertices as
  local vertex indices (as in `AddVertexPosition`) instead of held pointers
  produces the reference register allocation and matches 100.00%.
- `SAIL_MESH::SAIL_MESH` and `SAIL_MESH_LOD1::SAIL_MESH_LOD1` are closed at
  100.00%.
- `LIB-DIFF` in the toolchain fingerprint is the missing compiler-generated
  `0xc1c7b` (build 7291) module/CRT Rich entry and count differences; the
  module keeps the reference eight `0x0b/8447` module TUs (`SAIL.h`,
  `0_data.cpp`, `a_sail.cpp`, `b_mesh.cpp` and the five BSS TUs), and all
  emitted module object entries are `0x0b/8447` as in the reference.

- The coordinator color locals in `SAIL::Execute` are `CVECTOR`
  (`COMMON_H/cvector.h`) passed directly to GetVec3 and `.v` to ApplyColors.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **3** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 3

Changed rows: `0x1000b35e` ___crtGetStringTypeA, `0x1000b4a7` ___crtLCMapStringA, `0x1000e84b` ___FrameUnwindToState.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Shared 0x5C date block canonicalization (2026-12-28)

`SAIL_TIME_OBJECT` was removed. The dispatch 0xBC5 result stored in
`SAIL::m_timeObj` is the shared `PLAYER *`; its date fields are read through
`m_timeObj->m_date.m_minute/m_hour/m_day/m_month/m_year` at PLAYER+0xE8..0xF8
(`m_date` is at +0xB0). The `m_timeObj` member keeps its semantic time-object
role; all 95 report rows, Accuracy/Progress 99.992862%, `.text` parity `0xe5be`
bytes on both sides, and `datacmp` 14 variables / 0 issues are unchanged.

## Historical pass log (not current state)

> The dated sections below are pass records from 2026-12-28..2026-12-30.
> Their measurements are historical; current state is the Numbers/Residual
> rows sections above (Accuracy/Progress 99.992862%, 86/86, datacmp 14/0).

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: SAIL: acc 99.99->99.75 (d=-0.24) rows=95->95 fc=86->86 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10001510 match SAIL::ProcessMessage:1.0000->SAIL::ProcessMessage:0.7901
SAIL ProcessMessage typed cursor reads (`PeekWord/PeekFloat/PeekBytes` + `SkipWords`) replace `MESSAGE_CURSOR_PTR`; `SAIL_EVENT_SET_DATE` copies 8 bytes from `cursor.PeekBytes(sizeof(dword))`.

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **99.99%**, Progress **99.99%**, Implemented **86/86**; rows vs `baseline-batchG`: no score regression.
- `SAIL::ProcessMessage` restored with typed `PeekPointer` for the name pointer and the reference cursor/index forms; row matches baseline.

## Array-offset cleanup H2 (2026-12-30)

- `SAIL_SECTION` (A27): `m_verts` is `SAIL_DESC_VERTEX *`, `m_faces` is
  `SAIL_DESC_FACE *` (forward declarations added before `SAIL_SECTION`); layout unchanged.
  `a_sail.cpp` removed all 18 casts and the local cast in `UpdateColors`.
- Build: SAIL analysis rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `SAIL.h`, `a_sail.cpp`, `b_mesh.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `SAIL.h`, `b_mesh.cpp`.
- `SAIL.h` adds `SAIL_MESH_CAPACITY` for LOD0 (25 vertices / 32 faces / 8 / 2) and LOD1 (15 vertices / 16 faces) storage and `m_target`; `b_mesh.cpp` counts, loops, `Block` guard and face-color loops use the constants. `Block` keeps `index > SAIL_MESH_LOD1_FACE_COUNT - 1` so the reference compare form stays exact. `0xFFFFFF` colors and vertex/face indices are left as reference data.

## Style-rule audit (SAIL)

- Tree state: branch `main`, HEAD `c70accee`; style-audit edits unstaged, index untouched.
- Scanner before (`%TEMP%\opencode\style-audit-before-m4.json`): candidate=18, likely_exempt=20, approved_exception=0 (r1 1, r6 7, r8 10).
- Scanner after (`%TEMP%\opencode\style-audit-after-m4.json`): candidate=4, likely_exempt=20, approved_exception=0 (r6 4, documented exception).
- Triaged: 14 fixed (r1 1, r6 3, r8 10), 4 retained exception findings.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 1 | 1 | fixed: `AlignRenderStorage` uses integer local `address` + `SAIL_RENDER_STORAGE_SLACK`, removing pointer-cast arithmetic | `SAIL.h:184-189`; same 16-byte alignment; `SAIL_MESH::SAIL_MESH`/`SAIL_MESH_LOD1::SAIL_MESH_LOD1` stay 100.00% |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 0 | 0 | - | - |
| 4 asm/intrinsics | 0 | 0 | - | - |
| 5 goto | 0 | 0 | - | - |
| 6 names | 7 | 7 | fixed 3: `SAIL_TRI::i0`/`i1`/`i2` -> `vertex0`/`vertex1`/`vertex2` (`SAIL.h:141-143`, `b_mesh.cpp:30-32`); exception 4: `SAIL_DESC_VERTEX::u/v` and `SAIL_VERTEX::u/v` | texture-coordinate vertex layouts `b_mesh.cpp:158-159,802-803`, `a_sail.cpp:261-266`; same class as §8.1/§8.7/§8.12; layout/types preserved |
| 7 byte-walking | 0 | 0 | - | - |
| 8 magic/capacity | 10 | 10 | fixed 10: `SAIL_FACE_UV_FLOAT_COUNT 6` for `SAIL_FILE_FACE::m_uv` (`SAIL.h:126`), `SAIL_TARGET_AXIS_COUNT 3` for `m_target` (`SAIL.h:322`), `SAIL_RENDER_STORAGE_ALIGNMENT 16`/`SAIL_RENDER_STORAGE_SLACK` for both `m_renderStorage` extents (`SAIL.h:252,314`) and alignment helper; six lookup table extents use existing `SAIL_MESH_LOD0_FACE_COUNT`/`SAIL_MESH_LOD0_FACE8_COUNT`/`SAIL_MESH_LOD1_FACE_COUNT` (`b_mesh.cpp:6-13`) | same sizes/data/layout; all rows equal baseline |

- Retained exception (documented in `docs/style-rules-audit.md` §8.23):
  - `SAIL.h:96-97` `SAIL_DESC_VERTEX::u/v` and `SAIL.h:155-156` `SAIL_VERTEX::u/v` conventional D3D texture coordinates (same class as §8.1/§8.7/§8.12).
- New constants: `SAIL_FACE_UV_FLOAT_COUNT 6`, `SAIL_TARGET_AXIS_COUNT 3`, `SAIL_RENDER_STORAGE_ALIGNMENT 16`, `SAIL_RENDER_STORAGE_SLACK` (=15) (`SAIL.h:30-33`).
- Renames: `SAIL_TRI` fields `i0`/`i1`/`i2` -> `vertex0`/`vertex1`/`vertex2`.
- Original-engine bug references: existing #247-#251 and review entry #442 preserved; no new original-engine bug identified by this style-only batch. GOG patches: none.
- Cross-module checks: no SAIL header is included by an external module; only SAIL rebuilt.
- Mandatory checks:
  - `build.ps1 -Target SAIL`: accepted+analysis OK (`pwsh 7`).
  - `build_debug_vc6.py --target SAIL --skip-build`: `.text 0xe5be` on both sides.
  - reccmp --nolib: 86/86 implemented, Accuracy/Progress 99.99% (pre-existing `SAIL_MESH_LOD0::Advance` 99.39% residue unchanged), all report rows equal baseline (0 row/matching/diff/recomp differences).
  - datacmp: 14 variables, 0 issues; verexp: empty; reccmp-vtable: 9/9 100%; annotations lint: clean; git diff --check: clean; pytest: 177 passed; EOL: C/C++ CRLF except the five LF-only BSS TUs (`c0_noise.cpp`, `c1_noiseIndex.cpp`, `c2_colorScale.cpp`, `c4_colorScaleLod1.cpp`, `c5_scaleReadyLod1.cpp`, SAIL-02), docs/notes LF.
- Open questions/residues: none new; one pre-existing open row unchanged.

## Develop cleanup (2027-01-02)

- The slot-count and mask-bit literals were replaced with `PLAYER_SLOT_CAPACITY` and `sizeof(dword) * 8`; `SAIL` rebuilds clean.

## Original bug fixes (2027-01-02)

- #247: LoadResource now writes each face UV into its vertex u/v pair (uv[0]/uv[1], uv[2]/uv[3], uv[4]/uv[5]) instead of overwriting u only.
- #248: SAIL_MESH and SAIL_MESH_LOD1 ChangeColors write blocked colours into m_faces8/m_faces2 rather than m_faces32.
- #249: constructor initializes m_timeObj; Init checks GetCoreInterface(-1) before the dispatch virtual call.
- #250: added ReleaseSailSections; LoadResource frees previous sections and clears on failure paths; ProcessMessage deletes previous m_cloth before creating a new one.
- #251: LoadResource rejects negative section counts, allocates only non-negative sizes, validates face vertex indices, cleans partial sections; m_slotIndex is bounded (>=0 and <16) for ProcessMessage, ReleaseCloth, BlockRandom and Execute; BlockRandom guards null cloth.
- #442: SAIL::ProcessMessage returns 0 on null pData; Realize guards api/renderer and only uses GetCamera(0) when non-null.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
