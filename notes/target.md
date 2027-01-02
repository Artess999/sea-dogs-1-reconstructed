# TARGET - reconstruction record

Status: **IN PROGRESS**. Current: **99.50%** (99.499704%), **53 / 56** function
rows exact, 4/4 vtables exact, 3 open rows (`ResolveIni` 0.9319,
`UpdateGeometry` 0.9518, `Realize` 0.8362); `TARGET::Init` and
`TARGET_QUAD::Setup` are closed at **100.00%**. `datacmp` **14 variables /
0 issues**; `verexp` empty; all **4 vtables 100%**; module range clean except
the documented embedded `TARGET::Realize` jump-table byte.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.50%**, Progress **99.50%**, Implemented **100.00% (56 / 56)** |
| exact rows | **53 / 56** function rows raw 1.0 + **4 / 4** vtables 100.00%; 3 open rows listed below |
| `reccmp-datacmp --all --verbose` | **14 variables, 0 issues** (14 `GLOBAL` + 192 `STRING` markers; 190 module string globals are direct literals catalogued as `STRING` markers plus the two `" "` separator `STRING` markers at `0x1000e998`/`0x1000e99c`) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **4 tables, 100%**: `GAME_ENTITY` `0x1000d0d0`, `Entity` `0x1000d0fc`, `IDF` `0x1000d128`, `TARGET` `0x1000d134` |
| `.text` | ref **`0xb2fc`**, accepted/analysis **`0xb300`** (`+0x4`; analysis parity equal) |
| `.rdata` | ref **`0xaaf`**, accepted **`0xaaf`** equal; analysis **`0xacf`** (debug-directory shift) |
| `.data` | ref virtual **`0x366d8`**, accepted/analysis **`0x365f8`** (`-0xe0`; module initialized data/strings match by name, remaining difference is CRT/library closure) |
| `.reloc` | ref **`0xe10`**, ours **`0xcf0`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x8 = all eight reference module objects); Rich **`LIB-DIFF`** (ref-only `0x0c1c7b` product 12 build 7291 x2; count diffs `0x10000` 53/51, `0xa1fe8` 81/76) |
| target row | `tools/recon/targets.json`: `libs` `[]`, cflags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`. `/Ob2` keeps the IDF scalar deleting destructor inlined; `/Ow` schedules the loaders/init and closes `IDF::LoadIndex` 97.44 -> 100.00 |
| analysis parity | `.text 0xb2f0 bytes on both sides` (`tools\reccmp\build_debug_vc6.py --target TARGET --skip-build`) |
| structure audit | module range `0x10001000..0x10005130`: spans are padding/data except `0x10004fcf` size 1 inside the embedded `TARGET::Realize` switch jump table (non-game-code table, see below); `structure_only_strong: 0`, `structure_only_outside` 3 weak starts (`0x10004fac` table, `0x100064dd`, `0x1000aa07` CRT/library); `blindspots`: `gap-unexplained: 2 (0 with non-padding bytes)`, 3 outside-IDA starts (0 strong), Ghidra 193 procedures / 193 same-start / 34 IDA-only / 0 Ghidra-only |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target TARGET`: **227** bodies,
**53 module**, **170 library**, **4 unknown**; export `0x10003630` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The catalogue has **56 FUNCTION**
markers, **171 LIBRARY** markers, **14 GLOBAL** markers, **192 STRING** markers
and **4 VTABLE** markers; `--check-catalogue` reports `module bodies: 53,
marked: 227` with no missing module body and the same four documented
unknown-body review rows. `annotations_lint.py --strict` passes.

