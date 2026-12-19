# SHIP - reconstruction record

Status: **IN PROGRESS** (2026-12-19, second pass: full branch/field/call
reconstruction of the large routines; reccmp closure not reached yet).
All **58/58** reccmp function rows are implemented/matched at row level
(`Implemented 100.00%`); reccmp `--nolib` Accuracy/Progress is **77.54%**;
`datacmp` **171 variables / 0 issues**; empty `verexp`; all **5 vtables
100%**; annotations lint clean and PE missed-method audit clean. The target
remains IN PROGRESS until reccmp closure. The rows below 100% are compiler
shape/scheduling residues, not unfinished branches: every module body has its
calls, fields, events and branches reconstructed (no placeholder comments,
no simplified paths).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **77.54%**, Progress **77.54%**, Implemented **100.00% (58 / 58)** |
| exact/inspected rows | 29 function rows raw 100% + all 5 vtable rows raw 100% (34 rows total); exact rows include the Entity/SHIP_BASE stubs, controls lookup, CVECTOR ctor/LengthSq, SHIP_IDF lifecycle/load index, SHIP Execute/f4, `SHIP::IsMode`, Entity/SHIP destructors, CRT `_fopen`/`__fsopen` |
| `reccmp-datacmp --all --verbose` | **171 variables, 0 issues** (all module strings, mutable globals, BSS buffers and `flt_1001E844[16]`) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `SHIP_BASE` `0x1001b0e0`, `Entity` `0x1001b10c`, `SHIP_IDF` `0x1001b21c`, `SHIP` `0x1001b338`, `SHIP_MID` `0x1001b378` |
| `.text` | accepted/analysis parity `.text 0x1658a bytes on both sides` (`build_debug_vc6.py --target SHIP`) |
| toolchain | VS6 **SP3** `C2` 12.00.**8447**, `CL` 12.00.8168, `C1`/`C1XX` 12.00.8472, `LINK` 6.00.8447 + RTM `VC98\LIB`, `/ML`; ref Rich 8 entries (module objects `0x0b/8447` x9), ours 7 entries (`0x0b/8447` x7); verdict **LIB-DIFF** (ref-only `0xc1c7b`, count diffs `0x10000` 57/56, `0xa1fe8` 92/90, `0xb20ff` 9/7, `0xc1c7b` 2/0) |
| target row | `tools/recon/targets.json` SHIP unchanged (`kind:dll`, standard `SHIP_EXPORTS`, empty cflags/libs/ldflags) |
| source layout | `sd1_source/SHIP/`: `SHIP.h` (types/interfaces/layouts), `SHIP_data.h` + `0_data.cpp` (157 module strings + BSS/mutable globals and `flt_1001E844[16]`), `a_core.cpp` (path/IDF, PLAYER helpers, factory/destructor), `a_base.cpp` (SHIP_BASE/controls/f5 helpers), `b_physics.cpp` (UpdateState/WaveMotion), `c_ship.cpp` (Init, Realize, AdvancedExecute, f5, CriticalHit, Sink, HitEffect, UpdateSails, LoadDef), `e_giants.cpp` (Move, PointMove, ProcessMessage, OnWave), `z_vec.cpp` (CVECTOR, VecDivide) |
| catalogue | `reccmp/annotations/SHIP.cpp`: 58 FUNCTION, 330 LIBRARY, 171 GLOBAL, 5 VTABLE markers; `ref_inventory --check-catalogue`: 58 module bodies, no missing module body |
| annotations lint | `tools\reccmp\annotations_lint.py reccmp\annotations\SHIP.cpp --strict` clean (exit 0) |
| `blindspots` | 396 IDA procedures; 387 annotated at start / 0 interior-only / 9 documented-unannotated, **0 blind**, **`gap-unexplained: 0` (0 with non-padding bytes)**; Ghidra 296 procedures / 275 same-start / 121 IDA-only / 0 Ghidra-only |
| structure audit | module code range `0x10001000..0x10002ce0` (first module FUNCTION to first LIBRARY `nullsub_1`): only span `0x10002bd9` (3 B padding); no `code` or `unclassified` span in range; `structure_only_strong` empty |
| `update_html.py SHIP` | wrote `reports/reccmp/SHIP.html`, `SHIP_full.html`, refreshed `reports/reccmp/index.html` |

