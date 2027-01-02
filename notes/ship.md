# SHIP - reconstruction record

Status: **IN PROGRESS** (reccmp closure not reached yet).

Canonical owner ABI: `SHIP`, `SHIP_MID` and `SHIP_STATE` are declared in the
shared header `COMMON_H/ship_entity.h`; `SHIP/SHIP.h` includes it after the
module include/CVECTOR block and keeps only module-local helpers and globals.
`TOUCH`, `NAVIGATOR` and `RANSACK` include `ship_entity.h` and consume `SHIP *`
directly, with `TOUCH` reading `m_state.m_pos` and `NAVIGATOR` using canonical
`m_matrix.m[12/14]`, `m_state.m_speed`, `m_boundsA/B` and `m_owner`. The
declaration-only entity view in `COMMON_H/game_views.h` was removed;
`SHIP::Sink` is `void` per the reference ABI (`?Sink@SHIP@@UAEXPAVPLAYER@@@Z`).

All **59/59** reccmp
function rows are implemented/matched at row level (`Implemented 100.00%`);
reccmp `--nolib` Accuracy/Progress is **96.223783%** (raw 96.180324%;
52 function rows raw 100%, 7 raw / 6 effective below 100%); `datacmp` **26
variables / 0 issues**; empty `verexp`; all
**5 vtables 100%**; annotations lint clean and PE missed-method audit clean.
The target remains IN PROGRESS until reccmp closure. The rows below 100% are
compiler shape/scheduling residues, not unfinished branches: every module
body has its calls, fields, events and branches reconstructed (no
placeholder comments, no simplified paths).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **96.223783%** (raw 96.180324%), Progress **96.223783%**, Implemented **100.00% (59 / 59)** |
| exact/inspected rows | 52 / 59 function rows raw 100% + all 5 vtable rows raw 100%; `SHIP::AdvancedExecute` is effective-matched at 97.44% raw, so 7 raw / 6 effective rows are below 100%; `SHIP::Update`, `CreateEntity` (0x100038e0) and the split-out-of-line `SHIP::SHIP` constructor (0x10003900) are raw 100%; exact rows include the folded Entity/GAME_ENTITY stubs, controls lookup, CVECTOR::Set/LengthSq, IDF lifecycle/load record/Open and scalar deleting destructor, VecDivide, `SHIP::Init`, `SHIP::f2`, `SHIP::Execute`, `SHIP::IsMode`, `SHIP::CriticalHit`, `SHIP::Sink`, PLAYER::UpdateExperienceFor, PLAYER::ApplyDamage, Entity/SHIP destructors, CRT `_fopen`/`__fsopen`/`_srand` |
| `reccmp-datacmp --all --verbose` | **26 variables, 0 issues** (the 172 module string literals are catalogued as `STRING` markers; the compared globals are the 26 `GLOBAL` variables: mutable/BSS globals, the three INI `g_iniHashDelimiter` arrays, `flt_1001E844[16]` and the `_TI1H`/`_TI2PAD` RTTI throw-info globals) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `GAME_ENTITY` `0x1001b0e0`, `Entity` `0x1001b10c`, `IDF` `0x1001b21c`, `SHIP` `0x1001b338`, `SHIP_MID` `0x1001b378` |
| `.text` | accepted/analysis parity `.text 0x1916a bytes on both sides` (`build_debug_vc6.py --target SHIP --skip-build`) |
| toolchain | VS6 **SP3** `C2` 12.00.**8447**, `CL` 12.00.8168, `C1`/`C1XX` 12.00.8472, `LINK` 6.00.8447 + RTM `VC98\LIB`, `/ML`; ref Rich 8 entries (module objects `0x0b/8447` x9), ours 7 entries (`0x0b/8447` x9); verdict **LIB-DIFF** (ref-only `0xc1c7b`, count diffs `0x10000` 57/56, `0xa1fe8` 92/90, `0xc1c7b` 2/0) |
| target row | `tools/recon/targets.json` SHIP cflags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (disables `/O2`'s `/Gf` string pooling so the `"\\"` literal takes C2's known-length `strcat` path), with `file_cflags` `z_vec.cpp: ["/Ob2"]` for the inline scalar-deleting-destructor copy; libs/ldflags empty |
| source layout | `sd1_source/SHIP/`: `SHIP.h` (types/interfaces/layouts), `0_data.cpp` (BSS/mutable globals and `flt_1001E844[16]`; module strings are direct literals at use sites), `a_core.cpp` (path/IDF load/query, PLAYER helpers, factory/out-of-line SHIP constructor/destructor), `a_base.cpp` (GAME_ENTITY/controls helpers), `b_physics.cpp` (UpdateState/WaveMotion), `c_ship.cpp` (Init, Execute, AdvancedExecute, ProcessMessage, CriticalHit, Sink, HitEffect, UpdateSails, LoadDef), `e_giants.cpp` (Move), `e_giants_nav.cpp` (PointMove, OnWave), `z_process.cpp` (ProcessMessage(BYTE*)), `z_vec.cpp` (CVECTOR, VecDivide, out-of-line IDF constructor/destructor) |
| catalogue | `reccmp/annotations/SHIP.cpp`: 59 FUNCTION, 330 LIBRARY, 26 GLOBAL, 172 STRING, 5 VTABLE markers (the 172 module strings and the `.def` literal at `0x1001d0c8` are STRING markers; the duplicate unused `g_strDefExtension` global was removed); the `_TI1H` RTTI throw-info global (`0x1001bb40`, IDA `__TI1H`) is catalogued like the sibling `_TI2PAD` marker, which resolves the `throw 0` operand in `SHIP::Execute`; `ref_inventory --check-catalogue`: 416 bodies, 58 module, 330 library, 28 unknown (CreateEntity's 355-byte IDA procedure includes the separate out-of-line `SHIP::SHIP` constructor at 0x10003900, now marked separately in reccmp), no missing module body |
| annotations lint | `tools\reccmp\annotations_lint.py reccmp\annotations\SHIP.cpp --strict` clean (exit 0) |
| `blindspots` | 396 IDA procedures; 387 annotated at start / 0 interior-only / 9 documented-unannotated, **0 blind**, **`gap-unexplained: 0` (0 with non-padding bytes)**; Ghidra 296 procedures / 275 same-start / 121 IDA-only / 0 Ghidra-only |
| structure audit | module code range `0x10001000..0x10002ce0` (first module FUNCTION to first LIBRARY `nullsub_1`): only span `0x10002bd9` (3 B padding); no `code` or `unclassified` span in range; `structure_only_strong` empty |
| `update_html.py SHIP` | wrote `reports/reccmp/SHIP.html`, `SHIP_full.html`, refreshed `reports/reccmp/index.html` |

## Inventory and layout

`python tools\recon\ref_inventory.py --target SHIP`: **416 bodies, 58 module,
330 library, 28 unknown**; export `0x100038e0` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The 58 module addresses are marked 1:1
in the catalogue. The 28 unknown bodies are interior exception/cleanup
fragments (61-byte/52-byte EH regions and 25-byte tails), a 48-byte jump
table in the CRT library region, and the SEH funclets
`0x1001a670..0x1001a6e0`; the 9 IDA procedures are documented in the
catalogue header, the remaining fragments are inside already-marked bodies.

Reverse-engineered layout:

- `Entity` base vtable (9 slots, `COMMON_H/entity.h`); `GAME_ENTITY : Entity`
  vtable `0x1001b0e0` (11 slots; adds `SetValue`/`SetAllValues`, overrides
  `Realize`/`ProcessMessage` with the zero-return stub at `0x100010a0`);
  `SHIP_MID : GAME_ENTITY` vtable `0x1001b378` (12 slots; adds slot 11
  `OnWave(float)`, base stub `0x10003a50`); `SHIP : SHIP_MID` final vtable
  `0x1001b338` (16 slots: destructor, Init, Execute, Realize,
  ProcessMessage(dword, dword, dword), ProcessMessage(unsigned char *), base
  LoadState/CreateState/SetValue/SetAllValues, Move, PointMove,
  WaveMotion, Sink, slot 11 `OnWave`). Object size `0x26EA0`.
- Folded-name catalogue note: the current catalogue markers on the folded
  stubs (`reccmp/annotations/SHIP.cpp`) are
  `?CreateState@Entity@@UAEKKK@Z` at `0x10001050`,
  `?ProcessMessage@Entity@@UAEJKKK@Z` (`0x10001060`),
  `?Init@Entity@@UAEHPAX@Z` (`0x10001070`),
  `?LoadState@Entity@@UAEKK@Z` (`0x10001080`),
  `?Init@GAME_ENTITY@@UAEHPAX@Z` (`0x10001090`),
  `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z` (`0x100010a0`),
  `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`0x100010b0`),
  `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`0x10001100`),
  `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`0x10001120`),
  `??_ESHIP_MID@@UAEPAXI@Z` (`0x10003a60`) and
  `??_ESHIP@@UAEPAXI@Z` (`0x10003a80`). Catalogue markers use these current
  PDB names; the reference addresses and bodies are still the ret8/ret4 zero
  stubs and scalar destructor. Do not "fix" ICF names in `entity.h`: the
  linker picks one public name per folded COMDAT body and the selection
  shifts with header/source changes; re-check PDB publics after a rebuild.
- `IDF` vtable `0x1001b21c` (2 slots: scalar deleting destructor,
  `Open`), size `0x222C0` (header at `SHIP+0x4AE0`; 32-field inline record
  + 32-entry cache + file name/offsets/query fields).
- `SHIP_STATE` is the `0xD8` block at `SHIP+0x158`: flags `+0x00`, enemy id
  `+0x04`, dynamics constants `+0x08..+0x1C`, accumulator `+0x20`,
  position/angles/velocity/angular velocity `+0x24..+0x53`, sail ratio
  `+0x54`, heading/steer `+0x58/+0x5C`, two double remainders
  `+0x60/+0x68`, sail level `+0x70`, cargo capacity `+0x74`, sink angular
  velocity `CVECTOR m_sinkAngVel` at `+0x7C..+0x87`, target `+0x88..+0x93`,
  entity id `+0x94`, names `+0x98`/`+0xB8`.
- `GAME_ENTITY` exposes `m_unk_28` at `+0x028` (the entity level used when
  spawning def entries) and keeps `m_40` at `+0x040`.
- `PLAYER_SHIP` uses `m_name[0x20]` at `+0x60`, `m_554` at `+0x80`,
  and 8 bytes of padding before `m_goods[128]` at `+0x8C` (preserves the
  reference `PLAYER+0x534..+0x55F` layout; Move reads `m_ship.m_name[0]`
  and `m_ship.m_554`).
- `SHIP` tail fields: wave samples `m_waveSamples[20]` at `0x26DA4`,
  `m_26DF4/8/C` at `0x26DF4..`, API pointers at `0x26E00/04/08/0C`, model
  id at `0x26E1C`, 32 tracked item ids at `0x26E20`.
- `PLAYER`/`CVECTOR` definitions are shared in `COMMON_H/player_types.h` and
  `COMMON_H/cvector.h`; `SHIP` keeps the reference out-of-line
  `CVECTOR::CVECTOR(float,float,float)` and `LengthSq` definitions in
  `z_vec.cpp` (`CVECTOR_OUT_OF_LINE`).
- `PLAYER` mirrors `CORE_PLAYER`: date at `+0xB0..+0x10B`, profile at
  `+0x178..+0x4AF`, ship data `+0x4D4..+0x7C3` (model string at `+0x4F8`,
  hull max/cur/ratio `+0x518/+0x51C/+0x520`, crew max/cur/ratio
  `+0x524/+0x52C/+0x530`, goods `+0x560[128]`), rig at `+0x7EC..+0x83B`,
  block stats/level/flags at `+0x83C..+0x867`, slots at `+0xA40[6]`.
- Entity views use the canonical `GAME_ENTITY` layout: the local
  `SHIP_ENTITY` and `SHIP_PLAYER_HOLDER` structs are removed from `SHIP.h`;
  `SHIP/c_ship.cpp`, `SHIP/e_giants_nav.cpp` and `SHIP/z_process.cpp` view
  engine entities as `GAME_ENTITY` with `m_id` (`+0x04`), `m_flags` (`+0x0C`),
  `m_handle` (`+0x10`), `m_refId` (`+0x20`), `m_level` (`+0x28`, the damage
  definition base), `m_linkId` (`+0x34`), `m_owner` (`+0x50`), `m_matrix`
  (`+0x84`), `m_angles` (`+0x104`), `m_boundsA`/`m_boundsB` (`+0x110`/`+0x11C`),
  `unk_128` (`+0x128`), `m_radius` (`+0x134`), `m_pos` (`+0x140`) and
  `m_dir` (`+0x14C`). The `SHIP` class handle fields (`m_damageHandle`,
  `m_watertrailHandle`, `m_smokeHandle`, `m_alphablenderHandle`,
  `m_explosionHandle`, `m_shipMeshHandle`, `m_sinkSoundHandle`,
  `m_rotateSoundHandle`) and `m_modelId` are `long`; the compensating `(int)`
  casts on their API assignments are removed. The full migration preserves
  all 59/59 rows with the documented `SHIP::ProcessMessage(unsigned char *)`
  (`0x10009400`) x87 tie-break: its current matching is `0.711174` (raw),
  because VC6 emits `fld randomPos; fadd dir*80` for the
  commutative `randomPos + dir * 80.0f` components in the migrated source
  instead of `fld dir*80; fadd randomPos`. All other SHIP rows remain at their
  baseline values; the current `datacmp` is 26 variables / 0 issues, `.text`
  parity is `0x1916a` on both sides, and the accepted residue is recorded below.
- Engine interfaces are the shared `COMMON_H` interfaces (`VAPI`, `SERVICE`,
  `SOUND_API`, `COORDINATOR`, `SEA`) using the exact vtable offsets
  (`m_api` slots `0x14/0x8C/0xA0/0xA4/0xA8/0xAC/0xB4/0xB8/0xBC/0xF0/0xF8/0x144/0x148/0x154`,
  `m_renderService` slots `0x18/0x4C/0x50/0x54/0x64/0x7C/0x80/0x94`,
  `m_soundService` slots `0x04/0x0C/0x34`, coordinator `0x2C/0x34/0x38`).
  `SHIP_MESH_RESULT` models the GeometryGroup header prefix (`m_unk_00/m_unk_04`
  at `+0x00/+0x04`), `m_vertexCount` at `+0x08` and `m_triangleCount` at
  `+0x0C`; `SHIP_MESH_VERTEX` is the 40-byte `x/y/z`, normal, UV and
  diffuse/specular vertex layout.
- Local typed containers used by the restored routines: `SHIP_COLLISION_RECORD`,
  `SHIP_ROT_AXES` and geometry helpers (`e_giants.cpp`, OnWave/Move),
  `SHIP_ITEM_QUERY` (`c_ship.cpp`, AdvancedExecute 0x15 query payload).
  `SHIP_DATE_PAYLOAD` was replaced in Batch G review by the single typed
  `MESSAGE_DATE_PAYLOAD` in `SHIP/SHIP.h` (MSG_SHIP_SET_DATE pointer on
  `m_skyEvent.m_name`); `c_ship.cpp` uses `GAME_DATE` fields of `m_date`.

## Restored in pass 2 (logic, not cosmetic) (historical pass record)

- **SHIP::Move (0x100051A0)**: restored the full normal sailing path:
  default wind (0,0,0.7) + coordinator wind lookup, saved-state copy and
  `UpdateState`, flag/steering update, 20-sample wake fan + 5-sample
  transverse raycast grid (`m_renderService->TraceModel`, `m_waveSamples`,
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
  `Sink`, angle/speed responses (inline `SHIP_SubVec`/`SHIP_CrossVec`/
  `SHIP_TransformMeshVertex`, reference diff-before-edge order, and island
  `CVECTOR().Set` hit normal plus CVECTOR corrected/reflected response);
  plus full island/fort mesh collision:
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
- **SHIP::Execute (0x100040D0)**: full coordinator flag handling (8/0x80/
  0x100), playable flag sync, hull repair/plank remainder conversion, exact
  SEH range around the enemy-name copy, 200-step wave loop, 1700-ms
  `AdvancedExecute` stepping, and exact date/repair double arithmetic.
- **SHIP::AdvancedExecute (0x10004810)**: full SEH wrapper, player drift/
  hull/crew/rig force calculations, sound/orientation reset, item scan with
  IDF, cargo weight/capacity, pickup/failure messages, tail-id
  bookkeeping, `s45(12,...)`, `Move`, rotation sound and storm angular
  inertia; event 0x15 query payload modeled as typed `SHIP_ITEM_QUERY`.
- **SHIP::Update (0x10001160)** and **SHIP::WaveMotion (0x10001990)**:
  all formulas, fields, calls, branches and float/double constants
  restored/verified against asm (including the 11x11 wave grid and
  WakeXZ/force integration). Update closes at raw 100.00% with the reference
  0x1F0 frame/local hash order, const-ref dot operands and `length`/`normal`
  normalize locals in its TU, the inlined `ShipUnitVector` assignment copy
  order, the float-cast z force factor, `yawTorque` factor grouping, and the
  return outside the try block (no epilogue `fwait`).
- **SHIP::PointMove (0x1000B990)**: full repeated CVECTOR-normalized
  vector/dot/acos/cleanup/sail/heading branches and SEH handlers restored.
  The reference source shapes are recovered: `!`/`|` CVECTOR operators and
  `CVECTOR(...)` temporaries for the side/forward/delta/normalization blocks,
  `delete[] (CVECTOR *)m_waypoints` in both cleanup arms, separate steering
  clamps in each steer-sign branch, and the inline fourth-power extra-turn
  expression.
- **c_ship routines**: Init (fixed speed/angSpeed zeroing and IDF dtor
  lifecycle), ProcessMessage(dword,dword,dword) (control/sail/break/entry event loops), HitEffect (mesh
  search/triangle nearest/event), Sink (goods keep/spawn/events), CriticalHit
  (random/crew/hull/exp/fall/cleanup/events + SEH), UpdateSails (flag/sail
  texture/entry events), CreateEntity/~SHIP (factory/dtor order).
- **a_core/a_base/z_vec**: ResolveText exact 100%; GetField/FindRecord
  rewritten as direct loops to 100%; GAME_ENTITY ctor to 100%; IsMode switch
  to 100%; TakeGoods exact 100%; ApplyDamage exact 100% (void return, `switch`
  on damage type with `case 2`/`case 0` in source order); UpdateExperience
  exact 100% (in-place experience update, rank-table loop order and else-if
  skill-point branches match the CORE sibling shape); UpdateExperienceFor 100%;
  FindDelimiter matches the reference 177-byte body 100% using the shared
  FindMarker shape (`goto fail`/`goto found`, pointer post-increment match loop
  and the spilled-length tail test, which matches the sibling 100% modules).

## Pass 3 source-shape refinements (historical pass record)

- **SHIP::ProcessMessage**: source block order now follows the reference
  linear layout (`0x100`, `0x19`, `0x0E`, `0x666`, `>0x666`, `0x669`,
  `>0x669`), with the `>0x669` sub-block order `0x7D0/0x7D7`, `0x7E0`,
  `>0x7E0` and the switch case layout `10,4,0,5,1/2,9,default`; row rose
  from `6.88%` to `42.68%`.
- **SHIP::OnWave**: kept the geometry helpers out of line (inlining them
  dropped the row), and restored targeted `CVECTOR::LengthSq`/explicit
  `CVECTOR(...)` call shape; row `22.65% -> 23.66%`.
- **SHIP::Init**: uses the `m_api` member after the initial assignment and
  `CVECTOR(0.0f)` zeroing; the coordinator lookup uses the reference nested
  `m_api->GetEntity(m_api->FindEntityByName(...))` expression so the vtable
  stays in `edi` across both calls. The `m_waveDrift = CVECTOR(0.0f)`
  assignment sits after the enemy-id store, which makes VC6 schedule its
  temporary copy at the reference position and the `m_waveDrift.z` store after
  `m_state.m_enemyId`; row is now raw/effective 100.00%. `VecDivide` now copies
  through a local `CVECTOR` as in the reference, `33.33% -> 100%`.
- **PLAYER::TakeGoods (0x10003590)**: 100%. Uses the reference offset/index loop
  (`offset = 0; offset < 4096; offset += 32, ++index`) with a direct
  `m_goodsNames + offset` null test and `_strcmpi` argument, so VC6 emits the
  reference `mov eax,[ebx+0xa58]; add eax,esi; test eax,eax` sequence.
- **LOCALIZED_PATH / IDF / PLAYER helpers**: `LOCALIZED_PATH::~LOCALIZED_PATH` moved
  out of line so `delete m_path` emits the reference destructor call
  (`SHIP::~SHIP` `87.80% -> 98.80%`); `LOCALIZED_PATH::LOCALIZED_PATH` uses the
  reference literal-backslash `strcat(m_path, "\\")` form (100%); `IDF::LoadRecord`
  `97.48% -> 100%`; `PLAYER::TakeGoods` `81.13% -> 94.34%`;
  `PLAYER::UpdateExperienceFor` `90.67% -> 100%` (child-search loop rewritten
  as a bounded `for` with the null-slot guard inside, matching the reference
  `jl`/`jmp` layout); `ResolveIni` uses the canonical `void` signature,
  the `g_iniHashDelimiter1/2/3` arrays, and the shared inline
  `ExtractIniToken`/`if (marker)` source shape (`100.00%`); `UpdateState` wind-clamp branch order
  `34.98% -> 35.67%`.
- **c_ship / e_giants loops and calls**: `ProcessMessage(dword,dword,dword)`
  matches **100.00%** (slot-5 message handler; `char` sail flag switch and a
  single shared `return 1` after the break-based dispatch); `CriticalHit`
  closes at **100.00%** with a `bool`
  return (reference callers test `al`), `GAME_ENTITY::m_boundsA`/`m_boundsB`
  typed as `CVECTOR`, the reference reverse-slot `CVECTOR(float)` zeroing order via
  `CVECTOR_FLOAT_REVERSE` before the `SHIP.h` includes in `b_physics.cpp` (for
  WaveMotion's final zeroing order) and `c_ship.cpp`, and the
  reference local-slot order (`multiplier`, `tgt` declared before the entry
  loop); `LoadDef` second switch array slots and record/value shape `88.34%`; `UpdateSails` closes at **100.00%** with its canonical `void` return (`?UpdateSails@SHIP@@QAEXXZ`; the single reference caller ignores the leftover EAX loop counter, and the fake `int` return was adding the extra reload); `WaveMotion` closes to raw/effective 100.00% after reconstructing the `CVECTOR m_box` length via `~m_box`, the `CVECTOR` torque local and the reference local declaration/symbol-hash layout (the latter also matching the 0x78 frame and every stack slot).
- `annotations/SHIP.cpp` folded markers were remapped to the final PDB
  symbol names above, restoring `Implemented 100% (59/59)` and `5/5` vtables 100%.

## Residues (compiler shape/scheduling, not missing logic)

All calls, virtual slots, event arguments, fields and branches above are
present in our source. The following rows still differ from the reference
because VC6's local-temp/stack layout, x87 spill scheduling or register
choice differs; they are recorded here as honest reccmp shape residues, not
as an excuse to omit logic.

| ref address | row | similarity | residue evidence |
|---|---:|---:|---|
| 0x10001e60 | SHIP::LoadDef | 93.37% | all record types/branches/events/fields present; aligned frame layout (typeName/cannonType `[esp+0x10]`, assignedCount/defRecordIndex/entryIndex `[esp+0x14]`, player `[esp+0x18]`), link-value copy store/compare reload via `records[defRecordIndex].m_type` (alias-safe reload, `.f` union copies), `memset` link zeroing, explicit 205/default typeName cases, UpdateSails-style `nation` branch with `GetField` tail-merge, and `.def` STRING annotation. Remaining diff: case-202 sailBase spilling (reference keeps sailBase in `edi` and spills firstTex/secondTex), link-copy load/store scheduling, and case-203 vs case-200 shared GetBounds/memset tail placement |
| 0x10004810 | SHIP::AdvancedExecute | 97.44% | all player/item/IDF/Move/storm logic + SEH present; named/temp stack slots match the reference (79 slots, 151 refs, frame 0x22404) and the item CVECTOR length order matches via the guarded `(x*x + y*y) + z*z` form; remaining 15 instructions are a C2 register-allocation tie under `/Ow` in the pickup success path (vtable/position pointer and `sprintf` argument registers use eax/edx swapped), not missing logic. Compiler evidence: `c2/regalloc/select_local_register.c` rotates `g_local_rotation_cursor`; compiling this TU with `/Ow-` aligns the pickup registers exactly but changes 12 other instructions (the capacity `imul` folds the `amount` load, the add-goods path reloads `amount`, and branch displacements shift), confirming the tie is `/Ow` allocation ordering rather than a missing statement. A function-scoped `#pragma optimize("aw", off)` clears both alias bits for only this method (all other c_ship functions stay byte-identical): the pickup success path then matches the reference registers exactly, while the capacity `imul` and add-goods `amount` reload plus shifted branches remain (reccmp raw 97.87%, effective lost, Accuracy 94.84%), so the pragma was reverted and the residue stays on the reference `/Ow` flags. Equivalent source-shape probes (casts, condition polarity, loop/increment forms, declaration order, inline helpers, pointer/array spellings, struct payload layout) all emit the same instructions and keep the same register choice. Additional C2 check: under `/Ow` the address-taken `amount` stays in ECX across the `m_tailIds` clear loop, whereas `optimize("aw", off)` conservatively reloads `amount` after that loop and lands the pickup block's `select_local_register` cursor at EAX; the reference combines ECX-held `amount` with the EAX pickup rotation, and scalar/union query layouts, inverted branches, local type/register/initializer variants, and neutral expression rewrites leave both unchanged. Independent verification: the full 585-instruction mnemonic sequence matches the reference and every machine byte outside the pickup-success block is identical; the remaining 15 reccmp-unmatched reference lines are the eax/ecx/edx rotation in that block. Public-header return/member types, local names, CVECTOR helper/constructor spellings, `/Ob2`, `/Oa`, `/G4`..`/G6`, and `/Oy-` either leave the prefix bytes and register choice unchanged or alter the matched prefix, leaving no legal source shape that shifts C2's local-rotation cursor under the reference flags. Runtime C2 trace confirmation: under the reference flags the third local selection at line 487 (`holdMsg` load into `eax`) advances the rotation cursor from `eax` to `ecx`, and no `select_local_register` call occurs before line 505; the reference block requires the cursor on `eax` at line 505. Under `/Ow-` C2 inserts an extra local selection at line 502 (the conservative `amount` reload) that advances the cursor to `eax` and aligns the pickup block exactly, but that load is an extra machine instruction and the capacity check also folds `amount`; thus the reference combines `/Ow` code shape with one additional local-selection rotation that has no emitted instruction. Additional probes of interface/header parameter and return types, member field types, inline helper wrappers, cast syntax/implicit casts, call argument forms, declaration splits/moves and adjacent statement swaps either emit byte-identical baseline code or change the outside-block prefix; no clean source form reproduces the extra rotation. Follow-up probes of the line-502 pointer/alias/qualifier forms, alternate tail-slot and clear loops, goods-name address spellings, flag-condition spellings and no-op/cast statements either emit the byte-identical baseline (with the same cursor state) or add instructions, confirming the residue is a C2 global-vs-local register-selection difference rather than a missing tuple. Naming recheck: `ref/MODULES/SHIP.dll` contains the canonical trace string `SHIP::AdvancedExecute(DWORD dtime)` at `0x1001b25c` (single occurrence), so the function and `dtime` parameter names remain canonical. Re-verified 2026-12-27 against `ref/rea/ida/SHIP/asm/10004810.asm` and the canonical report: functional identity is complete and the 17 differing bytes are confined to the pickup-success register rotation (`0x743..0x7AE`); fresh C2 probes of line-492/line-502 expression forms, declaration scopes, inline accessor/helper wrappers, commutative operands, function-scoped pragma and compiler-flag sweeps either reproduce the same 17-byte block or alter bytes/length outside it. |
| 0x100051a0 | SHIP::Move | 35.61% | full normal path + sinking branch + nested SEH present; restored the reference CVECTOR source shapes (CVECTOR_CONST_REF_DOT in this TU, CVECTOR diff/normalize/dot/cross expressions in the wake fan, enemy steering and ship-ship follow branches, inline CVECTOR temporaries, copy-initialized CVECTOR locals, and the reference `if/else` structure without an early return). Code/instruction count now tracks the reference per region; the remaining diff is VC6 stack-slot layout/offset ordering (frame 0x1100 vs reference 0x1078) and the resulting branch-displacement/register-state differences, not missing paths or handlers |
| 0x10009400 | SHIP::ProcessMessage | 71.12% | rewritten with canonical `GAME_ENTITY` entity views in `z_process.cpp` for `MESSAGE_HEAD head` + sequential `SHIP_MESSAGE_CURSOR` payload reads, `switch ((int)head.type)` signed dispatch tree, reference `0x44a4c` frame (ref `0x44a3c`, diff `0x10`) with hash-ordered top locals, inline `CVECTOR(float,float,float)` in this TU, CVECTOR arithmetic in the 0x19/7D0 paths, `memset` on `m_pos`/`m_dir` and `GAME_ENTITY::m_boundsA`/`m_boundsB` copies. The accepted x87 tie-break emits `fld randomPos; fadd dir*80` for the commutative `randomPos + dir * 80.0f` components instead of the pre-migration `fld dir*80; fadd randomPos`, changing the matched reference count `1160 -> 1157` (loses `0x1000B108`/`0x1000B11A`/`0x1000B12C` `fmul 80.0` and `0x1000B1A4` `fstp`, gains `0x1000B084` `fld`); the remaining diff is inner-scope/C2 temp slot layout, return-block placement and jump offsets |
| 0x1000b990 | SHIP::PointMove | 52.90% | normalized instruction stream matches the 1000 reference instructions except the spilled `dot` store, one nextDir operand-order tie and one final-else cur-pointer temp store, with frame 0x400 matching the reference; all blocks, calls, CVECTOR temporaries, cleanup `delete[]` shapes, steering clamps and tail arithmetic are present. The row rose from 49.07% by restoring the reference source shapes: double `0.0` literals in the float comparisons, inline `dotDir` in the sailState expression, direct waypoint ordering in the cur/next distance block, reference `waypoint`/`pos`/`nextPos` references with `CVECTOR(...)` construction in the turnDir else and final update blocks, and the final block's two same-address waypoint references. Remaining residue is VC6 `/Od` local name-hash/stack-slot layout (the reference explicit/intermediate local layout and `$T` slot order differ), the three instruction ties above, and branch-offset effects; no missing logic, calls, fields or handlers. |
| 0x1000cb70 | SHIP::HitEffect | 92.41% | full mesh search/triangle nearest/event payload present; `forced` is a `char` parameter (`?HitEffect@SHIP@@QAEXMMMD@Z`, byte test) and the reference keeps `this` in EBP, matching the target frame/register/prologue; typed `meshVertices` access in the search loop, worldPosY statement accumulation and the delta declaration order match the reference loop/final stack slots, inner Y/Z centroid `fadd` order and worldPosY multiply order. Remaining diffs are VC6 x87 scheduling/order residue: delta evaluation emits y/x swapped under the slot-colouring order, the lx first `faddp` placement relative to SetAnimIndex argument setup differs, one final `sub esp,8` is scheduled later, and `cosAngle` stays in an x87 register instead of spilling/reloading as a float temp. |
| 0x1000d990 | SHIP::OnWave | 31.79% | full OBB SAT/response and island mesh collision logic present; restored the reference `CVECTOR().Set` normalization shape and inline edge-length denominator in both SAT loops, ternary corner-next indices, the reference-style first corner-in-polygon loop, `.z+.y+.x` edge/inverse-length and forward-dot operand order, and removed the GetTrack output pointer pre-zeroing; remaining diff is the inline rotation-axis/bounds helpers, local stack-slot density/offset ordering and named CVECTOR temporary shapes |

