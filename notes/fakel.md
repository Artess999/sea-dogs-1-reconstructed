# Fakel - first round record

Status: **CLOSED** (2026-12-13). 16 module functions, all implemented,
`reccmp --nolib` reads Accuracy **100.00%**, Progress **100.00%**, Implemented
**16/16**. `datacmp` 0 variables / 0 issues, `verexp` empty, three vtables 100,
Rich set identical including counts (`COMPILER-MATCH`), and all four section
sizes equal to the reference. PE structural audit: `gap-unexplained` 0, no
strong structure-only start, and no `code`/`unclassified` span in
`0x10001000..0x10001440` (the only code-class span in the module is the CRT
`__seh_longjmp_unwind@4` jump table at `0x100051b1`).

All 16 module rows are raw exact. `Init` and `ProcessMessage` were previously
effective-only; enabling target flag `/Ow`, using the typed
`FAKEL_MESSAGE_CURSOR` union for the type-0x0E payload, and calling both
`v50(2)`/`v59` through the stored `m_170` api make them raw 100.00 as well.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 16/16 (raw sum 16.0000) |
| rows raw below 100 / effective below 100 | 0 / 0 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` / `.rdata` / `.data` / `.reloc` | `0x44a2` / `0x88b` / `0xd20` / `0x560` - **all four identical to the reference** |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`, target flag `/Ow`; Rich identical including counts, `COMPILER-MATCH`, no ref-only/ours-only |
| structure audit | `gap-unexplained` 0, 0 strong structure-only starts, module range all `padding`/instruction |

## Inventory

`python tools/recon/ref_inventory.py --target Fakel`: 125 bodies, **16 module**,
109 library, **0 unknown**; export `0x10001150` (`?CreateEntity@@YAPAVEntity@@XZ`,
the no-argument factory). The empty second translation unit keeps the Rich count
at two `0x0b/8447` module objects (`Fakel_TU2.cpp`, same as MODEL/Linker/FIRE).

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY` constructor (69 B): vptr, `0x40` at +0x84, `0x0C` at +0x104, `0x18` at +0x140, `+0x18 = 1`, `+0x10 = -1` | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | folded `ret 8` zero body | `?CreateState@Entity@@UAEKKK@Z` (`Entity::Realize`) | 100 |
| 0x10001060 | scalar deleting destructor (32 B), stores the **Entity** table | `??_GEntity@@UAEPAXI@Z` (report ``FAKEL::`scalar deleting destructor'``) | 100 |
| 0x10001080 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001090 | `ret 4`, returns 0 (folded 4-way) | `?f2@Entity@@UAEKK@Z` (`Entity::ProcessMessage(unsigned long)`) | 100 |
| 0x100010a0 | `ret 0Ch`, returns 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x100010b0 | `GAME_ENTITY::Init`: `m_flags = 0x10`, return 1 | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | `SetAllValues` (68 B) | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001110 | `SetValue(dword, float)` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001130 | `ret 4`, returns 0 (folded base `ProcessMessage`/`Execute`) | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | `CreateEntity`: `new 0x178` | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001180 | `FAKEL::Init` (200 B) | `?Init@FAKEL@@UAEHPAX@Z` (`FAKEL::Init`) | 100 |
| 0x10001250 | `FAKEL::Realize` (233 B), the draw | `?Realize@FAKEL@@UAEJKJ@Z` (`FAKEL::Realize`) | 100 |
| 0x10001340 | `FAKEL::ProcessMessage` (146 B) | `?ProcessMessage@FAKEL@@UAEJPAE@Z` (`FAKEL::ProcessMessage`) | 100 |
| 0x100013e0 | `FAKEL::Execute` (83 B), the frame clock | `?Execute@FAKEL@@UAEJK@Z` (`FAKEL::Execute`) | 100 |

Vtables: **0x10006098** `GAME_ENTITY` (11 slots), **0x100060c4** `Entity` (9
slots), **0x100060e8** `FAKEL` (11 slots). The base adds `SetValue`/`SetAllValues` to the
nine `Entity` slots; the derived class overrides `Init`, `Execute`, `Realize` and
`ProcessMessage` only. Slots 2/7 stay the shared `Entity` bodies and slot 8 the
folded `ret 8`, as in LINKER/FIRE.

