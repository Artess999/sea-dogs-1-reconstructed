# NAVIGATOR - second pass IN PROGRESS

Status: **IN PROGRESS**. The second pass completed a full typed/style cleanup
and a substantial set of source/logic corrections, but reccmp is still **not
closed**. Final RTM measurement for this pass:

- `Implemented: 100.00% (96/96)`
- `Accuracy: 73.94%`, `Progress: 73.94%` (first-pass baseline was 67.22%)
- exact rows: 39 of 96 functions / 6 of 6 vtables 100%
- 41 module rows remain below 70%; those rows are listed individually below.
- `.text` accepted/analysis parity: `0x12460` bytes on both sides.

The requested closure target (roughly 85-90% Accuracy and 60%+ exact rows) was
**not reached** in this pass. The remaining rows are not being reported as pure
compiler tie-breaks: several are still source-form/approximation residues that
need another matching pass. The module stays IN PROGRESS.

## Build and checks (RTM)

Build: `$env:SD1_TC='rtm'; .\tools\recon\build.ps1 -Target NAVIGATOR`.

- `python tools\reccmp\build_debug_vc6.py --target NAVIGATOR --skip-build`:
  `.text 0x12460 bytes on both sides`, accepted/analysis instruction parity.
- `reccmp --target NAVIGATOR --nolib --json ... --html ...`:
  `Implemented 100.00% (96/96)`, `Accuracy 73.94%`, `Progress 73.94%`.
- `reccmp-datacmp --target NAVIGATOR --all --verbose`:
  `Variables: 363. Issues: 0` (all data markers still match/rename-clean).
- `reccmp-verexp --target NAVIGATOR`: empty, exit 0.
- `reccmp-vtable --target NAVIGATOR`: `Vtables found: 6`, `100% match`
  (`NAVIGATOR_BASE`, `Entity`, `NAVIGATOR_IDF`, `NAV_CLOCK`, `NAVIGATOR`,
  `NAV_CLOCK_MANAGER`).
- `blindspots.py --module NAVIGATOR`: `blind: 0 procedures, 0 bytes`,
  `gap-unexplained: 0 (0 with non-padding bytes)`, `0 strong` outside starts.
- `structure_audit.py --module NAVIGATOR`: in the module code range
  `0x10001000..0x1000c84f` the only span is the 3-byte padding at
  `0x100076d1`; the `code`/`unclassified` spans reported by the tool are all
  CRT/library code above the module range; unmarked RTTI none.
- `annotations_lint.py --strict --refs ref/MODULES`: exit 0.
- `ref_inventory.py --check-catalogue reccmp/annotations/NAVIGATOR.cpp
  --target NAVIGATOR`: clean, all module bodies catalogued.
- `toolchain_fingerprint.py --target NAVIGATOR`: `LIB-DIFF` only (link
  8447 vs reference 8168, CRT product 12/7291); compiler products match
  `0x0a/0x0b/8168`.
- No compiler warnings in the final RTM build.

## Style/type cleanup completed in this pass (Part 1)

* `NAVIGATOR.h`:
  * replaced the opaque map grid `m_o566FC[0x10000]` with
    `byte m_mapGrid[256][256]`; renamed `m_buf[0x4000]` to
    `m_mapScratch[0x4000]` (it is only cleared in `Init`, never otherwise
    accessed);
  * replaced the `0x72724..0x72808` integer/character blob with
    `NAV_SKY_EVENT m_skyEvent`; replaced the waypoint target floats with
    `NAV_VEC3 m_waypointTarget`; replaced UI map byte arrays with
    `NAV_MAP_DESCRIPTOR m_startMap` / `m_viewMap`;
  * replaced UI damage/charge/panel/row raw arrays with typed `RECT_F`,
    `NAV_DAMAGE_LAYOUT`, `NAV_CHARGE_BAR`, `NAV_PANEL_BAR`, `NAV_UI_ROW`;
    renamed `m_oXXXXXX` fields throughout to semantic names
    (`m_worldScale`, `m_mapTextureId`, `m_currentShip`, `m_nodeCount`,
    `m_classTextures`, view/compass/target/UI fields, etc.);
  * gave `NAV_VERTEX` proper `float z; float rhw;` fields (removed integer
    stores into floats and all C4305 warnings);
  * renamed zero-only `NAV_CLOCK_MANAGER` byte arrays to `pad_*` and grouped
    its `0x178..0x4AF` clear region into `m_clockState` so the constructor
    clears the complete reference `0x338` range; `m_1CC` became
    `m_clockState.m_state`.
