# NAVIGATOR - FindNearbyPoint functional identity note, reccmp IN PROGRESS

Status: **IN PROGRESS** (target closure still open). Current RTM measurement:

- `Implemented: 100.00% (97/97)`
- `Accuracy: 96.35%`, `Progress: 96.35%`
- `.text` accepted/analysis parity: `0x12520` bytes on both sides
- `datacmp` 22 variables / 0 issues, `verexp` empty, 6/6 vtables 100%
- C4715 is expected for `SendTargetEvent` (reference leaves EAX unchanged on non-return paths); existing `h_mapui.cpp` C4244 warnings remain

## OUR-BUG corrections (2026-12-31)

Group-8 validation OUR-BUG fixes applied (minimal source changes, `ref/` oracle):

1. `NAVIGATOR::Execute` (`e_entity.cpp`): boarding alignment threshold `0.82` -> `0.82f`, so the double comparison uses the reference `dbl_100141D8 = 0.8199999928474426` (`(double)0.82f`). Row `0x100048E0` rises 0.845371 -> 0.846389 (84.54% -> 84.64%); module Accuracy/Progress 96.345099% -> 96.346148% (reported 96.35%).
2. `NAVIGATOR::DrawMap` (`h_mapui.cpp`): quad scale constant `1.273239544735163` -> `1.2732395447351628`, matching reference `dbl_100142D8` bit-for-bit (`83 c8 c9 6d 30 5f f4 3f`). No instruction-level row change (0.811075 stays); the constant-pool value now equals the reference.
3. `NAVIGATOR_WORLD_DATA::m_musicNames` (`NAVIGATOR.h`): `char m_musicNames[4][0x40]` plus `byte unk_33A84[0x700]` replaced by `char m_musicNames[32][0x40]`; span/layout unchanged (`0x800`), matching the reference clamp `m_classCount <= 0x20` and `0x40` row stride. No row change; `PLANE` includes the header and was rebuilt with identical metrics.

Verification after the fixes: `Implemented 100.00% (97/97)`, Accuracy/Progress 96.35% (96.346148%), `.text` parity `0x12520`, `datacmp` 0 issues, `verexp` empty, annotations lint clean; no row below baseline.

## Kept string globals

- Current annotations have 22 `GLOBAL` markers, all numeric/pointer/table
  globals: `_TI2PAD`, `g_minZoomScale`, `g_gridStep`, `g_minDistanceToEnemy`,
  `g_distanceBetweenShips`, `g_fireRangeModifier`, `g_unk_15098[12]`,
  `g_ammoItemNames[4][32]`, `g_townNationData[211]`, the four
  `g_ammoItemName*` arrays, `g_months[12]`, `g_defaultFieldValue[2]`,
  `g_dirs[8][2]`, `g_babaBottomTexture`, `g_babaTopTexture`, `g_fantomId`,
  `g_clockManager`, `g_combatShips`, `g_keyTable`; the module's 342 string
  literals are `STRING` markers.
- The earlier five kept string globals (`g_keyLeftCharge`, `g_keyBackCharge`,
  `g_keyRightCharge`, `g_sunEntityName`, `g_eventFormatFfl`) no longer exist
  in the source or catalogue: `j_process.cpp:19-20` uses local
  `"sun"`/`"ffl"` pointers and the key buffers are inline literals.
- Current verification: `.text` parity `0x12520`, 103 report rows (97/97
  implemented), Accuracy/Progress 96.35% (96.346148%), 16 residue rows below
  100; `datacmp` 22 variables / 0 issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR_MAP::ScanBlock` 41.31% -> 51.32% (2026-12-27)

Rechecked `0x1000BFE0` against `ref/rea/ida/NAVIGATOR/asm/1000BFE0.asm`,
the IDA/Ghidra pseudocode and the raw reference disassembly. All logic remains
functionally identical: dx/dy setup, signed step selection, abs/max clamp at
2048, zero-step failure, centred sample bounds and byte grid read, both
Bresenham error updates, curX/sampleX and curY writebacks, iteration-limit
failure, and the hit/fail `hitValue`/`hitPoint`/`prevPoint` writes. The
canonical `?ScanBlock@NAVIGATOR_MAP@@QAEHHHHHHHPAH2H@Z` signature and argument
order (`startX, startY, endX, endY, prevPoint, hitPoint, hitValue`) were rechecked against
the `FindPath2` call sites; no reference string names this method or its
parameters.

Source-form changes recovered from the reference body and RTM probes:

1. Replace the `sumErrorY` temporary with the direct
   `errorY += absDy;` / `if (errorY > steps) { errorY -= steps; curY += stepY; }`
   form, matching the reference immediate errorY store and subtract branch
   (41.31% -> 44.59%).
2. Move `int storedX = startX;` down below `steps` (before the clamp) and put
   `curY = startY` ahead of `stepX`/`stepY` (`curY` now gets EBP and `sampleX`
   gets EBX as in the reference), raising the row to 51.15%.
3. Place `cellValue = 0;` before `curX = storedX;` in the y-invalid branch
   and `curX = storedX;` after the grid read in the y-valid branch, matching
   the reference post-grid restore schedule (51.15% -> 51.32%).

Residue: the reference allocates `curY=EBP`, `sampleX=EBX`, `steps=ESI`,
`curX=EDI` with the X spill home in its frame (`[esp+0x2c]`), a `0x24` frame,
`cellValue` in the startX argument slot and the common cell-value check block
(`mov eax,[slot]; and eax,0xff; jnz`). Our RTM build allocates `curX=EBP`,
`storedX=EDI`, `sampleX=EBX`, `steps=ESI`, spills `curY` to the startX argument
slot, uses a `0x18` frame with `cellValue` in a frame slot and `stepX`/`stepY`
in argument slots, and its `/Og` pass jump-threads the constant-zero cell
paths (testing AL in the grid path instead of joining at the common byte
check). Every branch, call and statement is present; the remaining difference
is VC6 register/stack-slot allocation and the zero-branch threading tie.
Declaration/initializer order probes (single moves and randomized multi-move
sweeps) and expression/loop-form probes did not move the remaining roles.

Module measured Accuracy **96.35%**, Progress **96.35%**, Implemented
**100.00% (97/97)**, `.text` parity `0x12520`, `datacmp` 359 variables / 0
issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR_MAP::CheckPoint` 49.66% -> 63.01% (2026-12-27)

Rechecked `0x1000BE40` against `ref/rea/ida/NAVIGATOR/asm/1000BE40.asm`,
the IDA pseudocode and the raw disassembly. Functional identity remains
unchanged; the canonical `?CheckPoint@NAVIGATOR_MAP@@QAEHHHHHHHPAH@Z` symbol
and argument order (`startX, startY, endX, endY, minRun, minSteps, blocked`) are still
correct, with no strings naming the method or its parameters in the reference.

Source-form changes recovered from the reference local-home and store order:

1. Declare `int iter = 0;` before `dy` and move `int errorX = 0;` below the
   `steps >= 2048` clamp. This reproduces the reference register roles
   (`this` in EBX, `errorX` in EBP, `errorY` in ECX, `startX` in EDI) and removes
   the spilled `errorX` slot from the loop.
2. Store `*blocked = 0;` before `++runLength;` so the reference
   `inc eax; mov [blocked],0; mov [runLength],eax` order matches.

Residue: the reference frame is `0x28` (10 locals) versus our `0x14` (5
locals). The reference spills `width`, `iter` and `curY` to frame slots,
keeps `runLength` in the startX argument slot and the byte cell temp in the endX
slot, and carries two dead local stores (the startX copy and the zero-extended
cell temp); it also splits the early and loop-limit `return 0` epilogues.
Ours keeps `stepX`/`runLength` and `curY` in argument slots, folds the cell
read into a direct byte compare, and merges the two zero-return epilogues.
Every branch, handler, call and statement is present; the remaining
difference is VC6 `/Og` stack-slot allocation/spill and block-layout residue.

Module measured Accuracy **96.34%**, Progress **96.34%**, Implemented
**100.00% (97/97)**, `.text` parity `0x12510`, `datacmp` 359 variables / 0
issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR::DrawMap` 70.58% -> 81.11% (2026-12-27)

Functional identity against `0x100078D0` is unchanged; source-form changes
recovered from the reference body raised the row to **81.11%** (module Accuracy
and Progress **95.89%**, Implemented **100.00% (97/97)**, `datacmp` 359
variables / 0 issues):

1. Zero `quadRect` with `memset(&quadRect, 0, sizeof(quadRect))`; VC6 expands it
   to the reference `xor eax,eax` plus four `mov [quadRect+i],eax` stores
   interleaved with the callee-save pushes and reproduces the reference register
   choices in the render-state setup loop.
2. Group the `refScreenX`/`refScreenZ`/`refAngle` initialisers and assignments in
   reference order (matrix fields first, then `refAngle`, `cos`, `sin`) so the
   compiler keeps the reference `fst refAngle`/`fcos` sequence.
3. Use `float` for `clampedScaleX`/`clampedScaleY` (with `double` `absScale*`),
   reproducing `fld st(0); fsubr const` for `extentYMin` and the clamp branches.
4. Reorder the first-quad scale/rectangle calculations to the reference x87
   evaluation order (frame now matches `0x140`, and `compassCenterX` is spilled
   to its scalar slot); compute `markerCenterX`/`markerCenterY` before
   `markerRect`.
5. Invert the fort and marker-colour branch conditions and declare the target
   `targetIndex` before the `targetCount` test, matching the reference branch layouts.

Residue: VC6 stack-slot density ordering still permutes most scalar slots and
swaps the `results`/`saved` arrays; the first-quad `mapScale*`/`quadHalfHeight`
spill sequence, marker rotation call argument scheduling, `markerDx` subtract
form, wind-compass `rotatedY` spill, and the documented missing-return
`xor eax,eax` (see `docs/original-engine-bugs.md` #11) remain compiler
scheduling/register-allocation ties. No missing branch, call or statement
remains.

## `NAVIGATOR::BuildMapData` 74.08% -> 95.08% (2026-12-27)

Functional identity remains intact and the source form now reproduces the
reference stack layout and instruction stream except for three register/scheduling
ties. Source changes recovered from the reference bodies (`0x10006D80`, IDA asm
and pseudocode, and targeted `/FAs` probes):

1. Reuse one function-scope loop variable `i` for both texture pixel loops and
   the mipmap level loop. This reproduces the reference slot-0x10 symbol with nine
   references and makes the whole local frame match (`mem` 0x28, `srcBot` 0x1c,
   `dest` 0x20, `srcTop` 0x24, `top` 0x2c, `bot` 0x30, `out` 0x34, `count` 0x38,
   `srcOff` 0x40, `hdr` 0x5c..0x6c).
2. Swap the textured branch local declarations to `value` (grid) then `texel`
   (`texData`): this reproduces the reference texture conversion schedule and
   register order (the branch now matches instruction-for-instruction).
3. Take mipmap `w`/`h` from `hdr.width`/`hdr.height`, declare `dstOff` before
   `srcOff`, and order the row pointer updates `srcBot += 4*w; dest += w;`;
   `srcTop += 4*w;`. This reproduces the reference outer-loop init/update order
   and the `i` reload/increment sequence.
4. Implement the inner blend loop as a top pointer over `top[0]`/`top[1]` with
   `srcBot[col*2]`/`srcBot[col*2+1]` indexed loads and `dest[col]` stores: the
   loop body, expression, and update sequence match reference exactly.

Remaining residue: the inner-loop pointer copy setup is scheduled `top, out, bot`
instead of reference `out, bot, top`; the outer-loop tail assigns the `h*w`
product and `i` to `eax`/`edx` swapped relative to reference; and the first
`WriteFile` call uses `eax`/`ecx` for the `&written`/`&hdr` LEAs where the
reference uses `ecx`/`edx`. These are register/scheduling ties only; no missing
branch, call, or statement remains. BuildMapData is **95.08%** (module Accuracy
**95.49%**, Progress **95.49%**, Implemented **100.00% (97/97)**, `.text`
parity `0x12540`, `datacmp` 0 issues, `verexp` empty, 6/6 vtables 100%).

## `NAVIGATOR::Execute` 74.29% -> 84.54% (2026-12-27)

Rechecked `0x100048E0` against `ref/rea/ida/NAVIGATOR/asm/100048E0.asm` and
pseudocode. Source changes recovered from the reference body:

1. Removed the inner `return 0` so the null and normal paths share the single
   reference epilogue and callee-saved prologue.
2. Swapped the equality operands in the abordage-ship search
   (`ts->m_flagship == m_ui.m_currentShip->m_abordageShips[i]`) and used the
   direct `m_map` fields for the fort cannon id and the selected target ship
   (`m_ui.m_selectedTargetShip` reloaded from the field instead of a local
   pointer), matching the reference load/store/register sequence.
3. Restored the waypoint clearing as direct
   `waypointStart = *m_map.StepToClear(&out, &waypointStart)` (and the same
   for `waypointEnd`) without the extra pointer local.
4. Declared the geometry vectors as aggregates (`CVECTOR forward`,
   `targetForward`, `targetDir`) while keeping scalar `diffX`/`diffZ`.
   The aggregate form prevents VC6 `/Og` from forwarding the single-def
   direction divisions into the final dot-product expression, reproducing
   the reference x87 spill/operation order (stores of targetForward.z,
   diffX, diffZ, targetDir divisions before the forward length/vector block).

The row rises 74.29% -> 84.54% (+10.25); module Accuracy/Progress **95.27%**,
Implemented **100.00% (97/97)**, 7 functions aligned, `.text` parity `0x12550`.

Residue: reference frame is `0x50`, ours `0x48` (two fewer 4-byte scalar
slots). The residual diff hunks are C2 stack-slot ordering/sharing ties
(`CVECTOR` slot order and waypoint/scalar slot merge order), the currentShip
field-load order, the currentIndex post-loop compare, the duplicate fort
nation check, and x87 register-choice ties; no missing logic remains.

## `NAVIGATOR::UpdateTargets` 78.14% -> 80.22% (functional identity + stack layout pass, 2026-12-26)

Rechecked `0x100083C0` against `ref/rea/ida/NAVIGATOR/asm/100083C0.asm`,
the IDA pseudocode and the raw reference disassembly. All timer accumulation/
clamps, highlight set/reset, `GetEntity`/`SetChainField` payloads, uninitialised
`targetIndex` skip path, both loop bounds, the four matrix/scale `__ftol` conversions,
`CheckPoint(x0, y0, x1, y1, 32, 24, out)` and the `out[0]` visibility reset are
present and equivalent.

The decisive frame-layout finding is that the reference `0x1c` frame holds one
20-byte local stack object at `[esp+0x18..0x2b]` (the `CheckPoint` output
buffer): `out[0]` at `+0x18` is passed as `blocked`, `out[1]` at `+0x1c` holds
`x1`, and `out[4]` at `+0x28` holds `y0`, with the `targetIndex`/`i` spill slots at
`+0x10`/`+0x14`. Expressing the block with `int out[5]`, `out[4] = cur->y`,
`out[1] = ship->x` and `CheckPoint(x0, out[4], out[1], y1, 32, 24, out)` (instead
of separate `x1`/`y0` locals and `out[4]`) reproduces the reference frame,
all stack-slot offsets, the `__ftol`/store schedule and the entire
`CheckPoint` call/push sequence. Using `if (targetIndex != i)` also matches the
reference `cmp ebx,eax` operand order in the second loop.

Residue: `targetIndex` is still stack-resident (`[esp+0x10]`) in our first loop while
the reference keeps it in `ebx`, spills/reloads it around the `x0` block and
restores it at `0x10008618`; ours allocates `ebx` to the loop-live `4000`
constant instead, updates `targetIndex` through its stack slot and merges the two
`visibilityTimer = 0` tails. That single C2 register-allocation tie accounts for
the remaining three diff hunks (including the missing `mov ebx,[esp+0x10]` on
the `filterEnemies` skip path); no missing branch, call or statement remains.
Module measured Accuracy **94.79%**, Progress **94.79%**, Implemented
**100.00% (97/97)**, `.text` parity `0x12550`, `datacmp` 362 variables / 0
issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR::UpdateGame` 79.50% -> 82.27% (functional identity pass, 2026-12-26)

Functional identity was rechecked against `ref/rea/ida/NAVIGATOR/asm/10008E20.asm`,
the IDA pseudocode and the Ghidra dump. All camera/mode, friendly-count,
target/fort/boarding/sky-event, send-loop and state-10 logic is present and
equivalent; the canonical `?UpdateGame@NAVIGATOR@@QAEHMHH@Z` symbol, return
type and argument order were rechecked against the caller at `0x10003fd3` (the
reference has no strings naming the method or its parameters).

Source changes recovered from the reference body:

1. Replaced the two early `return 0` guards with the reference nested
   `if (m_ui.m_currentShip) { ... if (cur) { ... } }` structure, producing the
   single shared epilogue and `je` targets instead of duplicated inline
   `xor eax,eax; ret` tails; wrapped in the repo's established
   `#pragma warning(push/disable : 4716/pop)` pattern.
2. Zero-initialised `pos` and `tgtPos` with `memset(&pos, 0, sizeof(pos))` /
   `memset(&tgtPos, 0, sizeof(tgtPos))`; VC6 emits the reference
   `xor ecx/edx` plus register zero stores and the prologue/progress match
   rose from 79.50% to 81.79%.
3. Replaced `atan2(ratio, 1.0)` with `float ratio = (pos.z - camZ) / dx` and
   `atan(ratio)` in the mode blocks, written as
   `angle = HALF_PI - (float)atan(ratio)` / `3HALF_PI - (float)atan(ratio)` in
   the branches. This reproduces the reference `fdivrp`, `fld pos.x`,
   `fcomp camX`, `fld1`, `fpatan` schedule and `fld1` (not qword `1.0`),
   raising the row from 81.79% to 82.27%.

Residue: the reference frame `0x480` and arrays `0x90`/`0x290`, `pos`,
`shipHeading`, `remaining`, `spawnOffsetCount`, `offsetX` and `outTarget`
slots match, but VC6 stack-slot density sorting still places `tgtPos`
(ours `0x34` vs ref `0x28`), `cosBase`/`sinBase` (`0x28`/`0x4c` vs
`0x4c`/`0x34`), `out`+base (`0x5c` vs ref `0x3c` shared with
`baseX`/`baseZ`), `listCount`, `friendlyOffsetCount`, `defaultAngleOffset`,
`angleBase`, `offsetZ` and `shipClassId` differently; `ts` stays in EBP while
the reference spills it to `0x48` and keeps `baseY` in EBP, and `angleParam`
uses its own `[esp+0x490]` parameter home instead of a local packed into
`[esp+0x494]`. Remaining branch displacements and instruction counts follow
from these slots; no missing branch, call, statement or body remains. Module
measured Accuracy **94.76%**, Progress **94.76%**, Implemented **100.00%
(97/97)**, `.text` parity `0x12550`, `datacmp` 362 variables / 0 issues,
`verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR::UpdateCompass` 82.80% -> 83.15% (functional identity pass, 2026-12-26)

Functional identity rechecked against `ref/rea/ida/NAVIGATOR/asm/10006510.asm`,
`pseudocode/functions/10006510.c` and the Ghidra dump. The fan loop, compass
angle wrap, entity/target scans, bearing math, target marker test and render
state restore are all present. Extracting the bearing slope into
`float ratio = (ship->m_matrix[14] - shipScreenZ) / (targetScreenX - shipScreenX);`
before the `if (targetScreenX > shipScreenX)` branch reproduces the reference
`fdivrp; fld targetX; fcomp shipX; fld1; fpatan` scheduling, raising the row
from 82.80% to 83.15% (module Accuracy/Progress 94.73 -> 94.74%).

Residue: reference frame is `0x220` (8 scalar slots) vs ours `0x21c` (7);
reference slot order is `endX/endY/temp/nextAngle/centerX/centerY/oldX/oldY`
while ours is `oldX/oldY/endX/endY/nextAngle/centerY/centerX`, and the
reference fan vertex stores are ordered `x0,x1,y0,y1,colors` while ours are
`x0,y0,colors,x1,y1`. The remaining diff is C2 stack-slot coloring and
register scheduling only; no missing logic. Module measured Accuracy
**94.74%**, Progress **94.74%**, Implemented **100.00% (97/97)**, `datacmp`
362 variables / 0 issues, `verexp` empty, `.text` parity `0x12580`.

## `NAVIGATOR::ReduceMip` 100.00% closure (2026-12-26)

`0x10006C80` is now an exact 88/88 instruction match (`Accuracy 100.00%`).
The reference function returns `void` (the `BuildMapData` caller pushes its
argument and ignores EAX; the `0xFE00` in EAX is simply the loop counter left by
the outer-loop increment). With `void`, the reference prologue stores the
constant zero directly, and writing the block accesses through
`pixels + (i + column) + row * 256` / `pixels[i + column]` (with the
function-scope `const int &column = j` alias) yields the reference register
roles (`edx` = i+j, `ecx` = pixels, `eax` = block pointer) and schedule. The
per-file `/d2Loop12` setting in `tools/recon/targets.json` is still required for
the un-optimized loop shape. Header declaration and catalogue symbol updated to
`?ReduceMip@NAVIGATOR@@QAEXPAG@Z`. Module measured Accuracy **94.50%**, Progress
**94.50%**, Implemented **100.00% (97/97)**; `datacmp` 362 variables / 0 issues,
`verexp` empty, 6/6 vtables 100%, `.text` parity `0x12580`.

## `NAVIGATOR_MAP::FindPath3` 51.70% -> 69.52% (2026-12-27)

Rechecked `0x1000C3B0` against `ref/rea/ida/NAVIGATOR/asm/1000C3B0.asm`,
the IDA pseudocode and raw disassembly. Functional identity remains: both
outward scans, `memcmp` stuck checks with `*stuckFlag = 1; return 0`, temp
buffer/count/2048 overflow, `LineClearTarget` hit break, first-pass best-cost
and path copy, second-pass cost comparison, both temp-to-path copies and output
branches. The canonical header/definition/catalogue symbol
`?FindPath3@NAVIGATOR_MAP@@QAEHHUNAV_POINT@@0HHPAH1@Z` changed with the
signature below; the reference has no strings naming this method or its
parameters.

Source form recovered from the reference argument slots and local frame:

