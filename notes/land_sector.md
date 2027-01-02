# land_sector (LAND_SECTOR)

Original-engine bugs recorded: #50, #354-#357, #446-#450 (behavior preserved).

## Result (refined pass)

- reccmp (`--nolib`): **Accuracy 98.535183%**, **Progress 98.535183%**,
  **Implemented 100.00% (41 / 41)**, vtables 3 / 3 **100%**
  (`Entity`, `IDF`, `LAND_SECTOR`).
- `datacmp --all --verbose`: **29 variables, 0 issues**.
- `verexp`: empty. `annotations_lint.py`: clean (exit 0).
- `ref_inventory.py --target land_sector --check-catalogue
  reccmp/annotations/land_sector.cpp`: pass (exit 0); all 40 module bodies
  marked. Inventory: 298 bodies (40 module, 211 library, 47 unknown; the
  unknown bodies include the shared EH funclets and the IDA mis-split
  `LoadLocation` range).
- Target flags: `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`.
  `toolchain_fingerprint --target land_sector --ours
  sd1_source/BUILD/land_sector/accepted/land_sector.dll`: reference module
  objects are SP3 `0x0b/8447` (5 objects) with CRT objects `0x0a/8168`, one
  linker `0xc/7291` item; our build is `LIB-DIFF` (7 module objects
  `0x0b/8447`, CRT/library closure only).
- Sections: accepted/analysis `.text` `0xc25a` vs reference `.text`
  `0xc2ba` (the clean Execute/ProcessMessage/Realize source still omits the
  reference-only dead locals, self-copy and dead rotation reassignments);
  accepted and analysis `.text` are identical. `.rdata` accepted `0x1524`
  (equal reference); analysis `.rdata` `0x1544` (+0x20 debug directory).
  `.data` virtual size `0x2838` vs reference `0x2938`; raw size is `0x2000`
  on both sides. The string definitions are direct literals, so the compiler
  literal pool is laid out in `.data` ahead of the declared non-string block
  and the declared data symbols are shifted relative to the reference
  (datacmp pairs by name). `.reloc` `0xd10` vs reference `0xdfa` (same impact
  of shifted data/literal references and our object split).
