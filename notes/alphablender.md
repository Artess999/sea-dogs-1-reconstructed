# AlphaBlender - reconstruction record

Status: **IN PROGRESS** (2026-12-25). **37/37** catalogued functions
implemented and matched (`Implemented == function_count`); `datacmp`
**1 variable / 0 issues**; `verexp` empty; all **4 vtables 100%**; PE
structural audit clean in the module code range. Thirty-four of
thirty-seven function rows are raw exact (37/41 JSON rows including the
four vtables); three rows are open codegen/register-allocation/FPU-scheduling
residues, all with every statement, call and handler present. No raw pointer arithmetic, dummy
variables, artificial volatility, cast chains, inline assembly, `goto`
spaghetti, `COMMON_H` hacks, `__FILE__`/`__LINE__`, or byte patches were
added.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.43%**, Progress **99.43%**, Implemented **100.00% (37 / 37)** |
| exact rows | **34 / 37** function rows at raw 1.0 + **4 / 4** vtables at 100.00% (37 / 41 JSON rows); 3 open rows listed below |
| `reccmp-datacmp --all --verbose` | **1 variable, 0 issues**: `g_service` (ref `0x100097b4`, BSS pointer, MATCH null) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **4 tables, 100%**: `GAME_ENTITY` `0x10008098`, `Entity` `0x100080c4`, `AlphaBlender` `0x100080e8`, `ALPHABLENDER_ITEM` `0x10008114` |
| `.text` | ref **`0x6012`**, accepted/analysis **`0x6012`** (parity `.text 0x6012 bytes on both sides`) |
| `.rdata` | ref **`0x8c5`**, accepted **`0x8c5`**, analysis **`0x8e5`** (+`0x20` debug-directory shift) |
| `.data` | ref **`0xd38`**, accepted/analysis **`0xd18`** (-`0x20`; `g_service` matches by name at `0x100097b4`) |
| `.reloc` | ref **`0x5ce`**, accepted/analysis **`0x5c8`** (-`0x6`) |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x4) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`COMPILER-MATCH`** (all 7 entries identical, 0 ref-only/ours-only) |
| target row | `tools/recon/targets.json`: `libs` `[]`, cflags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; `/GX-` default; expected C4530 warning absent because module uses no C++ exceptions |
| analysis parity | `.text 0x6012 bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target AlphaBlender`) |
| structure audit | module code range `0x10001000..0x10002bb0` (first module `FUNCTION` to first `LIBRARY` `??3`): only span `0x100016fe` size 2 `padding` (`mov edi,edi` align); no `code`/`unclassified` span, `structure_only_strong` empty; weak outside-IDA starts `0x10001700` (7-entry switch jump table in `.text` after `ProcessMessage`, targets `0x10001313..0x1000168f`) and `0x100068a8` (CRT pointer table in library range); `blindspots`: `gap-unexplained: 1 (0 with non-padding bytes)`, 0 strong outside-IDA, Ghidra 115 procedures / 115 same-start / 31 IDA-only / 0 Ghidra-only; global audit spans `padding=4188B/23s`, `data=54B/2s`, `code=27B/1s`, `unclassified=28B/6s` (the non-padding spans are all CRT/library above the module range) |
| catalogue | `ref_inventory --check-catalogue`: **36 module bodies, marked, no missing body**; annotation has **37 FUNCTION**, **8 LIBRARY**, **1 GLOBAL**, **0 STRING**, **4 VTABLE** markers; `annotations_lint.py` clean (exit 0) |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target AlphaBlender`: **146** bodies,
**36 module**, **110 library**, **0 unknown**; export `0x10001150` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. IDA/Ghidra merged the out-of-line
`AlphaBlender::AlphaBlender` constructor at `0x10001170` into `CreateEntity`
because `CreateEntity` ends in a near `jmp 0x10001170`; the reference has five
`0x90` pad bytes after `CreateEntity`'s `ret` at `0x1000116a` and a
16-byte-aligned constructor body. Defining the constructor non-inline after
`CreateEntity` reproduces both reference bodies byte-for-byte; the catalogue
marks `0x10001150` and `0x10001170` as separate `FUNCTION` rows (37 total).

All 36 inventory module bodies plus the flow-discovered `0x10001170`
constructor are catalogued `FUNCTION` with our PDB symbol names. The eight
`LIBRARY` boundary markers are `??3` (`0x10002bb0`), `__fpmath` (`0x10002bbb`),
`__cfltcvt_init` (`0x10002bd3`), `??2` (`0x10002c0b`), `_realloc`
(`0x10002c19`), `_free` (`0x10002d39`), `__CRT_INIT@12` (`0x10002d68`), and
`__DllMainCRTStartup@12` (`0x10002e20`, inventory name `DllEntryPoint`).

The catalogue uses our PDB's public names for the folded scalar destructor
`??_EGAME_ENTITY@@UAEPAXI@Z` (`0x10001050`), `??_GAlphaBlender@@UAEPAXI@Z`
(`0x100011f0`), and `??_GALPHABLENDER_ITEM@@UAEPAXI@Z` (`0x100019a0`). With
the out-of-line constructor, the folded surviving publics at the 5-byte Entity
and GAME_ENTITY stubs are `?Realize@Entity@@UAEJKJ@Z` (`0x10001080`),
`?ProcessMessage@Entity@@UAEJPAE@Z` (`0x10001090`),
`?ProcessMessage@Entity@@UAEJKKK@Z` (`0x100010a0`), and
`?Execute@GAME_ENTITY@@UAEJK@Z` (`0x100010c0`); reccmp displays them as
the corresponding Entity/GAME_ENTITY method rows and all four vtables read 100.00%.
`SortEntries` (`0x10002a70`) is a local static function and is marked with a
plain `FUNCTION` marker plus its plain symbol name.

## Module bodies

| ref address | body | reccmp row |
|---|---|---:|
| 0x10001000 | `GAME_ENTITY::GAME_ENTITY` ctor: Entity base, matrix/angle/value init | 100 |
| 0x10001050 | folded scalar deleting destructor | 100 |
| 0x10001070 | `Entity::Init`: `mov eax,1; ret 4` | 100 |
| 0x10001080 | folded Entity `ret 4` stub | 100 |
| 0x10001090 | folded Entity `ret 8` stub | 100 |
| 0x100010a0 | `Entity::ProcessMessage(dword,dword,dword)`: `ret 0Ch` stub | 100 |
| 0x100010b0 | `GAME_ENTITY::Init`: flags `0x10`; return 1 | 100 |
| 0x100010c0 | `GAME_ENTITY::ProcessMessage`/`Execute` 5-byte stub | 100 |
| 0x100010d0 | `GAME_ENTITY::SetAllValues`: six floats into `m_value` | 100 |
| 0x10001120 | `GAME_ENTITY::SetValue`: `m_value[index]=value` | 100 |
| 0x10001140 | `GAME_ENTITY::Realize`: `mov eax,1; ret 8` | 100 |
| 0x10001150 | export `CreateEntity`: `new AlphaBlender`, null check, tail `jmp` to ctor | 100 |
| 0x10001170 | `AlphaBlender::AlphaBlender`: base/render ctors, vptr, fields, matrix | 100 |
| 0x100011f0 | `AlphaBlender` scalar deleting destructor | 100 |
| 0x10001270 | `AlphaBlender::Init`: API context 0, service context 2, flags `0x41` | 100 |
| 0x100012d0 | `AlphaBlender::ProcessMessage`: seven switch types (allocate id, add item, find/add item by id, delete by pointer/id/handle/id+empty) | 97.77 |
| 0x10001720 | `AlphaBlender::Realize`: plane from view angles, item culling, render submit | 100 |
| 0x10001970 | `ALPHABLENDER_ITEM` ctor: id, record/matrix/count init | 100 |
| 0x100019a0 | `ALPHABLENDER_ITEM` scalar deleting destructor | 100 |
| 0x100019d0 | `AddFrom`: append record data with plane/matrix copy | 100 |
| 0x10001b90 | `Add`: one segment descriptor record | 100 |
| 0x10001bb0 | `AddSegment`: geometry segment count, triangle records, query | 100 |
| 0x10001ec0 | `Load`: levels/segments, `AddSegment`, geometry query flag | 100 |
| 0x10002020 | `Remove`: memmove records, shrink `realloc` | 100 |
| 0x100020a0 | `Clear`: delete records, zero count/bounds flag | 100 |
| 0x100020d0 | `GetCount` | 100 |
| 0x100020e0 | `GetRecord`: pointer to record vertices | 100 |
| 0x10002100 | `SetMatrix`: store matrix and propagate to records | 100 |
| 0x10002130 | `ComputeBounds`: AABB center/radius cache | 100 |
| 0x10002360 | `Invalidate`: clear bounds flag | 100 |
| 0x10002370 | `GetId` | 100 |
| 0x10002380 | `ALPHABLENDER_RENDER_MANAGER` ctor | 100 |
| 0x100023b0 | render manager destructor: free indices/vertices/entries/temp | 100 |
| 0x10002400 | `SetTransform`: store plane, clear count/cache | 100 |
| 0x10002420 | `AddRecord`: capacity growth, transform origin by matrix A or cached A*B, FPU matrix product | 85.98 |
| 0x100028f0 | `BuildRenderList`: temp growth, sort, index/vertex growth and copy, info fields | 100 |
| 0x10002a70 | `SortEntries` local static merge sort | 95.28 |

## Source and data layout

Four translation units match the reference Rich `0x0b/8447` x4 module
objects: `a_base.cpp` (`GAME_ENTITY` methods),
`b_alphablender.cpp` (`CreateEntity`, out-of-line `AlphaBlender::AlphaBlender`
constructor, `Init`, `ProcessMessage`, `Realize`), `c_item.cpp` (`ALPHABLENDER_ITEM`
methods, `g_service`), and `d_render.cpp` (`ALPHABLENDER_RENDER_MANAGER`
methods, `SortEntries`). `AlphaBlender.h` declares the constructor out-of-line
and is the local object/interface header; no `COMMON_H` header was changed.

Key layouts:

- `Entity` / `GAME_ENTITY` base is 0x158 bytes; `GAME_ENTITY`
  adds `+0x004 id, +0x008, +0x00c flags, +0x010 handle, +0x014, +0x018,
  +0x084 matrix[16], +0x104[3], +0x134 scale, +0x140 value[6]`.
- `AlphaBlender : GAME_ENTITY` is 0x208 bytes: `+0x158 VAPI *m_api,
  +0x15c SERVICE *m_service, +0x160 m_items item array, +0x164 item count,
  +0x168 item capacity, +0x16c ALPHABLENDER_RENDER_MANAGER (0x98 bytes),
  +0x204 next id`.
- `ALPHABLENDER_ITEM` is 0x2C bytes: `+0x04 matrix, +0x08 count, +0x0c
  records, +0x10 id, +0x14 handle, +0x18 bounds flag, +0x1c..+0x28
  center/radius`.
- `ALPHABLENDER_RECORD` is 0xA8 bytes: header `+0x00 id, +0x04 matrix A,
  +0x08 matrix B`, three `ALPHABLENDER_RECORD_VERTEX` at `+0x0c` (0x28
  each), `GAME_VECTOR m_origin[3]` at `+0x84` (three vertex positions).
  `ALPHABLENDER_RENDER_MANAGER`
  `m_info` at `+0x18`, indices `+0x34`, vertices `+0x38`, index capacity
  `+0x3c`, cached A/B `+0x40/+0x44`, cached matrix `+0x48`, plane `+0x88`.
- `GAME_MATRIX` is 16 floats (affine row-vector, translation at 12..14;
  shared in `COMMON_H/game_vector.h`); `ALPHABLENDER_SEGMENT` is the
  geometry-header overlay: `m_vertexCount` `+0x08`, `m_triangleCount` `+0x0C`,
  `m_radius/m_centerX/Y/Z` `+0x10..+0x1F`, `m_flags` `+0x20`, `m_name[4]`
  `+0x24`, matrix at `+0x54`;
  `ALPHABLENDER_QUERY` is 0x7c bytes with result at `+0x64`;
  `ALPHABLENDER_GEOMETRY_VTABLE::m_58` is `__stdcall`.
- Render manager literals (`0.5f`, `1/3f` where used) are emitted in the
  compiler's `.rdata` literal pool, not module-owned data and not annotated.
  The only real module global is the BSS pointer `g_service` at ref
  `0x100097b4`, matched by `datacmp` by name; no module strings exist.

- Partial external-interface views (documented exception, `docs/style-rules-audit.md` §8.66):
  `ALPHABLENDER_QUERY` (`0x7C` bytes: `m_size`, `unk_04[0x60]`, `m_result`,
  `unk_68[0x14]`), `ALPHABLENDER_GEOMETRY_VTABLE` (`unk_slots[22]` +
  `__stdcall QueryGeometry`), `ALPHABLENDER_GEOMETRY` (`m_vtable`),
  `ALPHABLENDER_MODEL` (`unk_000[0x118]`, `m_geometry`) and
  `ALPHABLENDER_RENDER_INFO` (`unk_14`, `unk_18`) are partial views of the
  external geometry/context interface: `COMMON_H/service.h` only forward
  declares `ENGINE_CONTEXT_SLOT`, so no shared full definition exists. Layout
  is proven by `ref/rea/ida/AlphaBlender/asm/10001BB0.asm` (0x60-dword query
  zeroing / `0x7C` size) and `10001EC0.asm` (`mov [esp+0A8h+var_7C],7Ch`;
  `mov edx,[edx+118h]`), and `c_item.cpp:75-82,137-147` uses these views.
  They are kept as documented partial views; no layout or codegen change
  (`AddSegment`/`Load` rows 100.00%).

## Residues (codegen/register-allocation/FPU scheduling, all statements present)

1. **`ProcessMessage` 97.77 (was 56.59).** Restructured the two item-creation
   cases around a shared `ALPHABLENDER_ITEM *item` and a common store/count/
   return tail after the switch (matching the reference's shared tail and
   removing the duplicated tail), made the loop conditions read
   `message->reserved` directly (the reference reloads/hoists it per context)
   so `message` is kept in `ebp` and the loop index in `edi`, returned
   `m_items[i]` from the lookup loop, kept case 0x10003's fallthrough into
   0x10004, and changed `AllocateId`'s guard to `m_itemCount > 0` to emit the
   reference `jbe`. The two case-0x10002 capacity checks now explicitly load
   the old `m_items` pointer before updating `m_itemCapacity`, matching the
   reference's scheduled instruction order (case 0x10001 keeps the shared
   `EnsureItemCapacity` helper with its capacity-first order). All seven cases,
   `AllocateId`, `EnsureItemCapacity`, item allocation, delete/swap compaction
   and return paths match in instruction count and semantics; the remaining
   single reccmp diff hunk is compiler register allocation/instruction
   order (effective match rejected by reccmp): the case-0x10002 loop preheader
   orders `mov eax,ebp` before the hoisted key load and assigns the message
   reload to `ecx` (reference uses `eax` and loads the key first), while the
   two case-0x10002 realloc blocks use `ecx`/`edx` for the old pointer and byte
   size in the opposite order from the reference (`edx`/`ecx`). Source
   variants that move the key load ahead of the cursor copy (for example
   making case 0x10001 use an old-items-first helper body) also reorder the
   reference case-0x10001 realloc blocks, so this local-register-rotation tie
   is left as compiler entropy; all statements/calls are present.
   Compiler-source check against `C2.DLL` 12.00.8447 confirmed both spots are
   `select_local_register.c` rotation picks over
   `g_local_register_order = [EAX, ECX, EDX, ESI, EDI, EBX, EBP]` (the
   message-pointer temp and both realloc old-pointer temps are local register
   candidates; the size temp then takes the other free register). The source
   was probed with equivalent loop shapes (`for`/`while`/`do`, nested
   `if`/`continue`, direct indexing, pointer arithmetic, key-in-loop),
   realloc shapes (`oldItems` scope/declaration/order/cast/type/size temp,
   `sizeof`/commutative size spellings, inline/fastcall/accessor helpers),
   prologue/head copy forms, helper-body and inline-method order variants,
   function-scope local reuse, `const`/reference/type/register variants,
   earlier-case condition/spelling variants, and per-function
   `#pragma optimize` toggles (`a/w/aw/g/t/s/y/p/l`). Every variant either
   emitted the same instruction stream with the same rotation picks, added
   or changed instructions, or (when a case-0x10001 helper body changed the
   cursor phase enough to fix the preheader) broke the matched case-0x10001
   realloc blocks. No clean source form adds the invisible local-selection
   rotation needed for the reference picks; functional identity is complete
   (`ref/rea/ida/AlphaBlender/asm/100012D0.asm`) with no missing statement,
   call or handler. Naming recheck: `ref/MODULES/AlphaBlender.dll` contains
   no `ProcessMessage`, `AlphaBlender::`, or local-variable strings (only the
   module/class name `AlphaBlender.dll`), so the reconstructed semantic names
   and signatures are retained.