The 14 remaining GLOBAL variables (including the indexed `g_iniTagDelimiter`)
compare MATCH; the 190 converted module strings are direct literals at use
sites catalogued as STRING markers, and the two `" "` separator literals are
emitted from `g_ui.cpp` at `0x1000e998`/`0x1000e99c` (192 STRING markers).
`TEXTURED_FACE` uses the reference layout x/y/u/v, color(+0x10), back(+0x14),
a(+0x18), b(+0x1c); `PANEL` is 0xF8 bytes and copies the
`MESSAGE_TERMINAL` `MT_PANEL` layout; `IDF` (`COMMON_H/idf_reader.h`) is
0x222C0 bytes; the camera view uses shared `ENGINE_CAMERA_RECORD`, `TARGET_SHIP` uses
`GAME_SHIP`, and `TARGET_SYSTEMDATA` derives from shared `PLAYER`;
`TARGET_WORLD_DATA` (derived from shared `WORLD_DATA`, whose inherited rows
display as `WORLD_DATA::*`) is 0x33888 bytes with `IDF m_idf` as its first member at
+0; `Default` is 0x330 bytes at 0x1000f540 (`m_iniDefault` 0xD0, `m_faces[16]`
at +0xD0, tail 0x60).

### Second-pass changes (0dd3fc6 -> this commit)

- **`WORLD_DATA::Load*` loaders on `TARGET_WORLD_DATA`** (`LoadShips`, `LoadCannons`, `LoadNations`,
  `LoadOfficers`, `LoadItems`, `LoadSkills`, `LoadIslands`): all seven now
  **100.00%** (was 26.86-81.04%). The reference uses the shared
  `ABORDAGE_LOADER` / `SKIP_TIME_WORLD` loader source idiom: a `SetString`
  inlined helper (`if (dst) { if (src) strcpy else *dst=0; }`), an inlined
  `WORLD_DATA::GetField(index, name)` helper that copies `a0` into
  `m_scratch` and falls back to `m_scratch`, `while (1)` loops with local
  `int i` counters / member counts, and `m_itemCount = i` / `m_skillCount = i`
  / `m_islandCount = i` tails. `GetField` is an inline member in `TARGET.h`
  (no extra out-of-line body); `SetString` is a file-static `__fastcall`
  helper in `e_loaders.cpp`. All fields, keys, formats, scratch fallbacks,
  pointer/count updates and the `m_type[0]/[1] <= 0 -> 5` clamps match the
  reference asm exactly. (`LoadIslands` intentionally clamps only type[0]
  and type[1], matching the reference; there is no type[2] clamp.)
- **`FindMarker`**: copied the accepted `DIALOG_TERMINAL` / `ABORDAGE_LOADER`
  goto `fail`/`found` source form (including the reference-idiom dead-path
  local `n`); **52.76 -> 100.00%**. The dead-path local and `goto fail`/`goto
  found` search idiom are not yet listed in `docs/style-rules-audit.md` §8.21
  (open style-audit item, B07-F10).
- **`IDF::Open`**: copied the `DIALOG_TERMINAL`/`ABORDAGE_LOADER`
  `goto fail` merged return-0 shape; **94.44 -> 100.00%**.
- **`SetupFace`**: recovered the exact source assignment order by exhaustive
  permutation check of the eight field stores:
  `x, y, u, a, b, v, color, back`; **75.00 -> 100.00%**.
- **`TARGET::Execute`**: split the scroll expression into
  `float step = (float)(m_scrollMax * delta) * 0.005f;` and
  `m_scroll = step * m_scrollSpeed + m_scroll;`, restoring the reference
  `fmul 0.005` then `fmul m_scrollSpeed` order; **98.68 -> 100.00%**.
- **`LOCALIZED_PATH::ResolveIni`**: changed signature to `void` (matches the
  reference's missing return-value store; catalogue symbol updated to
  `?ResolveIni@LOCALIZED_PATH@@QAEXPAD@Z`), added the shared `ExtractToken`
  helper and `strcpy(source, destination)` tail; **62.94 -> 67.14%**.
