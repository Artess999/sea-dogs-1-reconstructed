# FIRE - first round record

Status: **IN PROGRESS** (2026-12-22). 16 module functions, all implemented,
Accuracy **98.63%**, Progress **98.63%**, Implemented 16/16. `datacmp` 0 issues;
`verexp` empty; all three vtables 100; Rich set identical including counts
(`COMPILER-MATCH`). `.rdata`/`.data`/`.reloc` match the reference; `.text` is
`0x48b2` against `0x48e2` (48 bytes, body ordering and the residue below).
Structure audit: `gap-unexplained` 0, 0 strong structure-only starts.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.63%**, Progress **98.63%**, Implemented 16/16 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | ours `0x48b2`, reference `0x48e2` |
| `.rdata` / `.data` / `.reloc` | identical (`0x8aa` / `0xd00` / `0x57e`) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts (39 / 1 / 45 / 3 / 2 / 9 / 3) |

Rows at 100: the constructor, both class tables, every Entity stub, the
`FIRE_BASE` methods, the factory, `FIRE::Init`, `FIRE::Realize` and
`ProcessMessage` (effective 100, raw matching 0.9919). Residue: `Execute`
0.7803.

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
| 0x10001050 | `ret 8`, returns 0 | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001060 | deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001080 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001090 | `ret 4`, returns 0 | `?Execute@Entity@@UAEKK@Z` | 100 |
| 0x100010a0 | `ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100010b0 | `m_flags = 0x10` | `?Init@FIRE_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | six dwords into `+0x140` | `?SetAllValues@FIRE_BASE@@UAEKKKKKKK@Z` | 100 |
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
  vector use a dword bit copy into `VEC3_UNION pos` and a `float[3]` zeroed
  output, which reproduces the reference prologue and register schedule.
- **`Execute`**: `step = delta * 0.001f`, service transform, `m_timer -= delta`.
  While the timer is positive it computes
  `count = (int)((rand() - 0x3FFF) * 0.000153f + step * 8.0f + m_16C)`, keeps
  the fraction in `m_16C` and spawns that many into the first slot whose ratio
  is `>= 1.0f`: position = origin + `(rand() - 0x3FFF) * 1e-06f` per axis,
  velocity = `0.1f / |m_dir| * dir` plus the same jitter, limit =
  `0x9C4 - (int)((rand() - 0x3FFF) * 700 * -3.0517582e-05f)`, counter 0, ratio
  0. The update loop walks the array backwards (`pos += vel * step`,
  `counter += delta`, `ratio = counter / limit`) and, when nothing is alive and
  the timer is negative, calls the vapi command table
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
- `Execute` 0.7803: the position goes through three float locals and a struct
  fill (the same shape that fixed `Realize`); the position copy is field by field
  instead of a struct assignment, which put the values on the same stack slots
  the reference uses, but the reference also goes through a temp (`fld`/`fstp`
  into +0x20, then dword moves into the call struct at +0x38) and its frame is
  `0x34` against our `0x30`. The update loop's pointer base also differs by
  `0x18` (`[ecx-0x1C]` against `[ecx+0x10]`) - same fields, different folded
  displacement.
