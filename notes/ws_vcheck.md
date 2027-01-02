# WS_VCHECK — first round record

Status: **CLOSED** (2026-12-17). 13 module functions, all implemented and
matched; `reccmp --nolib` Accuracy **100.00%** / Progress **100.00%**,
Implemented 13/13, all rows raw 100. `datacmp` 0 issues; `verexp` empty; both
vtables 100; `.text` `0x5582` and accepted `.rdata` `0x932` equal the
reference; Rich set **identical including counts** (`COMPILER-MATCH`); audit
clean. The target row carries `/Ow`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 13/13 |
| `datacmp --all` | 0 issues (6 variables, all matched) |
| analysis vs accepted `.text` | `0x5582` both, and `0x5582` in the reference |
| toolchain | VS6 SP3 (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472) + RTM `VC98\LIB`, `/ML`; Rich identical including counts (39 / 1 / 45 / 3 / **2** / 9 / 3) |

## Inventory

`python tools/recon/ref_inventory.py --target WS_VCHECK`: 139 bodies, **13
module**, 126 library, **0 unknown**; export `0x10001050`. IDA 139 / Ghidra 122,
crosscheck ok (121 same start, 18 ida-only).

2872 bytes of module code against 496 for `TOUCH`; `.text` is `0x5582` and the
rest is static CRT.

