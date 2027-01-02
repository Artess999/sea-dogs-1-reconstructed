# FIRE - closed record

Status: **CLOSED** (2026-12-26). 16 module functions, all implemented,
Accuracy **100.00%**, Progress **100.00%**, Implemented 16/16. `datacmp` 0
issues; `verexp` empty; all three vtables 100; Rich set identical including
counts (`COMPILER-MATCH`). `.rdata`/`.data`/`.reloc` match the reference;
`.text` size matches (`0x48e2`). Structure audit: `gap-unexplained` 0, 0 strong
structure-only starts.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 16/16 (all 16 rows raw 100.00) |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x48e2` on both sides (`build_debug_vc6.py` parity) |
| `.rdata` / `.data` / `.reloc` | identical (`0x8aa` / `0xd00` / `0x57e`) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`, `/Ow` (`tools/recon/targets.json`); Rich identical including counts (39 / 1 / 45 / 3 / 2 / 9 / 3) |

All 16 function rows and the three tables are at 100.

The reference calls `_rand` and `__ftol` directly; both are LIBRARY rows
(0x100018f3 / 0x100018cc), without which every call site showed as
`<OFFSETn>` on the reference side and counted as a mismatch.

## Inventory

`python tools/recon/ref_inventory.py --target FIRE`: 126 bodies, **16 module**,
110 library, **0 unknown**; export `0x10001150`. IDA 126 / Ghidra 104,
crosscheck ok (23 IDA-only). `--check-catalogue` reports no missing module
body.

