# CANNON - reconstruction record

Status: **IN PROGRESS** (2027-01-01). **70/70**
module bodies implemented and matched (`Implemented == function_count`);
`datacmp` **32 variables / 0 issues**; `verexp` empty; all **5 vtables
100%**; PE structural audit clean in the module range. **64 / 70** function
rows are raw 100%; the remaining 6 rows are compiler/source-shape residues
(register allocation, stack-slot colouring, branch scheduling, x87 spill
order, and cursor/reader local layout). The target remains IN PROGRESS until
reccmp closure. Original-engine bugs recorded: #161-#170, #313, #443
(behavior preserved).

Historical second-pass record (2026-12-19; measurements superseded by the
current Numbers table below):
- Rebuilt the `WORLD_DATA` loaders on the recovered `GetField` inline
  helper + guarded `SetString` shape (matching `SKIP_TIME`): `LoadShips`,
  `LoadCannons`, `LoadNations`, `LoadOfficers`, `LoadItems`, `LoadSkills`,
  `LoadIslands` and `LoadAll` are now raw 100%. Restored the 14 missing
  `GLOBAL` string markers in the catalogue (later converted to literals;
  current catalogue has 32 `GLOBAL` + 207 `STRING`).
- Reworked `ProcessMessage`/`Del_Object`/`AddCannon`/`UnloadCannons`/
  `CalculateAngle*`/`GetMaximumDistance`/`isEnemy`/`isCanFire`/`AddLight`/
  `GAME_ENTITY::ProcessMessage`/`CalculateAllSkills` source shapes; exact fixes in `a_idf.cpp`
  (`FindRecord`, `GetField`, `LoadRecord` now 100%; `Open`/`Update` improved).
- Overall `reccmp --nolib` rose from **85.36%** to **91.85%** with all
  first-pass exact rows, 5/5 vtables, `datacmp` and audit preserved.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.908463%**, Progress **98.908463%**, Implemented **100.00% (70 / 70)** |