`CreateEntity` (`0x100038e0`) and the out-of-line `SHIP::SHIP` constructor
(`0x10003900`) are both raw 100%; the constructor body was moved out of the
class header into `a_core.cpp` (non-inline) so VC6 emits the reference's
`operator new` + tail-jump factory sequence, and its `m_state.m_sinkAngVel`
is a `CVECTOR` initialized with `CVECTOR(0.0f)`.

No byte patches, dummy variables, artificial volatility, inline assembly,
pragmas or raw pointer arithmetic were used. All source files compile with
the SP3 toolchain and the accepted/analysis `.text` sizes are identical
(`0x18ffa`).

`IDF::scalar deleting destructor` (`0x10002fd0`, `??_GIDF@@UAEPAXI@Z`) and `IDF::~IDF`
(0x10003050) are both 100%: the out-of-line constructor/destructor live in
`z_vec.cpp` compiled with `/Ob2`, which makes VC6 emit the scalar deleting
destructor with an inlined copy of the destructor body while every call site
still calls the standalone `~IDF` (`??1IDF@@UAE@XZ`). Current folded stub
markers are `?CreateState@Entity@@UAEKKK@Z` (0x10001050),
`?ProcessMessage@Entity@@UAEJKKK@Z` (0x10001060),
`?Init@Entity@@UAEHPAX@Z` (0x10001070),
`?LoadState@Entity@@UAEKK@Z` (0x10001080) and
`??_ESHIP_MID@@UAEPAXI@Z` (0x10003a60), reflected in the catalogue markers;
all five vtables are 100%.