| ref address | body | catalogue symbol / report row | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY` constructor (69 B) | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | `ret 8`, returns 0 | `?Realize@Entity@@UAEJKJ@Z` (`Entity::Realize`) | 100 |
| 0x10001060 | deleting destructor | `??_EGAME_ENTITY@@UAEPAXI@Z` (folded; report ``FIRE::`scalar deleting destructor'``) | 100 |
| 0x10001080 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001090 | `ret 4`, returns 0 | `?ProcessMessage@Entity@@UAEJPAE@Z` (`Entity::ProcessMessage(unsigned char *)`) | 100 |
| 0x100010a0 | `ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x100010b0 | `m_flags = 0x10` | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | six float stores into `+0x140` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001110 | `m_pos[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001130 | `ret 4`, returns 0 | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | `CreateEntity`, `new 0x880`, **no argument** | `?CreateEntity@@YAPAVEntity@@XZ` (`CreateEntity`) | 100 |
| 0x10001180 | `Init` (146 B) | `?Init@FIRE@@UAEHPAX@Z` (`FIRE::Init`) | 100 |
| 0x10001220 | `Realize` (294 B) | `?Realize@FIRE@@UAEJKJ@Z` (`FIRE::Realize`) | 100 |
| 0x10001350 | `ProcessMessage` (427 B) | `?ProcessMessage@FIRE@@UAEJPAE@Z` (`FIRE::ProcessMessage`) | 100 |
| 0x10001500 | `Execute` (850 B) | `?Execute@FIRE@@UAEJK@Z` (`FIRE::Execute`) | 100 |

Vtables: **0x10006098** `GAME_ENTITY` (11 slots), **0x100060c4** `Entity`
(9 slots), **0x100060e8** `FIRE` (11 slots), all 100.

## Contract facts
- **Vectors use the original common `CVECTOR`** (`COMMON_H/cvector.h`);
  `FIRE_PARTICLE` and the base `m_pos`/`m_dir` fields are `CVECTOR`,
  `SetAllValues` takes six float parameters with direct `x/y/z` stores, and
  `SetValue` indexes `v[3]`. The `UCVECTOR`/float signatures changed the ICF
  survivor names for the folded `Entity` stubs, so the catalogue uses the
  current `GAME_ENTITY`/`Entity`/`FIRE` PDB names (`GAME_ENTITY::GAME_ENTITY`,
  `Entity::Realize`, folded `??_EGAME_ENTITY` shown as
  ``FIRE::`scalar deleting destructor'``, and
  `Entity::ProcessMessage(unsigned char *)`).

- **The export takes no argument.** FIRE.dll exports
  `?CreateEntity@@YAPAVEntity@@XZ`, not the `PAD` form every other module uses,
  so the factory is `Entity * CreateEntity()`; the engine's call site differs
  here.
- **Object 0x880.** `+0x140`/`+0x14C` the two float[3] the base setters write
  (`m_pos`, `m_dir`), `+0xB4`/`+0xB8`/`+0xBC` the emitter origin the spawn uses,
  `+0x168` a timer (`0x2710` in `Init`), `+0x16C` a float accumulator, `+0x170`
  a 50-entry emitter array (stride `0x24`), `+0x878` `VAPI *`, `+0x87C` service.
  `Init` returns 0 for a null api, a null service or `m_handle == -1`.
- **Emitter record (0x24 bytes).** `+0x00` position, `+0x0C` life limit,
  `+0x10` life counter, `+0x14` ratio, `+0x18` velocity. `Init` parks every
  slot at `limit 1 / counter 2 / ratio 2.0f`, and both the draw pass and the
  update pass treat **ratio below 1.0 as alive** (`fcomp 1.0; test ah,1`), which
  is why `2.0f` means dead.
- **`ProcessMessage`** (type `0x0E`): the payload is read with a dword cursor
  (`*values++`; the same shape MODEL and Linker needed), `m_20 = id`,
  `if (id == -1) m_timer = -1`, position from the next three dwords, then
  `v40(id)`. On a hit it takes sin/cos of the node's angles (`+0x104`, `+0x108`,
  `+0x10C`), subtracts the node translation (`+0xB4`/`+0xB8`/`+0xBC`) and
  rotates the difference into `m_pos`. `m_dir = (0, 1.0f, 0)` is set on every
  type `0x0E` path (both the hit and miss sides of the node lookup) but **not**
  when the type differs, so it belongs inside the `head.type == 0x0E` block.
  The rotation groups the products as `(sz * cx) * dy`, `(cz * cx) * dy`,
  `(cx * cy) * dz` and `(cx * sy) * dx`; removing the parentheses makes VC6
  factor `cx` across the z terms and reorder the dy products, which is not the
  reference FPU schedule.
- **`Realize`**: service transform through slot `0x90`, four device states through
  `0x6C` (`0x1B,1`, `0x13,0x0A`, `0x14,2`, `0x0E,0`), a backwards walk over the
  array and, for every live particle, a draw through `0x2C` with
  `(x, y, z, 0.07f, m_handle, 1.0f, 4, 4, (int)(ratio * 12.0f))`, then the two
  restoring states (`0x0E,1`, `0x1B,0`). The position copy and zeroed output
  vector use `CVECTOR pos` with explicit `x`/`y`/`z` field stores and a
  `float[3]` zeroed output, which reproduces the reference prologue and
  register schedule.
- **`Execute`**: `step = delta * 0.001f`, service transform, `m_timer -= delta`.
  The transform arguments are value-type `CVECTOR` vectors built with the
  reference's temporary copy-construction shape (`CVECTOR pos = CVECTOR(m_pos.x,
  ...)` and `CVECTOR transformOut = CVECTOR(0.0f, 0.0f, 0.0f)`), reproducing the
  reference prologue frame `0x34` and all three temporary slots exactly.
  While the timer is positive it computes
  `count = (int)((rand() - 0x3FFF) * 0.00015259255f + step * 8.0f + m_16C)`,
  keeps the fraction in `m_16C` and spawns that many into the first slot whose
  ratio is `>= 1.0f` (spawn sits inside the scan loop with `break`): position =
  origin + `(rand() - 0x3FFF) * 9.1555529e-07f` per axis, velocity =
  `0.1f / |m_dir| * dir` plus the same jitter, limit =
  `0x9C4 - (int)((rand() - 0x3FFF) * 700 * -3.0518509e-05f)`, counter 0, ratio
  0. The update loop walks the array backwards: the reference component update
  iterates the particle velocity with `float *vel = particle->velocity.v;` and
  `particle->pos.x += *vel++ * step;` through x/y/z, then `age += delta`,
  `ratio = (float)age / limit`, and the `ratio < 1.0` count. Because the write
  and read of each address are one compound assignment, VC6's equal-use
  induction-variable merge picks the surviving pointer anchor from the address
  candidate order; the pointer walk over the `CVECTOR::v` array yields the
  reference anchor `m_particles[49].velocity.y` (`esi + 0x870`) with the same
  39-instruction update body, where direct field accesses anchor at
  `m_particles[49].pos.y` (`+0x858`). The update loop also calls the vapi
  command table `((VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, (word)m_id, 0))`
  when nothing is alive and the timer is negative - the same slot `0xB4` shape
  the WS modules use.
- **Two module objects, one source.** `.rdata`/`.data`/`.reloc` match with
  `FIRE.cpp` alone, so `FIRE_TU2.cpp` reproduces the empty second object; the
  Rich set is then identical, including the CRT pulls (`rand`, `sin`, `cos`,
  `sqrt`, `__ftol`).

## Residues

None.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `FIRE.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `FIRE.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (FIRE)

- Scanner: `python tools\recon\style_rules_scan.py --module FIRE --include-exempt`
- Summary: candidate=0, likely_exempt=14, approved_exception=0 (rule 6: 4, rule 8: 10); no candidate rows.
- Triage: all findings are standard documented categories (section 4): loop counters `i` (`FIRE.cpp:77,151,185,213`), local scratch `transformOut[3]` (`FIRE.cpp:142`), `rand() - 0x3FFF` scaling offsets (`FIRE.cpp:180,191-201`), and `pad_158[0x10]` layout placeholder (`FIRE.h:31`).
- Retained exceptions: none (no candidate rows).
- Original-engine bug references: #215 preserved; GOG patches: none.

## Original bug fixes (2027-01-02)

- #215: Load the fire texture (`fire.tf`) into `m_handle` in FIRE::Init before rejecting `m_handle == -1`, so fresh fire entities initialize.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