1. The four point coordinates are two by-value `NAV_POINT` parameters:
   `FindPath3(int obstacleValue, NAV_POINT start, NAV_POINT away, int targetX,
   int targetY, int *outPoint, int *stuckFlag)`. This makes VC6 create 8-byte
   parameter slots at `arg_4`/`arg_C`; the fresh scoped `step`/`nextTgt` pair
   inside the second-pass loop then packs into those dead slots
   (`lea ... [esp+...+arg_4]` / `arg_C`), reproducing the reference second-pass
   temp copies. `FindPath2` declares `prevPoint`/`hitPoint`/`cellPoint` as
   `NAV_POINT` and passes them by value, restoring the reference call setup;
   `FindPath2` remains at 91.91%.
2. Both passes are `while (1) { ... if (LineClearTarget(...)) break; }`.
   `for (;;)` and `do { ... } while (1)` trigger C2 loop inversion (a
   duplicated StepDir/memcmp block); `while (1)` does not.
3. The first-pass path copy is a plain `for` loop with no outer
   `m_tempCount > 0` guard (a block keeps the `goto second_pass` past the loop
   index legal), matching the reference single `test/jle`. The firstFound cost
   test is written `cost < bestCost` so the reference `jge` to the firstEnd
   return is the taken edge and the copy path is fallthrough.
4. The second pass mirrors the first: `next = *StepDir(&step, ...)`,
   `tgt = *NextDir(&nextTgt, ...)` and fieldwise `cur.x/y` updates.

Residue: the reference keeps the `stuckFlag` pointer in EBP across the first
loop (two distinct stuck-return blocks and out-of-line overflow block), while
this build reloads it from the argument slot and assigns EBP/EDI to the
loop-invariant target arguments; tail sinking then merges the two stuck returns
and places the overflow block inline (extra `jne`/`jmp` at both loop exits),
with the related register/schedule ties in the LineClearTarget argument setup,
NextDir nextPoint stores and firstFound cost math. The frame (`0x2c`), every local
offset, parameter-slot packing and every call/branch/statement match; the
remaining difference is VC6 `/Og` register-allocation/block-layout residue.
Module measured Accuracy **96.20%**, Progress **96.20%**, Implemented
**100.00% (97/97)**, `.text` accepted/analysis parity `0x12510`, `datacmp`
359 variables / 0 issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR_MAP::CheckPoint` 21.12% -> 49.66% (functional identity pass, 2026-12-26)

Checked `0x1000BE40` against `ref/rea/ida/NAVIGATOR/asm/1000BE40.asm`,
`pseudocode/functions/1000BE40.c` and the Ghidra dump. The body is functionally
identical: dx/dy setup, signed step selection, `abs`/max clamp at 2048, early
`steps <= 0` return, `*blocked = 1`, centred sample bounds with signed `/ 2`,
byte grid read, run-length/iteration success test, both Bresenham error wraps,
and the iteration-limit return all match. The canonical
`?CheckPoint@NAVIGATOR_MAP@@QAEHHHHHHHPAH@Z` symbol and argument order
(`startX, startY, endX, endY, minRun, minSteps, blocked`) were rechecked against the
`h_mapui.cpp` caller push sequence; the reference has no strings naming this
method or its parameters.

Source changes that raised the VC6 match from 21.12% to 49.66%:

1. Use the positive step form `(dx == 0) ? 0 : (dx > 0 ? 1 : -1)` and
   `(dy == 0) ? 0 : (dy > 0 ? 1 : -1)`, reproducing the reference
   `setle`/`dec`/`and 2`/`dec` blocks, and `(absDx > absDy) ? absDx : absDy`.
2. Do not cache `m_width` in a local: reference CSE keeps width in a stack
   slot while its ECX is occupied by the `errorY` accumulator.
3. Express the early guard as `if (steps > 0) { ... return 1; } return 0;`
   so the zero-step exit sits in the trailing epilogue with the loop and
   success blocks falling through as in the reference layout.

Residue: the reference frame is `0x28` (10 locals) with `EBX=this` early,
`EBP=errorX`, `ECX=errorY`, `ESI=steps`, `EBX=sampleX` and width/curY/iter
in local slots, plus two dead stores (the inlined startX home and a zero-extended
`cellValue` temp) and a spilled `byte cellValue`. Ours is `0x14` with
`ECX=width`, `EBP=errorY`, `errorX` in the reused startX argument slot and the
byte cell forwarded into a direct compare (159 vs 153 instructions / 400 vs
414 bytes). Every branch, handler, call and statement is present; the
remaining difference is a VC6 `/Og` register/stack-slot allocation and
spill/forwarding tie.

Module measured Accuracy **94.02%**, Progress **94.02%**, Implemented
**100.00% (97/97)**, `.text` parity `0x12520`, `datacmp` 362 variables / 0
issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR::BuildRotatedQuad` 23.60% -> 100.00% (2026-12-26)

Checked `0x10003500` against `ref/rea/ida/NAVIGATOR/asm/10003500.asm`
and the pseudocode dump. The body is instruction-for-instruction identical
to the reference (82/82 instructions, 321 bytes). Source form recovered:

1. Declare `xs`, `ys`, `us`, `vs` and initialize `us`/`vs` before `memset`
   and the `xs`/`ys` assignments; this makes VC6 use the reference `0x44`
   stack frame, place `lea eax,[edx+4]` before the constant stores, and
   encode the zero stores as immediates rather than reusing `eax`.
2. In the vertex loop, alias the vertex coordinates with
   `float &x = verts[i].x; float &y = verts[i].y;`, compute
   `ny = cosAngle * y - sinAngle * x`, split `nx` into
   `sinAngle * y` plus `cosAngle * x`, assign `x`/`y`, add the offsets,
   and write `u`/`v` last. The references prevent the optimizer from
   forwarding the stored `y` into the x87 transform and reproduce the
   exact store/load schedule.

Module measured Accuracy **93.72%**, Progress **93.72%**, Implemented
**100.00% (97/97)**, `.text` parity `0x12530`, `datacmp` 362 variables / 0
issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR_MAP::AtTarget` semantic correction, 42.74% -> 33.07% (2026-12-27)

Rechecked `0x1000BA70` against `ref/rea/ida/NAVIGATOR/asm/1000BA70.asm` and
the raw reference disassembly. The previous 42.74% source was **not**
functionally identical: it ran the edge/next-cell toggle and cell write
whenever the acquisition test failed, while the reference jumps from a failed
`m_grid[offset + col - 1] == edgeValue && m_grid[cellIndex] == targetValue`
test directly to the loop tail (`0x1000BAE2`; IDA `jne loc_1000BAE2`). The
toggle and write therefore execute only when `inside` was already true or the
acquisition test succeeded. The previous pass missed that branch target.

The corrected source uses the reference's two induction variables: `offset`
(`[esp+0x10]`, row offset advanced by `m_width`) and the explicit linear
`cellIndex` (`edx` in the reference, initialized before the outer loop, reset
implicitly by the row tail, incremented with `col`). The previous-cell test
still uses `m_grid[offset + col - 1]`; the current/next-cell accesses and write
use `m_grid[cellIndex]`. The toggle and write are nested under `if (inside)`.
The canonical `?AtTarget@NAVIGATOR_MAP@@QAEHHHH@Z` symbol and four-int
signature remain correct; the reference has no strings naming this method or
its parameters.

Residue: the reference is 61 instructions / `0x9a` bytes with `this=EBP`,
`edgeValue=BL`, `col=ESI`, `inside=EDI`, `cellIndex=EDX`, `m_width=ECX`
(reloaded from `[this+8]` at the loop bottom) and `m_grid=EAX` (reloaded from
`[this+4]` per block); ours is 66 instructions / `0x8f` bytes with `this=ECX`,
`edgeValue=BL`, `col=ESI`, `inside=EDI`, `cellIndex=EBP`, `m_width=EAX` and
`m_grid=EDX`. The CFG, every branch and every statement match; only VC6's
callee-saved/volatile register rotation and rematerialization choice differs
(`this`/`cellIndex` swap and the resulting width/grid registers), which also
turns the reference's `[edx+eax]` indexed loads into `add`/`[reg]` pairs. The
explicit `cellIndex` and nested `if (inside)` forms preserve functional
identity; changing declaration order, names, types, loop form, condition
operand order, or the recorded target flags did not move the allocation to the
reference roles. Module measured Accuracy **96.24%**, Progress **96.24%**,
Implemented **100.00% (97/97)**, `.text` parity `0x12530`, `datacmp` 359
variables / 0 issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR_MAP::PrunePath` 28.77% -> 100.00% (2026-12-26)

Checked `0x1000C760` against `ref/rea/ida/NAVIGATOR/asm/1000C760.asm`,
`pseudocode/functions/1000C760.c` and the Ghidra dump. All logic is present and
equivalent: `lastIndex = m_pathCount - 1`, guarded outer compression loop with
`LineClear` candidate scan, farthest-reach update, in-place path compaction and
tail copy, count update and the `m_pathCount > newCount` return. The body is
instruction-for-instruction identical to the reference (74/74 instructions);
`?PrunePath@NAVIGATOR_MAP@@QAEHXZ` matches the method.

Source form that reproduces the reference register allocation, stack frame
`0x10` and spill/reload schedule:

1. Declare the outer locals in the order `startIndex`, `farthestIndex`,
   `lastIndex`, `outCount`. This gives `startIndex=EAX`, `farthestIndex=EDI`,
   `lastIndex=ECX`, `outCount=EBX` and later `candidateIndex=EBP`, `probe=EBX`.
2. The inner scan uses `NAV_POINT *anchor = &m_path[startIndex]`,
   `NAV_POINT *probe = anchor` and a bottom-tested
   `do { ... ++candidateIndex; ++probe; } while (candidateIndex < m_pathCount)`.
3. The outer store is the indexed aggregate copy
   `m_path[outCount] = m_path[farthestIndex]` after `++outCount`, not an
   explicit `NAV_POINT *out` pointer: VC6 strength-reduces the index to the
   reference `EDX` path pointer while keeping `EBX` for `outCount`, whereas a
   declared `out` pointer perturbed the inner-loop register colours.
4. The final block uses `int result = 0; if (m_pathCount > outCount + 1)
   result = 1; outCount += 1; m_pathCount = outCount;` so VC6 emits the
   reference `xor eax,eax` / `inc ebx` / `cmp ecx,ebx` / `jle` / `mov eax,1`
   sequence instead of `setg`.

Module measured Accuracy **92.77%**, Progress **92.77%**, Implemented
**100.00% (97/97)**, `.text` parity `0x12510`, `datacmp` 362 variables / 0
issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR_MAP::MarkPath` 30.77% -> 100.00% (2026-12-26)

Checked `0x1000BA10` against `ref/rea/ida/NAVIGATOR/asm/1000BA10.asm`,
`pseudocode/functions/1000BA10.c` and the Ghidra dump. The reference computes
both `halfWidth = m_width / 2` (ESI) and `halfHeight = m_height / 2` (EAX,
returned), caches `m_grid` in the incoming argument slot, walks `m_temp` with a
pointer and decrements `m_tempCount` (EBP) in a bottom-tested loop. The body is
instruction-for-instruction identical to the reference.

The key source form is the loop shape: an early `if (count <= 0) return
halfHeight;`, local `byte *grid` / `NAV_POINT *point`, and
`while (count > 0) { grid[point->x + (halfHeight + point->y) * m_width +
halfWidth] = (byte)value; ++point; --count; }`. The earlier
`do { ... } while (--count)` shape produced the same instructions but swapped
the EDI/EBP register colours for `m_width`/`count` (82.05%); the `while` form
matches the reference register allocation exactly.

Module measured Accuracy **92.03%**, Progress **92.03%**, Implemented
**100.00% (97/97)**, `.text` parity `0x12520`, `datacmp` 362 variables / 0
issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR_MAP::ScanBlock` 31.97% -> 41.31% (functional identity pass, 2026-12-26)

Checked `0x1000BFE0` against `ref/rea/ida/NAVIGATOR/asm/1000BFE0.asm`,
`pseudocode/functions/1000BFE0.c` and the Ghidra dump. All logic is
equivalent: `dx`/`dy` step selection, `absDx`/`absDy` max clamp at 2048,
centred sample bounds with the byte cell read, `errorX`/`errorY`/`sampleX`/
`sampleY` Bresenham updates, shared zero-step/iteration-limit failure writes
and the hit writes (`hitValue`, `hitPoint`, `prevPoint`).

Source changes recovered from the reference instruction selection and block
layout:

1. The step decisions use the positive form `(dx == 0) ? 0 : (dx > 0 ? 1 : -1)`
   and `(dy == 0) ? 0 : (dy > 0 ? 1 : -1)`, and `steps` uses
   `(absDx > absDy) ? absDx : absDy`; this produces the reference
   `xor ecx,ecx`/`cmp`/`setle`/`dec`/`and 2`/`dec` step blocks.
2. The zero-step early return and the loop-limit failure share a `fail:`
   label at the end, matching the reference `jle` to the shared `xor eax,eax`
   epilogue block and the fallthrough after the loop back-edge. This also
   aligns the prologue/loop block layout.

Residue: source-form/register-allocation and optimizer block-threading only.
The reference frame is `0x24` with `EDI=curX`, `EBP=curY`, `EBX=sampleX`,
`ESI=steps`, `ECX=errorX`, `storedX` in its own frame slot, `cellValue` in the
reused `startX` argument home and a common `cellValue` check block
(`mov eax,[slot]; and eax,0xff; jnz`); ours has a `0x18` frame with
`curX=EBX`, `storedX=EBP`, `sampleX=EDI`, `curY` in the reused `startX` home and
the byte check threaded into the grid branch. The reference keeps the
`cellValue` assignments in memory across the branch join while our `/Og`
build jump-threads the constant zero paths. No missing branch, handler, call,
statement or body remains; the row is **41.31%** with the remaining
difference a VC6 `/Og` register/stack-slot and branch-threading residue.