## Historical pass log (not current state)

> The dated sections below are pass records from 2026-12-20..2026-12-31.
> Their measurements, file sizes and pass numbers are historical; the current
> state is the Numbers/Inventory/Residues sections above (Accuracy
> 96.223783%, 59/59, 7 raw / 6 effective below 100%, datacmp 26/0, `.text`
> 0x1916a, catalogue 59 FUNCTION / 330 LIBRARY / 26 GLOBAL / 172 STRING /
> 5 VTABLE).

## Duplicate CRT seed global removed (2026-12-20)

The source already called the real CRT `srand`/`rand`, but also defined an unused module `dword_1001D854 = 1` at the reference's CRT `_holdrand` address. The declaration/definition were removed (`SHIP.h`, `0_data.cpp`), and the stale `GLOBAL: SHIP 0x1001d854` marker was removed because `0x1001d854` is CRT `_holdrand`, not a module symbol; with both sides resolving the operand as `<OFFSET1>`, `_srand` is now 100%. `datacmp` is 170 variables / 0 issues and `verexp` empty. `reccmp` is 58/58 Implemented, Accuracy/Progress **81.67%**, 5/5 vtables 100%, `.text` parity `0x164ba`. Rich residue is `0xc1c7b`/closure counts (`0x10000 57/56`, `0xa1fe8 92/90`, `0xb20ff 9/7`).