- **`TARGET::Init`**: split the two `m_api->v29(size)` calls into two local
  `int size[2]` scoped blocks (matching the two distinct reference stack
  destinations `[esp+0x2c]` and `[esp+0x34]`), reducing our frame from
  `0x223f4` to `0x223f0` (reference `0x223ec`, remaining 4 bytes);
  **81.40 -> 81.73%**.
- **`TARGET_MATRIX::Build`**: **97.90 -> 100.00%**. Removing the named
  `s7` local and keeping `(float)sin(a7)` as an inline expression in the
  matrix formulas lets C2 keep the temporary on x87 (`fst [esp+0x18]` instead
  of `fstp`+`fld`), matching the reference 206 bytes / 71 instructions exactly.
- Tried and reverted: GetIniString helper for `ResolveIni` (same codegen /
  67.14), direct inline extraction `W1-W3` and declaration-order variants for
  `ResolveIni` (marker still allocated to `esi` instead of reference `edi`),
  moving `f4` `oldState`/`clip` declarations to function scope (frame grew
  0x22c -> 0x234, score 66.17), changing `f4` strcat to a literal (would
  alter the module `.data`/`.rdata` block; not kept).

### Fourth-pass changes (98.43 -> 98.75)

- **`TARGET::Init`** 81.73 -> 88.00: replaced the two separate `size[2]`
  blocks with one function-scope `int size[4]` and a second `m_api->v29(size + 2)`
  call, reproducing the reference `[esp+0x2c]` / `[esp+0x34]` size destinations,
  and hoisted the panel RECT declarations before `OffsetRect`, improving
  register allocation to match the reference (the remaining 16-byte `_rcC3`
  spill is still present and the frame is `0x223fc` vs ref `0x223ec`).
- **`TARGET::UpdateGeometry`** 94.53 -> 95.18: removed the `fE2` local/copy and
  used `fE` directly in `fJ`; the reference duplicate `fst`/`fstp` spill for
  `fE` remains the unresolved compiler tie-break.
- **`LOCALIZED_PATH::ResolveIni`** 67.14 -> 78.26: replaced the helper call with
  the self-contained token loop (`char d = *delim; ... while (1) ... if
  (remaining) --remaining; else break;`); the marker now lands in `edi`, the
  frame is `0xc04`, and the prologue/checks/loop follow the reference shape,
  with remaining register-role/scheduling differences in the loop.
- `LOCALIZED_PATH::LOCALIZED_PATH` was closed in the third pass (`STRING "\\"` at
  `0x1000e040`), `TARGET_MATRIX::Build` likewise.

### Fifth-pass changes (98.96 -> 99.05)

- **`LOCALIZED_PATH::ResolveIni`** 78.26 -> 83.45: self-contained token
  extraction with a post-decrement remaining-character guard
  (`remainingChars = strlen(cursor) - 1; if (remainingChars >= 0) ... if
  (!remainingChars--) break;`) reproduces the reference check order and inner
  scan loop; hoisting the `m_ini` base pointer before the loop restores the
  reference `0xc04` frame/array layout and aligns the profile-call/strcpy
  blocks. Remaining differences are VC6 register-allocation/scheduling: `this`
  stays in `esi` before the loop instead of the reference prologue stack slot,
  the profile import address is cached in `ebx` (so `strcat` uses `edx` for its
  saved length instead of `ebx`), and the remaining-character setup uses the
  signed `js` check.

### Sixth-pass changes (99.24 -> 99.41)