| exact rows | **64 / 70** functions raw 100%; **5 / 5** vtables 100.00%; 6 open rows listed below |
| `reccmp-datacmp --all --verbose` | **32 variables, 0 issues** (32 `GLOBAL` variables; the 207 module string literals are `STRING` markers) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `GAME_ENTITY` `0x100110c8` (11 slots), `Entity` `0x100110f4` (9), `CANNON` `0x10011514` (11), `IDF` `0x10011624` (2), `CANNON_LIGHT` `0x1001162c` (1); no `WORLD_DATA` vtable |
| `.text` | ref `0xf18a`, accepted/analysis **`0xf12a`**; analysis/accepted `.text` both `0xf12a` |
| `.rdata` / `.data` / `.reloc` | ref `0x1aef` / `0x2ad8` / `0x1132`; accepted `0x1adf` / `0x2998` / `0x1062`; analysis `.rdata` debug-directory shift, `.data`/`.reloc` equal accepted |
| toolchain | VS6 **SP3** (`C2` 12.00.**8447**, `C1`/`C1XX` 12.00.8472, `CL` 12.00.8168, `LINK` 6.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **LIB-DIFF**: ref 8 entries / ours 7, ref-only `0xc1c7b` (product 12 build 7291 x2), count diffs `0x10000` 53/51, `0xa1fe8` 74/72, `0xb20ff` 7/6, `0xc1c7b` 2/0, `0x131f62` 5/3; ours has 6 module objects `0x0b/8447` (ref 7) |
| target row | `tools/recon/targets.json` CANNON: `libs` `[]`; cflags `["/Od", "/Og", "/Oi", "/Ot", "/Oy", "/Ob2", "/Gs", "/Gy", "/Ow"]` (unchanged from HEAD) |
| catalogue | `reccmp/annotations/CANNON.cpp`: 70 FUNCTION, 145 LIBRARY, 32 GLOBAL, 207 STRING, 5 VTABLE markers; `ref_inventory --check-catalogue` reports 349 bodies (70 module, 201 library, 78 unknown), `module bodies: 70, marked: 215`; no missing module body; `GLOBAL 0x10011b90 void * _TI1H` names the MSVC6 `__TI1H` ThrowInfo that every `try/catch` handler pushes |
| structure audit | module range `0x10001000..0x10008910`: no `span_classes`/`unexplained_spans` entries in range; all 34 audit spans start at `0x10008a1f` or later (library/CRT region); `structure_only_strong` empty; `code_span_starts` only `0x1000d815` (`__seh_longjmp_unwind@4`, library); `rtti_unmarked` empty (`type_info` at `0x10013948`) |
| `blindspots` | 296 reference procedures; 215 annotated at start, 0 interior-only, 0 documented-unannotated; blind **81 procedures / 6019 bytes**, all CRT/library bodies at `>= 0x10008910` (module range blind = 0); **gap-unexplained: 3 (0 with non-padding bytes)**, all in the CRT/library region; 2 outside-IDA starts (**0 strong**), 0 Ghidra-only |

## Catalogue and inventory

`python tools\recon\ref_inventory.py --target CANNON`: **349 bodies, 70
module, 201 library, 78 unknown**; export `0x10001150` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. All 70 module bodies are marked 1:1.
The 78 unknown bodies are EH catch funclets and `SEH_1000fff0..10010180`
thunks at function tails; they are not separate module `FUNCTION` markers.
The 145 LIBRARY markers are the inventory library bodies plus the explicit
`0x1000931c __DllMainCRTStartup@12` marker; `--check-catalogue` lists only
library/EH non-module markers in its review list.

Exact rows (64): the first-pass 29 plus `CANNON::ProcessMessage(unsigned char *)`
(the per-case `break` + shared `return 1` switch shape, with a function-scoped
`#pragma optimize("p", on)` restoring VC6 float-consistency codegen so the
case-14 call pushes the loaded `edi` directly instead of `mov esi,edi; push
esi`; compiler evidence: `apply_function_optimize_flags` bit `0x40000`,
`mark_operand_register_candidate`/`number_register_candidate_symbols` exclude
type-class `0x4000` float operands unless float consistency is set),
`CANNON::GetMaximumDistance(long)` and
`CANNON::GetMaximumDistance(void)` (explicit `(float)sqrt(...)` cast plus
hash-bucket-ordered semantic local names `firingAngle`, `maxRange`, `cosAngle`,
`sinAngle`, `muzzlePoint`, `gravityConst`, `startHeight`, `trajectory`
reproduce the reference frame slots, dead angle/gravity stores and x87 stack
form), `CANNON::AddLight` (recovered
as the single reused loop index `j`, `LightTimer`/`LightDist` inline
helpers so the timer reads and light-reference temporaries take the
reference stack slots, and the `else if` / `j++` shape that keeps the
`j = i + 1` inner-loop exit), `CANNON::ProcessMessage(dword, dword,
dword)` (early-return guards on `m_ship`/`m_isPlayer`/`iMsg` before the key
switch put the shared return block in the reference order between the `case 9`
and `case 4` blocks), `CANNON::UnloadCannons` (the shared
loop counter is named `slotIndex` so VC6's name-hash local ordering places `slotIndex`,
`item` and `j` in the reference slots, and the early returns restore the
reference alternate epilogue), `CANNON_LIGHT::Launch`/`Update`,
`IDF::FindRecord`/`GetField`/
`LoadRecord`, all seven `WORLD_DATA::Load*` loaders and `LoadAll`,
`WORLD_DATA::FindSkill`, `CANNON::FireSingleCannon` (the body uses direct
`m_guns[idx]` / `m_borts[...]` indexing with local `muzzlePoint`,
`shotPosition`, `axesRotation`, `gunAim` copies; the ballistic and launch
scatter paths group the random unit as `((float)(rand()+rand()-0x8000) *
1.5258789e-5f)` and the trigonometric call uses `sinf`/`cosf`; semantic
local renames place every local in the reference hash-bucket slot),
`CANNON::GetBortFromAngle`,
`CANNON::GetBortFromAngleForShip`, `CANNON::CheckAngleX`,
`CANNON::AcceptStateChanges`, `CANNON::Add_Object` (moving the `ship`
declaration out of the `try` block puts it in the outer scope so the
reference assigns it the first frame slot), `CANNON::Del_Object`,
`CANNON::Init` (the `g_log` assignment is outside the `try`, one loop variable
is shared by the target and entity loops, the entity descriptor is declared at
`try` scope, and the light-service assignment is the inlined
`CANNON::InitLight` helper whose `renderService` local lands after the catch EH
slots), and
`CANNON::isFriend` (the friend scan compares directly against
`m_flagship->m_friends[i]` so no extra local is spilled; the local names
`vessel` and `cannonEntity` place VC6's name-hash frame slots in the
reference order `-0x14`/`-0x18`), `CANNON::CalculateAngle`/
`CalculateAngleForCannon` (the inline `CANNON::GetShipEntity` helper places
its local `shipId` after the catch EH slots, and the switch cases are listed
in the reference order 3, 1, 2 so the inlined `NormalizeAngleF` slot groups
match), `CANNON::LoadWeaponTypes` (the damage conversion is a direct
`(float)strtol(...)` so the compiler temporary lands in the reference slot;
the catalogue CRT symbol at `0x10008ea0` is named `__chkstk`, matching the
recompiled PDB) (with the existing
`GAME_ENTITY`, Entity folded, `KEY_TABLE`, `IDF`, `CANNON_LIGHT`,
`PLAYER` and world ctor/dtor rows). The five vtables are exact.

## Object, interface and data layout

- `Entity` base has the standard 9 virtual slots (`COMMON_H/entity.h`);
  `GAME_ENTITY : Entity` adds `SetAllValues`/`SetValue` (vtable `0x100110c8`, 11
  slots); `CANNON : GAME_ENTITY` is at `0x10001150`, vtable `0x10011514`;
  `IDF` vtable `0x10011624`; `CANNON_LIGHT` vtable `0x1001162c`.
- `WORLD_DATA` is **composition**, not inheritance: `IDF m_idf` is
  at `m_world + 0x000` (world embedded at `CANNON + 0x158`), the world ctor
  calls the IDF ctor with the same `this`, and the 5-byte `WORLD_DATA`
  destructor is a jump to the IDF destructor (`??1WORLD_DATA@@QAE@XZ`).
- World tables: ships `+0x222C0` (64 x `0xE0`), cannons `+0x25B28` (32 x
  `0xAC`), nations `+0x270AC` (5 x `0x10C`), islands `+0x275EC` (48 x
  `0x11C`), officers `+0x2AB38` (16 x `0x118`), items `+0x2BCBC` (128 x
  `0xC4`), skills `+0x31EC0` (32 x `0xCC`), default string `+0x33844`;
  `sizeof(CANNON)` is `0x45D64`.
- `CANNON_LIGHT` is `0x30` bytes: `m_04/m_08/m_0C` at `+0x04/+0x08/+0x0C`,
  `CVECTOR m_velocity` (`+0x10`..`+0x1B`), `m_handle` `+0x1C`, `m_timer`
  `+0x20`, `m_node` `+0x24`, `SERVICE *m_service` `+0x28`, `m_angle` `+0x2C`.
  `Launch` uses local `CVECTOR color`/`pos` copies and `Update` copies
  `m_velocity` into a local vector before scaling, matching the reference
  `FORT_CANNON_GUN` family shapes.
- All vector fields, parameters and locals use the original common `CVECTOR`
  type (`COMMON_H/cvector.h`); the legacy `VEC3`/`VEC3_UNION` aliases are no
  longer referenced by this module. `CANNON::AddCannon`/`isCanFire` carry
  `UCVECTOR` in the recompiled PDB and catalogue symbols.
- `KEY_TABLE` entries are `0x14` bytes at `+0x104`: `key` at `+0x0C`,
  `desc` at `+0x10`; `Find` matches `unk_00 == a && (key == b || desc == b)`
  over 96 entries.
- `CANNON_HIT_RECORD` is the event-2300 plane record used by `Fire`: the
  only field read is the `m_flags` dword at `+0x0C` (bits `6` reject the
  shot). The raw pointer cast at that site was replaced by this typed view.
- Reference constants recovered in `.rdata`: `3.141592653589793`,
  `6.283185307179586`, `0.15915494309189535`, `4.71238898038469`,
  `1.5707963267948966`, `0.6366197723675814`, `-5.800000190734863` (double
  from `-5.8f`), `19.600000381469727f`, `9.800000190734863f`,
  `4.90500020980835f`, `1.52587890625e-5f` (`0x37800000`),
  `0.00020000000949949026f`, `0.1250000298023224f`,
  `0.09900990128517151f`, `0.800000011920929f`, `0.4399999976158142f`,
  `0.6200000047683716f`, `0.05000000074505806f`, `0.6000000238418579f`,
  `0.30000001192092896f`, `0.019999999552965164f`, `0.009999999776482582f`,
  `1.75f` and `2.0f`.
- `GetBortFromAngle` and `GetBortFromAngleForShip` are non-static member
  functions with the default `__thiscall` convention (`retn 4`, `this` in
  `ecx`; symbols `?GetBortFromAngle@CANNON@@QAEHM@Z` /
  `?GetBortFromAngleForShip@CANNON@@QAEHM@Z`); the body ignores `this` and the
  reference call sites set `ecx=this`. They swap sector results 1/3.
  The reference catch handler logs `(void *)exceptionCode` (the caught int
  value, not its address) and rethrows `throw 0` (`__TI1H` temp); the throw
  temporary is the extra 4-byte frame slot. Both functions match the full
  body and catch funclets at 100.00%.

## Semantic notes verified against `ref/`

- `IDF` ctor assignment order is `m_recordCount`, `m_hFile`,
  `m_header2`, `m_offsets`, `m_keys`, `m_currentRecord`, `m_cacheCount`,
  `m_cacheNext`, `m_cacheEnabled`; matching that order closes the constructor
  to 100%. Cache insertion wraps at 32, caps field count at 32, and the
  `.idf` record size is `132 * fieldCount + 4`.
- `PLAYER::FindItemIndex`, `GetItemCount` and `ConsumeItem` walk 128
  entries as 32-byte names inside a 4096-byte table, re-testing the pointer
  each iteration (`while (offset < 4096)` with the recovered loop shape);
  these plus `GetSkill` reach raw 100%. `GetSkill` returns index 9 as
  `m_penalty`, rejects indices outside 0..8 with 1, sums six officer stat
  arrays, subtracts penalty, and clamps negative results to 0.
- `WORLD_DATA::LoadShips` clears `m_ships`, initializes `m_maxShipClass` to
  -1, reads class/name/type/capacity/crew/length/speed/turn/hitpoints/draft/
  damage/back/forward/total/prices/weapon type/deck cannons/filename, counts
  non-zero deck cannons, and updates `m_maxShipClass`. `LoadCannons`,
  `LoadNations`, `LoadOfficers`, `LoadItems`, `LoadSkills`, `LoadIslands`
  preserve the reference field order, default `"0"` fallback, `%s`/`%d`/
  `%d,%d,%d` formats, zeroing (ships/officers/items), type defaults 5, and
  close-on-loop-exit. `LoadItems` calls `memset` before `Open` but resets
  `m_itemCount` only after a successful `Open`.
- `CANNON::Fire` preserves the early plane event 2300 gate, ammo/camera
  lookups, `GetMaximumDistance` dead-result call, target and fort-shot
  searches, filter-list construction, service-2 ray cast (local `bufA`/
  `bufB` are left uninitialized like the reference; no extra `memset`), aim
  refinement, gun firing/timers, 2007 events and plane message dispatch,
  camera/firing fallback, nation/squad control events (`0x323`, `0x669`,
  `a46(14, squadId, 0, 0)`), and final `CalculateAllSkills`.
- `FireSingleCannon` computes the transformed gun position, bort aim/range,
  pitch check or ballistic solve, distance falloff (`0.12500003f` below 0.8,
  `0.099009901f` above), bort spread switch, random scatter with
  `1.5258789e-5f`, ballistic/cloud events (`l_fff_ff_ff` uses `m_34` and
  `ffffff` uses the cloud angle), trig light launch, `sfire` service, and
  ready-timer update; pitch does not subtract pi.
- `AddLight` preserves the reference's unusual `best = (int)m_flagship`
  assignment and `j = i + 1` inner-loop exit behavior; the threshold is
  `0.3f` for matching angles and `0.1f` otherwise. The source reuses one
  loop variable `j` for both nested loops, reads `m_timer` through the
  inlined `LightTimer` and the position through the inlined `LightDist`
  (which carries the light reference), keeps the saved outer index across
  the second inner loop, and skips the launch through `index = -1` rather
  than an early `return`; that shape reproduces the reference frame slots
  and closes the row to 100.00%.
- `ProcessMessage` handles 2028 (`UnloadCannons` on changed ship name, local
  `IDF` lookup in `resource\worlds\goods.idf`, `firerange_modificator`
  to `m_fireRangeMod`, 2034 event), 3026 (`m_354AC = 1`), 2003
  (`AcceptStateChanges`), 14 (`AddCannon` with two by-value vectors), 21
  (`Add_Object` command 1 / `Del_Object` command 2), 515 and default.
  `Realize` keeps its reference debug string `CANNON::Execute(DWORD dtime)`.
- `AcceptStateChanges` catches `int` with `AppendTrace((void *)exceptionCode)`
  and `throw 0`, and returns the loop index after the `try`/`catch` so VC6
  emits the reference EH-state reset before the epilogue; reaches raw 100%.
- `CalculateAllSkills` uses the reference float-operation order and clamps:
  get skills 3/4/5, clamp to 9 / 9 / 9, clamp negative to 0, scale accuracy
  by `upgradePerPoint * 0.0099999998f`, recompute reload time from the ship
  weapon type, clamp reload to min, compute firing timer with
  `(1.0f - t * 0.0099999998f) * m_35548`, and clamp to min. Doing this with
  the reference float constants and expression order (no extra double casts)
  raised the row from 87.30 to 92.06.
- `CANNON_LIGHT::Launch`/`Update` use the recovered aggregate-copy source
  shape (`color`/`pos`, local `vel`). `Launch` assigns the node to `m_node`
  directly from `GetLight` and writes all node fields through `m_node` (no
  local `node` pointer), matching the `FORT_CANNON_GUN::Launch` source
  schedule and closing it to 100%. `Update` is `void`: the reference leaves
  `eax` stale on the expiry path, branches directly on the subtraction flags
  for `m_timer < 0`, and uses `m_timer` itself in the condition/scale (no
  local `timer` copy), which also closes it to 100%.

## Residues (compiler codegen; all statements present)

Current open rows (6), `Accuracy` per row:

1. `CANNON::Fire` **72.83** - recovered the shared file-local inline
   `NormalizeAngleF`/`BearingRaw` source shapes (the latter matching
   `d_actions.cpp` including the final `- pi`), corrected the target/fort
   `GetBortFromAngleForShip` calls, moved `bort`/`buffer` to function scope,
   shared the try-scope target/shooter/loop locals with hash-bucket-aligned
   names, direct `m_targets`/`m_fortShots`/filter-list accesses, and vector-shot
   aim copy.  Reference caller code proves `GetMaximumDistance(long)` returns
   `float` (`fcomp dword ptr [dist2]`) while `GetMaximumDistance(void)` stays
   `double`; the long overload and its catalogue symbol
   (`?GetMaximumDistance@CANNON@@QAEMJ@Z`) are now corrected.  Removed the
   invented FE locals (`gunportData`, `barrelNode`, `lookAzimuth`, `squadId`)
   in favour of the reference direct `m_borts[bort]`/`m_guns[...]` expressions
   and inlined calls.  All 40 non-catch locals are declared at the top of one
   nested try block with semantic hash-bucket names and declaration order
   reproducing the reference FE layout: try scope `-0x118..-0x140` (including
   the `-0x128` filler slot via `myNation`) and the target FE slots
   `dz=-0x184`, `dist2=-0x18C`, `struckObject=-0x194`, `dx=-0x1C0`,
   `filterSize=-0x1D0`, `bufferHitB=-0x1DC`, `endPoint=-0x1F8..-0x200` are
   exact.  Further recovered source shapes: in `e_fire.cpp` `BearingRaw` is
   declared in the reversed `(toX, toZ, fromX, fromZ)` order (matching the
   reference inline parameter home orientation and argument-copy order for the
   aim/manual calls), while `d_actions.cpp` declares `(fromX, fromZ, toZ,
   toX)` and its call sites pass `(targetX, targetZ, shipZ, shipX)` (the
   parameter names are misleading but behavior matches `ref`; open style
   finding CANNON-06), and the PI/2 literal is the exact
   `1.5707963267948966` double (fixing every `fsubr` operand).  The manual-aim early `CalculateAllSkills(); return;` exits were
   rewritten as nested `if (bort >= 0) { if (reloadTimer <= 0 || shells == 0)
   { ... } }`, so every manual-aim exit shares the single reference final
   `CalculateAllSkills()` tail instead of emitting a duplicate cold call and
   epilogue.  The redundant `(long)` cast on the struck-object nodeHandle was
   removed.  Our FE region is 60 slots (`frame 0x344`) vs the reference 92
   slots (`0x3F8`); the 32 remaining slots are the reference's unaccessed FE
   holes (and the dead `var_190` GetMaximumDistance store).  Reproducing them
   would require unused filler locals, forbidden by the style rules, so the
   post-catch C2 temp slots stay shifted by `0x80` (e.g. reference `var_3C4`
   vs our `var_310`) and the BearingRaw parameter slots by `0x84`.  Remaining
   diffs (8 groups): register allocation around `bort`/`edi` (bort reload and
   the extra `jmp` in the `m_gunReadyTimer` branch), the reference's inline
   `GetShipNation`/`GetShipFlagId` helper temp stores vs our named locals in
   the nation/squad block (adding those helpers as inline calls increased the
   cold temp frame and lowered the row), the ternary knippels lift branch
   (reference conditional `fadd dword [0.2f]`; a local float adds an EH frame
   home and lowers the row), `shipSource`/`targetEnd` field-copy order
   (`x,z,y` vs `x,y,z`), the fort-loop `mov ebx,eax` placement, and the
   first/fort BearingRaw argument-copy order.  All semantic statements,
   branches, calls, events and formulas match.
2. `CANNON::isEnemy` **88.89** - recovered with file-local inline
   `GetShipNation`/`GetShipFlagId` helpers (the 12 inlined field-load temps
   `-0x44..-0x70`), top-level `try` locals ordered to the reference VC6
   hash-bucket slots, and the team-flag flow written as in the reference
   decompiled control shape:
   `if (!eitherIs1 && m_teamFlags && m_flagship) { if (own == flagshipNation
   || flagship == m_ship) { target = other; if (teamFlags[target] != 2)
   return 0; } else if (other == flagshipNation) { our = own; if
   (teamFlags[our] != 2) return 0; } } return 1;`. Eliminating the separate
   inner `return 1` in the flagship else path lets VC6 keep the single shared
   return-1 epilogue immediately after the friend test and place the shared
   return-0 epilogue before the out-of-line flagship `else` block, matching
   the reference block order exactly (143/143 instructions, same branches and
   operands). The only remaining residue is the frame slot: the reference
   frame `0x68` reserves one unaccessed 4-byte auto-local slot at `-0x28`
   (hash bucket 10, between `cannonObject` at `-0x24` and `ownShipFriend` at
   `-0x2c`). The clean nine-local source has frame `0x64`; `ourNationValue`
   (bucket 10) takes `-0x28`, preserving the reference offsets of
   `ownShipFriend`/`opponentFriend`/`targetNationForFlag` but storing itself
   at `-0x28` instead of `-0x38`, and shifting `exceptionCode` (`-0x38` vs
   `-0x3c`), the `throw 0` temp (`-0x3c` vs `-0x40`) and all twelve inline
   helper temps (`-0x40..-0x6c` vs `-0x44..-0x70`) by 4 bytes: 17 operand
   differences. Reserving the slot requires an unused dummy local (forbidden,
   same class as `Execute`/`LoadCannon`/`CalculateAllSkills`); swapping
   `ourNationValue` to a bucket-13+ name only shifts the other three locals
   wrong and lowers the row. The source-shape search confirmed VC6 C1XX emits
   the bucket-ordered frame homes and that the dead slot is a source-level
   unreferenced auto local, not a compiler temporary.
3. `CANNON::isCanFire` **78.44** - instruction sequence matches the
   reference after normalisation except one dead store: ref
   `0x100049b2 mov [ebp-0x2c], 0x3d4ccccd` (a `0.05f` local initializer with
   no subsequent read). Compiler-source findings applied: VC6 `/Oi` lowers
   one-argument `atan(x)` to `fld1; fpatan` while `atan2(x,1.0)` loads a
   `qword` constant; the reference EH prolog is non-FPO, so the module's
   favour-speed flag is active and the source form must be `atan(x)` (same
   for the shot arc). `BearingRaw` now computes `zShift` before the zero test,
   branches on `toX > fromX`, and returns the final bearing
   (`direction - 3.141592653589793`) in the same inline temp slot as the
   reference; the inline call order copies target Z then X and ship Z then X
   (matching the reference/Fire inline copies), `rangeDistance` evaluates the
   X term before the Z term, `gunLevel` evaluates the matrix terms X, Y, Z
   (VC6 reverses the addition chain), and the PI/2 literal is the exact
   `1.5707963267948966` double (the old `1.570796326794897` differed by 1
   ULP). `isCanFire` reuses one local (`radicand`) for the under-root and arc
   angle, calls `GetFirstCannonIdxFromBort` inline in the muzzle index
   expression, and returns through `if (!CheckAngleX(...)) return 0; return 1;`.
   Locals were renamed/ordered by VC6's C1XX identifier hash buckets (bucket =
   folded name hash & 0xf) so `anchorPoint`, `slope`, `shotRange`,
   `trajectoryCoef`, `targetPoint`, `shipBearing`, `radicand` and
   `targetHeight` land on the reference slots (`-0x14..-0x48`); `fromPointZ`
   (bucket 10) replaces the misleading `sourceZ` name without moving its slot.
   Remaining residue: the reference frame is `0xc4` vs our `0x8c`; both have
   33 used local slots, but the reference has 15 unaccessed slots vs our 1
   (14 extra holes; 13 FE local gaps plus one C2 gap). Reproducing those holes
   plus the dead `0.05f` initializer would require unused/filler local
   declarations, which the style rules forbid; the shifted frame also keeps
   the remaining FE locals and BearingRaw/NormalizeAngleF C2 temps off the
   reference stack offsets. All semantic instructions, branches, calls, events
   and formulas match.
