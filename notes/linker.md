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

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `LINKER_BASE` constructor (69 B) | `??0LINKER_BASE@@QAE@XZ` | 100 |
| 0x10001050 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001060 | `ret 4`, returns 0 (folded) | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001070 | `ret 8` (folded) | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x10001080 | `ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001090 | `m_flags = 0x10; return 1` | `?Init@LINKER_BASE@@UAEKPAX@Z` | 100 |
| 0x100010a0 | `ret 4`, returns 0 (folded) | `?ProcessMessage@LINKER_BASE@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x100010b0 | six dwords into `+0x140` | `?Set6@LINKER_BASE@@UAEKKKKKKK@Z` | 100 |
| 0x10001100 | `m_pos[index] = value` | `?SetValue@LINKER_BASE@@UAEKKM@Z` | 100 |
| 0x10001120 | `mov eax,1; ret 8` | `?f4@LINKER_BASE@@UAEKKK@Z` | 100 |
| 0x10001130 | `CreateEntity` (`new 0x178`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001160 | deleting destructor (32 B) | `??_GLINKER@@UAEPAXI@Z` | 100 |
| 0x10001180 | `Init` (101 B) | `?Init@LINKER@@UAEKPAX@Z` | 100 |
| 0x100011f0 | `ProcessMessage` (150 B) | `?ProcessMessage@LINKER@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001290 | `Update` (183 B) | `?Update@LINKER@@QAEXXZ` | 100 |
| 0x10001350 | `Execute` (221 B) | `?Execute@LINKER@@UAEKK@Z` | 100 |

Vtables: **0x10006098** `LINKER_BASE` (11 slots), **0x100060c4** `Entity`
(9 slots), **0x100060e8** `LINKER` (11 slots). Same class chain as MODEL:
`Entity` <- `LINKER_BASE` (adds `SetValue` and `SetAllValues`) <- `LINKER` (overrides
`Init`, `Execute` and `ProcessMessage`). The factory constructs the base out of
line and overwrites the vptr with the `LINKER` table, so the base constructor
stores only its own vptr.

## Contract facts

- **Object 0x178.** The `LINKER_BASE` prefix is the same 0x158 as MODEL's base
  (`+0x04` id, `+0x0C` flags, `+0x10` handle, `+0x140`/`+0x14C` the two float[3]
  the setters write). The derived part: `+0x158` node id from the message,
  `+0x15C` the node's own id (`v40(node)->[0x10]`), `+0x160` a second id from
  the message, `+0x164`/`+0x168`/`+0x16C` the local offset, `+0x170` `VAPI *`,
  `+0x174` the service object.
- **`Init`** stores the api, takes the service with `api->0xEC(api->0xC8(2))`
  (again: first call through the parameter, second through the member), then
  `m_15C = m_158 = m_160 = -1`, `m_flags = 0x11`, and zeroes the offset. It does
  **not** check the api or the service (unlike MODEL).
- **Message type 0x0E** carries five dwords at `+0x10`: the node id, a second
  id and a three-float offset. They are copied **before** the `v40` lookup,
  because the lookup uses the new node id. The source walks them with the typed
  `LINKER_MESSAGE_CURSOR` union: two `*cursor.words++` reads, then two
  `*cursor.floats++` reads and a final `*cursor.floats` (the final pointer
  increment is dead and removed by VC6, so the reference shows three `add
  eax,4` and reads the z value at `[eax+4]`). A hit stores `[node+0x10]` into
  `m_15C`; then `Update()` runs. Every path returns 1.
- **`Update`** takes the node's matrix from the service slot 0x54
  (`v21(&a, &b, m_15C, m_160)`), subtracts the matrix translation from the
  local offset and rotates the remainder: `x*m00 + y*m10 + z*m20` per axis
  (the reference's field order at +0x54/+0x64/+0x74 with the translation at
  +0x84).
- **`Execute`** returns 0 while `m_15C < 0` or `m_160 < 0`, then transforms the
  offset **forward** through the same matrix into `m_pos` at `+0x140` and
  returns 1.
- **Two module objects, one source.** `.text` now equals the reference byte for
  byte in size, and `.rdata`/`.data` match with `Linker.cpp` alone, so the
  second `0x0b/8447` object carries no code and no data; `LINKER_TU2.cpp` holds
  it (removing it drops `.text` by 48 bytes and the Rich count to 1).
- **No `RECT_F` here**: adding the shared rectangle unit grows `.rdata`/`.data`
  and breaks section parity, as in MODEL.

## Residues

- `Init` exact (100, 2026-12-17): `/Ow` puts the `m_170 = api` store in the
  reference slot. The first call must go through the stored member too:
  `m_174 = (SERVICE *)((VAPI *)m_170)->v59(((VAPI *)m_170)->v50(2));` only
  then does VC6 call both `v50` and `v59` through the vtable held in `edi`;
  using the `api` parameter for the first call inserts an extra
  `mov eax, edi` before `call [eax+0xc8]`.
- `ProcessMessage` exact (100, 2026-12-17): the struct-pointer rewrite lost the
  cursor walk (0.7907). With the typed `LINKER_MESSAGE_CURSOR` union and
  `*cursor.words++` / `*cursor.floats++` the message payload stays in `eax`
  (`add eax,0x10` before the head copy); target flag `/Ow` lets the scheduler
  hoist the second load before the increment as in the reference. Without
  `/Ow` the row is 45 instructions but 40/45 matching (0.9111), with loads
  sinking after each `add`; with `/Ow` the whole 150-byte body, including the
  `v40` call and `Update()` tail, is exact.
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

`0x10001060` keeps `?ProcessMessage@Entity` on the folded Entity ret-4 body;
`0x100010a0` keeps `?ProcessMessage@LINKER_BASE`; the deleting destructor keeps
`??_GLINKER`. As in MODEL, re-check those names after any change that reorders
COMDATs.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `Linker.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
