# XWINDOWS - first pass record

Status: **IN PROGRESS** (2026-12-27). 38 module functions implemented and
matched (`Implemented 38/38`), Accuracy **98.420846%**, Progress **98.420846%**
(effective sum 37.399922 / 38; remaining raw rows are
`WS_BACKGROUND::QuadBand` 53.100775% and
`XWINDOWS::ProcessMessage(unsigned char *)` 86.891386%).
`datacmp --all` 0 issues (2 variables, all MATCH); `verexp` empty; all four
vtables 100%; Rich set identical including counts (`COMPILER-MATCH`); module
PE-range audit shows only data/padding, no strong missed start.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.420846%**, Progress **98.420846%**, Implemented **38 / 38** |
| `datacmp --all --verbose` | **2 variables, 0 issues** (all MATCH) |
| `verexp` | empty |
| `vtable` | 4 tables, **100%** (`WS_BACKGROUND` 0x10009098, `Entity` 0x100090bc, `WS_LIST` 0x100090ec, `XWINDOWS` 0x10009128) |
| accepted vs reference | `.text` `0x77b2` vs `0x7762`, `.rdata` `0x981` equal, `.data` `0xfe0` equal, `.reloc` `0x6a8` vs `0x6b2` |
| analysis sections | `.text` `0x77b2` (equals accepted), `.rdata` `0x9b1` (debug directory), `.data` `0xfe0`, `.reloc` `0x6a8` |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts (39 / 1 / 45 / 3 / **4** / 10 / 3), `COMPILER-MATCH`; 4 module TUs (`a_rect.cpp`, `b_background.cpp`, `c_list.cpp`, `d_manager.cpp`) |
| target flags | `/O2` plus `/Ow` (`tools/recon/targets.json` row `XWINDOWS`) |
| PE audit | `blindspots`: `gap-unexplained: 3 (1 with non-padding bytes)`, `0 strong`; `structure_audit`: module prefix 0x10001000..0x10003dd0 has only padding/data/jump-table spans; `structure_only_strong` in range none |

`/Ow` closed `WS_BACKGROUND::Init` (92.76 -> 100.00) and `WS_LIST::Init`
(91.33 -> 100.00 effective) and raised `QuadBand`/`WS_LIST::ProcessMessage`;
it is kept in `targets.json`.

## Inventory and catalogue

`ref_inventory --target XWINDOWS`: 165 bodies, **34 module / 127 library /
4 unknown**, export `0x10003860` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). The four
unknown rows are real module bodies reached only through the class vtable, not
through the export call graph:

- `0x10002840` (`WS_LIST::ProcessMessage(LPBYTE)`), `0x10002d60`
  (`WS_LIST::ProcessMessage(dword, dword, dword)`),
  `0x10003480` (`WS_LIST::UpdateHoverFace`) and `0x10003640`
  (`WS_LIST::LayoutArrows`).