2. **`AddRecord` 85.98 (was 72.18).** Capacity/realloc/zeroing, all three
   vertex transform paths, cached A*B matrix product and cache invalidation
   are present. The final key block is exact: copying the first origin through
   a local `float v0[3]` with `memcpy`, accumulating the `v0[0]`/`v0[1]` sums
   in place, scaling by `1/3`, and indexing `m_transform` directly reproduces
   the reference stack-frame/copy/FPU sequence byte-for-byte. The direct
   transform helper now takes pointer arguments `(outVertex, origin, matrix)`,
   which aligns nearly all nine direct-transform rows; the remaining direct
   residue is three FPU operand/order tie-breaks (V0 x term-0 orientation and
   V2 y/z first-term ordering). The cached product and cached-vertex transform
   use the reference term identities and statement shape; the remaining
   cached-path differences are compiler-canonical term order/orientation
   (`fld`/`fmul` operand swaps), with some column-0 products and most transform
   terms matching exactly. All statements, calls and handlers are present.
   REA check (`ref/rea/ida/AlphaBlender/asm/10002420.asm` and pseudocode):
   every store, load, matrix product term, branch and the centroid/key formula
   has a counterpart; the reference writes source-order term sequences in the
   cached product and cached-vertex paths, while our VC6 front end sorts
   commutative FPU operands by rank (`c2/ir/compute_tree_cost_and_sort.c`,
   `c2/emit/compare_operand_cost_desc.c`, `c2/misc/hash_operand.c`) and the
   hash tie depends on local-symbol IDs and expression-tree association.
   Parenthesising `(T0 + T1) + T2` in the cached-vertex helper does reproduce
   the reference y/z blocks in isolation, and accumulator/statement splits can
   force the cached-product term order, but either change also re-hashes the
   surrounding expression temporaries and regresses other rows (best full
   score remains the baseline 85.98%); declaration-order permutations and
   direct/local pointer access variants were also measured and all score lower.
   Naming check: `ref/MODULES/AlphaBlender.dll` contains no `AddRecord` or
   field-name strings, so the semantic names are retained.