## Inventory and layout

`python tools\recon\ref_inventory.py --target SHIP`: **417 bodies, 58 module,
330 library, 29 unknown**; export `0x100038e0` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The 58 module addresses are marked 1:1
in the catalogue. The 29 unknown bodies are interior exception/cleanup
fragments (61-byte/52-byte EH regions and 25-byte tails) plus
`0x100093a0` (a 48-byte jump table in the CRT library region) and the 8
SEH funclets `0x1001a670..0x1001a6e0`; the 9 IDA procedures are documented
in the catalogue header, the remaining fragments are inside already-marked
bodies.

Reverse-engineered layout:

- `Entity` base vtable (9 slots, `COMMON_H/entity.h`); `SHIP_BASE : Entity`
  vtable `0x1001b0e0` (11 slots; adds `SetValue`/`Set6`, overrides
  `Realize`/`ProcessMessage` with the zero-return stub at `0x100010a0`);
  `SHIP_MID : SHIP_BASE` vtable `0x1001b378` (12 slots; adds slot 11
  `OnWave(float)`, base stub `0x10003a50`); `SHIP : SHIP_MID` final vtable
  `0x1001b338` (16 slots: destructor, Init, Execute, Realize, f4, f5,
  ProcessMessage, base LoadState/CreateState/SetValue/Set6, Move, PointMove,
  WaveMotion, Sink, slot 11 `OnWave`). Object size `0x26EA0`.
- Folded-name catalogue note: after the header/type fixes, our PDB keeps
  `Entity::f4` at the zero-ret8 stub and `Entity::ProcessMessage` at the
  zero-ret4 stub; catalogue markers `0x10001050` and `0x10001080` therefore
  use those actual PDB names (the reference addresses/bodies are still the
  ret8/ret4 stubs). Do not "fix" ICF names in `entity.h`: the linker picks
  one public name per folded COMDAT body.
- `SHIP_IDF` vtable `0x1001b21c` (2 slots: scalar deleting destructor,
  `Open`), size `0x222C0` (header at `SHIP+0x4AE0`; 32-field inline record
  + 32-entry cache + file name/offsets/query fields).
- `SHIP_STATE` is the `0xD8` block at `SHIP+0x158`: flags `+0x00`, enemy id
  `+0x04`, dynamics constants `+0x08..+0x1C`, accumulator `+0x20`,
  position/angles/velocity/angular velocity `+0x24..+0x53`, sail ratio
  `+0x54`, heading/steer `+0x58/+0x5C`, two double remainders
  `+0x60/+0x68`, sail level `+0x70`, cargo capacity `+0x74`, target
  `+0x88..+0x93`, entity id `+0x94`, names `+0x98`/`+0xB8`.
- `SHIP_BASE` exposes `m_unk_28` at `+0x028` (the entity level used when
  spawning def entries) and keeps `m_40` at `+0x040`.
- `SHIP_PLAYER_SHIP` uses `m_name[0x20]` at `+0x60`, `m_554` at `+0x80`,
  and 8 bytes of padding before `m_goods[128]` at `+0x8C` (preserves the
  reference `PLAYER+0x534..+0x55F` layout; Move reads `m_ship.m_name[0]`
  and `m_ship.m_554`).
- `SHIP` tail fields: wave samples `m_waveSamples[20]` at `0x26DA4`,
  `m_26DF4/8/C` at `0x26DF4..`, API pointers at `0x26E00/04/08/0C`, model
  id at `0x26E1C`, 32 tracked item ids at `0x26E20`.
- `PLAYER` mirrors `CORE_PLAYER`: date at `+0xB0..+0x10B`, profile at
  `+0x178..+0x4AF`, ship data `+0x4D4..+0x7C3` (model string at `+0x4F8`,
  hull max/cur/ratio `+0x518/+0x51C/+0x520`, crew max/cur/ratio
  `+0x524/+0x52C/+0x530`, goods `+0x560[128]`), rig at `+0x7EC..+0x83B`,
  block stats/level/flags at `+0x83C..+0x867`, slots at `+0xA40[6]`.