Module measured Accuracy **91.32%**, Progress **91.32%**, Implemented
**100.00% (97/97)**, `.text` parity `0x12520`, `datacmp` 362 variables / 0
issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR::FindNearbyPoint` 73.79% -> 100.00% (2026-12-27)

Checked `0x100089D0` against `ref/rea/ida/NAVIGATOR/asm/100089D0.asm`,
`pseudocode/functions/100089D0.c` and the Ghidra dump. All logic is
equivalent: `island`/`fort` lookups, transform updates, grid-step/NaN/
iteration throws, the outer radius loop with the two radial query passes,
`CheckTargets`, the iteration cap and `*out = pos`.

Source changes recovered from the reference body and RTM probes:

1. The collision handle buffer is `int ids[10]`, not `ids[3]`. The reference
   `0x68` frame and its 28-byte region above `ids[2]` are the unused tail of
   the 40-byte `ids` slot (`ids` at `[esp+0x40..0x67]`), which also restores
   the reference order `ids, scanExtents, ray, origin, pos`, the `0x68` frame
   and every argument-slot displacement.
2. The outer iteration is a `while (1)` loop with the explicit
   `if (iteration > 0xFFFF) throw g_errorIterationOverflow; ++iteration;`
   guard, reproducing the reference non-rotated top test
   (`cmp eax,0xffff; jg`) and the `next/iteration` slot at `[esp+0x0c]`.
3. The radius update is written `coordinateRadius = ringRadius + 1;
   ringRadius = coordinateRadius;`, which matches the reference increment
   ordering without letting `/Og` strength-reduce `sideCount = 2*ringRadius+1`
   into a loop-carried `add ebp,2`; this restores the reference per-pass
   `lea ebp,[ebx+ebx]` / `inc ebp` and the `ebx=ringRadius`, `ebp=diameter/
   sideCount`, `edi=count` register roles.
4. The header parameter is named `locate` to match the definition (`NavIsBadFloat`
   still tests `locate->x/y/z` directly).

`NAVIGATOR::FindNearbyPoint` is **100.00%** (300/300 instructions) on the RTM
build (`SD1_TC=rtm`, C2 12.00.8168). Module measured Accuracy **95.76%**,
Progress **95.76%**, Implemented **100.00% (97/97)**, `.text` accepted/analysis
parity `0x12580`, `datacmp` 359 variables / 0 issues, `verexp` empty, 6/6
vtables 100%.

## `NAVIGATOR_MAP::StepToClear` 36.44% -> 86.31% -> 92.12% (functional identity pass, 2026-12-26)

Checked `0x1000B5F0` against `ref/rea/ida/NAVIGATOR/asm/1000b5f0.asm`,
`pseudocode/functions/1000b5f0.c`, the Ghidra dump and the RTM compiler
(`/Bk` IL dump + `/FAs` probes). All logic matches: initial `StepDir` probe,
8-direction ray init, 128-pass clear search with x-before-y bounds checks and
grid sampling, probe output on boundary/obstacle, single struct-copy ray
output, and `probeDir` fallback.

Reference instruction forms recovered from source-shape probes:
`probe = *from; --probe.x; --probe.y;` reproduces the reference StepDir call
setup (reference pushes `1`, stores `probe`, computes `&probe` after the push,
then `&dirPoint`), and `probeDir = *StepDir(&dirPoint, from, &probe, 1);`
inside the block-scoped `dirPoint` reproduces the reference post-call schedule
(loads `dir->x`, width, stores `probeDir.x`, loads `dir->y`, copies width,
stores `probeDir.y`). The frame stays `0x5C`, stack slot order and register
roles match, and all 119 other instructions are identical.

Residue: for `int rayX = (m_width / 2) + rayPoints[dirIndex].x;` the reference
emits `mov ecx, ebp; mov edi, [ray.x]; add ecx, edi`, while our RTM compile
emits `mov ecx, [ray.x]; add ecx, ebp` (one instruction shorter, shifting the
branch displacements). IL dump confirms the C1 tuple is
`add(div(load(m_width), 2), load(ray.x))`; reversing the source operands,
using a `ray` pointer/reference, `halfWidth` locals at any scope, const/
register/unsigned qualifiers, reused locals, split assignments, and flag
sweeps (`/Oa /Op /Oh /Ob2 /Gs /Ot /Oi /O1 /Os /Ox /O2`) either reproduce the
same commuted form or diverge elsewhere. No missing branch, handler or body
remains; this is a C2 operand-tie/register-allocation tie-break residue.

## `NAVIGATOR_MAP::FindPath2` 36.75% -> 91.91% (functional identity pass, 2026-12-25)

Checked `0x1000C180` against `ref/rea/ida/NAVIGATOR/asm/1000C180.asm`,
`pseudocode/functions/1000C180.c` and the Ghidra dump. All logic is present and
equivalent: valid/start/target grid checks, first `ScanBlock` and the clear
path return, `path[1]` copy of the blocked predecessor, `FindPath3` obstacle
search, the 255-retry `ScanBlock`/`FindPath3` loop, path-end append, the
`PrunePath` retry loop and the final path-coordinate pass. The canonical
`?FindPath2@NAVIGATOR_MAP@@QAEHHHHH@Z` symbol matches the method and four-int
signature; no reference string names the parameters.

Source changes recovered from the reference instruction selection and CFG:

1. The failure exits use a single `goto fail;` cleanup label (`fail: return 0;`),
   matching the reference's shared `xor eax,eax` epilogue block at `0x1000C309`
   and its layout between the search loop and the path-append block.
2. The three temporary point pairs are `int[2]` arrays (`prevPoint`,
   `hitPoint`, `cellPoint`) and the scan hit value/flag are scalar locals
   (`hitValue`, `stuckFlag`); `destX`/`destY` preserve the target coordinates
   across `FindPath3`. The scan loop stores its `ScanBlock` result in
   `scanResult` and uses `while (1)` with a `break`, preventing VC6 `/Og`
   loop inversion from duplicating the `ScanBlock` call.
3. Path entries use a local `NAV_POINT lastPoint` aggregate assignment
   (`m_path[0] = lastPoint`, `m_path[1] = lastPoint`,
   `m_path[pathIndex] = lastPoint`), reproducing the reference store order
   and the reload/increment/store of `m_pathCount`.

Residue: `stuckFlag` is stack-coloured into the `startY` argument home
(`lea [esp+0x30]`) while the reference uses the `targetX` home
(`lea [esp+0x34]`), differing only at the two `FindPath3` call-site `lea`s.
The reference also retains a final 22-instruction loop over `m_path` that
writes `startX` (a dead stack store); the clean source contains that loop,
but `/Og` dead-store elimination removes it entirely in our build (the same
non-volatile dead-store behavior documented for `ENGINE::FillSprite`).
No missing branch, handler or call remains. Module measured **90.31% /
90.31%**, Implemented **100.00% (97/97)**, `.text` parity `0x12580`,
`datacmp` 362 variables / 0 issues, `verexp` empty, 6/6 vtables 100%.

Residue recheck against the MSVC6 back-end sources (2026-12-26): the row is
still functionally identical (`FindPath2` 91.91%, module 94.41% / 94.41%,
97/97, `.text` parity `0x12580`). The dead final loop is removed by
`c2/globopt/liveness_transfer_tuple.c` once the destination is dead and
`node_has_side_effects` is zero; clean direct/local/parameter/array/indexed
and `for`/`while`/`do` forms all lose the loop, while only `volatile`, a live
post-loop read, or a forced spill retains it (all rejected: the first two change
the surrounding code or add instructions; pointer aliases spill `retryCount`
and replace the body with a `gridX` store). Stack-slot packing in
`c2/frame/order_stack_object.c` and `pack_stack_slots.c` gives `stuckFlag`
the first compatible 4-byte parameter slot (`startY` `[esp+0x30]` in our
build, `targetX` `[esp+0x34]` in the reference); probes show extending
`startY`'s lifetime across the retry loop yields the reference `[0x34]` slot
with `hitValue` at `[0x2c]`, but no clean source statement extends it without
emitting extra code. No missing branch, handler or call remains.

## `NAVIGATOR_MAP::LineClearTarget` 37.74% -> 71.70% -> 73.64% (2026-12-25 / 2026-12-27)

Checked `0x1000BCE0` against `ref/rea/ida/NAVIGATOR/asm/1000BCE0.asm`,
`pseudocode/functions/1000BCE0.c` and the Ghidra dump. All logic is present and
equivalent: Bresenham dx/dy setup, signed step selection, abs/max clamp at 2048,
zero-step early return, centred sample bounds, target compare, error
accumulation/wrap and loop exit returns.

Source changes recovered from the reference instruction selection and liveness:

1. Removed the `(byte)target` cast in the cell compare. The reference loads the
   byte cell, zero-extends it with `and eax,0xff` and compares against the full
   `int target` (`cmp eax,edx`); casting `target` to `byte` truncated the
   comparison value.
2. The step triples use the positive form `(dx == 0) ? 0 : (dx > 0 ? 1 : -1)`
   and `(dy == 0) ? 0 : (dy > 0 ? 1 : -1)`, producing the reference
   `setle`/`dec`/`and 2`/`dec` blocks.
3. `steps` uses `(absDx > absDy) ? absDx : absDy`; grid lookups use `m_width`
   directly, and the cycle is a bottom-tested `do { ... } while (iter < steps)`
   with the found path in the `else` branch, matching the reference loop/return
   block shape and removing the extra byte-cast compare.
4. `errorY` is initialized with `errorX` at the top; the local `curY` tracks the
   moving Y coordinate.
5. Wrapped the loop in `if (steps > 0) { ... } return 1;` instead of the early
   `if (steps <= 0) return 1;`. This makes VC6's return-tail merge share the
   final `mov eax,1` epilogue (`jle` to the end), removing the duplicated inline
   epilogue and bringing the function to the reference 129-instruction extent
   (71.70% -> 73.64%).

Residue: the reference frame is `0x20` (eight locals: own slots for `curY`,
`absDx` and `absDy`, including a dead prologue store of `startX` at `[esp+0x28]`),
ours is `0x14` and reuses argument stack slots for `curY`/`width`/`cellValue`;
the reference keeps `errorX` in EBP and `errorY` in ECX with `absDx`/`absDy`
in stack slots, while ours keeps `errorX` in EBP and `absDx` in ECX with
`errorY`/`absDy` spilled. Compiler-source checks (`c2/frame/pack_stack_slots.c`,
`build_stack_object_interference.c`, `stack_frame_layout_pass` after
`global_color_registers`/`local_color_registers`) show the frame size is a
post-coloring stack-slot assignment consequence, not a missing statement.
Source-shape probes (declaration/initialization order, block scoping, local and
parameter names, `curX`/`curY` copies, whole/all-initialized styles, guard and
return placement, and non-dummy helper locals) did not reproduce the reference
frame/register split without adding dead locals (forbidden). No missing branch,
handler or body remains; the row is **73.64%** with the remaining difference a
VC6 register/stack-slot allocation tie.

## `NAVIGATOR_MAP::LineClear` 38.40% -> 62.60% -> 75.61% (2026-12-25 / 2026-12-27)

Checked `0x1000BBA0` against `ref/rea/ida/NAVIGATOR/asm/1000BBA0.asm`,
`ref/rea/ida/NAVIGATOR/pseudocode/functions/1000BBA0.c` and the Ghidra dump.
All logic is present and equivalent: Bresenham dx/dy setup, signed step
selection, `abs` / maximum-step clamp at 2048, zero-step early return, centred
sample bounds, obstacle hit returning 0, error accumulation/wrap, and loop exit
returning 1.

Source changes recovered from the reference instruction selection and liveness:

1. The step triples use the positive form `(dx == 0) ? 0 : (dx > 0 ? 1 : -1)`
   and `(dy == 0) ? 0 : (dy > 0 ? 1 : -1)`; this produces the reference
   `setle`/`dec`/`and 2`/`dec` blocks for both step decisions.
2. `steps` uses `(absDx > absDy) ? absDx : absDy`, matching the reference
   `cmp`/`jg`/move block and signed loop/tail conditions.
3. The cycle is written as an early `if (steps <= 0) return 1;` guard, then
   `while (iter < steps)` with the bottom `++iter`. The grid lookups use
   `m_width` directly and the nested `sampleX`/`sampleY` checks; the late
   `errorX = 0;` initialization shifts the loop registers to the reference
   roles (`EBP=errorX`, `ECX=errorY`, `ESI=steps`, `EDI=sampleX`) and the
   reference acceptance/loop shape (`62.60%`).

4. Source-order pass: move `int stepX = ...;` ahead of `int curY = startY;`.
   The initializers are side-effect-free and independent, so functional
   identity is unchanged, but VC6's global register coloring/scheduling now
   reproduces the reference EBP=errorX / ECX=errorY / EDI=this roles and most
   of the body instruction stream. An exhaustive probe over all 1056
   dependency-respecting permutations of the eight prologue initializers
   confirmed this is the best order; equivalent loop/expression rewrites
   generate the same code. The row rises **62.60% -> 75.61%** (+13.01), module
   Accuracy/Progress **96.02%**, Implemented **100.00% (97/97)**,
   `.text` parity `0x12570`, `datacmp` 359 variables / 0 issues, `verexp`
   empty, 6/6 vtables 100%.

Residue: the reference frame is `0x1c` (seven slots: five matching local slots
plus a `curY` local and a dead prologue store of `startX` at `[esp+0x24]`); ours is
`0x14` with `stepX`/`curY`/width in reused argument slots, `startX` reloaded from
its argument slot instead of kept in EBX, `absDx` in EBX instead of ECX, and a
redundant loop-entry `test esi,esi; jle` before `sampleX` bounds. The
canonical `?LineClear@NAVIGATOR_MAP@@QAEHHHHH@Z` symbol and four-int signature
were rechecked against callers and annotations; the reference has no strings
naming the method or parameters. No missing branch, handler, call, or statement
remains; the residual difference is VC6 register/stack-slot allocation.

## `NAVIGATOR_MAP::NextDir` 39.66% -> 100.00% (2026-12-25)

Checked `0x1000B550` against `ref/rea/ida/NAVIGATOR/asm/1000B550.asm`
and `ref/rea/ghidra/NAVIGATOR/asm/1000B550.asm`; the direction branches,
turn wrap at 7, `g_dirs` lookup and out-point write were already functionally
identical. The remaining differences were source shape and register coloring:

1. The reference checks `toY < fromY` first, then `toY > fromY`, leaving the
   equal case for the final `else`; the equal case is written with the
   lower-bound ternary `(toX < fromX) ? 7 : 3`. This reproduces the reference
   `setnl`/`dec`/`and 4`/`add 3` sequence and block layout.
2. The non-turn decrement uses the positive condition
   `else if (dir > 0) --dir; else dir = 7;`, matching the reference
   `test`/`jle`/`dec`/`jmp`/`mov 7` branch order.
3. Writing the output through a local `NAV_POINT nextPoint` and then
   `*out = nextPoint;` (as `StepDir` already does) matches the reference register
   roles: `dir` stays in EAX, the table entries load into ECX/EAX, and the
   out pointer reloads into EDX with no EDI push. Direct `out->x`/`out->y`
   assignments forced `dir` into ECX and an extra EDI save.

`NAVIGATOR_MAP::NextDir` is **100.00%**; module measured Accuracy **89.14%**,
Progress **89.14%**, Implemented **100.00% (97/97)**, `.text` parity
`0x125d0`, `datacmp` 362 variables / 0 issues, `verexp` empty, 6/6 vtables
100%. Build with the RTM backend (`SD1_TC=rtm`, C2 12.00.8168).

## `NAVIGATOR_MAP::StepDir` 40.38% -> 100.00% (2026-12-25)

Functional identity was checked against `ref/rea/ida/NAVIGATOR/asm/1000B750.asm`
and the IDA/Ghidra pseudocode: both direction branches, the 0..7 wrap / turn
walk, 8-step cap, grid bounds/center checks, and final next-point returns
already matched. The remaining differences were source-form residues:

1. The from-point is a local `NAV_POINT fromPt = *from;`, so its x/y fields
   land at the reference frame slots `-8`/`-4` (`fromPt[esp+]` x/y order).
   Separate `int fromX/fromY` locals were ordered the other way by c2's
   reference-count stack packing.
2. There is no local `width`: direct `m_width` uses let c2 cache it in the
   dead `from` argument slot before the branch, matching the reference
   `arg_4` home.
3. Declaring `unsigned int stepCount;` and assigning it `stepCount = 0` at the
   start of both branches lets c2 hoist the shared zero store and emit the
   reference `mov edx, turn; xor eax, eax; cmp edx, eax; mov [arg_8], eax`
   sequence, with `width` loaded afterwards into `eax`.
4. The shared success tail writes a local `NAV_POINT stepPoint` (fields then
   `*out = stepPoint`), matching the reference register order in the common
   return block; bounds exits keep the direct shared fail block.

`NAVIGATOR_MAP::StepDir` is **100.00%** (156/156 instructions). Module measured
Accuracy **88.52%**, Progress **88.52%**, Implemented **100.00% (97/97)**,
`.text` parity `0x125c0`, `datacmp` 362 variables / 0 issues, `verexp` empty,
6/6 vtables 100%.

## `NAVIGATOR_MAP::Offscreen` 42.62% -> 100.00% (2026-12-25)

The reference uses the natural nested row/column walk rather than a manual
offset accumulator: `m_grid[row * width + col]` with `for (int row = 0; row <
height; ++row)` / `for (int col = 0; col < width; ++col)`. VC6 strength-reduces
`row * width` into the stack offset slot and indexes the grid as
`[ebx + edx]`. Interleaving the locals as `width`, `halfW`, `height`, `halfH`
reproduces the reference prologue order (`mov esi,[ecx+8]; mov eax,esi;
mov ebp,[ecx+0Ch]`) and stack-slot order (`halfW` at `-8`, `halfH` at `-4`);
writing `*out = col - halfW;` before `out[1] = row - halfH;` matches the found
block and epilogue exactly. `NAVIGATOR_MAP::Offscreen` is **100.00%**
(60/60 instructions). Module measured Accuracy **87.90%**, Progress **87.90%**,
Implemented **100.00% (97/97)**, `.text` parity `0x125c0`, `datacmp` 362
variables / 0 issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR::BuildMapData` 43.01% -> 74.08% (functional identity pass, 2026-12-25)

Checked `0x10006D80` against `ref/rea/ida/NAVIGATOR/asm/10006D80.asm`,
`pseudocode/functions/10006D80.c` and the Ghidra dump. All logic is present and
equivalent: header size/width/height/levels/scale, early existing-file return,
write-handle failure return, `LoadSprite`/`LockSprite`/`malloc` handling, both
pixel-conversion branches with the reference boundary rules and `!colorWord -> 8`,
`ReduceMip`, the mipmap blend loop, header/data `WriteFile`, texture unlock/
release and `free`.

Source changes recovered from the reference code shape:

1. The path suffix is the literal `".dlt"` (the reference copies five constant
   bytes from `0x10015A3C` rather than calling the runtime `strcat` path for a
   `g_suffixDlt` global). The data marker at `0x10015A3C` is now `STRING
   ".dlt"`, matching the established `".dlm"` treatment in `LoadMap`
   (`0x10015A18`). `datacmp` remains 0 issues with 362 variables.
2. The complex textured branch uses the direct inline pixel expression with
   repeated `m_world.m_mapGrid[255 - row][x]` / `texData[row * 256 + x]`
   accesses and indexed `mem[row * 256 + x]` branch stores. Removing the
   intermediate named `pixel`/`c`/`v` locals reproduces the reference global
   register allocation (`this` in EBX from the prologue, out pointer in the
   reference role) and raises the row from 43.01% to 74.08%.
3. The untextured branch keeps `gridColor`/`colorWord` and the indexed `mem` stores with the
   `!colorWord -> 8` early branch; the mipmap loop uses `dest`/`srcTop`/`srcBot` outer
   pointers and `top`/`bot`/`out` inner pointers with the `topLeft`/`topRight`/`bottomLeft`/`bottomRight` 16-bit blend
   inputs and `top += 2; bot += 2; ++out;`.

Residue: the reference frame is `0x60` while ours is `0x64` (one extra
compiler temp/spill home created by the inner mipmap pointer address folding),
with the associated stack-slot displacements and inner-loop scheduling
differences; all calls, branches and data operations are present. Module
measured Accuracy **87.31%**, Progress **87.31%**, Implemented **100.00%
(97/97)**, `.text` parity `0x125c0`, `datacmp` 362 variables / 0 issues,
`verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR::ProcessMessage(dword, dword, dword)` 83.33% -> 100.00% (2026-12-26)

Checked `0x10007470` against `ref/rea/ida/NAVIGATOR/asm/10007470.asm` and the
IDA pseudocode. The body is functionally identical: `WM_KEYDOWN` cases
21/18/17/16/88/5/6/7/8, `WM_KEYUP` cases 16/17/21 through `KEY_TABLE::Find`,
`WM_MOUSEWHEEL` zoom clamp/minZoom path and the shared `return result;` tail
all match instruction for instruction. The `ProcessMessage(dword, dword, dword)`
name, `iMsg`/`wParam`/`lParam` arguments and canonical symbol
`?ProcessMessage@NAVIGATOR@@UAEKKKK@Z` were rechecked against the virtual
declaration and reference call sites; no reference string names its parameters.

The remaining 84-line mismatch was the trailing 84-byte switch case map at
`0x100076fc` (plus the 3-byte alignment and 40-byte jump table at
`0x100076d1..0x100076fb`), which is part of this function's dispatch
(`mov dl, byte ptr ds:sub_100076FC[eax]` at `0x100075cd`). IDA materialised
the case map as a separate procedure `sub_100076FC`, so the catalogue had a
`LIBRARY 0x100076FC embedded_switch_table` marker; reccmp caps the reference
extent at the next FUNCTION/LIBRARY marker, leaving those 84 bytes out of the
reference window while the PDB extent includes them. `InitMapTexture` starts at
`0x10007750`, so the marker was removed and the reference extent now includes
the function's own switch tables like our build. `ref_inventory.py` now
recognizes IDA's `indirect table for switch statement` pseudo-procedure and
does not report it as a missing module body (`--check-catalogue`: 90 module
bodies, no missing markers). Module measured **94.73% / 94.73%**, `Implemented
100.00% (97/97)`, `.text` parity `0x12580`, `datacmp` 362 variables / 0 issues,
`verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR::ProcessMessage(unsigned char *)` 48.91% -> 74.48% (functional identity pass, 2026-12-25)

Checked `0x100037E0` against `ref/rea/ida/NAVIGATOR/asm/100037E0.asm`
and the IDA pseudocode. Restored the reference source shapes recovered
from the binary:

1. The whole dispatch is one `switch (type)` (case order matched to the
   reference layout: 19, 14, 23, 21, 514, 2009, 2004, 516, 2020, 2034,
   2031, 2032, 2026, 2027, 2028, 3019, 3020), with one shared destructor
   and `return 0` tail; only the null/2020-overflow/2031-camera/3019
   paths return early. Restored the missing `m_map.m_combatStarted`
   early branch in case 2004.
2. Restored `MESSAGE_HEAD head = message->head;` and `pData += sizeof(MESSAGE_HEAD);`
   so payload accesses use the reference shifted base; converted the
   `NAV_MSG_*` views to payload-relative structs.
3. Rebuilt the data layouts used here: `RECT_F view` with
   `m_viewBase`/`m_view` members; `NAV_WAYPOINT` uses POD `GAME_VECTOR`
   `m_from`/`m_to`; `NAV_SKY_EVENT::m_nations[2]` alias; `m_waypointTarget`
   copies field-wise to keep the POD ABI.
4. Fixed reconstructed functional mismatches: the second coordinator
   threshold tests `GetFloat(7)` (not `GetFloat(3)`), the island town
   `%d` format uses `g_formatIslandInfoInt`, case 2020 writes the
   waypoint via `CVECTOR`-style groups, target search uses the reference
   loop/pointer shape, `case 21` dispatches via `switch (command)`,
   and `FindNearbyPoint`'s returned pointer is copied back into `locate`.
5. Expression/codegen fixes from probes: removed the explicit `(double)`
   casts in the screen-fit math so VC6 emits `fisub`, used `256.0f` and
   `m_map.m_worldToMapScale = scale` so the multiply/divide uses `fmul`
   with the float constant and `fst`, and matched the `sqrt` shape used
   in case 2034.

Residue: our local frame is `0x445c0` vs reference `0x445bc`; stack-slot
coloring places the two `NAVIGATOR_IDF` objects in the opposite order,
`nationSlot`/`j`/`k` spill where the reference keeps them in registers,
the `UpdateGame` call uses pushes rather than a 12-byte by-value copy,
and split global definitions prevent the reference's fixed-size
`g_suffixTf` strcat copy. Remaining differences are compiler
scheduling/stack-coloring/register-allocation ties; no missing message
case or call remains. Module measured **86.29% / 86.29%**, Implemented
100.00% (97/97), `.text` parity `0x12540`, `datacmp` 363/0, 6/6 vtables
100%.

## `NAVIGATOR::DrawMap` 51.02% -> 70.58% (functional identity pass, 2026-12-25)

Checked `0x100078D0` against the REA IDA dump
`ref/rea/ida/NAVIGATOR/asm/100078D0.asm` and pseudocode
`ref/rea/ida/NAVIGATOR/pseudocode/functions/100078D0.c` (Ghidra
`100078D0.c` agrees on control flow). All four blocks are present and
functionally identical: saved/restored render states, the three compass-map
quads (`BuildQuadU`, `BuildQuadU2`, `BuildQuadRot`), target marker placement
and color/alpha, wind compass verts (`m_compassVerts`), and final restore/state
reset. Reference details recovered during the rewrite:

1. The math locals are 32-bit `float` variables, not the previous `double`
   stack locals; only a few intermediate values are double (`clampedScaleY/X`,
   `mapScaleX(Norm)`, `scaledHeight/heightOffset`, `compassCenterY`,
   `windDeltaAngle`). Restoring float locals removed the frame-pointer/8-byte
   aligned prologue and shrank the frame to `0x13c` (reference `0x140`).
2. Quad math uses the reference constants (`0.69006699f`, `0.30292219f`,
   `1.2732395447351628`, `64.0f`, `7.0f`, `4.0f`, `0.94f`, `2.02f`,
   `0.0635`, `800.0f`, `255.0f`) and writes `quadRect` fields directly.
   The first quad computes `quadHalfHeight = quadScale * quadScaleYNorm`
   before overwriting it with the scaled height; `drawMap` writes
   `quadRect.bottom` before `quadRect.top`.
3. Marker math keeps `markerX` in the x87 register (`double` in IDA) and
   spills `markerDx`/`markerDz`/`markerDistanceScale`/`markerY` as in the
   reference; the radius test is written as
   `radius * radius >= markerY * markerY + markerX * markerX` to reproduce the
   reference `fcompp` operand order and `test ah,41h` polarity.
4. Target markers iterate `m_map.m_targets[targetIndex]` (index form), which makes the
   compiler use the reference `&target+4` pointer base (`id` at `[esi-4]`,
   `color` at `[esi]`, `visibilityTimer` at `[esi+8]`, `m_alpha` at
   `[esi+0x6c]`). Marker color writes straight to `target->color`, then
   `m_targetMarkerTexture` copies it and applies `m_objectLandTexture`.
5. Wind compass uses `float coordinatorHeading = GetFloat(1)` (kept in the
   x87 return register), computes `windDeltaAngle` before the corner-sign
   arrays, stores `cosWind` as a float and keeps `sinWind` in x87 across the
   loop; `x`/`y` add the integer compass center with `fiadd`.

