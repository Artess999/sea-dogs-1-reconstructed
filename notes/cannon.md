# CANNON - first pass record

Status: **IN PROGRESS** (2026-12-19). First pass done: **70/70** catalogued
module bodies implemented and matched (`Implemented == function_count`);
`datacmp` **198 variables / 0 issues**; `verexp` empty; all **5 vtables
100%**; PE structural audit clean in the module range. Twenty-nine function
rows are raw 100%; the remaining 41 rows are compiler/source-shape residues
(register allocation, stack-slot colouring, branch scheduling, x87 spill
order, and typed-overlay vs pointer-walk locals), with every reference call,
branch, field offset, event, format string and handler present. The target
remains IN PROGRESS until reccmp closure.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **85.36%**, Progress **85.36%**, Implemented **100.00% (70 / 70)** |
| exact rows | **29 / 70** functions raw 100%; **5 / 5** vtables 100.00%; 41 open rows listed below |
| `reccmp-datacmp --all --verbose` | **198 variables, 0 issues** (all module strings, month tables, `g_log`, `g_keyTable` MATCH) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `CANNON_BASE` `0x100110c8` (11 slots), `Entity` `0x100110f4` (9), `CANNON` `0x10011514` (11), `CANNON_IDF` `0x10011624` (2), `CANNON_LIGHT` `0x1001162c` (1); no `CANNON_WORLD` vtable |
| `.text` | ref `0xf18a`, accepted/analysis **`0xecda`**; analysis parity **`.text 0xecda bytes on both sides`** (`build_debug_vc6.py --target CANNON`) |
| `.rdata` / `.data` / `.reloc` | ref `0x1aef` / `0x2ad8` / `0x1132`; accepted `0x16cf` / `0x32b8` / `0x1038`; analysis `.rdata` `0x16ef` (debug-directory shift), `.data`/`.reloc` equal accepted |
| toolchain | VS6 **SP3** (`C2` 12.00.**8447**, `C1`/`C1XX` 12.00.8472, `CL` 12.00.8168, `LINK` 6.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **LIB-DIFF**: ref 8 entries / ours 7, ref-only `0xc1c7b` (product 12 build 7291 x2), count diffs `0x10000` 53/51, `0xa1fe8` 74/72, `0xb20ff` 7/6, `0xc1c7b` 2/0, `0x131f62` 5/3; ours has 6 module objects `0x0b/8447` (ref 7) |
| target row | `tools/recon/targets.json` CANNON: `libs` `[]`; cflags `["/Od", "/Og", "/Oi", "/Ot", "/Oy", "/Ob2", "/Gs", "/Gy", "/Ow"]` |
| catalogue | `reccmp/annotations/CANNON.cpp`: 70 FUNCTION, 145 LIBRARY, 198 GLOBAL, 5 VTABLE markers; `ref_inventory --check-catalogue` reports `module bodies: 70`; `annotations_lint --strict` clean |
| structure audit | module range `0x10001000..0x10008910` (first module `FUNCTION` to first `LIBRARY` marker `??3@YAXPAX@Z` at `0x10008910`): no `span_classes`/`unexplained_spans` entries in range; all 34 audit spans start at `0x10008a1f` or later (library/CRT region); `structure_only_strong` empty; `code_span_starts` only `0x1000d815` (`__seh_longjmp_unwind@4`, library); `rtti_unmarked` empty (`type_info` at `0x10013948` is the only RTTI class) |
| `blindspots` | 296 reference procedures; 215 annotated at start, 0 interior-only, 0 documented-unannotated; **gap-unexplained: 3 (0 with non-padding bytes)**; 2 outside-IDA starts (**0 strong**), 0 Ghidra-only; Ghidra 298 / 245 same-start / 51 IDA-only |

## Catalogue and inventory

`python tools\recon\ref_inventory.py --target CANNON`: **349 bodies, 70
module, 201 library, 78 unknown**; export `0x10001150` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. All 70 module bodies are marked 1:1.
The 78 unknown bodies are EH catch funclets and `SEH_1000fff0..10010180`
thunks at function tails; they are not separate module `FUNCTION` markers.
The 145 LIBRARY markers are the inventory library bodies plus the explicit
`0x1000931c __DllMainCRTStartup@12` marker; `--check-catalogue` lists only
library/EH non-module markers in its review list.

Exact rows (29): `CANNON_BASE` ctor/`Init`/`Set6`/`SetValue`/`ProcessMessage`/
`f4`, Entity folded `ProcessMessage`/`f4`/`f5`/`Init`/scalar deleting
destructor, `CreateEntity`, `CANNON::` scalar deleting destructor,
`CANNON_KEYTABLE::Find`, `CANNON_IDF` ctor/scalar deleting destructor/dtor/
`Close`/`LoadIndex`, `CANNON_LIGHT` ctor/scalar deleting destructor/dtor,
`CANNON_SHIP::AddItem`/`FindItemIndex`/`GetItemCount`/`ConsumeItem`/`GetSkill`,
and `CANNON_WORLD` ctor/dtor. The five vtables are exact.

## Object, interface and data layout

- `Entity` base has the standard 9 virtual slots (`COMMON_H/entity.h`);
  `CANNON_BASE : Entity` adds `SetValue`/`Set6` (vtable `0x100110c8`, 11
  slots); `CANNON : CANNON_BASE` is at `0x10001150`, vtable `0x10011514`;
  `CANNON_IDF` vtable `0x10011624`; `CANNON_LIGHT` vtable `0x1001162c`.
- `CANNON_WORLD` is **composition**, not inheritance: `CANNON_IDF m_idf` is
  at `m_world + 0x000` (world embedded at `CANNON + 0x158`), the world ctor
  calls the IDF ctor with the same `this`, and the 5-byte `CANNON_WORLD`
  destructor is a jump to the IDF destructor (`??1CANNON_WORLD@@QAE@XZ`).
- World tables: ships `+0x222C0` (64 x `0xE0`), cannons `+0x25B28` (32 x
  `0xAC`), nations `+0x270AC` (5 x `0x10C`), islands `+0x275EC` (48 x
  `0x11C`), officers `+0x2AB38` (16 x `0x118`), items `+0x2BCBC` (128 x
  `0xC4`), skills `+0x31EC0` (32 x `0xCC`), default string `+0x33844`;
  `sizeof(CANNON)` is `0x45D64`.
- `CANNON_LIGHT` is `0x30` bytes: `m_04/m_08/m_0C` at `+0x04/+0x08/+0x0C`,
  `CANNON_VEC3 m_velocity` (`+0x10`..`+0x1B`), `m_handle` `+0x1C`, `m_timer`
  `+0x20`, `m_node` `+0x24`, `SERVICE *m_service` `+0x28`, `m_angle` `+0x2C`.
  `Launch` uses local `CANNON_VEC3 color`/`pos` copies and `Update` copies
  `m_velocity` into a local vector before scaling, matching the reference
  `FORT_CANNON_GUN` family shapes.
- `CANNON_KEYTABLE` entries are `0x14` bytes at `+0x104`: `key` at `+0x0C`,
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
- `GetBortFromAngle` and `GetBortFromAngleForShip` are `__stdcall` (`retn 4`;
  symbols `?GetBortFromAngle@CANNON@@SGHM@Z` /
  `?GetBortFromAngleForShip@CANNON@@SGHM@Z`) and swap sector results 1/3.

## Semantic notes verified against `ref/`

- `CANNON_IDF` ctor assignment order is `m_recordCount`, `m_hFile`,
  `m_header2`, `m_offsets`, `m_keys`, `m_currentRecord`, `m_cacheCount`,
  `m_cacheNext`, `m_cacheEnabled`; matching that order closes the constructor
  to 100%. Cache insertion wraps at 32, caps field count at 32, and the
  `.idf` record size is `132 * fieldCount + 4`.
- `CANNON_SHIP::FindItemIndex`, `GetItemCount` and `ConsumeItem` walk 128
  entries as 32-byte names inside a 4096-byte table, re-testing the pointer
  each iteration (`while (offset < 4096)` with the recovered loop shape);
  these plus `GetSkill` reach raw 100%. `GetSkill` returns index 9 as
  `m_penalty`, rejects indices outside 0..8 with 1, sums six officer stat
  arrays, subtracts penalty, and clamps negative results to 0.
- `CANNON_WORLD::LoadShips` clears `m_ships`, initializes `m_maxShipClass` to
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
  `0.3f` for matching angles and `0.1f` otherwise.
- `ProcessMessage` handles 2028 (`UnloadCannons` on changed ship name, local
  `CANNON_IDF` lookup in `resource\worlds\goods.idf`, `firerange_modificator`
  to `m_fireRangeMod`, 2034 event), 3026 (`m_354AC = 1`), 2003
  (`AcceptStateChanges`), 14 (`AddCannon` with two by-value vectors), 21
  (`Add_Object` command 1 / `Del_Object` command 2), 515 and default.
  `Realize` keeps its reference debug string `CANNON::Execute(DWORD dtime)`.
- `CalculateAllSkills` uses the reference float-operation order and clamps:
  get skills 3/4/5, clamp to 9 / 9 / 9, clamp negative to 0, scale accuracy
  by `upgradePerPoint * 0.0099999998f`, recompute reload time from the ship
  weapon type, clamp reload to min, compute firing timer with
  `(1.0f - t * 0.0099999998f) * m_35548`, and clamp to min. Doing this with
  the reference float constants and expression order (no extra double casts)
  raised the row from 87.30 to 92.06.
- `CANNON_LIGHT::Launch`/`Update` use the recovered aggregate-copy source
  shape (`color`/`pos`, local `vel`); `Launch` rose from 48.94 to 90.91 and
  `Update` from 59.05 to 93.81. Callers ignore `Update`'s return value.

## Residues (compiler codegen, all statements present)

1. **`CANNON_WORLD::LoadOfficers` 26.86**: `this`/record callee-saved roles
   swap (`this` in `ebp` vs ref `ebx`, record in `ebx` vs ref `ebp`), and
   the reference emits redundant per-destination non-null guards; all field
   reads/sscanf calls/defaults/count logic are present.
2. **`CANNON::isEnemy` 35.22**: reference frame `0x68` vs ours `0x3c`;
   reference spills boolean temporaries and shares return-0/return-1
   epilogues, ours uses fewer locals and inline comparisons. Every early
   exit, friendship test, either-flag test, team-flag table lookup and
   return value matches.
3. **`CANNON::ProcessMessage` 35.27**: stack frame `0x222F8` vs ref
   `0x22310`; typed message views vs reference message-reader cursor and
   temporary slots. All five switch arms, local `CANNON_IDF`, events 2034/
   2028/2029/13 and log paths match.
4. **`CANNON::Fire` 38.19**: frame `0x3e0` vs ref `0x3f8`, local slot
   layout and expanded
   `BearingRaw`/`NormalizeAngle` temporaries differ from the reference's
   repeated inline locals; every branch, call, event, filter-list slot and
   field store is present.
5. **`CANNON::FireSingleCannon` 45.13**: stack-frame/local slot permutation
   and x87 operation schedule; constants, event formats, spread switch,
   light launch, timer formula and state clears match.
6. **`CANNON::AddLight` 53.97**: loop/stack layout and floating compare
   schedule; both nested searches and the reference `m_flagship`/`i + 1`
   quirks are preserved.
7. **`CANNON::CalculateAngleForCannon` 55.86 / `CANNON::CalculateAngle`
   55.86**: case-block ordering and inline normalization temporary slots
   (frame `0x50` vs ref `0x4c`); all three case expressions, normalization
   constants and `-1.0f` default match.
8. **`CANNON_WORLD::LoadItems` 57.14**: reference pointer-walking local
   (`i`/`v2` pair) vs indexed local and stack-slot layout; all field order,
   fallback and `%s` formats match.
9. **`CANNON::isCanFire` 57.60**: reference stack allocation is `0xc4`
   (vector/temp copies for the ship and source/dest points plus normalization
   spill slots) vs ours `0x8c`; every branch, call and final `CheckAngleX`
   match.
10. **`CANNON_WORLD::LoadIslands` 60.99**, **`LoadCannons` 63.58**,
    **`LoadNations` 66.42**, **`LoadShips` 68.29**, **`LoadSkills` 88.94**:
    loader local/pointer register roles, stack-slot colouring and loop
    induction; all fields, defaults, formats, zeroing and count updates
    match.
11. **`CANNON::GetMaximumDistance()` 61.15 /
    `GetMaximumDistance(long)` 63.22**: x87 evaluation order/local slot
    permutation (reference computes `h` from z/y/x in a different slot
    colouring and spills several temporaries); formulas, constants,
    cos/sin(-5.8f)/`-angle`, `GetFirstCannonIdxFromBort` and double return
    match.
12. **`CANNON::Realize` 63.65**: stack/local schedule and x87 spill order
    around progress/target/camera blocks; all branches, events 2029/13/2028,
    ray scans, ammo/load handling and `Fire()` dispatch match.
13. **`CANNON::f5` 67.83**: small function frame/register/temporary layout;
    `Find(0, wParam)` 4/9 handling, five bort resets and `Fire()`/mode toggle
    match.
14. **`CANNON::Del_Object` 71.88**: local pointer/index spilling and shared
    return layout; copy-last/erase/target-count logic matches.
15. **`CANNON::AddCannon` 75.38**: by-value `CANNON_VEC3` argument copies,
    register roles and base-field store schedule; sector switch, ship weapon
    override, bort slot fields and count increment match.
16. **`CANNON::UnloadCannons` 78.95**: loop/register/frame layout; timer
    computation, gun activation, `AddItem` reclaim and bort reset all match.
17. **`CANNON::LoadWeaponTypes` 83.44**: local `CANNON_IDF` frame/register
    role differences; `strtod`/`atof`/`strtol` calls and field updates match.
18. **`CANNON::isFriend` 86.90**: frame/loop/return register layout; early
    null checks, flagship equality, friend scan and `!f` guard match.
19. **`CANNON::LoadCannon` 89.36**: register/stack role layout; early active
    return, `FindItemIndex` side-effect call, `ConsumeItem` and knippels
    compare match.
20. **`CANNON_LIGHT::Launch` 90.91**: instruction scheduling within the
    aggregate `color`/`pos` copies and velocity/timer stores; all offsets,
    node kind, constants and timer 500 match.
21. **`CANNON_IDF::FindRecord` 92.04**, **`GetField` 93.62**,
    **`Open` 93.79**, **`LoadRecord` 98.06**: local temp/register order;
    all file/cache/field-loop logic and return values match.
22. **`CANNON::CalculateAllSkills` 92.06**: temporary stack slot for the
    minimum/int compare and loop register roles; formulas/clamps match.
23. **`CANNON::Init` 92.14**: local/register scheduling around service
    lookups, event registrations, target/light loops and skill lookups; all
    initializations and `LoadAll`/`LoadWeaponTypes` calls match.
24. **`CANNON_LIGHT::Update` 93.81**: timer local store order and expiry
    return value (reference leaves the `v39` result in `eax`; ours returns
    0, ignored by `Realize`); local velocity copy and segment math match.
25. **`CANNON_WORLD::FindSkill` 94.59**: loop/register/return layout; null/
    count guards and `_strcmpi` scan match.
26. **`CANNON::AcceptStateChanges` 95.38**: frame/temporary and early-return
    scheduling; ship/team flags, 2027/2034/12 events, bort counts and
    `m_33E70` state match.
27. **`CANNON::Add_Object` 96.67**: register/loop/stack layout; self id,
    entity/target-count guards, duplicate scan, flagship assignment and
    increment match.
28. **`CANNON::GetFirstCannonIdxFromBort` 97.14**: loop/return register
    layout; bort scan and fallback `m_cannonCount - 1` match.
29. **`CANNON_WORLD::LoadAll` 97.92**: branch/register layout; seven loader
    calls and error strings match.
30. **`CANNON::CheckAngleX` 98.31**: compare/return schedule; both angular
    ranges (0..0.35 and 5.8..2*pi) and `CalculateAngle` call match.
31. **`CANNON::GetBortFromAngle` 98.81 /
    `GetBortFromAngleForShip` 98.81**: small compare/branch register
    differences; both `__stdcall` boundary tests and swapped 1/3 returns
    match.

## Audit

`blindspots --module CANNON`: 296 reference procedures, 215 annotated at
start, 0 interior-only, 0 documented-unannotated; `gap-unexplained: 3`
(**0 with non-padding bytes**); Ghidra 298 procedures / 245 same-start /
51 IDA-only / 0 Ghidra-only; 2 outside-IDA starts (**0 strong**).

`structure_audit --module CANNON`: module range `0x10001000..0x10008910`
contains no `span_classes` or `unexplained_spans` entries; the 34 audit
spans (padding/data/code/unclassified) all start at `>= 0x10008a1f` in the
CRT/library region. `structure_only_strong` is empty, `code_span_starts`
contains only library `0x1000d815`, and `rtti_unmarked` is empty.

## Source files

`sd1_source/CANNON/CANNON.h` (types/layouts/interfaces), `0_data.cpp` and
`CANNON_data.h` (module strings/months), `a_idf.cpp` (`CANNON_KEYTABLE`,
`CANNON_IDF`, `CANNON_LIGHT`, `CANNON_SHIP`, `CANNON_BASE`), `b_world.cpp`
(`CANNON_WORLD` + loaders), `c_cannon.cpp` (`CreateEntity`, `CANNON::Init`,
`ProcessMessage`, `Realize`), `d_actions.cpp` (angle/bort/cannon/target/
skill helpers + `AddLight`), `e_fire.cpp` (`FireSingleCannon`, `Fire`).
`tools/recon/targets.json` changes only the CANNON row. The target row uses
`/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; `/GX` was tested and lowered Accuracy
from ~82% to ~71.6% while changing destructor/vtable shape, so the build
keeps `/GX-` (default) with explicit `try/catch` (warning C4530 expected).
