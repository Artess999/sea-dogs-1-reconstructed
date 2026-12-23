# FIRE - first round record

Status: **IN PROGRESS** (2026-12-23). 16 module functions, all implemented,
Accuracy **99.53%**, Progress **99.53%**, Implemented 16/16. `datacmp` 0 issues;
`verexp` empty; all three vtables 100; Rich set identical including counts
(`COMPILER-MATCH`). `.rdata`/`.data`/`.reloc` match the reference; `.text` size
matches (`0x48e2`). Structure audit: `gap-unexplained` 0, 0 strong
structure-only starts.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.53%**, Progress **99.53%**, Implemented 16/16 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x48e2` (same as reference) |
| `.rdata` / `.data` / `.reloc` | identical (`0x8aa` / `0xd00` / `0x57e`) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts (39 / 1 / 45 / 3 / 2 / 9 / 3) |

Rows at 100: the constructor, both class tables, every Entity stub, the
`FIRE_BASE` methods, the factory, `FIRE::Init`, `FIRE::Realize` and
`ProcessMessage` (effective 100, raw matching 0.9919). Residue: `Execute`
0.9254 (only the update-loop base anchor; body and prologue match).

The reference calls `_rand` and `__ftol` directly; both are now LIBRARY rows
(0x100018f3 / 0x100018cc), without which every call site showed as
`<OFFSETn>` on the reference side and counted as a mismatch.

## Inventory

`python tools/recon/ref_inventory.py --target FIRE`: 126 bodies, **16 module**,
110 library, **0 unknown**; export `0x10001150`. IDA 126 / Ghidra 104,
crosscheck ok (23 IDA-only). `--check-catalogue` reports no missing module
body.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `FIRE_BASE` constructor (69 B) | `??0FIRE_BASE@@QAE@XZ` | 100 |
| 0x10001050 | `ret 8`, returns 0 | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001060 | deleting destructor | `??_EFIRE_BASE@@UAEPAXI@Z` | 100 |
| 0x10001080 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001090 | `ret 4`, returns 0 | `?ProcessMessage@Entity@@UAEKPAE@Z` | 100 |
| 0x100010a0 | `ret 0Ch` | `?ProcessMessage@Entity@@UAEKKKK@Z` | 100 |
| 0x100010b0 | `m_flags = 0x10` | `?Init@FIRE_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | six float stores into `+0x140` | `?SetAllValues@FIRE_BASE@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | `m_pos[index] = value` | `?SetValue@FIRE_BASE@@UAEKKM@Z` | 100 |
| 0x10001130 | `ret 4`, returns 0 | `?Execute@FIRE_BASE@@UAEKK@Z` | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?Realize@FIRE_BASE@@UAEJKJ@Z` | 100 |
| 0x10001150 | `CreateEntity`, `new 0x880`, **no argument** | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001180 | `Init` (146 B) | `?Init@FIRE@@UAEKPAX@Z` | 100 |
| 0x10001220 | `Realize` (294 B) | `?Realize@FIRE@@UAEJKJ@Z` | 100 |
| 0x10001350 | `ProcessMessage` (427 B) | `?ProcessMessage@FIRE@@UAEKPAE@Z` | 99.19 (effective 100) |
| 0x10001500 | `Execute` (850 B) | `?Execute@FIRE@@UAEKK@Z` | 78.03 |

Vtables: **0x10006098** `FIRE_BASE` (11 slots), **0x100060c4** `Entity`
(9 slots), **0x100060e8** `FIRE` (11 slots), all 100.

## Contract facts
- **Vectors use the original common `CVECTOR`** (`COMMON_H/cvector.h`);
  `FIRE_PARTICLE` and the base `m_pos`/`m_dir` fields are `CVECTOR`,
  `SetAllValues` takes six floats with direct `x/y/z` stores, and `SetValue`
  indexes `v[3]`. The `UCVECTOR`/float signatures changed the ICF survivor
  names for the folded Entity stubs, so the catalogue uses the fresh PDB
  names (`Entity::Realize`, `??_EFIRE_BASE`, `ProcessMessage(LPBYTE)`).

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
  0. The update loop walks the array backwards (`pos += vel * step` with the
  float 1.0f skip test, `counter += delta`, `ratio = counter / limit` compared
  against double 1.0) and, when nothing is alive and the timer is negative,
  calls the vapi command table
  `((VAPI_SEND_COMMAND_OF(m_api))(m_api, 0x0C, 0, (word)m_id, 0))` - the same slot
  `0xB4` shape the WS modules use.
- **Two module objects, one source.** `.rdata`/`.data`/`.reloc` match with
  `FIRE.cpp` alone, so `FIRE_TU2.cpp` reproduces the empty second object; the
  Rich set is then identical, including the CRT pulls (`rand`, `sin`, `cos`,
  `sqrt`, `__ftol`).

## Residues

- `ProcessMessage` raw 0.9919 (effective 100): the byte stream matches the
  reference except for one scheduler move in the payload load: our build
  stores `m_pos.y` (`mov [esi+0x144],ecx`) before loading `m_pos.z`
  (`mov eax,[eax+4]`), while the reference loads both dwords and then stores y.
  The instructions are the same and the API/vector body is byte-identical;
  source permutations of the cursor reads/temps either select fld/fstp stores
  or change the addressing, so this is left as a VC6 scheduling tie-break.
- `Execute` 0.9254: prologue, spawn loop and update-loop instruction stream
  (all 39 loop instructions, same scheduling and stack slots) now match the
  reference. The only remaining difference is the loop induction pointer's
  folded base offset: the reference anchors `ecx` at `esi + 0x870`
  (`m_particles[49].velocity.y`), so its memory operands use negative/`+4`
  displacements, while our build anchors at `esi + 0x858`
  (`m_particles[49].pos.y`) with the equivalent positive displacements. This is
  a VC6 induction-variable candidate tie-break
  (`c2/globopt/merge_parallel_induction_variables.c` keeps the derived IV with
  the largest use count; the source shape chooses which field address survives).
  A probe confirmed that adding an identity write to `p->velocity.y` (which VC6
  eliminates completely from the instruction stream) makes the update loop
  byte-identical, but that would be an artificial no-op added only to steer
  compiler candidate selection, so it is left out per the style rules.