Compiler-source check (`D:\msvc6-research\MSVC6-decomp`):
`c2/frame/pack_stack_slots.c`, `sort_stack_slots_by_density.c`,
`order_stack_object.c` explain the remaining stack-slot differences. The
reference has 12 scalar slots (`0x20..0x5c`); ours has 11 because the
compiler keeps `compassCenterX` in x87 across the first quad instead of
spilling it, so our frame is `0x13c` and every array/marker slot after the
scalars is shifted by one dword. Remaining differences are therefore VC6
scheduling/stack-colouring ties (instruction count 617 vs 615; the extra
placeholder `return 0` emits `xor eax,eax` because the reference `int`
function falls off after `SetRenderState` with EAX left from the call, see
`docs/original-engine-bugs.md` #11). No missing reference logic remains.
Module measured **86.02% / 86.02%**, `Implemented 100.00% (97/97)`, `.text`
parity `0x125e0`, `datacmp` 363 variables / 0 issues, `verexp` empty, 6/6
vtables 100%.

## `NAVIGATOR::Realize` 50.54% -> 77.63% and quad-helper ABI correction (2026-12-25)

Checked `0x10005700` against the REA IDA dump
`ref/rea/ida/NAVIGATOR/asm/10005700.asm` and pseudocode
`ref/rea/ida/NAVIGATOR/pseudocode/functions/10005700.c`. The quad helpers
had the wrong calling convention and parameter grouping: reference call sites
load `this` into ECX, copy the first four float arguments as one 16-byte
struct, and for `BuildQuadColor`/`BuildQuadU`/`BuildQuadRot` copy a second
16-byte UV struct. Restored `BuildQuad`, `BuildQuadColor`, `BuildQuadU`,
`BuildQuadU2`, `BuildQuadRot` and `BuildRotatedQuad` as `NAVIGATOR` member
methods taking `NAV_QUAD_RECT`/`NAV_QUAD_UV`/`NAV_QUAD_BASE` by value, and
updated the `h_mapui.cpp` call sites and annotation symbols. `BuildQuad`,
`BuildQuadColor`, `BuildQuadU`, `BuildQuadU2` and `BuildQuadRot` are now
**100.00%**; `DrawMap` rises 46.40% -> 51.02%.

`NAVIGATOR::Realize` was rewritten to the reference structure:

1. `quadRect`/`quadUV` are function-scope `NAV_QUAD_*` locals reused for the
   gauge-status, gauge-info, main-button and compass quads; `barTop` is a
   local reused by the gauge status loop.
2. The gauge status loop uses `switch (j)` with cases 1..3 and no default,
   assigning the rect/UV fields per case; the threshold branch writes
   `vBottom` before `vTop` with the reference `> 0.99000001f` polarity.
3. The gauge info label loop uses `for (i = 1; i < 4; ++i)` with
   `m_gauges[i]`, `xOffsets[i - 1]`, `yOffsets[i - 1]`, producing the
   reference stack gauge-offset slot; the compass quad writes `bottom` before
   `top`.
4. `SetRenderState`, ammo, button, compass, wind and state-restore blocks were
   aligned to the reference field/state order and `Double`/`Float` helper
   forms checked against the REA dump.

Residue: reference frame is `0x190` and ours `0x18c` (one missing 4-byte
scalar stack slot around the label-loop `x`/`textWidth`/`current` temporaries);
the remaining stack-slot assignment order (`panelLeft`/`barX`/`yoff`),
status/info struct-field scheduling, and wind-text conversion scheduling
(`(int)(float)MeasureCurrentText` emits `fild`/`__ftol` in the reference while
our local form lets the optimizer fold/delay it) are VC6 scheduling/stack
colouring ties. No missing reference logic. Module measured **85.82% /
85.82%**, `Implemented 100.00% (97/97)`, `.text` parity `0x125e0`, `datacmp`
363 variables / 0 issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR::Execute` 55.71% -> 74.29% (functional identity pass, 2026-12-25)

Checked `0x100048E0` against the REA IDA dump
`ref/rea/ida/NAVIGATOR/asm/100048E0.asm` and pseudocode
`ref/rea/ida/NAVIGATOR/pseudocode/functions/100048E0.c`. Functional fixes
recovered from the reference body:

1. The target-event abordage search loops `k` 0..7 but indexes
   `m_abordageShips[i]` (outer target index), matching the reference; the
   nearest-other search uses `m_abordageShips[k]` and `k == 8` after break.
2. Fort event state now matches the reference branches: null `fortEnt` sets
   state 1, null `m_player` leaves it unchanged, negative nation sets 1;
   fort-event and waypoint `Send_Message` calls use `m_api` (the dispatch
   event uses `m_dispatch`).
3. Boarding skill/boarding-value and the boarding proximity geometry run for
   every candidate target outside the target-scan timer branch; the
   `Send_Message(3005)` dispatch is inside the
   `!abordageTriggered && proximity > dist && (flags & 4)` block, after the
   alignment check. Added the missing normalized target-direction dot check
   `fabs(vec . targetDir) > 0.82f`, with single-precision constants
   (`0.00035714285f`, `0.00040000002f`, `0.0125f`, `0.14f`, `1.2f`) and
   float `boardingValue`/`enemyCrewPower`.
4. Camera `dx`/`dz` declaration/order, the `int clear` FindPath2 results,
   the `switch (state)` target-status block, and the `currentIndex` loop
   form were aligned with the reference.

Direct `m_map.m_targets[i]` indexing (no cached target pointer) and the
currentIndex-as-loop-index form reproduce the reference register allocation
(zero in EBX, delta in EDI) and raise the row 55.71% -> 74.29%. The
remaining row residue is compiler scheduling/register/stack-slot ties:
frame is `0x38` vs reference `0x50`, instruction count 973 vs 982, and the
boarding FPU spill/sinking and branch offsets differ; no missing logic remains.
Module measured Accuracy/Progress **85.45%**, Implemented **100.00% (97/97)**,
`.text` parity `0x122f0`, `datacmp` 363 variables / 0 issues, `verexp` empty,
6/6 vtables 100%.

## `NAVIGATOR_MAP::BuildPath` closure with by-value target (2026-12-25)

The earlier 100% form aliased the incoming integer arguments through
`NAV_POINT &target = *(NAV_POINT *)&a4;`, which the pointer-hack cleanup
removed, dropping the row to 56.32%. The reference body proves the original
signature is `int BuildPath(int startX, int startY, NAV_POINT target)` by value:
the third argument is an 8-byte struct occupying the `arg_8`/`arg_C` stack
slots, which the body updates through `target = *NextDir(...)` (20 bytes of
frame locals, `ret 0x10`).

`BuildPath` now takes `NAV_POINT target` by value. Its only caller,
`NAVIGATOR::BuildMapMask`, declares `NAV_POINT point` (passed to `Offscreen` as
`&point.x`) and calls `BuildPath(startX, point.y, point)` with the existing
`const int &startX = point.x - 1;` binding. Both rows are **100.00%** with the
reference call sequence (`mov eax,point.x; mov edx,point.y; push edx; push eax;
lea ecx,[eax-1]; push edx; push ecx`). Module measured Accuracy **85.26%**,
Progress **85.26%**, Implemented **100.00% (97/97)**, `.text` parity `0x12280`,
`datacmp` 363 variables / 0 issues, `verexp` empty, 6/6 vtables 100%.

## `NAVIGATOR::Init` closure (2026-12-24)

`NAVIGATOR::Init` (`0x10001ad0`) is **100.00%** (0 diff hunks). The two remaining
differences recorded in the thirtieth pass were source-form differences, not
compiler ties:

1. `m_map.m_mapScratch` is zero-filled by the reference's manual byte loop
   (`for (i = 0; i < (int)sizeof(m_map.m_mapScratch); ++i) m_map.m_mapScratch[i] = 0;`),
   which VC6 recognizes as a block fill and lowers to `lea edi` before
   `mov ecx, 0x1000; rep stosd`; the `memset` form emitted the count load before
   the address.
2. The charge-indicator loop walks an explicit `float *chargeRight` over the
   `.right` fields and a `char *name` over the `names` rows, recovering each
   entry with `CONTAINING_RECORD(chargeRight, RECT_F, right)`. This emits the
   reference `lea esi` (charge indicator) before `lea edi` (names) and keeps the
   loop setup/update schedule identical.

Module measured Accuracy **84.81%**, Progress **84.81%**, Implemented
**100.00% (97/97)**, `.text` accepted/analysis parity `0x12290`, `datacmp`
363 variables / 0 issues, `verexp` empty, 6/6 vtables 100%, annotation lint and
`ref_inventory --check-catalogue` clean.

## `NAVIGATOR::ReduceMip` 76.84% -> 90.91% (functional address fix + isolated loop-opt setting)

The reference body scales the block pointer by `edx*2` where `edx = i + j`
(`lea esi,[pixels + edx*2]`), i.e. **`pixels + (i + j)`** in `unsigned short`
units. The old reconstruction used `pixels + 2 * (column + i)` (twice the
byte stride, and a redundant `column` copy of `j`), so it addressed the wrong
pixels; `blockRowPtr += 256` and the 2x2 gains now match the reference
functional behaviour. The RGB accumulator declarations are ordered `r, g, b`
to reproduce the reference zeroing order.

The reference skips c2 induction-variable optimization for both nested loops
and keeps `i`/`j` as plain stack locals (88 instructions). Putting this one
method in `h_mapui_reducemip.cpp` with per-file `/d2Loop12` (c2 `-Loop12`)
reproduces that loop shape without changing the other `h_mapui.cpp` functions
(module-wide `/d2Loop12` had dropped `UpdateCompass` 82.80 -> 78.21). The row
reached **90.91%** at this pass; the register/schedule residue was closed to
**100.00%** by the `void`-signature and direct-index closure recorded at the top
of this file. Module measured **94.50% / 94.50%** after the closure, `.text`
parity `0x12580`, `datacmp` 362 variables / 0 issues, `verexp` empty.

## `NAVIGATOR::UpdateTargets` residue recheck (78.14%)

Functional identity was rechecked against the REA IDA/Ghidra dumps for
`0x100083c0` (IDA pseudocode and assembly): timer accumulation/clamps, the
`a40`/`a84` event payloads and ordering, the uninitialised `targetIndex` skip path,
the current-target flag reset, both loop bounds, the four matrix/scale
`__ftol` conversions, `out[1] = x1`, `CheckPoint(x0, y0, x1, y1, 32, 24, out)`
and the `out[0]` visibility reset are all present and equivalent.

The remaining difference is the C2 register-allocation decision at the second
loop: the reference spills `cur` to the dead `delta` argument slot (reloading
it from `[esp+30]` for x0/y0), keeps `targetIndex` in `ebx` and gives `ebp` to the
`this+0x73198` target base; ours keeps `cur` in `ebp`, gives `ebx` to the base
and spills `targetIndex`. Source-form checks around this tie (declaration/scope order,
temporary/alias locals, `for`/`do`/`while` and continue rewrites, pointer vs
direct indexing, `out[1]` placement, inline coordinate helpers, name-hash
bucket orders, return/condition forms, flag sets, and `GetEntity` return type)
all compiled to the same allocation under RTM 8168 and did not change the row.
`notes/navigator.md` pass 25 has the earlier evidence; functional identity is
complete, residue is this register tie only (`78.14%`, frame `0x20` vs ref
`0x1c`).

## `NAVIGATOR::UpdateCompass` 78.34% -> 82.80%

Functional identity was rechecked against the IDA/Ghidra dumps for
`0x10006510`. Two source-level fixes:

1. The target bearing is `atan(dy / dx)`, not `atan2(dy / dx, 1.0)`. The
   reference has `fld1` before `fpatan` (atan's implicit second argument);
   `atan2(..., 1.0)` emitted a constant-pool `fld qword [1.0]`. This is the
   same mathematical result and raised the row 78.34 -> 80.51.
2. The fan loop keeps the previous endpoints in `oldX`/`oldY`, computes the
   new `endX`/`endY` first, and assigns the vertices in the reference
   store order (`tri[0].x`, `tri[1].x`, `tri[0].y`, `tri[1].y`, colors,
   `tri[2]`). This reproduces the reference 192-instruction shape and the
   `fsub`/`fadd` schedule; row 80.51 -> 82.80.

Residue: the reference frame is `0x220` (8 scalar slots, including a separate
slot for `shipScreenX`/`__ftol` temp and two previous-endpoint temporaries)
while ours is `0x21c` (7 slots); slot ordering, the color accumulator
(`edx` in the reference vs `eax`), and the target-loop compare/`fpatan`
placement are VC6 stack/register scheduling ties. No missing reference logic.
Module measured Accuracy **84.67%**, Progress **84.67%**, Implemented
**100.00% (97/97)**; `.text` parity `0x12290`; `datacmp` 363 variables /
0 issues; `verexp` empty.

## Thirtieth pass: `NAVIGATOR::Init` 83.76% -> 99.86%

Functional identity was verified against the REA/IDA dumps for `0x10001ad0`.
The remaining differences are compiler instruction-scheduling ties, not missing
logic:

1. `record` is one function-scope local; `number` is `char[2]`. The original
   scalar temporaries (`quarter`, `heightStep`, `size`, `topDelta`, the shared
   `leftUI`, `uvRight`, pointer locals) and the exact stack layout now match the
   reference (`0x10` i/heightStep/record, `0x14` quarter/sinAngle/cosNext,
   `0x18` uvRight, frame `0x358`).
2. `NAV_PANEL_BAR`, `NAV_CHARGE_BAR`, and the UI command/main-button rectangles
   expose canonical `RECT_F m_rect` views and `NAV_UV_RECT m_uv` in
   `NAVIGATOR.h`; aggregate assignments and the direct-indexed charge-bar loop
   reproduce the reference 4-dword copies.
3. The zoom/charge-position surfaces and `m_camX/Y/Z` use `memset` initialization
   (with the local pointers that remain live across the zoom parsing calls), and
   the charge-bar and vertex/command expressions follow the reference operand
   order.

Only two single-instruction schedule differences remain (99.86% raw):
- scratch `memset`: reference `lea edi` before `mov ecx,0x1000`; ours reversed;
- charge-indicator loop: reference `lea esi` (chargeIndicator) before `lea edi`
  (names); ours reversed.

Module measured Accuracy **84.13%**, Progress **81.53%**, Implemented
**96.91% (94/97)**; `datacmp` 363 variables / 0 issues, `verexp` empty,
`.text` parity `0x12280`; annotation lint and catalogue check clean.

## LoadMap closure (2026-12-22)

`NAVIGATOR::LoadMap` is **100.00%** (function body and all 97 rows
re-measured). The residual setup/store differences recorded in the nineteenth
pass were source-form differences, not compiler ties:

1. The map-grid loop uses direct `m_world.m_mapGrid[y][x]` indexing. VC6
   strength-reduces it to the reference hidden row pointer slot (`[esp+0x10]`)
   and preserves the reference base/index operand order
   (`mov byte ptr [edx+esi], 0` and `mov byte ptr [eax+esi], bl`). The old
   explicit `byte *row` / `row[x]` form produced reversed SIB operands.
2. `shipFilter`, `hitResult`, and `dir` are function-scope locals declared
   after `bytesRead`. This reproduces the reference setup-block store order:
   `shipFilter[1] = -1` before `fst dir.x`, `hitResult[2] = 0` after
   `fstp dir.z` and before the `lea`, and `fld entity->m_boxY` after the `lea`.

Module measured **84.45% / 84.45%**, `Implemented 100.00% (97/97)`,
`datacmp` 363 variables / 0 issues, `verexp` empty, 6/6 vtables 100%,
`.text` parity `0x122e0`.

## Live sea-save command menu fix: target-scan distance init (2026-12-22)

`NAVIGATOR::Execute` now initializes `m_ui.m_nearestTargetDist` and
`m_ui.m_nearestOtherDist` to `10000.0f` (`0x461C4000` in the reference
vector at `0x10004e35`/`0x10004e42`), not `220.0f`. With the sea HUD now
receiving input (SQUAD_CONTROL watcher fix), the `220.0f` reset made the
threshold test `nearestTargetDist > 220.0f` fail on every frame near Highrock,
so `m_stateFlags` lost bit 0 and `UpdateCommandState` skipped the `Карта`
command (`На землю` appeared instead). The reference comparison values stay
`220.0f`; only the scan reset changed. Verified live against
`backup/MODULES`: Enter after loading the Highrock sea save now shows the
original `Карта` command bar with map/town/chase icons. `reccmp --nolib`
remains **84.43% / 84.43%**, `Implemented 100.00% (97/97)`, `datacmp` 363
variables / 0 issues, `verexp` empty, 6/6 vtables 100%, `.text` parity
`0x122e0`.

## Live sea-save HUD fix: `NAVIGATOR::Realize` gate (2026-12-21)

The six HUD/compass gate checks in `NAVIGATOR::Realize` used
`m_ui.m_interfaceActive` (`this+0x7F3BC`) instead of the reference field at
`this+0x7F3B8` (`m_ui.m_hideInterface`; set while the hide-interface key
is held and zeroed in `Init`). After the map-description message 14 set
`m_interfaceActive = 1`, `Realize` skipped the compass, gauges and the city/
board/assault buttons. Pointing the six checks at the reference field restores
the top-left city icon, top-right compass and HUD on sea load; verified against
the original `backup/MODULES/NAVIGATOR.dll` live. `ProcessMessage(dword iMsg)`
keeps the `m_interfaceActive` guard (reference checks `0x7F3BC` there).
`reccmp --nolib` remains Implemented 100.00% (97/97), Accuracy 84.43%,
Progress 84.43%; datacmp 363 variables / 0 issues; 6/6 vtables 100%;
`.text` parity `0x122e0`.

## Twenty-ninth pass: `NAVIGATOR::Init` 55.84 -> 83.76%

Functional identity was checked against live REA Ghidra pseudocode for
`0x10001ad0` (evidence
`ev_137170a288cd3fc85fa3134cb30ff380263eb338c6ca66ee9969f3040c2a5614`)
and the IDA assembly at `ref/rea/ida/NAVIGATOR/asm/10001AD0.asm`. Real
source/layout mismatches fixed without byte patching:

1. Initial field writes: the early slot is `m_previousTargetId`, not
   `m_map.m_showCompass`; added the missing `m_worldToMapScaleY` and
   `m_ui.m_scrollTop = 1` initialisation.
2. `NAV_DAMAGE_LAYOUT`/`NAV_DAMAGE_LEVEL`: corrected the field mapping into
   three `NAV_DAMAGE_LEVEL` records (`left/right/top/bottom/alpha/uv`) and
   split the zoom/charge position fields into `RECT_F` records at the
   reference outer offsets.
3. `NavParseInt`/`NavParseFloat` are `NAVIGATOR_IDF` member methods (call
   sites pass `m_idf` in ECX), not `__stdcall` free functions; moved the
   declarations/definitions and updated the catalogue symbols to
   `?NavParseInt@NAVIGATOR_IDF@@QAEPBDPAHPBD@Z` and
   `?NavParseFloat@NAVIGATOR_IDF@@QAEPBDPAMPBD@Z`.
4. `Open()` result handling, IDF format-string symbols, target/panel/damage/
   charge write order, and float-vs-double precision now follow the
   reference. `left`/`right`/`dheight`/`d`/`value` and selected other locals
   are intentionally left uninitialised where the reference has no zero
   store; hoisting the `number[16]` and damage/zoom locals to function scope
   matches the reference frame size `0x358`.
5. The three annotation names for the shared folded base/Entity stubs stay on
   the names present in the RTM PDB (`?Realize@Entity@@UAEKK@Z`,
   `?Realize@NAVIGATOR_BASE@@UAEKK@Z`, `??_GNAVIGATOR_BASE@@UAEPAXI@Z`).

Residue: remaining differences are stack-slot ordering, register allocation/
pointer-base choices in the zoom/main-button/final sections, and loop/charge
store ordering; no missing reference logic is known. `NAVIGATOR::Init` is
**83.76%**; module measured **84.43% / 84.43%**, `.text` parity `0x122c0`,
`datacmp` 362 variables / 0 issues, `verexp` empty, 6/6 vtables 100%,
annotation lint and `ref_inventory --check-catalogue` clean.

## Twenty-eighth pass: `NAVIGATOR_MAP::BuildPath` 57.65 -> 100%

Functional identity was checked against live REA Ghidra analysis of
`0x1000b920` (evidence `ev_7736a5311be3753c887b7ebc52f25e8eb0b5134eea3811781e99c9949aaadb1a`):
the loop logic, limits, writes and returns already matched. The remaining
differences were ABI/layout, resolved from the reference call sites and the
VC6 backend sources:

1. `NextDir` is a **member of `NAVIGATOR_MAP`**, not a global `__stdcall`
   function. Both callers (`BuildPath` here and `FindPath3` at `0x1000c445` /
   `0x1000c594`) load `ECX = this` before calling `0x1000b550`. Its body never
   uses `this`, so the old global declaration produced the same function body
   but omitted `mov ecx, edi` at the call sites. Moving the declaration and
   definition into `NAVIGATOR_MAP` adds the reference call sequence; the
   catalogue symbol is now
   `?NextDir@NAVIGATOR_MAP@@QAEPAUNAV_POINT@@PAU2@00H@Z`.
2. The reference reuses the incoming `a4`/`a5` argument stack slots as
   `NAV_POINT target` (`&target == &a4`, no separate frame slot); the local
   variable form added an extra slot and changed register assignment. Bind a
   local reference to those contiguous argument slots:
   `NAV_POINT & target = *(NAV_POINT *)&a4;`.
3. The reference frame is `0x20`: `cur` at `+0x10`, `nxt` at `+0x18`,
   `StepDir` output temp at `+0x20`, and `NextDir` output temp at `+0x28`.
   Using `NAV_POINT cur; cur.x = a2; cur.y = a3; m_temp[0] = cur;`, a distinct
   `step` output coerced through `*StepDir(...)`, a single `count`, an explicit
   `NAV_POINT * dst = &m_temp[1]` walk, and
   `target = *NextDir(...)` reproduces the reference frame and register roles
   (`EDI=this`, `ESI=dst`, `EBP=a2`, `EBX=count`).

`NAVIGATOR_MAP::BuildPath` is **100.00%**; module measured
**84.46% / 84.46%**, `.text` parity `0x12330`, `datacmp` 362 variables /
0 issues, `verexp` empty.

## Twenty-seventh pass: `NAVIGATOR::UpdateCompass` 57.71 -> 78.34%

Functional identity was checked against live REA Ghidra analysis of
`0x10006510` (evidence `ev_cad8e661370ec16b34775351a56eed2a0f91979822dd7b071664eedd6fbef01a`,
with IDA pseudocode/stack layout cross-check). Two real mismatches were found
and fixed:

1. The draw loop updates **all three** vertex colors in the reference
   (`0x10006631`, `0x10006635`, `0x10006639`); the source only assigned
   `tri[1].color`/`tri[2].color`, leaving `tri[0].color` white. Added
   `tri[0].color = color;`.
2. The reference computes `v7 = v6 + 0.034906585f` as a wider value, stores the
   rounded `float v27 = v7`, uses **unrounded `v7`** for `cos` and rounded
   `v27` for `sin` (`FST` keep before `FCOS`, then `FLD` before `FSIN`). The
   source used one `float v27` for both; now uses `double v7`/`float v27` and
   computes the initial `v24`/`v25` from `v6 + step` directly.

The pass also aligned the remaining reference constants/forms: exact
`1.5707963267948966`/`0.15915494309189535` doubles, `0.10471976f`, float
`v9/v17/v19/v22/v23` and `0.0f` negative checks (dword `FCOM`), target
`v16 = ship->m_screenX` with `if (v16 - v26 == 0.0f)`/`if (v16 > v26)` to match
the `FSUB`/`FCOM` and `FPATAN` compare branch, ordered `ent` field loads and
the indexed `m_map.m_targets[v13]` form (reference base is `m_70`, offset
`-0x70`). `D3D_TLVERTEX tri[16]` matches the reference 0x200-byte array block.

Residue: reference frame is `0x220` (8 scalar stack slots) vs ours `0x214`
(5 scalar slots). IDA shows the reference's `v24..v31` slots (`v28/v29`
share one slot) plus one compiler spill; our compiler coalesces `v26` into the
dead `v25` slot and `v31` into the dead `v24` slot and emits fewer old-`v24`/
`v25` spills in the draw loop (`c2/frame/pack_stack_slots.c`,
`c2/frame/sort_stack_slots_by_density.c`). This is a stack-slot/register
allocation residue, not missing logic. Row measured **78.34%**; module
**84.03% / 84.03%**.

## Twenty-sixth pass: `NAVIGATOR::CheckTargets` 59.67 -> 100%

Functional identity was checked against live REA Ghidra analysis of
`0x100088b0` (evidence `ev_44ee53b2d355e5cd1c014d1f61464ed683e03f513a2d74cf774cba13437e10e7`).
One real value bug was found: the fallback radius stored when the computed
radius is non-positive is **`1.5f`** (`0x3fc00000`), not `3.0f`. The distance
predicate is `targetRadius*targetRadius*1.1f > dx*dx + dz*dz` (written equivalently as
`dx*dx + dz*dz < targetRadius*targetRadius*1.1f` to get the reference `fcompp`/`test ah,0x41`
sequence).

The rest was VC6 layout. Direct `m_map.m_targets[index]` field expressions in
both loops (instead of record-pointer locals) reproduce the reference pointer
bases and loop layout: first loop `lea esi,[edi+0x73148]`, second loop
`lea ecx,[edi+0x73134]` with the reference `jl` backedge and return-1/return-0
tails. Declaration order `targetCount, px, pz, scale` and a `for` loop in the second
pass give the reference startup schedule (`fmul`/`fstp` placement).

`NAVIGATOR::CheckTargets` is **100.00%**; module measured **83.81% / 83.81%**,
`.text` parity `0x12340`, `datacmp` 362 variables / 0 issues, `verexp` empty.

## Twenty-fifth pass: `NAVIGATOR::UpdateTargets` 62.30 -> 78.14%

Functional identity was checked against live REA Ghidra analysis of
`0x100083c0` (evidence `ev_b943b6cc9e5b048527b68f67ee7f95e417be9c0bc03baa5cecbf557db4b79759`)
and the IDA pseudocode dump: timer accumulation/clamps, `a40`/`a84` event
payloads, target-index skip, flag reset and `CheckPoint` result handling all
match; only code-generation shape differed. Two real source fixes:

1. The function is `void`, not `int`: the reference epilogue has no
   `xor eax,eax` and leaves EAX from the loop exit. Updated the header and the
   catalogue symbol (`?UpdateTargets@NAVIGATOR@@QAEXH@Z`).
2. The loops and the pre-loop current-target event use direct
   `m_map.m_targets[targetIndex]` / `m_map.m_targets[i]` indexing instead of record
   pointer locals. This reproduces the reference bases: first loop
   `lea edi,[esi+0x7313c]` (`&timer8`), second loop base `this+0x73198`
   (`&flag64`), and the current-target `lea edi,[esi+eax*4]` with
   `+0x73134`/`+0x73198` field offsets.

Residue: **78.14%**. The source is functionally identical, but VC6 colours
`cur` in `ebp` and spills `targetIndex`/the synthetic target base, whereas the
reference spills `cur` to `[esp+0x30]`, keeps `targetIndex` in `ebx` and gives `ebp` to
the second-loop target base. The frame is therefore `sub esp,0x20` vs `0x1c`
and `out[4]` lands at `[esp+0x20]` vs `[esp+0x18]`; all calls, field accesses
and branches are present. Module measured **83.39% / 83.39%**, `.text` parity
`0x12340`, `datacmp` 362 variables / 0 issues, `verexp` empty.

## Twenty-fourth pass: `NAVIGATOR::SendTargetEvent` 63.54 -> 100%

Functional identity was checked against live REA Ghidra analysis of
`0x10008780` (evidence `ev_88b3a51fdcad8131f8d1a1869b86c98308b9679f432306ae06667483a0dc65cc`).
Three real source differences remained:

1. The reference frame is `0x810`: a 0x10-byte `MESSAGE_HEAD` local at
   `[esp+0x10]` copies `eventPacket->m_message.head` before the 0x800-byte packet
   buffer at `[esp+0x20]`; `memcpy` uses `header.id`. Restored the local header.
2. The loop tests `i < m_map.m_targetCount` directly (reloading the field each
   iteration); the old cached `count` local produced a decrement loop.
3. The reference has no explicit return value on fall-through paths (C4715):
   the body is under `if (id > 0)`, and EAX is left from the last operation
   (friendly loop returns `m_map.m_targetCount`, negative `selectedTargetId`
   returns itself, a null entity selector returns 0); only `ProcessMessage`
   returns explicitly. Restored that shape.

`NAVIGATOR::SendTargetEvent` is **100.00%**; module measured
**83.23% / 83.23%**, `.text` parity `0x12340`, `datacmp` 362 variables / 0
issues, `verexp` empty.

## Twenty-third pass: `NavParseFloat` 64.75 -> 100%

Functional identity was checked against live REA Ghidra analysis of
`0x100018b0` (evidence `ev_d4fd300327583394ddb075182973f827e6d6abcb77a98bb6705879572704a86b`):
branches, 64-char cap, `atof` calls, float stores and return values already
matched the reference. The same block-layout issue as `NavParseInt` remained:
the old initial-space early return duplicated the parse block, and the
loop/null/overflow tails were laid out incorrectly. Applying the same
`for (;;)` form with the space check at the top and `(float)atof(buffer)` gives
the reference block order and `fstp` scheduling:

```cpp
for (;;)
{
    if (buffer[i] == ' ')
        break;
    if (!*p)
    {
        buffer[i] = 0;
        *out = (float)atof(buffer);
        return 0;
    }
    ++i;
    ++p;
    if (i > 64)
    {
        *out = 0.0f;
        return 0;
    }
    buffer[i] = *p;
}
buffer[i] = 0;
*out = (float)atof(buffer);
return text + i + 1;
```

`NavParseFloat` is **100.00%**; module measured **82.85% / 82.85%**, `.text`
parity `0x12320`, `datacmp` 362 variables / 0 issues, `verexp` empty.

## Twenty-second pass: `NavParseInt` 64.75 -> 100%

Functional identity was checked against live REA Ghidra analysis of
`0x100017f0` (evidence `ev_085f6d188920cda388ddea9dec50742d47aef93fc0229c6129594277ab610acb`):
the branches, 64-char cap, `atoi` calls and return forms already matched the
reference; only the block layout differed. The reference shares the space-parse
tail between the initial-space path and the loop-space path and keeps the early
null-text block separate from the overflow block.

The earlier wrapper/`while` forms either duplicated the space-parse block,
placed the early null and overflow `return 0` tails into one shared block, or
left an extra post-loop cap check. The matching source form uses a `for (;;)`
loop with the space exit at the top and the overflow return inside the loop:

```cpp
for (;;)
{
    if (buffer[i] == ' ')
        break;
    if (!*p)
    {
        buffer[i] = 0;
        *out = atoi(buffer);
        return 0;
    }
    ++i;
    ++p;
    if (i > 64)
    {
        *out = 0;
        return 0;
    }
    buffer[i] = *p;
}
buffer[i] = 0;
*out = atoi(buffer);
return text + i + 1;
```

`c2/flowgraph/cfg_relayout_rpo.c`, `c2/postopt/block_mover.c` and the
return-tail/cross-jump passes explain the difference: this form rotates the
loop check to the reference bottom compare, keeps the early null-text block
separate, and places the overflow return last without a post-loop check.
`NavParseInt` is **100.00%**; module measured **82.49% / 82.49%**, `.text`
parity `0x12350`, `datacmp` 362 variables / 0 issues, `verexp` empty.

## Twenty-first pass: `NAVIGATOR::SelectAmmo` 65.52 -> 100%

Functional identity was checked against live REA Ghidra analysis of
`0x100072d0` (evidence `ev_ca2c5900e8358ed137fcf5aefd40587ad6fb33ecbe84bd4fcbb40746314adba8`)
and `0x1000cbff` (`_strtod`, evidence
`ev_dcc82120dd652c7e03d3e1f7f5be9306798f87c95e8406f9e6b7ab3ad12541a2`).
The rows differed in real fields/expression form, not logic:

1. Removed the cached `ship` local and used `m_ui.m_currentShip` directly in
   the four `GetItemCount` calls, `strcpy` and the guard. The reference
   reloads `[esi+0x7f40c]` before every call; the old cache added a spill at
   `[esp+0x10]`, giving frame `0x222c4` instead of the reference `0x222c0`.
2. The 2028 event is dispatched through `m_api` (`+0x158`), not `m_dispatch`
   (`+0x15c`); the reference loads `[esi+0x158]` before `a46`.
3. `strcpy` indexes `aCannonballs_0[m_map.m_selectedAmmo]` (reload after the
   event call), not the local `index`; keeping `index` live across the call
   caused the register-role swap and (with `ship`) the vtable spill.
4. Kept `rec = idf.FindRecord(String1, name)` as a local but nested
   `strtod(idf.GetField(rec, aFirerangeModif), 0)` in the assignment so the
   `push 0` for `strtod` is scheduled after `FindRecord` and before
   `GetField`, matching the reference call order.
5. Catalogue LIBRARY marker at `0x1000CBD0` renamed from `__alloca_probe` to
   our PDB's `__chkstk`, closing the `<OFFSET1>` vs `__chkstk` row diff.

`NAVIGATOR::SelectAmmo` is **100.00%**; module measured **82.13% / 82.13%**,
`.text` parity `0x12380`, `datacmp` 362 variables / 0 issues, `verexp` empty.

## Twentieth pass: `NAVIGATOR::AddTarget` 66.67 -> 100%

Functional identity was checked against live REA Ghidra analysis of
`0x100081b0` (evidence `ev_3fc90513fafa93af13f5eaf5f1742aae66eac1b6aaf5b07abdca64d6f317cd00`):
the reference scans an existing target with an index loop and returns `1`
immediately on an id match, then appends the new record using the count for
`id`/`color` and the search index for the five zeroed fields.

The remaining difference was the loop form. A `while` loop with a trailing
`if (v5 < v4) return 1;` forced VC6 to peel the first comparison through a
`ebp` pointer and swapped the zero-register role. Replacing it with the
reference index loop:

```cpp
int v5 = 0;
for (; v5 < v4; ++v5)
{
    if (m_map.m_targets[v5].id == id)
        return 1;
}
```

reproduces the exact prologue, `eax` search index, `edi` zero register,
`edx` target pointer walk and every field store/return path.
`NAVIGATOR::AddTarget` is **100.00%**; module measured **81.77% / 81.77%**.

## Nineteenth pass: `NAVIGATOR::LoadMap` 66.79 -> 98.11

Functional identity was checked against live REA Ghidra analysis of
`0x10006910` (evidence `ev_3aba5099a35cb8738770c649fb01d7afa7b558abbd907dbd6a9ca5a25951778a`
pseudocode and `ev_af4b7cd9c1e87e7eb17ac556f1b26b9931251a054285b33e390e716205cecb5c`
assembly). That found real source errors beyond codegen:

- The generated-map row loop incremented `y` twice (`++y` in the body plus the
  `for` increment), so only alternating rows were generated. The reference
  walks `y = 0..255` once (`for (; y < 256; ++y, row += 256)`).
- `v14`/`v22`/`v23` float counters were not the reference form; the reference
  converts the integer `x`/`y` counters (`fild`) and computes
  `pos.x = (float)x * scale + v16`, `pos.z = (float)y * scale + v16`.
- The height loop is `for (int v15 = 13; v15 > -13; --v15)` with the success
  `break`; `dir.y` is reused for the vertical step (no separate `v27`), `v24`
  is left uninitialized like the reference (no store), and one function-scope
  `bytesRead` buffer serves every `ReadFile`/`WriteFile` call.
- `strcat(..., ".dlm")`, double constants `0.5`/`0.05`, the `widthRadius > radius`
  ternary and the `v25`/`v32` declaration order reproduce the reference frame
  (`0x48`), branch order and x87 schedules.

The annotation at `0x10015A18` was also corrected from `GLOBAL
g_str_10015A18` to `STRING ".dlm"` (the reference points at the original
literal, matching the existing `STRING ".dlt"` marker at `0x10015AF4`). Reccmp
now matches the two suffix loads by literal content rather than by the
extraction-time global name; datacmp remains 0 issues with 362 variables.

Result: `NAVIGATOR::LoadMap` is **98.11%**. The remaining setup store/`lea`
ordering and indexed byte-store operand-order differences were later resolved
as source-form differences (function-scope `shipFilter`/`hitResult`/`dir` and
direct `m_world.m_mapGrid[y][x]` indexing; see `LoadMap closure` above).
Module measured **81.43% / 81.43%** at this pass.

## Eighteenth pass: `NAVIGATOR_MAP::InitMap` 70.00 -> 100%

Functional identity was checked against live REA Ghidra analysis of
`0x1000b520` (evidence `ev_aa1b75c192e9da2431c8529cea1468d2243cb3150d380b3a0ccd8c421e8bbf0a`):
the field offsets (`m_valid` at `+0`, `m_grid` at `+4`, `m_width` at `+8`,
`m_height` at `+0xC`), conditional valid flag and return of `grid` already
matched the reference. Only the load/store schedule and register roles
differed.

Moving the `m_grid` assignment before `m_width`/`m_height` and returning
`(int)grid` directly instead of a local `result` reproduces the reference
body exactly: `w` in `edx`, `grid` in `eax`, width store, height load,
`test eax,eax`, grid/height stores, conditional `mov [ecx],1`, `ret 0xC`.
`NAVIGATOR_MAP::InitMap` is **100.00%**; module measured **81.10% / 81.10%**.

## Seventeenth pass: `NAVIGATOR::RemoveTarget` 70.51 -> 100%

Functional identity was checked against live REA Ghidra analysis of
`0x10008260` (evidence `ev_b1525e153939891b6e9ef94cb6d6c6e13f6ebf8b0a6e5e72b808603ab789d25b`):
the checks, link clearing, target copy and trailing `id = -1` already matched
the reference; the remaining difference was VC6 block/loop layout.

Restored the reference loop structure:

- first scan: `for (i...) for (j...)` with `links[j] == id`, clearing the link
  and leaving both loops through `goto links_done` (the reference itself has
  `goto LAB_100082b2`; this matches the existing search-loop `goto` style in
  `h_mapui.cpp`);
- second scan: `for (found = 0; found < targetCount; ++found)` with `id == id` operand
  order, then a shared `int last = targetCount - 1;` used for both `memcpy` and the
  final `found == last` test. This reproduces the single `lea edx,[ecx-1]` and
  avoids the extra `dec`/displacement form;
- kept the early `if (targetCount <= 0) return 0;` so VC6 keeps the reference
  prologue, delayed `id` load and shared failure epilogue.

`NAVIGATOR::RemoveTarget` is **100.00%**; module measured **80.79% / 80.79%**.

## Sixteenth pass: `NAVIGATOR::CanTarget` 72.00 -> 100%

Functional identity was checked against live REA Ghidra analysis of
`0x10008650` (evidence `ev_072f3ab569d8970e690025dd68c05df216ae765a75e203a1575dd668d8d43715`):
the previous source already had the same checks, nation/boarding branches and
`abordageResults[nation]` indexing as the reference; only block layout
differed.

The mismatch was the `v7` assignment form. The nested `if/else` made VC6 keep
`v7 = 0` in the else branch and lay out the `v7 = 1` block before the boarding
checks, shifting the `je` targets and the shared return tail. The compiler
decompilation (`c2/flowgraph/cfg_relayout_rpo.c`, `c2/postopt/block_mover.c`,
`c2/lower/pass_merge_return_tails.c`) shows the layout comes from branch/block
ordering, not the checks. Writing the value as a short-circuit expression:

```cpp
int v7 = (v5 == 1 || (v6 = m_ui.m_currentShip->m_nation) == 1);
if (!v7 && v5 == v6)
    return 0;
```

produces the reference layout: `xor ecx, ecx; cmp edx, eax; je` to the fail
tail, the `mov ecx, 1; jmp` block after the success return, and the shared fail
epilogue last. `NAVIGATOR::CanTarget` is **100.00%**; module measured
**80.49% / 80.49%**.

## Fifteenth pass: `NAVIGATOR::UpdateModeText` 75.11 -> 100% effective

Functional identity was checked against the REA dumps (`ref/rea/ida/asm/10004790.asm`,
`ref/rea/ida/pseudocode/functions/10004790.c`; live IDA REA analysis of
`0x10004790` also reports 113 instructions). Three real source differences were
fixed:

1. `SOUND_API::GetMusicProgress(dword)` returns `float` (ST0), not `void`; the discarded
   call result is `fstp st(0)` before `_strcmpi`. `SOUND_API`
   (`sd1_source/COMMON_H/sound_api.h`, the same vtable slot used by
   `CORE::m_audio`) already carries the same signature.
2. Both `m_dispatch->a46(517, 5, 0, "sll", ...)` calls have eight arguments
   after `this`: the missing trailing `0` was restored for both
   (`..., String2, 0, 0` and `..., m_statusText, 9, 0`).
3. The switch performs `strcpy` in each case instead of assigning a shared
   `v5` and testing it afterwards. VC6 lowers each `strcpy` inline
   (`c2/lower/lower_strcpy_or_strset.c`) and tail-merges the common copy body,
   giving the reference per-case `lea edx,String2` plus `mov edi,source` and
   the shared `repne scasb` copy block.

The reference also keeps one shared epilogue; wrapping the body in `if (result)`
with a single final `return result` and using the `send` flag around the loop
matches the CFG. `c2/flowgraph/duplicate_exit_block_into_predecessors.c`
explains the earlier duplicated epilogue: under `/Ot` (`g_opt_favor_speed`) a
small exit block is copied into predecessors, so a separate early `return`
produced its own inline epilogue.

Result at this pass: `NAVIGATOR::UpdateModeText` is **100.00% effective**
(`94.69%` raw). The only remaining difference is a register-colouring tie-break in the
`a2 == 1` loop: the reference keeps the index in `esi` and the row pointer in
`edi`; ours swaps those two roles (`xor esi,esi; lea edi,...` vs
`xor edi,edi; lea esi,...`), while every instruction and data flow is
otherwise identical. This is an effective match in reccmp
(`c2/regalloc/choose_register_for_live_range.c` colour tie).

Recheck (2026-12-26, RTM 8168): functional identity re-verified against
`ref/rea/ida/NAVIGATOR/asm/10004790.asm` and the Ghidra dump. The loop
colour tie is stable under clean source-form probes: explicit row pointer or
array-index forms, pointer-first/counter-first update orders, `for`/`while`
loop shapes, counter update spellings (`++`, `++` postfix, `+=`, `= + 1`),
aliases (`NAVIGATOR_WORLD &`, `NAVIGATOR_WORLD *`, `char (*)[64]`,
`const char *`), declaration scope/name changes, mode switch vs if-chain,
goto/switch control flow, an inlined loop helper, and flag/pragma probes.
Using `if (!_strcmpi(...)) { result = 0; send = false; break; }` does flip the
loop to the reference `esi`=index / `edi`=row-pointer colours, but VC6 `/Ot`
then tail-duplicates the constant-0 return epilogue
(`duplicate_exit_block_into_predecessors`), adding a second epilogue with
`xor eax,eax` and wasting 4 of 330 bytes (96.14% raw), so the clean
`result = _strcmpi(...)` form with the single shared epilogue is retained at
94.69% raw / 100% effective.

Follow-up recheck (2026-12-26): additional clean source shapes all compiled to
the same 113-instruction body with only the six loop-register operands
swapped: explicit `char *`/`char (*)[64]`/integer-offset row pointers and
update orders, top-tested `while (1)`/`do..while`/goto-label loops, found-flag
polarity, duplicated/else send tails, switch case permutations, loop-carried
index/pointer copies, mode-propagated bounds, algebraic identity expressions
and redundant labels/gotos. `score_live_ranges.c` explains the tie: the index
is live-through in the call block that references the row pointer, while the
pointer has no matching penalty; the only shapes that raised index priority
(`result = 0` in the match branch, doubled/extra index updates, extra index
conditions) changed the emitted instruction stream or added the duplicated
epilogue. Mixed SP3/RTM C1/C1XX/C2 components and `/Oa`/`/Ow`/`/Ox`/`/G3`-
`/G6`/`/d2Loop#` switches also produced the same colouring; the closure below
shows the missing source detail was a post-loop use of `musicSlot`.

## `NAVIGATOR::UpdateModeText` raw closure (2026-12-26)

The loop colouring was closed at **100.00% raw** (`matching` 1.0, `113/113`
instructions, 330-byte body, `diffs=0`) with the index declared outside the
`for` initializer and the idempotent post-loop guard kept inside the
`mode == 1` block:

```cpp
bool send = true;
int musicSlot;
if (mode == 1)
{
    for (musicSlot = 0; musicSlot < 4; ++musicSlot)
    {
        result = _strcmpi(currentText, m_world.m_musicNames[musicSlot]);
        if (!result)
        {
            send = false;
            break;
        }
    }
    if (musicSlot < 4)
        send = false;
}
```

The guard is semantically redundant (`send` is already false on the `break`
path and `musicSlot == 4` after a full run), but it keeps `musicSlot` live
across the loop exit during VC6 live-range scoring. That removes the index
live-through penalty relative to the row pointer in
`c2/regalloc/score_live_ranges.c`; VC6 then folds the guard away, leaving the
reference's single shared epilogue and colours (`esi` = index, `edi` = row
pointer). Verified with RTM 8168: `.text 0x12580` on both sides, reccmp
`Implemented 100.00% (97/97)`, `Accuracy 94.41%`, `Progress 94.41%`,
`datacmp` 362 variables / 0 issues, `verexp` empty, `vtable` 6/6 100%.