- `SHIP_ENTITY` world object model: position is the matrix translation
  `+0xB4/+0xB8/+0xBC`, orientation/axis `+0x104..+0x10C`, dimensions
  `+0x110..+0x124`, radius `+0x134`, fall/destination block
  `+0x140..+0x154`.
- Engine interfaces are local typed virtual classes in `SHIP.h` using the
  exact vtable offsets (API slots `0x14/0x8C/0xA0/0xA4/0xA8/0xAC/0xB4/0xB8/0xBC/0xF0/0xF8/0x144/0x148/0x154`,
  service2 `0x18/0x4C/0x50/0x54/0x64/0x7C/0x80/0x94`, service3
  `0x04/0x0C/0x34`, coordinator `0x2C/0x34/0x38`). `SHIP_MESH_RESULT`
  models `m_vertexCount` at `+0x08` and `m_count` at `+0x0C`.
- Local typed containers used by the restored routines: `SHIP_DATE_PAYLOAD`
  (`e_giants.cpp`, message 0x668 date payload), `SHIP_COLLISION_RECORD`,
  `SHIP_ROT_AXES` and geometry helpers (`e_giants.cpp`, OnWave/Move),
  `SHIP_ITEM_QUERY` (`c_ship.cpp`, AdvancedExecute 0x15 query payload).
  All are local typed structs/helpers; no raw pointer arithmetic or
  type-punning is used.

## Restored in pass 2 (logic, not cosmetic)

- **SHIP::Move (0x100051A0)**: restored the full normal sailing path:
  default wind (0,0,0.7) + coordinator wind lookup, saved-state copy and
  `UpdateState`, flag/steering update, 20-sample wake fan + 5-sample
  transverse raycast grid (`m_service2->s32`, `m_waveSamples`,
  `m_26DF4/8/C`), ship-class avoidance range table (`m_ship.m_554`),
  same-team/different-team avoidance branches (`flags & 8`, `& 0x20`,
  neither), raycasts/two-point avoidance/lateral steering/navigator
  requests/near-enemy steering, ship-vs-ship loop (`s41/s43/s40`,
  predicted positions, OBB cross checks, follow/rear points, sail
  reduction), post-loop entity distance damping, sail-level/entry
  `s46(21,...,"l",...)` updates, final clamps, `WaveMotion`, and the
  outer/nested SEH try/catch blocks. Sinking branch verified (random tilt
  seeds, Y sink step, tilt updates, `s03(m_47C4,1)`, `m_47C4=-1`,
  X/Z-only translation, `pow(0.5,ftime)` damping).
- **SHIP::OnWave (0x1000D990)**: restored full OBB ship-vs-ship collision:
  rotation axes/current corner construction, ship enumeration, hull/height/
  radius gates, mass ratio, first SAT corner-in-polygon + closest-edge
  torque/response, second SAT + undo/projection/normal selection/pA torque/
  second response, speed clamp, `aShip2ship`/damage event, hull damage,
  `Sink`, angle/speed responses; plus full island/fort mesh collision:
  type ids, 10 array allocations/frees, hit triangle transform/edges/
  normals/planes, mesh vertex loop, crossing/barycentric tests, depth
  selection, `aShip2island` event, island hull damage, `Sink`, velocity/
  rotation response and final clamp. `VecDivide` is called at the triangle
  normal step as in the reference.
- **SHIP::ProcessMessage (0x10009400)**: complete dispatch tree (`>0x669`,
  `0x669`, `>0x666`, `0x666`, `0x0E`, `0x19`, `0x100`), including
  0x7E5/0xBD2/0x7E0/0x7D0/0x7D7 cases and sub-cases 0,1,2,4,5,9,10,
  0x667/0x668/0x666, full 0x19 combat/damage/critical/fall/cleanup/group/
  subtype events, full 0x0E IDF/goods/stat/ships.idf load path, full 0x100
  damage forward, and SEH try/catch with the reference log string.
  No 0x7E1 or 0xBB2 branches exist in the reference; both are default.
