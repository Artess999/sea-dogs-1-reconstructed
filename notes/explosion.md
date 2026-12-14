# EXPLOSION - first round record

Status: **IN PROGRESS** (2026-12-13). 10 module functions, all implemented,
Accuracy **92.79%**, Progress **92.79%**, Implemented 10/10. `datacmp` 2 variables
/ 0 issues; `verexp` empty; both vtables 100; Rich set identical including counts
(`COMPILER-MATCH`). `.rdata` `0x87f`, `.data` `0xd20` and `.reloc` `0x57c` equal
the reference; `.text` `0x46e2` now equals the reference (the three open rows
below are scheduling/layout). Structure audit: `gap-unexplained` 0, 0 strong structure-only starts, no
`code`/`unclassified` span inside the module range `0x10001000 .. 0x1000164f`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **92.79%**, Progress **92.79%**, Implemented 10/10 |
| `datacmp --all` | 2 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | `0x46e2` on both sides |
| `.rdata` / `.data` / `.reloc` | identical (`0x87f` / `0xd20` / `0x57c`) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts (38 / 1 / 40 / 3 / 1 / 10 / 3) |

Rows at 100: the factory, every Entity stub including the deleting destructor,
`Realize` (effective; only the `ebx`/`ebp` roles of the zero/counter swap) and
both tables. The target row carries `/Ow`; it raised `f4` 62.75 -> 77.50 and
Accuracy 91.31 -> 92.79, and brought `.text` to the reference size. Residues:
`Init` 0.7536, `f4` 0.7750, `ProcessMessage` 0.7500.

## Inventory

`python tools/recon/ref_inventory.py --target EXPLOSION`: 120 bodies, **10
module**, 110 library, **0 unknown**; export `0x10001000` (the factory is the
first body, the TOUCH shape). IDA 120 / Ghidra 103, crosscheck ok (18 IDA-only).
`--check-catalogue` reports no missing module body.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity`, `new 0x384`, no argument | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001020 | `ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001030 | `xor eax,eax; ret 4` | `?Execute@Entity@@UAEKK@Z` | 100 |
| 0x10001040 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001050 | `xor eax,eax; ret 8` | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001060 | deleting destructor | catalogued `??_EEXPLOSION@@UAEPAXI@Z` | 100 |
| 0x10001080 | `Init` (620 B) | `?Init@EXPLOSION@@UAEKPAX@Z` | 0.7536 |
| 0x100012f0 | `f4` (472 B) | `?f4@EXPLOSION@@UAEKKK@Z` | 0.7750 |
| 0x100014d0 | `ProcessMessage` (197 B) | `?ProcessMessage@EXPLOSION@@UAEKPAUMESSAGE@@@Z` | 0.7500 |
| 0x100015a0 | `Realize` (168 B) | `?Realize@EXPLOSION@@UAEKK@Z` | 100* |

Vtables: **0x10006098** `EXPLOSION` (9 slots - the class adds no virtuals of its
own) and **0x100060bc** `Entity` (9 slots), both 100.