3. **`SortEntries` 95.28 (was 52.31).** The reference assigns `leftPos` to
   the incoming `manager` slot `[esp+0x14]`, `pStart` to the incoming `start`
   slot `[esp+0x18]` and `rightPos` to `[esp+0x1c]`; our build swaps the first
   two (`leftPos` at `[esp+0x18]`, `pStart` at `[esp+0x14]`) at the setup
   stores, the two left-take accesses, the copy-left access and the final-copy
   load. The final-copy pair is also ordered `dst = pStart` then
   `src = manager->m_temp` in our build versus `src` then `dst` in the
   reference (reccmp shows the two loads as one extra plus one missing
   instruction; the remaining rows match). Using the parameters directly as
   the remaining-count variables (no `leftRemain`/`rightRemain` locals),
   initializing `pRight` before `pLeft`, initializing `pStart` from
   `&manager->m_entries[leftPos]`, and the `if`/`else` merge loop with
   `unsigned int outCount` / `outCount > 0` reproduce the reference prologue,
   register assignment, compare, loop branches, copy blocks and final
   `jbe`/`dec`. Compiler-source check (`pack_frame_locals` /
   `order_stack_object` / `pack_stack_slots`, run after register allocation
   and before scheduling): the free parameter-slot order is fixed by the
   pre-schedule parameter-home references and the local order by stack-operand
   reference counts. Source probes (init/declaration permutations, pointer
   expressions, scopes, loop/control-flow spellings, extra/reused temporaries,
   type/qualifier/flag variants, parameter aliases and label variants) either
   preserve the baseline layout and instruction stream or add instructions
   without closing the tie. One structural probe does flip the slots to the
   reference mapping: initializing `pStart = pLeft` (or an equivalent pointer
   alias such as `pLeft + 0`, `*&pLeft`, `&pLeft[0]`, a comma/ternary/cast
   alias) puts `leftPos` at `[esp+0x14]`, `pStart` at `[esp+0x18]` and
   `rightPos` at `[esp+0x1c]`, but it also swaps the register roles
   (`pLeft` moves from `ebx` to `edx`, `pRight` from `edx` to `ebx`), splits
   the `start` parameter load into both recursive arms (130 instructions
   instead of 127) and leaves the final-copy load swap, yielding 85.60% rather
   than a match. Writing the final copy `src` before `dst` likewise adds
   `mov eax,edi; sub eax,edi; add eax,edx` (130 instructions) regardless of
   expression spelling; keeping `dst` first gives the reference loop body but
   the swapped load pair. All statements, calls and handlers are present; the
   remaining row is a VC6 frame-packing/register tie-break.