- **SHIP::LoadDef (0x10001E60)**: full def record types 200..206/205/210,
  missing-def throw, hierarchy level assignment, rig reset, cannon ammo
  events, sail/flag/model creation, camera/damage/watertrail/smoke setup,
  owner/parent linking, IDF close, final 0x10006 and 0x00B events; type
  203 clears copied record values after its event as in the reference.
- **SHIP::Realize (0x100040D0)**: full coordinator flag handling (8/0x80/
  0x100), playable flag sync, hull repair/plank remainder conversion, exact
  SEH range around the enemy-name copy, 200-step wave loop, 1700-ms
  `AdvancedExecute` stepping, and exact date/repair double arithmetic.
- **SHIP::AdvancedExecute (0x10004810)**: full SEH wrapper, player drift/
  hull/crew/rig force calculations, sound/orientation reset, item scan with
  SHIP_IDF, cargo weight/capacity, pickup/failure messages, tail-id
  bookkeeping, `s45(12,...)`, `Move`, rotation sound and storm angular
  inertia; event 0x15 query payload modeled as typed `SHIP_ITEM_QUERY`.
- **SHIP::UpdateState (0x10001160)** and **SHIP::WaveMotion (0x10001990)**:
  all formulas, fields, calls, branches and float/double constants
  restored/verified against asm (including the 11x11 wave grid and
  WakeXZ/force integration).
- **SHIP::PointMove (0x1000B990)**: full repeated vector/dot/acos/cleanup/
  sail/heading branches and SEH handlers restored.
- **c_ship routines**: Init (fixed speed/angSpeed zeroing and IDF dtor
  lifecycle), f5 (control/sail/break/entry event loops), HitEffect (mesh
  search/triangle nearest/event), Sink (goods keep/spawn/events), CriticalHit
  (random/crew/hull/exp/fall/cleanup/events + SEH), UpdateSails (flag/sail
  texture/entry events), CreateEntity/~SHIP (factory/dtor order).
- **a_core/a_base/z_vec**: ResolveText exact 100%; GetField/FindRecord
  rewritten as direct loops to 100%; SHIP_BASE ctor to 100%; IsMode switch
  to 100%; TakeGoods/AdvanceTime/ApplyDamage/AdvanceTimeFor retained with
  their implemented logic; FindDelimiter structured without goto/LABEL_*.

## Residues (compiler shape/scheduling, not missing logic)

All calls, virtual slots, event arguments, fields and branches above are
present in our source. The following rows still differ from the reference
because VC6's local-temp/stack layout, x87 spill scheduling or register
choice differs; they are recorded here as honest reccmp shape residues, not
as an excuse to omit logic.