## Fourteenth pass: `NAVIGATOR::BuildMapMask` 78.00 -> 100%

`BuildMapMask` had two separate issues:

1. **Character constants sign-extended.** The reconstruction had typed
   `MarkPath(char)`, `AtTarget(char,char,char)` and `Offscreen(char,int*)`,
   so the calls from `BuildMapMask` emitted `push -2`/`push -1` (`6a FE`/`6a FF`)
   while the reference pushes zero-extended `0xFE`/`0xFF` as dwords
   (`68 FE 00 00 00`/`68 FF 00 00 00`). The reference bodies only use the low
   byte of these parameters, so the original methods take `int` (or another
   32-bit type); changing the three parameter types to `int` and dropping
   the `(char)` casts fixes all five pushes in `BuildMapMask`. The catalogue
   decorated names were updated to match our PDB: `?MarkPath@NAVIGATOR_MAP@@QAEHH@Z`,
   `?AtTarget@NAVIGATOR_MAP@@QAEHHHH@Z`, `?Offscreen@NAVIGATOR_MAP@@QAEHHPAH@Z`
   (the earlier `D` char names made the `0x1000836b` call target show as
   `<OFFSET1>`; with the `HHPAH` name it resolves to
   `NAVIGATOR_MAP::Offscreen` and `Implemented` returns to 97/97).

2. **Argument register/allocation form.** Our output emitted
   `mov eax,[esp+0xc]; mov ecx,[esp+8]; push eax; push ecx; dec ecx; push eax; push ecx`
   (`dec` reuses the `point[0]` live range after its last push). The reference
   emits `mov eax,[esp+8]; mov edx,[esp+0xc]; push edx; push eax;
   lea ecx,[eax-1]; push edx; push ecx`: the `point[0]-1` temp is a separate
   live range from `point[0]` (`enforce_two_address_form` /
   `tie_dest_to_source_temp` cannot tie the destination to a source that is
   still live for the arg-3 `push eax`), so instruction selection picks
   `lea ecx,[eax-1]` instead of the in-place `dec`. Forward propagation of a
   plain `int x = point[0] - 1;` or `const int x = ...` collapses back to the
   `dec` form. Keeping the start-X value as its own named temp with a
   reference binding (`const int & startX = point[0] - 1;`) keeps the temp
   definition ahead of the call-argument pushes and reproduces the exact
   reference instruction sequence. `NAVIGATOR::BuildMapMask` is **100%**
   (`50/50` instructions including prologue).

