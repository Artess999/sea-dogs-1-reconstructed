# Fakel2 - first round record

Status: **CLOSED** (2026-12-18). 17 module functions, all implemented,
`reccmp --nolib` reads Accuracy **100.00%**, Progress **100.00%**, Implemented
**17/17**. All 17 function rows and all three vtables are raw exact at 100.00%.
`datacmp` 0 variables / 0 issues, `verexp` empty, Rich set identical including
counts (`COMPILER-MATCH`). Accepted `.text` `0x4742`, `.rdata` `0x88c` and
`.data` `0xd20` equal the reference (analysis `.rdata` is `0x8ac` because it
carries the debug directory), `.reloc` is `0x564` against `0x568`. PE structural
audit: 0 strong structure-only starts and no `code` / `unclassified` span inside
the module range `0x10001000 .. 0x100016f1`; `gap-unexplained` 1, **0 with
non-padding bytes** (the one gap is padding only).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 17/17 |
| rows below 100 | none (all 17 function rows and all three vtables raw 100) |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` / `.rdata` / `.data` | accepted ours `0x4742` / `0x88c` / `0xd20`; reference `0x4742` / `0x88c` / `0xd20` |
| `.reloc` | ours `0x564`, reference `0x568` |
| target flags | `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (`/Ow` scheduling, `/Ob1` keeps the base ctor and stubs out of line) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts, `COMPILER-MATCH` |
| `build_debug_vc6.py` | `.text 0x4742 bytes on both sides` |
| structure audit | 0 strong structure-only starts, module range covered by instruction/padding spans |

## Inventory

`python tools/recon/ref_inventory.py --target Fakel2`: 125 bodies, **17 module**,
108 library, **0 unknown**; export `0x10001150`. IDA 125 / Ghidra 103,
crosscheck ok (23 IDA-only bodies). `--check-catalogue` reports no missing
module body.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY` constructor (69 B) | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | deleting destructor, stores the Entity table | `??_GEntity@@UAEPAXI@Z` (`Entity::\`scalar deleting destructor'`) | 100 |
| 0x10001070 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001080 | `xor eax,eax; ret 4` | `?ProcessMessage@Entity@@UAEJPAE@Z` (`Entity::ProcessMessage(unsigned char *)`) | 100 |
| 0x10001090 | `xor eax,eax; ret 8` | `?CreateState@Entity@@UAEKKK@Z` (`Entity::Realize`) | 100 |
| 0x100010a0 | `xor eax,eax; ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x100010b0 | `m_flags = 0x10`, return 1 | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | `xor eax,eax; ret 4` | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x100010d0 | six dwords into `+0x140` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001120 | `m_pos[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | `CreateEntity`, `new 0x194`, **no argument** | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001180 | scalar deleting destructor (its own dtor inlined) | `??_EFAKEL2@@UAEPAXI@Z` (`FAKEL2::\`scalar deleting destructor'`) | 100 |
| 0x100011e0 | `Init` (209 B) | `?Init@FAKEL2@@UAEHPAX@Z` (`FAKEL2::Init`) | 100 |
| 0x100012c0 | `Realize` (506 B), the draw | `?Realize@FAKEL2@@UAEJKJ@Z` (`FAKEL2::Realize`) | 100 |
| 0x100014c0 | `ProcessMessage` (489 B) | `?ProcessMessage@FAKEL2@@UAEJPAE@Z` (`FAKEL2::ProcessMessage`) | 100 |
| 0x100016b0 | `Execute` (65 B), the 100 ms clock | `?Execute@FAKEL2@@UAEJK@Z` (`FAKEL2::Execute`) | 100 |

Vtables: **0x10006098** `GAME_ENTITY` (11 slots), **0x100060c4** `Entity`
(9 slots), **0x100060e8** `FAKEL2` (11 slots), all 100.

## Contract facts

- **The export takes no argument** (`?CreateEntity@@YAPAVEntity@@XZ`), the FIRE2
  shape.
- **Object 0x194.** The base class is byte-for-byte the `GAME_ENTITY` prefix
  (0x158). `FAKEL2` adds `+0x158` the `fire1.tf` handle (kept when `> 0`),
  `+0x15C` the texture frame (0..15), `+0x160` the `SERVICE::v38` handle,
  `+0x164` the `fire_fkl` spawn handle (-1), `+0x168` the 100 ms clock,
  `+0x16C` the byte that gates `Realize`, `+0x170`/`+0x174` two floats fixed at
  0.25, `+0x178` the spawned node, `+0x17C` the target node, `+0x180` the frame
  matrix (`frame + 0x54`), `+0x184` the first `SERVICE::v21` output and
  `+0x188`/`+0x18C`/`+0x190` the api and the two services.
- **`FAKEL2` has its own destructor**, written inline in the header: it releases
  `m_fireHandle` through `SERVICE::v03(handle, 0)` on the second service and
  `m_spawnHandle` through `SERVICE::v39(handle)` on the first, then the Entity
  vtable is restored. The scalar deleting destructor carries the body; there is
  no separate `??1FAKEL2`.
- **`Init`** stores the api, takes `v59(v50(2))` into `+0x18C` and
  `v59(v50(3))` into `+0x190` (`m_effectService`, guarded by its own null check),
  sets `m_flags = 0x19`, loads `fire1.tf` through `SERVICE::v06(name)` on the
  **first** service (one argument, unlike the v1 api slot) and requires
  `> 0`; then clears the frame/clock/0x170, the byte and the node, and sets
  the spawn handle to -1.
- **`Realize`** returns 0 until `+0x16C` is set. With a node it writes
  `node->0x30 = 0.2f`, transforms the frame matrix (`+0x180`) by the `v21`
  scale output (`+0x184`) into the world coordinates (rows
  `m[8]/m[4]/m[0]/m[12]`, `m[9]/m[5]/m[1]/m[13]`, `m[10]/m[6]/m[2]/m[14]`),
  then by the target's view matrix at `+0x84` (row stride 0x10, translation in
  the fourth column) and stores each result into the node and `m_pos` (node
  first). The spawn vector is `(x, y + 0.125f - 0.02f, z)`; when the spawn
  handle is valid it calls `SERVICE::v02(handle, 0, &pos)` on the second
  service, then the seven device states on the first, `v11(x, y, z, 0.25f,
  texture, 1.0f, 4, 4, frame)` and returns 1.
