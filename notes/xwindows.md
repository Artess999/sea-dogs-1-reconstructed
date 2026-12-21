# XWINDOWS - first pass record

Status: **IN PROGRESS** (2026-12-17). 38 module functions implemented and
matched (`Implemented 38/38`), Accuracy **95.49%**, Progress **95.49%**
(effective sum 36.286 / 38; `WS_LIST::Init` is raw 99.49, effective 100).
`datacmp --all` 0 issues (21 variables, all MATCH); `verexp` empty; all four
vtables 100%; Rich set identical including counts (`COMPILER-MATCH`); module
PE-range audit shows only data/padding, no strong missed start.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **95.49%**, Progress **95.49%**, Implemented **38 / 38** |
| `datacmp --all --verbose` | **21 variables, 0 issues** (all MATCH) |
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

`ref_inventory --target XWINDOWS`: 167 bodies, **34 module / 127 library /
6 unknown**, export `0x10003860` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). The six
unknown rows are:

- `0x1000189c` (20 B) and `0x10002d48` (20 B): the byte-index switch tables
  of `WS_BACKGROUND::ProcessMessage` and `WS_LIST::ProcessMessage`; not
  functions. Their jump tables are at `0x10001878` (9 dwords) and
  `0x10002d24` (9 dwords).
- `0x10002840` (`WS_LIST::ProcessMessage`), `0x10002d60` (`WS_LIST::f5`),
  `0x10003480` (`WS_LIST::UpdateHoverFace`) and `0x10003640`
  (`WS_LIST::LayoutArrows`): real module bodies reached only through the
  class vtable, not through the export call graph.
