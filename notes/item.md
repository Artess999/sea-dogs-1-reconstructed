# ITEM - inventory / event-driven item model entity

Status: **IN PROGRESS** (2026-12-14). First pass done: **16/16** module bodies
implemented and matched, `datacmp` 0 variables / 0 issues, `verexp` empty, all
three vtables 100, Rich set identical (`COMPILER-MATCH`), PE audit clean in the
module range. Fifteen rows are exact; the single open row is `ProcessMessage`
72.62, a compiler scheduling/layout tie-break with every statement, call and
branch present. The target flags add `/Ow`, which closed the scalar deleting
destructor (raw 91.30 -> 100) and raised `ProcessMessage` 65.48 -> 72.62
(Accuracy 97.84 -> 98.29).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.29%**, Progress **98.29%**, Implemented 16/16 (raw sum 15.726190, effective sum 15.726190) |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | ref `0x4502`, ours `0x4512` (16 bytes long) |
| `.rdata` | ref `0x88d`, accepted `0x88d` equal size; analysis `0x8ad` (debug directory) |
| `.data` | ref `0xde0`, ours `0xde0`; module string blocks equal in order and bytes |
| `.reloc` | ref `0x580`, ours `0x57a` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **two** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`; Rich identical including counts, `COMPILER-MATCH` |
| analysis parity | `.text` `0x4512` on both accepted and analysis builds |

## Inventory

`ref_inventory`: 124 bodies, **16 module**, 108 library, **0 unknown**; export
`0x10001150` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). The module's own code is the
prefix `0x10001000..0x100014bb`; `0x100014c0` is `??3` (operator delete).

| ref address | body | catalogue symbol / our symbol | row |
|---|---|---|---|
| 0x10001000 | `ITEM_BASE::ITEM_BASE` (69 B) | `??0ITEM_BASE@@QAE@XZ` | 100 |
| 0x10001050 | shared Entity scalar deleting destructor (32 B) | `??_GEntity@@UAEPAXI@Z` (PDB survivor) | 100 |
| 0x10001070 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001080 | folded `ret 8` zero body | `?f4@Entity@@UAEKKK@Z` (PDB survivor) | 100 |
| 0x10001090 | folded `ret 4` zero body | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` (PDB survivor) | 100 |
| 0x100010a0 | `xor eax,eax; ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100010b0 | base `Init`: `m_flags = 0x10; return 1` | `?Init@ITEM_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | six stores to `+0x140` | `?Set6@ITEM_BASE@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | `m_pos[index] = value` | `?SetValue@ITEM_BASE@@UAEKKM@Z` | 100 |
| 0x10001130 | folded `ret 4` zero body (base Realize/ProcessMessage) | `?Realize@ITEM_BASE@@UAEKK@Z` (row displays `ProcessMessage`) | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?f4@ITEM_BASE@@UAEKKK@Z` | 100 |
| 0x10001150 | `CreateEntity`: `new ITEM` (0x170), base ctor, derived vptr | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001180 | `Init(api)` (88 B) | `?Init@ITEM@@UAEKPAX@Z` | 100 |
| 0x100011e0 | ITEM scalar deleting destructor (inline dtor) | `??_EITEM@@UAEPAXI@Z` | 100 |
| 0x10001230 | `Realize(delta)` (52 B) | `?Realize@ITEM@@UAEKK@Z` | 100 |
| 0x10001270 | `ProcessMessage` (587 B) | `?ProcessMessage@ITEM@@UAEKPAUMESSAGE@@@Z` | 72.62 |