- **`LOCALIZED_PATH::ResolveIni`** 83.45 -> **93.19%**: replaced the custom
  `remainingChars` decrement loop and hoisted `iniFile` local with the canonical
  sibling source shape (DIALOG_TERMINAL/STATUS/SHIP): `memset` before
  `FindMarker`, `int length = (int)strlen(cursor); char *dst = keyName; while
  (length--) { if (*cursor == g_iniTagDelimiter[0]) break; *dst++ = *cursor++; }
  *dst = 0; if (length > 0) ++cursor;`, and `m_ini` passed directly to
  `GetPrivateProfileStringA`. The token-guard and tail-strcat register hunks
  disappear (the function body matches the sibling 93.19% residue exactly).
  Remaining diff is the C2 local-register tie: the source load is
  `mov ebp,[source]` before `rep stosd` (reference `mov ecx,[source]` after the
  clear and `mov ebp,ecx`), and the inline `strcat` length uses `edx` (reference
  `ebx`), leaving `ebx` free for `cache_loop_memory_base`
  (`c2/regalloc/cache_loop_memory_base.c`) to cache the
  `GetPrivateProfileStringA` IAT target (`mov ebx,[imp]; call ebx` instead of
  the direct IAT call). Source probes with `cursor` initialized before the
  `FindMarker` call restore the reference `ecx/ebp` prologue and direct call but
  move `this` into `ebx` and shrink the frame to `0xc00` (not the reference
  `0xc04`/stack-slot `this`), while declaration/loop/assignment variants keep
  the 93.19% body unchanged; compiler flag variants (`/Ow-`, `/Ot`/`/Os`,
  `/Oa`, `/Op`, `/O1`, `/G3`..`/G6`) leave the same tie or change other rows, so
  the canonical form is kept.

### Function map (open rows are residues; the other 53 function rows are raw 1.0)

| ref address | body | row | note |
|---|---|---|---:|
| 0x10001000 | `GAME_ENTITY` ctor | 100 | exact |
| 0x10001050..0x10001090 | Entity folded stubs | 100 | all five exact (folded bodies catalogue-named per PDB) |
| 0x100010b0..0x10001140 | `GAME_ENTITY` virtuals | 100 | all exact |
| 0x10001150..0x10001420 | `PANEL` ctor/Setup/SetupTextured/Draw | 100 | all exact |
| 0x10001450 | `FindMarker` | 100 | exact |
| 0x10001510..0x10001600 | `LOCALIZED_PATH` dtor/ctor/ResolveIni | 100 / 100 / 93.19 | dtor/ctor exact; ResolveIni residue |
| 0x10001780..0x10001ca0 | `IDF` ctor/dtor/Open/Close/LoadIndex/LoadRecord/FindField | 100 | all exact |
| 0x10001d10..0x10001d90 | `TARGET_SYSTEMDATA` GetItemCount/FindGoodsType/FindItemType | 100 | exact |
| 0x10001df0..0x10001e30 | `WORLD_DATA` ctor/dtor | 100 | exact; dtor 5-byte jmp to `IDF` dtor |
| 0x10001e40 | `WORLD_DATA::LoadShips` | 100 | exact |
| 0x100025a0 | `WORLD_DATA::LoadCannons` | 100 | exact |
| 0x10002900 | `WORLD_DATA::LoadNations` | 100 | exact |
| 0x10002a80 | `WORLD_DATA::LoadOfficers` | 100 | exact |
| 0x10002e00 | `WORLD_DATA::LoadItems` | 100 | exact |
| 0x10002f70..0x10002fd0 | `WORLD_DATA::FindShip`/`FindIsland` | 100 | exact |
| 0x10003030 | `WORLD_DATA::LoadSkills` | 100 | exact |
| 0x10003270 | `WORLD_DATA::LoadIslands` | 100 | exact |
| 0x100035a0..0x10003690 | `WORLD_DATA::CheckAll` / `CreateEntity` / scalar dtor | 100 | exact |
| 0x100036b0..0x100036d0 | `$CRT_CPP_Initializer(1/2)` | 100 | exact |
| 0x100036e0 | `TARGET_QUAD::Setup(RECT_F)` | 100 | exact |
| 0x100037b0 | `SetupFace` | 100 | exact |
| 0x100037f0 | `TARGET::~TARGET` | 100 | exact |
| 0x10003850 | `TARGET::Init` | 100 | exact |
| 0x10004030 | `TARGET::UpdateGeometry` | 95.18 | residue (x87 live-range split of `bandHeight` adds duplicate `fst`/`fstp` and reuses its slot for `innerTop`) |
| 0x100043e0 | `TARGET::Execute` | 100 | exact |
| 0x10004530 | `TARGET::Realize` | 83.62 | residue (small-slot pack/density order, text-loop spill, quad x87 split and ray temp scheduling) |
| 0x10004fe0..0x10005060 | `ProcessMessage` overloads / `TARGET_MATRIX::Build` | 100 / 100 / 100 | all exact (Build closed third pass) |
| 0x1000d0d0..0x1000d134 | four vtables | 100 | all exact |

