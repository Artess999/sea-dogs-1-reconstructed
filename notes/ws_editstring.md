# WS_EDITSTRING — first round record

Status: **IN PROGRESS** (2026-12-13). 17 module functions plus the two
`RECT_F` helpers, all implemented, Accuracy **96.22%**, Progress **96.22%**;
`datacmp` 0 issues (2 variables, matched); both vtables 100; `verexp` empty;
Rich set identical including counts (`COMPILER-MATCH`). Eleven functions and
the tables are exact. Residues: `Init` 0.8542, `f4` 0.8459, `Layout` 0.8591,
`ProcessMessage` 0.8862, `InsertChar` 0.8750.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **96.22%**, Progress **96.22%**, Implemented 18/18 |
| `datacmp --all` | 0 issues, 2 variables (`g_widget`, `g_rowHeight`, matched) |
| `verexp` | empty |
| `vtable` | 2 tables, both 100 |
| analysis `.text` | `0x59c2` (reference `0x59d2`; `KeyPress` is 16 bytes shorter, see residues) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`; Rich identical including counts (41 / 1 / 45 / 3 / **2** / 9 / 7) |

The module imports `WINMM!timeGetTime` (the caret blink) — the first target
that needs `winmm.lib`, now in its `targets.json` row.

## Inventory and the IDA traps

`ref_inventory.py` reports 146 bodies, **8 module / 127 library / 11 unknown**;
export `0x10001090`. The classifier loses most of the module: the three big
handlers are reachable only through the vtables, and two **switch tables** are
reported as function bodies. The real function set is:

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `RECT_F::IsInside` | `?IsInside@RECT_F@@QAEKJJ@Z` | 100 |
| 0x10001040 | `RECT_F::Floor` | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001090 | `CreateEntity` (`new 0x1100`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x100010c0 | `xor eax,eax; ret 8` | `?f4@Entity@@UAEKKK@Z` (ICF) | 100 |
| 0x100010d0 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x100010e0 | `xor eax,eax; ret 4` | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x100010f0 | `xor eax,eax; ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001100 | base deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001120 | deleting destructor, releases `m_bg` | `??_GWS_EDITSTRING@@UAEPAXI@Z` | 100 |
| 0x10001170 | `Init` (344 B) | `?Init@WS_EDITSTRING@@UAEKPAX@Z` | 85.42 |
| 0x100012d0 | `Realize` (22 B, cursor) | `?Realize@WS_EDITSTRING@@UAEKK@Z` | 100 |
| 0x100012f0 | draw, slot 4 (677 B) | `?f4@WS_EDITSTRING@@UAEKKK@Z` | 84.59 |
| 0x100015a0 | layout / clip (291 B) | `?Layout@WS_EDITSTRING@@QAEXXZ` | 85.91 |
| 0x100016d0 | `ProcessMessage` (997 B) | `?ProcessMessage@WS_EDITSTRING@@UAEKPAUMESSAGE@@@Z` | 88.62 |
| 0x10001ae0 | scroll clamp (213 B) | `?AdjustScroll@WS_EDITSTRING@@QAEXXZ` | 100 |
| 0x10001bc0 | insert one character (242 B) | `?InsertChar@WS_EDITSTRING@@QAEXK@Z` | 87.50 |
| 0x10001cc0 | keyboard handler (537 B) | `?KeyPress@WS_EDITSTRING@@QAEXK@Z` | 100 |
| 0x10001f30 | slot 5, mouse/keyboard (207 B) | `?f5@WS_EDITSTRING@@UAEKKKK@Z` | 100 |

Traps:

- **`0x10001ad0` is not a function**: it is the 15-byte byte-index table of
  `ProcessMessage`'s switch over types `0x38c..0x39a`, with its six-dword jump
  table at `0x10001ab8` (the 1-byte `unclassified` span at `0x10001acf` is that
  table's last byte).
- **`0x10001f00` is not a function** either: the 39-byte index table of
  `KeyPress`'s switch over keys `0x08..0x2e`, with its nine-dword jump table at
  `0x10001edc` (3 bytes of padding before it at `0x10001ed9`, and 3 before the
  ProcessMessage table at `0x10001ab5`).
- IDA starts `f5` at `0x10001f33`, three bytes late: the real entry is
  `0x10001f30` (`sub esp,8`; `lea eax,[esp]` is the second instruction).
- The derived vtable is at `0x100070a8` (nine slots) and the Entity base table
  at `0x100070cc` (`+0x24`). IDA splits them into a 5-entry and a 12-entry
  table by finding the first `0x100010e0` run; the raw .rdata shows the real
  boundary. The constants behind it are `0.00125`, `2.0`, `0.5`, `4.0`, `0.0`,
  `8.0` at `0x100070f0..0x10007104` — not vtable entries.

## The control

A single-line edit box, object **0x1100**, two translation units
(`RECT_F.cpp` carries `IsInside` and `Floor`; both are members the vertical
controls keep in `d_types.h` but this module defines out of line).

- `char m_text[0x1000]` at `+0x8c`; `m_scroll` (+0x108c) and `m_cursor`
  (+0x1090) index into it, `m_limit` (+0x109c) defaults to 0x1000 and is set by
  message `0x0D`. `AdjustScroll` slides `m_scroll` right until the text from
  the scroll position to the cursor measures narrower than the frame.
- `m_font` (+0x1094) defaults to **1**; `m_scale` (+0x10c4) is the font scale,
  0.0027 from `Init`, replaced by message `0x399`; `m_clip` (+0x10b4) and
  `m_rect` (+0x10e0) are the two rectangles, and `m_size[2]` (+0x10d4) the
  screen size from `vapi 0x74`.
- `Layout` recomputes `m_rect.bottom` from the font height and the flags
  (`0x80`, `2`, `4`) and `m_rect.right` from `vapi 0x44` (font measure, `v17`);
  then it publishes the normalised clip with a `0x387` command. Only
  `m_clip.bottom` and `m_clip.right` are written here — `layout/top` come from
  the engine's `0x387` payload.
- `f4` draws the frame (`vapi 0x5c`, `v23`), the caption from `m_scroll`
  (`vapi 0x54`, `v21`), the frame again 2.0 lower, and then the caret as the
  string `"|"` measured from a copy of `m_text[m_scroll..m_cursor)`. The caret
  blinks with `m_caretOn = (timeGetTime() % 500) > 250` and is drawn only when
  `m_active && m_inside`.
- `ProcessMessage` answers `0x0D`, `0x385`, `0x387`, `0x388`, `0x389`, `0x38A`,
  `0x38B`, `0x38C`, `0x390` (returns the buffer address), `0x398`, `0x399`
  (float scale, event `"f"`) and `0x39A`. `0x385` also stores
  `m_active = (flags >> 11) & 1`.
- `f5` takes the key/character from **wparam** (`KeyPress(wparam)`,
  `InsertChar(wparam)`), not lparam, and `0x201` stores
  `m_inside = m_rect.IsInside(pt.x, pt.y)`. `m_10c8` gates the mouse/keyboard
  path; `m_ready` gates everything.
- `KeyPress` switch: the emitted body order is delete, left, right, up/down,
  enter, home, end, backspace — declaring the cases in that order was needed
  to match (the index table stays sorted by key). Enter sends `0x393` with the
  text and length+1 to `m_handle`; the arrows strip the select-all flag and
  call `AdjustScroll`.
- `InsertChar` accepts `0x20..0x7E` and `0xC0..0xFF`, or only digits in input
  mode 2, and shifts the tail with an explicit byte loop when the caret is not
  at the end.

## Residues

1. **`Init` 0.8542.** Scheduler only, no statement differs: the reference
   hoists the `memset` setup (`ecx=0x400`, `xor eax`, `lea edi`) directly after
   the `vapi 0x74` call and runs the `rep stosd` after the field stores; ours
   keeps both with the store block. `m_visible`/`m_10cc` land on the other side
   of the call setup, and `g_widget` is stored before the `v35` argument
   pushes instead of between them.
2. **`f4` 0.8459.** Local slot and register choices in the two `v23` copies
   and the `v21` call: the reference reads the rect through `esp+0x08/+0x0c`
   while ours uses `+0x18/+0x1c` in spots, and the `vapi` vtable register flips
   between `eax`/`edx`. The frame size (`0x218`) and every statement match.
3. **`Layout` 0.8591.** The `m_flags & 4` branch reuses the `g_widget` register
   loaded for the `0x80` branch in the reference; ours reloads it, and the
   `fild` for the right edge keeps a different register. The `?:` form for the
   right edge was needed to keep the shared `fadd left` (an if/else folded the
   `0.0f + left` branch into a mov and measured 0.8267).
4. **`ProcessMessage` 0.8862.** The `0x387` rect copy is emitted field by field
   interleaved with `fld st(0)` in the reference; ours copies in a different
   order. The `0x385` flags store sits between the argument pushes. The switch
   needs `(long)msg.type` to get the signed `jg` comparisons (a `dword` switch
   emits `ja` and measured 0.8801).
5. **`InsertChar` 0.8750.** The two reject paths: the reference jumps to the
   shared epilogue, ours emits an inline `pop edi/pop esi/pop ebx/ret 4` for
   the numeric-mode reject and a different join for the accept test. No
   statement differs.

## Missed-method audit (2026-12-13)

`python tools\recon\blindspots.py --module WS_EDITSTRING`: `gap-unexplained: 2`
(both the switch tables, non-padding bytes), `0 strong` in the outside-IDA
count (3 weak: `0x10001ab8`, `0x10001edc`, a CRT helper). `structure_audit.py`
in the module range `0x10001000..0x10002010` finds only the three table spans
above (`0x10001ab5` padding 3, `0x10001acf` unclassified 1, `0x10001ed9`
padding 3) and no strong structure-only start.