Three tables, contiguous in the reference at `0x10006098`, `0x100060c4` and
`0x100060e8`: **ITEM_BASE** (11 slots: Entity's 9 plus `SetValue`/`Set6`),
**Entity** (9 slots) and **ITEM** (11 slots: derived destructor/Init/Realize/
ProcessMessage with the inherited Entity/base slots). All three tables are 100%.

The module links two translation units (`0x0b/8447` x2): `BASE.cpp` first (base
class and export) and `ITEM.cpp` second (derived class), so the export sits
between the base methods and the derived bodies. The folded Entity stub link
order differs from the reference: our stubs are `f5` at `0x10001050`, `Init`
at `0x10001060`, the `ret 8` body at `0x10001070`, the `ret 4` body at
`0x10001080` and the scalar deleting destructor at `0x10001090` (the reference
has destructor, `Init`, `ret 8`, `ret 4`, `f5` in that order); our ITEM
destructor precedes `Init` (`0x10001180` / `0x100011d0`) while the reference
has `Init` first (`0x10001180` / `0x100011e0`). Reccmp matches by symbol and all
three vtables are 100.

## Object layout (0x170)

The 0x158 base prefix is the same shape as the FIRE1/FIRE2/MODEL family:

```
+0x004  m_id / +0x008 m_8 / +0x00C m_flags (0x10 base Init; ProcessMessage |= 0x802)
+0x010  long m_010        model handle (ctor -1; v06 result)
+0x014  m_14 / +0x018 m_18 (ctor 1) / +0x020 m_20 / +0x034 m_34
+0x084  m_84[0x40], zeroed by the ctor
+0x104  m_104[3], zeroed by the ctor
+0x110  float m_110[3] / +0x11C float m_11C[3] / +0x128 m_128[3]
+0x134  float m_134       v19 return value
+0x140  m_pos[3] / +0x14C m_dir[3], the Set6/SetValue block zeroed by the ctor
```

`ITEM` fields after the base:

```
+0x158  dword m_158       item selector (index 0..18 into the name table)
+0x15C  dword m_15C       second payload value returned by message type 0x15
+0x160  float m_160       time accumulator
+0x164  long  m_164       "fall" entity handle (v35 result)
+0x168  VAPI *m_api
+0x16C  SERVICE *m_service  context 2 (v59(v50(2)))
```

`ITEM_NODE` is the engine node resolved from `m_164` by `VAPI::v40`: target
dword at `+0x04`, the two 3-dword blocks at `+0x110`/`+0x11C` and the 3-dword
position block at `+0x140`.

## Interface slots

| offset | slot | use |
|---|---|---|
| API 0x8C | v35 | `v35("fall", 2, 0)` - spawn the model, returns handle |
| API 0xA0 | v40 | resolve handle to the `ITEM_NODE` pointer |
| API 0xB4 | event | cdecl `(api, cmd, target, id, fmt, ...)`; destructor cmd 0x0C, fmt 0 |
| API 0xB8 | event | cdecl; message cmd 0x0E, fmt `"lfffffff"`, 2, six floats, 0.5 |
| API 0xC8 | v50 | context kind 2 (renderer) |
| API 0xEC | v59 | context object -> `SERVICE *` |
| API 0x18 | v06 | `v06(1, name)` - load `inv_*.cff` handle |
| API 0x144 | v81 | `v81(m_id, node->m_04)`; `vapi.h` gained `v81(dword, dword)` |
| SERVICE 0x4C | v19 | `v19(m_handle, m_11C, m_110)` returns float scale into `m_134` |

## Behaviour

- **CreateEntity** (`0x10001150`): `operator new(0x170)`, calls `ITEM_BASE` ctor,
  stores the ITEM vtable; the export takes the unused `char *` argument.
- **Destructor** (inline, scalar deleting destructor `0x100011e0`): emits event
  slot `0xB4` `(api, 0x0C, 0, m_164, 0)`, restores the Entity vtable and calls
  operator delete when bit 0 of the flag is set.
- **`Init`** (`0x10001180`): stores `m_api`, rejects null; gets
  `m_service = v59(v50(2))`, rejects null; sets `m_flags = 0x10`, `m_160 = 0`,
  returns 1.
- **`Realize`** (`0x10001230`): `m_160 += (float)delta * 0.001f` (unsigned
  32-bit -> `fild qword` conversion) and returns 1.
- **`ProcessMessage`** (`0x10001270`): null returns 0; otherwise it builds the
  19-entry local name table (index 0 `"inv_gold.cff"`, 1..6 null, 7/8
  `"inv_box.cff"`, 9 `"inv_bochka.cff"`, 10 `"inv_linen.cff"`, 11
  `"inv_bochka.cff"`, 12 `"inv_box.cff"`, 13 `"inv_linen.cff"`, 14
  `"inv_box.cff"`, 15 `"inv_linen.cff"`, 16 `"inv_box.cff"`, 17
  `"inv_linen.cff"`, 18 `"inv_box.cff"`). For type `0x0E` it reads
  `m_158`/`m_15C` from payload dwords 0/1, spawns `"fall"` through
  `v35`/`v40` (storing the handle in `m_164`), writes payload dwords 2..4 to
  node `+0x140..+0x148`, emits API event `0xB8` cmd `0x0E` target `node->m_04`
  id 0 fmt `"lfffffff"` with `2, p5, p6, p7, p8, p9, p10, 0.5`, loads
  `m_handle = m_api->v06(1, names[m_158])` and returns 1 on `-1`; then calls
  `m_api->v81(m_id, node->m_04)`, sets `m_flags |= 0x802`, stores
  `m_134 = (float)m_service->v19(m_handle, m_11C, m_110)`, and copies
  `m_11C`/`m_110` into node `+0x11C`/`+0x110`. For type `0x15` payload dwords
  0/1 are two destination pointers that receive `m_158` and `m_15C`. All
  non-null paths return 1.
- **Base methods**: constructor zeroes `+0x84` (0x40), `+0x104` (0x0C) and
  `+0x140` (0x18), sets `m_18 = 1` and `m_handle = -1`; `Init` sets
  `m_flags = 0x10`; `Set6`/`SetValue` write the six-float block at `+0x140`;
  `Realize`/`ProcessMessage` return 0 (`ret 4`, folded); `f4` returns 1
  (`ret 8`).

## Data

- Target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` replace `/O2`'s `/Gf`
  string pooling so the repeated model-name literals stay separate blocks in
  `.data` at `0x10007030..0x100070f8` (`inv_gold.cff`, 7 x `inv_box.cff`,
  2 x `inv_bochka.cff`, 3 x `inv_linen.cff`, `fall`, `lfffffff`), matching the
  reference order and bytes; the `.data` section is `0xde0` on both sides.
- `.rdata` carries `0.001f` (`0x3a83126f`) at `0x10006114` and the double
  `0.5` event constant; accepted `.rdata` size equals `0x88d`. No `GLOBAL` or
  `STRING` marker is needed (`datacmp` 0).

## Residues

1. **`ProcessMessage` 72.62.** All statements, calls, branches and payload
   reads are present and behave identically. The difference is codegen
   scheduling/registers plus frame layout: the reference reserves an 8-byte
   spill slot for `&m_11C` across the `v19` call (`sub esp, 0x54` vs our
   `0x4c`), keeps `values` in `esi` with paired loads/increments in a
   different order, places the type-`0x15` block before the type-`0x0E` block
   with its own epilogue, and interleaves the node copy and `fstp` of the
   `v19` result differently. No instruction-category (call, branch or store) is
   missing.
2. **Folded Entity stub link order / text layout.** The shared zero bodies and
   scalar deleting destructor are permuted relative to the reference (see
   Inventory); the derived `Init`/destructor emission order is also reversed.
   Symbol matching and all three vtables are 100; `.text` is `0x4512` against
   `0x4502` (the `ProcessMessage` codegen above) and `.reloc` `0x57a` against
   `0x580`.

## Missed-method audit

`blindspots --module ITEM`: 124 procedures, annotated 22 at start, 0
interior-only, `gap-unexplained: 1` (**0 with non-padding bytes**), 0 strong
structure-only starts, 1 outside-IDA start (CRT, not game code).
`structure_audit`: no unexplained span lies in the module range
`0x10001000..0x100014bb`; all unexplained spans and the single outside-IDA
start are in the CRT range. All 16 module bodies carry markers on their real
starts.