## Remaining residues and why they are tie-breaks

All remaining rows have every reference call, branch, field offset, handler,
string and statement present; they are VC6 register/stack/FPU scheduling
tie-breaks:

- **`LOCALIZED_PATH::ResolveIni` 93.19**: the reference inlines token extraction,
  `GetPrivateProfileStringA` and the CRT `strcat`/`strcpy` copies, with `this`
  on the stack, `p` in `ebp`, `dst` in `esi` and `marker` in `edi`.
  Our canonical source matches the frame (`0xc04`), array layout, check order,
  inner scan loop, offsets and copy blocks; the remaining differences are a C2
  local-register tie: the source load is `mov ebp,[source]` before `rep stosd`
  (reference loads `ecx` after the clear and copies `mov ebp,ecx`), and the
  first inline `strcat` length is saved in `edx` (reference `ebx`). That leaves
  `ebx` free for `cache_loop_memory_base`
  (`c2/regalloc/cache_loop_memory_base.c`) to cache the
  `GetPrivateProfileStringA` IAT target across the loop (`mov ebx,[imp]; call
  ebx` vs the reference direct IAT call). Initializing `cursor` before the
  `FindMarker` call restores the prologue/direct-call shape but allocates
  `this` to `ebx` and shrinks the frame to `0xc00`; declaration/loop/flag
  probes either keep this tie or change other instructions. All statements,
  guards, calls, branches and data match.
- **`TARGET::UpdateGeometry` 95.18**: the reference C2 x87 allocator splits the
  single `bandHeight` live range at its two uses (`x87_range_fits_stack` /
  `x87_split_if_live_at` in `c2/regalloc/allocate_x87_live_ranges.c` and
  `c2/x87/*`): at the definition it emits `fst [esp+0x10]; fstp [esp+0x14]`,
  loads the first piece to form `innerTop` and stores it back into that same
  slot, and loads the second piece for `innerBottom`. Our `/Od /Og /Ot` compile
  keeps one range/slot (`fstp [esp+0x10]`, `innerTop` in `[esp+0x14]`, and
  `fsub [esp+0x10]`), shifting the two float spill pairings. Every reference
  store/math statement is present in the same order (REA asm checked
  instruction by instruction); the same compiler source confirms this is a
  register-allocation split rather than a missing source operation. Source
  forms tried for the split: chained/copy variables, inline repeated
  expressions, split/merged assignments, temp copies, declaration-order
  permutations, literal/cast variants, `register`/`const`/`volatile`,
  `array[2]`/struct band slots, and `/O2 /Os /Op /GX` flag changes - either
  the canonical IR stayed identical or the emitted schedule/slots diverged
  (the two-slot aggregate form matched the instruction sequence but placed
  the aggregate at `[esp+0x18]/[esp+0x1c]` and scored 91.03). A re-check
  against the C2 x87 split code (`x87_range_fits_stack`, `x87_split_if_live_at`,
  `split_uncolourable_live_range`) confirmed the same conclusion: extra
  two-variable/two-slot forms produce 156 instructions/929 bytes but permute
  the slots and delay the `Default` face5 stores, while operator/qualifier/
  statement-placement variants canonicalize to the 155-instruction form. The
  current scalar source is the cleanest form and the remaining row is the x87
  split allocation tie-break.
