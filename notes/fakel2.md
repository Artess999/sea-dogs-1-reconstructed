# Fakel2 - first round record

Status: **IN PROGRESS** (2026-12-13). 17 module functions, all implemented,
`reccmp --nolib` reads Accuracy **98.05%**, Progress **98.05%**, Implemented
**17/17**. `datacmp` 0 variables / 0 issues, `verexp` empty, three vtables 100,
Rich set identical including counts (`COMPILER-MATCH`). `.rdata` `0x88c` and
`.data` `0xd20` equal the reference; `.text` is `0x4762` against `0x4742` (the
`ProcessMessage` memcmp materialisation, see Residues) and `.reloc` `0x564`
against `0x568`. PE structural audit: 0 strong structure-only starts and no
`code` / `unclassified` span inside the module range `0x10001000 ..
0x100016f1`; `gap-unexplained` 1, **0 with non-padding bytes** (the one gap is
padding only).

The open rows are compiler codegen: `ANIMAL`-style store slots in `Init`
(0.9851, effective) and `f4` (0.9934), and `ProcessMessage` 0.6691 (the memcmp
result materialisation plus scheduling).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.05%**, Progress **98.05%**, Implemented 17/17 |
| rows below 100 | `Init` 0.9851 (effective), `f4` 0.9934, `ProcessMessage` 0.6691 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` / `.rdata` / `.data` | ours `0x4762` / `0x88c` / `0xd20`; reference `0x4742` / `0x88c` / `0xd20` |
| `.reloc` | ours `0x564`, reference `0x568` |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts, `COMPILER-MATCH` |
| `build_debug_vc6.py` | `.text 0x4762 bytes on both sides` |
| structure audit | 0 strong structure-only starts, module range covered by instruction/padding spans |

## Inventory

`python tools/recon/ref_inventory.py --target Fakel2`: 125 bodies, **17 module**,
108 library, **0 unknown**; export `0x10001150`. IDA 125 / Ghidra 103,
crosscheck ok (23 IDA-only bodies). `--check-catalogue` reports no missing
module body.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `FAKEL2_BASE` constructor (69 B) | `??0FAKEL2_BASE@@QAE@XZ` | 100 |
| 0x10001050 | deleting destructor, stores the Entity table | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001070 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001080 | `xor eax,eax; ret 4` | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001090 | `xor eax,eax; ret 8` | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x100010a0 | `xor eax,eax; ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100010b0 | `m_flags = 0x10`, return 1 | `?Init@FAKEL2_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | `xor eax,eax; ret 4` | `?Realize@FAKEL2_BASE@@UAEKK@Z` | 100 |
| 0x100010d0 | six dwords into `+0x140` | `?Set6@FAKEL2_BASE@@UAEKKKKKKK@Z` | 100 |
| 0x10001120 | `m_pos[index] = value` | `?SetValue@FAKEL2_BASE@@UAEKKM@Z` | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?f4@FAKEL2_BASE@@UAEKKK@Z` | 100 |
| 0x10001150 | `CreateEntity`, `new 0x194`, **no argument** | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001180 | scalar deleting destructor (its own dtor inlined) | `??_EFAKEL2@@UAEPAXI@Z` | 100 |
| 0x100011e0 | `Init` (209 B) | `?Init@FAKEL2@@UAEKPAX@Z` | 98.51 |
| 0x100012c0 | `f4` (506 B) | `?f4@FAKEL2@@UAEKKK@Z` | 99.34 |
| 0x100014c0 | `ProcessMessage` (489 B) | `?ProcessMessage@FAKEL2@@UAEKPAUMESSAGE@@@Z` | 66.91 |
| 0x100016b0 | `Realize` (65 B) | `?Realize@FAKEL2@@UAEKK@Z` | 100 |

Vtables: **0x10006098** `FAKEL2_BASE` (11 slots), **0x100060c4** `Entity`
(9 slots), **0x100060e8** `FAKEL2` (11 slots), all 100.

## Contract facts

- **The export takes no argument** (`?CreateEntity@@YAPAVEntity@@XZ`), the FIRE2
  shape.
