# AlphaBlender - reconstruction record

Status: **IN PROGRESS** (2026-12-16). First pass complete: **36/36**
catalogued module bodies implemented and matched
(`Implemented == function_count`); `datacmp` **1 variable / 0 issues**;
`verexp` empty; all **4 vtables 100%**; PE structural audit clean in the
module code range. Twenty-nine of thirty-six function rows are exact
(33/40 JSON rows including the four vtables); seven rows are open
codegen/register-allocation/FPU-scheduling residues, all with every
statement, call and handler present. No raw pointer arithmetic, dummy
variables, artificial volatility, cast chains, inline assembly, `goto`
spaghetti, `COMMON_H` hacks, `__FILE__`/`__LINE__`, or byte patches were
added.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **95.39%**, Progress **95.39%**, Implemented **100.00% (36 / 36)** |
| exact rows | **29 / 36** function rows at raw 1.0 + **4 / 4** vtables at 100.00% (33 / 40 JSON rows; `Load` raw `0.98305` displays as `100.00%*`); 7 open rows listed below |
| `reccmp-datacmp --all --verbose` | **1 variable, 0 issues**: `g_service` (ref `0x100097b4`, BSS pointer, MATCH null) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **4 tables, 100%**: `ALPHABLENDER_BASE` `0x10008098`, `Entity` `0x100080c4`, `AlphaBlender` `0x100080e8`, `ALPHABLENDER_ITEM` `0x10008114` |
| `.text` | ref **`0x6012`**, accepted/analysis **`0x6022`** (+`0x10`; accepted/analysis parity `.text 0x6022 bytes on both sides`) |
| `.rdata` | ref **`0x8c5`**, accepted **`0x8c5`**, analysis **`0x8e5`** (+`0x20` debug-directory shift) |
| `.data` | ref **`0xd38`**, accepted/analysis **`0xd18`** (-`0x20`; `g_service` matches by name at `0x100097b4`) |
| `.reloc` | ref **`0x5ce`**, accepted/analysis **`0x5c8`** (-`0x6`) |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x4) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`COMPILER-MATCH`** (all 7 entries identical, 0 ref-only/ours-only) |
| target row | `tools/recon/targets.json`: `libs` `[]`, cflags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; `/GX-` default; expected C4530 warning absent because module uses no C++ exceptions |
| analysis parity | `.text 0x6022 bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target AlphaBlender`) |
| structure audit | module code range `0x10001000..0x10002bb0` (first module `FUNCTION` to first `LIBRARY` `??3`): only span `0x100016fe` size 2 `padding` (`mov edi,edi` align); no `code`/`unclassified` span, `structure_only_strong` empty; weak outside-IDA starts `0x10001700` (7-entry switch jump table in `.text` after `ProcessMessage`, targets `0x10001313..0x1000168f`) and `0x100068a8` (CRT pointer table in library range); `blindspots`: `gap-unexplained: 1 (0 with non-padding bytes)`, 0 strong outside-IDA, Ghidra 115 procedures / 115 same-start / 31 IDA-only / 0 Ghidra-only; global audit spans `padding=4188B/23s`, `data=54B/2s`, `code=27B/1s`, `unclassified=28B/6s` (the non-padding spans are all CRT/library above the module range) |
| catalogue | `ref_inventory --check-catalogue`: **36 module bodies, marked, no missing body**; annotation has **36 FUNCTION**, **8 LIBRARY**, **1 GLOBAL**, **4 VTABLE** markers; `annotations_lint.py` clean (exit 0) |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target AlphaBlender`: **146** bodies,
**36 module**, **110 library**, **0 unknown**; export `0x10001150` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`.

All 36 inventory module bodies are catalogued `FUNCTION` with our PDB symbol
names. The eight `LIBRARY` boundary markers are `??3` (`0x10002bb0`),
`__fpmath` (`0x10002bbb`), `__cfltcvt_init` (`0x10002bd3`), `??2`
(`0x10002c0b`), `_realloc` (`0x10002c19`), `_free` (`0x10002d39`),
`__CRT_INIT@12` (`0x10002d68`), and `__DllMainCRTStartup@12` (`0x10002e20`,
inventory name `DllEntryPoint`).

The catalogue uses our PDB's folded public names for the scalar destructors:
`??_EALPHABLENDER_BASE@@UAEPAXI@Z` (`0x10001050`), `??_GAlphaBlender@@UAEPAXI@Z`
(`0x100011f0`), and `??_GALPHABLENDER_ITEM@@UAEPAXI@Z` (`0x100019a0`). The
folded 5-byte Entity/base stubs at `0x10001080`, `0x10001090`, and
`0x100010c0` are catalogued with the annotation's symbol aliases; reccmp
displays the folded bodies under the public name our PDB keeps (`Entity::f4`,
`Entity::ProcessMessage`, `ALPHABLENDER_BASE::ProcessMessage`). `SortEntries`
(`0x10002a70`) is a local static function and is marked with a plain
`FUNCTION` marker plus its plain symbol name.