- IDA's `0x10002d48` 1834-byte body spans the table and the real `f5` body at
  `0x10002d60`; the catalogue marks the real body at `0x10002d60` (same IDA
  trap as `WS_LIST`'s `0x10001db0`).

`ref_inventory --check-catalogue reccmp/annotations/XWINDOWS.cpp`: 34 module
bodies marked, no missing body; the 49 markers are 38 `FUNCTION` + 11
`LIBRARY`. The four jump tables (`0x10001878`, `0x10001b14`, `0x10001f6c`,
`0x10002d24`) are `reloc`-sourced weak structure starts, not methods.

## Rows

All rows not listed below are raw 100.00%:

| ref address | body | raw row |
|---|---|---:|
| 0x100016b0 | `WS_BACKGROUND::ProcessMessage` | 94.43 |
| 0x100018b0 | `WS_BACKGROUND::Faces` | 91.30 |
| 0x10001930 | `WS_BACKGROUND::QuadInit` | 64.03 |
| 0x10001b40 | `WS_BACKGROUND::QuadBand` | 51.35 |
| 0x100021b0 | `WS_LIST::Init` | 99.49 (effective 100.00, one scheduling op) |
| 0x10002840 | `WS_LIST::ProcessMessage` | 92.48 |
| 0x10002d60 | `WS_LIST::f5` | 85.08 |
| 0x10003980 | `XWINDOWS::ProcessMessage` | 64.23 |
| 0x10003c10 | `XWINDOWS::MoveItem` | 85.71 |

The other 29 module/vtable rows are raw 100: `RECT_F::Offset`, `Floor`,
`WS_BACKGROUND::WS_BACKGROUND`, the Entity folded stubs (4), `WS_BACKGROUND::Init`,
`DrawBorders`, `DrawFrame`, `f4`, `DrawQuads`, `f5`, `WS_LIST::WS_LIST`, scalar
deleting destructor, `Draw`, `f4`, `UpdateHoverFace`, `UpdateSelectedFace`,
`LayoutArrows`, `DrawArrows`, `CreateEntity`, Entity/XWINDOWS scalar deleting
destructor, `XWINDOWS::Init`, `Realize`, `f5`, `f4`, `RemoveItem`,
`CreateWidget`, and the four vtables.

## Object / contract facts

- `WS_BACKGROUND` declaration/layout/vtable and the 0x20-byte
  `WS_BACKGROUND_QUAD` are shared in `COMMON_H/ws_background_types.h` with the
  standalone module; the reference
  implementations differ: XWINDOWS handles only helpers 0x385..0x398 (8 cases)
  and has no font v16 load/font strings, while standalone WS_BACKGROUND handles
  11 cases through 0x39A and loads `fonts\_font12*`.
- `WS_BACKGROUND` 0xA18 bytes (vtable 0x10009098): same field layout as the
  standalone WS_BACKGROUND widget (area +0xA0, three `TEXTURED_FACE[6]` boxes
  +0xB0/+0x170/+0x230, text +0x2F4, border +0x3F8, 48 `WS_BACKGROUND_QUAD` +0x3FC,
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
- `WS_LIST::PostMessage`/f5 forward `VAPI_SEND_EVENT_FOR_REPLY_OF(...)` results directly
  to `m_bgChild->ProcessMessage((MESSAGE *)...)`; local `dword ev` form scores
  best for `ProcessMessage`; nested form raised f5 lower (83.20).
- Manager `ProcessMessage` message types: 0x0C remove by payload word 0,
  0x13 move-to-end, 0x21 create from string at message+0x14 (copied into
  `g_windowName`), default routes by `command` through `m_map/m_items` and
  returns the item's result. Created item `m_id` is its map slot after
  `CreateWidget` (which calls `Init` via vtable).
- `XWINDOWS::MoveItem` reference has an unreachable `test edx,edx; jle
  return 0` after `cmp edx,1; jg` (count <=1 already returned 1) and places
  its shared return-0 block before the body; ours keeps the same real logic
  (returns 1 for count <=1, including 0).

## Data annotations

`.data` at 0x1000a030..0x1000a0e4 is byte-identical to the reference on the
accepted build; all 21 annotated variables MATCH in `datacmp`:

- 4 background texture strings at 0xA030..0xA064 (`sle\tan105.tf`,
  `cloud843.tf`, `gold429.tf`, `sle\border.tf`);
- 4 list textures at 0xA068..0xA09C (`sline.tf`, `sline_gray.tf`,
  `arrow_up.tf`, `arrow_dn.tf`);
- 9 format strings at 0xA09C..0xA0C0 (`l`,`l`,`lls`,`s`,`s`,`lls`,`l`,`lls`,`l`);
- pointer array `g_widgetNames` 0xA0C0, `ws_background` 0xA0C8, `ws_list`
  0xA0D8;
- `g_windowName` (uninitialized char[260]) at 0xA984.. source symbol lands at
  0xA980; reference 0x1000A984 is inside the all-zero module bss range and
  compares equal (datacmp MATCH).

The accepted `.rdata` is 0x981 bytes, equal to the reference; module block at
0x10009098..0x1000914c has the same offsets, vtable slot structure and float
constants (`1.0f`, `0.5f`, `0.00390625f`; double `0.0027`, `10.0f`, `4.0f`,
`-0.0083333338f`, `2.0f`), with only relocated code addresses differing
because of the code layout. The analysis `.rdata` is +0x30 (debug directory).

## Residues (compiler tie-breaks, no missing work)

All residues below have every reference branch, call, field offset and
constant present; no reference body/case/statement is omitted. They differ
only by VC6 scheduling/register allocation/stack-slot choices.

1. **`WS_BACKGROUND::QuadBand` 51.35%** - all 8 bands, 3 face boxes, floor
   calls, Offset calls and 12 quad stores present. Best source form uses local
   `h2`, local `band_w` for face3/rect fields and inline
   `(float)m_width * m_k` inside the case floor expressions (matches the
   reference's repeated width*k calculations across `_floor` calls); attempts:
   local band_w everywhere 46.97, all-inline 48.65, no local h2 45.47.
   Remaining: reference frame 0x48 spills more expression temporaries and
   chooses different x87/GPR slots; ours 0x20-era frame and 12 more
   fst/fstp/add instructions, 23 fewer movs in the normalized multiset; all
   correspond to the same statements.
2. **`WS_BACKGROUND::QuadInit` 64.03%** - all 8 cases/Offset values and 48-quad
   init present. Best source form is a `RECT_F base = {0, 0.25, 0.25, 0}`
   copied into `rect = base` per case, giving the reference's per-case stores
   and shared Offset/q-store tails; all-inline initializer was 42.06, per-case
   literal macro 13.90, base outside loop 39.51. Remaining: reference keeps
   zero/quarter in three registers (esi/ebx/edi) and spills `this` to the
   frame; ours uses four base-field registers (esi/ebx/edi/ebp), one extra
   frame slot and stack reloads in the shared q-store tail. Same 12 q stores
   and 8 switch cases.
3. **`XWINDOWS::ProcessMessage` 64.23%** - all three switch cases
   (0x0C/0x13/0x21), default forwarding, create/copy/alloc and both -1
   returns present. Remaining: prologue saves `edi` globally instead of
   shrink-wrapping it into case 0x21; message pointer is `ecx` instead of the
   reference `esi`; payload pointer is recomputed from message instead of
   kept in `edx`; our loop-bound `if (slot >= 0x100)` emits one extra
   `cmp/jl` after the slot scan. Tried head-first/arg-first, local `result`
   vs direct `m_count`, nested vs local `ev`, and three slot-loop shapes;
   none removed the register-allocation cascade cleanly. Every case and
   return value matches the reference logic.
4. **`WS_LIST::f5` 85.08%** - exactly the same 543 instructions and mnemonic
   multiset as the reference (no missing/extra instruction); only register
   roles differ (reference keeps zero in `edx`, ours in `ecx`, and the entire
   function's operand coloring follows that). Pure compiler allocation
   tie-break.
5. **`XWINDOWS::MoveItem` 85.71%** - same loop/map-update code; reference has
   the dead `test edx,edx; jle return0` pair after `cmp edx,1; jg` and lays
   its return-0 block before the body; ours puts the shared return-0 block
   after the success return and omits the unreachable test. No semantic
   difference (the dead branch is unreachable for count > 1).
6. **`WS_LIST::ProcessMessage` 92.48%** - all 8 handled types and event
   forwarding present; remaining is the tail-merge/scheduling of the
   0x398/0x385 event-ret blocks (reference shares the `push eax; call
   eventRet; push result; child->ProcessMessage; return 0` tail) and store
   ordering inside the 0x387 layout block. Nested event call source form
   scored lower (80.97); local `dword ev` kept.
7. **`WS_BACKGROUND::Faces` 91.30%** - same 24-instruction body; reference
   spills `h` to the incoming `arg_4` stack slot and copies `m_face[5].b`
   with an integer `mov`, ours keeps `h` in x87 and uses `fst`. Same 6 face
   stores and two scales; pure schedule/stack-slot tie-break.
8. **`WS_BACKGROUND::ProcessMessage` 94.43%** - all 8 cases (0x385, 0x386,
   0x387, 0x388, 0x38A, 0x38C, 0x397, 0x398), switch table bytes and jump
   table entries match; the only remaining difference is the prologue
   shrink-wrap (reference pushes `esi`/`edi` after the NULL check, ours
   before) and the four head-copy load order instructions. Same 157
   instructions otherwise.
9. **`WS_LIST::Init` 99.49% raw / 100 effective** - one scheduler placement
   (`mov [m_fontDim],1` / call ordering); `/Ow` accounted for the rest.

## Audit evidence

- `blindspots.py --module XWINDOWS`: `gap-unexplained: 3 (1 with non-padding
  bytes)`, `0 strong`, 5 outside-IDA weak starts all jump-table targets in
  the module range. The 3 unexplained spans are the table/padding tails at
  0x10001876/0x1000189b/0x10002d21/0x10002d45 (0x1000189b and 0x10002d45 are
  the last bytes of the jump-table entries immediately before the byte-index
  tables; not code).
- `structure_audit.py --module XWINDOWS`, module prefix 0x10001000..0x10003dd0:
  spans are `padding` 0x10001876 (2 B), 0x10002d21 (3 B) and `unclassified`
  0x1000189b (1 B), 0x10002d45 (3 B); all other module-range bytes are
  instructions or referenced table/relocation data. No `code` span and no
  `strong` structure-only start in range; the outside-IDA weak starts are
  0x10001878, 0x10001b14, 0x10001f6c, 0x10002d24 (jump tables).
- `crt_check`/Rich: module objects 4 x 0x0b/8447, CRT objects 45+3 x 8168,
  LNK 0x04/8447, MASM 0x0e/7299, product 0x13/8034: `COMPILER-MATCH`.