## Fourth pass: `NAVIGATOR_WORLD` composition

`NAVIGATOR_WORLD` is a **composition** of `NAVIGATOR_IDF m_idf` at `+0x000`
(same shape as `ABORDAGE_LOADER_WORLD`), not a public derived class. The
reference has no `NAVIGATOR_WORLD` vtable and no scalar deleting destructor:
`??1NAVIGATOR_WORLD` is a plain 5-byte `jmp NAVIGATOR_IDF::~NAVIGATOR_IDF`
thunk, and the constructor has no vptr store (the `m_idf` constructor stores
`NAVIGATOR_IDF::vftable` at `+0x000`). With inheritance VC6 emitted a spurious
`NAVIGATOR_WORLD` vtable + `??_G` and a vptr store in both the ctor (`96.30%`)
and dtor (`66.67%`). Converting the class to composition (`m_idf.Open` /
`m_idf.Close` / `m_idf.GetField` in `c_world.cpp`) reproduces the reference
bytes: `NAVIGATOR_WORLD::NAVIGATOR_WORLD` 96.30 -> **100%** and
`NAVIGATOR_WORLD::~NAVIGATOR_WORLD` 66.67 -> **100%**; `NAVIGATOR::~NAVIGATOR`
rises 86.67 -> 90.00 once its member-dtor call resolves.

The removed COMDATs changed the `/OPT:ICF` survivor-name permutation of the
folded `Entity` stubs, so the catalogue's folded-body names were re-pointed to
our PDB's names (AGENTS.md folded-name rule): `0x10001050` `?ProcessMessage@Entity`
-> `?Realize@Entity@@UAEKK@Z`, `0x10001090` `??_GEntity` ->
`??_GNAVIGATOR_BASE@@UAEPAXI@Z`, and `0x10009CF0` `??1NAVIGATOR_WORLD@@UAE@XZ`
-> `??1NAVIGATOR_WORLD@@QAE@XZ`. All 6 vtables return to 100% and all 96 rows
match.

## Fifth pass: `NAVIGATOR_IDF::Open` 94.44 -> 100%

The only differing block was the second `if (!h) return 0;`: the reference has
`test eax,eax; je <shared fail tail>` (the tail is `pop edi; xor eax,eax;
pop ebx; ret 4` and is also the fall-through of the `ReadFile` check), while
our source emitted a separate inline `jne +5; pop edi; pop ebx; ret 4` and
elided the `xor` because `eax` was still the zero test operand. The reference
shape is the standard C error-exit “goto” block: both the null-handle check
and the `ReadFile` check jump to one `fail: return 0;` label, which VC6 keeps
as a single shared return block with the explicit `xor eax,eax` constant
return; the `LoadIndex` failure stays a direct `return 0` (inline epilogue, no
`xor`), matching the reference. This is the same form already used by
`TARGET_IDF::Open` (100%) and `WSPOPUP_IDF::Open` (100%); compiler-side, the
shared tail comes from c2 keeping one block per source return label (see
`postopt/sink_common_tail_pair.c` / `sink_common_tails_of_label.c` for the
common-tail sinking that operates on distinct return blocks, which is why
separate `return 0` statements do not merge once the register holds the zero).
`NAVIGATOR_IDF::Open` is now **100%** (`71/71` instructions).

## Sixth pass: `NAVIGATOR_IDF::FindKey` 92.31 -> 100%

The reference body is byte-identical to `DT_IDF::FindRecord` and
`IDF::FindRecord` (81 bytes, both 100%). Its source shape is the plain
string hash loop plus a single counted loop:

```cpp
if (!m_keys) return -1;
int hash = 0;
int i = 0;
while (key[i]) { hash += key[i]; hash += hash << i; ++i; }
for (int j = 0; j < m_recordCount; ++j)
    if (hash == (int)m_keys[j]) return j;
return -1;
```

Our earlier form carried a separate `if (count <= 0) return -1;` guard, which
scheduled `xor eax,eax` (the loop counter) after the `test esi,esi; jle` check,
and pre-loaded the next byte with `key[v5 + 1]` giving `[esi+ecx+1]` instead of
the reference `[ecx+esi+1]` (the `while (key[i])` lowering in VC6 pre-loads
`key[i+1]` with the index as base). Switching to the sibling form fixes both:
`NAVIGATOR_IDF::FindKey` is **100%** (`38/38` instructions).

## Seventh pass: `NAVIGATOR::~NAVIGATOR` 90.32 -> 100%, 97 rows

The destructor had two remaining differences from the reference:

1. **Missing member call.** The reference body ends with
   `lea ecx,[esi+0x7e198]; call nullsub_1` (the one-byte `NAVIGATOR_UI::~`
   body at reference `0x1000b500`) before the WORLD/IDF destructor calls.
   Our `NAVIGATOR_UI::~NAVIGATOR_UI()` lived in the same TU as
   `NAVIGATOR::~NAVIGATOR()`, so `/Ob2` inlined the empty destructor and the
   call vanished. Moving the UI destructor definition to its own TU
   (`sd1_source/NAVIGATOR/zz_ui.cpp`) keeps it out-of-line, reproducing the
   call. Reference `0x1000b500` was annotated `LIBRARY nullsub_1`; it is the
   module's empty UI destructor inside the module code range, so the marker is
   now `FUNCTION 0x1000B500 ??1NAVIGATOR_UI@@QAE@XZ` (an extra exact row; the
   reference inventory still classifies the 1-byte body as `library`, listed
   for review by `ref_inventory.py`, exit 0).
2. **Scheduler order of the vptr store.** The reference writes the derived
   vtable after the first virtual call's vptr load:
   `push 0; mov ecx,[esi+158]; mov edx,[esi+4]; push edx; push 0;
   mov eax,[ecx]; mov [esi],vftable; call [eax+0xF8]`.
   Our build with only `/Ob2` emitted the vtable store two slots earlier.
   A VC6 RTM compile probe showed the reference order appears with `/Ow`
   (assume no aliasing); the store/load alias dependence disappears and the
   scheduler reproduces the exact reference order.
   `tools/recon/targets.json` `NAVIGATOR.cflags` now carries the same full
   reference flag list as its sibling modules: `/Od /Og /Oi /Ot /Oy /Ob2
   /Gs /Gy /Ow` (previously only `/Ob2`). `NAVIGATOR::~NAVIGATOR` is **100%**
   (`31/31` instructions).

## Eighth pass: `NAVIGATOR_WORLD::RandomShip` 89.26 -> 100%

Our `RandomShip` duplicated an explicit `if (m_shipCount <= 0) return -1;`
before each `for` loop in addition to the loop's own guard. The reference
emits only the loop guard per branch (`mov esi,[ecx+0x25ac0]; xor eax,eax;
test esi,esi; jle fail`), not a separate pre-check, and does not hoist the
common `m_shipCount` load above `test eax,eax` (the explicit pre-check made
VC6 emit a second `test esi,esi` and hoist the load). Removing both explicit
pre-checks leaves the clean `for` loops; the compiler then reproduces the
reference body exactly: `NAVIGATOR_WORLD::RandomShip` is **100%**.

## Ninth pass: `NAVIGATOR_SHIP_DATA::GetItemCount` 84.34 -> 100%

Our `GetItemCount` had `while (m_itemNames + offset)` (always true) plus a
separate `if (offset >= 4096) return 0;` after the increment. VC6 rotated that
into a bottom test of `m_itemNames + offset` and placed the offset bound as an
early `jge return`, giving extra blocks and register moves. Rewriting it as a
clean bounded loop

```cpp
for (int offset = 0; offset < 4096; offset += 32, ++i)
{
    if (!(m_itemNames + offset))
        return 0;
    if (!_strcmpi(name, m_itemNames + offset))
    {
        if (i < 0 || i >= 128)
            return 0;
        return m_itemCounts[i];
    }
}
```

reproduces the reference exactly: each iteration reloads `m_itemNames` at the
top (`mov eax,[ebx+0xa58]; add eax,esi; test eax,eax; jz return`), the match
tail stays at `i < 0 || i >= 128`, and the `cmp esi,0x1000; jl` back-edge sits
at the bottom. `NAVIGATOR_SHIP_DATA::GetItemCount` is **100%**.

## Tenth pass: `NAVIGATOR::InitMapTexture` 81.36 -> 100%

Three source-shape issues kept `InitMapTexture` below 100%:

1. The function marker was at `0x10007755`, skipping the real prologue at
   `0x10007750` (`sub esp,0x14; xor eax,eax`), so the prologue looked extra.
   The marker is now at `0x10007750` (the IDA mis-split start).
2. `strcat(m_world.m_mapPath, g_str_10015AF4)` referenced the reconstructed
   `char g_str_10015AF4[5]` global, which VC6 expands as a generic
   `scan-length + rep movsd/rep movsb` copy and keeps a separate copy from the
   reference `.dlt`. The reference line used the string literal `".dlt"`, which
   VC6 inlines as a fixed 5-byte copy (`mov ecx,[src]; mov al,[src+4];
   mov [edi],ecx; mov [edi+4],al`), reading the literal from `.data`. The
   function now uses `".dlt"`; the fake global `g_str_10015AF4` was removed from
   `0_data.cpp`/`NAVIGATOR_data.h`, and the reference slot `0x10015AF4` is
   catalogued as `STRING: ".dlt"` (same as other modules whose `.data` holds
   compiler string literals; datacmp 363 variables / 0 issues).
3. `int v19 = 0; int v18 = 0; void * lpBuffer = 0;` zeroed three out-parameter
   slots before the `s03` call, which kept `ebp` live as a zero and turned the
   `m_mapTextureId < 0` test into `cmp eax,ebp` instead of the reference
   `test eax,eax`. Removing the initializers (`int v19; int v18; void *lpBuffer;`,
   all written by `s03`) removes the stores and restores the reference stack
   offsets and `test eax,eax`.

`NAVIGATOR::InitMapTexture` is **100%** (`122/122` instructions including
prologue).

## Eleventh pass: `NAVIGATOR_SHIP_DATA::GetSkill` 80.00 -> 100%

Our `GetSkill` ended with `if (skillValue < 0) return 0; return skillValue;`.
VC6 optimized that form to a branchless clamp (`mov edi,m_penalty; mov ecx,0;
sub eax,edi; sets cl; dec ecx; and eax,ecx`), while the reference keeps the
branch (`mov edx,[ecx+0x860]; sub eax,edx; jns epilogue; xor eax,eax; ret 4`).
Writing the clamp as an assignment before the single return,

```cpp
int skillValue = total - m_penalty;
if (skillValue < 0)
    skillValue = 0;
return skillValue;
```

keeps the conditional return block (`jns` over `xor eax,eax`) and matches the
reference exactly: `NAVIGATOR_SHIP_DATA::GetSkill` is **100%**.

## Twelfth pass: `NAVIGATOR::IsFriendlyTarget` 79.49 -> 100%

Our `IsFriendlyTarget` kept the current ship in a local variable:
`NAVIGATOR_SHIP_DATA * current = m_ui.m_currentShip;`. VC6 then kept
`current` in `esi` across the `a40` call, whereas the reference keeps `this`
in `esi` and reloads `m_ui.m_currentShip` after the call
(`mov esi,[esi+0x7f40c]`). Removing the local and reading
`m_ui.m_currentShip` directly (for the null check, the identity test and the
`m_abordageShips[i]` loop) reproduces the reference register allocation and
reload exactly. `NAVIGATOR::IsFriendlyTarget` is **100%** (`29/29`
instructions).

## Thirteenth pass: `NAV_CLOCK::NAV_CLOCK` 79.01 -> 100%

The constructor body assigns the same constants; only the assignment order
affected VC6's register allocation and scheduling. The reference uses
`eax` for the zero stores (kept from the `memset` fill value),
`ecx` for the three `1` stores and then `or ecx,-1` for the `-1` stores.
The statement order that reproduces the reference bytes exactly is:

```cpp
m_04[0] = 60000;
m_4C = 1.0f;
m_04[1] = 60; m_04[2] = 24; m_04[3] = 31; m_04[4] = 12;
m_1C[0] = 0;
m_1C[1] = 1; m_1C[3] = 1; m_1C[4] = 1;
m_04[5] = (dword)-1; m_50 = -1;
m_1C[2] = 0; m_1C[5] = 0; m_54 = 0; m_58 = 0;
```

`NAV_CLOCK::NAV_CLOCK` is **100%** (`40/40` instructions).

## Third pass (kept for reference)

Previous pass-2 commit: `4c5b309` (Accuracy/Progress 73.94%, 39 exact,
41 rows below 70). This third pass gained +3.67 points and +4 exact rows.

## Verification (final RTM build)

- `build.ps1 -Target NAVIGATOR` (RTM): accepted + analysis built.
- `build_debug_vc6.py --target NAVIGATOR --skip-build`: `.text 0x123d0 bytes on both sides`.
- `reccmp --target NAVIGATOR --nolib`: `Implemented 100.00% (97/97)`,
  `Accuracy 80.20%`, `Progress 80.20%`.
- `reccmp-datacmp --target NAVIGATOR --all --verbose`:
  `Variables: 363. Issues: 0` (`g_str_10015AF4` at 0x10015AF4 is the
  `.dlt` string literal and is now a STRING marker).
- `reccmp-verexp --target NAVIGATOR`: empty, exit 0.
- `reccmp-vtable --target NAVIGATOR`: `Vtables found: 6`, `100% match`.
- `blindspots.py --module NAVIGATOR`: `blind: 0 procedures, 0 bytes`,
  `gap-unexplained: 0 (0 with non-padding bytes)`, `0 strong`.
- `structure_audit.py --module NAVIGATOR`: module code range still only the
  3-byte padding at `0x100076d1`; `structure_only_strong: []`;
  `rtti_unmarked: []`.
- `tools/reccmp/annotations_lint.py --strict --refs ref/MODULES`: exit 0.
- `ref_inventory.py --check-catalogue reccmp/annotations/NAVIGATOR.cpp --target NAVIGATOR`: clean
  (current in-memory inventory: 278 bodies = 90 module + 181 library + 7 unknown;
  `check_catalogue`: module bodies 90, marked 277).

## Third-pass changes

### Compiler target / CRT initializer (items 1 and 4)

- `tools/recon/targets.json` (own NAVIGATOR row only): added `/Ob2` to `cflags`.
  Evidence: the reference has a single combined static initializer
  (`$E4`: direct constructor call + `_atexit` registration) and an inlined
  destructor callback (`$E2`); with `/O2` (`/Ob1`) VC6 emits four helpers
  (`$E1`/`$E2`/`$E3`/`$E4` with call/jmp thunks). A toolchain probe with the
  RTM compiler confirmed `/O2 /Ob2` produces exactly the reference two-function
  shape. This also makes `NAVIGATOR_IDF::`scalar deleting destructor`` inline
  the out-of-line destructor body: 37.5% -> **100%**.
- `g_clockManager` global marker added at reference `0x10016F38`; this lets
  reccmp resolve the reference reloc offsets (`g_clockManager`,
  `g_clockManager+0xB0`) and turns both CRT rows into **100% / 100%**
  (`$CRT_CPP_Initializer(1)` and `(2)`, 0%/60% before).
- `NAVIGATOR::~NAVIGATOR()` definition moved from `e_entity.cpp` to
  `z_misc.cpp` so the scalar deleting destructor keeps calling the
  out-of-line destructor under `/Ob2` (reference scalar dtor is a 30-byte
  call+delete wrapper). Scalar dtor 100%, normal destructor row preserved.
- Catalogue folded names updated for the `/Ob2` ICF choices:
  `0x10001080 -> ?CreateState@Entity...`, `0x10001090 -> ??_GEntity...`;
  static init comments `$E4` at 0x10001970 and `$E2` at 0x10001990.
- `LoadIndex`: hoisted `m_fieldCount` to `v5` before the offset update as in
  the reference; 97.44% -> **100%**.
- `NAV_CLOCK_MANAGER` constructor zero-region fix (introduced in pass 2) stays
  at **100%**.

### Real logic/source-form fixes in low rows

- `NAVIGATOR::SelectAmmo`: fixed a real bug: the reference indexes
  `m_ui.m_ammoCounts[index]` (`this+0x7F3EC + 4*index`); our old code tested
  `m_ammoCannonballs + index*4`. Replaced the four ammo fields with typed
  `int m_ammoCounts[4]` plus `NAV_AMMO_*` enum, matching `0x7F3EC..0x7F3FB`.
  Also restored the reference name-table search. 58.7% -> 65.5% (later 100%,
  see twenty-first pass).
- `NAVIGATOR::BuildMapMask`: fixed return value: reference returns the result
  of the last `MarkPath(0)` (or `Offscreen` result on failure), not constant 0;
  rewrote the grid mask pass as the reference pointer walk. 60.8% -> 78.0%.
- `NAVIGATOR::AddTarget`: restored reference flow: existing target returns 1
  immediately without resetting fields; newly appended target initializes in
  reference order (`timer8`, `timerC`, `flag64`, `flag68`, `timer10`) using the
  index variable. 48.7% -> 66.7% (later 100%, see twentieth pass).
- `NAVIGATOR::RemoveTarget`: rewrote the 16-link scan as an index/break loop
  matching the reference (no extra `bool cleared` branch). 40.5% -> 70.5%
  (later 100%, see seventeenth pass).
- `NAVIGATOR::CanTarget`: direct field reloads instead of a long-lived
  `current` local; category guard rewritten as `cat != 2 && cat != 0 && cat != 1`
  in reference compare order. 39.0% -> 72.0% (later 100%, see sixteenth pass).
- `NAVIGATOR::UpdateCompassUV`: removed temp locals and used direct reference
  expressions; 69.2% -> **100%**.
- `NAVIGATOR::BuildRotatedQuad`: investigated all variants (pointer loop,
  field-order, array layout, X/Y transform); actual math/u/v already corrected
  in pass 2. Restored the best clean form (33.54%); remaining difference is
  register allocation (compiler uses an extra `ebp`/spills due local arrays),
  not a missing transform term.
- `NAVIGATOR::f4`/`f5`/`ProcessMessage`/`Init`/`Realize`/`UpdateGame`/`DrawMap`
  /`BuildMapData`/`LoadMap`/`UpdateCompass`: calls, constants, offsets, event
  ids, field names and branch paths were rechecked against pseudocode/asm.
  Direct local cleanup was applied to `LoadMap` (branch order/inverted
  read/create paths: 46.7% -> 66.8% in pass 2) and `f5` (wParam/float fixes).
  Large bodies still have source-order/stack-layout differences; see table.
- `NAVIGATOR_MAP::MarkPath`: replaced by the clean direct-index loop (no
  pointer locals) 18.2% -> 30.8%; later closed to **100%** with the halfWidth/
  halfHeight setup, early return and pointer `while` loop (see top section).
- `CheckTargets`: rewritten with pointer loops and separate px/pz/scale locals
  matching the reference; 54.1% -> 59.7% (logic later fixed and closed to
  **100%**, see twenty-sixth pass).
- `NavParseInt/Float`: retained clean duplicate-return form (65.22%); reference
  uses goto LABEL_8 to share the tail parse block; goto is not allowed here.
  `NavParseInt` later reached **100%** with the `for (;;)` form (twenty-second
  pass), and `NavParseFloat` followed in the twenty-third pass.
- `FindNearbyPoint`: closed to **100.00%** (300/300) with `int ids[10]`,
  the non-rotated `while (1)` iteration guard and the reference radius update
  ordering; see the top section.
- `NAVIGATOR_WORLD::~NAVIGATOR_WORLD` remains 66.7%: reference is a bare
  `jmp NAVIGATOR_IDF::~IDF` thunk without a WORLD vtable store; explicit
  out-of-line dtor emits vtable store, while removing it drops the symbol row
  (95/96). Documented residue.
- `NAVIGATOR_SHIP_DATA::GetItemCount` 84.3%, `GetSkill` 80.0%,
  `NAV_CLOCK::NAV_CLOCK` 79.0%, `InitMapTexture` 80.7% remained unchanged
  (>70%, source/register residue only).

## Remaining rows below 70% (RTM)