| ref address | row | similarity | residue evidence |
|---|---:|---:|---|
| 0x10001160 | SHIP::UpdateState | 34.98% | all formulas/calls/fields match asm; reference keeps a 0x1F0-byte frame of inlined vector/temp copies while our clean expression form uses fewer temporaries, so stack offsets/order differ |
| 0x10001990 | SHIP::WaveMotion | 52.65% | full 11x11 grid/physics; local temp/stack layout and some x87 spill order differ |
| 0x10001e60 | SHIP::LoadDef | 48.75% | all record types/branches/events/fields present; reference's inlined IDF/entity locals and register layout differ |
| 0x10002c20 | SHIP_FindDelimiter | 42.36% | semantics complete; reference uses a goto/LABEL match path and mutates search pointers; our structured flag-based loops differ in branch/register shape |
| 0x10002dd0 | SHIP_PATH::ResolveIni | 52.14% | full substitution/INI loop/copy logic; reference inlines helper null checks/stack locals; branch/stack shape differs |
| 0x10002fd0 | SHIP_IDF scalar deleting destructor | 37.50% | body matches destructor semantics, but compiler emits a call to out-of-line `~SHIP_IDF` instead of duplicating it; inline header destructor makes this row 100% but drops `~SHIP` from 87.80% to 58.51% because ~SHIP should call the out-of-line destructor (`0x10003050`), so out-of-line was kept |
| 0x10003620 | PLAYER::AdvanceTime | 53.40% | calendar/rank/reputation logic present; VC6 peeled/constant-folded the first 3000*1.92 loop step and reordered the reputation branch layout vs reference |
| 0x10003780 | PLAYER::ApplyDamage | 62.34% | all hull/crew/type-2/clamp/ratio/return branches present; source-shape/register/order differ |
| 0x100038e0 | CreateEntity | 39.15% | `new SHIP()` expands all constructor fields; inlined constructor store order/register allocation differs from reference's `operator new`/ctor sequence |
| 0x10003bc0 | SHIP::Init | 59.50% | all service/path/goods/field/event logic present; inlined API calls/object init ordering and stack shape differ |
| 0x100040d0 | SHIP::Realize | 65.60% | all coordinator/repair/loop/SEH logic present; x87/local temp/register layout differs |
| 0x10004810 | SHIP::AdvancedExecute | 38.58% | all player/item/IDF/Move/storm logic + SEH present; reference manual ctor/dtor and stack/register shape differ |
| 0x100051a0 | SHIP::Move | 28.85% | full normal path + sinking branch + nested SEH present; inlined geometry/raycast locals and stack/register scheduling differ (row size 16.8KB vs our clean structured form) |
| 0x10009400 | SHIP::ProcessMessage | 6.88% | complete dispatch/event/combat/load tree + SEH present; reference uses a sequential payload pointer, a ~0x44A3C stack frame and many copied temporaries; our typed payload indexing/source shape produces a different 0x445B8-frame sequence. No missing message cases |
| 0x1000b6f0 | SHIP::f5 | 44.39% | full control/sail/break/entry loops and event arguments present; loop/local stack shape differs |
| 0x1000b990 | SHIP::PointMove | 32.60% | full repeated vector/dot/heading/cleanup branches + SEH present; local arithmetic/scheduling differs |
| 0x1000cb70 | SHIP::HitEffect | 51.43% | full mesh search/triangle nearest/event payload present; float stack scheduling/arithmetic order differs |
| 0x1000cfc0 | SHIP::Sink | 65.45% | goods keep/spawn/item/event loops present; stack/loop layout differs |
| 0x1000d290 | SHIP::CriticalHit | 64.15% | full random/crew/hull/exp/fall/cleanup/events + SEH present; rand argument evaluation/x87 spill/register shape differs |
| 0x1000d7e0 | SHIP::UpdateSails | 53.70% | full flag/sail texture/entry events present; register/field shape differs |
| 0x1000d990 | SHIP::OnWave | 22.65% | full OBB SAT/response and island mesh collision logic present; reference inlines all geometry/allocations into one 10.6KB body, our structured helpers/stack shape differ |
| 0x10010330 | VecDivide | 33.33% | exact three-division math; reference copies via a stack CVECTOR temp, our direct component stores use different stack/register shape |
| 0x10010de5 | _srand | 66.67% | CRT static helper; relocation target differs (`<OFFSET1>` vs module seed global), not game logic |
| 0x10002cf0 | SHIP_PATH::SHIP_PATH | 88.77% | full strcat/strcpy/sprintf logic; reference optimizes literal backslash append differently |
| 0x100030c0 | SHIP_IDF::Open | 94.44% | full handle/read/index/name/cache logic; compiler branch layout around null-handle return differs |
| 0x100032c0 | SHIP_IDF::LoadRecord | 97.48% | full cache/read logic; cache-slot register/order differs |
| 0x10003590 | PLAYER::TakeGoods | 81.13% | loop/null/range/goods branches present; register/loop shape differs |
| 0x10003810 | PLAYER::AdvanceTimeFor | 90.67% | child-search loop/branch layout differs; logic complete |
| 0x10003aa0 | SHIP::~SHIP | 87.80% | full free/s37/event/s03/delete/member/base order; branch/register layout minor difference |

No byte patches, dummy variables, artificial volatility, inline assembly,
pragmas or raw pointer arithmetic were used. All source files compile with
the SP3 toolchain and the accepted/analysis `.text` sizes are identical
(`0x1658a`).