`SetMatrix` became exact (68.97 -> 100.00): the forward pointer loop was
replaced by the indexed loop `for (dword i = 0; i < m_count; ++i)
m_records[i].m_matrixA = matrix;`, which puts the count in `ecx`, the record
pointer in `eax` and emits `add eax,4` before the loop.

`Load` became exact (98.31 -> 100.00): declaring the `ALPHABLENDER_QUERY`
local at the top of the segment loop body and calling through
`model->m_geometry->m_vtable->QueryGeometry(model->m_geometry, &query)` makes
VC6 keep the reference order — `rep stosd`, `m_size=0x7C` store, geometry load,
`&query` LEA, vtable call — instead of hoisting the geometry load and LEA above
the query setup.

`AddSegment` became exact (93.03 -> 100.00): the redundant outer
`segment->m_triangleCount > 0` guard was removed (the `for` loop already
guards, and the extra check emitted a duplicate compare), and
`CopyRecordVertex` was given source-first parameter order so VC6 evaluates the
destination record pointer before the source index/vertex pointer, matching the
reference inner-loop schedule.

`Realize` became exact (71.13 -> 100.00) by assigning the plane pointer after
`cosPitch` and indexing `m_items[i]` directly in the inner `AddRecord` loop,
which reproduces the reference's item reload, callee-saved register assignment
and FPU term order.

