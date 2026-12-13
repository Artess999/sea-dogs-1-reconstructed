# WS_HMENU — first round record

Status: **IN PROGRESS** (2026-12-13). 15 module functions, all implemented,
Accuracy **98.00%**, Progress **98.00%**; `datacmp` 0 issues (1 variable,
matched); both vtables 100; `verexp` empty; Rich set identical including
counts (`COMPILER-MATCH`). Ten functions and the tables are exact. Residues:
`Init` 0.8980, `ProcessMessage` 0.9030, `f4` 0.9444, `f5` 0.9630,
`Layout` 0.9911.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.00%**, Progress **98.00%**, Implemented 15/15 |
| `datacmp --all` | 0 issues, 1 variable (`g_rowHeight`, matched) |
| `verexp` | empty |
| `vtable` | 2 tables, both 100 |
| analysis `.text` | `0x5532` (reference `0x5522`; `f4` and `Layout` are the exact reference sizes, `ProcessMessage` +33 and `f5` +8, see residues) |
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
| 0x10001200 | `Init` (334 B) | `?Init@WS_HMENU@@UAEKPAX@Z` | 89.80 |
| 0x10001350 | `Realize` (22 B) | `?Realize@WS_HMENU@@UAEKK@Z` | 100 |
| 0x10001370 | draw, slot 4 (428 B) | `?f4@WS_HMENU@@UAEKKK@Z` | 94.44 |
| 0x10001520 | row layout (419 B) | `?Layout@WS_HMENU@@QAEXXZ` | 99.11 |
| 0x100016d0 | `ProcessMessage` (527 B) | `?ProcessMessage@WS_HMENU@@UAEKPAUMESSAGE@@@Z` | 90.30 |
| 0x10001900 | slot 5, mouse (601 B) | `?f5@WS_HMENU@@UAEKKKK@Z` | 96.30 |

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

1. **`Init` 0.8980.** Three scheduling clusters, no code difference: the
   `m_count = 0` store and the vtable load for the `v29` call are moved ahead of
   the `lea/push` of `&m_size` (reference keeps them inside the call setup);
   `fstp g_rowHeight` sits before the `0x21d0..0x94` stores instead of after
   them; the `fild [widget+0x1314]` for `m_height` is hoisted above the
   `m_api` reload, and `m_bg`/`m_flags` stores are before the `push`es of the
   `0x385` event instead of between them. Moving the `g_rowHeight` assignment
   below the store block measured 0.8615 — worse, so the current order stands.
2. **`ProcessMessage` 0.9030.** Our prologue pushes `esi`/`edi` at entry, the
   reference defers both until after the null check (`mov edx,eax; push esi;
   push edi`), so its early return needs no pops and the rest of the function
   sits four bytes higher. No statement differs after that; the switch table
   entries are identical modulo the shift. Declaring the text buffer at
   function scope, after the head copy, or inside the `0x388` case all measure
   the same 0.9030.
3. **`f4` 0.9444.** Only the `WS_QUAD::Setup` argument copy: the reference
   reads the four `box` dwords one at a time through `edx` after `sub esp,0x10`;
   ours hoists the first two loads above the `sub` and interleaves `ecx`/`edx`.
   No other instruction differs.
4. **`f5` 0.9630.** The move and down cases end `or ecx,-1` (index == count)
   without the compare; ours emits `cmp ecx,edi; jl +3` before it because VC6
   does not fold `if (index >= m_count)` after the loop. The up case folds the
   same normalization away in the reference by short-circuiting to the tail;
   writing its event inside the loop broke the direct jump and measured 0.7937,
   so the current in-loop form stands.
5. **`Layout` 0.9911.** One register choice: `mov ecx,[widget+0x1314]` against
   ours `mov eax,...` in the `flags & 4` branch.

## Missed-method audit (2026-12-13)

`python tools\recon\blindspots.py --module WS_HMENU`: `gap-unexplained: 1`
(0 with non-padding bytes), `0 strong` in the outside-IDA count (2 weak:
`0x100018e0`, the `ProcessMessage` switch table, and `0x10005db8`, a CRT
helper). `structure_audit.py` in the module range finds no `code` or
`unclassified` span and no strong structure-only start.
