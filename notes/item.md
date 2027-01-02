# ITEM - inventory / event-driven item model entity

Status: **CLOSED** (2026-12-14). `reccmp --nolib` is **100.00% / 100.00%**,
Implemented **16/16**, `datacmp` 0 variables / 0 issues, `verexp` empty, all
three vtables 100, Rich identical (`COMPILER-MATCH`), PE audit clean in the
module range. Every module body is exact. The only differences left are
link-order/section-layout diagnostics outside acceptance (folded Entity stub
order and `.reloc` size; see below).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 16/16 (raw sum 16.000000, effective sum 16.000000) |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x4502` on both sides |
| `.rdata` | ref `0x88d`, accepted `0x88d` equal size; analysis `0x8ad` (debug directory) |
| `.data` | `0xde0` on both sides; module string blocks equal in order and bytes |
| `.reloc` | ref `0x580`, ours `0x57a` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **two** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`; Rich identical including counts, `COMPILER-MATCH` |
| analysis parity | `.text` `0x4502` on both accepted and analysis builds |

## Inventory

`ref_inventory`: 124 bodies, **16 module**, 108 library, **0 unknown**; export
`0x10001150` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). The module's own code is the
prefix `0x10001000..0x100014bb`; `0x100014c0` is `??3` (operator delete).