The `AddRecord` matrix products were checked for statement identity: all
inputs, products, sums and stores are present; the FPU differences are
compiler-scheduled load/multiply operand-order swaps and instruction
interleaving in the same expressions.

The full `ALPHABLENDER_ITEM` declaration and its `GAME_MATRIX` /
`ALPHABLENDER_RECORD*` types live in `COMMON_H/alphablender_item.h`;
`AlphaBlender/AlphaBlender.h` includes it and consumer modules use
`ALPHABLENDER_ITEM *`.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `AlphaBlender.h`, `b_alphablender.cpp`, `c_item.cpp`, `d_render.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-05: `ALPHABLENDER_ITEM::Remove` (`0x10002020`, `0x10002079..0x10002085`) computes `m_count * 504` = `m_count * 3 * sizeof(ALPHABLENDER_RECORD)`; verified reference extra multiplier, preserved and recorded as original bug #59 in `docs/original-engine-bugs.md`.

## Batch I review fixes (2026-12-31)

- `AlphaBlender/d_render.cpp`: the draw-item growth chunk is named `ALPHABLENDER_DRAW_ITEM_CHUNK = 128` (reference `0x10002433 add eax, 80h`; zeroing `0x100` dwords = 128 entries), replacing both the increment and zero-fill literals.

## Style-rule audit (AlphaBlender)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-08).
- Scanner: `python tools\recon\style_rules_scan.py --module AlphaBlender --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=2 (r6 1, r8 1) -> after candidate=0; fixed 2, retained documented exceptions 0. Final global scan candidate 413; AlphaBlender candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 1 | 1 | fixed 1 | `d_render.cpp:130-138` local `v0` -> `centroid` (three-vertex x/y average for sort key) |
| 7 | 0 | 0 | - | - |
| 8 magic/capacity | 1 | 1 | fixed 1 | `AlphaBlender.h:16` `ALPHABLENDER_PLANE_COEFFICIENT_COUNT 4`; `:93` `m_plane[...]` |