- **`TARGET::Init` closed to 100.00%**: recovered the source-level forms that
  remove the extra 16-byte `_rcC3` RECT home and match the reference register
  allocation. `GetBounds` receives `m_boundsB, m_boundsA` in that order; the
  island loader computes `&g_targetData.m_islands[entryIndex]` inside the
  loop; the goods loader keeps a local `char *goodsName` across `memset`/
  `fread`; the three panel setups share one `panelRect` plus `sourceRect`/
  `textureRect` for the left and right calls, with fresh `smallSourceRect`/
  `smallTextureRect` declared before the center width calculation
  (`panelRect.right = size[2] - 0x1FA; if (panelRect.right < 0x40)
  panelRect.right = 0x50;`). This reproduces the reference panel instruction
  stream (direct `OffsetRect` import calls, `edi`/`esi` constant registers,
  no RECT stack slots) and the exact `0x223ec` frame.
- **`TARGET::Realize` 83.62**: recovered the reference source forms that
  close the call-side and branch differences: `TARGET_QUAD::Setup` takes a
  16-byte `RECT_F` by value (matches the reference `sub esp,0x10` struct
  copy in both calls; the body still matches 100%), the rect fields are
  assigned left/right/top/bottom in that order, the panel timer uses two
  consecutive `if` blocks, the text loop keeps `textWidth`/`textX` locals,
  the ray block declares `posX/posY/posZ` locals and fills `rayEnd` before
  `rayStart`, the owner crew value uses an `if/else`, the island lookup uses
  `islandIndex >= 0`, the ship class test uses `m_shipClass != 7`, and the
  separator `strcat` calls use `" "` literals (the literal `mov ax, [str]`
  word stores match; the two data globals became `STRING` markers).
  The later source-fidelity pass removed the invented initializers on the
  TraceModel output locals (`hitId`/`hitFlag`/`hitParam` are still
  uninitialized in the reference, which lets C2 merge `hitFlag`/`hitParam`
  and restores the hoisted zero/2 allocation: `edi=0`, `ebp=2`), nested the
  camera-slot call (`GetCamera(GetCameraSlotByIndex(viewIndex))`), and
  corrected `VAPI::GetFontHeight` to signed `long` (`fild dword` instead of
  the unsigned 64-bit conversion). Remaining differences are C2 frame-slot
  `pack_stack_locals`/density ordering of the small slots (C2 sorts slots by
  `refs*1000/size`, leaving `glassLevel`, `lineY`, the two `size[2]` arrays,
  `half` and the clip/rect/hitPoint slot at different stack offsets), the
  text-loop `textWidth` spill and lineY/x87 evaluation order, the quad-block
  duplicate `half` `fst`/`fstp` split, the ray-block `posX/posY/posZ`
  temporaries (ours stay in x87/register form instead of the reference
  memory `fadd`s), and shifted jump-table offsets. All branches, switch
  cases, calls, handlers, strings and statements are present.

## Audit evidence (non-code span in module range)

- Module code range is `0x10001000` (first module FUNCTION marker) to
  `0x10005130` (first LIBRARY marker above it, `_printf`).
- `0x10004fa9..0x10004fab` is 3-byte alignment padding (`lea ecx,[ecx]`).
- `0x10004fac..0x10004fd3` is the 10-entry switch jump table for
  `TARGET::Realize` (entries `0x10004cf6, 0x10004cc8, 0x10004cab, 0x10004c8e,
  0x10004c8e, 0x10004e6b, 0x10004e3e, 0x10004ded, 0x10004dc2, 0x10004dc2`,
  all targets inside `TARGET::Realize`); `0x10004fd4..0x10004fdf` are NOP
  alignment bytes before `TARGET::ProcessMessage` at `0x10004fe0`.
  `structure_audit` reports the single unclassified byte `0x10004fcf` inside
  the dword at `0x10004fcc` (byte `0x10` of the jump-table entry); it is not
  code and is not a missed method.