| ref address | body | catalogue symbol / our symbol | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY::GAME_ENTITY` (69 B) | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | shared Entity scalar deleting destructor (32 B) | `??_GEntity@@UAEPAXI@Z` (PDB survivor) | 100 |
| 0x10001070 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001080 | folded `ret 8` zero body (Entity Realize) | `?Realize@Entity@@UAEJKJ@Z` (PDB survivor) | 100 |
| 0x10001090 | folded `ret 4` zero body (Entity ProcessMessage) | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x100010a0 | `xor eax,eax; ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x100010b0 | base `Init`: `m_flags = 0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | six stores to `+0x140` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | `m_pos[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001130 | folded `ret 4` zero body (base Execute) | `?Execute@GAME_ENTITY@@UAEJK@Z` (row displays `GAME_ENTITY::ProcessMessage`) | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | `CreateEntity`: `new ITEM` (0x170), base ctor, derived vptr | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001180 | `Init(api)` (88 B) | `?Init@ITEM@@UAEHPAX@Z` | 100 |
| 0x100011e0 | ITEM scalar deleting destructor (inline dtor) | `??_EITEM@@UAEPAXI@Z` | 100 |
| 0x10001230 | `Execute(delta)` (52 B) | `?Execute@ITEM@@UAEJK@Z` | 100 |
| 0x10001270 | `ProcessMessage` (587 B) | `?ProcessMessage@ITEM@@UAEJPAE@Z` | 100 |

The report display rows are `GAME_ENTITY::GAME_ENTITY` (0x10001000),
`Entity::`scalar deleting destructor'` (0x10001050), `Entity::Init` (0x10001070),
`Entity::Realize` (0x10001080), `Entity::ProcessMessage(unsigned char *)`
(0x10001090), `Entity::ProcessMessage(unsigned long, unsigned long, unsigned
long)` (0x100010a0), `GAME_ENTITY::Init`/`SetAllValues`/`SetValue`/
`ProcessMessage`/`Realize` (0x100010b0..0x10001140), `ITEM::Init`
(0x10001180), `ITEM::`scalar deleting destructor'` (0x100011e0),
`ITEM::Execute` (0x10001230) and `ITEM::ProcessMessage` (0x10001270).

Three tables, contiguous in the reference at `0x10006098`, `0x100060c4` and
`0x100060e8`: **GAME_ENTITY** (11 slots: Entity's 9 plus `SetValue`/`SetAllValues`),
**Entity** (9 slots) and **ITEM** (11 slots: derived destructor/Init/Execute/
ProcessMessage with the inherited Entity/base slots). All three tables are 100%.

The module links two translation units (`0x0b/8447` x2): `BASE.cpp` first (base
class and export) and `ITEM.cpp` second (derived class), so the export sits
between the base methods and the derived bodies.

## Object layout (0x170)

The 0x158 base prefix is the same shape as the FIRE1/FIRE2/MODEL family:

```
+0x004  m_id / +0x008 m_8 / +0x00C m_flags (0x10 base Init; ProcessMessage |= 0x802)
+0x010  long m_010        model handle (ctor -1; v06 result)
+0x014  m_14 / +0x018 m_18 (ctor 1) / +0x020 m_20 / +0x034 m_34
+0x084  m_84[0x40], zeroed by the ctor
+0x104  m_104[3], zeroed by the ctor
+0x110  CVECTOR m_110 / +0x11C CVECTOR m_11C / +0x128 m_128[3]
+0x134  float m_134       v19 return value
+0x140  m_pos[3] / +0x14C m_dir[3], the SetAllValues/SetValue block zeroed by the ctor
```

`ITEM` fields after the base:

```
+0x158  dword m_itemIndex   item selector (index 0..18 into the name table)
+0x15C  dword m_itemAmount  goods amount returned by message type 0x15
+0x160  float m_elapsedTime time accumulator
+0x164  long  m_fallHandle  "fall" entity handle (v35 result)
+0x168  VAPI *m_api
+0x16C  SERVICE *m_service  context 2 (v59(v50(2)))
```

The engine node resolved from `m_fallHandle` by `VAPI::v40` is a canonical
`GAME_ENTITY` view: `m_id` at `+0x04`, `m_boundsA`/`m_boundsB` at
`+0x110`/`+0x11C` and the raw 3-dword position block `m_bits[0..2]` at `+0x140`.

## Interface slots

| offset | slot | use |
|---|---|---|
| API 0x8C | v35 | `v35("fall", 2, 0)` - spawn the model, returns handle |
| API 0xA0 | v40 | resolve handle to the `GAME_ENTITY *` node |
| API 0xB4 | event | cdecl `(api, cmd, target, id, fmt, ...)`; destructor cmd 0x0C, fmt 0 |
| API 0xB8 | event | cdecl; message cmd 0x0E, fmt `"lfffffff"`, 2, six floats, 0.5 |
| API 0xC8 | v50 | context kind 2 (renderer) |
| API 0xEC | v59 | context object -> `SERVICE *` |
| API 0x18 | v06 | `v06(1, name)` - load `inv_*.cff` handle |
| API 0x144 | v81 | `v81(m_id, node->m_04)`; `vapi.h` gained `v81(dword, dword)` |
| SERVICE 0x4C | v19 | `v19(m_handle, &m_11C, &m_110)` returns float scale into `m_134` |

## Behaviour

- **CreateEntity** (`0x10001150`): `operator new(0x170)`, calls the
  `GAME_ENTITY` ctor, stores the ITEM vtable; the export takes the unused
  `char *` argument.
- **Destructor** (inline, scalar deleting destructor `0x100011e0`): emits event
  slot `0xB4` `(api, 0x0C, 0, m_fallHandle, 0)`, restores the Entity vtable and calls
  operator delete when bit 0 of the flag is set.
- **`Init`** (`0x10001180`): stores `m_api`, rejects null; gets
  `m_service = v59(v50(2))`, rejects null; sets `m_flags = 0x10`, `m_elapsedTime = 0`,
  returns 1.
- **`Execute`** (`0x10001230`): `m_elapsedTime += (float)delta * 0.001f`
  (unsigned 32-bit -> `fild qword` conversion) and returns 1.
- **`ProcessMessage`** (`0x10001270`): null returns 0; otherwise it builds the
  19-entry local name table (index 0 `"inv_gold.cff"`, 1..6 null, 7/8
  `"inv_box.cff"`, 9 `"inv_bochka.cff"`, 10 `"inv_linen.cff"`, 11
  `"inv_bochka.cff"`, 12 `"inv_box.cff"`, 13 `"inv_linen.cff"`, 14
  `"inv_box.cff"`, 15 `"inv_linen.cff"`, 16 `"inv_box.cff"`, 17
  `"inv_linen.cff"`, 18 `"inv_box.cff"`). A `switch` on `message->head.type`
  lowers to the reference's block layout (type `0x15` block placed first,
  jumped over by the `0x0E` test). For type `0x0E` it reads
  `m_itemIndex`/`m_itemAmount` from payload dwords 0/1, spawns `"fall"` through
  `v35`/`v40` (storing the handle in `m_fallHandle`), writes payload dwords 2..4 to node `+0x140..+0x148`,
  emits API event `0xB8` cmd `0x0E` target `node->m_04` id 0 fmt `"lfffffff"`
  with `2, p5, p6, p7, p8, p9, p10, 0.5`, loads
  `m_handle = m_api->v06(1, names[m_itemIndex])` and returns 1 on `-1`; then calls
  `m_api->v81(m_id, node->m_04)`, sets `m_flags |= 0x802`, stores
  `m_134 = (float)m_service->v19(m_handle, &m_11C, &m_110)` and assigns the
  `CVECTOR` blocks `m_11C`/`m_110` to the node (the struct assignment is what
  reproduces the reference's 3-dword copies and the 8-byte spill slot). For
  type `0x15` payload dwords 0/1 are two destination pointers that receive
  `m_itemIndex` and `m_itemAmount`. All non-null paths return 1.
- **Base methods**: constructor zeroes `+0x84` (0x40), `+0x104` (0x0C) and
  `+0x140` (0x18), sets `m_18 = 1` and `m_handle = -1`; `Init` sets
  `m_flags = 0x10`; `SetAllValues`/`SetValue` write the six-float block at
  `+0x140`; `Execute`/`ProcessMessage` return 0 (`ret 4`, folded); `Realize`
  returns 1 (`ret 8`).

## Data

- Target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` replace `/O2`'s `/Gf`
  string pooling so the repeated model-name literals stay separate blocks in
  `.data` at `0x10007030..0x100070f8` (`inv_gold.cff`, 7 x `inv_box.cff`,
  2 x `inv_bochka.cff`, 3 x `inv_linen.cff`, `fall`, `lfffffff`), matching the
  reference order and bytes; the `.data` section is `0xde0` on both sides.
- `.rdata` carries `0.001f` (`0x3a83126f`) at `0x10006114` and the double
  `0.5` event constant; accepted `.rdata` size equals `0x88d`. The 15
  model-name literals are catalogued as `STRING` markers in reference address
  order (`datacmp` 0; no `GLOBAL` marker is needed).

## Differences outside acceptance

- **Folded Entity stub link order / `.reloc`.** Our folded stubs are placed
  `f5` at `0x10001050`, `Init` at `0x10001060`, the `ret 8` body at
  `0x10001070`, the `ret 4` body at `0x10001080` and the scalar deleting
  destructor at `0x10001090`; the reference order is destructor, `Init`,
  `ret 8`, `ret 4`, `f5`. Our derived scalar deleting destructor precedes
  `Init` (`0x10001180`/`0x100011d0`) against the reference's `Init`/destructor
  order (`0x10001180`/`0x100011e0`). Reccmp matches by symbol, all rows are
  100 and `.text` size is equal (`0x4502`); `.reloc` is `0x57a` against
  `0x580`. This is a link-order difference, not a behavioural one.

## Missed-method audit

`blindspots --module ITEM`: 124 procedures, annotated 22 at start, 0
interior-only, `gap-unexplained: 1` (**0 with non-padding bytes**), 0 strong
structure-only starts, 1 outside-IDA start (CRT, not game code).
`structure_audit`: no unexplained span lies in the module range
`0x10001000..0x100014bb`; all unexplained spans and the single outside-IDA
start are in the CRT range. All 16 module bodies carry markers on their real
starts.

- The node/base bound and position/direction blocks use the original common
  `CVECTOR` (`COMMON_H/cvector.h`); GetBounds receives `.v` pointers and
  SetValue indexes `v[3]`. The closed target stays at 100.00%.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: ITEM: acc 100.00->99.74 (d=-0.26) rows=19->19 fc=16->16 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10001270 match ITEM::ProcessMessage:1.0000->ITEM::ProcessMessage:0.9588
ITEM ProcessMessage uses typed cursor Peek+Skip (`ReadWord` replaced) and `PeekPointer`; remaining diff is load/store scheduling tie-break.

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **100.00%**, Progress **100.00%**, Implemented **16/16**; rows vs `baseline-batchG`: no score regression.
- `ITEM::ProcessMessage` restored by the typed cursor pointer forms; row matches baseline.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `BASE.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Original bug fixes (2027-01-02)

- #150: Added ITEM_SPRITE_NAME_COUNT bound and null-entry guard before indexing names[] and calling LoadResourceByName.
- #151: Added ITEM constructor initializing index/amount/elapsed/fallHandle/api/service and guarded the destructor delete-entity call on non-null API and valid handle.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