## Live save-load fixes (2026-12-21)

Two logic mismatches in the sea-save load path were fixed and verified against
the original `backup/MODULES/SHIP.dll` with the live game:

1. `SHIP::LoadDef` `case 200` now handles `200` and `201` with the reference
   hull/model block (`LoadResourceByName`, flags `0x812` for subtype `0xDC`/
   `0xE0` else `0x81A`, alphablender `Load`/`SetMatrix`/`ComputeBounds`,
   `GetBounds`); `case 202` remains sails only. Without this the hull mesh had
   zero bounds and the camera/frustum culled it.
2. `SHIP::ProcessMessage(BYTE *)` had an early `return 1` inside the
   `msgType > 0x666` block that swallowed `0x669`, `0x7D0`/`0x7D7`, `0x7E0`,
   `0x7E5` and `0xBD2`. Removing it lets CORE's post-load `0xBD2` reach the
   cannon; the `0xBD2` handler forwards `0xBD2` to `m_cannonId`, setting
   `CANNON::m_preserveReload` so reload progress restored from the save is kept
   instead of reloading all guns and consuming 9/28/28 cannonballs on load
   (`291 -> 282`, `251 -> 223`, `262 -> 234`).

Naming recheck in `SHIP::LoadDef` (2026-12-21): the local passed as the last
long of the `lsslff` cannon link event and read as `cannonType` by CANNON was
`ammoType`; renamed to `cannonType` (matches CANNON's receiver name and the
`CANNON::AddCannon(..., long wtype, ...)` canonical trace string). The
alphablender pointer local is now `alphaBlender`, and the def-tree owner index
local is `ownerIndex`. `SHIP::ProcessMessage(BYTE *pData)` already uses the
canonical parameter name from its reference trace string.

