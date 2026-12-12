# WS_VCHECK — first round record

Status: **IN PROGRESS** (2026-12-13). 13 module functions, all implemented,
Accuracy **95.27%**, Progress **95.27%**; `datacmp` 0 issues; both vtables 100.
Residues: `DrawList` 0.7470, `ProcessMessage` 0.7528, `Init` 0.8859.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **95.27%**, Progress **95.27%**, Implemented 13/13 |
| `datacmp --all` | 0 issues, 0 variables |
| analysis vs accepted `.text` | `0x5542` both |
| toolchain | VS6 RTM 12.00.8168; ref Rich products `0x0a`/`0x0b` build 8168, one `0x0b` build 8447 object |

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
| 0x100010f0 | `WS_VCHECK::Init` (560 B) | `?Init@WS_VCHECK@@UAEKPAX@Z` | 88.59 |
| 0x10001320 | draw list (410 B) | `?DrawList@WS_VCHECK@@QAEXXZ` | 74.70 |
| 0x100014c0 | slot 4: `DrawList(); return 0` | `?f4@WS_VCHECK@@UAEKKK@Z` | 100 |
| 0x100014d0 | `ProcessMessage` (1338 B) | `?ProcessMessage@WS_VCHECK@@UAEKPAUMESSAGE@@@Z` | 75.28 |
| 0x10001a40 | slot 5: `WM_*` hit test (166 B) | `?f5@WS_VCHECK@@UAEKKKK@Z` | 100 |
| 0x10001af0 | layout of row `index` (215 B) | `?Layout@WS_VCHECK@@QAEXJ@Z` | 100 |

## Contract facts proved by WS_VCHECK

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

1. **`WS_VCHECK::DrawList` 0.7470.** The loop now matches after the rect is a
   struct copy (`RECT_F rect = *(RECT_F *)&m_pos[i];`, 0.3454 -> 0.7470): the
   reference copies four dwords into the stack local and interleaves `fld`/`fadd
   10` with the copies, ours defers the `fadd` past the last copy. The
   `vapi 0x5C` argument copy is also shorter here: the reference writes all four
   dwords twice (once to the stack local at `[esp+2C]`, once to the outgoing
   argument area), ours writes them once.
2. **`WS_VCHECK::ProcessMessage` 0.7528.** All seven real handlers are
   implemented. Two source facts moved the row: (a) the switch is on
   `msg.type`, not `msg.command`; (b) VC6 emits the case bodies in the order
   written, and the reference's order is `0x38E, 0x38F, 0x38A, 0x385, 0x387,
   0x388, 0x38B` (0.1862 -> 0.7528 when the source follows it). The default
   target is the shared `return 0` tail, so only case `0x38B` reaches
   `Layout(m_current)`. Residue: the reference keeps the payload pointer in
   `esi` (`add esi,0x10`) and copies the header through it; ours reloads the
   argument from `[esp+4]` before the frame and uses `edx`.
3. **`WS_VCHECK::Init` 0.8859.** The reference keeps the zero constant in `ebx`
   and interleaves the three `v06` texture loads with the six per-face zero
   stores; ours keeps zero in `edi` and runs all stores before the loads. The
   emitted `rep stosd` of `0x30` dwords at `+0x8C` shows `memset(m_face, 0,
   sizeof(m_face))` is source, not an initializer.

## What a new witness would have to show

- The exact source shape of a by-value `RECT_F` argument that VC6 copies twice
  (the dead `[esp+2C..38]` stores), without adding a live temporary.
- `_floor` needs a `LIBRARY` marker (`0x10001c20`): without it the four call
  targets stayed absolute and the row scored 81.82.