- Outside the module range the code/unclassified spans are library/CRT
  bodies (`0x1000bded` etc); the three weak structure-only outside starts
  (`0x10004fac` table, `0x100064dd`, `0x1000aa07`) include only the jump
  table in the module range and have `0 strong` starts.

## Layout summary

- `GAME_ENTITY : Entity` follows the v1 entity layout (9 vtable slots with
  `Delete`/scalar dtor in slot 0); `TARGET` adds `m_api` +0x158, `m_service`
  +0x15c, m_bufs at +0x160..+0x1160, panels at +0x1cac/+0x1da4/+0x1e9c,
  `m_font` +0x1f98. `TARGET_QUAD::Setup` takes `RECT_F` by value.
- `TARGET_WORLD_DATA` (inheriting `WORLD_DATA`) is non-polymorphic composition (`IDF m_idf` at +0,
  then ships/cannons/nations/islands/officers/items/skills/scratch); this
  matches the reference ctor calling `IDF::IDF` and the
  5-byte `WORLD_DATA::~WORLD_DATA` tail-jump to `IDF::~IDF`.
  `GetField` is an inline member using `m_scratch` + `a0` fallback.
- `TARGET_DEFAULT` is the 0x330-byte global UI block `Default`; all 181
  strings, 16 path/format globals and dead format constants are at reference
  addresses and match `datacmp` byte-for-byte by name.

## Remaining work for closure

Reccmp closure is not reached yet: the 3 raw-open rows in the table above.
They are compiler register/stack/x87 scheduling residues, not missing
bodies/statements/handlers; the target remains **IN PROGRESS** until those
rows are closed to 100.00%.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **2** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 2

Changed rows: `0x1000a41d` ___crtGetStringTypeA, `0x1000b4de` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_base.cpp`, `b_path.cpp`, `c_idf.cpp`, `f_target.cpp`, `g_ui.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-04: `TARGET::Realize` (`0x10004530`, `0x10004c55..0x10004c68`) clears 0x200 dwords = 0x800 bytes = first 4 of 5 `m_textBuffers`; replaced literal with `sizeof(m_textBuffers[0]) * TARGET_CLEARED_TEXT_BUFFER_COUNT` (same 0x800 clear; fifth buffer is always written before use in the fort branch).

## P5 named constants