## Contract facts

- **Object 0x178.** The shared 0x158 base prefix (id +0x04, flags +0x0C, handle
  +0x10 = -1, +0x18 = 1, `0x40` bytes at +0x84, three dwords at +0x104,
  position +0x140, direction +0x14C) and eight own fields: byte +0x158, texture
  index +0x15C, active flag +0x160, frame index +0x164, frame clock +0x168,
  vertical offset +0x16C (0.07f), api +0x170, service +0x174.
- **`Init`** stores the api, returns 0 when it is null, builds the service with
  `((VAPI *)m_170)->v59(((VAPI *)m_170)->v50(2))` (both calls through the
  stored `m_170`, keeping the vtable pointer in `edi`), returns 0 when that is
  null, sets `m_flags = 0x11`,
  loads `service->v06("fire1.tf")` into +0x15C (0 when the load fails, -1
  checked), then zeroes the four own dwords and sets
  `m_164 = 16 * rand() / 0x7FFF` clamped to 15. The reference has **no** null
  check on the api before the first dereference beyond the one above.
- **`Realize`** returns -1 while +0x160 is clear, otherwise draws one textured quad
  through `SERVICE::v11(x, y + 0.07f, z, 0.2f, texture, 1.0f, 4, 4, frame)`
  between five state calls (`0x0F,0`, `0x1B,1`, `0x13,0x0A`, `0x14,2`, `0x0E,0`)
  and two closing ones (`0x0E,1`, `0x1B,0`). The three coordinates live in a
  `CVECTOR` local: with three separate scalars the allocator puts x and z in
  the opposite stack slots and the row stops at 0.9452. The `CVECTOR`
  spelling reproduces the reference frame exactly.
- **`ProcessMessage`** returns -1 on a null message, and for `head.type == 0x0E`
  reads the three floats at message +0x10 through the typed
  `FAKEL_MESSAGE_CURSOR` union (`float *floats` post-incremented for x/y,
  `*cursor.floats` for z), copies them into the position, sets the direction
  to (0, 1, 0), restores +0x16C to 0.07f and sets +0x160 = 1. It ignores the
  source/command dwords (copied to the stack with the whole head, as in
  LINKER/FIRE). The interleaved source assignment order reproduces the
  reference store order.
- **`Execute`** returns -1 while +0x160 is clear, adds `delta` to the clock,
  and when the clock reaches `0x64` resets it and advances the frame:
  `m_164++; m_168 = 0; if (m_164 >= 0x10) m_164 = 0;`. The statement order
  matters: writing `m_168 = 0` first gives the counter a different register
  (0.3265 vs 0.9167), and `> 0x0F` emits `cmp eax,0xf/jle` instead of the
  reference `cmp eax,0x10/jl`.

## Residues

None. **`Init` and `ProcessMessage` are raw 100.00 (2026-12-17).** Target flag
`/Ow` aligns the scheduling; `Init` uses `m_170` for both `v50`/`v59` calls
(removing the extra `mov eax,edi`), and `ProcessMessage` uses the typed
`FAKEL_MESSAGE_CURSOR` union while retaining the interleaved position/direction
assignment order. Every reference instruction has an exact counterpart.

## Gotcha: the IDA name of the destructor

IDA names `0x10001060` `??_Gfacet@locale@std@@UAEPAXI@Z` (FLIRT pattern match on
the generic `??_G` shape). It is the module's own scalar deleting destructor: it
stores the **Entity** table at `0x100060c4`, the same body LINKER and FIRE carry.
Our PDB keeps `??_GEntity@@UAEPAXI@Z` (folded with `??_EEntity`), and the
catalogue uses that name. The `vtables.json` table at `0x10006098` is likewise a
merge of the three consecutive tables (`0x10006098`, `0x100060c4`, `0x100060e8`);
the real slot counts are 11 / 9 / 11.

- All vector fields and locals use the original common `CVECTOR`
  (`COMMON_H/cvector.h`); `SetAllValues` takes float parameters with direct
  `x/y/z` stores and `SetValue` indexes `v[3]`.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `Fakel.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Original bug fixes (2027-01-02)

- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