| Address | Row | Score | Concrete verification / residue |
|---|---|---:|---|
| 0x1000c3b0 | `FindPath3` | 14.09 | Present: both search halves, `StepDir` dirs 0/1, `NextDir`, `LineClearTarget`, 2048 temp limit, distance/path copies, `a10` flags. Large control-flow/stack layout rewrite; unresolved source form. |
| 0x1000ba70 | `AtTarget` | 42.74 | Present and functionally verified: top-scope locals + `width` copy, bottom-tested row/column loops, edge/target acquisition, toggle/write and row-offset advance. Residue: reference `this=EBP`/`col=ESI`/linear-index `EDX` with `m_grid`/`m_width` reloads vs ours `width=EBP`/`col=EDX`/row-base pointer `ESI` (56 vs 61 instructions). |
| 0x1000be40 | `CheckPoint` | 21.12 | Present: Bresenham init/clamp 2048, bounds zero sample, `*a8` flag/run test, return 0/1. Source-form/register residue. |
| 0x1000c760 | `PrunePath` | 28.77 | Present: all LineClear pairs, farthest index `v3`, path rewrite, final copy and count update. Source-form residue. |
| 0x1000bfe0 | `ScanBlock` | 41.31 | Present and functionally verified: 2048 clamp, boundary zero load, x/y Bresenham accumulators, block outputs and `a6/a7/a8`. Residue is VC6 `/Og` register/stack-slot allocation and `cellValue` branch threading (reference frame `0x24` vs ours `0x18`). |
| 0x10003500 | `BuildRotatedQuad` | 33.54 | Actual transform `x'=a5+a7*x+a8*y`, `y'=a6+a7*y-a8*x`, U `{0,1,1,0}`, V `{0,0,1,1}` fixed in pass 2. Remaining is register allocation/local array stack layout (no missing math). |
| 0x1000b5f0 | `StepToClear` | 92.12 | Functionally identical: `probe=*from` decrements, `probeDir=*StepDir(...)`, 8-dir init, 128-pass clear search, bounds/output. Residue: rayX add C2 operand-tie (`mov ecx, ebp` + temp x load vs our commuted `mov ecx,[x]; add ecx,ebp`). |
| 0x1000c180 | `FindPath2` | 36.75 | Present: start/end checks, ScanBlock, FindPath3 retry (255), PrunePath loop (16), path bounds. Source-form residue. |
| 0x10005700 | `NAVIGATOR::f4` | 37.71 | All calls/fields/quad panels/overlays/coordinator present; v76 zeroing, locals and x87 temporary/stack layout still differ from reference. Unresolved source form. |
| 0x1000bce0 | `LineClearTarget` | 37.74 | Present: bounds-safe sample, target compare, Bresenham accumulators/clamp, return values. Source-form residue. |
| 0x1000bba0 | `LineClear` | 75.61 | Present and functionally verified: Bresenham setup, center sampling, nonzero obstacle break, 2048 limit and returns. Source-order pass matched EBP/ECX/EDI roles and most body instructions; residue is VC6 frame/slot allocation (`0x14` vs `0x1c`), EBX roles and the redundant loop-entry test. |
| 0x1000b550 | `NextDir` | 39.66 | Member of `NAVIGATOR_MAP` (callers pass `this` in ECX); all direction branches, +x/+y/equal cases, turn wrap 7, g_dirs lookup and return. Branch/code layout differs from reference goto. |
| 0x1000bb10 | `Offscreen` | 42.62 | Present: width/height/halfs, row offset, target test, centered output and returns. Source-form residue. |
| 0x10006d80 | `NAVIGATOR::BuildMapData` | 43.01 | Header/level-size, texture/no-texture conversion branches, border masks, ReduceMip, mip averaging, writes/cleanup all present. Source-form/register residue. |
| 0x10007470 | `NAVIGATOR::f5` | 46.06 | Fixed wParam use in 522 branch and float zoom math; all key cases/releases/clamps present. Reference late-EBX prologue/epilogue layout differs. |
| 0x100078d0 | `NAVIGATOR::DrawMap` | 46.44 | All tool/quad/compass/map-grid/target marker blocks present; first-pass local/temporary layout still differs. Unresolved. |
| 0x100037e0 | `NAVIGATOR::ProcessMessage` | 48.87 | All message cases (14/19/21/23/256-258/514/516/2004/2009/2020/2026-2028/2031-2034/3019-3020), calls, payloads and returns present. Reference has a larger stack local area (two IDF objects and locals) and different source order; frame remains 8 bytes short and body layout differs. Unresolved. |
| 0x100048e0 | `NAVIGATOR::Realize` | 55.60 | All target scan/fort/zoom/nearest/boarding/status/UpdateTargets/waypoint blocks present; first-pass expression/order differences. Unresolved. |

## BuildQuadU residue (2026-12-22)

`BuildQuadU` (`0x10003140`) is **95.29%** (4 differing instructions). The body is
functionally identical to the reference (`ref/rea/ida/NAVIGATOR/asm/10003140.asm`,
`ref/rea/ida/NAVIGATOR/pseudocode/functions/10003140.c`): the memset/vertex
defaults, `width`, `du`, `clipFraction`, `x0`/`u0` expressions and all six vertex writes
are instruction-for-instruction the same. The only difference is the spill
slot selected for `x0`: the reference stores it in the incoming `clipX` slot
(`[esp+0x28]`, then reloads it from there three times), while our build stores
it in the incoming `left` slot (`[esp+4]`).

Compiler cause: `stack_frame_layout_pass` -> `pack_frame_locals` ->
`count_stack_object_references` / `order_stack_object` orders the size-4 stack
objects by reference count (descending, stable on ties) and
`pack_stack_slots` merges the `x0` local into the first compatible dead
parameter slot (`c2/frame/order_stack_object.c`, `c2/frame/pack_stack_slots.c`).
In our IR `left` (`2` references) is ordered ahead of `clipX` (`2`
references, first use after `left`); the reference chose `clipX`. Clean source
probes (ternary vs if/else, compound assignments, local/copy/reference/struct/
union/array aliases, duplicated conditions/numerators, inline width/du,
algebraic identities, an inline helper, C vs C++, const/register qualifiers and
compiler flags `/Oa /Ow- /Oy- /Os /Ot- /Op /G5 /G6 /Ob1 /Ox /O2`) either keep
the `[esp+4]` slot or diverge in the body. Reaching `[esp+0x28]` would require
a non-semantic extra `clipX` use or liveness extension, so this row is left as
the VC6 stack-slot ordering residue. `BuildQuadU2` has the same 4-instruction
residue.

Follow-up (2026-12-22): REA IDA/Ghidra agreement and the call site at
`0x10007c67` confirm `BuildQuadU2` functional identity and the reconstructed
parameter order; no reference `.rdata`/string mentions the function or its
parameter names, so the semantic names remain. The compiler pass chain
(`stack_frame_layout_pass` -> `pack_frame_locals` -> `count_stack_object_references`/
`order_stack_object` -> `pack_stack_slots`) shows `x0` is the only
frame-resident local at layout time; `left` and `clipX` each have two stack
references and stable tie order puts `left` first, so `pack_stack_slots` picks
its slot (`[esp+4]`). A probe that keeps `left` live past `x0` (non-folded
`verts[5].y = top + left`, 86 instructions) moves the spill to `[esp+0x28]`,
while an extra `clipX` use past `x0` leaves it at `[esp+4]` because that slot
then interferes too. RTM/SP3, C/C++, ternary/if-else, aliases/references,
local intermediates, declaration/assignment orders, inline helpers, inline
width/du/x0/u0 expressions, neutral/algebraic forms and flag sweeps either keep
the exact reference body with `[esp+4]` or diverge; neutral uses are folded
before frame layout and any real extra `left` use adds code. No clean semantic
source shape precedes `clipX` or extends `left` liveness without changing the
body; the row remains the VC6 post-regalloc stack-object ordering tie at
95.29%.

## Above-70 residues worth noting

- `$CRT_CPP_Initializer(1)`/`(2)`: **100% / 100%** after `/Ob2` and g_clockManager marker.
- `NAVIGATOR_IDF::`scalar deleting destructor``: **100%** after `/Ob2`.
- `NAVIGATOR::RotateCompassUV`, `UpdateCompassUV`, `BuildQuad`, `BuildQuadColor`: 100%; `BuildQuadU`/`BuildQuadU2`/`BuildQuadRot` ~95%.
- `BuildQuadRot` **95.35%**: all 86 instructions match except the four spill operands of `y0`. The reference stores/reloads `y0` through the incoming `verts` slot (`[esp+0x24]`, frame home `0x28`); ours uses the `top` slot (`[esp+0xc]`, frame home `0x10`). Frame layout (`stack_frame_layout_pass` -> `pack_frame_locals`/`pack_stack_slots`) runs before scheduling and orders parameter stack objects by `order_stack_object` reference/density order: `top` has two memory references versus one for `verts`, so the first compatible slot is `top` in our build. Clean source probes (statement/local/assignment/loop/condition order, aliases, inline helpers, cast/type/qualifier forms, C vs C++ front end, toolchain mixes, `/Oa`/`/Os`/`/Ox`/`/Ow-`/`/Oy-`/`/Ob*` flags) either keep the same instruction stream with the `top` slot or diverge in the body; the remaining row is the VC6 stack-slot ordering tie-break.
- `NAVIGATOR_WORLD::NAVIGATOR_WORLD` and `NAVIGATOR_WORLD::~NAVIGATOR_WORLD`
  **100%** after the composition change (fourth pass);
  `NAVIGATOR_IDF::Open` **100%** (fifth pass); `NAVIGATOR_IDF::FindKey` **100%**
  (sixth pass); `NAVIGATOR_UI::~NAVIGATOR_UI` **100%** (new row, seventh pass);
  `NAVIGATOR::~NAVIGATOR` **100%** (seventh pass);
  `NAVIGATOR_WORLD::RandomShip` **100%** (eighth pass);
  `NAVIGATOR_SHIP_DATA::GetItemCount` **100%** (ninth pass);
  `NAVIGATOR::UpdateModeText` **100%** (raw closed with the post-loop `musicSlot < 4` guard; fifteenth pass);
  `NAVIGATOR::ReduceMip` **90.91%** (pointer address fixed; isolated
  `h_mapui_reducemip.cpp` + `/d2Loop12`; see top note);
  `NAVIGATOR::InitMapTexture` **100%** (tenth pass);
  `NAVIGATOR_SHIP_DATA::GetSkill` **100%** (eleventh pass);
  `NAVIGATOR::IsFriendlyTarget` **100%** (twelfth pass);
  `NAV_CLOCK::NAV_CLOCK` **100%** (thirteenth pass);
  `NAVIGATOR::BuildMapMask` **100%** (fourteenth pass);
  `NAVIGATOR::CanTarget` **100%** (sixteenth pass);
  `NAVIGATOR::RemoveTarget` **100%** (seventeenth pass);
  `NAVIGATOR_MAP::InitMap` **100%** (eighteenth pass);
  `NAVIGATOR::AddTarget` **100%** (twentieth pass);
  `NAVIGATOR::SelectAmmo` **100%** (twenty-first pass);
  `NAVIGATOR::SendTargetEvent` **100%** (twenty-fourth pass);
  `NAVIGATOR::UpdateTargets` **78.14%** (twenty-fifth pass, register/frame residue);
  `NAVIGATOR::CheckTargets` **100%** (twenty-sixth pass);
  `NAVIGATOR::UpdateCompass` **78.34%** (twenty-seventh pass, stack-slot/register residue);
  `NAVIGATOR_MAP::BuildPath` **100%** (twenty-eighth pass);
  `NAVIGATOR::Init` **99.86%** (thirtieth pass; two instruction-order tails);
  `NAVIGATOR::LoadMap` **100%** (closed; function-scope arrays/dir + direct 2D grid indexing).

## ReduceMip investigation (source-form / loop-optimizer residue)

Best measured row for `NAVIGATOR::ReduceMip` (`0x10006C80`): **90.91%**,
achieved with the direct-index source form plus a temporary `/d2Loop12`
cflag. That flag is **not** a valid target setting: applying it module-wide
drops `NAVIGATOR_WORLD::LoadIslands` from 100% to 64.08%. Best source-only
result under normal target flags is **76.84%** (old `result`/`v1` form,
module 79.94%); the clean source form is 73.03% under normal flags.

Probe result with `/d2Loop4` on the 88-instruction reference body: 88
instructions and 75/88 exact normalized matches; the entire body matches
except the backedge-carried `j` temp is `eax` instead of the reference
`ecx` (changing the top pointer schedule and tail reload/store order).
Reference compiler decomp (`c2/globopt`) confirms the reference skips
induction-variable optimization for these nested loops (`g_opt_loop` gate
or an equivalent IV-exclusion path; the raw loops remain `i`/`j` stack
slots). Attempts that did not reach closure:

- Plain `void`/`int` return variants; `void` matches the reference prologue
  (`mov [esp+10],0`), while `int` return carries `i` in `eax` and changes
  the prologue/top, though it does put `j` in `ecx`.
- Declaration/scope reorderings, for/while/do loop forms, increment and
  condition rewrites, pointer-expression and byte-cast forms, const
  references/aliases, inline helpers, dead code, goto/while forms,
  block2d/explicit pointer variants: all canonicalize to the same 89-insn
  default shape or the same 75/88 `/d2Loop4` shape.
- Local struct/array aggregate wrappers for `i`/`j` naturally skip IV
  optimization under default flags (88 instructions), but force a
  different frame layout (`i`/`j` contiguous) and still select `eax` for
  `j` in the `void` form.
- Toolchain mixes (CL 8168 vs 8804, RTM vs SP3 C1/C1XX/C2) and flag
  sweeps (`/G3-6`, `/Oa`, `/Os`, `/Ox`, `/Oy-`, `/Ob0/1`, `/Zi`, etc.)
  produced identical code; no standard flag combination matches.
- Remaining work: find a plain-scalar source construct that skips IV
  optimization while keeping the reference frame layout, and causes the
  backedge `j` temp to use `ecx` (or a valid compiler configuration
  reproducing both without the global `/d2Loop` regression).

Update (2026-12-23): corrected the block pointer from the old
`pixels + 2 * (column + i)` (double stride) to `pixels + (i + j)` and ordered
the RGB accumulators `r, g, b`. With the method isolated in
`h_mapui_reducemip.cpp` and a per-file `/d2Loop12`, `ReduceMip` reaches
**90.91%** without the `UpdateCompass` regression (module **84.81% / 84.81%**).
Residue is still the backedge loop-temp register/schedule tie only.

Naming recheck in the touched methods (2026-12-21): `m_ui.m_showLabels`
became `m_ui.m_hideInterface` (it hides the HUD while control 21 is held), and
the compass right-hand value is the coordinator wind speed (`GetFloat(0)`,
as in SHIP/SAIL/CANCLOUDS), so `heading`/`m_headingText`/
`g_formatHeadingFloat` became `windSpeed`/`m_windSpeedText`/
`g_formatWindSpeedFloat`.

- The waypoint/message vectors, `m_waypointTarget`, NearbyPoint helpers and
  locals use the original common `CVECTOR` (`COMMON_H/cvector.h`); the
  `CheckTargets`/`FindNearbyPoint` decorated names now carry `UCVECTOR`.

## UpdateGame residue (2026-12-25)

`NAVIGATOR::UpdateGame` (`0x10008e20`) is at **79.50%** under RTM, with all
camera/mode, friendly-count, target/fort/boarding/sky-event and state-10
blocks present and functionally identical (`datacmp`: 0 issues; module
Implemented 97/97, Accuracy/Progress 86.60%, 6/6 vtables 100%). The reference
frame size (`sub esp, 0x480`) and push set (`ebx, esi, edi`) now match, as do
the list-array offsets (`0x90`/`0x290`) and entry/pos slots.

Source-form facts recovered from the reference:

- `angleParam` is reused as the current ship-angle storage (load from
  `m_currentShip->m_angle`), and `UpdateGame` reads `m_ui.m_currentShip->m_angle`
  at `+0x170` (`NAVIGATOR_SHIP_DATA::m_angle`); all formal arguments are dead.
- Mode blocks cache `camX` in a local, use `atan2(..., 1.0)`, branch with
  `pos.x > camX ? HALF_PI - angle : 3HALF_PI - angle`, and normalize an
  **`float normalized`** value (not `double`): that reproduces the reference
  `fcom dword [0]`, `fxch st(1)`, and `faddp` sequence.
- `evInit` is `0.1f` with an `if (mode == 2) evInit = 0.0f;` override; the
  target loop uses the direct target-record access with `baseX/baseY/baseZ`
  and `tgtPos.y = baseY`; the friendly count loop is the indexed-pointer form.
- `out` is scoped to the FindNearbyPoint call block (needed to let its local
  slot share with later locals and bring the frame to `0x480`).
- Remaining differences are compiler-shape residue: `ts` is held in `ebp`
  while the reference spills it to `[esp+0x48]` and keeps `baseY` in `ebp`;
  that changes stack-slot packing/sorting for the scalar locals (reference
  `listCount` `0x5c`, `tgtPos` `0x28`, `out`/baseX `0x3c`, etc.), plus
  scheduler differences (`atan2`/`fcomp` order, `fld1` vs qword `1.0`,
  `offsetAlongBase` temp/spill ordering, one `add edx,-3` vs `sub edx,3`,
  and register-role differences in the target tail). No missing logic or
  unreproduced branch remains.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **4** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- DATA_TAB padding trimmed: 1
- EH funclets: 2
- trailing padding trimmed: 1

Changed rows: `0x100037e0` NAVIGATOR::ProcessMessage(unsigned char *), `0x1000f780` _strcmp, `0x10011575` ___crtGetStringTypeA, `0x1001261e` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## `NAVIGATOR::Realize` 77.63% -> 93.80% (2026-12-26)

Rechecked `0x10005700` against `ref/rea/ida/NAVIGATOR/asm/10005700.asm` and
reconstructed the reference source forms for the HUD blocks:

1. `RECT_F rect` is aggregate-initialized from `m_ui.m_width`/`m_ui.m_height`
   for `SetFontClipRect` (removed the temporary `width`/`height` locals), which
   matches the reference prologue fild/fstp schedule.
2. The single-line ternaries for `barX` and `yoff` are assignment + `if`
   overrides (`barX = 138.0f; if (!(flags & 1)) barX = 5.0f;`), matching the
   reference default-store/branch shape in both gauge blocks.
3. The gauge status/info quad fields are written in reference order: left,
   right, bottom/top, then `quadUV` fields; `barTop` is computed after
   `quadRect.bottom` and `quadRect.top = barTop` follows it. The button
   `quadUV` initializer stores in the reference order (vTop, uLeft, vBottom,
   uRight).
4. The label loop uses float intermediates (`float drawX`, `float drawY`) so
   the call-site `__ftol` sequence and right-to-left push order match the
   reference (`drawY` ftol, push; `drawX` ftol, push), and the measure cast is
   `(int)(float)MeasureCurrentText`.
5. The speed/wind width and coordinate conversions use the reference
   float round-trip (`(int)(float)MeasureCurrentText(...)`,
   `(int)(float)(m_compassCenterY + 49)`) instead of the previous double
   wrappers, and the compass texture is passed directly at both call sites
   (no cached `compassTex` local), matching the reference reload sequence.

Remaining residue is compiler tie-break only: the frame is now `0x190` and
arrays/struct fields match, but the scalar stack-slot packing keeps the
`panelLeft`/`barX` pair at `-0x164` and `speedWidth`/`current` at `-0x168`
instead of the reference `-0x168`/`-0x164`/`-0x160`/`-0x15C` grouping; the
compass speed block also schedules centerY before centerX (reference x87
order evaluates the x term first), and a few prologue/first-block stores have
one-instruction scheduling differences. No missing logic or handler remains.

Module measured **94.95% / 94.95%**, Implemented **100.00% (97/97)**,
`.text` parity `0x12590`, `datacmp` 362 variables / 0 issues, `verexp` empty,
6/6 vtables 100%.

## `NAVIGATOR::ProcessMessage` 74.43% -> 95.11% (2026-12-27)

Reconstructed the payload-relative message handlers around the reference
`NAV_MSG_*` layouts, a single `switch (type)`, early `return 0` exits matching
the reference shared epilogue, and the function-scope `NAVIGATOR_IDF idf`
lifetime (frame `0x445bc`, `idf` at `[esp+0x4c]`, `islandIdf` at
`[esp+0x2230c]`). Structural source forms recovered from the reference:

- Case 19 `.tf` uses a string literal (`g_suffixTf` removed) so VC6 emits the
  fixed immediate copy instead of a variable-array load.
- Case 2004 copies `NAV_MSG_COMBAT::m_args` into `NAV_COMBAT_ARGS` and calls
  `UpdateGame(NAV_COMBAT_ARGS)` by value (new reference ABI symbol
  `?UpdateGame@NAVIGATOR@@QAEHUNAV_COMBAT_ARGS@@@Z`); `m_waypointTarget` is
  POD `GAME_VECTOR`; camera fields are copied through `GAME_VECTOR`.
- Case 2034 copies the float payload through `memcpy` to reproduce the
  reference `mov/fld` sequence.
- Case 2026 uses `goto target_found` for the target search so the found edge
  jumps directly to the store and the loop end falls through to `or ecx,-1`.
- Case 3019's `count`, `listSize` and `ships[64]` are one contiguous struct
  (`NAV_COMBAT_SHIPS g_combatShips`), which reproduces the reference reload of
  `count` after the array store and the `edx`/`lea eax` tail schedule.

Remaining difference is compiler tie-break only (no missing instruction,
handler or body):

- Case 2020: reference loads `msg->m_id` before the index multiply and keeps
  `eax` stepping (`add eax,8`, then `mov edx,eax; add eax,0x10`); ours computes
  the index first and uses `lea edx,[eax+8]` plus `add eax,0x18` (2 bytes
  shorter, which shifts all intra-function jump offsets in the report).
- Stack slot allocation: reference puts `screen` at `[esp+0x2c]`, `locate` at
  `[esp+0x34]`, and lets the case-2004 early-hour qword conversion temp share
  `screen`'s slot; ours puts `locate` at `0x2c`, `screen` at `0x38` and the
  temp in the `0x10` scalar/combat slot. `order_stack_object`/slot joining
  probes (+GetScreenSize refs) move `screen`/`locate` but not the temp's slot.
- Case 21 and nearby cases differ only in register choice (`eax` vs `ecx` for
  `m_id`) and scheduling/jump-offset bytes.

Module measured **95.17% / 95.17%**, Implemented **100.00% (97/97)**,
`ProcessMessage` **95.11%**, `UpdateGame` **82.27%**, `.text` parity
`0x12520`, `datacmp` 359 variables / 0 issues, `verexp` empty, 6/6 vtables
100%.

## Shared 0x5C date block canonicalization (2026-12-28; 0x5C/0x78 wording superseded by Batch G review)

`NAV_CLOCK` was removed. Its constructor body is now
`GAME_DATE::GAME_DATE()` in `i_clock.cpp` (module-local definition, matching the
other modules that embed `GAME_DATE`), and the 0x10014130 vtable is the canonical
`GAME_DATE` vtable. `GAME_DATE` is now 0x78 bytes and owns
`PLAYER_TIME_TAIL m_timeTail` at +0x5C (`COMMON_H/game_date.h`); it is embedded
at `PLAYER::m_date` (+0xB0), with the tail at +0x10C. `MAP_PLAYER_TIME` is
removed; `TimeSet`/`TimeUpdate` are thiscall methods on `GAME_DATE`
(`?TimeSet@GAME_DATE@@QAEHM@Z` / `?TimeUpdate@GAME_DATE@@QAEXH@Z`), and the
canonical field names are `m_divisors[6]`, `m_resets[6]`,
`m_milliseconds`, `m_minute`..`m_year`, `m_rate`, `m_watchUnit`, `m_rolloverFlag`,
`m_waitForSavedDate`, `m_timeTail.m_savedDateReached`/`m_savedParts[6]`.

## Shared 0xA60 player/ship canonicalization (2026-12-28)