## Module bodies

| ref address | body | reccmp row |
|---|---|---:|
| 0x10001000 | `ALPHABLENDER_BASE` ctor: Entity base, id/flags/handle init | 100 |
| 0x10001050 | folded scalar deleting destructor | 100 |
| 0x10001070 | `Entity::Init`: `mov eax,1; ret 4` | 100 |
| 0x10001080 | folded Entity `ret 4` stub | 100 |
| 0x10001090 | folded Entity `ret 8` stub | 100 |
| 0x100010a0 | `Entity::f5`: `ret 0Ch` stub | 100 |
| 0x100010b0 | `ALPHABLENDER_BASE::Init`: flags `0x41`; return 1 | 100 |
| 0x100010c0 | `ALPHABLENDER_BASE::ProcessMessage`: `ret 4` stub | 100 |
| 0x100010d0 | `Set6`: six dwords into `m_value` | 100 |
| 0x10001120 | `SetValue`: `m_value[index]=value` | 100 |
| 0x10001140 | `ALPHABLENDER_BASE::f4`: `mov eax,1; ret 8` | 100 |
| 0x10001150 | export `CreateEntity`: `new AlphaBlender` + inline ctor | 57.89 |
| 0x100011f0 | `AlphaBlender` scalar deleting destructor | 100 |
| 0x10001270 | `AlphaBlender::Init`: API context 0, service context 2, flags `0x41` | 100 |
| 0x100012d0 | `AlphaBlender::ProcessMessage`: seven switch types (allocate id, add item, find/add item by id, delete by pointer/id/handle/id+empty) | 97.77 |
| 0x10001720 | `AlphaBlender::f4`: plane from view angles, item culling, render submit | 71.13 |
| 0x10001970 | `ALPHABLENDER_ITEM` ctor: id, record/matrix/count init | 100 |
| 0x100019a0 | `ALPHABLENDER_ITEM` scalar deleting destructor | 100 |
| 0x100019d0 | `AddFrom`: append record data with plane/matrix copy | 100 |
| 0x10001b90 | `Add`: one segment descriptor record | 100 |
| 0x10001bb0 | `AddSegment`: geometry segment count, triangle records, query | 100 |
| 0x10001ec0 | `Load`: levels/segments, `AddSegment`, geometry query flag | 98.31 (`100.00%*`) |
| 0x10002020 | `Remove`: memmove records, shrink `realloc` | 100 |
| 0x100020a0 | `Clear`: delete records, zero count/bounds flag | 100 |
| 0x100020d0 | `GetCount` | 100 |
| 0x100020e0 | `GetRecord`: pointer to record vertices | 100 |
| 0x10002100 | `SetMatrix`: store matrix and propagate to records | 68.97 |
| 0x10002130 | `ComputeBounds`: AABB center/radius cache | 100 |
| 0x10002360 | `Invalidate`: clear bounds flag | 100 |
| 0x10002370 | `GetId` | 100 |
| 0x10002380 | `ALPHABLENDER_RENDER_MANAGER` ctor | 100 |
| 0x100023b0 | render manager destructor: free indices/vertices/entries/temp | 100 |
| 0x10002400 | `SetTransform`: store plane, clear count/cache | 100 |
| 0x10002420 | `AddRecord`: capacity growth, transform origin by matrix A or cached A*B, FPU matrix product | 85.98 |
| 0x100028f0 | `BuildRenderList`: temp growth, sort, index/vertex growth and copy, info fields | 100 |
| 0x10002a70 | `SortEntries` local static merge sort | 52.31 |

## Source and data layout

Four translation units match the reference Rich `0x0b/8447` x4 module
objects: `a_base.cpp` (`ALPHABLENDER_BASE` methods),
`b_alphablender.cpp` (`CreateEntity`, `AlphaBlender` `Init`,
`ProcessMessage`, `f4`), `c_item.cpp` (`ALPHABLENDER_ITEM` methods,
`g_service`), and `d_render.cpp` (`ALPHABLENDER_RENDER_MANAGER` methods,
`SortEntries`). `AlphaBlender.h` is the local object/interface header; no
`COMMON_H` header was changed.

Key layouts:

- `Entity` / `ALPHABLENDER_BASE` base is 0x158 bytes; `ALPHABLENDER_BASE`
  adds `+0x004 id, +0x008, +0x00c flags, +0x010 handle, +0x014, +0x018,
  +0x084 matrix[16], +0x104[3], +0x134 scale, +0x140 value[6]`.