- **`ProcessMessage`** returns -1 on a null message. For `head.type == 0x0E` it
  sets `+0x170`/`+0x174` to 0.25, resolves `message->reserved` through
  `VAPI::v40` into the target node and reads its `+0x10` texture handle; then
  `SERVICE::v20(handle)` frames are walked in a `for` loop with
  `v21(&m_scale, &out, handle, i)` until `!strcmp(frame->name, "fkl")` (under
  the target flags VC6 expands the constant `strcmp` to a 4-byte `repe cmpsb`
  including the terminating NUL). A `found` flag breaks the loop; the found
  frame gives `m_pos` (`+0x14`), the frame matrix pointer (`+0x54`) and the
  spawn position, with `pos = CVECTOR(m_pos.x, m_pos.y, m_pos.z)`.
  `SERVICE::v38()` then yields the spawn handle; `SERVICE::v40` on `m_renderService`
  resolves the node, which gets kind 2, `m_pos = pos`, `+0x34 = 2.0f`,
  `+0x30 = 0` and the colour `(1.0f, 0.46f, 0.3f)` at `+0x24` (`+0x34` is
  stored before `+0x30` in the source). The tail runs for every message: the
  up vector `m_dir = (0, 1, 0)`, the `fire_fkl` spawn through the second
  service with the position (uninitialised when the 0x0E branch did not run - a
  reference quirk) and `+0x16C = 1`.
- **`Execute`** is the 100 ms frame clock: the frame steps 0..15 (a signed
  compare) and every tick clears the clock.

## Residues

None. All 17 function rows and all three vtables are raw exact at 100.00%.

## Gotchas

