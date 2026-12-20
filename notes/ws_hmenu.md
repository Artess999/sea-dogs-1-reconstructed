# WS_HMENU — first round record

Status: **IN PROGRESS** (2026-12-17). 15 module functions, all implemented,
Accuracy **99.63%**, Progress **99.63%**; `datacmp` 0 issues (1 variable,
matched); both vtables 100; `verexp` empty; Rich set identical including
counts (`COMPILER-MATCH`). The target row carries `/Ow`, which closed `Init`
(89.80 -> 100), `Layout` (99.11 -> 100), `f5` (96.30 -> 100) and
`ProcessMessage` (93.33 -> 100). The sole residue is `f4` 0.9444.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.63%**, Progress **99.63%**, Implemented 15/15 |
| `datacmp --all` | 0 issues, 1 variable (`g_rowHeight`, matched) |
| `verexp` | empty |
| `vtable` | 2 tables, both 100 |
| analysis `.text` | `0x5522`, equal to the reference (`ProcessMessage` and `f5` are exact; `f4` remains the sole residue) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`; Rich identical including counts (40 / 1 / 45 / 3 / **2** / 9 / 5) |

## Inventory and one IDA trap

`ref_inventory.py` reports 141 bodies, **15 module / 126 library / 0 unknown**;
export `0x10001050`. The module set is the export, two destructors, the folded
Entity base bodies, the six-vertex box builder, `Init`, `Realize`, the two
handlers, the row layout and the process handler:

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `RECT_F::Floor` | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001050 | `CreateEntity` (`new 0x2204`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001080 | six-vertex box builder (207 B) | `?Setup@WS_QUAD@@QAEXURECT_F@@@Z` | 100 |
| 0x10001150 | deleting destructor, releases `m_bg` | `??_EWS_HMENU@@UAEPAXI@Z` | 100 |
| 0x100011a0 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x100011b0 | `xor eax,eax; ret 8` | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x100011c0 | `xor eax,eax; ret 4` (ICF) | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x100011d0 | `xor eax,eax; ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100011e0 | base deleting destructor (32 B) | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001200 | `Init` (334 B) | `?Init@WS_HMENU@@UAEKPAX@Z` | 100 |
| 0x10001350 | `Realize` (22 B) | `?Realize@WS_HMENU@@UAEKK@Z` | 100 |
| 0x10001370 | draw, slot 4 (428 B) | `?f4@WS_HMENU@@UAEKKK@Z` | 94.44 |
| 0x10001520 | row layout (419 B) | `?Layout@WS_HMENU@@QAEXXZ` | 100 |
| 0x100016d0 | `ProcessMessage` (527 B) | `?ProcessMessage@WS_HMENU@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001900 | slot 5, mouse (601 B) | `?f5@WS_HMENU@@UAEKKKK@Z` | 100 |

The derived vtable at `0x100070a0` is nine entries; `0x100070c4` (exactly
`+0x24`) is the Entity base table behind it, the same adjacency the vertical
menu has. IDA reads the pair as one 18-entry array — do not catalogue it that
way: `reccmp-vtable` finds both only because the markers name the tables.

`structure_audit` reports one structure-only start outside IDA inside this
module: **`0x100018e0`**. It is not a function — it is the seven-dword switch
table of `ProcessMessage` (cases `0x385..0x38B`, defaults at `0x100018d1`), the
same trap `WS_VMENU` and `WS_BACKGROUND` document. `structure_only_strong` in
the module range is empty and no span of class `code`/`unclassified` lies in
`0x10001000..0x10001b60`.

## Quad type

The local `WS_QUAD` is a 0xC0-byte six-face box (`TEXTURED_FACE face[6]`)
with `Setup(RECT_F)`; it is unrelated to the 0x20-byte `WS_QUAD`/
`WS_BACKGROUND_QUAD` vertex used by WS_BACKGROUND/XWINDOWS, so it stays local.

## What WS_HMENU is

A horizontal menu bar, unlike every vertical WS control so far. Object
**0x2204**, two translation units (`0x0b/8447` module objects x2), `RECT_F.cpp`
carrying only `Floor`.

- **32 caption rows** of `0x108` bytes at `+0x98`: `char text[0x100]`, the
  screen `x` at `+0x100`, the measured caption width at `+0x104`. `Init` zeroes
  all `0x2100` bytes; `0x38B` `strncpy`s a new caption and stops at 32.
- The rectangle arrives with the **`0x387`** message as four floats (a
  `RECT_F`: left, right, bottom, top), scaled by the screen size from `vapi
  0x74` (`v29`) and floored with `RECT_F::Floor`. `0x21d4` is the "ready" gate
  the draw and mouse handlers test.
- `Layout` (`0x10001520`) turns the rectangle into row origins and a normalised
  clip: each row x accumulates `width + 8.0`, the y inset is `0.8989`-style
  centre offsets only when the flags ask for it, and the normalized clip goes
  back out with a second `0x387` command. The two double constants in `.rdata`
  are `0.0027` and `4.0` (`dbl_10007108`, `dbl_10007100`), and `0.0`
  (`dbl_100070f8`) is the no-centering addend.
- The **six-vertex box builder** at `0x10001080` is not a constructor: it
  returns `void` and VC6 emits it without the `eax = this` a constructor gets.
  It takes the row rectangle **by value** as a `RECT_F` (the caller copies the
  four floats with `sub esp,0x10` + `mov`, not with four `push`es), zeroes the
  0xC0 bytes, and fills six `WS_FACE` vertices with the vertical menu's u/v,
  colour and a/b pattern. DrawList hands `face[0]` and `face[3]` to `service
  v12` as two triangles.
- **Slot 3 is `Realize`**, not a `DrawList` call: the reference's 22-byte body
  only calls `GetCursorPos` and returns 0. Slot 4 (ret 8) draws, slot 5 (ret
  0xC) is the pointer, slot 6 (ret 4) is `ProcessMessage`.
- `ProcessMessage` answers five types: `0x385` (flags + event), `0x387`
  (rectangle + layout + floor + ready), `0x388` (caption text + event + flag
  bit 4), `0x38A` (target/handle), `0x38B` (add row). `0x386` and `0x389` fall
  into the switch default. The emission order is `0x38A, 0x385, 0x387, 0x388,
  0x38B`; `0x38A` returns without a layout, `0x38B`/`0x385`/`0x388` call
  `Layout`, and `0x387` calls it before `Floor`.
- `0x385` is sent with id **-1** (a literal), while the `0x38D` release event
  uses `m_id` from `+0x4`.
- Slot 5 hit-tests with `GetCursorPos` (screen coordinates, not `lparam`) in
  three copies: `< row.x` / `> row.x + width` / `< m_top` / `> m_top + m_height`
  are the four rejects. Move tracks `m_current`, button-down arms
  `m_pressed`/`m_inside` only on the current row, button-up sends
  `0x38D(m_target, m_id, "l", index)` to `m_handle`. The two flags live at
  `+0x21c8` (pressed) and `+0x21cc` (inside).
- `Init` caches `g_rowHeight = size[0] * 0.00125` into a module static
  (`0x10008904`), creates the background with `v35("ws_background", 0x40, 0)`,
  sends `0x385` with `"l", 0`, loads `"sline.tf"` and calls `v62(1, m_id, 0)`.
  The destructor releases the background through the cdecl `0xB4` entry
  (`0x0C, 0, m_bg, 0`) when `m_bg > 0`.

## Residues

1. **`ProcessMessage` exact (100, 2026-12-17).** The reference defers the
   `push esi`/`push edi` saves until after the null check (`mov edx,eax; push
   esi; push edi`), so its early return needs no pops and the body sits four
   bytes lower than our old version. Writing every switch arm as
   `return 0;` kept multiple return blocks and made VC6 save both registers in
   the prologue; using **`break;` in all five cases with the single final
   `return 0;` after the switch** restored the shrink-wrapped saves and makes
   all 156 instructions (527 B) exact, including the jump table. The null
   check, head/cursor declarations and `char text[0x104]` scoping are
   unchanged; this is the same prologue-shrink-wrap mechanism `notes/touch.md`
   records.
2. **`f4` 0.9444 - compiler scheduling tie-break.** Only the `WS_QUAD::Setup`
   argument copy (7 instructions of 126) differs: the reference loads the first
   `box` dword through `edx`, does `sub esp, 0x10`, `mov eax, esp`, then
   `lea ecx, [esp+0x44]` (the quad `this` pointer) before storing, and copies
   the remaining three dwords sequentially through `edx`. Ours hoists the
   first two loads above `sub` (`ecx` and `edx`), then interleaves `ecx`/`edx`
   and puts `lea ecx` after the stores. No other instruction differs; frame,
   stack slots, call target, callee and all `WS_QUAD::Setup` body are exact.
   Tried without effect (all canonicalize to the same 126-instruction body):
   declaring `box`/`quad`/`old`/`state`/`style`/`i` at function/loop/inner
   scopes in every order, `RECT_F` copy-init/temp copy/copy-assign through a
   local, pointer/reference aliases for `box` and `quad`, parenthesized/member
   pointer call syntax, `const`/C++ cast forms, `RECT_F` brace init, swapping
   equivalent `box.left`/`box.right`/`box.top`/`box.bottom` FPU expression
   orderings (only the current ordering preserves the reference's pre-call
   instructions), local/linear loop condition forms, and toolchain flag
   variations (`/Oa`, `/Ob0`-`/Ob2`, `/G2`-`/G6`, `/Gs`, `/Gy`, `/Gf`, `/Ox`,
   `/O1`, `/Os`, `/Ot-`, `/Oi-`, `/Oy-`, `/Og-`, `/GR-`, `/Zp`, `/Zi`).
   Both `WS_HMENU::f4` and `WS_BUTTON::f4` show the same local-struct `this` +
   by-value `RECT_F` call copy schedule, while `WS_PROGRESS::Draw` (a member
   call on a `this` already resident in `ebx`, with an extra pointer argument)
   matches its reference copy shape; this is VC6's register allocation across
   the `sub esp` split, not a statement or type difference in the function.
   Compiler-source trace (`D:\msvc6-research\MSVC6-decomp`): the aggregate
   argument becomes an IL `0x16a` block-copy (`reader_read_argument.c`),
   lowered by `emit_string_block_op.c`/`emit_unrolled_move_step.c` into four
   load/store pairs with four fresh temps; the member `this` copy is `0x15a`
   from `reader_read_call.c` and the call argument cell is merged before the
   callee cell, so the block-copy precedes the `this` temp. `local_color_registers.c`
   / `select_local_register.c` rotate `ecx`/`edx` (`g_local_rotation_cursor`);
   the reference's `ecx` reservation is what forces all four temps to `edx`.
   The schedulers (`c2/sched/schedule_instructions.c`, `sched_list_schedule.c`)
   only reorder after that. Also checked: RTM front-end (8168) gives the same
   `0.9444` copy schedule; renaming params/locals (name-hash local order) has no
   effect; `/Bk` keeps the C1XX IL temp files (`ex`/`gl`/`in`/`sy`) for inspection.
3. **`f5` exact (100, 2026-12-17).** The move (0x200) and down (0x201) cases
   use a bounded `for (;;)` search: check `index >= m_count` at the top (set
   `index = -1` and break), then test the row box, otherwise `++index`. That
   emits the reference's `or ecx,-1` only on the loop-exhausted path and lets
   the hit branch jump straight to the shared tail, removing the extra
   `cmp ecx,edi; jl` that the post-loop `if (index >= m_count)` form produced.
   The up (0x202) case is unchanged and still matches its in-loop event form.

## Missed-method audit (2026-12-13)

`python tools\recon\blindspots.py --module WS_HMENU`: `gap-unexplained: 1`
(0 with non-padding bytes), `0 strong` in the outside-IDA count (2 weak:
`0x100018e0`, the `ProcessMessage` switch table, and `0x10005db8`, a CRT
helper). `structure_audit.py` in the module range finds no `code` or
`unclassified` span and no strong structure-only start.