`NAVIGATOR_SHIP_DATA` was replaced by the canonical `COMMON_H` `PLAYER` class; its
two methods remain in `i_clock.cpp` as `PLAYER::GetItemCount(const char *)` and
`PLAYER::GetSkill(int)`. The static global `g_clockManager` (0x10016F38) is also
the canonical `PLAYER` object: its 0x10009AF0 constructor body is
`PLAYER::PLAYER()` (byte-identical to the other modules' `PLAYER` constructors
and to the reference 0x10009AF0 body: `m_profile` 0xCE dwords, `m_ship` 0xBC,
`m_shipSkills` 9, `m_rig` 0x14, `m_block` 0x80, name pointers, children,
pointers, parent/levelUpPending, slot block, `m_nextRank = 3000`,
`m_profile.m_rankNum = 1`, `m_slotBlock.m_slot = -1`), and the 0x10009BB0
deleting destructor is the `PLAYER` inline destructor (restoring the
`GAME_DATE` vtable at +0xB0 and Entity vtable at +0). The vtable at 0x10014320 is
`PLAYER` and the constructor/destructor symbols are
`??0PLAYER@@QAE@XZ` / `??_EPLAYER@@UAEPAXI@Z` (annotation symbols updated);
the layout is exactly the 0xA60 `PLAYER` record, so no exception remains.
NAV metrics unchanged: 103 report rows (97/97 implemented,
Accuracy/Progress 96.35%, `.text` parity `0x12520` bytes on both sides,
`datacmp` 359 variables / 0 issues, 6/6 vtables 100%).

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: NAVIGATOR: acc 96.35->96.32 (d=-0.03) rows=103->103 fc=97->97 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x100037e0 match NAVIGATOR::ProcessMessage(unsigned char *):0.9511->NAVIGATOR::ProcessMessage(unsigned char *):0.9238
`j_process.cpp` payload `reinterpret_cast<NAV_MSG_* *>` replaced with `MessagePayloadView<T>(payloadCursor)`; `h_mapui.cpp` NaN check uses `reinterpret_cast<const dword &>(*value)`.

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **96.35%**, Progress **96.35%**, Implemented **97/97**; rows vs `baseline-batchG`: no score regression.
- `NAVIGATOR::ProcessMessage` restored by keeping the reference `pData += sizeof(MESSAGE_HEAD)` progression and using the typed `MessagePayloadView<T>(const void *)` overload; row matches baseline (0.951103).

## Post-fix2 review cleanup (2026-12-30)

- `NAVIGATOR::ProcessMessage` keeps the reference-shaped `pData += sizeof(MESSAGE_HEAD)` progression and typed `MessagePayloadView<T>(pData)` view (reviewer-accepted API-boundary form); `NAVIGATOR::ProcessMessage` stays at baseline 0.951103.

- Name-hash/init-style typed cursor experiments (`payloadCursor`, `cursor`, `payload`, `viewCursor`, `messagePayload`, `payloadView`, SetPosition/ctor/aggregate) all remain at 0.923810 because VC6 folds the constant payload pointer into each case instead of the reference `add eax,0x10`; the reviewer-accepted `pData += sizeof(MESSAGE_HEAD)` + `MessagePayloadView<T>(pData)` boundary form is retained at 0.951103.

## Array-offset cleanup H1/H2 (2026-12-30)

- A18 `NAVIGATOR::Init` (`e_entity.cpp`): applied typed pointer-to-array
  `char (*name)[256] = names;` with `m_idf.FindField(record, *name)` and `++name`,
  keeping `chargeRight`/`CONTAINING_RECORD` unchanged; function bytes/relocs and 1.0
  match baseline. Batch P3 removed the `chargeRight += sizeof(RECT_F)/sizeof(float)`
  pointer walk: the loop now indexes the loop-invariant base with
  `CONTAINING_RECORD(chargeRight + i * (sizeof(RECT_F) / sizeof(*chargeRight)), RECT_F, right)`
  and function bytes/relocs and 1.0 still match baseline. Using
  `&m_map.m_chargeIndicator[i].right` directly (no base local) reorders the two hoisted
  LEAs (`lea edi` before `lea esi` vs reference `lea esi` before `lea edi`) and gives
  1.0 -> 0.999302; a full `RECT_F *` cursor (`++rect`) gives 1.0 -> 0.987104; both were
  reverted. `CONTAINING_RECORD` remains because the reference cursor is anchored at
  `RECT_F::right` (a `RECT_F *` base at `left` changes the `sscanf` stack addresses and
  drops further). Build: NAVIGATOR analysis rebuilt with SD1_TC=rtm; reccmp --nolib all
  rows unchanged vs baseline-batchH6.
- A28 (`NAVIGATOR.h`): `NAV_COMBAT_SHIPS::m_ships[64]` typed `PLAYER *[64]`;
  `j_process.cpp` assignment already passes `PLAYER *`.
- Build: NAVIGATOR analysis rebuilt with SD1_TC=rtm; reccmp --nolib all rows unchanged
  vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `NAVIGATOR.h`, `a_base.cpp`, `b_idf.cpp`, `e_entity.cpp`, `g_helpers.cpp`, `h_mapui.cpp`, `h_mapui_reducemip.cpp`, `i_clock.cpp`, `j_process.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-08: `InitMapTexture` (`0x10007755`, `0x10007853`) and map writer (`0x10006d80`, `0x10007274`) use 20-byte `MAP_FILE_HEADER`; moved struct to file scope and replaced `0x14` with `sizeof(MAP_FILE_HEADER)` (same layout/size; verified against `m_mapFileData..m_worldToMapScale` contiguous field block).

## Batch I review fixes (2026-12-31)

- `NAVIGATOR/h_mapui_reducemip.cpp`: line endings normalized to CRLF to match the rest of the C++ sources; code/content unchanged.

## Batch H6 boundary helpers (O4)

- `h_mapui_reducemip.cpp`: `ReduceMip` reads block pixels with explicit `pixels[(i + column) + col + row * NAVIGATOR_MAP_GRID_SIZE]` indexing instead of a local `pixelPtr` cursor; `NAVIGATOR::ReduceMip` remains 1.0.
- Residue: `h_mapui.cpp` `BuildMapData` mip-chain `top` pointer cursor is kept; replacing `top[0]`/`top[1]` + `top += 2` with `srcTop[col*2]` regressed 0.950783 -> 0.793757. All NAVIGATOR rows unchanged vs `baseline-batchH6`.

## P5 named constants

- Touched files: `NAVIGATOR.h`, `d_map.cpp`, `e_entity.cpp`, `g_helpers.cpp`, `h_mapui.cpp`, `i_clock.cpp`, `j_process.cpp`.
- `NAVIGATOR_POINT_CAPACITY = 0x800` names `m_temp`/`m_path`; `h_mapui.cpp` names the 0x800 event buffer and keeps the `sizeof(MESSAGE)` subtraction. J1/J2 loops use `sizeof` for command rows, panel/charge bars, damage levels, children and ship slots.

## Style-rule audit (NAVIGATOR)

- Tree state: branch `main`, HEAD `dc419339`; only NAVIGATOR sources,
  `notes/navigator.md` and `docs/style-rules-audit.md` changed for this batch.
- Scanner: `python tools\recon\style_rules_scan.py --module NAVIGATOR --include-exempt --json %TEMP%\opencode\style-audit-nav-trial.json` (full before/after snapshots in `%TEMP%\opencode\style-audit-before-navigator.json` and `%TEMP%\opencode\style-audit-after-navigator.json`).
- Summary: before candidate=56, likely_exempt=141, approved_exception=0 (rules 3=12, 5=4, 6=23, 7=7, 8=10); after candidate=9, likely_exempt=140, approved_exception=0 (rules 5=2, 6=4, 8=3). Total candidate overall 887 -> 840.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 0 | 0 | none | - |
| 2 dummy/volatile | 0 | 0 | none | - |
| 3 cast chains | 12 | 12 | fixed: 6 in `e_entity.cpp` (`1096,1099,1222,1224,1226,1228`) and 6 in `h_mapui.cpp` (`1113,1114,1156,1158,1179,1181`) replaced by intermediate typed locals or existing `TruncToDword`/`TruncToFloat`/`TruncToDouble` helpers | 0 row diffs vs baseline; `d_types.h` helpers; trial `FloatToInt` regressed Realize 0.938034 -> 0.880470, intermediate locals restore baseline |
| 4 asm/intrinsics | 0 | 0 | none | - |
| 5 goto/label | 4 | 4 | fixed 2: `j_process.cpp:299,302` target-search goto/label -> `matched` flag/`break` (`:296-308`); exception 2: `d_map.cpp:689,708` `goto second_pass`/`second_pass:` in `FindPath3` | `ref/rea/ida/NAVIGATOR/asm/100037E0.asm` `0x1000441f-0x10004431` matches `matched` form (plain break trial 0.951103 -> 0.941634); `1000C3B0.asm` `0x1000C478`, `0x1000C60E-0x1000C61A`, `0x1000C51C` shared second-pass head; structured rewrite trial 0.695205 -> 0.617241 |
| 6 names | 23 | 23 | fixed 19: `e_entity.cpp` `damageBottom0/1/2`, `chargeU/chargeV`, `panelBottom/panelTop`; `g_helpers.cpp` `floatValue/intValue`, `clippedX/clippedU` (2 functions), `clippedY`; `h_mapui.cpp` `width`, `currentMapX`, `shipMapY`; `h_mapui_reducemip.cpp` `red/green/blue`; exception 4: `NAVIGATOR.h:178-181` `NAV_UV_RECT::u0/v0/u1/v1` | declaration order/layout/codegen unchanged; 0 row diffs; UV exception rows below |
| 7 byte-walking | 7 | 7 | fixed: `e_entity.cpp:1191,1203` compass triangle stride `NAVIGATOR_TRIANGLE_VERTEX_COUNT`; `h_mapui.cpp:350-388` mip decimation steps `NAVIGATOR_MIP_DECIMATE_FACTOR`; `e_entity.cpp:338` RECT_F component stride `NAVIGATOR_RECT_COMPONENT_COUNT` inside unchanged `CONTAINING_RECORD` anchor | 0 row diffs; `notes/navigator.md` Batch H6 `BuildMapData` pointer-cursor residue kept (`top` remains the cursor, only literals named) |
| 8 magic/capacity | 10 | 10 | fixed 7: `NAVIGATOR.h` `NAVIGATOR_ISLAND_TOWN_ENTRY_REST_BYTES 720`, `NAVIGATOR_TARGET_NAME_CAPACITY 64`, `NAVIGATOR_MAP_SCRATCH_BYTES 16384`, plus `NAVIGATOR_RECT_COMPONENT_COUNT 4`, `NAVIGATOR_TRIANGLE_VERTEX_COUNT 3`, `NAVIGATOR_MIP_DECIMATE_FACTOR 2`; exception 3: `NAVIGATOR.h:141` `m_entries[1]`, `:332` `m_name[1]`, `:380` `m_payload[1]` | layout/size unchanged; flexible-tail references below |

- New NAVIGATOR constants (all decimal UPPER_SNAKE in `NAVIGATOR.h`): `NAVIGATOR_TARGET_NAME_CAPACITY 64` (`:85`, `NAV_TARGET_RECORD::name[64]`), `NAVIGATOR_ISLAND_TOWN_ENTRY_REST_BYTES 720` (`:94`, `NAV_ISLAND_TOWN_ENTRY::m_rest[720]`, record 0x314 bytes), `NAVIGATOR_MAP_SCRATCH_BYTES 16384` (`:98`, `m_mapScratch[16384]`), `NAVIGATOR_RECT_COMPONENT_COUNT 4` (`:99`, RECT_F float stride at `e_entity.cpp:338`), `NAVIGATOR_TRIANGLE_VERTEX_COUNT 3` (`:100`, compass triangle stride at `e_entity.cpp:1191,1203`), `NAVIGATOR_MIP_DECIMATE_FACTOR 2` (`:101`, mip-chain decimation/stride arithmetic at `h_mapui.cpp:350-388`).
- Rule 3 fixes:
  - `e_entity.cpp:1096-1097` `float measuredWidth = (float)m_api->MeasureCurrentText(buffer); textWidth = (int)measuredWidth;`; `:1100` `DrawCurrentPageText(TruncToDword(drawX), TruncToDword(drawY), buffer)`.
  - `e_entity.cpp:1223-1233` `speedWidthValue`/`speedYValue`/`windWidthValue`/`windYValue` typed float intermediates then single int casts.
  - `h_mapui.cpp:1113-1114` `pos.x`/`pos.z` snap `TruncToFloat(...) * g_gridStep`; `:1156,1158,1179,1181` angle wrap `TruncToDouble(...)` matching existing `NavNormalizeAngle`/`UpdateCompass` usage.
  - `FloatToInt((float)MeasureCurrentText(...))` trial produced a different VC6 schedule and dropped `NAVIGATOR::Realize` 0.938034 -> 0.880470; intermediate typed locals keep the reference `fild; __ftol; mov` sequence and all rows identical.
- Rule 5 fix: `j_process.cpp:296-308` `bool matched = false;` loop with `break` and `if (!matched) found = -1;`; reference `100037E0.asm` `0x1000441f-0x10004431` has the single loop-exit branch and `or ecx,-1` fall-through, while a plain `found == targetCount` break trial added a post-loop compare (ProcessMessage 0.951103 -> 0.941634).
- Rule 6 fixes: `damageBottom0/1/2` (`e_entity.cpp:286,296,306`), `chargeU/chargeV` (`:372,377`), `panelBottom/panelTop` (`:1076,1077`); union `floatValue/intValue` (`g_helpers.cpp:84-85`), `clippedX/clippedU` (`g_helpers.cpp:177-178,218-219`), `clippedY` (`:259`); `width`/`currentMapX`/`shipMapY` (`h_mapui.cpp:343,605,609`); `red/green/blue` (`h_mapui_reducemip.cpp:21-23`).
- Rule 7/8 fixes: mip arithmetic uses `width * NAVIGATOR_MIP_DECIMATE_FACTOR * NAVIGATOR_MIP_DECIMATE_FACTOR` for the two-source-row (`4*w`) advance and adds `* height` for `srcOff`; all compiled immediates and rows are identical to baseline.
- Retained exceptions (with justification and AGENTS/notes/ref link):
  - Rule 8: `NAVIGATOR.h:141` `NAV_ISLAND_TOWN_LIST::m_entries[1]` is a trailing flexible member after `int m_count`; `ref/rea/ida/NAVIGATOR/asm/100037E0.asm` `0x10004506-0x1000453f` reads `[edi]`, starts entries at `lea ebx,[edi+4]`, advances `add ebx,314h`, and indexes `[esi+esi*2]`/`shl 4`/`add esi`/`lea edx,[esi+ecx*4]`. Entry size 64 + 4 + 720 = 788 = 0x314; same class as §8.1/§8.5/§8.9 flexible tails.
  - Rule 6: `NAVIGATOR.h:178-181` `NAV_UV_RECT::u0`, `v0`, `u1`, `v1` are conventional UV corner fields in the 16-byte union with the `m_u0/m_v0/m_u1/m_v1` views (`NAV_PANEL_BAR`/`NAV_CHARGE_BAR`), block-copied at `e_entity.cpp:363` and never read individually; same class as §8.1 UV fields and §8.3 `texU0/texV0/texU1/texV1`.
  - Rule 8: `NAVIGATOR.h:332` `NAV_MSG_AMMO::m_name[1]` is a trailing message string payload; `100037E0.asm` case 2028 `0x1000466a-0x10004670` does `add eax,4; push eax; call sub_100072D0` (`SelectAmmo`) on the payload; same as §8.1 message flexible tails.
  - Rule 8: `NAVIGATOR.h:380` `NAV_EVENT_PACKET::m_payload[1]` is the trailing variable-length event payload; `ref/rea/ida/NAVIGATOR/asm/10008780.asm` `0x100087b6-0x100087e5` copies `header.id` bytes from the packet (`rep movsd`/`rep movsb`) into the local event buffer; same as §8.1 flexible tails.
  - Rule 5: `d_map.cpp:689` `goto second_pass;` and `:708` `second_pass:` in `NAVIGATOR_MAP::FindPath3`; reference `ref/rea/ida/NAVIGATOR/asm/1000C3B0.asm` shares the second-pass head (`0x1000C478` `jge loc_1000C60E`; `0x1000C60E-0x1000C61A` sets `firstFound=0` and jumps to `0x1000C51C`, also reached after the normal copy at `0x1000C4AE-0x1000C4F9`). Structured rewrite trial dropped 0.695205 -> 0.617241.
- Open style-audit item (B09-m2): `h_mapui.cpp:501,505` (`goto links_done;` / `links_done:` in `RemoveTarget`) and `h_mapui.cpp:1025,1039,1046,1063,1070,1077` (`goto found;` / `found:` in `FindNearbyPoint`) remain forward exits that are not cleanup/error-exit and are not yet listed in `docs/style-rules-audit.md` §8.10; the scanner classifies them as `likely_exempt` (rule 5).
- Original-engine bug references (`docs/original-engine-bugs.md`): existing NAVIGATOR entries preserved; no new original-engine bug identified by this style-only batch.
- GOG patches (`docs/gog-binary-patches.md`): unchanged.
- Cross-module checks: `NAVIGATOR.h` is included directly only by `PLANE/PLANE.h:17` (itself included only by `PLANE/a_base.cpp`, `b_data_early.cpp`, `c_plane.cpp`), verified across `sd1_source/`; no COMMON_H or other module changes. Both NAVIGATOR and PLANE were rebuilt and measured; PLANE has 0 row/matching/recomp diffs vs baseline.
- Mandatory checks after edits:
  - build.ps1: NAVIGATOR accepted+analysis RTM built with `pwsh 7` (`SD1_TC=rtm`); PLANE rebuilt normally with `pwsh 7`.
  - build_debug_vc6.py: `--target NAVIGATOR --skip-build` parity `.text 0x12520` bytes on both sides; `--target PLANE --skip-build` parity `.text 0x8294` bytes on both sides.
  - reccmp --nolib: NAVIGATOR 97/97 implemented, Accuracy/Progress 96.346148% (reported 96.35%), 103 rows; PLANE 43/43, 100.00%, 47 rows; all rows equal baseline (0 row/matching/recomp diffs); overall 4632/4632, 99.361729%.
  - update_html.py --include-exact NAVIGATOR PLANE: regenerated both reports and `index.html`; all 210 canonical target JSON reports match `baseline-style-audit` semantically (0 row/matching/diff differences ignoring timestamp/source; PLANE raw equal ignoring timestamp; only NAVIGATOR source snippets updated by this batch).
  - datacmp: NAVIGATOR 22 variables / 0 issues; PLANE 2 variables / 0 issues. verexp: empty for both.
  - annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL: C/C++ CRLF, docs/notes LF.
  - scanner after: `%TEMP%\opencode\style-audit-after-navigator.json` NAVIGATOR candidate=9 (all documented above), likely_exempt=140, approved_exception=0; total candidate=840.
- Open questions/residues: only the documented exceptions remain (three flexible-tail layout/message/event members, four conventional UV-rect coordinate fields, and the shared `FindPath3` second-pass goto/label); no open questions.

## Original bug fixes (2027-01-02)

- #11: `DrawMap` normal exit already returns deterministic 0 in current source; added regression test.
- #42: Guarded left-neighbor access in `NAVIGATOR_MAP::AtTarget` so the first cell no longer reads `m_grid[-1]`.
- #164: Checked `IDF::Open`, `FindRecord`, and `FindField` results before parsing `firerange_modificator`; missing field uses default 1.0.
- #244: `GAME_VECTOR_COMPONENT_COUNT` (3) and `GAME_ENTITY_VALUE_COUNT` (6) constants added; all `GAME_ENTITY::SetValue` implementations reject out-of-range indices returning 0; `ENGINE_API_OBJECT::SetValue` bounds camera params.
- #334: `UpdateTargets` now resolves the current-target index deterministically in both filter modes and guards the pre-loop clear when no current target exists.
- #335: Coalition child search compares `m_children[k]` instead of `m_children[i]`.
- #336: `Realize` only calls `RotateCompassUV` when `m_currentIndex` is a valid target index.
- #337: `MSG_NAVIGATOR_GET_COMBAT_SHIPS` stops adding when `g_combatShips.m_count` reaches `NAVIGATOR_SHIP_CAPACITY`.
- #338: `UpdateGame` bounds `listA`/`listB` writes with a named capacity constant (128).
- #339: `UpdateGame` skips missing `GetEntity` results before dereferencing `m_serviceId`.
- #340: Both `UpdateGame` and `MSG_NAVIGATOR_UPDATE_COMBAT` guard missing `m_coordinator` before reading/writing it.
- #341: `SendTargetEvent` returns defined 0 on the early/no-plane path.
- #342: `UpdateGame` has a defined `return 1` epilogue; removed the 4716 suppression pragmas.
- #343: `InitMapTexture` initializes/resets `m_mapTextureId`, validates the `.dlt` header (positive size/width/height/levels and finite positive scale), reads texture dimensions and `mipCount` from `GetTextureInfo`, validates `header.size` against the overflow-safe full mip-chain capacity (256x256/6 = 174720-byte stock maps pass; capacity+1 rejected), checks exact ReadFile counts, commits map fields on success and closes handle/releases texture slot on every failure path; covered by `navigator_init_map_texture_requires_valid_header` and `navigator_init_map_texture_validates_header_and_capacity`; `NAVIGATOR` (RTM) built clean.
- #344: NAVIGATOR `IDF` closes/frees on failure, normalizes invalid handles, bounds filename copy, rejects negative indices, updates `m_currentRecord` on cache hits, and frees partial index allocations.
- #346: Added `NAVIGATOR_POINT_CAPACITY` checks in `FindPath2`/`FindPath3` before appending to `m_path`, returning failure without overflow.
- #347: Guarded `AtTarget` next-cell access at the end of the grid so the final cell does not read past `m_grid`.
- #370: Officer loaders check the record/name before zeroing and bound loops to `WORLD_OFFICER_CAPACITY`, so the terminating lookup no longer zeroes an extra record or `m_officerCount`/following fields.
- `Realize` flushes texture alpha in hidden-HUD mode, destructor and constructor initialize and guard fields, controls/current ship checks, `WORLD_DATA` bounds/fractional fields/nation filename (#1/#62/#65/#313/#345/#431/#432).
