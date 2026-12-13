# WS_VMENU — first round record

Status: **IN PROGRESS** (2026-12-13). 13 module functions, all implemented,
Accuracy **91.33%**, Progress **91.33%**; `datacmp` 0 issues (6 CRT globals,
raw-compared); both vtables 100; Rich set identical including counts
(`COMPILER-MATCH`). Nine functions and the tables are exact. Residues:
`f5` 0.3256, `ProcessMessage` 0.6285, `Init` 0.9268, `DrawList` 0.9921.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **91.33%**, Progress **91.33%**, Implemented 13/13 |
| `datacmp --all` | 0 issues, 6 variables (raw compare) |
| analysis vs accepted `.text` | `0x54c2` both |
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
| 0x100010e0 | `Init` (433 B) | `?Init@WS_VMENU@@UAEKPAX@Z` | 92.68 |
| 0x100012a0 | draw list (401 B) | `?DrawList@WS_VMENU@@QAEXXZ` | 99.21 |
| 0x10001440 | slot 4 | `?f4@WS_VMENU@@UAEKKK@Z` | 100 |
| 0x10001450 | `ProcessMessage` (1169 B) | `?ProcessMessage@WS_VMENU@@UAEKPAUMESSAGE@@@Z` | 62.85 |
| 0x10001910 | slot 5, mouse (432 B) | `?f5@WS_VMENU@@UAEKKKK@Z` | 32.56 |
| 0x10001ac0 | layout of row `index` (215 B) | `?Layout@WS_VMENU@@QAEXJ@Z` | 100 |

## What WS_VMENU adds over WS_VRADIO

- Object is **0x1598** like the radio button (no per-row state array), and
  `CreateEntity` clears only `m_count` and `m_handle` (41 bytes, not 53).
- `Init` loads **no fonts**: `m_font = 0`, `m_fontDim = 1` (the two fields become
  plain dwords passed to `vapi 0x54`), sends `0x38C` with `"ll", 0, 0`, loads a
  single texture `"sline.tf"`, and does **not** call `Layout(0)` at the end.
  That is most of the 433-byte body.
- `DrawList` is `WS_VRADIO`'s code: the selected test is `i == m_current`,
  `m_font` in the selected branch and `m_fontDim` otherwise.
- Slot 5 is **432 bytes**, not 224: it switches on `msg - 0x200` and handles
  mouse **move** (0x200) as well as button messages, setting `m_current = -1`
  while hovering outside a row.
- `ProcessMessage` is **1169 bytes** with its own case set; the port currently
  carries `WS_VRADIO`'s handler, which is why the row sits at 0.6285.

## Residues

1. **`WS_VMENU::f5` 0.3256** and **`ProcessMessage` 0.6285** — still the
   `WS_VRADIO` bodies. The next round transcribes the real ones from
   `ref/rea/ida/WS_VMENU/asm/10001910.asm` (mouse move, hover `-1`) and
   `10001450.asm` (its own switch table).
2. **`Init` 0.9268** — the font removal and the `"ll", 0, 0` event are in, but
   the tail (texture, no Layout) and the store schedule still differ.
3. **`DrawList` 0.9921** — one slot: the `v_api 0x54` argument order or the
   `vapi 0x5C` copy; the row was 1.0000 in `WS_VRADIO`, so the difference is in
   this module's own variant.
