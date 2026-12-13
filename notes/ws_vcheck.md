# WS_VCHECK — first round record

Status: **IN PROGRESS** (2026-12-13). 13 module functions, all implemented,
Accuracy **98.75%**, Progress **98.75%**; `datacmp` 0 issues (1 variable,
matched); both vtables 100; `.text` `0x5582`, equal to the reference; Rich set
**identical including counts** (`COMPILER-MATCH`). `DrawList` is exact.
Residues: `Init` 0.9539 and `ProcessMessage` 0.8712.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.75%**, Progress **98.75%**, Implemented 13/13 |
| `datacmp --all` | 0 issues, 1 variable (`g_widget`, matched) |
| analysis vs accepted `.text` | `0x5582` both, and `0x5582` in the reference |
| toolchain | VS6 SP3 (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472) + RTM `VC98\LIB`, `/ML`; Rich identical including counts (39 / 1 / 45 / 3 / **2** / 9 / 3) |

## Inventory

`python tools/recon/ref_inventory.py --target WS_VCHECK`: 139 bodies, **13
module**, 126 library, **0 unknown**; export `0x10001050`. IDA 139 / Ghidra 122,
crosscheck ok (121 same start, 18 ida-only).

2872 bytes of module code against 496 for `TOUCH`; `.text` is `0x4622` and the
rest is static CRT.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | floor of a `RECT_F` (4 floats) | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001050 | `CreateEntity` (`new 0x15D8`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001090 | `ret 4`, returns 0 (folded) | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x100010a0 | `ret 8`, returns 0 (folded) | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x100010b0 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x100010c0 | `ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100010d0 | `Delete` (vptr → 0x100070bc) | `?Delete@Entity@@UAEKK@Z` | 100 |
| 0x100010f0 | `WS_VCHECK::Init` (560 B) | `?Init@WS_VCHECK@@UAEKPAX@Z` | 95.39 |
| 0x10001320 | draw list (410 B) | `?DrawList@WS_VCHECK@@QAEXXZ` | 100 |
| 0x100014c0 | slot 4: `DrawList(); return 0` | `?f4@WS_VCHECK@@UAEKKK@Z` | 100 |
| 0x100014d0 | `ProcessMessage` (1338 B) | `?ProcessMessage@WS_VCHECK@@UAEKPAUMESSAGE@@@Z` | 88.34 |
| 0x10001a40 | slot 5: `WM_*` hit test (166 B) | `?f5@WS_VCHECK@@UAEKKKK@Z` | 100 |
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
  `?f4@Entity@@UAEKKK@Z` disappeared and `?CreateState@Entity@@UAEKKK@Z`
  serves the slot, so the catalogue marker at `0x100010a0` names it. The
  folded name follows the current PDB, as `AGENTS.md` warns.

- Object size **0x15D8**; `CreateEntity` zeroes `+0x154`, `+0x15D4`, `+0x158`,
  `+0x15CC` and nothing else (no `memset`).
- The two tables are `0x10007098` (`WS_VCHECK`) and `0x100070BC` (`Entity`);
  `Delete` resets the vptr to the **base** table, so slot 0 is still the shared
  `Entity::Delete`. The class is `WS_VCHECK : Entity` with overrides in slots 1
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
  the row (Init 68.42, f5 66.67 before the fix).
- Folded names move: the `ret 4` / `ret 8` stubs were `Entity::Execute` /
  `Entity::CreateState` in the first build and `Entity::ProcessMessage` /
  `Entity::f4` after `Init` changed. The catalogue follows the **current** PDB.

## Residues

1. **`WS_VCHECK::Init` 0.9539.** Three scheduler differences, each "the
   reference hoists the next call's setup above the preceding stores, ours
   leaves it after them":
   - `push ebx` for `api 0x34` sits before `m_visible`/`m_font`/`m_count`;
   - the vtable load for `api 0xF8` sits before `push 1`;
   - the vtable load and `push "cloud843.tf"` for the first `v06` sit before the
     six zero stores, and each `m_texture = ...` store lands after the *next*
     call's setup.

   Source shapes tried and rejected by the score: call before the stores
   (0.9373), stores reordered (0.9241), zero stores before the one stores
   (0.9241), the block as a separate member (0.6378, not inlined), a local
   `SERVICE *` (0.9079), `/G6` (0.8618), `/GX-` (unchanged). The remaining
   four instructions added: `long size[2]` for `api 0x74` (0.8859 -> 0.9439;
   `long width` gives a 4-byte local and no `sub esp,8`) and `m_current = 0;`
   before `Layout(0)` (0.9439 -> 0.9539).
2. **`WS_VCHECK::ProcessMessage` 0.8834.** Two statement-order facts of `0x38B`
   were still wrong: the `len >= 0x40` clamp runs **after** the `memset` (not
   between the payload read and the fill), and `fontHeight` is read **after**
   the two `m_pos` stores, not before them. Each moved the row (0.8712 ->
   0.8785 -> 0.8834). All seven handlers implemented; the
   switch is on `msg.type`, the case bodies are written in the reference's
   emission order (`0x38E, 0x38F, 0x38A, 0x385, 0x387, 0x388, 0x38B`), and only
   `0x38B` reaches `Layout(m_current)`. The payload must be a **walking pointer**
   (`*arg++` in `0x387`/`0x388`/`0x38B`/`0x38F`, `arg[i]` in `0x385`/`0x38A`):
   with indexed access alone VC6 folds the payload to `[message+0x10+i*4]` and
   the prologue loses the reference's `mov ecx,esi; add esi,0x10` (0.7528 ->
   0.8712). Residues: the local frame is shifted by 4 bytes (the reference keeps
   the compiler's `0x38B` FP temporary at `esp+0x10` and puts the header copy at
   `esp+0x14`; ours puts the copy at `esp+0x10` and the temporary at `esp+0x20`),
   and three scheduling nits (`m_flags` store, the `len >= 0x40` clamp against
   the `memset`, the `g_widget` load). Rejected: `long count`/`long n` hoisted,
   `MESSAGE_HEAD` declared first, `m_flags` assigned inside the call (all
   unchanged or worse); hoisting `long size[2]` overshoots by 8.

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