- **The target needs `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`; `/Ob1` is
  load-bearing.** With `/Ob2`, `GAME_ENTITY::GAME_ENTITY` inlines into
  `CreateEntity`, ICF collapses the trivial base/Entity stubs, four catalogue
  rows and the `GAME_ENTITY` vtable disappear, and `CreateEntity` reads 28.57%.
  `/Ob1` keeps the constructor and the five distinct stub bodies at the
  reference link order. `/Oi` enables the `strcmp` expansion and `/Ow` closes
  the `ProcessMessage` schedule; `/Ot`, `/Gs` and `/Gy` are inert.
- **The frame test is `strcmp(frame->name, "fkl")`, not `memcmp`.** Under the
  target flags `strcmp` emits `mov ecx,4; xor edx,edx; repe cmpsb; je` straight
  on the flags (the length-4 compare includes the NUL). `memcmp(..., 4)` either
  folds to a dword compare (`!memcmp(...)`) or materialises `sbb`/`test`; both
  diverge from the reference. The loop must be a `for (i = 0; i < count; ++i)`
  with a `bool found` break, not a `while (true)` bottom-tested loop.
- **All vector fields and locals use the original common `CVECTOR`**
  (`COMMON_H/cvector.h`, 12-byte union of `x/y/z` and `float v[3]`); the
  `GAME_ENTITY::SetAllValues` parameters are `float` and direct `x/y/z` stores,
  matching the reference six-dword layout.
- **`FAKEL2_NODE` stores the position as `CVECTOR m_pos` at `+0x0C`.**
  `m_node->m_pos = pos;` produces the reference `lea ecx,[eax+0xC]` base split
  and three-word copy; separate `m_x`/`m_y`/`m_z` assignments generate direct
  member stores and lose that instruction. Constructing
  `pos = CVECTOR(m_pos.x, m_pos.y, m_pos.z)` (rather than `pos = m_pos`)
  reproduces the reference x87 `fld`/`fst`/`fstp` sequence, and `m_34` must be
  stored before `m_30` for the node-close schedule.
- **`const float` is what keeps the transform in x87 registers.** With plain
  `float wx = ...;` locals VC6 spills the world coordinates to the frame
  (`.text` grows, `Realize` reads 0.75); `const float` makes the compiler keep
  `[wz, wy, wx]` on the FPU stack and the frame shrinks to the 12-byte spawn
  vector, exactly like the reference.
- **The Entity stubs are ICF survivors and keep the "wrong" addresses.** The
  catalogue names each reference address after the body our PDB keeps:
  0x10001050 `??_GEntity` (`Entity::scalar deleting destructor`), 0x10001070
  `?Init@Entity` (`Entity::Init`), 0x10001080 `?ProcessMessage@Entity@@UAEJPAE`
  (`Entity::ProcessMessage(unsigned char *)`), 0x10001090 `?CreateState@Entity`
  (`Entity::Realize`), 0x100010a0 `?ProcessMessage@Entity@@UAEJKKK`
  (`Entity::ProcessMessage` 3-arg) and 0x100010c0 `?Execute@GAME_ENTITY`
  (`GAME_ENTITY::ProcessMessage`); reccmp pairs by name, so the vtable check
  compares the same pair on both sides.
- **The dtor is `??_EFAKEL2`, not `??_GFAKEL2`.** reccmp's name index takes the
  vector-deleting name on the folded body; with `??_G` the vtable row drops to
  90.9%.
- **The frame search compares 4 bytes**, including the terminating NUL. The
  `strcmp` source form expands to a 4-byte `repe cmpsb` under the target flags;
  the literal `"fkl"` lives in `.data` like the module's other literals.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `FAKEL2.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Original bug fixes (2027-01-02)

- #112: Initialize handles/service pointers in constructors and guard destructor releases against NULL services.
- #113: Initialize the sound-position CVECTOR from m_pos before message dispatch so non-SET_DATA messages do not use stack garbage.
- #117: Check m_target after GetEntity and track lookup result before use; skip frame scan when target is missing.
- #118: Check GetLight result before writing light node fields.
- #517: Remove existing m_spawnHandle light before allocating a new one on repeated SET_DATA; clear m_node on replacement/failure.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