## PLAYER::UpdateExperience functional identity and naming recheck (2026-12-25)

REA IDA at `0x10003620` (352 bytes) confirms the full body: add `delta` in
place to `m_profile.m_experience` (`+0x1D0`), derive the rank by walking the
3000-first, `*1.92f` truncated experience steps while `remainingXp > 0`,
promote `m_profile.m_rankNum` (`+0x1CC`) and set `m_levelUpPending` (`+0x88`),
compute `m_nextRank` (`+0x84`) through the 0/3000/step loop, award 5/4/3 skill
points by the `m_block.m_flags` (`+0x864`) bits, set `m_block.m_level`
(`+0x860`) with the floor at 0, and propagate half the delta to `m_parent`
(`+0x128`) until `m_profile.m_isPlayer == 1` or a null parent. The reference
instructions are identical to `CORE_PLAYER::UpdateExperience` at `0x1000E410`;
porting the CORE source shape (in-place `experience += delta`, `while (1)`
rank loop, `rankIndex == 0` first branch, else-if skill-point branches) makes
this row **100.00%** raw/effective (53.40% -> 100.00%). Naming recheck: the
canonical decorated symbol `?UpdateExperience@PLAYER@@QAEHH@Z` confirms
`int __thiscall PLAYER::UpdateExperience(int delta)`; the SHIP reference
strings mention `PLAYER` only in `SHIP::CriticalHit` trace text, not
`UpdateExperience`, so the canonical method/parameter names stay.