4. `CANNON::Execute` **96.25** - the body uses the inline
   `NormalizeAngleF` helper (matching the reference angle/fullCycles compiler
   temps), direct `m_ship->m_crewCount` / `m_ship->m_minCrew` expressions,
   the shared outer `i` / `item` counters and shared `dx` / `dz`, the
   cameraUsable-scope local set with hash-bucket-ordered semantic names, the
   reference `CVECTOR` stores (`aimPoint`, `zeroVector`, `shooterPos`,
   `muzzlePoint`), and the non-static `GetBortFromAngle` call (`ecx=this`).
   The final player-type test now extracts the repeated member access into
   the meaningful local `player` (hash bucket 4, declared before `item`).
   That places the local in the reference's otherwise unaccessed `-0x24`
   frame slot, restoring the reference `0xf0` frame and every later stack
   offset (the earlier 82.10 run was 4 bytes short, `0xec`, and mismatched
   every shifted stack operand). All events, loops, comparisons, stores and
   Fire dispatch match. Remaining diff: (a) the reference had no code at
   `-0x24`; our used `player` local adds one dead store
   (`mov [ebp-0x24],eax`) before its test plus branch-displacement rows that
   cross that extra store. Reserving the slot without a reference is only
   possible with an unused dummy local, which the style rules forbid;
   (b) on the fort-shot hit path the reference keeps the `hit` value cached
   in `esi` (`mov esi,1; mov [hit],esi`, then pushes `esi` to `Send_Message`)
   while our source stores the immediate and reloads `esi` just before the
   push (same CFG, three instruction-row tie-break plus the affected branch
   offsets). Compiler probes (`D:\msvc6-research\MSVC6-decomp`: C1XX emits
   scope locals in hash-bucket order; C2 `/Od /Og` keeps stack stores in EH
   functions) confirm the frame ordering and why a referenced outer local
   necessarily leaves the dead store.
