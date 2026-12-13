# WS_PROGRESS — first round record

Status: **IN PROGRESS** (2026-12-13). 16 module functions, all implemented,
Accuracy **97.63%**, Progress **97.63%**, Implemented 16/16. `datacmp` 3
variables (all MATCH), 0 issues; `verexp` empty; both vtables 100; `.text`
`0x5302` on both sides (the reference's `.text` is `0x5302`); Rich set identical
including counts (`COMPILER-MATCH`). Nine rows are exact. Residues: `Init`
0.8989, `SetText` 0.9773, `ProcessMessage` 0.7447.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **97.63%**, Progress **97.63%**, Implemented 16/16 |
| `datacmp --all` | 0 issues, 3 variables (`g_widget`, `g_height`, `__pRawDllMain`, all MATCH) |
| analysis vs accepted `.text` | `0x5302` both, equal to the reference's `.text` (`0x52e2` in the first round) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts (39 / 1 / 45 / 3 / **2** / 9 / 3) |

## Inventory

`python tools/recon/ref_inventory.py --target WS_PROGRESS`: 142 bodies, **16
module**, 126 library, **0 unknown**; export `0x10001050`. IDA 142 / Ghidra 124,
crosscheck ok.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | floor of a `RECT_F` (4 floats) | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001050 | `CreateEntity` (`new 0x1F4`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001080 | `ret 8`, returns 0 (folded) | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x10001090 | fill box, 6 faces (215 B) | `?BuildBox@WS_PROGRESS@@QAEXURECT_F@@PAUWS_BOX@@@Z` | 100 |
| 0x10001170 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001180 | `ret 4`, returns 0 (folded) | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001190 | `ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100011a0 | base deleting destructor (32 B) | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100011c0 | derived deleting destructor (73 B) | `??_GWS_PROGRESS@@UAEPAXI@Z` | 100 |
| 0x10001210 | `Init` (316 B) | `?Init@WS_PROGRESS@@UAEKPAX@Z` | 89.89 |
| 0x10001350 | `ret 4`, returns 0 | `?Realize@WS_PROGRESS@@UAEKK@Z` | 100 |
| 0x10001360 | visible pass (613 B) | `?Draw@WS_PROGRESS@@QAEXXZ` | 100 |
| 0x100015d0 | slot 4: `if (m_ready) Draw(); return 0` | `?f4@WS_PROGRESS@@UAEKKK@Z` | 100 |
| 0x100015f0 | `SetText` (169 B) | `?SetText@WS_PROGRESS@@QAEXXZ` | 97.73 |
| 0x100016a0 | `ProcessMessage` (661 B) | `?ProcessMessage@WS_PROGRESS@@UAEKPAUMESSAGE@@@Z` | 74.47 |
| 0x10001940 | slot 5: `ret 0Ch`, returns 0 | `?f5@WS_PROGRESS@@UAEKKKK@Z` | 100 |

Vtables at **0x10007098** (`WS_PROGRESS`, 9 slots) and **0x100070bc**
(`Entity`); both 100. Slot 0 of the derived table is the derived deleting
destructor, so the class overrides slots 1 (`Init`), 3 (`Realize`, a **separate
5-byte body**: it is an out-of-line definition, so `/OPT:ICF` does not fold it
into the shared `Entity` ret-4 body), 4 (`f4`), 5 (`f5`) and 6
(`ProcessMessage`). `Entity` supplies slot 1 (`mov eax,1`), 2, 3, 7 and 8.

## Contract facts

- **Two translation units.** Two module objects (`0x0b/8447` x2), and
  `RECT_F::Floor` is the first body in `.text` on its own, so the shared
  rectangle helper is built from `RECT_F.cpp`.
- **Object 0x1F4.** `+0x04` id, `+0x0C` visible, `+0x84` `VAPI*`, `+0x88`
  service (`api->0xEC(api->0xC8(2))`), `+0x8C` `-1`, `+0x90` `char[0x100]`
  caption, `+0x190` child `ws_editstring` handle, `+0x194` fill colour (`0xFF`
  default), `+0x198` direction (`-1`; `< 0` fills from the left edge), `+0x19C`
  progress fraction (`1.0f`), `+0x1A0`, `+0x1A4` ready flag, `+0x1A8` flags,
  `+0x1AC`/`+0x1B0` screen width/height (`api->0x74(&m_width)` writes both),
  `+0x1B4` texture, `+0x1B8` pixel rect, `+0x1C8` normalised fill rect,
  `+0x1D8` (`1`), `+0x1DC`/`+0x1E0` untouched, `+0x1E4` owner (`-1`),
  `+0x1E8`/`+0x1EC` untouched, `+0x1F0` user data.
- `Init` reads `"toolbar\\white-zapolnenie.tf"` through service slot 0x18
  (`v06`) and creates `"ws_editstring"` through `api 0x8C` (`v35(name,0x40,0)`),
  then sends `0x385` with `"l"` and `0x2002` to the child.
- `BuildBox(RECT_F, WS_BOX*)` is a **member of the widget**, not of the box:
  the reference keeps `this` for the colour (`m_color | 0xFF000000`) and passes
  the faces by pointer (`ret 14h`). Face colour is `0`, back is the colour.
- `Draw` insets `m_rect` by 2.0f on all four sides, then moves the fill edge by
  `(1 - m_value) * width` (right edge when `m_direction >= 0`, left edge
  otherwise). Service slot 0x6C (`v27`) is set four times: `(0x0F,0)`,
  `(0x17,8)`, `(0x1B,0)`, then `0x1B,0` again after both `v12` face draws, and
  `(0x17,7)` at the end.
- The caption rectangle is `m_rect` with `left += width * 0.0027 + 4`,
  `top += height * 0.0027 + 4` when flag 2, `right -= 4`; its centre is
  `left += ((right - left) - textWidth) * 0.5`, and `v23`/`v17`/`v21` take
  `(rect, 0)`, `(0, text)`, `(0, &rect, text, 0)`.
- The caption buffer in `ProcessMessage` is **0x100 bytes but the code zeroes
  0x104** (`rep stosd` with `0x41`), exactly as the reference does; the frame
  stays 0x110 because the buffer is 0x100. Reading it as `char[0x104]` makes
  the frame 0x114 and costs the row.
- `ProcessMessage` switches on a **signed** value (`jg`, `-0x377` delta, not
  `ja`/`-0x378`): the expression is `switch ((long)msg.type)`. Case bodies are
  emitted in this order: `0x386`, `0x0E`, `0x0D`, `0x387`, `0x38A`, `0x389`,
  `0x388`. `0x0D` sets the fraction and copies the caption (`strcpy`), `0x0E`
  sets colour + direction, `0x386` sets flags and re-sends `0x385`, `0x387`
  stores the payload rect twice (normalised + scaled by width/height, top and
  bottom by the height), calls `SetText`, then floors the pixel rect and sets
  the ready flag. `0x389` forwards `(len, ptr)` directly; `0x388` uses the
  local buffer, `strlen`, and ORs flag 4.
- `SetText` only recomputes the fill rect when bit 0x80 is set: bottom =
  top + 12, plus `height * 0.0054 + 8` when bit 2, plus
  `2 * widget[0x1314] + 4` when bit 4 and the widget pointer is non-NULL. The
  bottom is divided by the screen height into the **fill rect's** bottom
  (`+0x1D0`) and the whole fill rect is sent as the `0x387` `"s"` payload.
- `g_widget` (`0x10008910`) is **read only** in this module (no `v13` call in
  `Init`), so the flag-4 branch can never run; `g_height` (`0x10008918`) is
  written once and never read. Both are `static` and need `GLOBAL` markers.
- `__pRawDllMain` is `0x10008e7c` (from `_DllMainCRTStartup`), not the value of
  a sibling module.

## Residues

1. **`Init` 0.8989.** The row is a scheduling cluster, not missing work. The
   winning source order is `m_1D8 = 1;` → `g_height = ...;` → the four
   zero/`-1` stores → `memset` → the texture call; with that, the reference's
   `mov ecx,0x40 / xor eax,eax / fmul / lea edi` set-up and the store block
   line up. What is left:
   - `mov ebp,1` is emitted before `lea edi,[esi+0x1AC]` and the `m_visible`
     store before `mov eax,[ecx]`; the reference has `lea edi` first and the
     store after `push edi`.
   - the v06 setup (`push "toolbar…"`) and `fstp g_height` are emitted before
     the store block; the reference has them after it.
   - the `m_8C` store, and the `m_child`/`m_flags` stores, land one slot early:
     the reference puts `m_8C` after the third `v35` push and the other two
     after the `0x385` pushes.
   - `m_direction`/`m_value` are emitted together after `m_color`; the
     reference sinks them into the `v62` set-up.

   Orders measured: stores → `g_height` → `memset` (0.8652), `m_1D8` →
   `g_height` → stores → `memset` (**0.8989**, kept), `g_height` → `memset` →
   stores (0.8229), `memset` → `g_height` → stores (0.6742), stores →
   `memset` → `g_height` (0.6742), `memset` first (0.6667), `m_visible` after
   `v29` (0.8229), `m_8C` before the `v35` call (0.8876).

   The `m_8C` result is the one semantic wrinkle: a store cannot be emitted
   before an opaque call it follows in source, so the reference's `+0x8C = -1`
   before `call v35` means its source assigns `m_8C` first. That form scores
   0.8876 because the scheduler then places the store a slot earlier than the
   reference; the kept form assigns it after the call and wins one
   instruction-pair elsewhere. Recorded rather than hidden.
2. **`SetText` 0.9773.** One instruction: the reference loads the `vapi`
   vtable (`mov edx,[eax]`) before the `push esi` of the payload setup; ours
   loads it after the `m_child` load. Everything else, including the three
   float branches, matches.
3. **`ProcessMessage` 0.7447.** The dispatch, the head copy and every case body
   are right, but the register allocation differs: the reference keeps the
   payload pointer in **esi** (`lea esi,[ecx+0x10]`) and the message in
   `ecx`/`edx`, while ours uses **edx** for the payload and `eax` for the
   message. Consequences: our `esi`/`edi` saves sit before the NULL check
   instead of after it, case `0x0D` needs `push ebp` for the `strcpy`
   destination, `0x388` has to move the payload pointer into `esi` for the
   inline `memcpy`, and `0x387`'s rect copies are emitted in the other order.

   The reference's scheduling follows from the choice: its `lea esi` sits
   *before* the last `edx` use (the head copy's command load), so `edx` is
   still live and the payload takes `esi`; ours frees `edx` first and reuses
   it. Both are self-consistent fixed points of the same allocator.

   Probed with `sd1_source/PROBE/pm.cpp` (built by `pm.ps1`, same flags; the
   payload `lea` register is read out of the COMDAT `.text`):
   - head copy first / payload first / `message + 1` / `long *` / `char *` /
     declared-then-assigned / `MESSAGE *` alias / explicit field assignments /
     separate signed `type` / `0x388` first in source: the payload lands in
     `edx` (or in a different base register for `message + 1` and the explicit
     field assignments), never in `esi`.
   - `/GX`, `/Ot`, `/Os`, `/O1`, `/Oy`, `/G6`, `/GB`, `/Ob1`, `/Ob2`: none
     produce `lea esi,[ecx+0x10]` either.
   So the shape is not reachable from the C++ declarations tried; a new
   witness would have to show a *body* shape that keeps the message copy's
   register live across the payload `lea` and still emits the reference's
   instruction order.


## Next

1. `ProcessMessage` 0.7447 is the largest deficit; a source shape that makes
   VC6 hold `arg` in `esi` is the only lever seen so far (probe `pm.cpp`).
2. `Init` 0.8989: the remaining slots are the `v06`/`fstp` against the store
   block, `mov ebp,1`, the `m_8C`/`m_child`/`m_flags` store slots and
   `m_direction`/`m_value` sinking into the `v62` set-up.
3. `SetText` 0.9773 is one vtable-load position.