* `j_process.cpp`: replaced raw payload pointer arithmetic (`p[1]`, etc.)
  with typed message structs (`NAV_MSG_WAYPOINT`, `NAV_MSG_CAMERA`,
  `NAV_MSG_MAP_DESC`, `NAV_MSG_SKY_EVENT`, `NAV_MSG_COMBAT`,
  `NAV_MSG_TARGET_POS`, `NAV_MSG_FLOAT`, etc.); `SendTargetEvent` and
  `NAVIGATOR_API::a47` now use `NAV_EVENT_PACKET`; raw `memcpy` of the
  516-byte event and descriptor payloads became typed struct copies.
* `h_mapui.cpp`: `SendTargetEvent` no longer casts `(int *)v63/v76`; event
  packet is a typed buffer; map descriptors are copied as typed structs.
* `d_map.cpp`: `InitMap` takes `byte *grid`; removed `(byte *)grid` and
  all `(char *)&m_map...` aliases; path/marking code uses `NAV_POINT` and
  typed grid indexing.
* `b_idf.cpp`, `e_entity.cpp`: replaced C-style `malloc`/service casts with
  `static_cast<...>`; no raw `(int *)`, `(char *)`, `(byte *)`,
  `(dword *)`, `(float *)`, `(void *)` memory/offset casts remain in the
  module (only function parameter types like `void *`/`char *` remain).
* Removed remaining `(void)` discarded parameters in `a_base.cpp`/`e_entity`
  stubs; `goto` remains only as the allowed `found` path in
  `FindNearbyPoint`; no `volatile`, inline asm, `#pragma` or dummy variable
  hacks remain.

## Functions/rows corrected and verified in this pass (Part 2 highlights)

* `BuildQuad`: changed the six quad helpers to the reference `void` return
  semantics (the reference EAX leftovers are compiler artifacts, not return
  contracts), matched the inline vertex initialization loop and assignment
  order. `BuildQuad` 100%, `BuildQuadColor` 100%, `BuildQuadU`/`BuildQuadU2`
  ~95%, `BuildQuadRot` ~95% (`BuildRotatedQuad` still 33.54%, see below).
* `BuildRotatedQuad`: fixed the actual texture U array from `{0,0,1,1}` to
  `{0,1,1,0}` and corrected the rotation transform to
  `x'=a5+a7*x+a8*y`, `y'=a6+a7*y-a8*x`; still source-form/register residue.
* `UpdateCompassUV`/`RotateCompassUV`: removed double promotion where the
  reference uses float x87 ops, reordered the +0.5 accumulator, fixed
  `m_compassA/B` writes. `RotateCompassUV` 100%, `UpdateCompassUV` 69.23%.
* `ReduceMip`: restored the reference two-stage 2x2 copy into a local
  signed `block[4]` followed by signed-shift accumulation and division.
  38.10% -> 76.84%.
* `FindKey`: rewrote hash accumulation as `v4 += c; v4 += v4 << v5;` and
  the table scan as an indexed loop; 47.06% -> 92.31%.
* `NAVIGATOR_IDF::Open`: source shape checked; 94.44% (branch layout only).
  `LoadIndex`: hoisted `v5 = m_fieldCount` as in pseudocode; 97.44% -> 100%.
* `NAV_CLOCK_MANAGER` constructor: fixed the missing contiguous zero range by
  introducing `m_clockState` (0x338 bytes); 97.78% -> 100%.
* `GetItemCount`: restored the reference item-name null/offset loop and
  explicit bounds check; 80.52% -> 84.34%.
