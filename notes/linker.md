# Linker - first round record

Status: **IN PROGRESS** (2026-12-13). 16 module functions, all implemented,
Accuracy **99.44%**, Progress **99.44%**, Implemented 16/16. `datacmp` 0 issues;
`verexp` empty; all three vtables 100; `.text` **0x4472 = the reference**,
`.rdata`/`.data`/`.reloc` identical; Rich set identical including counts
(`COMPILER-MATCH`). Thirteen module rows are exact. Residues: `Init` 0.9600,
`ProcessMessage` 0.9111, `Realize` 0.8806.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.44%**, Progress **99.44%**, Implemented 16/16 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x4472` on both sides (equal to the reference) |
| `.rdata` / `.data` / `.reloc` | identical (`0x88f` / `0xd00` / `0x558`) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts (39 / 1 / 45 / 3 / **2** / 9 / 3) |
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
| 0x10001180 | `Init` (101 B) | `?Init@LINKER@@UAEKPAX@Z` | 96.00 |
| 0x100011f0 | `ProcessMessage` (150 B) | `?ProcessMessage@LINKER@@UAEKPAUMESSAGE@@@Z` | 91.11 |
| 0x10001290 | `Update` (183 B) | `?Update@LINKER@@QAEXXZ` | 100 |
| 0x10001350 | `Realize` (221 B) | `?Realize@LINKER@@UAEKK@Z` | 88.06 |

Vtables: **0x10006098** `LINKER_BASE` (11 slots), **0x100060c4** `Entity`
(9 slots), **0x100060e8** `LINKER` (11 slots). Same class chain as MODEL:
`Entity` <- `LINKER_BASE` (adds `SetValue` and `Set6`) <- `LINKER` (overrides
`Init`, `Realize` and `ProcessMessage`). The factory constructs the base out of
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
  because the lookup uses the new node id. A hit stores `[node+0x10]` into
  `m_15C`; then `Update()` runs. Every path returns 1.
- **`Update`** takes the node's matrix from the service slot 0x54
  (`v21(&a, &b, m_15C, m_160)`), subtracts the matrix translation from the
  local offset and rotates the remainder: `x*m00 + y*m10 + z*m20` per axis
  (the reference's field order at +0x54/+0x64/+0x74 with the translation at
  +0x84).
- **`Realize`** returns 0 while `m_15C < 0` or `m_160 < 0`, then transforms the
  offset **forward** through the same matrix into `m_pos` at `+0x140` and
  returns 1.
- **Two module objects, one source.** `.text` now equals the reference byte for
  byte in size, and `.rdata`/`.data` match with `Linker.cpp` alone, so the
  second `0x0b/8447` object carries no code and no data; `LINKER_TU2.cpp` holds
  it (removing it drops `.text` by 48 bytes and the Rich count to 1).
- **No `RECT_F` here**: adding the shared rectangle unit grows `.rdata`/`.data`
  and breaks section parity, as in MODEL.

## Residues

- `Init` 0.9600: the reference stores `m_170 = api` after `push 2`, ours before
  it - a one-instruction schedule tie-break, everything else identical.
- `ProcessMessage` 0.9111: the natural shape (see `notes/model.md`) is in
  place - the cursor is hoisted (`add eax,0x10` before the head copy), the
  fields are read with `*values++`. What is left is the scheduler putting the
  second load before the `add` in the reference (`load [eax+4]` then `add
  eax,4`) and after it in ours. Same instructions, same order of effects.
- `Realize` 0.8806: only the FPU term order inside the three products differs
  (the reference loads the `y` term first in all three axes); the instruction
  set and the result are the same.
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
