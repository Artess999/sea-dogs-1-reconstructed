# WS_VMENU — second round record

Status: **IN PROGRESS** (2026-12-17). 13 module functions, all implemented,
Accuracy **99.83%**, Progress **99.83%**; `datacmp` 0 issues (6 CRT globals,
raw-compared); both vtables 100; Rich set identical including counts
(`COMPILER-MATCH`). Twelve functions and the tables are exact. Residue:
`ProcessMessage` 0.9775. Target flags are now
`/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`/Ow` closes `Init`; the full set
also makes accepted `.text` `0x5552` and `.rdata` `0x931` equal to the
reference).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.83%**, Progress **99.83%**, Implemented 13/13 |
| `datacmp --all` | 0 issues, 6 variables (raw compare) |
| analysis vs accepted `.text` | `0x5552` both (equal to the reference `.text`) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`; Rich identical including counts (39 / 1 / 45 / 3 / **2** / 9 / 3) |

## Inventory and one IDA trap

`ref_inventory.py` reports 140 bodies, **6 module / 126 library / 8 unknown**
— unlike its siblings. The reason is visible in the vtable: slot 5 points at
**0x10001910**, and IDA also produced a body at 0x10001900 whose first
instructions are `add [esi], al` — that is the switch jump table of slot 5,
misparsed as a function. The eight "unknown" bodies are the real module code
(Floor, the folded stubs, ProcessMessage, slot 5, Layout); the reachability walk
lost them because the vtable entry lands inside the jump table's shadow.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `RECT_F::Floor` | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001050 | `CreateEntity` (`new 0x1598`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001080 | `ret 4` (folded) | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001090 | `ret 8` (folded) | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x100010a0 | `Delete` | `?Delete@Entity@@UAEKK@Z` | 100 |
| 0x100010c0 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x100010d0 | `ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100010e0 | `Init` (433 B) | `?Init@WS_VMENU@@UAEKPAX@Z` | 100 |
| 0x100012a0 | draw list (401 B) | `?DrawList@WS_VMENU@@QAEXXZ` | 100 |
| 0x10001440 | slot 4 | `?f4@WS_VMENU@@UAEKKK@Z` | 100 |
| 0x10001450 | `ProcessMessage` (1169 B) | `?ProcessMessage@WS_VMENU@@UAEKPAUMESSAGE@@@Z` | 97.75 |
| 0x10001910 | slot 5, mouse (432 B) | `?f5@WS_VMENU@@UAEKKKK@Z` | 100 |
| 0x10001ac0 | layout of row `index` (215 B) | `?Layout@WS_VMENU@@QAEXJ@Z` | 100 |

The reference has exactly **one** body at 0x10001910 — the 432-byte slot 5. The
prologue there is `push ebx; push esi; push edi; mov edi, [esp+0x10]`, i.e. no
frame, and the dispatch is a compare chain on `msg` minus 0x200 (not a jump
table), which is what the source switch produces for three sparse labels.

## What WS_VMENU adds over WS_VRADIO

- Object is **0x1598** like the radio button (no per-row state array), and
  `CreateEntity` clears only `m_count` and `m_handle` (41 bytes, not 53).
- `Init` loads **no fonts**: `m_font = 0`, `m_fontDim = 1` (the two fields become
  plain dwords passed to `vapi 0x54`), sends `0x38C` with `"ll", 0, 0`, loads a
  single texture `"sline.tf"`, and does **not** call `Layout(0)` at the end.
- `g_widget` is at **0x10008900**, not 0x10008980 as in `WS_VRADIO`: a copied
  GLOBAL marker left `DrawList` at 0.9921 (the reference operand rendered as an
  unannotated `<OFFSET>`). Fixing the address took `DrawList` to 1.0000.
- `DrawList` is `WS_VRADIO`'s code: the selected test is `i == m_current`,
  `m_font` in the selected branch and `m_fontDim` otherwise.
- Slot 5 is **432 bytes**: a switch on `msg` with cases 0x202/0x205 (bone up:
  select + event) and 0x200 (move: hover only). The search loop is duplicated in
  both case groups (`m_current = -1`, mask x, i = 0, shift y, loop over
  `m_pos`), and the event number is a ternary — `(msg == 0x202) ? 0x38D : 0x38F`
  — which is why the reference computes `0x38D + 2*(msg != 0x202)` with
  `neg/sbb/and`. The `m_current = i` store is followed by `break`, not by the
  event, and `Layout(m_current)` runs after the loop guarded by `m_current >= 0`.
- `ProcessMessage` is **1169 bytes** and answers only **six** types:
  0x385, 0x387, 0x388, 0x38A, 0x38B and **0x392** (`m_count = 0`). 0x38D and
  0x38E fall into the switch default — the row port carried both from
  `WS_VRADIO`, which is a real behavioural difference, not a naming one.
  Emission order is 0x38A, 0x385, 0x387, 0x388, 0x392, 0x38B; the switch range
  is 0x385..0x392 with a byte index table at 0x10001900 (14 bytes
  `0 6 1 2 6 3 4 6 6 6 6 6 6 5`) and the jump table at 0x100018e4.
- In 0x387 the clip copy is `arg[1]` and `size` is read **after** the event;
  the four products are left*size[0], right*size[0], top*size[1],
  bottom*size[1] (that operand order matters — `fild` once, then `fld st`).
- In 0x388 the length is taken with `*arg++` (the increment is emitted before
  the clamp compare, not at the `memcpy`).
- In 0x38B `m_area.left + m_rowHeight` is fine (VC6 emits `fld rowHeight;
  fadd left` for it), but `m_area.right` is `(float)width + m_area.left + 20.0f`
  — width first.

## Residues

1. **`ProcessMessage` 0.9775** - only the 4-byte local-frame shift remains. The
   reference's head copy sits at `esp+0x10` with its int/float scratch temp at
   `esp+0x0c` (frame `locals 0x114 + temp 4 = 0x118`); ours has the head at
   `esp+0x0c` and the rounding slack between head and `text` (`text` is still at
   `esp+0x20`). Every instruction is otherwise the same; only the stack
   displacements of the head copy, the `0x387` size scratch, the `0x387` rect
   copies and the `0x38B` temporary differ. This is the same `WS_VCHECK` frame
   allocation shape; the block locals `size`/`fontHeight`/`width` all share the
   head slot and the pointer stays in `esi`. Tested declaration/scoping variants
   either merge or break more rows; the full target flags already closed the
   register allocation and knock-on differences seen in the first pass.

Closed by target flags (2026-12-17): `Init` reaches 100% (123/123 instructions)
with the standard `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` module flags. The
`/Ow` cross-function-aliasing setting schedules the `v13(0)` argument setup
(`push ebx` / vtable load) and the `v06("sline.tf")` setup ahead of the
independent field stores, exactly as in the reference; accepted `.text`
`0x5552`, `.rdata` `0x931` and `.data` `0xe60` equal the reference,
`.reloc` `0x5fc` against `0x5fe`.

## Missed-method audit (2026-12-13)

`python tools\recon\blindspots.py --module WS_VMENU`: `gap-unexplained: 0`,
`0 strong` in the outside-IDA count. The one coverage gap IDA leaves in the
module (`0x100018e1..0x10001900`) is documented by address in
`reccmp/annotations/WS_VMENU.cpp`, which is how the audit resolves it.

`python tools\recon\structure_audit.py --module WS_VMENU` in the module range
`0x10001050..0x10001ba0`: one padding span (`0x100018e1`, 3 B) and one
`unclassified` span (`0x100018ff`, 1 B). `0x100018ff` is the tail byte of the
slot-5 jump table: the table starts at `0x100018e4` and its 7 dwords end at
`0x10001900`; the last entry is `0x100018d3` (`d3 18 00 10` at
`0x100018fc..0x100018ff`). `structure_only_strong` in range: none. The
`exact` starts in range are the table's case labels (`0x100014ae`,
`0x100014cd`, `0x1000150b`, `0x100015cb`, `0x10001644`, `0x1000165c`,
`0x100018d3`) and mid-function branch targets inside `ProcessMessage` /
`Init` / slot 5. Not a missed method.
