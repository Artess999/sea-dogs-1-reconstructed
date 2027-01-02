# WS_HMENU — module record

Status: **CLOSED** (2026-12-22). 15 module functions, all implemented,
Accuracy **100.00%**, Progress **100.00%**, Implemented 15/15; `datacmp` 0
issues (1 variable, matched); both vtables 100; `verexp` empty; Rich set
identical including counts (`COMPILER-MATCH`). The target row carries `/Ow`.
The final row `Realize` (draw, 0x10001370) closed by restoring the box builder
as the free `__fastcall SetBox(RECT_F, WS_BOX *)` helper and calling it as
`SetBox(box, &quad)`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 15/15 |
| `datacmp --all` | 0 issues, 1 variable (`g_rowHeight`, matched) |
| `verexp` | empty |
| `vtable` | 2 tables, both 100 |
| analysis `.text` | `0x5522`, equal to the reference (all rows exact) |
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
| 0x10001080 | six-vertex box builder (207 B) | `?SetBox@@YIXURECT_F@@PAUWS_BOX@@@Z` | 100 |
| 0x10001150 | deleting destructor, releases `m_bg` | `??_EWS_HMENU@@UAEPAXI@Z` | 100 |
| 0x100011a0 | `Entity::Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x100011b0 | `Entity::Realize` (`xor eax,eax; ret 8`) | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x100011c0 | `Entity::ProcessMessage(unsigned char *)` (`xor eax,eax; ret 4`, ICF) | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x100011d0 | `Entity::ProcessMessage(dword,dword,dword)` (`xor eax,eax; ret 0Ch`) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x100011e0 | `Entity` scalar deleting destructor (32 B) | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001200 | `Init` (334 B) | `?Init@WS_HMENU@@UAEHPAX@Z` | 100 |
| 0x10001350 | `Execute` (22 B) | `?Execute@WS_HMENU@@UAEJK@Z` | 100 |
| 0x10001370 | draw, slot 4 (428 B) | `?Realize@WS_HMENU@@UAEJKJ@Z` | 100 |
| 0x10001520 | row layout (419 B) | `?Layout@WS_HMENU@@QAEXXZ` | 100 |
| 0x100016d0 | `ProcessMessage(unsigned char *)` (527 B) | `?ProcessMessage@WS_HMENU@@UAEJPAE@Z` | 100 |
| 0x10001900 | slot 5 mouse `ProcessMessage(dword,dword,dword)` (601 B) | `?ProcessMessage@WS_HMENU@@UAEJKKK@Z` | 100 |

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

The shared `WS_BOX` in `COMMON_H/face.h` is a plain 0xC0-byte six-face box
(`TEXTURED_FACE face[6]`); each WS module builds it with its own free helper
(WS_BUTTON and WS_HMENU `__fastcall SetBox(RECT_F, WS_BOX *)`, WS_PROGRESS and
WS_SLIDER `BuildBox`). It is unrelated to the 0x20-byte `TEXTURED_FACE`
vertex used by WS_BACKGROUND/XWINDOWS.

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
- The **six-vertex box builder** at `0x10001080` is a free
  `void __fastcall SetBox(RECT_F rect, WS_BOX *box)`: the `RECT_F` is passed
  **by value** on the stack and the box pointer arrives in `ecx` (the same
  calling shape and byte-for-byte body as WS_BUTTON's `SetBox`, `ret 0x10`).
  It zeroes the 0xC0 bytes and fills six `FACE` vertices with the vertical
  menu's u/v, colour and a/b pattern. DrawList hands `face[0]` and `face[3]` to
  `service v12` as two triangles.
- **Slot 3 is `Execute`**, not a `DrawList` call: the reference's 22-byte body
  only calls `GetCursorPos` and returns 0. Slot 4 is `Realize` (ret 8, draws),
  slot 5 (ret 0xC) is `ProcessMessage(dword,dword,dword)`, slot 6 (ret 4) is
  `ProcessMessage(unsigned char *)`.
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

## Closure evidence

No open residues: all 15 module rows are exact (100.00%) and the module is
CLOSED.

- **`Realize` 0.9444 -> 100 (2026-12-22).** The seven-instruction difference was
  the aggregate-argument copy around the box builder call: the reference pins
  `ecx` to the box pointer from `lea ecx,[esp+0x44]` before the copy and uses
  `edx` for all four `RECT_F` dwords, while the member form evaluated the
  explicit argument copy first (alternating `ecx`/`edx` temps and placing the
  `lea ecx` after the stores). The box builder is not a `WS_BOX` member: it is
  the module's free `void __fastcall SetBox(RECT_F rect, WS_BOX *box)`, whose
  ABI is identical (rectangle by value on the stack, box pointer in `ecx`,
  `ret 0x10`) and whose body is byte-for-byte the WS_BUTTON `SetBox` body.
  Calling `SetBox(box, &quad)` makes VC6 evaluate the register argument `&quad`
  first and reserve `ecx` across the 16-byte copy, reproducing the entire
  126-instruction `Realize` body exactly (the companion `ProcessMessage` and
  slot-5 `ProcessMessage(dword,dword,dword)` rows were already exact; their
  old residue notes are superseded).
- `ProcessMessage(unsigned char *)` keeps the shrink-wrapped saves via `break;` in all five
  cases with one `return 0;` after the switch; `ProcessMessage(dword,dword,dword)`
  (slot 5) keeps the bounded `for (;;)`
  hit-test that sets `index = -1` only on loop exhaustion.

## Missed-method audit (2026-12-13)

`python tools\recon\blindspots.py --module WS_HMENU`: `gap-unexplained: 1`
(0 with non-padding bytes), `0 strong` in the outside-IDA count (2 weak:
`0x100018e0`, the `ProcessMessage` switch table, and `0x10005db8`, a CRT
helper). `structure_audit.py` in the module range finds no `code` or
`unclassified` span and no strong structure-only start.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `WS_HMENU.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (WS_HMENU)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-08).
- Scanner: `python tools\recon\style_rules_scan.py --module WS_HMENU --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=1 (r8 1) -> after candidate=0; fixed 1, retained documented exceptions 0. Final global scan candidate 413; WS_HMENU candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-7 | 0 | 0 | - | - |
| 8 magic/capacity | 1 | 1 | fixed 1 | `WS_HMENU.h:14` `WS_HMENU_SCREEN_SIZE_COMPONENT_COUNT 2`; `:61` `m_size[...]` |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `WS_HMENU.h` changed, included only by WS_HMENU sources; only WS_HMENU rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x5522` bytes on both sides.
  - reccmp --nolib: 15/15 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.


## Develop cleanup (2027-01-02)

- `SET_TEXT`/`SET_STRING` use bounded message-text handling (bug #56 sibling negative-length clamp fixed; positive `SET_STRING` keeps `strncpy` semantics with capacity-1 clamp). Opaque layout fields were renamed `unk_Pad2`/`unk_21D0`/`unk_21F4` with constants; verified by `test/integration`.

## Original bug fixes (2027-01-02)

- #111: negative signed payload lengths are clamped to zero before all memcpy/strncpy paths; HMENU/VCHECK/VRADIO existing CopyMessageText/clamp paths verified with negative tests.
- #381: SET_STRING clamps negative and oversized lengths before strncpy and terminator write; test covers negative and 300-byte payloads.
- #382: row insertion condition changed to m_count >= WS_HMENU_ROW_COUNT, allowing all 32 rows.
- #488: constructor initializes API/bg and widget state, Init sets m_bg sentinel early and resets geometry, destructor guards m_api.
- #511: constructors and Init zero-initialize rects/clip/area/m_visibleRows/m_hover/row rects before SET_RECT or first mouse/string messages.