5. `CANNON::CalculateAllSkills` **91.58** - REA IDA (`ref/rea/ida/CANNON/asm/10004B40.asm`,
    0x10004b40, 0x245 bytes) confirms the complete body, both catch funclets
    and every statement/formula/clamp; the canonical name is also the log
    string `"CANNON::CalculateAllSkills()"`. The reference body has no named
    locals besides catch `exceptionCode`: frame map is `-0x10` saved esp,
    `-0x14` **unaccessed** (one unreferenced try-scope FE local), `-0x18`
    catch `exceptionCode`, `-0x1c` `throw 0` temp, `-0x20` **unaccessed**
    `/GX-` EH guard slot, `-0x24`/`-0x28`/`-0x2c`/`-0x30` the four compiler
    conversion temps (accuracy, reload, minReload, penalty).
    Compiler-source check: C1XX emits locals in `(scope, name-hash bucket)`
    order (`c1xx/declarations/hash_scope_emit_il.c`); C2
    `init_frame_layout_state` reserves `g_frame_eh_record` at `-0x10` and,
    with `/GX-` (`g_opt_eh_enabled == 0`), the `g_eh_guard_local` slot next
    (`c2/frame/init_frame_layout_state.c:22-35`,
    `c2/frame/pack_frame_locals.c:14-21`; `assign_eh_object_homes.c` places
    catch objects). `read_function_symbols`/`fe_symbol_assign_frame`
    (`c2/ilread/read_function_symbols.c:66-68`,
    `c2/ir/fe_symbol_assign_frame.c:16-21`) gives even an unreferenced auto
    local a frame home, which is the sole source of the extra `-0x14` slot
    (probes `c1-od-locals-in-name-hash-order`,
    `c1-od-locals-in-declaration-order-when-the-hash-agrees`).
    A clean direct-expression variant with no named locals compiles to the
    reference's exact main-body instruction sequence/size (frame `0x20`,
    catch `-0x14`, throw temp `-0x18`, guard `-0x1c`, temps `-0x20..-0x2c`)
    and scored 92.06% in that earlier probe. The current named-local source
    keeps the reference frame `0x24` (no prologue mismatch) and is reported at
    91.58% (matching 0.915825); its extra
    `coordination` local store and slot permutation are the only differences.
    Re-probed the flags with `const int`, `const float`, initialized and
    used locals: C1XX still emits a stack home store for every referenced
    local, so the only zero-code slot construct is a truly unreferenced local
    or an unevaluated `sizeof` use (forbidden filler hack). Functional
    identity is complete; residue is the compiler/source-shape slot layout
    only.
