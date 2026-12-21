# SAIL - reconstruction record

Status: **IN PROGRESS** (2026-12-19, second pass). All **86/86** reccmp
function rows are implemented (`Implemented 100.00%`); reccmp `--nolib`
Accuracy/Progress is **94.81%**, with `datacmp` **21 variables / 0 issues**,
empty `verexp`, all **8 vtables 100%**, and a clean PE missed-method audit
(0 blind, 0 unexplained gaps, 0 strong structure-only starts). 56 functions
are raw 100%; the remaining rows are compiler/source-shape residues
(scheduling, x87 spill, register choice, block layout, typed-overlay vs
pointer-walk offsets) with every branch, field offset, call, string and data
byte present. The target remains IN PROGRESS until reccmp closure.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **94.81%**, Progress **94.81%**, Implemented **100.00% (86 / 86)** |
| exact rows | **61 / 86** functions raw 100%; 8 / 8 vtables 100.00%; 25 open rows listed below |
| `reccmp-datacmp --all --verbose` | **21 variables, 0 issues** (month table/names, date format, module strings) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **8 tables, 100%**: `SAIL_BASE` `0x100100d0`, `Entity` `0x100100fc`, `SAIL` `0x10010124`, `SAIL_CLOTH` `0x1001023c`, `SAIL_MESH` `0x100102c0`, `SAIL_MESH_LOD0` `0x10010308`, `SAIL_MESH_LOD1` `0x10010370`, `SAIL_MESH_LOD1_LOW` `0x100103a4` |
| `.text` | analysis parity `.text 0xe30e bytes on both sides` (`build_debug_vc6.py --target SAIL --skip-build`) |
| toolchain | VS6 **SP3** `C2` 12.00.**8447**, `CL` 12.00.8168, `C1`/`C1XX` 12.00.8472, `LINK` 6.00.8447 + RTM `VC98\LIB`, `/ML`; Rich **LIB-DIFF** (ref 8 entries / ours 7; ref-only `0xc1c7b`; count diffs `0x10000` 52/51, `0xb20ff` 8/3, `0xc1c7b` 1/0, `0x131f62` 5/3; module objects `0x0b/8447` 8 / 3) |
| target row | `tools/recon/targets.json` SAIL: `cflags` `["/Ow"]` (reference-required aliasing flag) |
| source layout | four files in `sd1_source/SAIL/`: `SAIL.h` (typed module/engine interfaces and layouts), `0_data.cpp` (module strings + month/date data + BSS), `a_sail.cpp` (`Entity` hierarchy, player helpers, SAIL lifecycle/resource/messages/realize), `b_mesh.cpp` (cloth/mesh LOD classes and mesh helpers) |
| catalogue | `reccmp/annotations/SAIL.cpp`: 85 FUNCTION, 259 LIBRARY, 21 GLOBAL, 8 VTABLE markers; check-catalogue `module bodies: 84, marked: 344` with no missing module body |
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

- `Entity` base vtable (9 slots, `COMMON_H/entity.h`); `SAIL_BASE : Entity`
  vtable `0x100100d0` (11 slots, adds `SetValue`/`Set6`), size `0x158`;
  `SAIL : SAIL_BASE` vtable `0x10010124` (11 slots), size `0x200`.
- `SAIL_CLOTH` abstract vtable `0x1001023c` size `0x84`; `SAIL_MESH` vtable
  `0x100102c0` size `0xA44`; `SAIL_MESH_LOD0` vtable `0x10010308` size
  `0xA64`; `SAIL_MESH_LOD1` vtable `0x10010370` size `0x6D8`;
  `SAIL_MESH_LOD1_LOW` vtable `0x100103a4` size `0x6EC`.
- The mesh classes use packed layouts with odd vertex/face offsets. The
  reference constructor aligns `m_render` up to 16 bytes inside the render
  storage (`(this + 0x93) & ~0xF`); the reconstruction points `m_render`
  directly at `m_renderStorage` and keeps the 15-byte `m_renderStoragePad`
  trailing gap purely for reference-identical member offsets. This leaves a
  small constructor residue (`SAIL_MESH::SAIL_MESH` 97.00 -> 96.18,
  `SAIL_MESH_LOD1::SAIL_MESH_LOD1` 94.28 -> 93.40), with all render access
  still going through `m_render`.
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