- Touched files: `a_base.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (TARGET)

- Tree state: branch `main`, HEAD `c70accee`; style-audit edits unstaged, index untouched.
- Scanner before (`%TEMP%\opencode\style-audit-before-m4.json`): candidate=14, likely_exempt=34, approved_exception=0 (r6 9, r8 5).
- Scanner after (`%TEMP%\opencode\style-audit-after-m4.json`): candidate=1, likely_exempt=35, approved_exception=0 (r6 1, documented exception).
- Triaged: 13 fixed (r6 8, r8 5), 1 retained exception.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 0 | 0 | - | - |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 0 | 0 | - | - |
| 4 asm/intrinsics | 0 | 0 | - | - |
| 5 goto | 0 | 0 | - | - |
| 6 names | 9 | 9 | fixed 8: `SetupFace` parameters `u`/`v`/`a`/`b` -> `texU`/`texV`/`quadX`/`quadY` (`TARGET.h:59-60`, `a_base.cpp:53-54`; `x`/`y` remain coordinates); exception 1: `TARGET_MATRIX::m` conventional matrix field | `TEXTURED_FACE` roles §8.1/§8.13; `SetupFace` stays 100.00%; `TARGET.h:64`; `GAME_MATRIX::m[16]` `COMMON_H/game_vector.h:10`; `g_ui.cpp:16-40,137-138` |
| 7 byte-walking | 0 | 0 | - | - |
| 8 magic/capacity | 5 | 5 | fixed 5: matrix extent `TARGET_MATRIX_ELEMENT_COUNT 16` (`TARGET.h:64`), `m_iniDefault[0xD0]` -> `TARGET_INI_DEFAULT_CAPACITY 208` (`TARGET.h:101`), `m_tail[0x60]` -> layout placeholder `m_pad_2D0[0x60]` (`TARGET.h:103`, scanner `likely_exempt`), panel offsets `0x105`/`0x1FA` -> `TARGET_PANEL_WIDTH 256`+`TARGET_PANEL_MARGIN 5`, `TARGET_CENTER_PANEL_MARGIN 253 * 2` (`TARGET.h:37-39`, `f_target.cpp:148,157`) | layout/data unchanged; `b_path.cpp:119` default INI buffer; `Default` global block 0x330 bytes; reference `TARGET::Init` `lea ecx, [eax-1FAh]` at `0x10003c6f`; `TARGET::Init` stays 100.00% |

- Retained exception (documented in `docs/style-rules-audit.md` §8.21):
  - `TARGET.h:64` `TARGET_MATRIX::m[TARGET_MATRIX_ELEMENT_COUNT]` conventional 4x4 matrix field name `m` (same class as §8.1/§8.3/§8.7).
- New constants: `TARGET_PANEL_WIDTH 256`, `TARGET_PANEL_MARGIN 5`, `TARGET_CENTER_PANEL_MARGIN 253`, `TARGET_INI_DEFAULT_CAPACITY 208`, `TARGET_MATRIX_ELEMENT_COUNT 16` (`TARGET.h:37-41`).
- Renames: `SetupFace` parameters `u`/`v`/`a`/`b` -> `texU`/`texV`/`quadX`/`quadY`; `Default` tail `m_tail` -> `m_pad_2D0`.
- Original-engine bug references: none new. GOG patches: none.
- Cross-module checks: no TARGET header is included by an external module; only TARGET rebuilt.
- Mandatory checks:
  - `build.ps1 -Target TARGET`: accepted+analysis OK (`pwsh 7`).
  - `build_debug_vc6.py --target TARGET --skip-build`: `.text 0xb2f0` on both sides.
  - reccmp --nolib: 56/56 implemented, Accuracy/Progress 99.50% (pre-existing 3 open rows unchanged), all report rows equal baseline (0 row/matching/diff/recomp differences).
  - datacmp: 14 variables, 0 issues; verexp: empty; reccmp-vtable: 4/4 100%; annotations lint: clean; git diff --check: clean; pytest: 177 passed; EOL: C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new; the three pre-existing open rows are unchanged.

## Original bug fixes (2027-01-02)

- #41: verified target list setup never reads an unwritten slot; regression test captures QueryCollision filter for state bit 0 clear and set.
- #244: `GAME_VECTOR_COMPONENT_COUNT` (3) and `GAME_ENTITY_VALUE_COUNT` (6) constants added; all `GAME_ENTITY::SetValue` implementations reject out-of-range indices returning 0; `ENGINE_API_OBJECT::SetValue` bounds camera params.
- #358: FindShip -1 now uses empty ship type and zero cannon total instead of indexing m_ships[-1].
- #359: Init fails safely when ENGINE_CONFIG is null; goods loop advances record index when filename is missing instead of looping forever; constructor/destructor initialize/guard cleanup fields.
- #423: Realize checks GetEntity(hitId) before reading m_owner; UpdateGeometry returns early when GetCamera(0) is null.
- destructor already guards failed-init fields; regression test added (#424). `IDF` cleanup and `WORLD_DATA` loader bounds/fractional parsing covered by `group3_target_world_loaders_preserve_values_and_capacity` (firerange 12.5f, params/unk_54 zeroing, nation filename clear, map_cell 10/20/30, capacity bounds all seven loaders) (#62/#65/#313/#345/#420).