* `GetSkill`: corrected the invalid-index guard to `index < 0 || index >= 9`
  (reference `cmp 9; jge`); 77.14% -> 80.00%.
* `IsFriendlyTarget`: operand order/layout adjustment; 76.92% -> 79.49%.
* `NAVIGATOR_SHIP_DATA` / `NAVIGATOR_IDF`/`NAV_CLOCK_MANAGER`: removed
  C-style casts and fixed the clock-manager clear region so the data/picture
  remains consistent with the reference layout.
* `NAVIGATOR::f5`: fixed the 522 branch to use `SHIWORD(wParam)` (the old
  code used `lParam`), restored float scale/zoom arithmetic and the outer
  dispatch/result shape; 18.29% -> 46.06% (remaining difference is the
  compiler's late callee-save/register layout, not missing calls).
* `NAVIGATOR::UpdateCompass`: replaced the double-promoted angle math with
  the reference float constants, removed x/y initialization from the vertex
  constant loop, and inlined the angle normalization; 37.98% -> 57.71%.
* `NAVIGATOR::LoadMap`: corrected branch order and the map-file branches
  (read/write/create), matched the reference scale/entity/grid loops and
  extension append; 46.72% -> 66.79%.
* `NAVIGATOR::AddTarget`: fixed a real behavioral bug: the old code reset
  timers/flags even when the target already existed; the reference returns 1
  immediately on existing targets and only initializes a newly appended
  record. (Similarity currently 48.74%; source-form residue.)
* `NAVIGATOR::RemoveTarget`: link-scan loop rewritten around the reference
  `links[16]` scan followed by the found-target swap; 47.19% -> 40.49% score
  change is source-form/layout, logic checked against pseudocode.
* `NAVIGATOR_MAP::NextDir`, `StepDir`, `StepToClear`, `BuildPath`, `AtTarget`,
  `Offscreen`, `LineClear`, `LineClearTarget`, `CheckPoint`, `ScanBlock`,
  `FindPath2`, `FindPath3`, `PrunePath`: all branches, offset fields, grid
  masks, Bresenham steps, 2048/0xFFFF limits, `StepDir`/`StepToClear` calls,
  and `m_temp`/`m_path` buffers were checked against the reference
  pseudocode. The remaining differences are source-form/layout (loop/pointer
  shape and register allocation); no missing call or constant was found in
  this pass. `Offscreen` improved 28.81% -> 42.62%; `MarkPath` remains
  18.18% after switching to the reference pointer loop.

## Every row still below 70% (concrete status)

The scores below are the final pass-2 RTM scores. “Present” means the
reference branches, calls, constants, fields and loop limits were checked
against the pseudocode/asm; “unresolved” means this pass did not fully source
match it and it remains unfinished work.

| Address | Row | Score | Status / concrete explanation |
|---|---|---:|---|
| 0x1000c3b0 | `FindPath3` | 14.48 | Present: both search halves, `StepDir` directions 0/1, `NextDir`, `LineClearTarget` calls, 2048 temp limit, distance comparisons, path/temp copies and `a10` success/fail flags are in source. Remaining mismatch is the large control-flow/register rewrite vs reference gotos/stack layout; unresolved source form. |
| 0x1000ba10 | `MarkPath` | 18.18 | Present: width/count/height-half, `m_temp` pointer walk and exact `grid[x + width*y + width/2] = value` store. Reference uses a pointer temp and a different register assignment; our rewrite changed the score but has not reached closure. |
| 0x1000ba70 | `AtTarget` | 20.63 | Present: height loop, row offset update, previous/next grid condition (`a3`/`a4`), flag toggle on `grid[x]==a3 && grid[x+1]==0`, and `grid[x]=a2`. Reference uses gotos; ours has the same structured conditions but different branch layout. |
| 0x1000be40 | `CheckPoint` | 21.12 | Present: Bresenham init (`abs`, clamp 2048), boundary zero sampling, `*a8=0`/counter reset/run test `>=a6 && step > a7`, zero count return. Source form differs in branch/register allocation. |
| 0x1000b750 | `StepDir` | 28.75 | Present: both turn directions, 8-step loop, `m_width/2`/`m_height/2` coordinate centering, bounds and grid tests, final/8th-step return values. Reference goto loop structure differs from our while/break form. |
| 0x1000c760 | `PrunePath` | 28.77 | Present: all `LineClear` point pairs, `v3` farthest-clear index, path rewrite loop, final copy and `m_pathCount > v10` return. Still source-form mismatch after our edits. |
| 0x1000bfe0 | `ScanBlock` | 31.97 | Present: 2048 clamp, boundary-to-zero load, `v8/v27` x synchronization, `v29` fractional y accumulator, block-hit output and `a6/a7/a8` outputs. Reference goto/branch layout remains unmatched. |
| 0x10003500 | `BuildRotatedQuad` | 33.54 | Present/fixed: `{0,1,1,0}` U array, `{0,0,1,1}` V array, half-size calculation, 4-vertex loop, center/rotation transform, 5-vertex `memcpy` and `&v[4].y` return remnant. Reference source stores arrays in x87 slots and uses pointer-walking; still mode/source-form mismatch. |
| 0x1000b5f0 | `StepToClear` | 36.44 | Present: initial `StepDir(...,1)` with `a-1,a-1` probe, validation, 8-direction array init and 128-pass clear search, `a2` return. Reference uses `goto LABEL_9`/`LABEL_19`; our structured equivalent yields different code shape. |
| 0x1000c180 | `FindPath2` | 36.75 | Present: start/end validity checks, `ScanBlock`, `FindPath3` retry loop (255 max), `PrunePath` loop (16 max) and path bounded update. Still source-form/control-flow residue. |
| 0x100011d0 | `NAVIGATOR_IDF` scalar deleting dtor | 37.50 | Reference inlines destructor body into scalar deleting dtor. Our source keeps the out-of-line destructor (needed to keep the 100% normal `~NAVIGATOR_IDF` row) so the scalar dtor emits a call; the body is identical. Tried inline header definition: scalar dtor 100% but normal dtor symbol disappeared (95/96); reverted. Genuine unresolved compiler/source-shape conflict. |
| 0x10005700 | `NAVIGATOR::f4` | 37.71 | Calls/fields checked against `10005700.c`: quad drawing/status/info panels, `v76` save/restore, compass/map/compass-gear overlays, coordinator readouts are all present. First-pass local temporaries and `v76` zeroing/stack layout still differ substantially; unresolved source form. |
| 0x1000bce0 | `LineClearTarget` | 37.74 | Present: bounds-safe grid byte load, target compare before stepping, Bresenham counters/clamp, and return 1/0. Branch/register layout differs from reference. |
| 0x1000bba0 | `LineClear` | 38.40 | Present: Bresenham setup, width/height centered sampling, non-zero obstacle check, 2048 limit and return values. Reference stack-local/register shape differs. |
| 0x10008650 | `CanTarget` | 39.02 | Present: id/current checks, `a40`, `m_shipData`, friendly/category guards (`0/1/2` valid), nation ally/enemy logic, boarding flag 2 and `m_abordageResults` test. Reference compiler turns category guard into `cmp 2/0/1` chain; our form differs. |
| 0x1000b550 | `NextDir` | 39.66 | Present: equality/+x/+y/negative branches for direction 0/1/3/4/6/7, turn +/- with wrap 7, `g_dirs[dir]` lookup and return. Reference goto/branch allocation differs. |
| 0x100089d0 | `FindNearbyPoint` | 40.46 | Present: island/fort ids, `s37`, NaN/grid-step throws, `s31` radial search loops, target check `CheckTargets`, max 0xFFFF, both radius step sets and allowed `found` cleanup. Still large source/register/layout mismatch. |
| 0x10008260 | `RemoveTarget` | 40.49 | Present: 16-link search/clear, `m_targetCount` reload, id search, swap from last record, last-record id=-1 and decrement. Logic checked; source-form/loop layout residue. |
| 0x1000bb10 | `Offscreen` | 42.62 | Present: width/height/halfs, row offset, target scan, out coordinates `col - width/2`, `row - height/2`, 0/1 returns. Pointer/loop source shape differs. |
| 0x10006d80 | `NAVIGATOR::BuildMapData` | 43.01 | Header/level size loop, land texture lookup, no-texture and texture conversion branches, border masks, `ReduceMip`, mipmap averaging, writes and cleanup are present. Remaining mismatch is source-form/register layout and loop/pointer shape. |
| 0x10007470 | `NAVIGATOR::f5` | 46.06 | Fixed `wParam` use in 522 branch and float zoom math; all key-table cases (5,6,7,8,16,17,18,21,88, default), 257 releases and zoom clamp are present. Compiler callee-save/register/epilogue layout differs (late EBX push in reference), unresolved source form. |
| 0x10008e20 | `NAVIGATOR::UpdateGame` | 46.10 | Present: srand tick, ship/world entity setup, grid snapping, event 14, FindNearbyPoint, view angle, camera/angle modes, boarding/combat events/readouts and status. First-pass source still has many expression/precision/source-order differences; unresolved. |
| 0x100078d0 | `NAVIGATOR::DrawMap` | 46.44 | Present: tool setup, quad/compass/map-grid/wind drawing, target markers and textures, route/target flags. Source-form/register and helper call layout still differ; unresolved. |
| 0x100037e0 | `NAVIGATOR::ProcessMessage` | 48.16 | Present: all major message types (14,19,21,23,256-258,514,516,2004,2009,2020,2026-2028,2031-2034,3019-3020), two IDF objects, event packets, payload copies and return values. Our rewrite has large source-order/stack-layout differences (reference has two full IDF frame slots at specific offsets); unresolved. |
| 0x100081b0 | `NAVIGATOR::AddTarget` | 48.74 | Behavioral fix applied: existing targets now return 1 without resetting timers/flags; new target zeros fields in reference order and increments count. Register/prologue layout remains different. |
| 0x100088b0 | `NAVIGATOR::CheckTargets` | 54.14 | Present: target list iteration, bounds/visibility/line checks, nearest candidate scoring/filter and output selection; source form still needs work. |
| 0x100048e0 | `NAVIGATOR::Realize` | 56.45 | All major sequence blocks are present (target timers/flags, target scan, fort/fot cannon timers, zoom, nearest target/other distance, boarding/abordage logic, status flags, UpdateTargets, waypoint path dispatch). Large first-pass expression/order differences remain; unresolved. |
| 0x10001ad0 | `NAVIGATOR::Init` | 57.09 | Present: services/key table, world load, all state initialization, IDF/world/ui texture/font/panel/damage/charge/command setup and calls. Remaining differences are first-pass local/temporary/stack/float form, not missing calls found in the inspected sections; still unresolved for closure. |
| 0x1000b920 | `NAVIGATOR_MAP::BuildPath` | 57.65 | Present: `StepDir` loop, start/end checks, `NextDir` target update, temp/path writes, 2048 limit and count return. Reference uses gotos/pointer shape; ours structured equivalent differs. |
| 0x10006510 | `NAVIGATOR::UpdateCompass` | 57.71 | Float angle/constant fixes and vertex init cleanup applied; tri strip, track scan, atan2/normalize, target2 sound and service calls present. Stack/frame/register allocation still differs. |
| 0x100072d0 | `NAVIGATOR::SelectAmmo` | 58.72 | Ammo counts, name table lookup, selected index guard, event 2028, ship name copy, `islands_x.idf` `firerange_modificator` parse and close are present. Source order/stack layout differs. |
| 0x10001970 | `$CRT_CPP_Initializer(1)` | 60.00 | Global `NAV_CLOCK_MANAGER` initializer shape differs (VC6 splits constructor/call-jmp/atexit thunk when global is defined in this TU order); tried moving file/static/inline variants without producing the reference single combined function. |
| 0x10001990 | `$CRT_CPP_Initializer(2)` | 0.00 | This is the compiler static-init/cleanup slot; our generated atexit callback is inlined correctly (`m_clockState` vtables) but symbol chunk ordering/numbering differs from reference (`call+jmp` split). Not a source logic issue; unresolved compiler emission shape. |
| 0x10008330 | `NAVIGATOR::BuildMapMask` | 60.78 | Grid nonzero->0xFE pass, 1..253 loop, `Offscreen` 254 probe, `BuildPath`, `MarkPath(255)`, `AtTarget(i,255,254)`, `MarkPath(0)` all present. Source loop/register differences remain. |
| 0x100083c0 | `NAVIGATOR::UpdateTargets` | 62.30 | Flags/timers, current id lookup, `a84` flag events, grid flag/CheckPoint logic and marker updates present; source form still differs. |
| 0x10008780 | `NAVIGATOR::SendTargetEvent` | 63.54 | Typed packet fix applied; copying `data->m_message.head.id` bytes, friendly target loop, `IsFriendlyTarget`, current exclusion, `a40`/ProcessMessage dispatch, selected target fallback all present. Source layout differs. |
| 0x100017f0 / 0x100018b0 | `NavParseInt` / `NavParseFloat` | 65.22 | Reference uses a shared LABEL_8/goto parse block and `p - text` buffer indexing; we kept the clean duplicate-return structured form (goto only allowed in FindNearbyPoint). All branches/limits/returns/atoi/atof present; source-form residue. |
| 0x10009cf0 | `NAVIGATOR_WORLD::~NAVIGATOR_WORLD` | 66.67 | Reference is a thunk `jmp NAVIGATOR_IDF::~NAVIGATOR_IDF` with no WORLD vtable store. Our explicit out-of-line empty dtor emits a WORLD vtable store then jumps; removing it loses the symbol row (95/96) and inline declaration does not emit the thunk. Known compiler-shape residue. |
| 0x10006910 | `NAVIGATOR::LoadMap` | 66.79 | Branch order, extension append, ocean/non-ocean file read/create paths, entity scale, radial grid generation, `BuildMapData`/`BuildMapMask` calls all fixed/checked. Remaining stack-frame/loop-variable shape differs (reference uses mixed int/float aliases and a 0x48 frame). |
| 0x10003650 | `NAVIGATOR::UpdateCompassUV` | 69.23 | Float arithmetic/order fixed; all 84 source->A/B UV writes and trig/center values present. Extra 8-byte local spill frame vs reference keeps it just under 70%. |

## Other remaining known residue (>=70%)

* `NAVIGATOR_WORLD::NAVIGATOR_WORLD` 96.30% (extra WORLD vtable store,
  same destructor/vtable issue as above);
* `NAVIGATOR_IDF::Open` 94.44% (branch layout of the redundant `if (!h)`
  path);
* `NAVIGATOR::~NAVIGATOR` 90.32% (normal inline/temporary call layout);
* `NAVIGATOR_WORLD::RandomShip` 89.26% (load order of `m_shipCount` before
  flag branch);
* `NAV_CLOCK::NAV_CLOCK` 79.01% (register assignment for constants 1/-1);
* `NAVIGATOR::UpdateModeText` 75.11%, `InitMapTexture` 80.68% (source
  ordering/stack layout).

## Layout notes (unchanged)

* NAVIGATOR total size `0x7F438`: base `0x158`, outer pointers
  `+0x158..+0x168`, `m_idf` outer `0x16C` (`0x222C0`), `m_world` outer
  `0x2242C` (`0x442DC`), `m_map` outer `0x66708` (`0x17A90`), `m_ui` outer
  `0x7E198` (`0x12A0`).
* Map arrays: compass verts 5 @ outer `0x7B548`, `m_compassA[84]` @ `0x7C070`,
  `m_compassB[84]` @ `0x7CAF0`, `m_compassSrc[84]` @ `0x7D570`, targets 256
  (stride `0x84`) @ `0x73134`, waypoints 32 @ `0x728A8`, routes 64 @ `0x72C2C`.
* Map grid is now typed `byte m_mapGrid[256][256]` at outer `0x566FC`.