- Warnings kept deliberately: C4530 (try/catch with `/GX-`), C4244 (double
  constants), C4700 `idNode` in `ProcessMessage` and `lengthCheck` in
  `FindMarker` (both are the reference's own uninitialized-local behaviour).

## Source layout

- `sd1_source/land_sector/LAND_SECTOR.h`: object layouts, API/service/model
  interfaces, inline `LAND_SECTOR` constructor; `CVECTOR` for model/effect
  vector fields.
- `a_path.cpp`: `LOCALIZED_PATH` INI/path helper and `FindMarker`.
- `b_idf.cpp`: `IDF` constructor/destructor/index/record/field
  reader.
- `c_entity.cpp`: `CreateEntity`, destructor, `Init`, `Execute`, `Realize`,
  `f2`, `ProcessMessage`; `CalcDistance` and `SetVector` are the inlined
  helpers used by `Realize`'s zombie scan and model/effect vector assignment.
- `d_loaders.cpp`: `Check_dlg`, `Check_exit`, `setfantom`, `setzombie`,
  `LoadLocation`, `loadpoint`, `LoadLocatinFile`, `LoadLocSound`,
  `CheckModelType`, `LoadGoodsWeight`, `CalculateVirtualWeight`.
- `d_strings.cpp`: module `.data` string/global block in reference order;
  `e_ehnames.cpp`: EH type/name strings; `z_state.cpp`: BSS/static state.
- `reccmp/annotations/land_sector.cpp`: current catalogue has **41 FUNCTION,
  156 LIBRARY, 29 GLOBAL, 175 STRING, 3 VTABLE** markers. The earlier removed
  string globals (`aNull`, `g_s12`, `g_s13`, `g_s14`) plus the
  `d_strings.cpp`/`e_ehnames.cpp` literals are represented by 175 `STRING`
  markers at their reference addresses; `g_strZombi` and the 15 restored
  function-name strings remain `GLOBAL`, and `__alloca_probe` uses our PDB
  name `__chkstk`.

Refinements made during matching:

- `LAND_SECTOR` constructor store schedule matches reference order
  (`m_path`, `g_popup`, `memset(g_params)`, then `g_params` stores).
  `CreateEntity` now 100%.
- `Realize` uses the inlined `CalcDistance(self, z)` helper with four float
  locals, meaningful rotation variables `deltaX`/`deltaZ`/`rotX`/`rotZ` (the
  reference's dead reassignments to the old dx/dz slots are omitted), and the
  inlined `SetVector` helper (a local `CVECTOR` copied by value) for
  model/effect color and scale assignments (`LAND_MODEL` color/head and
  `m_scale` are overlays in `LAND_SECTOR.h`). Model `m_c7` is stored before
  `m_c6` (reference order).
- `ProcessMessage` uses the `LAND_PAYLOAD_CURSOR` union (`words`/`bytes`, the
  same typed payload-cursor idiom as `MAN`/`ZOMBI`) over the message buffer,
  `MESSAGE_HEAD` copy at message start, `sizeof(m_msgA)`/`sizeof(m_msgB)`
  copies via the cursor, restored `trackApi = 0` before the core-interface
  fetch, restored case-3005 `playerPtr = m_owner` with shared `break`, and
  direct `_strcmpi`/`strcpy`/`strcat`/`strcmp` literal call sites (`repe
  cmpsb` and inline literal copy forms). `case 2001` precedes `case 19` in
  the source, matching the reference's return-temporary allocation order. The
  role locals have distinct semantic names (`trackApi`, `recordReader`,
  `uiApi`, `musicString`, `modelItem`, `messageCursor`, `popupInterface`,
  `fieldEntity`, `keyText`). The reference-only leading-payload-word store
  (`firstVal`) and the two unreferenced outer-scope slots (one unaccessed,
  one self-copy)
  are intentionally omitted; no unused or dummy locals and no
  self-assignments remain. The uninitialized `idNode` C4700 warning is
  preserved.
- `Check_exit` matches reference 100% (raw and effective): parenthesizing the
  two box-sum comparisons `(minX + sizeX) > x` / `(minZ + sizeZ) > z` gives
  VC6 the reference x87 `fld size; fadd min` operand order. `Check_dlg` uses
  the same literal/condition layout; its residual is frame/slot placement plus
  return epilogue tail merging.
- `setfantom` uses the reference's natural `for` loop, early return on a bad
  outer condition, and `return` when the three-item counter reaches zero;
  it is 100% matched.
- `LoadLocation` 95.44% (current matching 0.954407): uses `memset` for the
  model `m_128[3]` vector and accesses the second model directly through
  `m_51a4` (no temporary pointer local); the render-service calls use the
  shared semantic `SERVICE::GetBounds(dword handle, float *outA, float *outB)`
  signature instead of bit-cast float arguments, matching the reference
  argument setup. The fire-entity id is now declared in the outer `try` block
  as the semantic local `fireId` (reference frame evidence: its slot is the
  first outer-scope local, hash bucket 3), which matches the reference slots
  for `fireId`, `locationModel` and `renderService`. Residual: reference frame
  `0x40` vs ours `0x34` from three unreferenced outer-scope locals plus the
  displaced offsets of the remaining locals (see the evidence section below);
  all code, branches, handlers, calls and data operations match exactly.
- `setzombie` shares one outer location loop, separate inner second-index loop,
  and reordered switch arms (5/6/7, 11/12, 2/3, 9/10 routed to the crowd arm
  with 3), with `entityClass`,
  `spawnFlag`, `locationIndex`, `secondIndex` naming; residual is reference
  stack-slot order/frame `0x94` vs `0x8c` (including reference unaccessed
  slots). All switch cases, events and field stores match. The player
  parameter and `m_owner` use the shared `COMMON_H` `PLAYER` type from the
  canonical reference signature strings (also `CalculateVirtualWeight`).
- `LoadLocatinFile` / `LoadLocSound` / `loadpoint` / `CheckModelType` /
  `CalculateVirtualWeight` are 100%; `LoadGoodsWeight` is 96.26% (current
  matching 0.962617; the `mov eax, 0x222dc` frame-size immediate and the
  described dead-slot offsets; see the frame evidence below).
- `Init` is 100%: the `catch (int e)` handler copies the exception value into
  the named local `err` before tracing it. VC6 allocates /Od frame slots per
  block in name-hash order (`hash(err) = 2` precedes `hash(e) = 5`), so the
  reference frame is `0x20` with `err` at `-0x18`, `e` at `-0x1c`, the new
  temporary at `-0x20`, the throw temporary at `-0x24`, and the vtable
  temporary at `-0x2c`; the copy propagates to the `e` home, matching the
  reference instruction-for-instruction.
- `LOCALIZED_PATH::LOCALIZED_PATH` is 100% (reference literal backslash
  `strcat(m_dir, "\\")` form).
- `ResolveIni` is 100%: the token extraction uses the sibling
  `ExtractIniToken` inline helper (source/out/delim guard, `strlen` length
  guard and delimiter scan advancing the source cursor), matching the
  reference `.text` frame `0xc04`, shared epilogue, register allocation and
  inline `strcat`/`strcpy` forms instruction-for-instruction. Signature is
  `void` and the catalogue symbol stays
  `?ResolveIni@LOCALIZED_PATH@@QAEXPAD@Z`.
- `Check_dlg` 88.89%: logic/conditions/FPU constants match; reference has one
  extra unaccessed slot (frame `0x28` vs `0x24`) and shares the return
  epilogue (`jmp wait`) while ours duplicates it. See the `Check_dlg`
  residue section below for the REA and compiler-pass evidence.
- Historical `f5` label: the current report's three-argument handler is
  `ProcessMessage(unsigned long, unsigned long, unsigned long)` at 86.00%
  (0.860000; formerly described as `f5`, same `0x222dc` vs `0x222cc` frame
  residue); no separate `f5` function row exists in the current report.
- `Execute` 92.38% (current matching 0.923795): source aligned to the reference slot/hash layout and
  control-flow shape. `SetVector` is used for both render-node
  position/colour assignments as well as state scale (five inline vector
  triplets, matching the reference temp copies), the scan loop is a `while`
  loop with the reference `SelectNextEntity`/`GetEntity` update block, and the
  outer-scope local names reproduce the reference frame offsets through
  `lightNode` (`xDelta` bucket 2 at `-0x18`, `zDelta` 4 at `-0x1c`,
  `scanModel` 6 at `-0x20`, `location`/`exitIndex` 8 at `-0x24/-0x28`,
  `scanId` 9 at `-0x2c`, `rotX` 12 at `-0x30`, `rotZ` 14 at `-0x34`,
  `destination`/`lightNode` 15 at `-0x48/-0x4c`). The distance check is the
  clean direct `sqrt` expression; an inlined `CalcDistance` helper adds four
  slots and eight store/load instructions but moves the five SetVector temp
  triples down by `0x10`, dropping the measured row to 88.25%.
  `SetVector(CVECTOR&)` assigns `z,y,x` so the all-ones state scale stores
  match the reference order. `SetNodeVector(CVECTOR&)` keeps `x,y,z` and
  matches all four render-node copies.
- `ProcessMessage(dword,dword,dword)` 86.00% (report matching 0.860000): adds the
  reference `IDF recordReader;` declaration before `return 1;`, so
  the ctor (`0x10001400`), return-temp store and dtor (`0x100014d0`) match the
  reference instruction-for-instruction; residual is the frame size
  `0x222dc` vs `0x222cc` (four reference-only unaccessed outer slots) and the
  resulting offsets.
- `ProcessMessage(LPBYTE)` 89.97% (current matching 0.899746): the typed payload cursor
  restores the reference's cursor-store sequence, and `trackApi = 0` /
  case-3005 `playerPtr = m_owner` restore the dead reference statements;
  hash-aligned local names (`keyText`, `fieldEntity`) place `idNode` through
  `shipRec` on the exact reference slots (`-0x223f4` .. `-0x2241c`), including
  the 16-byte `msgHeader` base at `-0x22408`. Frame remains `0x22434` vs
  reference `0x22440` because three reference-only outer-scope locals cannot
  be reproduced without unreferenced/self-assigned variables: the unaccessed
  slot at `-0x223ec`, the self-copy slot at `-0x223f0`, and the slot at
  `-0x223f8` written from the leading payload word before the two
  `m_msgA`/`m_msgB` copies (the old `firstVal`). All arms/handlers/arguments,
  the `rep movsd` copies, the cursor updates and the `idNode`
  uninitialized-use warning match.

## Residues (all codegen / unaccessed reference slots; no missing statements)

Exact per-function reccmp percentages from the final analysis build:

- 100.00: all functions except those listed below (including `FindMarker`,
  all `IDF` methods, all `LOCALIZED_PATH` helpers,
  `CreateEntity`, destructor, `f2`, `Realize`, `setfantom`, `loadpoint`,
  `LoadLocatinFile`, `LoadLocSound`, `CheckModelType`,
  `CalculateVirtualWeight`, `_srand`, vtables).
- 96.26 `LoadGoodsWeight`; 95.44 `LoadLocation`; 92.38 `Execute`; 91.00
  `setzombie`; 89.97 `ProcessMessage(LPBYTE)`; 88.89 `Check_dlg`; 86.00
  `ProcessMessage(dword,dword,dword)` (current reccmp report).
- `Check_exit` is 100% raw and effective.

The remaining stack-slot differences are reference-only unaccessed frame
slots (seen in `ProcessMessage`, `Check_dlg`, `LoadLocation`,
`LoadGoodsWeight` and `setzombie`) plus compiler tie-breaks (x87 operand
order, register save order, return-block tail merging). No reference statement,
branch, handler, event or data initializer is knowingly missing.

### `ResolveIni` (0x10001210) closure evidence

REA IDA/Ghidra (`ref/rea/*/land_sector/asm/10001210.asm` and
`pseudocode/functions/10001210.c`) confirm the complete 384-byte reference
body: destination clear, initial `FindMarker(source, "#")`, loop with
`strncat`, `#key#` token extraction, `GetPrivateProfileStringA` lookup into
`returned`, inline `strcat`, next-marker `FindMarker`, final inline `strcat`
for the tail and inline `strcpy(source, destination)`. The source keeps the
shared `ExtractIniToken` helper shape used by the exact sibling
`ISLAND_PATH`/`FORT_CANNON_PATH` implementations and matches the reference
body 100.00%, including the `0xc04` frame, spilled `this`, shared epilogue
and register allocation.

Naming recheck: the reference DLL has no `ResolveIni` signature string; the
method name is the v1 path-helper name used across the sibling modules and
the parameter `source` stays. Return type is `void` as in
`TARGET_PATH`/`ABORDAGE_LOADER_PATH`/`SQC_PATH::ResolveIni` (the reference
tail leaves EAX from inline `strcpy` but stores no return value; both call
sites in `GetKey` ignore EAX). No reference string names the locals, so the
semantic names follow the sibling `cursor`/`marker`/`destination`/`keyName`/
`returned` convention.

### `Check_dlg` (0x100033f0) residue evidence

REA IDA (`ref/rea/ida/land_sector/asm/100033F0.asm` and
`pseudocode/functions/100033F0.c`) confirms the complete reference body:
type 5/6/7 and bounds checks, `m_targetX/Y/Z` stores, `xDelta`/`zDelta` and
rotation math, the `rotZ`/`fabs(rotX)` return condition, the `entityId` return,
the trailing `-1` return, and both catch funclets (`throw 0` / `throw`). No
statement, branch, handler, constant or field access is missing. Naming
recheck: the reference EH string is
`int LAND_SECTOR::Check_dlg(float x,float z,float ay)`; the function and
parameters `x`, `z`, `ay` match it, no reference string names its locals, and
the semantic local names stay.

Frame map (reference vs ours). Reference frame is `0x28`: `xDelta -0x14`,
`zDelta -0x18`, an **unaccessed** 4-byte slot at `-0x1c`, `loopIndex -0x20`,
`rotX -0x24`, `rotZ -0x28`, catch `e -0x2c`, `throw 0` temp `-0x30`. Ours is
`0x24`: the same locals occupy contiguous slots `-0x14` (`xDelta`),
`-0x18` (`zDelta`), `-0x1c` (`loopIndex`), `-0x20` (`rotX`), `-0x24`
(`rotZ`), then `e -0x28` and throw temp `-0x2c`. A capstone scan of the whole
reference body and funclets finds no read or write of `[ebp-0x1c]`. With the
module flags, C1XX `/Od` frame ordering follows the name hash buckets:
`xDelta` 2, `zDelta` 4, `loopIndex` 8, `rotX` 12, `rotZ` 14. Declaring one
extra unaccessed 4-byte local whose name hashes to bucket 5-7 (e.g.
`angle` 5 or `res` 6) reproduces frame `0x28` and every reference slot offset
exactly without emitting any instruction. The original source therefore had
an unreferenced local declaration; adding one solely to shift the frame is
forbidden by the AGENTS dummy-locals rule, so the clean source keeps five
locals.

Shared epilogue. The reference has two return sites (`mov eax,[edx+0x2ae4]`
falls into a shared `wait; EH restore; pop edi/esi/ebx; mov esp,ebp; pop ebp;
ret 0xc`, and after-loop `or eax,-1; jmp` back to that tail), i.e. one
epilogue (`ret` count 1, `fwait` count 2). Our build duplicates the epilogue
at both sites (`ret` 2, `fwait` 3). Compiler-source explanation:
`c2/lower/pass_merge_return_tails.c` only merges return tails when
`g_opt_favor_speed == 0` (`/Os`), and `/Os` changes this function's codegen
away from the reference (`__EH_prolog`, `sahf`, no constant hoist, `leave`).
The module flags have `/Ot` (`g_opt_favor_speed != 0`), so the shared exit
block is instead copied into both return predecessors by
`c2/flowgraph/duplicate_exit_block_into_predecessors.c` (the small
`last->prev` exit block is duplicated when `iVar3 <= 2` and
`local_c * iVar3 < 9`).

Probed clean source shapes with the exact module flags (`/ML /W3 /O2 /GX-
/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`): nested `if`s, braces, `for`/`while`,
`continue`, `goto`/labels, `switch`, dead `if (0)`/unreachable code, casts,
comma/unary expressions, inline no-op/identity helpers, and block-scoped
locals all still leave the duplicated epilogue. A common result-assignment
tail (`return res = ...;` on both return sites, where `res` hashes to bucket 6
and restores the `0x28` frame/slot map) does produce the shared epilogue, but
VC6 emits a dead `mov [res],eax` at the start of the shared tail; the
reference never accesses `-0x1c`. That store also shifts the forward loop
branch displacements by 3 bytes, so that probe measured 89.59% versus the
current 88.89% and the source was reverted to the reference's direct-return
shape. The remaining row difference is therefore the forbidden unreferenced
frame slot plus VC6 `/Ot` exit-block duplication; the clean direct source is
kept at 88.89% (0.888889).

Recheck (2026-12-26, `/Bk` IL and C2 decomp): the direct-return IL has two
`ret.i32` sites followed by `goto` to one exit label; under `/Ot`,
`duplicate_exit_block_into_predecessors` copies the exit block into both
predecessors. `/Os` or `#pragma optimize("t", off)` produces one shared tail
but switches the body to `sahf`, `__EH_prolog` and `leave` (131 instructions),
unlike the reference. An inlined helper wrapping the loop produces a single
shared epilogue but moves the locals after catch `e` (`e -0x14`) and changes
the frame order; local copy/pointer/const forms and a plain unreferenced local
confirm that no clean source form produces the reference shared epilogue
without the forbidden dead slot. The clean direct source remains at 88.89%
(current matching 0.888889).

### `LoadLocation` (0x10003ff0) residue evidence

REA IDA/Ghidra (`ref/rea/*/land_sector/asm/10003FF0.asm` and
`pseudocode/functions/10003FF0.c`, plus the IDA funclet range
`0x10004455..0x100044af`) confirm the complete reference body: view/camera
initialisation, primary model and alpha-blender setup, `GetBounds` calls,
coordinator/make-light branch, fire scan loop, secondary-model branch and the
final `0x11CA` message, with both catch funclets. The body matches
instruction-for-instruction except stack-frame displacements and the frame
allocation immediate. Current reccmp row: 95.44% (matching 0.954407).

Reference frame `0x40` (slots `-0x10..-0x4c`) vs ours `0x34`
(`-0x10..-0x40`). Reference accessed slots: `fireId` `-0x14`,
`locationModel` `-0x18`, `renderService` `-0x1c`, `locationScanIndex`
`-0x28`, `coordinatorModel` `-0x30`, `alphaBlender` `-0x34`, `playerHour`
`-0x38`, `makeLightId` `-0x3c`, catch `e` `-0x40`, throw temp `-0x44`,
vtable spill `-0x4c`; slots `-0x20`, `-0x24`, `-0x2c` (and the usual bottom
slack `-0x48`) are not accessed by any body or funclet instruction.

Compiler-source/probe check: in this `/Od /Og` C++ EH function the frame order
follows C1XX's scope emission (`c1xx/declarations/hash_scope_emit_il.c`:
buckets ascending in each scope, newest declaration first within a bucket)
with scopes emitted in source order; the name bucket is
`hash16 % 16` for `hash16 = (h >> 16) ^ (h & 0xffff)`. C2's frame pass
(`c2/frame/stack_frame_layout_pass.c`) uses
`assign_temp_homes_in_reference_order` under `/Od`; every front-end local
gets its slot while the symbol list is read (`c2/ir/fe_symbol_assign_frame.c`
-> `frame_alloc_local`), whereas C2-only body temps (IL `CTEMP` through
`c2/ilread/reader_eh_object_local.c`, plus spill homes) are allocated after
all front-end locals, at the bottom of the frame. A `/Bk` IL dump of our
`d_loaders.cpp` confirms the `LoadLocation` `.sy` local list is exactly our
nine named locals in hash order with no extra compiler local, so the three
reference gaps interleaved *inside* the outer try scope cannot be C2 temps.
Probes with the module flags confirm unreferenced locals in an EH function
still reserve frame slots, and that used locals (including constants and
pointer aliases) always emit a stack store/load. Our frame order after the
`fireId` scope/name fix is:
outer scope [`fireId` b3, `locationModel` b6, `renderService` b8,
`locationScanIndex` b9], then `if (locationModel)` [`coordinatorModel` b8],
`if (m_alphaBlenderId >= 0)` [`alphaBlender` b10],
`if (coordinatorModel)` [`playerHour` b1, `makeLightId` b8], then `e`, throw
temp, bottom slack and vtable spill. The reference order is the same with
three extra unaccessed outer-scope slots: `fireId`, `locationModel`,
`renderService`, X, X, `locationScanIndex`, X, then `coordinatorModel`,
`alphaBlender`, `playerHour`, `makeLightId`, `e`, throw temp, slack, vtable
spill. A probe with three uninitialized unreferenced outer-scope locals at
those hash-bucket positions (`b8`, `b8`, `b9`) reproduces the exact reference
frame `0x40` and all offsets, confirming three original source declarations
were unused. Adding them would violate the AGENTS rule against unused/dummy
locals just to shift frame allocation, so the clean source stops at the current 95.44% (0.954407)
with complete functional identity.

Naming recheck: `LoadLocation` is the canonical reference string
(`"int LAND_SECTOR::LoadLocation(void)"`); it has no parameters. The
reconstructed local `fireId` is semantic, consistent with the low-bucket
outer-scope slot and the snake_case `entity_id1`/`f_id` naming in reference
signature strings; no other local is named by reference strings.

### `LoadGoodsWeight` (0x10005290) residue evidence

REA IDA/Ghidra (`ref/rea/*/land_sector/asm/10005290.asm` and
`pseudocode/functions/10005290.c`) confirm the complete reference body: both
`memset` clears, `IDF idf`, the failed-`Open` destructor return,
the record loop (`name` check and `type`/`weight` `sscanf` into
`m_types`/`m_weights`), `Close`, the destructor, and both catch funclets. The
body matches instruction-for-instruction; the only reccmp diff is the frame
allocation immediate `mov eax, 0x222dc` (reference) versus `0x222d4` (ours),
current row 96.26% (matching 0.962617).

Frame map (PDB and reference disassembly): our `idf` at `-0x222d0`,
`recordIndex` `-0x222d4`, `nameValue` `-0x222d8`, catch `e` `-0x222dc`,
`throw 0` temp `-0x222e0`, then the usual 4-byte bottom slack. The reference
has the same slots through `nameValue`, then two unaccessed 4-byte slots at
`-0x222dc`/`-0x222e0`, catch `e` at `-0x222e4` and the throw temp at
`-0x222e8`; the two catch funclets differ only by that +8 offset. No body or
funclet instruction reads or writes the two slots.

Compiler-source/probe check: C1XX walks the local scope hash buckets
(`c1xx/declarations/hash_scope_emit_il.c`) and /Od slot ordering follows that
name hash (probes `c1-od-locals-in-name-hash-order`,
`c2-od-frame-newest-first-within-a-bucket`); the C2 frame pass
(`c2/frame/stack_frame_layout_pass.c` ->
`assign_temp_homes_in_reference_order`) gives each emitted local a frame
home. Under the target flag order (`/O2 /Od /Og /Oi /Ot /Oy /Ob2 ...`), `/Og`
re-enables optimization for ordinary functions, but this C++ EH function
still takes the reference-order path because `/GX-` leaves
`g_opt_eh_enabled == 0` while `fn->flags & 0x10000` is set, and
`read_function_symbols` calls `fe_symbol_assign_frame` for every emitted auto
local. Probes with the module flags confirm unreferenced locals inside an EH
function still reserve frame slots, while used int/pointer/const/reference
aliases emit stack accesses and cannot reproduce this body; inline-helper
locals and parameters are dropped from the caller frame, so the two slots are
not an inlining artifact. A probe matching this function's scopes with two
uninitialized unreferenced 4-byte locals declared in the loop body before
`nameValue` reproduces the reference layout exactly
(`idf`/`recordIndex`/`nameValue` unchanged, the two dead slots between
`nameValue` and `e`, `e` shifted by 8, frame `0x222dc`); initializing them
emits stores, so the original declarations were truly uninitialized.
Thus the two reference slots are extra dead local declarations in the
original source. Adding them would violate the AGENTS rule against
unused/dummy locals just to shift frame allocation; the clean source remains
at the current 96.26% (0.962617) with complete functional identity.

Naming recheck: `LoadGoodsWeight` is the canonical reference string
(`"void LAND_SECTOR::LoadGoodsWeight()"`); it has no parameters and no
reference string names its synthetic locals (`idf`, `recordIndex`,
`nameValue`), so the names stay.

### `setzombie` (0x10003950) residue evidence

GROUP-8 OUR-BUG LAND-BUG-01 fixed 2026-12-31: `LAND_POINT_CROWD_LEGACY_1` (9)
and `LAND_POINT_CROWD_LEGACY_2` (10) now share the `CROWD_NPC` (3) switch arm,
matching the reference jump table `00 01 04 02 02 02 04 01 01 03 03` (RVA
`0x3fe4`) instead of falling to `default`; our analysis DLL jump table at RVA
`0x3f78` now has the same bytes. The row stays at 0.909971 (91.00% reported)
because reccmp compares instructions, not jump-table data; no new residue.

REA IDA/Ghidra (`ref/rea/*/land_sector/asm/10003950.asm` and
`pseudocode/functions/10003950.c`, plus the raw reference bytes
`0x10003950..0x10003fcf`) confirm the complete reference body: the
`CheckModelType` call, both player-location scans, the main location/switch
scan (cases 2, 3/9/10, 5/6/7, 11/12), the second-index loop, and both catch
funclets. Every reccmp diff hunk is a stack-frame displacement or the
jump-table block whose relative addresses follow from it; no statement,
branch, handler, event or field store is missing. reccmp: 91.00% (0.909971) with frame
`0x94` (reference) versus `0x8c` (ours).

Reference frame map (capstone scan of the whole body and funclets): `-0x14`
`entityId`, `-0x18` unaccessed slot, `-0x1c` `entityClass`, `-0x20`
unaccessed slot, `-0x24` `secondIndex`, `-0x80..-0x25` `modelName[92]`,
`-0x84` `locationIndex` role, `-0x88` `spawnFlag` role, `-0x8c` catch `e`,
`-0x90` `throw 0` temp, `-0x94` slack, `-0x98` location-pointer temp,
`-0x9c` case-2 API temp, `-0xa0` case-3 vtable temp. Ours has the same slots
at `-0x14`, `-0x1c`, `-0x24` and the same `modelName` base `-0x80`, but
`locationIndex`/`spawnFlag` occupy `-0x18`/`-0x20`, catch `e` is `-0x84`,
the throw temp is `-0x88`, slack is `-0x8c`, and the compiler temps are
`-0x90/-0x94/-0x98`.

Compiler-source/probe check: at `/Od` C1 lists locals by
`(scope, ident_key(name) & 0xf)` where `ident_key` is
`(h >> 16) ^ (h & 0xffff)`, `h = h*4 + (h >> 4) + c`
(`c1xx/declarations/hash_scope_emit_il.c`, `msvc6-model/src/bss.rs` and
`frameorder.rs`), and C2 assigns their frame homes in that order. Our names
hash to buckets `entityId` 0, `locationIndex` 1, `entityClass` 2,
`spawnFlag` 4, `secondIndex` 5, `modelName` 7, exactly reproducing our frame;
the our-build `.debug$S` `S_LOCAL` records confirm those offsets (`entityId
-0x14`, `locationIndex -0x18`, `entityClass -0x1c`, `spawnFlag -0x20`,
`secondIndex -0x24`, `modelName -0x80`, catch `e -0x84`). The reference order
requires five scalar slots before `modelName` (buckets 0, 1, 2, 4, 5)
followed by the two role variables after the array (buckets >=7): the two
unused reference slots are two unreferenced source locals with buckets 1 and
4, while the original role names hashed after `modelName`. A probe compiled
with the module flags (`/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow /GX-`)
reproduces the current layout; adding two unaccessed ints at buckets 1 and 4
and probing the role variables with buckets 9/10 reproduces the reference
offsets `-0x14..-0x88`, `modelName -0x80`, catch `e -0x8c`, throw temp
`-0x90` exactly. Neither unused slot is ever read or written in the
reference body or funclets (the normalized reccmp diff differs only in the
frame size `0x94` vs `0x8c`, stack displacements and relative jump
displacements), and their original names cannot be recovered from the
binary. Adding dead locals to shift the frame would violate the AGENTS rule
against dummy variables; moving the role names after the array without the
two dead slots would instead shift `modelName` and all array accesses off
the reference offsets, lowering the match, so the clean source keeps its
current bucket order and stops at the current 91.00% (0.909971) with complete
functional identity (the earlier 91.22% figure was superseded).

Naming recheck: the canonical reference string (`0x1000e284`) is
`"int LAND_SECTOR::setzombie(long entity_id1,PLAYER* pl_ptr)"` and
`CalculateVirtualWeight` names `PLAYER *p`. The synthetic `LAND_PLAYER` view
was replaced by the shared `COMMON_H` `PLAYER` type (`m_profile.m_isPlayer`
+0x1C4, `m_profile.m_model` +0x3E8, `m_date.m_hour` +0xEC, `m_ship.m_model`
+0x4F8, `m_ship.m_goods` +0x560, `m_profile.m_title` +0x178) and the
catalogue symbols updated to `?setzombie@LAND_SECTOR@@QAEHJPAVPLAYER@@@Z` and
`?CalculateVirtualWeight@LAND_SECTOR@@QAEJPAVPLAYER@@@Z`; generated code and
the target totals are captured in the result header above (Accuracy 98.535183%,
Progress 98.535183%, 41/41 implemented, `CalculateVirtualWeight` 100.00%). No
reference string names the locals, so the semantic names `modelName`,
`locationIndex`, `secondIndex`, `entityClass`, `entityId` and `spawnFlag`
remain.

### `Execute` (0x10001e10) residue evidence

REA IDA/Ghidra (`ref/rea/*/land_sector/asm/10001E10.asm` and
`pseudocode/functions/10001E10.c`) confirm the full reference body: the three
early guards, zombie scan/rotation/selection, `Check_dlg`/`Check_exit` popup
and location lookup, effect creation with five `SetVector` copies, and the
sound timer branches, plus both catch funclets. The clean source keeps every
statement, branch, call and field store; current reccmp reports `0.931571`
(92.38%, matching 0.923795) with only codegen/layout residue:

- Frame `0xa0` (reference) versus `0x8c` (ours). C1XX emits locals in
  `(scope, ident_key(name) & 0xf)` order (`c1xx/declarations/hash_scope_emit_il.c`
  with `ident_key = (h >> 16) ^ (h & 0xffff)`, `h = h*4 + (h >> 4) + c`,
  newest declaration first within a bucket), and C2's
  `stack_frame_layout_pass` allocates homes in that order
  (`c2/ir/fe_symbol_assign_frame.c` -> `frame_alloc_local`). Our outer-scope
  names place `xDelta` 2, `zDelta` 4, `scanModel` 6, `location`/`exitIndex` 8,
  `scanId` 9, `rotX` 12, `rotZ` 14 and `destination`/`lightNode` 15 at the
  exact reference offsets `-0x18..-0x4c`. The `-0x14` slot is the reference's
  unreferenced bucket-0/1 outer local; our `effectState` (bucket 0) fills that
  slot so all later outer slots stay aligned, while the reference's
  `effectState` is a nested-scope local at `-0x50` (catch `e` at `-0x54`).
  Restoring the nested scope without an unused bucket-0/1 declaration would
  shift every outer local by `0x4`; adding a dead local solely for the slot
  is forbidden by the AGENTS dummy-locals rule.
- The reference four-store distance block is an inlined
  `CalcDistance(playerX, playerZ, scanX, scanZ)` float-parameter helper
  (formal order matches the `-0x98/-0x9c/-0xa0/-0xa4` loads/stores and the
  `fld/fsub` order). With the current source its C2 inline parameter group is
  allocated at `-0x58..-0x64` before the five `SetVector` `CVECTOR` temp
  groups, shifting all 15 SetVector slots down by `0x10` (frame `0x9c`) and
  measuring 88.25%; the clean direct `sqrt` expression keeps all five
  SetVector triples at the reference `-0x58..-0x90` and is kept.
- Reference early-return blocks are three inline `je skip; mov eax,1; jmp
  epilogue` blocks with the catch funclets after the epilogue; ours merges the
  three `return 1` guards into one shared `mov eax,1` block after the catch
  funclets (branches `jne/je shared`) and ends the normal path with
  `mov eax,esi; jmp epilogue`. C2 pipeline evidence
  (`c2/driver/compile_functions.c`): the first `jump_optimize` runs with
  `g_jumpopt_no_crossjump = 1`, then `final_lowering_peepholes`,
  `g_jumpopt_no_crossjump = 0`, and a second `jump_optimize` runs; the shared
  exit-block merge is optimizer residue. Probed source shapes under the module
  flags all normalize to the shared block: braces/`else`/nested `if`, explicit
  gotos, constant/helper-return/enum/ternary/cast/const/volatile local forms,
  `do { } while (0)`, `while`/`for(;;)` loop headers, declaration placement
  before/inside `try`/after guards, condition polarities and explicit
  `==0`/`!=0` forms. Only disabling `g_opt_global` (e.g. `#pragma
  optimize("g", off)`) reproduces the raw inline guard blocks, but it changes
  the whole function's frame/prologue and is not the reference codegen.
- Remaining tie-breaks: the `xDelta = rotX` copy uses `ecx` in the reference
  and `eax` in ours; the `Send_Message` vtable spill is `-0x98` vs `-0xac`
  (the missing helper/unused slots); the loop back-edge displacement follows
  the shorter direct-distance body. No reference statement, branch, handler,
  call or field store is missing.

Naming recheck: the reference EH name string is
`long LAND_SECTOR::Execute(DWORD DeltaTime)`; the function, parameter and
field accesses match it (`dword` is the project's `unsigned long` base return
type, codegen-identical to the string's `long`), and no reference string names
the locals. The semantic local names (`xDelta`, `zDelta`, `rotX`, `rotZ`,
`scanModel`, `location`, `exitIndex`, `scanId`, `destination`, `lightNode`,
`effectState`) are kept and hash-aligned to the reference frame slots.
`CalcDistance` is not named by any reference string; its inlined form is
described above.

## Audit

- `blindspots.py --module land_sector`:
  - inventory 268 procedures; 196 annotated at start, 0 interior-only,
    0 documented-unannotated; 72 blind (5934 B, CRT/library/helper bodies).
  - `gap-unexplained: 3` (0 with non-padding bytes) after the AUDIT-GAPS-P0
    catalogue comment documents the `0x10003fd0` table gap. All rows are
    explained:
    1. `0x10001443..0x100014d0`: `0x90` alignment padding before the marked
       `IDF` scalar deleting destructor `0x10001450`.
    2. `0x10001af8..0x10001b20`: `0x90` padding + alignment before the
       marked `LAND_SECTOR` scalar deleting destructor `0x10001b00`.
    3. `0x10003fd0..0x100044b0` (documented in the catalogue comment at
       `0x10003fd0`): 5-dword jump table `jpt_10003C5A`
       `0x10003fd0..0x10003fe4` (targets `0x10003e09`, `0x10003e13`,
       `0x10003c61`, `0x10003d0f`, `0x10003f74`; dispatch `0x10003c54`/
       `0x10003c5a` in `setzombie`), 11-byte byte-index table
       `0x10003fe4..0x10003fef` (`00 01 04 02 02 02 04 01 01 03 03`), one
       `0x90` at `0x10003fef`, the marked `LoadLocation` body
       `0x10003ff0..0x10004454` (Ghidra 1125 bytes, row 95.44%), its EH
       funclets `0x10004455..0x10004489` and `0x10004489..0x100044a2`, and
       14 bytes `0x90` padding to `0x100044b0`. No unmarked game method
       exists here.
    4. `0x1000d1cc..0x1000e000`: end-of-`.text` CRT/SEH wrapper thunks
       (`0x1000d1d0..0x1000d2b0`: `SEH_10001B20` ... `SEH_10005420`) and
       zero padding to the section end (`0x1000d2ba..0x1000d2ba+`), outside
       game code.
  - Ghidra 260 procedures, 230 same-start, 38 IDA-only, 0 Ghidra-only.
  - structure: 1050 starts, 264 IDA starts reached, 253 confirmed,
    6 outside-IDA (0 strong). The six weak outside-IDA starts are
    `0x100033c8`, `0x10003fd0` (switch jump table), `0x10004708` (switch
    table in `LoadLocatinFile`), `0x10004e10` (switch table/`LoadLocSound`
    helper), `0x10006c85` (CRT) and `0x1000b2b0` (CRT); none is a missed
    module body.
  - span classes: padding 3488 B / 24, data 97 B / 3, code 27 B / 1,
    unclassified 1125 B / 14.
- **`structure_audit.py --module land_sector` exception (documented
  evidence, not a missing body):**
  - The single `code` span `0x1000b3f5` (27 B) is the CRT
    `__seh_longjmp_unwind@4` library thunk, not game code.
  - The `unclassified` spans are all in the range
    `0x10003ff7..0x10004323` and are interior bytes of
    `LAND_SECTOR::LoadLocation` (`0x10003ff0..0x10004455`). IDA
    misidentifies the 12-byte switch-case map at `0x10003fe4` as a 19-byte
    procedure and splits LoadLocation again at interior label
    `0x10004281`; the structural sweep seeds `0x10003fe4` through a
    relocation, disassembles the table bytes as junk, and therefore never
    walks the real `0x10003ff0..0x10004455` body. The body is fully
    implemented and matched by reccmp/datacmp under `FUNCTION 0x10003ff0`
    (Ghidra confirms the full 1125-byte function).
  - By the catalogue's literal rule (first module FUNCTION `0x10001000` to
    the first LIBRARY marker above it, `0x10003fe4`), that small prefix has
    no unclassified spans and no strong structure-only start; the remaining
    game code `0x10003ff0..0x10005510` contains only the LoadLocation spans
    explained above, plus the padding/data/code entries outside the module
    range.
  - The script's own PDB lookup is hard-coded to `k3_source/...`, so it
    reports `our_pdb=""` / `our_function_count=0` for SD1 targets; not a
    module defect.

## Doubts / notes for the lead

- `0x10005d4c` is `_srand` (10 bytes: store seed to `0x100106bc`), classified
  as an inventory `module` body by address/name proximity; catalogue marks
  it `FUNCTION`/`_srand`, giving 41/41 `--nolib`. It is CRT support pulled in
  by `Realize`'s `srand` calls, not game logic.
- `0x10003fe4` cannot be marked `FUNCTION` (reccmp would expect 42/41) and
  must not be `STUB`; it is kept as the `LIBRARY`/`embedded_switch_table`
  marker comment so `ref_inventory --check-catalogue` passes.
- All string definitions in `d_strings.cpp`/`e_ehnames.cpp` except
  `g_strZombi` are inline literals with `STRING` markers at the reference
  addresses; `g_strZombi` stays a `char[6]` `GLOBAL` array because converting
  it grows `.text` 0xc25a -> 0xc26a and regresses
  `LAND_SECTOR::ProcessMessage(unsigned char *)` 0.899746 -> 0.892698 (the
  reference loads it once into `esi` for both the `m_entityTypeName` store and the
  return, while the literal form emits two immediate stores). `datacmp` finds
  the 29 remaining declared variables (by name) with 0 issues; raw `.data`
  layout/symbol addresses are shifted by the literal pool.
- The remaining live difference is codegen tie-breaks (stack-slot order,
  register allocation, x87 spill temporaries, return-tail merging, and
  reference-only unaccessed locals) plus the clean-source omissions of the
  reference-only `ProcessMessage` payload-word store and unaccessed/self-copy
  slots (the three extra outer-scope locals) and the dead rotation-slot
  reassignments in `Realize`. No reference statement, branch, handler, event
  or data initializer is knowingly missing.

### `ProcessMessage` (0x10002830) residue evidence

REA IDA/Ghidra (`ref/rea/*/land_sector/asm/10002830.asm` and
`pseudocode/functions/10002830.c`) confirm the complete reference body:
every switch arm, `m_msgA`/`m_msgB`/`m_msgC` copy, cursor update, call,
return and both catch funclets match the reconstructed source.

Reference frame is `0x22440`, ours `0x22434` (three missing 4-byte outer
slots). Outer-scope slot map: reference has `trackApi -0x14`,
`recordReader -0x222d4`, `uiApi -0x222d8`, `musicData -0x223e4`,
`capNum -0x223e8`, an unaccessed slot `-0x223ec`, a self-copy slot
`-0x223f0`, `idNode -0x223f4`, a payload-word slot `-0x223f8`,
`msgHeader -0x22408`, `modelItem -0x2240c`, `messageCursor -0x22410`,
`playerPtr -0x22414`, `popupInterface -0x22418`, `shipRec -0x2241c`,
`keyRef -0x22420`, `fieldModel -0x22424`, `musicString -0x22428`, catch
`e -0x2242c`. Hash-aligned local names (`keyText` b5, `fieldEntity` b5)
give our frame `fieldEntity -0x223ec`, `keyText -0x223f0`, `idNode -0x223f4`,
`musicString -0x223f8`, `msgHeader -0x22408`, `modelItem -0x2240c`,
`messageCursor -0x22410`, `playerPtr -0x22414`, `popupInterface -0x22418`,
`shipRec -0x2241c`, `e -0x22420`. This aligns `idNode` through `shipRec`
with the reference slots (messageCursor 7 references, playerPtr 3, msgHeader
prologue stores, idNode/modelItem 2 each, popupInterface/shipRec 1 each),
raising the row from 88.53% to the current 89.97%. The three sacrificed locals
(`fieldEntity`, `keyText`, `musicString`) now sit on the reference dead-slot
addresses and still miss their reference roles at `-0x22424`, `-0x22420`
and `-0x22428` (4 store instructions), while catch `e` and every
return-temporary slot are shifted by `0xc`.

The three reference-only slots cannot be reproduced cleanly: `-0x223ec` is
never read or written; `-0x223f0` is only loaded and stored back to itself at
`0x1000329d`/`0x100032a3` at the end of case 2944; `-0x223f8` receives the
leading payload word (`*messageCursor.words`) at `0x10002b3d` (case 2009)
and `0x10002de0` (case 3000) before the body copies and is never read again.
The reference `mov reg,[slot]; mov [slot],reg` self-copy at `-0x223f0` is
unique across all 20,669 IDA dumps in `ref/rea/ida/*/asm/`. Reproducing
these slots needs unreferenced locals and a self-assignment, which the AGENTS
dummy-variable rule forbids; the clean source keeps 89.97% (0.899746) with
complete functional identity. The remaining non-offset diffs are register tie-breaks
(case-3005 `m_owner` load `edx` vs `eax`; case-9211 vtable-pointer registers
in the three interface calls) and branch displacements caused by the omitted
dead instructions.

Naming recheck: the reference LPBYTE handler's EH name string
(`0x1000e1a4`) is the duplicated three-argument text
`"long LAND_SECTOR::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)"`
(the three-arg handler uses the same text at `0x1000e15c`); it does not name
the LPBYTE parameter or its locals. The PDB/report name
`ProcessMessage(unsigned char *)` is canonical, `pData` is the semantic
LPBYTE parameter name, and no reference string names the local roles.
The renamed locals stay semantic: `keyText` is the `LOCALIZED_PATH::GetKey`
string sent to the popup, and `fieldEntity` is the selected target
`GAME_ENTITY_VIEW` whose `m_owner` is sent to the UI.

### `ProcessMessage` (0x10002770, three-argument handler) residue evidence

REA IDA/Ghidra (`ref/rea/*/land_sector/asm/10002770.asm` and
`pseudocode/functions/10002770.c`) confirm the complete reference body: the
`IDF` constructor (`0x10001400`), the `return 1;` return-temp
store, the destructor (`0x100014d0`), and both catch funclets (trace with
`g_funcProcDword` at `0x1000e15c`, then `throw 0` / rethrow). The rebuilt
source body is instruction-identical apart from the frame offsets below.

Residual reccmp 86.00% (0.860000; 25/29 instructions in the earlier listing) is the reference frame `0x222dc`
vs ours `0x222cc`: the reference keeps four extra 4-byte slots (0x10 bytes)
that no body or funclet instruction reads or writes. The split is one slot
above the object at `-0x14` and three slots below it at `-0x222d8`,
`-0x222dc`, `-0x222e0`, shifting the object base to `-0x222d4` (ours
`-0x222d0`), the catch value to `-0x222e4` (ours `-0x222d4`), the return
temporary to `-0x222e8` (ours `-0x222d8`), and the `throw 0` temporary to
`-0x222ec` (ours `-0x222dc`). The extra slots are unreferenced source locals:
C1XX emits auto symbols by scope hash bucket (`hash_scope_emit_il`, hash
`hash*4 + (hash>>4) + char`, bucket `hash & 0xf`, newest declaration first
inside a bucket), and C2 `assign_temp_homes_in_reference_order` plus
`fe_symbol_assign_frame` gives every emitted auto local, including unused
ones, a frame home. Probes with the module flags confirm that outer-scope
unused locals are homed before the try-scope symbols and that try-scope
unused locals are homed in hash order with `recordReader`; the reference's
one-above/three-below split therefore corresponds to one unused 4-byte
outer-scope local plus 12 bytes of try-scope unused locals ordered after
`recordReader`, before catch `e`. The probes also show `/Og` under `/GX-`
keeps stores to referenced locals in this EH function, so these slots cannot
come from optimized-away computations. Adding unused locals solely to reproduce
the frame would violate the AGENTS dummy-variable rule, so the clean source
stays at 86.00% (0.860000) with complete functional identity.

Naming recheck: the reference EH string at `0x1000e15c`
(`"long LAND_SECTOR::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)"`)
names the function and parameters `iMsg`, `wParam`, `lParam`; the local
object is not named by any reference string and stays the semantic
`recordReader`.

- The local `LAND_VECTOR3` clone and `VEC3_UNION` render-node aliases are
  replaced by the original common `CVECTOR` (`COMMON_H/cvector.h`). Because
  the two former helper overloads now share one type, the state-scale helper
  stays `SetVector` (z/y/x stores) and the render-node helper is
  `SetNodeVector` (x/y/z stores), preserving both reference schedules.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **18** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 18

Changed rows: `0x10001b20` LAND_SECTOR::Init, `0x10001e10` LAND_SECTOR::Execute, `0x10002770` LAND_SECTOR::ProcessMessage(unsigned long, unsigned long, unsigned long), `0x10002830` LAND_SECTOR::ProcessMessage(unsigned char *), `0x100033f0` LAND_SECTOR::Check_dlg, `0x100035c0` LAND_SECTOR::Check_exit, `0x100037d0` LAND_SECTOR::setfantom, `0x10003950` LAND_SECTOR::setzombie (+10 more; see report).

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Current string-global state

- The 15 function-name strings at `0x1000e10c..0x1000e3c4` are restored as
  `const char[]` `GLOBAL` arrays (reference `.rdata` placement); `g_strZombi`
  stays `GLOBAL` for its two-use `esi` address reuse. `datacmp` 29 variables /
  0 issues; rows and `.text 0xc25a` parity unchanged.
- `d_strings.cpp:4-8` / `LAND_SECTOR_strings.h:5-9` keep the five reference
  data globals `g_unusedConst64A`/`g_unusedConst64B`/`g_unusedConst64C`
  (`0x40`), `g_unusedConst1` (`1`) and `g_unusedConst13` (`13`), catalogued as
  `GLOBAL` at `0x1001008c/90/94/e0/f0`. Their values match the reference
  `.data` bytes (`40 00 00 00` x3, `01 00 00 00`, `0d 00 00 00`), but neither
  module source nor any `ref/rea/ida/land_sector/asm/*.asm` body reads them
  (the only nearby data reference is `g_iniKeyDelim` at `0x1001006c`). They
  are preserved unchanged as the reference data-shape slots (review B12-m01,
  accepted rule-6 original-shape exception; renaming is a source/annotation
  change outside R015) and `datacmp` remains 29 variables / 0 issues.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: land_sector: acc 98.54->98.53 (d=-0.00) rows=44->44 fc=41->41 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10002830 match LAND_SECTOR::ProcessMessage(unsigned char *):0.8997->LAND_SECTOR::ProcessMessage(unsigned char *):0.8986


## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **98.54%**, Progress **98.54%**, Implemented **41/41**; rows vs `baseline-batchG`: no score regression.
- `LAND_SECTOR::ProcessMessage` uses `SkipBytes(sizeof(m_msgA))` / `SkipBytes(sizeof(m_msgB))` with no byte/word division; `MESSAGE_PAYLOAD_CURSOR::SkipBytes` takes `int byteCount`, which restores the baseline 0.899746 row.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_path.cpp`, `b_idf.cpp`, `c_entity.cpp`, `d_loaders.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (land_sector)

- Tree state: branch `main`, HEAD `a46e64c0`; style-audit edits unstaged, index untouched.
- Scanner before (`%TEMP%\opencode\style-audit-before-m1.json`): candidate=23, likely_exempt=62, approved_exception=0 (r1 1, r6 21, r7 1).
- Scanner after (`%TEMP%\opencode\style-audit-after-m1.json`): candidate=4, likely_exempt=62, approved_exception=0 (r6 4, all documented exceptions).
- Triaged: 19 fixed (r1 1, r6 17, r7 1), 4 retained exceptions.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 1 | 1 | fixed: `ExtractIniToken` returns `const char *` with plain `source + 1`/`source` | `a_path.cpp:81,94,110` |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 0 | 0 | - | - |
| 4 asm/intrinsics | 0 | 0 | - | - |
| 5 goto | 0 | 0 | - | - |
| 6 names | 21 | 21 | fixed 17: `Realize` params `a/b` -> `delta/viewportCode` (`LAND_SECTOR.h:114`, `c_entity.cpp:346`); 15 `catch (int e)` -> `catch (int errorValue)` (`c_entity.cpp:95,333,358,590`; `d_loaders.cpp:44,94,133,265,377,440,578,619,669,707,741`) plus `int err = errorValue;`; exceptions 4: `f2` declaration/definition and `PLAYER *p` declaration/definition | name-hash bucket of `errorValue` = bucket of `e` (5), preserving `/Od` frame slots and baseline diffs; `e_ehnames.cpp:16` reference string `"long LAND_SECTOR::CalculateVirtualWeight(PLAYER *p)"` (`docs/strings/land_sector.json` record 14 at `0x1000e3c4`); `?f2@LAND_SECTOR@@UAEKK@Z` |
| 7 byte-walking | 1 | 1 | fixed: same `ExtractIniToken` change | `a_path.cpp:81,94`; `ResolveIni` 100.00% |
| 8 magic/capacity | 0 | 0 | - | - |

- Retained exceptions (all documented in `docs/style-rules-audit.md` §8.14):
  - `LAND_SECTOR.h:112`/`c_entity.cpp:109` `LAND_SECTOR::f2` virtual slot identity (§8.1).
  - `LAND_SECTOR.h:128`/`d_loaders.cpp:720` `CalculateVirtualWeight(PLAYER *p)` real reference parameter name from `g_funcCalcVirtualWeight`.
- New constants: none.
- Original-engine bug references: existing #50/#354-#357 and review entries #446-#450 preserved; no new original-engine bug identified by this style-only batch.
- GOG patches: none.
- Cross-module checks: `LAND_SECTOR.h` changed (parameter names only, no layout/ABI change) and is included externally only by `zombi/d_ai.cpp`; no module includes `ZOMBI.h`; land_sector and zombi rebuilt and remeasured.
- Mandatory checks:
  - `build.ps1 -Target land_sector`: accepted+analysis OK (`pwsh 7`).
  - `build_debug_vc6.py --target land_sector --skip-build`: `.text 0xc25a` on both sides.
  - `build.ps1 -Target zombi` OK; `build_debug_vc6.py --target zombi --skip-build`: `.text 0xaa48` on both sides.
  - reccmp --nolib: land_sector 41/41 implemented, Accuracy/Progress 98.535183% (reported 98.54%); zombi 42/42, 99.060962% (reported 99.06%); all report rows equal baseline (0 row/matching/diff/recomp differences).
  - datacmp: land_sector 29 variables / 0 issues; zombi 2 variables / 0 issues; verexp: empty for both; annotations lint: clean; git diff --check: clean; pytest: 177 passed; EOL: C/C++ CRLF, notes LF.
- Open questions/residues: none new; open land_sector rows unchanged.

## Original bug fixes (2027-01-02)

- #50: Initialize m_inputTargetId to -1 in LAND_SECTOR constructor so ProcessMessage resolves a safe invalid entity id instead of an arbitrary destination.
- #94: Add NULL checks after GetEntity in ZOMBI alert, ScanZombies, ScanMen, IsFacing, tracking, Realize land-sector lookup, and LAND_SECTOR Execute scan loop.
- #354: Verified idNode is initialized to 0 before setzombie and retained safe initialized use in the spawn message path.
- #355: Guard last-character checks with non-empty name checks before strlen(name)-1 access in message handlers and loader nation parsing.
- #356: Check FindField/fopen results, read tokens with bounded widths, clamp location count to LAND_SECTOR_LOCATION_COUNT, and validate IDF fields in LoadLocatinFile/LoadLocSound/loadpoint.
- #357: Validate location index and player pointer before indexing m_locations[location] in Execute.
- #446: Move GetLog call after _API NULL check in LAND_SECTOR::Init.
- #447: Initialize LAND_SECTOR destructor-used fields (alpha blender/effect handles, service/api pointers, state) in constructor and guard destructor releases.
- #448: Fix IDF Open/LoadIndex cleanup, Close invalid handle, bounded filename, header/record validation, negative record rejection, and cache-hit m_currentRecord update.
- #449: Cap LoadGoodsWeight records at LAND_SECTOR_WEIGHT_COUNT, check FindField before sscanf, bound and NULL-check CheckModelType path/fields.
- #450: Check alphaBlender, m_owner, and myPlayer results before use in LoadLocation/LoadLocatinFile.
- #521: Check GetEntity results before dereferencing in LAND_SECTOR Execute scan loop and ZOMBI Realize land-sector lookup.
- #522: Check FindField(shipRec, "capacity") for NULL before sscanf in LAND_SECTOR ProcessMessage.
- Formatting-only cleanup in `d_loaders.cpp` (statement/line-break style); no behavior change; `group4` land_sector passes (6 tests/54 checks).
