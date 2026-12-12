# WS_VCHECK — first round record

Status: **IN PROGRESS** (2026-12-13). 13 module functions, 12 implemented,
Accuracy **85.30%**, Progress **78.74%**; `datacmp` 0 issues; both vtables 100;
`Implemented` 12/13 — `RECT_F::Floor` is not emitted until `ProcessMessage`
calls it (debt, see `docs/unmarked-debt.md`).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **85.30%**, Progress **78.74%**, Implemented 12/13 |
| `datacmp --all` | 0 issues, 0 variables |
| analysis vs accepted `.text` | `0x4622` both |
| toolchain | VS6 RTM 12.00.8168; ref Rich products `0x0a`/`0x0b` build 8168, one `0x0b` build 8447 object |

## Inventory

`python tools/recon/ref_inventory.py --target WS_VCHECK`: 139 bodies, **13
module**, 126 library, **0 unknown**; export `0x10001050`. IDA 139 / Ghidra 122,
crosscheck ok (121 same start, 18 ida-only).

2872 bytes of module code against 496 for `TOUCH`; `.text` is `0x4622` and the
rest is static CRT.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | floor of a `RECT_F` (4 floats) | `?Floor@RECT_F@@QAEXXZ` | not emitted |
| 0x10001050 | `CreateEntity` (`new 0x15D8`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001090 | `ret 4`, returns 0 (folded) | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x100010a0 | `ret 8`, returns 0 (folded) | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x100010b0 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x100010c0 | `ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100010d0 | `Delete` (vptr → 0x100070bc) | `?Delete@Entity@@UAEKK@Z` | 100 |
| 0x100010f0 | `WS_VCHECK::Init` (560 B) | `?Init@WS_VCHECK@@UAEKPAX@Z` | 88.59 |
| 0x10001320 | draw list (410 B) | `?DrawList@WS_VCHECK@@QAEXXZ` | 34.54 |
| 0x100014c0 | slot 4: `DrawList(); return 0` | `?f4@WS_VCHECK@@UAEKKK@Z` | 100 |
| 0x100014d0 | `ProcessMessage` (1338 B) | `?ProcessMessage@WS_VCHECK@@UAEKPAUMESSAGE@@@Z` | 0.48 |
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

1. **`WS_VCHECK::DrawList` 34.54.** Structure matches; the by-value `RECT_F`
   copy for `vapi 0x5C` differs. The reference builds the argument through
   `ecx` (`lea eax,[esi+0x159C]`, `mov ecx,eax`, four `[eax]`/`[ecx+4]` reloads)
   and keeps both the rect and the row pointer in registers; ours copies through
   `edx` and drops the reloads. Also ours hoists `m_pos[i].left + 10.0f` before
   the `m_checked[i]` test's stores; the reference stores all four fields first.
2. **`WS_VCHECK::Init` 88.59.** The reference keeps the zero constant in `ebx`
   and interleaves the three `v06` texture loads with the six per-face zero
   stores; ours keeps zero in `edi` and runs all stores before the loads. The
   emitted `rep stosd` of `0x30` dwords at `+0x8C` shows `memset(m_face, 0,
   sizeof(m_face))` is source, not an initializer.
3. **`WS_VCHECK::ProcessMessage` 0.48.** Stub (`if (!message) return -1;
   return 0;`) for this round. The reference switches on `command - 0x385`
   (eleven cases, seven real: `0x385`, `0x387`, `0x388`, `0x38A`, `0x38B`,
   `0x38E`, `0x38F`), and it is the only caller of `RECT_F::Floor`.
4. **`RECT_F::Floor` is unmatched** (debt) until `ProcessMessage` calls it.