| ref address | body (report row) | catalogue symbol | row |
|---|---|---|---|
| 0x10001000 | floor of a `RECT_F` (4 floats) | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001050 | `CreateEntity` (`new 0x15D8`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001090 | `Entity::ProcessMessage(unsigned char *)`, `ret 4`, returns 0 | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x100010a0 | `Entity::Realize`, `ret 8`, returns 0 | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x100010b0 | `Entity::Init`, `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x100010c0 | `Entity::ProcessMessage(dword,dword,dword)`, `ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x100010d0 | `Entity` scalar deleting destructor (vptr → 0x100070bc) | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100010f0 | `WS_VCHECK::Init` (560 B) | `?Init@WS_VCHECK@@UAEHPAX@Z` | 100 |
| 0x10001320 | draw list (410 B) | `?DrawList@WS_VCHECK@@QAEXXZ` | 100 |
| 0x100014c0 | slot 4 `Realize`: `DrawList(); return 0` | `?Realize@WS_VCHECK@@UAEJKJ@Z` | 100 |
| 0x100014d0 | `ProcessMessage(unsigned char *)` (1338 B) | `?ProcessMessage@WS_VCHECK@@UAEJPAE@Z` | 100 |
| 0x10001a40 | slot 5 `ProcessMessage(dword,dword,dword)`: `WM_*` hit test (166 B) | `?ProcessMessage@WS_VCHECK@@UAEJKKK@Z` | 100 |
| 0x10001af0 | layout of row `index` (215 B) | `?Layout@WS_VCHECK@@QAEXJ@Z` | 100 |

## Contract facts proved by WS_VCHECK

- **Two translation units.** The reference links two module objects (`0x0b/8447`
  x2), and `RECT_F::Floor` is the first function in `.text` on its own, so the
  shared rectangle helper is built from `RECT_F.cpp` and the widget from
  `WS_VCHECK.cpp`. One file still gives the same code but only one Rich object.
- **No custom `DllMain`.** The CRT's default `DllMain` object supplies
  `DisableThreadLibraryCalls` (the reference imports it) and two Rich entries
  (one unmarked, one C). Our own `DllMain` replaced it and lost both, even
  after it imported the same function. See `AGENTS.md`.
- Removing the custom `DllMain` moved the ICF survivor for the `ret 8` stub:
  it now reports as `Entity::Realize` / `?Realize@Entity@@UAEJKJ@Z` at
  `0x100010a0`; the catalogue marker at `0x100010a0` names that current PDB
  survivor (other folded stubs: `0x10001090` `?ProcessMessage@Entity@@UAEJPAE@Z`,
  `0x100010b0` `?Init@Entity@@UAEHPAX@Z`, `0x100010c0`
  `?ProcessMessage@Entity@@UAEJKKK@Z`, `0x100010d0` `??_GEntity@@UAEPAXI@Z`).
  The folded name follows the current PDB, as `AGENTS.md` warns.

- Object size **0x15D8**; `CreateEntity` zeroes `+0x154`, `+0x15D4`, `+0x158`,
  `+0x15CC` and nothing else (no `memset`).
- The two tables are `0x10007098` (`WS_VCHECK`) and `0x100070BC` (`Entity`);
  `Entity::scalar deleting destructor` resets the vptr to the **base** table,
  so slot 0 is still the shared `Entity` scalar deleting destructor
  (`??_GEntity`). The class is `WS_VCHECK : Entity` with overrides in slots 1
  (`Init`), 4 (draw, `ret 8`), 5 (`WM_*`, `ret 0Ch`) and 6 (`ProcessMessage`).
- Field map: `+0x04` id, `+0x0C` visible, `+0x84` `VAPI*`, `+0x88` service
  (`api->0xEC`), `+0x8C` six faces of `0x20`, `+0x14C`/`+0x150` fonts,
  `+0x154` count, `+0x158` current, `+0x15C` 64 rows of `0x40`, `+0x115C` 64
  `WS_POS` of `0x10`, `+0x155C` 64 check bytes, `+0x159C`/`+0x15AC` two
  `RECT_F`, `+0x15BC` row height, `+0x15C0` background widget, `+0x15C4` flags,
  `+0x15C8` texture, `+0x15CC` last width, `+0x15D0`/`+0x15D4` target.
- `RECT_F` and `WS_POS` are `{left, right, bottom, top}`: the reference floors
  `[0],[4],[C],[8]` and scales `[0]/[4]` by the width and `[8]/[C]` by the
  height. `SetupList` writes `+0xC` first and `+8 = fontheight + +0xC + 4`.
- vapi slots used: `0x34`, `0x40`, `0x44`, `0x54`, `0x5C`, `0x6C`, `0x70`,
  `0x74`, `0x8C`, `0xB8`, `0xC8`, `0xEC`, `0xF8`; service slots `0x18`, `0x30`,
  `0x6C`, `0x70`.
- Slot `0xB8` is **not** a thiscall member: it is reached as a function pointer
  in the interface table and takes the interface pointer as its first stack
  argument, then `(cmd, target, id, fmt, ...)` with `"l"`, `"ll"`, `"s"`,
  `"lsl"` formats. Writing it as a plain cdecl call through
  `((void **)*(void **)api)[0xB8/4]` reproduces the reference sequence.
- `fild dword` (signed) conversions: `long` for the screen width and `int` for
  the two cursor words. `dword`/`float` declarations give `fild qword` and lose
  the row (Init 68.42, slot 5 66.67 before the fix).
- Folded names move: in earlier builds the `ret 4` / `ret 8` stubs were named
  `Entity::Execute` / `Entity::CreateState`; in the current report they are
  `Entity::ProcessMessage(unsigned char *)` / `Entity::Realize` (the other
  folded stubs are `Entity::Init` and
  `Entity::ProcessMessage(dword,dword,dword)`). The catalogue follows the
  **current** PDB.

## Residues

None. `ProcessMessage` was closed on 2026-12-17 (raw 100, all 395 instructions
and all 1338 bytes). What made the row exact:

- **`long size[2]` is a function-scope local declared before `head`.** Moving
  it from the `0x387` case block to the top before `MESSAGE_HEAD head;` moved
  the compiler's 4-byte temporary slot from `esp+0x20` to `esp+0x10`, putting
  the header copy at `esp+0x14`, `size[2]` at `esp+0x14`/`esp+0x18` and the
  x87 conversion temps at `esp+0x10`/`esp+0x14`. That fixed the 4-byte frame
  shift and also restored the `fld rowHeight; fadd m_area.left` order in both
  `m_pos` loops and the `0x38B` temporary slots.
- **`0x38F` binds the payload value to a named local.** Reading
  `dword checked = *cursor.words++;` and testing `if (checked)` makes VC6 put the
  loop count in `edx`, the constant `1` in `bl` and the value in `ecx`; the
  direct `if (*cursor.words++)` form used `ecx`/`dl`/`edi` and cost 8
  instructions in the register-role tie-break. With the named local the whole
  8-case body is exact.
- Earlier statement-order fixes remain in place: the `length >= 0x40` clamp runs
  after the `memset`, `fontHeight` is read after the two `m_pos` stores, the
  seven handlers are in reference emission order (`0x38E, 0x38F, 0x38A, 0x385,
  0x387, 0x388, 0x38B`), and the payload is walked through the typed
  `WS_VCHECK_MESSAGE_CURSOR` union.

## Contract facts added by the DrawList round

- vapi `0x30` (service `v12`) takes the **face pointer first, texture second**:
  the reference pushes the texture before the face. `vapi 0x54` (`v21`) takes
  `(font, rect, data, flag)` — the rect is pushed before the row pointer.
- The row rectangle is the **same local** as the `vapi 0x5C` argument: the
  reference copies `m_area` into it once, passes it, and the loop overwrites it
  per row (`rect = *(RECT_F *)&m_pos[i]`). Hoisting `rect` to function scope is
  what reproduces the reference's dead first copy (0.3454 -> 0.9944).
- A `RECT_F` stored from `WS_POS` must be a struct copy: four field assignments
  give a different instruction order in the loop.
- `g_widget` needs a `GLOBAL` marker (`0x10008980`); without it the load stays
  an absolute offset and `DrawList` caps at 0.9922.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: WS_VCHECK: acc 100.00->99.92 (d=-0.08) rows=15->15 fc=13->13 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x100014d0 match WS_VCHECK::ProcessMessage(unsigned char *):1.0000->WS_VCHECK::ProcessMessage(unsigned char *):0.9901

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **100.00%**, Progress **100.00%**, Implemented **13/13**; rows vs `baseline-batchG`: no score regression.
- `WS_VCHECK::ProcessMessage` restored by typed cursor pointer forms; row matches baseline.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `WS_VCHECK.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `WS_VCHECK.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Develop cleanup (2027-01-02)

- `SET_TEXT`/`SET_STRING` use bounded `CopyMessageText` (`COMMON_H/message_text.h`), including negative-length clamping for bug #56 siblings; covered by `test/integration`.

## Original bug fixes (2027-01-02)

- #110: added constructors and Init resets initializing m_current/m_flags/m_lastWidth for VMENU/VCHECK/VRADIO/LIST before any message.
- #111: negative signed payload lengths are clamped to zero before all memcpy/strncpy paths; HMENU/VCHECK/VRADIO existing CopyMessageText/clamp paths verified with negative tests.
- #146: clamped NOTIFY_STATE count to [0, WS_SELECTION_ITEM_COUNT] before writing m_checked.
- #383: deliberately removes the two reference preloads (`cloud843.tf`, `sle\medium_fon.tf`) and keeps only `sline.tf` in `m_texture` (possible texture-cache slot side effect is intentionally dropped; reference loaded all three, last one overwrote `m_texture`); covered by `group3_ws_vcheck_fields_texture_and_geometry_are_initialized` (one load, `sline.tf`).
- #511: constructors and Init zero-initialize rects/clip/area/m_visibleRows/m_hover/row rects before SET_RECT or first mouse/string messages.
- destructor deletes `ws_background` child (#510).