6. `CANNON::LoadCannon` **95.60** - the reference stores the `FindItemIndex`
    result into a local (`ammoIndex` at `-0x14`), which is now restored
    (unused local kept for the reference dead store; open style finding
    CANNON-06); the
    only remaining diff is the frame size (`sub esp, 0x18` vs `0x14`): one
    unaccessed 4-byte dead-local slot at `-0x18`, shifting our catch
    `exceptionCode` (`-0x18` -> reference `-0x1c`) and `throw 0` temp
    (`-0x1c` -> reference `-0x20`) by 4 bytes (same class as `LAND_SECTOR`,
    documented there). Adding a dummy local to reserve it is forbidden; all
    live instructions, returns, active/consume/strcmpi logic and both catch
    funclets match modulo that slot shift. Canonical name/parameter rechecked
    against the reference log string `"CANNON::LoadCannon(long idx)"`; kept.
    REA IDA (`ref/rea/ida/CANNON/asm/10003E20.asm`) and Ghidra pseudocode
    confirm the complete body and the unaccessed frame slot. Compiler-source/
    probe check with the module flags: C1XX emits all scope locals and C2
    `read_function_symbols`/`fe_symbol_assign_frame` reserves a 4-byte frame
    home for an unreferenced auto local
    (`c1xx/declarations/hash_scope_emit_il.c`,
    `c2/ilread/read_function_symbols.c`, `c2/ir/fe_symbol_assign_frame.c`); a
    probe with an unreferenced local in the `try` block reproduces the
    reference offsets exactly (dead slot at `-0x18`, catch `exceptionCode` at
    `-0x1c`, `throw 0` temp at `-0x20`, frame `0x18`), while expression-shape
    variants (`== 0`, ternary, cast), alias locals and a `const` local either
    leave the frame at `0x14` or add stack stores. The slot is therefore an
    extra dead local declaration in the original source, not a missing
    statement or hidden compiler temporary; the clean source remains at the
    current 95.60% (matching 0.956044).