- IDA's `0x10002d48` body spans the 20-byte byte-index table of
  `WS_LIST::ProcessMessage` and the real body at `0x10002d60`; the byte-index
  tables at `0x1000189c` (20 B) and `0x10002d48` (20 B), with jump tables at
  `0x10001878` (9 dwords) and `0x10002d24` (9 dwords), are documented as
  non-function data in the catalogue comment. The catalogue marks the real body
  at `0x10002d60` (same IDA trap as `WS_LIST`'s `0x10001db0`).

`ref_inventory --check-catalogue reccmp/annotations/XWINDOWS.cpp`: 34 module
bodies marked, no missing body; the 49 markers are 38 `FUNCTION` + 11
`LIBRARY`. The four jump tables (`0x10001878`, `0x10001b14`, `0x10001f6c`,
`0x10002d24`) are `reloc`-sourced weak structure starts, not methods.

## Rows

All rows not listed below are raw 100.00%:

| ref address | body | raw row |
|---|---|---:|
| 0x10001b40 | `WS_BACKGROUND::QuadBand` | 53.10 |
| 0x10003980 | `XWINDOWS::ProcessMessage` | 86.89 |

The other 36 module rows and the four vtables are raw 100:
`RECT_F::Offset`, `Floor`, `WS_BACKGROUND::WS_BACKGROUND`,
`Entity::ProcessMessage(unsigned long)`, `Entity::Realize`, `Entity::Init`,
`Entity::ProcessMessage(dword, dword, dword)` (the four Entity folded stubs),
`WS_BACKGROUND::Init`, `DrawBorders`, `DrawFrame`, `WS_BACKGROUND::Realize`,
`WS_BACKGROUND::ProcessMessage(unsigned char *)`, `Faces`, `QuadInit`,
`DrawQuads`, `WS_BACKGROUND::ProcessMessage(dword, dword, dword)`,
`WS_LIST::WS_LIST`, `WS_LIST` scalar deleting destructor, `WS_LIST::Init`,
`Draw`, `Realize`, `ProcessMessage(unsigned char *)`,
`ProcessMessage(dword, dword, dword)`,
`UpdateHoverFace`, `UpdateSelectedFace`,
`LayoutArrows`, `DrawArrows`,
`CreateEntity`, `Entity::scalar deleting destructor`, `XWINDOWS::Init`,
`Execute`, `ProcessMessage(dword, dword, dword)`, `Realize`, `RemoveItem`,
`CreateWidget`, and the four vtables (report row names; folded symbols in
`reccmp/annotations/XWINDOWS.cpp`).

## Object / contract facts

- `WS_BACKGROUND` declaration/layout/vtable and the 0x20-byte
  `TEXTURED_FACE` quad array are shared in `COMMON_H/ws_background_types.h` with the
  standalone module; the reference
  implementations differ: XWINDOWS handles only helpers 0x385..0x398 (8 cases)
  and has no font v16 load/font strings, while standalone WS_BACKGROUND handles
  11 cases through 0x39A and loads `fonts\_font12*`.
- `WS_BACKGROUND::Faces(dword a, float b)` reuses its second parameter as the
  computed height; VC6 spills it into the incoming argument slot `[esp+8]` with
  no stack frame. A local `float h` instead makes VC6 allocate a frame
  (`push ecx`) and leaves the row at 91.30%; the face assignments must stay in
  face order (0..5) for the reference scheduling/spill.
- `WS_BACKGROUND::QuadInit` matches 100% with `RECT_F base` zeroed through
  `memset(&base, 0, sizeof(base))`, then `base.right`/`base.bottom` set to
  0.25; the per-case `rect = base` copies keep the reference's three value
  registers (zero in esi, quarter in ebx/edi) and spilled `this`. The 12 tail
  stores are grouped as three `a` stores, three `b` stores, three `a`
  stores, three `b` stores to match the reference scheduling.
- `WS_BACKGROUND::ProcessMessage` matches 100% with `MESSAGE_HEAD msg`
  initialized before the cursor and `break` with a single post-switch
  `return 0`; per-case `return 0` prevented VC6's `esi`/`edi` shrink-wrap and
  reordered the head-copy loads.
- `WS_BACKGROUND` 0xA18 bytes (vtable 0x10009098): same field layout as the
  standalone WS_BACKGROUND widget (area +0xA0, three `TEXTURED_FACE[6]` boxes
  +0xB0/+0x170/+0x230, text +0x2F4, border +0x3F8, 48 `TEXTURED_FACE` +0x3FC,
  m_k +0x9FC, m_textOn +0xA00, m_flags +0xA04, m_altTexture +0xA08,
  m_current +0xA0C, m_enabled +0xA10, widget +0xA14).
- `WS_LIST` is module-local, not the standalone class: reference `new` sizes are
  0x5430 here vs 0x28434 in WS_LIST.dll (0x100 vs 0x800 rows, `m_bgChild`
  +0x542C vs `m_bg` +0x28250).
- `WS_LIST` 0x5430 bytes (vtable 0x100090ec): 0x100 rows, `m_items[0x100][0x40]`
  +0x22C, `m_rowRects[0x100]` +0x422C, scroll state +0x5410.., owned
  `WS_BACKGROUND *m_bgChild` at +0x542C. Its destructor deletes the child.
- `XWINDOWS` manager 0x890 bytes (vtable 0x10009128): `m_api` +0x84,
  `m_map[0x100]` +0x88 (id -> m_items index, -1 free), `m_items[0x100]` +0x488,
  `m_count` +0x888, unknown -1 at +0x88C.
- Shared base prefix `XW_WIDGET : public Entity` supplies the `m_id` +0x04,
  `m_unused08` +0x08, `m_visible` +0x0C fields without adding a vtable.
- `WS_LIST::Draw` quirk verified in reference: the selected branch has **no**
  final `v21(m_font, ...)` call, and the hover test is a separate `if` after
  the selected block (so selected rows fall through to `if (i == m_hover)
  ... else v21(m_fontDim, ...)`). This also made `Draw` 100%.
- `WS_LIST::ProcessMessage(dword, dword, dword)` forwards `VAPI_SEND_EVENT_FOR_REPLY_OF(...)`
  results through `m_bgChild->ProcessMessage((LPBYTE)ev)`; the local `dword ev`
  form scores best; nested form was lower (83.20). The function-scope `x/y` and
  `count/i` locals and `goto done` in cases 0x201/0x204 reproduce the reference
  stack slots and block layout (85.08 -> 91.90).
- Manager `ProcessMessage` message types: 0x0C remove by payload word 0,
  0x13 move-to-end, 0x21 create from string at message+0x14 (copied into
  `g_windowName`), default routes by `command` through `m_map/m_items` and
  returns the item's result. Created item `m_id` is its map slot after
  `CreateWidget` (which calls `Init` via vtable).
- `XWINDOWS::MoveItem` matches 100% with the validation carried by a local
  `bool valid` computed before a single `if (!valid) return 0;`: the
  `m_count > 0` term reproduces the reference's redundant `test edx,edx;
  jle` after the `m_count <= 1` early return, and the final simple `if`
  keeps the shared return-0 block before the reorder body. The loop and map
  updates are unchanged.

## Data annotations

The 4 background texture, 4 list texture, 2 widget-name strings and 9 format
strings are inline literals catalogued as `STRING` markers at their reference
addresses (0x1000A030..0x1000A0D8). Two `GLOBAL` variables remain and MATCH in
`datacmp`: pointer array `g_widgetNames` 0xA0C0 and `g_windowName`
(uninitialized char[260]) at 0xA984.. (source symbol lands at 0xA980; reference
0x1000A984 is inside the all-zero module bss range and compares equal).

The target flags are `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`: `/Od` clears the
default `/O2` `/Gf` string pooling while the following flags keep the `/O2`
optimizations. The reference `.data` string block keeps duplicates and source
order (`ws_background` immediately after the two-slot `g_widgetNames` table,
then `ws_list`), which `/Gf` pooling would reverse/reorder under COMDAT and
make `CreateWidget`'s table-end bound resolve to `"ws_list"` (matching
1.0 -> 0.9884). With `/Gf` off the natural literal table matches every row
unchanged (sum 41.3999216, `CreateWidget` 1.0, accepted `.rdata` size equal).

The accepted `.rdata` is 0x981 bytes, equal to the reference; module block at
0x10009098..0x1000914c has the same offsets, vtable slot structure and float
constants (`1.0f`, `0.5f`, `0.00390625f`; double `0.0027`, `10.0f`, `4.0f`,
`-0.0083333338f`, `2.0f`), with only relocated code addresses differing
because of the code layout. The analysis `.rdata` is +0x30 (debug directory).

## Residues (compiler tie-breaks, no missing work)

All residues below have every reference branch, call, field offset and
constant present; no reference body/case/statement is omitted. They differ
only by VC6 scheduling/register allocation/stack-slot choices.

1. **`WS_BACKGROUND::QuadBand` 53.10%** - all 8 bands, 3 face boxes, floor
   calls, Offset calls and 12 quad stores present. Best source form uses local
   `h2`, `float band_w = (float)m_width * m_k;` before `Faces(0, 0)`, inline
   `(float)m_width * m_k` in face3 and in the corner cases' floor/rect
   expressions (matches the reference's repeated width*k calculations across
   `_floor` calls), and the interleaved `m_quad[band * 6 + k]` tail; moving
   `band_w` before `Faces` raised the row from 51.16 to 53.10 (original tail
   53.10 vs grouped tail 53.00). Attempts this round: four loop width locals
   (`band_fw`, `band_w`, `band_h`, `band_fh`, `band_w2`, `band_h2`) in
   reference computation order 47.89 (grouped direct tail) / 48.85 (pointer
   tail), one width local everywhere 46.97, all-inline 48.65, no local h2
   45.47, long `h2` 53.10, direct grouped quad tail on the one-local form
   51.06, `int` loop index 53.10, field-assignment permutations 47.51-47.89,
   local width copies before `Faces` 53.00, all initialisers before `Faces`
   47.10, per-file `/Op` 35.16 (it also drops
   `DrawFrame`/`Faces`/`QuadInit`/`ProcessMessage(LPBYTE)` below 100, so the
   reference TU is not `/Op`).
   Frame analysis: the reference's 0x48 frame has 12 accessed 4-byte slots
   (face3 temporaries, `RECT_F bandRect`, six loop values) plus six dead 4-byte
   slots that C2 allocates at stack layout and then eliminates in a late pass;
   the three reference zero pairs before the pre-loop groups are dead
   zero-inits whose stores the reference compiler retained. Our source
   produces no dead slots (0x20/0x28 compact frame), so every stack
   displacement differs; the reference allocates the loop values as `ebx`
   index, `edi` zero, `ebp` band_fw, `edx`/`ecx`/`eax` width copies loaded at
   the loop header/back edge. All remaining differences are compiler
   allocation/spill tie-breaks; the statements are identical.
2. **`XWINDOWS::ProcessMessage` 86.89%** - all three switch cases
   (0x0C/0x13/0x21), default forwarding, create/copy/alloc and both -1
   returns present. The cursor advances through the payload (`++cursor.words`,
   giving the reference `lea edx,[+0x10]` / `add edx,4` access), the slot scan
   is the reference `while (slot < 0x100)` / `goto found` form with the
   loop-body `cmp [edx],-1` and `inc/add/cmp/jl` sequence matching, and the
   item/newItemIndex checks allocate `item` in `esi` and `newItemIndex` in `eax` with the
   item check preceding the count load. Initializing `int slot = 0;` before
   `long newItemIndex = m_count;` after the item check is what selects this
   reference allocation and check order (83.90 -> 86.89); moving the slot
   initialization after the newItemIndex check regresses to 79.40% and swaps the
   newItemIndex/item registers. Remaining differences are compiler tie-breaks:
   `edi` is saved globally rather than shrink-wrapped into case 0x21 (so head
   copies use `[esp+0xc]/[esp+0x14]` instead of `+8/+0x10`, all epilogues pop
   `edi` and branch displacements shift); `xor ecx,ecx` for `slot = 0` is
   scheduled before the `newItemIndex >= 0x100` compare instead of after its
   branch; and `push edx` for `CreateWidget` is scheduled after `sub edi,ecx`
   instead of before `repne scasb` in the inline `strcpy` block. Every
   reference branch, call, field offset and constant is present; checked many
   declaration/initialization orders, loop/condition forms
   (`while`/`for`/pointer/break/goto), pointer preinit and tail statement
   permutations (a preinit `int *map = m_map` shifts the scan pointer to
   `edi`, not the reference `edx`).
3. **`WS_LIST::ProcessMessage(dword, dword, dword)` closed raw 100 (2026-12-26).**
   The last register-allocation tie-break (the reference zero constant in
   `edx`, ours in `ecx`, and the operand coloring following it across seven
   hunks) closed by caching the event flag before the forwarded call:
   `dword inside = (dword)m_inside; ... g_l397, inside);`. The local candidate
   makes VC6 allocate the zero web in `edx` and keeps the forwarded call
   operands in the reference `ecx`/`ebx`/`edi` roles; all 557 instructions and
   operands now match raw. The function-scope `x/y`/`count/i` locals and
   `goto done` in cases 0x201/0x204 remain required for the reference stack
   slots and shared epilogue.
4. **`WS_LIST::Init` closed raw 100 (2026-12-26).** The last scheduling
   placement (`fmul qword ptr [0.0027]` before `mov edx,[ecx]` / `push edi`)
   closed by using the implicit double-to-float assignment
   `m_rowHeight = size[0] * 0.0027;` (same double multiply, same float store,
   matching the standalone `WS_LIST` module form); `/Ow` accounted for the
   rest.

## Audit evidence

- `blindspots.py --module XWINDOWS`: `gap-unexplained: 2 (0 with non-padding
  bytes)`, `0 strong`, 5 outside-IDA weak starts all jump-table targets in
  the module range. The two remaining rows are alignment padding before known
  starts (`0x10001876`, `0x10002161`); `0x1000189b` and `0x10002d45` are the
  last bytes of the jump-table entries immediately before the byte-index
  tables, not code.
- Coverage gap `0x10002d21..0x10003480` (AUDIT-GAPS-P0; documented in the
  catalogue comment at `0x10002d21`): 3 bytes `8d 49 00` padding
  `0x10002d21..0x10002d24`; 9-dword jump table `jpt_10002899`
  `0x10002d24..0x10002d48` (targets `0x100028e2`, `0x100029bf`, `0x10002c25`,
  `0x100028c2`, `0x10002ca7`, `0x10002927`, `0x1000299a`, `0x100028a0`,
  `0x10002d12`) for the 20-case switch at `0x10002893`/`0x10002899`; 20-byte
  byte-index table `0x10002d48..0x10002d5c`; 4 bytes `0x90` padding
  `0x10002d5c..0x10002d60`; then the annotated
  `WS_LIST::ProcessMessage(dword,dword,dword)` body `0x10002d60..0x10003472`
  (row 100%) and 14 bytes `0x90` padding to `0x10003480`. No missing body or
  table exists in the gap.
- `structure_audit.py --module XWINDOWS`, module prefix 0x10001000..0x10003dd0:
  spans are `padding` 0x10001876 (2 B), 0x10002d21 (3 B) and `unclassified`
  0x1000189b (1 B), 0x10002d45 (3 B); all other module-range bytes are
  instructions or referenced table/relocation data. No `code` span and no
  `strong` structure-only start in range; the outside-IDA weak starts are
  0x10001878, 0x10001b14, 0x10001f6c, 0x10002d24 (jump tables).
- `crt_check`/Rich: module objects 4 x 0x0b/8447, CRT objects 45+3 x 8168,
  LNK 0x04/8447, MASM 0x0e/7299, product 0x13/8034: `COMPILER-MATCH`.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: XWINDOWS: acc 98.42->98.41 (d=-0.01) rows=42->42 fc=38->38 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10002840 match WS_LIST::ProcessMessage(unsigned char *):1.0000->WS_LIST::ProcessMessage(unsigned char *):0.9950


## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **98.42%**, Progress **98.42%**, Implemented **38/38**; rows vs `baseline-batchG`: no score regression.
- `WS_LIST::ProcessMessage` restored by typed cursor pointer forms; row matches baseline.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_background.cpp`, `c_list.cpp`, `d_manager.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.


## P5 named constants

- Touched files: `XWINDOWS.h`, `b_background.cpp`, `c_list.cpp`.
- `XWINDOWS_CAPACITY` defines row capacity, `XWINDOWS_ITEM_TEXT_CAPACITY = 0x40`, map-cell capacity and widget-item capacity; `m_items` uses `[XWINDOWS_ROW_CAPACITY][XWINDOWS_ITEM_TEXT_CAPACITY]`, and `c_list.cpp` already uses `sizeof(m_items[0])` for text lengths without magic 0x40. J2 face/quad loops use `sizeof`.

## Style-rule audit (XWINDOWS)

- Tree state: branch `main`, HEAD `d16d90a1`; unstaged batch S-1 edits (SM-01).
- Scanner: `python tools\recon\style_rules_scan.py --module XWINDOWS --include-exempt --json %TEMP%\opencode\style-audit-after-s1.json`
- Summary: before candidate=10 (r6 10) -> after candidate=0; fixed 10, retained 0. Final global scan candidate 549; XWINDOWS candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5, 7-8 | 0 | 0 | - | - |
| 6 names | 10 | 10 | fixed 10 | `XWINDOWS/b_background.cpp:288-301` `w` -> `areaWidth`; `:398-424` `h2` -> `fontSpan`; `:511-548` DrawQuads locals -> `zFuncStatus/zFuncValue`, `alphaResult/alphaSavedValue`, `textureAddressStatus/textureAddressSaved`, `minFilterResult/minFilterState`, `textureMagStateResult/magOldValue` (C1XX buckets preserved); `COMMON_H/service.h` render-state IDs; §8.26 |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `XWINDOWS.h`/`ws_background_types.h` unchanged; `XWINDOWS.h` included only by XWINDOWS sources; only XWINDOWS rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x77b2` bytes on both sides.
  - reccmp --nolib: 38/38 implemented, Accuracy/Progress 98.42% (equal baseline; `WS_BACKGROUND::QuadBand` 53.10%, `XWINDOWS::ProcessMessage(unsigned char *)` 86.89% residues unchanged); canonical JSON matches baseline semantically.
  - datacmp: 2 variables / 0 issues; verexp: empty; reccmp-vtable: 4/4 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing residues unchanged; no open questions.


## Develop cleanup (2027-01-02)

- Opaque fields became `unk_25C`/`unk_88C`; screen-size pair locals use `XWINDOWS_SCREEN_SIZE_COMPONENT_COUNT`; `XWINDOWS` rebuilds clean.

## Original bug fixes (2027-01-02)

- #111: negative signed payload lengths are clamped to zero before all memcpy/strncpy paths; HMENU/VCHECK/VRADIO existing CopyMessageText/clamp paths verified with negative tests.
- #225: MoveItem updates m_map[item->m_id] after shifting instead of the shifted next element's map entry.
- #226: bounded g_windowName copy with strncpy and explicit terminator.
- #476: local WS_LIST NOTIFY_ACTION requires m_selected in [0, m_count) before indexing text.
- #477: local WS_BACKGROUND/WS_LIST constructors and Init initialize flags, hover/visibleRows, rects, faces and render-state fields.
- #478: CreateWidget checks widget Init result and deletes it on failure; local WS_LIST Init checks new/Init result of m_bgChild.