- `AlphaBlender : ALPHABLENDER_BASE` is 0x208 bytes: `+0x158 VAPI *m_api,
  +0x15c SERVICE *m_service, +0x160 m_items item array, +0x164 item count,
  +0x168 item capacity, +0x16c ALPHABLENDER_RENDER_MANAGER (0x98 bytes),
  +0x204 next id`.
- `ALPHABLENDER_ITEM` is 0x2C bytes: `+0x04 matrix, +0x08 count, +0x0c
  records, +0x10 id, +0x14 handle, +0x18 bounds flag, +0x1c..+0x28
  center/radius`.
- `ALPHABLENDER_RECORD` is 0xA8 bytes: header `+0x00 id, +0x04 matrix A,
  +0x08 matrix B`, three `ALPHABLENDER_RECORD_VERTEX` at `+0x0c` (0x28
  each), origin floats at `+0x84` (9 floats). `ALPHABLENDER_RENDER_MANAGER`
  `m_info` at `+0x18`, indices `+0x34`, vertices `+0x38`, index capacity
  `+0x3c`, cached A/B `+0x40/+0x44`, cached matrix `+0x48`, plane `+0x88`.
- `ALPHABLENDER_MATRIX` is 16 floats (affine row-vector, translation at
  12..14); `ALPHABLENDER_SEGMENT` has matrix at `+0x54`;
  `ALPHABLENDER_QUERY` is 0x7c bytes with result at `+0x64`;
  `ALPHABLENDER_GEOMETRY_VTABLE::m_58` is `__stdcall`.
- Render manager literals (`0.5f`, `1/3f` where used) are emitted in the
  compiler's `.rdata` literal pool, not module-owned data and not annotated.
  The only real module global is the BSS pointer `g_service` at ref
  `0x100097b4`, matched by `datacmp` by name; no module strings exist.

## Residues (codegen/register-allocation/FPU scheduling, all statements present)

1. **`CreateEntity` 57.89.** Source is `return new AlphaBlender;`; the
   155-byte body contains the operator-new call, null return, base ctor and
   render-manager ctor calls, all field stores, vtable store, matrix zeroing
   and diagonal stores. Reference splits the null branch
   (`test eax,eax; je; ...jmp` to a constructor block at interior
   `0x10001170`) and saves `esi/edi` only on the non-null path; our compiler
   saves them at entry, uses `mov esi,eax; xor edi,edi; cmp esi,edi; je` and
   stores zeros through `edi` instead of `eax`. Defining the constructor
   out of line reproduced the reference split shape but added an extra PDB
   symbol, changed ICF folding of the 5-byte Entity stubs and broke the
   vtable rows, so the clean in-class inline constructor was restored.
2. **`ProcessMessage` 97.77 (was 56.59).** Restructured the two item-creation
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
3. **`f4` 71.13.** Plane construction from view angles (`cos`/`sin`),
   `SetTransform`, per-item bounds/matrix cull test, `AddRecord` loop,
   `BuildRenderList` and all render-state/submit calls are present; the
   residue is FPU expression scheduling and pointer/register coloring.
4. **`Load` 98.31.** The reference zeros the query with `rep stosd`, stores
   `m_size=0x7C` and then loads `model->m_geometry`; our compiler hoists the
   geometry load above the query setup and moves `lea ecx,[esp+0x2c]` one
   slot; every loop, service call and flag update is identical.
5. **`SetMatrix` 68.97.** Same `m_matrix` store and record propagation loop;
   reference keeps the count in `ecx`, pointer in `eax` and forms the first
   pointer with `mov eax,[ecx+0xc]; mov ecx,edx; add eax,4; dec ecx`; ours
   keeps pointer in `ecx`, count in `edx` and uses `lea`/`dec edx`.
6. **`AddRecord` 85.98 (was 72.18).** Capacity/realloc/zeroing, all three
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
7. **`SortEntries` 52.31.** Recursive split, left/right merge compare, all
   remaining-entry copy loops and final temp-to-entries copy are present;
   the compiler assigns `start`/`left` to opposite callee-saved registers
   (`ebx/esi` vs `esi/ebx`), reuses argument spill slots differently and
   rotates the loop after the left copy.

`AddSegment` became exact (93.03 -> 100.00): the redundant outer
`segment->m_triangleCount > 0` guard was removed (the `for` loop already
guards, and the extra check emitted a duplicate compare), and
`CopyRecordVertex` was given source-first parameter order so VC6 evaluates the
destination record pointer before the source index/vertex pointer, matching the
reference inner-loop schedule.

The `AddRecord`/`f4` matrix products were checked for statement identity:
all inputs, products, sums and stores are present; the FPU differences are
compiler-scheduled load/multiply operand-order swaps and instruction
interleaving in the same expressions.