## Audit

`blindspots --module CANNON`: 296 reference procedures, 215 annotated at
start, 0 interior-only, 0 documented-unannotated; blind **81 procedures /
6019 bytes**, all CRT/library bodies at `>= 0x10008910` (module range
`0x10001000..0x10008910` has blind = 0 and 0 strong); `gap-unexplained: 3`
(**0 with non-padding bytes**, all in the CRT/library region); Ghidra 298
procedures / 245 same-start / 51 IDA-only / 0 Ghidra-only; 2 outside-IDA
starts (**0 strong**).

`structure_audit --module CANNON`: module range `0x10001000..0x10008910`
contains no `span_classes` or `unexplained_spans` entries; the 34 audit
spans (padding/data/code/unclassified) all start at `>= 0x10008a1f` in the
CRT/library region. `structure_only_strong` is empty, `code_span_starts`
contains only library `0x1000d815`, and `rtti_unmarked` is empty.

## Source files

`sd1_source/CANNON/CANNON.h` (types/layouts/interfaces), `0_data.cpp` and
`CANNON_data.h` (module strings/months), `a_idf.cpp` (`KEY_TABLE`,
`IDF`, `CANNON_LIGHT`, `PLAYER`, `GAME_ENTITY`), `b_world.cpp`
(`WORLD_DATA` + loaders), `c_cannon.cpp` (`CreateEntity`, `CANNON::Init`,
`ProcessMessage`, `Realize`, `Execute`, inline `NormalizeAngleF` copy),
`d_actions.cpp` (angle/bort/cannon/target/skill helpers + `AddLight`),
`e_fire.cpp` (`FireSingleCannon`, `Fire`).
`tools/recon/targets.json` is unchanged from HEAD (CANNON row uses
`/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`); `/GX` was tested and lowered Accuracy
from ~82% to ~71.6% while changing destructor/vtable shape, so the build
keeps `/GX-` (default) with explicit `try/catch` (warning C4530 expected).
Second pass added `IDF`/`CANNON_MESSAGE_CURSOR` type entries already
in `CANNON.h`, `WORLD_DATA::GetField` inline declaration, and the 14
restored `GLOBAL` markers in `reccmp/annotations/CANNON.cpp`.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **29** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 29