- Retained exceptions: none in the scanner candidate set;
  `AlphaBlender.h:18-43,53-62` partial external-interface views
  (`ALPHABLENDER_QUERY`, `ALPHABLENDER_GEOMETRY_VTABLE`,
  `ALPHABLENDER_GEOMETRY`, `ALPHABLENDER_MODEL`, `ALPHABLENDER_RENDER_INFO`)
  are documented in `docs/style-rules-audit.md` §8.66.
- Original-engine bug references: none new (existing #30/#59/#102-#104 preserved); GOG patches: none.
- Cross-module checks: `AlphaBlender.h` changed, included only by AlphaBlender sources; only AlphaBlender rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x6012` bytes on both sides.
  - reccmp --nolib: 37/37 implemented, Accuracy/Progress 99.43% (baseline `ProcessMessage` 97.77, `AddRecord` 85.98, `SortEntries` 95.28 residues unchanged).
  - datacmp: 1 variable, 0 issues; verexp: empty; reccmp-vtable: 4/4 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.

## Original bug fixes in touched functions (2027-01-02)

- #59: `ALPHABLENDER_ITEM::Remove` reallocates `m_count * sizeof(ALPHABLENDER_RECORD)` and clears the pointer when the count reaches zero; covered by `test/behavior/test_alphablender_remove.cpp`. `AlphaBlender` rebuilt clean.

## Original bug fixes (2027-01-02)

- #30: made EnsureItemCapacity return allocation success, guarded shrink with m_itemCapacity > 64 to avoid unsigned underflow, used temporary realloc results and failed the create/find message path when capacity is unavailable.
- #102: restructured merge to copy remaining left/right runs before comparing keys, avoiding m_entries[m_count] read when right run is empty.
- #103: initialized bounds fields in constructor and made ComputeBounds handle empty/missing record arrays safely.
- #104: all realloc sites use temporary pointers and preserve old buffers/capacity on failure; message creation and record adding/rendering paths abort cleanly on allocation failure.
- #399: Realize checks API/service and GetCamera result; AddSegment/Load check GetTrack, model geometry and geometry vtable null results.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