- **Object 0x194.** The base class is byte-for-byte the `FIRE2_BASE` prefix
  (0x158). `FAKEL2` adds `+0x158` the `fire1.tf` handle (kept when `> 0`),
  `+0x15C` the texture frame (0..15), `+0x160` the `SERVICE::v38` handle,
  `+0x164` the `fire_fkl` spawn handle (-1), `+0x168` the 100 ms clock,
  `+0x16C` the byte that gates `f4`, `+0x170`/`+0x174` two floats fixed at
  0.25, `+0x178` the spawned node, `+0x17C` the target node, `+0x180` the frame
  matrix (`frame + 0x54`), `+0x184` the first `SERVICE::v21` output and
  `+0x188`/`+0x18C`/`+0x190` the api and the two services.
- **`FAKEL2` has its own destructor**, written inline in the header: it releases
  `m_fireHandle` through `SERVICE::v03(handle, 0)` on the second service and
  `m_spawnHandle` through `SERVICE::v39(handle)` on the first, then the Entity
  vtable is restored. The scalar deleting destructor carries the body; there is
  no separate `??1FAKEL2`.
- **`Init`** stores the api, takes `v59(v50(2))` into `+0x18C` and
  `v59(v50(3))` into `+0x190` (this time the second guard tests `m_service2`),
  sets `m_flags = 0x19`, loads `fire1.tf` through `SERVICE::v06(name)` on the
  **first** service (one argument, unlike the v1 api slot) and requires
  `> 0`; then clears the frame/clock/0x170, the byte and the node, and sets
  the spawn handle to -1.
- **`f4`** returns 0 until `+0x16C` is set. With a node it writes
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
  `SERVICE::v20(handle)` frames are walked with `v21(&m_scale, &out, handle, i)`
  until a frame whose `+0x24` name matches `"fkl"` for 4 bytes (the NUL is
  included). The found frame gives `m_pos` (`+0x14`), the frame matrix pointer
  (`+0x54`) and the spawn position. `SERVICE::v38()` then yields the spawn
  handle; `VAPI::v40` resolves the node, which gets kind 2, the position, the
  colour `(1.0f, 0.46f, 0.3f)` at `+0x24`, `+0x30 = 0` and `+0x34 = 2.0f`.
  The tail runs for every message: the up vector `m_angle = (0, 1, 0)`, the
  `fire_fkl` spawn through the second service with the position (uninitialised
  when the 0x0E branch did not run - a reference quirk) and `+0x16C = 1`.
- **`Realize`** is the 100 ms frame clock: the frame steps 0..15 (a signed
  compare) and every tick clears the clock.

## Residues

1. **`ANIMAL`-style store scheduling.** `Init`'s `m_flags = 0x19` and `f4`'s
   `node->m_30 = 0.2f` each sit one or two instruction slots earlier than the
   reference. All instructions match; reccmp counts `Init` as effective.
2. **`ProcessMessage` 0.6691.** The compare is the generic `memcmp` expansion
   (`xor edx,edx; repe cmpsb`), but our compiler materialises the result
   (`sbb edx,edx; sbb edx,-1; test edx,edx; je`) where the reference branches
   straight on the `cmpsb` flags. That is five instructions and shifts the
   found-block schedule; the row also differs in the order of the frame
   position stores. `!memcmp(...)` instead folds the four bytes into a dword
   compare (worse, 0.35); the materialised local is the closest of the probes.

## Gotchas

- **`const float` is what keeps the transform in x87 registers.** With plain
  `float wx = ...;` locals VC6 spills the world coordinates to the frame
  (`.text` grows, `f4` reads 0.75); `const float` makes the compiler keep
  `[wz, wy, wx]` on the FPU stack and the frame shrinks to the 12-byte spawn
  vector, exactly like the reference.
- **The Entity stubs are ICF survivors and keep the "wrong" addresses.** Our
  analysis build lands f5 at 0x50, the ret-8 body at 0x60, Init at 0x70, the
  ret-4 body at 0x80 and the dtor at 0x90, while the reference has the dtor at
  0x50, Init at 0x70, ret-4 at 0x80, ret-8 at 0x90 and f5 at 0xa0. The
  catalogue names each reference address after the body our PDB keeps
  (`?f5@Entity`, `?CreateState@Entity`, `?Init@Entity`,
  `?ProcessMessage@Entity`, `??_GEntity`); reccmp pairs by name, so the vtable
  check compares the same pair on both sides.
- **The dtor is `??_EFAKEL2`, not `??_GFAKEL2`.** reccmp's name index takes the
  vector-deleting name on the folded body; with `??_G` the vtable row drops to
  90.9%.
- **The frame search compares 4 bytes**, `memcmp(name, "fkl", 4)`, including
  the terminating NUL. The `const` string lives in `.data` like the module's
  other literals.