Changed rows: `0x10001200` CANNON::Init, `0x10001630` CANNON::CalculateAngleForCannon, `0x10001880` CANNON::CalculateAngle, `0x10001ad0` CANNON::CheckAngleX, `0x10001bd0` CANNON::GetFirstCannonIdxFromBort, `0x10001c90` CANNON::Execute, `0x100029c0` CANNON::FireSingleCannon, `0x10003050` CANNON::ProcessMessage(unsigned char *) (+21 more; see report).

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: CANNON: acc 98.91->98.68 (d=-0.23) rows=75->75 fc=70->70 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10003050 match CANNON::ProcessMessage(unsigned char *):1.0000->CANNON::ProcessMessage(unsigned char *):0.8421

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **98.91%**, Progress **98.91%**, Implemented **70/70**; rows vs `baseline-batchG`: no score regression.
- `CANNON::ProcessMessage` restored through the typed cursor pointer/reference-return forms; `CANNON::Fire` baseline score restored by the `GAME_DATE_TIME` method declarations (`SerialValue`, `GetMinute`, `GetHour`, `GetDay`, `GetMonth`, `GetYear`; Fire source unchanged). Both rows match baseline.

## Array-offset cleanup H2 (2026-12-30)

- `CANNON::Fire` (A25): pass `&m_fortShots[iterIdx].pos` to `isCanFire` and copy
  `m_fortShots[iterIdx].pos` instead of `(CVECTOR *)&m_fortShots[iterIdx]`.
