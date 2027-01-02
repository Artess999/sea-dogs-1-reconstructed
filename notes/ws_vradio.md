# WS_VRADIO — first round record

Status: **CLOSED** (2026-12-17). 13 module functions, all implemented and
matched; `reccmp --nolib` Accuracy **100.00%**, Progress **100.00%**,
Implemented 13/13, all rows raw 100. `datacmp` 0 issues (6 variables:
`g_widget` plus the 5 CRT globals `__osver`/`__winver`/`__winmajor`/
`__winminor`/`__pRawDllMain`, all matched);
`verexp` empty; both vtables 100; `.text` `0x5542`, accepted `.rdata` `0x932`,
`.data` `0xee0` (all equal to the reference); Rich set identical including
counts (`COMPILER-MATCH`); PE audit clean. Target flags `/Od /Og /Oi /Ot /Oy
/Ob2 /Gs /Gy /Ow`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 13/13 (all rows raw 100) |
| `datacmp --all` | 0 issues, 6 variables (`g_widget` + 5 CRT globals, all matched) |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | `0x5542` on both sides |
| `.rdata` | accepted `0x932` on both sides (analysis `0x962`) |
| `.data` | `0xee0` on both sides |
| `.reloc` | ref `0x610`, ours `0x60e` |
| toolchain | VS6 SP3 (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472) + RTM `VC98\LIB`, `/ML`; target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; Rich identical including counts (39 / 1 / 45 / 3 / **2** / 9 / 3) |
| audit | `gap-unexplained` 0, 0 strong structure-only starts; all spans in module range padding/data |

## Inventory

`python tools/recon/ref_inventory.py --target WS_VRADIO`: 139 bodies, **13
module**, 126 library, **0 unknown**; export `0x10001050`. Same 13-body shape as
`WS_VCHECK` (Floor, CreateEntity, folded Entity stubs, Init, draw, Realize,
ProcessMessage, slot 5, Layout), so the port is a diff of the two modules.

