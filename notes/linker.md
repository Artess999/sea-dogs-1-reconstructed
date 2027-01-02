# Linker - first round record

Status: **CLOSED** (2026-12-17). 16 module functions, all implemented and
matched; `reccmp --nolib` Accuracy **100.00%** / Progress **100.00%**,
Implemented 16/16. All sixteen rows are raw 100. `datacmp` 0 issues; `verexp` empty; all three vtables
100; `.text` **0x4472 = the reference**, `.rdata`/`.data`/`.reloc` identical;
Rich set identical including counts (`COMPILER-MATCH`); audit clean. Target
flag `/Ow`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 16/16 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x4472` on both sides (equal to the reference) |
| `.rdata` / `.data` / `.reloc` | identical (`0x88f` / `0xd00` / `0x558`) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flag `/Ow`; Rich identical including counts (39 / 1 / 45 / 3 / **2** / 9 / 3) |
| structure audit | `gap-unexplained` 0, 0 strong structure-only starts; every span in the module range is a body |

## Inventory

`python tools/recon/ref_inventory.py --target Linker`: 124 bodies, **16 module**,
108 library, **0 unknown**; export `0x10001130`. IDA 124 / Ghidra 103,
crosscheck ok (22 IDA-only).

| ref address | report row | body / our symbol | recompiled | row |
|---|---|---|---|---|
| 0x10001000 | `GAME_ENTITY::GAME_ENTITY` | constructor (69 B); `??0GAME_ENTITY@@QAE@XZ` | 0x10001000 | 100 |
| 0x10001050 | `Entity::Init` | `mov eax,1; ret 4`; `?Init@Entity@@UAEHPAX@Z` | 0x10001060 | 100 |
| 0x10001060 | `Entity::ProcessMessage(unsigned char *)` | `ret 4`, returns 0 (folded); `?ProcessMessage@Entity@@UAEJPAE@Z` | 0x10001080 | 100 |
| 0x10001070 | `Entity::Realize` | `ret 8` (folded); `?Realize@Entity@@UAEJKJ@Z` | 0x10001070 | 100 |
| 0x10001080 | `Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)` | `ret 0Ch`; `?ProcessMessage@Entity@@UAEJKKK@Z` | 0x10001050 | 100 |
| 0x10001090 | `GAME_ENTITY::Init` | `m_flags = 0x10; return 1`; `?Init@GAME_ENTITY@@UAEHPAX@Z` | 0x10001090 | 100 |
| 0x100010a0 | `GAME_ENTITY::ProcessMessage` | `ret 4`, returns 0 (folded ret-4 pair; annotation/PDB symbol `?Execute@GAME_ENTITY@@UAEJK@Z`) | 0x100010a0 | 100 |
| 0x100010b0 | `GAME_ENTITY::SetAllValues` | six dwords into `+0x140`; `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 0x100010b0 | 100 |
| 0x10001100 | `GAME_ENTITY::SetValue` | `m_pos[index] = value`; `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 0x10001100 | 100 |
| 0x10001120 | `GAME_ENTITY::Realize` | `mov eax,1; ret 8`; `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 0x10001120 | 100 |
| 0x10001130 | `CreateEntity` | `new 0x178`; `?CreateEntity@@YAPAVEntity@@PAD@Z` | 0x10001130 | 100 |
| 0x10001160 | ``LINKER::`scalar deleting destructor'`` | deleting destructor (32 B); `??_GLINKER@@UAEPAXI@Z` | 0x10001160 | 100 |
| 0x10001180 | `LINKER::Init` | `Init` (101 B); `?Init@LINKER@@UAEHPAX@Z` | 0x10001180 | 100 |
| 0x100011f0 | `LINKER::ProcessMessage` | `ProcessMessage` (150 B); `?ProcessMessage@LINKER@@UAEJPAE@Z` | 0x100011f0 | 100 |
| 0x10001290 | `LINKER::Update` | `Update` (183 B); `?Update@LINKER@@QAEXXZ` | 0x10001290 | 100 |
| 0x10001350 | `LINKER::Execute` | `Execute` (221 B); `?Execute@LINKER@@UAEJK@Z` | 0x10001350 | 100 |

Vtables: **0x10006098** `GAME_ENTITY` (11 slots), **0x100060c4** `Entity`
(9 slots), **0x100060e8** `LINKER` (11 slots). Same class chain as MODEL:
`Entity` <- `GAME_ENTITY` (adds `SetValue` and `SetAllValues`) <- `LINKER`
(overrides `Init`, `Execute` and `ProcessMessage`). The factory constructs the
base out of line and overwrites the vptr with the `LINKER` table, so the base
constructor stores only its own vptr.

## Contract facts

- **Object 0x178.** The `GAME_ENTITY` prefix is the same 0x158 as MODEL's base
  (`+0x04` id, `+0x0C` flags, `+0x10` handle, `+0x140`/`+0x14C` the two float[3]
  the setters write). The derived `LINKER` part: `+0x158` `m_nodeId` from the
  message, `+0x15C` `m_texture` from `node->m_handle`, `+0x160` `m_frameIndex`
  from the second message word, `+0x164`/`+0x168`/`+0x16C` `m_offset`,
  `+0x170` `m_api`, `+0x174` `m_service`.
- **`Init`** stores the api, takes the service with
  `m_api->GetService(m_api->GetLayerId(), 2)` (both calls through the stored
  member), then sets `m_texture = INVALID_TEXTURE`, `m_nodeId = -1`,
  `m_frameIndex = -1`, `m_flags = 0x11`, and zeroes `m_offset`. It does **not**
  check the api or the service (unlike MODEL).
- **Message type 0x0E** carries five dwords at `+0x10`: `m_nodeId`,
  `m_frameIndex` and a three-float `m_offset`. They are copied **before** the
  `v40` lookup, because the lookup uses the new node id. The source walks them
  with the typed `MESSAGE_PAYLOAD_CURSOR` helper (`PeekWord`/`SkipWords` then
  `PeekFloat`/`SkipWords`); the final pointer increment is dead and removed by
  VC6, so the reference shows three `add eax,4` and reads the z value at
  `[eax+4]`. A hit stores `node->m_handle` into `m_texture`; then `Update()`
  runs. Every path returns 1.
- **`Update`** takes the node's matrix from the service slot 0x54
  (`GetTrack(&vertexData, &triangleData, m_texture, m_frameIndex)`), subtracts
  the matrix translation from the local offset and rotates the remainder:
  `x*m00 + y*m10 + z*m20` per axis (the reference's field order at
  +0x54/+0x64/+0x74 with the translation at +0x84).
- **`Execute`** returns 0 while `m_texture < 0` or `m_frameIndex < 0` (or
  `GetTrack` returns null), then transforms the offset **forward** through the
  same matrix into `m_pos` at `+0x140` and returns 1.
- **Two module objects, one source.** `.text` now equals the reference byte for
  byte in size, and `.rdata`/`.data` match with `Linker.cpp` alone, so the
  second `0x0b/8447` object carries no code and no data; `LINKER_TU2.cpp` holds
  it (removing it drops `.text` by 48 bytes and the Rich count to 1).
- **No `RECT_F` here**: adding the shared rectangle unit grows `.rdata`/`.data`
  and breaks section parity, as in MODEL.

## Residues

- `Init` exact (100, 2026-12-17): `/Ow` puts the `m_api = api` store in the
  reference slot. The first call must go through the stored member too:
  `m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);` only
  then does VC6 call both `GetLayerId` and `GetService` through the vtable
  held in `edi`; using the `api` parameter for the first call inserts an extra
  `mov eax, edi` before `call [eax+0xc8]`.
- `ProcessMessage` exact (100, 2026-12-17): the struct-pointer rewrite lost the
  cursor walk (0.7907). With the typed `MESSAGE_PAYLOAD_CURSOR` helper
  (`SetPosition`, `PeekWord`/`PeekFloat`, `SkipWords`) the message payload
  stays in `eax` (`add eax,0x10` before the head copy); target flag `/Ow` lets
  the scheduler hoist the second load before the increment as in the reference.
  Without `/Ow` the row is 45 instructions but 40/45 matching (0.9111), with
  loads sinking after each `add`; with `/Ow` the whole 150-byte body,
  including the `v40` call and `Update()` tail, is exact.
- `Execute` exact (100, 2026-12-26): a reusable local `float dot` accumulates
  the first two products with `=` then `+=` and the assignment adds the
  remaining product plus translation. The reference FPU order is
  `y*m10 + z*m20 + x*m00 + tx` for X and `y*m1k + x*m0k + z*m2k + ty/z` for
  Y/Z; the flat one-line sums canonicalised to a different pair order
  (Z before Y) at 88.06. The local accumulator reproduces the reference
  instruction stream exactly and closes the last raw row.
- `__DllMainCRTStartup@12` is a **library** row: the reference's PE entry
  (0x10001551) is marked `LIBRARY` in the catalogue, the same way TOUCH marks
  0x100013f1. Without that marker reccmp reports the entry point as a function
  row and drags the accuracy for code nobody reconstructs (it was 99.05 before
  the marker, 99.17 after).

## ICF naming

`0x10001060` keeps `?ProcessMessage@Entity@@UAEJPAE@Z` on the folded Entity
ret-4 body; `0x10001070` `?Realize@Entity@@UAEJKJ@Z`; `0x10001080`
`?ProcessMessage@Entity@@UAEJKKK@Z`; `0x100010a0` has report row
`GAME_ENTITY::ProcessMessage` with the folded annotation/PDB survivor
`?Execute@GAME_ENTITY@@UAEJK@Z`; the deleting destructor keeps `??_GLINKER`. As
in MODEL, re-check those names after any change that reorders COMDATs.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `Linker.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Original bug fixes (2027-01-02)

- #119: LINKER::Init returns failure for null api or null service before using them.
- #120: every listed ProcessMessage guards NULL pData before dereferencing it; Shadow also guards missing api, Tornado guards missing coordinator/smoke, FOUNTAIN guards missing sound service.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