## Semantic notes verified against `ref/`

- `SAIL::ProcessMessage`: type 14 loads descriptor/colors/flags/slot and
  builds the cloth, replays the stored 16-entry slot mask through
  `SAIL_CLOTH::Block`, repairs the player cloth value, sets geometry extent
  from `m_desc.c - m_desc.a`, stores the cloth angle and clears the 16-float
  matrix flag; type 21 handles `ChangeColors`, transitions, release,
  `0x101` double payload, `0x102` timer with random retry loop and `0x103`
  advance; type 25 sends `sail` service event with quadrant scale and retries
  blocking with the message index until the timer expires. The payload is
  read through the typed `SAIL_PAYLOAD` union (message `+0x10`); `LoadResource`
  now returns `char` (`al`), matching the reference caller `test al, al`.
- `SAIL::Realize`: advances the two timers, decays the wind/event timer with
  float arithmetic when coordinator value > 1.4, updates cloth scale from
  player stat 0, computes the calendar date from the five time fields as a
  double in two separate branches (zero/non-zero previous date), accumulates
  wear `m_1C8`, and repairs masked cloth segments by `Release()` /
  `FindItem("Sailcloth")` / `ConsumeItem("Sailcloth")`; then updates the
  target-relative wind angle (`+0x150` value clamped +0.5), calls
  `UpdateWind`, blends vectors from coordinator `GetVector`/`GetFloat`,
  updates section vertex colors and calls `ApplyColors`.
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
  sequence). Only the CRT `filebuf::openprot` relocation label differs
  (`<OFFSET6>` vs our PDB symbol), giving 99.69%.
- `CreateEntity` tail-jumps to the out-of-line `SAIL::SAIL` constructor; the
  separate catalogue marker at `0x100012d0` matches the reference split
  boundary and brings `CreateEntity` to 100%; `SAIL::SAIL` differs only in
  high-dword store scheduling (93.33%).
- `SAIL_MESH`/`SAIL_MESH_LOD1` constructors build vertices, face catalogs and
  initial `m_active = m_next` at the current LOD; `SAIL_MESH_LOD0::Advance`
  and `SAIL_MESH_LOD1_LOW::Advance` implement the staged V-ramp transitions
  (reference uses `0.05f` stage floor for LOD0 and `0.0004/0.001` ramp rates;
  LOD1_LOW uses `0.0002/0.0005`, `0.99` damping and `0.6` wind factor),
  per-level noise forcing (9 values for LOD1_LOW level 0, 18 for LOD0
  level 0, 2/4 for level 1), vertex commits and neighbor updates.
- `SAIL_MESH::ChangeColors`/`SAIL_MESH_LOD1::ChangeColors` follow the reference
  face-color propagation (each lower face whose color was `m_color2` updates
  the paired upper-slot face to `a`; non-matching lower face gets `b`), with
  `m_color1 = b`, `m_color2 = a`.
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

`reccmp --nolib` reports 85 function rows, 56 at 100%; remaining
compiler/source-shape differences:

| reference | row | match |
|---|---|---|
| `0x10001000` | `SAIL_BASE::SAIL_BASE` | 75.68% |
| `0x100012d0` | `SAIL::SAIL` | 93.33% |
| `0x10001510` | `SAIL::ProcessMessage` | 79.25% |
| `0x10001ac0` | `SAIL::f4` | 87.65% |
| `0x10001ce0` | `SAIL::Realize` | 71.31% |
| `0x10002520` | `SAIL::LoadResource` | 99.69% |
| `0x10002a70` | `SAIL::ReleaseCloth` | 81.97% |
| `0x10002b40` | `SAIL::BlockRandom` | 93.92% |
| `0x10002c90` | `SAIL_CLOTH::SAIL_CLOTH` | 84.32% |
| `0x10002ed0` | `InitNoise` | 93.75% |
| `0x10002f00` | `SAIL_CLOTH::RandomWind` | 84.38% |
| `0x10003000` | `SAIL_CLOTH::UpdateWind` | 75.81% |
| `0x10003100` | `SAIL_CLOTH::GetAngle` | 95.83% |
| `0x10003140` | `SAIL_MESH::SAIL_MESH` | 96.18% |
| `0x10003870` | `SAIL_MESH::BuildVertex` | 59.33% |
| `0x10003b30` | `SAIL_MESH::UpdateNeighbors` | 83.78% |
| `0x10003c80` | `SAIL_MESH::ApplyColors` | 65.79% |
| `0x10003eb0` | `SAIL_MESH_LOD0::Advance` | 72.68% |
| `0x10006380` | `SAIL_MESH_LOD0::MoveVertexToward` | 74.07% |
| `0x10006430` | `SAIL_MESH_LOD0::CommitVertex` | 72.00% |
| `0x100064f0` | `SAIL_MESH_LOD1::SAIL_MESH_LOD1` | 93.40% |
| `0x10006a10` | `SAIL_MESH_LOD1::BuildVertex` | 55.01% |
| `0x10006e10` | `SAIL_MESH_LOD1::UpdateNeighbors` | 92.19% |
| `0x10006ed0` | `SAIL_MESH_LOD1::Release` | 96.97% |
| `0x10006f20` | `SAIL_MESH_LOD1::ApplyColors` | 65.79% |
| `0x10006fa0` | `SAIL_MESH_LOD1::ChangeColors` | 78.85% |
| `0x100070f0` | `SAIL_MESH_LOD1_LOW::Advance` | 63.69% |
| `0x10007e00` | `SAIL_MESH_LOD1_LOW::CommitVertex` | 87.50% |
| `0x1000cca8` | `??1ifstream@@UAE@XZ` | 75.00% |

Representative causes (all resolved to the same logic as `ref/`):

- ICF/folded stub names (`?Execute@Entity`, `?CreateState@Entity`,
  `??_GEntity`, `?ProcessMessage@SAIL_BASE`, `??_GSAIL`) depend on link
  survivor order; the second pass refreshed the catalogue to the names in
  the final analysis PDB (`??_GEntity` for `0x10001070` and
  `?ProcessMessage@SAIL_BASE` for `0x100010c0`), which also restored all 8
  vtables to 100% and brought Implemented to 85/85.
- `CreateEntity`/`SAIL_BASE::SAIL_BASE`: the split constructor makes
  `CreateEntity` exact; `SAIL_BASE::SAIL_BASE` still differs only in
  register allocation (`ebx` zero register, vtable-store scheduling, stack
  slot layout) and inlined constructor ordering; the reference emits the
  same field values and order.
- `SAIL::LoadResource`: 99.69%; the single differing instruction operand is
  the CRT static `filebuf::openprot` load, where the reference relocation has
  no mapped symbol (`<OFFSET6>`) against our PDB's `filebuf::openprot (DATA)`.
  Frame layout, loop structure, allocation, field order, UV overwrite quirk
  and cleanup paths all match.
- `SAIL::ProcessMessage`: 79.25%; the reference walks the message payload
  with an advancing `eax` pointer (`add eax, 4` between field loads), while
  our typed `SAIL_PAYLOAD` overlay uses fixed member offsets (no raw pointer
  arithmetic). That accounts for most remaining mismatches, plus x87/block
  placement for the type 25 / 0x102 loops and shared default `return 1`
  tail-merging. Types and semantics now match: signed 21 subcommand, `char`
  return, `memcpy` 8-byte double payload, unsigned matrix probe and 4102
  before 4101 in source order.
- `SAIL::ApplyColors` (both LODs): same three float products, conversions and
  loop; VC6 spills two intermediates on the reference, while our build folds
  the first conversion before forming the others (x87 scheduling residue).
  Loop counter is unsigned to match the reference `jb` back-edge.
- `SAIL::Realize`/`BuildVertex`/`Advance`: local x87 stack slots,
  strength-reduction and register-choice residues; constants (including
  `0.05f` ramp floor and `0.6/0.99` LOD1_LOW constants) and formulas match.
- `??1ifstream@@UAE@XZ` matches the body but its ICF/offset label differs
  because the reference's stream library sits at a different address; it is
  kept as a module FUNCTION row at `0x1000cca8`.
- `LIB-DIFF` in the toolchain fingerprint is the missing compiler-generated
  `0xc1c7b` (build 7291) module/CRT Rich entry and count differences from
  combining the original eight module TUs into four; all emitted object
  entries are `0x0b/8447` as in the reference.