SHIP `reccmp --nolib`: Accuracy **92.91%**, Progress **92.91%**,
Implemented **100.00% (59 / 59)**; `datacmp` **174 variables, 0 issues**;
`verexp` empty; `vtable` **5 tables, 100%**; accepted/analysis `.text` parity
`0x16d9a` bytes on both sides. `SHIP_FindDelimiter` closes at **100.00%**
raw/effective by porting the shared `FindMarker` source shape (early
`goto fail`, pointer post-increment match loop, shared `found` block and
spilled-length tail test).

## `SHIP::SHIP` exact match (2026-12-25)

`SHIP::SHIP` (`0x10003900`) now closes at **100.00%** raw/effective. The only
remaining diff was the order of the two dead stack-temp stores emitted for
`m_state.m_sinkAngVel = CVECTOR(0.0f)`: the reference stores the temporary
fields in descending slot order (`z`, `y`, `x`), while the shared inline
`CVECTOR(float)` constructor assigns ascending (`x`, `y`, `z`). `a_core.cpp`
defines `CVECTOR_FLOAT_REVERSE` before `SHIP.h`; `cvector.h` selects the
reversed assignment order only for that translation unit (the Init TU still
matches the reference ascending order). No logic change; SHIP `reccmp --nolib`
is Accuracy **94.67%**, Progress **94.67%**, Implemented **100.00% (59 / 59)**;
`datacmp` 174 variables / 0 issues; vtables 5 tables / 100%; `.text` parity
`0x174da`.