The reference's deleting destructor row needs the **vector** symbol
`??_EEXPLOSION@@UAEPAXI@Z`, not `??_G...`: the class declares no destructor, so
ICF folds `??_GEXPLOSION` and `??_GEntity` onto one body and the analysis PDB
keeps two publics at that address (`??_GEXPLOSION` then `??_EEXPLOSION`). The
importer keeps the last decorated name, so `??_G` and `??_GEntity` both fail to
match and the row drops out of the report entirely (`--debug` prints "Failed to
match ... with symbol").

## Contract facts

- **Object 0x384.** `+0x0C` `m_flags` (1), `+0x10` the `fire.tf` handle,
  `+0x84`/`+0x88`/`+0x8C` the emitter origin (the draw adds it to each particle,
  the message pass folds 10% of the payload direction into it), `+0x90` 1.0f,
  `+0x94`/`+0x98` 0, `+0xA0` a 500 ms budget (signed), `+0xA8` the 20-particle
  array (stride 0x24), `+0x378` the api, `+0x37C` the draw service and `+0x380`
  the "eboom" service.
- **The particle is `{dword limit; dword counter; float ratio; pos[3]; vel[3];}`**
  and `limit`/`counter` are **unsigned** (`dword`): `(float)counter / limit`
  then compiles to the reference's `mov [esp+..],0; fild qword [esp+..]` zero
  extension followed by `fidiv dword`. With `long` the row loses 24 points
  (probe TU with `/FA` settled it).
- **`Init`** takes the api, then two services through `v50(2)`/`v50(3)` +
  `v59`, sets `m_flags = 1`, `m_A0 = 500`, the origin to zero, `+0x90 = 1.0f`,
  and caches the `fire.tf` handle in the module global `s_texture` (starts at
  -1; a second `Init` reuses it). The 20 particles then get a *spherical* launch
  direction: `radius = (rand()-0x3FFF) * (1/32767) * 0.09f` and three angles
  `rand() * (1/32767) * 6.2831998f`, so
  `pos.x = (sin3*sin1*cos2 - cos3*sin2) * radius`,
  `pos.y = (cos3*sin1*cos2 + sin3*sin2) * radius`,
  `pos.z = cos1*cos2*radius`; `vel = pos * 1.1f` (written through a struct
  local, which is what produces the reference's temp-then-copy stores);
  `limit = 2500 + (int)((float)((rand()-0x3FFF) * 700) * (1/32767))`.
- **`f4`** sets four device states (`0x1B,1`, `0x13,5`, `0x14,4`, `0x0E,0`),
  walks the particles backwards and for `ratio < 1.0f` computes
  `frame = (int)(ratio*8.0f)`,
  `weight = ratio < 0.5f ? 1.0f - 2*ratio : (ratio-0.5f)*2`,
  `t = counter * 0.001f`, `len = |vel|`, `speed = len*t - t*t*0.0005f`, a
  **second** `|vel|` for the normalization, `pos = vel/len * speed` (again
  through a struct local), `scale = (1-ratio)*0.15f`, then
  `v11(pos.x+m_84, pos.y+m_88, pos.z+m_8C, scale, m_handle, weight, 4, 4, frame)`.
  The two lengths come from an **inlined helper taking the vector by `const`
  reference** (`EXPLOSION_LENGTH`): VC6 inlines it twice and does *not* merge the
  two `fsqrt`s, which is the reference's shape. One `sqrt(...)` expression
  written twice is merged into a single `fsqrt` (probe TU confirmed), and passing
  the vector by value instead copies it to the stack first.
- **`ProcessMessage`** returns 0 on a null message; for `head.type == 0x0E` it
  copies the payload struct at `+0x14` into the origin, copies the payload
  struct at `+0x24` into a local, adds 10% of it per axis, then calls
  `SERVICE::v01("eboom", &m_origin, 0)` on the second service.
- **`Realize`** subtracts the delta from `+0xA0`, walks the particles backwards
  and for `ratio < 1.0f` does `counter += delta`,
  `ratio = (float)counter / limit`, `if (ratio < 1.0) ++alive;`; when nothing is
  alive and the budget went negative it calls the cdecl api slot `0xB4` with
  `(api, 0x0C, 0, (word)m_id, 0)`, the same shape FIRE and the WS modules use.
- **The globals are `static float s_rand_scale = 1.0f/32767.0f; static long
  s_texture = -1;`.** `const` on the float puts it in `.rdata` and shifts both
  vtables by 0x28; non-const lands at `0x10007030` as the reference has it.
  Both need `GLOBAL` markers in the catalogue (a real declaration line, not a
  `//` comment) or every `fmul [<OFFSET4>]` counts as a mismatch.

## Residues

- `Init` 0.7536: 640 bytes against 620. The particle pointer is anchored on
  `this+0xB8` instead of the reference's `this+0xBC`, so every displacement
  reads four lower, and the angle temps pack into 6 slots where the reference
  uses 8 (it keeps `a1`/`a2` and copies `c3` into its own slot instead of
  reusing `a2`'s). The instruction multiset is the same; the stores and the
  `fild`of the rand results sit in a different schedule.
- `f4` 0.7750: 448 bytes against 472. The two `fsqrt` blocks now match the
  reference instruction for instruction (the inlined length helper); what is
  left is that our allocator spills `t` to the frame instead of holding it in
  `ST(1)` across the first `sqrt`, anchors the particle pointer on `pos.y`
  rather than `vel.z`, and emits the three `pos` stores in the divisions' order
  instead of the reference's fill-then-copy. Writing the two lengths into two
  plain variables did not defeat the CSE; the helper did.
- `ProcessMessage` 0.7500: 208 bytes against 197. The payload pointers are
  materialized differently (`lea esi,[edx+0x14]` + `add edx,0x24` against the
  reference's `lea edx,[eax+0x14]; mov esi,edx; add edx,0x10`), and the null
  path needs an explicit `xor eax,eax` because our scheduler keeps `message` in
  `edx` rather than `eax`.