| ref address | body (report row) | catalogue symbol | row |
|---|---|---|---|
| 0x10001000 | `RECT_F::Floor` | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001050 | `CreateEntity` (`new 0x1598`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001090 | `Entity::ProcessMessage(unsigned char *)`, `ret 4` | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x100010a0 | `Entity::Realize`, `ret 8` | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x100010b0 | `Entity::Init`, `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x100010c0 | `Entity::ProcessMessage(dword,dword,dword)`, `ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x100010d0 | `Entity` scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100010f0 | `Init` (545 B) | `?Init@WS_VRADIO@@UAEHPAX@Z` | 100 |
| 0x10001320 | draw list (401 B) | `?DrawList@WS_VRADIO@@QAEXXZ` | 100 |
| 0x100014c0 | slot 4 `Realize` | `?Realize@WS_VRADIO@@UAEJKJ@Z` | 100 |
| 0x100014d0 | `ProcessMessage(unsigned char *)` (1228 B) | `?ProcessMessage@WS_VRADIO@@UAEJPAE@Z` | 100 |
| 0x100019d0 | slot 5 `ProcessMessage(dword,dword,dword)`, click select (224 B) | `?ProcessMessage@WS_VRADIO@@UAEJKKK@Z` | 100 |
| 0x10001ab0 | layout of row `index` (215 B) | `?Layout@WS_VRADIO@@QAEXJ@Z` | 100 |

## What differs from WS_VCHECK

- **No per-row state array.** `WS_VCHECK` has `byte m_checked[64]` between
  `m_pos[]` and `m_area`; `WS_VRADIO` does not, which is the whole 0x40 size
  difference (`new 0x1598` against `0x15D8`) and why every field from `m_area`
  on sits 0x40 lower.
- The selection is `m_current` (a `long`), so `DrawList` tests `i == m_current`
  instead of `m_checked[i]`, and the selected branch has no `Layout(i)` call.
- Slot 5 **selects** instead of toggling: it sets `m_current`, calls
  `Layout(m_current)` and, if `m_handle` is set, sends `0x38D` to it with
  `(m_target, id, "ll", m_current, api)`.
- The command set is `0x385, 0x387, 0x388, 0x38A, 0x38B, 0x38D, 0x38E` (no
  `0x38F`). `0x38D` sets `m_current` from the payload and calls `Layout`;
  `0x38E` re-sends `0x38D` to `m_handle` and returns `m_current` (the other
  cases return 0).
- Emission order in `.text`: `0x38D, 0x38E, 0x38A, 0x385, 0x387, 0x388, 0x38B`;
  only `0x38B` falls through to the shared `Layout(m_current)` tail.
- The row rectangle is again the same stack local as the `vapi 0x5C` argument
  (`RECT_F rect = m_area;` hoisted to function scope), which alone took
  `DrawList` from 0.8642 to 1.0000.

## Residues

None. `WS_VRADIO::Init` closed to raw 100 via `/Ow` (148/148 instructions; the
call-setup hoists around `v13(0)`, `v62` and `v16` match the reference).
`WS_VRADIO::ProcessMessage` closed on 2026-12-17:

- `long size[2]` and `MESSAGE_HEAD msg` are declared at function scope before
  `char text[0x104]` (with `msg = message->head` assigned after the null
  check). This puts the 4-byte temporary slot and header-copy/`size[2]` slots
  at the reference offsets and restores both x87 row-height orders.
- `WS_VRADIO_MESSAGE_CURSOR` carries `RECT_F *rect`; `0x387` walks
  `++cursor.words; m_clip = *cursor.rect;` instead of a raw cast, and the two
  `m_pos[...].left` expressions are `m_rowHeight + m_area.left`.
- Target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` replace `/O2`'s `/Gf`
  string pooling. With the reference literal blocks separate, `.data` reaches
  `0xee0` and the scheduler/register allocation in `0x38B` matches the
  reference (all 352 code instructions and the relative jump table); `/O2 /Ow`
  alone left `.data` at `0xec0` and `ProcessMessage` at 0.8402.

## CRT rows

`__DllMainCRTStartup@12` (0x10001d80) is a `LIBRARY` row: the reference resolves
it through the markers for `_DllMain@12` and the `__osver`/`__winver`/
`__winmajor`/`__winminor`/`__pRawDllMain` globals, and it scores 100. Without
its marker the row was counted as implemented and dragged `--nolib` down to
97.87 with 14 rows. `__CRT_INIT@12` (0x10001cc8) is also marked `LIBRARY`
now and excluded by `--nolib`; in the full report it remains at 0.7333 (the
remaining differences are the CRT callees `__ioinit`, `__setargv`,
`__setenvp`, `__cinit`, `__cexit`, `__ioterm`, `___crtGetEnvironmentStringsA`
and two .data globals).

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `WS_VRADIO.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `WS_VRADIO.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Develop cleanup (2027-01-02)

- `SET_TEXT`/`SET_STRING` use bounded `CopyMessageText` (`COMMON_H/message_text.h`), including negative-length clamping for bug #56 siblings; covered by `test/integration`.

## Original bug fixes (2027-01-02)

- #110: added constructors and Init resets initializing m_current/m_flags/m_lastWidth for VMENU/VCHECK/VRADIO/LIST before any message.
- #111: negative signed payload lengths are clamped to zero before all memcpy/strncpy paths; HMENU/VCHECK/VRADIO existing CopyMessageText/clamp paths verified with negative tests.
- #383: deliberately removes the two reference preloads (`cloud843.tf`, `sle\medium_fon.tf`) and keeps only `sline.tf` in `m_texture` (possible texture-cache slot side effect is intentionally dropped; reference loaded all three, last one overwrote `m_texture`); covered by `group3_ws_vradio_fields_texture_and_geometry_are_initialized` (one load, `sline.tf`).
- #511: constructors and Init zero-initialize rects/clip/area/m_visibleRows/m_hover/row rects before SET_RECT or first mouse/string messages.
- destructor deletes `ws_background` child (#510).