- Build: CANNON analysis rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_idf.cpp`, `c_cannon.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `c_cannon.cpp`, `d_actions.cpp`, `e_fire.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (CANNON)

- Tree state: branch `main`, HEAD `c5999e20`; unstaged batch S-3 edits (SM-05).
- Scanner: `python tools\recon\style_rules_scan.py --module CANNON --include-exempt --json %TEMP%\opencode\style-audit-after-s3.json`
- Summary: before candidate=6 (r6 6) -> after candidate=5 (r6 5); fixed 1, retained documented exception 5. Final global scan candidate 432; CANNON candidate 5.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 6 | 6 | fixed 1, exception 2 | `c_cannon.cpp:440-441` `dist2` -> `shotDistanceSq` (bucket 5 preserved); `CANNON.h:140`/`d_actions.cpp:249` `v1`/`v2` real reference trace names (`docs/strings/CANNON.json` `0x10011264`, `10003720.asm:178,187`) |
| 7-8 | 0 | 0 | - | - |

- Retained exceptions (documented in 8.46):
  - `CANNON.h:140`, `d_actions.cpp:249` `AddCannon` parameters `v1`/`v2` from the reference trace string.
  - `CANNON.h:63` `CANNON_TARGET_RECORD::unk_008[0x100]` opaque payload (record stride `0x108`; `Init` clears 256 records, `Del_Object` copies `0x42` dwords; only `id`/`ship` accessed).
- Decision-artifact cleanup (2027-01-01): removed local `CANNON_ENTITY` partial view; entity accesses use canonical `GAME_ENTITY` (`m_owner`/`m_pos`/`m_dir`/`m_angles`/`m_boundsB.y`/`m_categoryFlags`). CANNON 70/70, Accuracy/Progress 98.91%, `.text 0xf12a`, datacmp 32/0, vtables 5/5 100%.
- Original-engine bug references: existing #161-#170, #313, #443 preserved; no new original-engine bug identified by this style-only batch. Open style finding CANNON-06: `d_actions.cpp:441` unused `ammoIndex`, `BearingRaw` parameter names and `#pragma optimize` in `c_cannon.cpp:148,263` are not yet registered in style-audit §8.46. GOG patches: none.
- Cross-module checks: `CANNON.h` included only by CANNON sources; `FORT_CANNON` includes unchanged `FORT_CANNON.h`/`coordinator.h`; only CANNON rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0xf12a` bytes on both sides.
  - reccmp --nolib: 70/70 implemented, Accuracy/Progress 98.91% (6 pre-existing open rows unchanged; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 5/5 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new (baseline 6 open function rows unchanged).

## Develop cleanup (2027-01-02)

- `BearingRaw` moved to shared `CANNON/CANNON_math.h` (`CannonBearingRaw`), dead `ammoIndex` store removed, and `#pragma optimize` removed; `CANNON` rebuilds clean.

## Original bug fixes (2027-01-02)

- #161: `AcceptStateChanges` handles null `m_ship` before `m_teamFlags`/ship dereferences and takes the delete-entity path.
- #162: Added the missing `break` after `MSG_ENGINE_EVENT`, preventing fallthrough into `MSG_CANNON_SYNC_STATE` and extra payload reads.
- #163: `targetShipData` is already null-checked at both team/flag and manual-aim nationality accesses; added regression test covering manual-aim target with null owner.
- #164: Checked `IDF::Open`, `FindRecord`, and `FindField` results before parsing `firerange_modificator`; missing field uses default 1.0.
- #165: `GetFirstCannonIdxFromBort` now returns -1 when no gun matches; all callers (`GetMaximumDistance`, `isCanFire`, `Execute` manual aim) guard the index before indexing `m_guns`.
- #166: `CalculateAngle` and `CalculateAngleForCannon` return the default angle (-1) when `GetShipEntity()` is null.
- #167: `AddLight` now uses a separate inner loop index, stores the actual timer in `best` instead of `m_flagship`, and selects the real least-timer slot.
- #168: `Fire` checks `GetEntity(traceOut[0])` before dereferencing `m_owner` after a trace hit.
- #169: `LoadWeaponTypes` zeroes the table, checks `Open`, caps record count at `CANNON_WEAPON_TYPE_COUNT`, and guards missing fields before `strtod`/`atof`/`strtol`.
- #170: CANNON `IDF` closes/frees on all `Open`/`LoadIndex` failures, normalizes invalid handles, bounds filename copy, checks negative indices, updates `m_currentRecord` on cache hits, and checks handles in `Close`/destructor.
- #244: `GAME_VECTOR_COMPONENT_COUNT` (3) and `GAME_ENTITY_VALUE_COUNT` (6) constants added; all `GAME_ENTITY::SetValue` implementations reject out-of-range indices returning 0; `ENGINE_API_OBJECT::SetValue` bounds camera params.
- #443: Added `CANNON` constructor initializing `m_ship`, service/dispatch pointers, light handles, and related fields, making destructor `UnloadCannons()` safe after failed `Init`.
- `WORLD_DATA` loaders zero records, bound arrays, parse fractional `firerange`, full `map_cell`, clear nation filename (covered by `group9_cannon_load_nations_clears_filename`); goods params are zeroed before parsing (#62/#65/#313/#345).