## SHIP_VECTOR_FROM_FLOATS removal (2026-12-26)

- Removed the local `SHIP_VECTOR_FROM_FLOATS : CVECTOR` helper from
  `sd1_source/SHIP/c_ship.cpp`. `SHIP::Execute` and `SHIP::LoadDef` now assign
  the shared `CVECTOR(x, y, z)` directly at the three call sites.
- Verification: `reccmp --nolib` has no row changes (`SHIP::Execute` remains
  **99.79%**, `SHIP::LoadDef` **88.34%**); SHIP Accuracy/Progress
  **94.85% / 94.85%**, Implemented **100.00% (59 / 59)**,
  `reccmp-datacmp --all --verbose` **174 variables / 0 issues**, `.text` parity
  **0x185ca bytes on both sides**.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **11** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 11

Changed rows: `0x10001160` SHIP::Update, `0x10001990` SHIP::WaveMotion, `0x100040d0` SHIP::Execute, `0x10004810` SHIP::AdvancedExecute, `0x100051a0` SHIP::Move, `0x10009400` SHIP::ProcessMessage(unsigned char *), `0x1000b990` SHIP::PointMove, `0x1000d290` SHIP::CriticalHit (+3 more; see report).

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: SHIP: acc 96.18->96.11 (d=-0.07) rows=64->64 fc=59->59 changed=2
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x100040d0 match SHIP::Execute:1.0000->SHIP::Execute:0.9751
- 0x10009400 match SHIP::ProcessMessage(unsigned char *):0.7083->SHIP::ProcessMessage(unsigned char *):0.6935
MSG_SHIP_SET_DATE payload uses single typed `MESSAGE_DATE_PAYLOAD` (`SHIP/SHIP.h`) over the `m_skyEvent.m_name` pointer (reserved + minute/hour/day/month/year matching reference +4..+0x14); `SHIP::ProcessMessage` 0.6306 -> 0.6935 (baseline 0.7083) with Peek+Skip cursor reads, residual stack frame 0x44a20 vs reference 0x44a3c. `SHIP::Execute` uses `ShipDateValue(const GAME_DATE*)` with `&m_mainPlayer->m_date`; 0.9751 is address-encoding residue vs the old m_milliseconds view.

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **96.22%**, Progress **96.22%**, Implemented **59/59**; rows vs `baseline-batchG`: no score regression.
- `SHIP::Execute` restored to 1.0 via `GAME_DATE_TIME::SerialValue()` on `m_date.m_time` (address base +0xE4 matches the reference clock layout); `MESSAGE_DATE_PAYLOAD` in `ProcessMessage` remains the single typed date payload. `ProcessMessage` is 0.711174 (baseline 0.708333, improved, no regression).

## Array-offset cleanup H1/H2/H3 (2026-12-30)

- A26 (`COMMON_H/ship_entity.h`, `e_giants_nav.cpp`, `z_process.cpp`):
  `SHIP_ENTITY::m_waypoints` typed `CVECTOR *`; removed 14 casts and `delete[]` cast.
- A37 (`SHIP.h`, `0_data.cpp`, `z_process.cpp`, `e_giants.cpp`):
  `g_avoidRangeTable` typed `float[4][4]` (same 16-float layout); uses
  `[rangeLoopIndex][modifierIndex]` / `[weaponIndex][classOffset]`.
- A30 `SHIP::HitEffect` (`c_ship.cpp`): local inline helper `ShipMeshVertices(void *verts)`
  stays; Batch P3 replaced `unsigned short *indices` + `indices += 3` (and second-block
  `indices[3 * bestTri + k]`) with explicit pointer-to-array
  `unsigned short (*indices)[3] = reinterpret_cast<unsigned short (*)[3]>(tris)`,
  `++indices` and `(*indices)[k]` / `indices[bestTri][k]`. Function bytes/relocs and row
  0.924115 match baseline. Reverted candidates: typed `GeometryTriangleIndices *` indexing
  dropped 0.924115 -> 0.900506 (0.893761 with a loop-local `triangle` pointer);
  `indices[3 * triangleIndex + k]` dropped to 0.900506/0.903879. Build: SHIP analysis
  rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH6.
- Build: SHIP analysis rebuilt (plus ship_entity.h dependents DemoLogic, NAVIGATOR,
  PLANE, RANSACK, TARGET, TOUCH, WaterTrail); reccmp --nolib all rows unchanged
  vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_base.cpp`, `a_core.cpp`, `c_ship.cpp`, `e_giants.cpp`, `z_process.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Batch I review fixes (2026-12-31)

- `SHIP/c_ship.cpp`: goods-name file read uses `sizeof(m_goodsNames[goodsIndex])` (128-byte `char[128]` row; reference `0x10004059` pushes `0x80`); date event payload uses `sizeof(deadline)` (8-byte `double`).
- `SHIP/z_process.cpp`: date event payload uses `sizeof(m_lastDate)` (8-byte `double` member of `SHIP_ENTITY`).
- `SHIP/a_core.cpp`: IDF cache wrap uses `sizeof(m_cache) / sizeof(m_cache[0])` (32 entries, same as reference).

## P5 named constants

- Touched files: `a_core.cpp`, `c_ship.cpp`, `z_process.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Format naming

- DEF record type 201 is `SHIP_DEF_TYPE_MODEL_REY = 201`: across the 97 `.def` files / 3121 records it occurs only in 4 ship files (`Mf_Bark.def`, `Shnyava.def`, `Vasa.def`, `sloop_No_Cannon.def`; 31 records) with names `*_Rey_*.clf` (Rey/yard model). Type 206 is `SHIP_DEF_TYPE_MODEL_PATCH = 206`: `*_Patch*` records occur in both ship and island `.def` files (e.g. `_Bark.def`, `FreeIsland.def`, `costa.def`). Both spawn `"model"` entities with the existing handling (`201` joins the model mesh path, `206` sets `m_modelId`). Enum values and layout are unchanged; `m_subtype`/`m_parent` are untouched.

## Style-rule audit (SHIP)

- Tree state: branch `main`, HEAD `a46e64c0`; style-audit edits unstaged, index untouched.
- Scanner before (`%TEMP%\opencode\style-audit-before-m1.json`): candidate=19, likely_exempt=31, approved_exception=0 (r1 1, r3 1, r6 14, r7 3).
- Scanner after (`%TEMP%\opencode\style-audit-after-m1.json`): candidate=5, likely_exempt=31, approved_exception=0 (r6 3, r7 2; all 5 documented exceptions).
- Triaged: 14 fixed (r1 1, r3 1, r6 11, r7 1), 5 retained exceptions.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 1 | 1 | fixed: `ExtractIniToken` returns `const char *` with plain `source + 1`/`source` | `a_core.cpp:81,94,110`; `ResolveIni` stays 100.00% |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 1 | 1 | fixed: `TruncToDouble((int)(...))` replaces `(double)(int)(...)` | `c_ship.cpp:239`; `d_types.h:160`; reference `10004588 __ftol`/`100045a1 fild`; `SHIP::Execute` 100.00% |
| 4 asm/intrinsics | 0 | 0 | - | - |
| 5 goto | 0 | 0 | - | - |
| 6 names | 14 | 14 | fixed 11: union `f/d` -> `floatValue/dwordValue`, `ShipNormalize` `v` -> `vec`, `norm1-3` -> `toOtherNormal/headingDirection/interceptNormal`, `triP0/triP1/triEdge01..12` and `edge01..12` -> `meshTrianglePoint0/1`, `meshEdgePoint0To1/0To2/From1To2`, `triangleFirstEdge/SecondEdge/EndEdge`; exception 3: `SHIP_MESH_VERTEX::u/v`, `SHIP::f2` | `SHIP.h:64-65,128-129`; `b_physics.cpp:28`; `e_giants.cpp:507,510,520-523`; `e_giants_nav.cpp:614-618,646-652,727-744,820-824`; `a_base.cpp:69`; C1XX name-hash buckets preserved for open `SHIP::Move`/`SHIP::OnWave` |
| 7 byte-walking | 3 | 3 | fixed 1: same `ExtractIniToken` change; exception 2: `z_process.cpp:246,465` `dir * 80.0f`/`dir * 99.99f` are `CVECTOR` scalar scaling, not index strides | `COMMON_H/cvector.h`; scanner `indexed_numeric_stride` matches `pos` substring |
| 8 magic/capacity | 0 | 0 | - | - |

- Retained exceptions (all documented in `docs/style-rules-audit.md` §8.12):
  - `SHIP.h:128-129` `SHIP_MESH_VERTEX::u/v` conventional D3D texture coordinates (same class as §8.1/§8.7).
  - `a_base.cpp:69` `SHIP::f2` virtual slot PDB/catalogue name `?f2@SHIP@@UAEKK@Z` (§8.1).
  - `z_process.cpp:246,465` vector scaling (`CVECTOR::operator*(float)`/`operator+`) false positives of the lexical index-stride scanner.
- Original-engine bug references: existing #45/#348-#353 and review entries #440/#441 preserved; no new original-engine bug identified by this style-only batch.
- GOG patches: none.
- Cross-module checks: `SHIP.h` included only by SHIP sources; external modules use `COMMON_H/ship_entity.h` (unchanged). Only SHIP rebuilt.
- Mandatory checks:
  - `build.ps1 -Target SHIP`: accepted+analysis OK (`pwsh 7`).
  - `build_debug_vc6.py --target SHIP --skip-build`: `.text 0x1916a` on both sides.
  - reccmp --nolib: 59/59 implemented, Accuracy/Progress 96.223783% (reported 96.22%), all report rows equal baseline (0 row/matching/diff/recomp differences).
  - datacmp: 26 variables, 0 issues; verexp: empty; annotations lint: clean; git diff --check: clean; pytest: 177 passed; EOL: C/C++ CRLF, notes LF.
- Open questions/residues: none new; open SHIP rows are unchanged compiler residues.

## Original bug fixes (2027-01-02)

- #45: SHIP constructor initializes `m_soundHandle` to -1 so the destructor does not pass uninitialized memory to ControlSound.
- #348: fireRanges/mods are zero-initialized and avoidance rows with non-positive maxRange (including tier 3) are written as 0 instead of using an uninitialized range.
- #349: LoadDef checks the first ReadFile and count, closes the handle and frees entries/records on all failure paths, and clears m_entryCount instead of leaving stale or leaked data.
- #350: `MSG_NAVIGATOR_SET_PATH` copies only `m_waypointCount * sizeof(CVECTOR)` bytes and guards the `new[]` result; `ship_waypoints_copy_only_whole_vectors` uses overridden `new/delete` with a canary after the block and verifies byteSize=13 does not write past `CVECTOR[1]`.
- #351: factor and baseDamage are zero-initialized before both hitKind switches, so unknown hit kinds apply zero damage instead of uninitialized values.
- #352: ownerPlayerRef is null-checked before reading m_owner; secondEntryId is read only when m_entries is non-null and m_entryCount > 1.
- #353: UpdateSails checks m_owner in the flag lookup, falls back from null flag/sail fields to defaults, and closes m_idf before returning.
- #440: SHIP IDF Open/Close/LoadIndex/LoadRecord fixed for invalid handle, failure cleanup, stale pointers, negative indices, cache-hit current record and bounded filename; destructor checks invalid handle; UpdateSails closes m_idf.
- #441: SHIP::Init checks and stores m_api before calling GetLog/getting services.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
