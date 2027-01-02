# Marker - reconstruction record

Status: **closed** (2026-12-17). 21 module functions, all implemented,
`reccmp --nolib` reads Accuracy **100.00%**, Progress **100.00%**, Implemented
**21/21**. All 21 function rows and all three vtables are raw exact. `datacmp` 1 variable / 0 issues (`g_texture` = -1), `verexp` empty,
three vtables 100, Rich set identical including counts (`COMPILER-MATCH`), and
all four section sizes equal to the reference. PE structural audit:
`gap-unexplained` 0, no strong structure-only start, no `code`/`unclassified`
span in `0x10001000..0x100015a0`.

`MARKER::ProcessMessage` closed to raw 100 by mirroring the reference payload
view (`message = (MESSAGE *)&message->reserved;` followed by
`MESSAGE_PAYLOAD_WORD` `word0`/`word1` reads and `id == m_entries[i].m_target`
comparand order, which restores the `edi`/`ebx` roles and the trailing
`add eax,0x10`). `MARKER_ELEMENT::Realize` is raw exact through a function-local
`#pragma optimize("w", on)` (see Residues/Gotchas).

The count is 21, not the inventory's 19 module bodies: IDA merges
`CreateEntity` and `??0MARKER` into one 79-byte body at 0x10001000 because the
tail `jmp ??0MARKER` looks like an intra-function jump. They are two functions
of 32 and 48 bytes; see Gotchas.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 21/21 |
| rows below 100 | none (all 21 rows raw 100) |
| `datacmp --all` | 1 variable, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` / `.rdata` / `.data` / `.reloc` | `0x4612` / `0x87f` / `0xd20` / `0x566` - **all four identical to the reference** |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts, `COMPILER-MATCH`, no ref-only/ours-only |
| structure audit | `gap-unexplained` 0, 0 strong structure-only starts, module range all `padding`/instruction |

## Inventory

`python tools/recon/ref_inventory.py --target Marker`: 129 bodies, **19 module +
1 unknown** (the unknown is the element's deleting destructor at 0x10001390, a
module body), 109 library, export `0x10001000`
(`?CreateEntity@@YAPAVEntity@@PAD@Z`). Two translation units: the MARKER class in
`Marker.cpp`, the element class in `Marker_Element.cpp`. The catalogue marks
**21** functions in the 0x10001000..0x10001593 range (the inventory's 19 module
bodies plus the 0x10001020 constructor and the 0x10001390 element destructor).

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity`: `new 0x50C`, null check, tail `jmp ??0MARKER` (32 B) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001020 | `MARKER::MARKER`: Entity vptr, 16 element constructors, MARKER vptr (48 B) | `??0MARKER@@QAE@XZ` | 100 |
| 0x10001050 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001060 | `ret 0Ch`, returns 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001070 | `ret 4`, returns 0 (folded 4-way) | `?f2@Entity@@UAEKK@Z` | 100 |
| 0x10001080 | `ret 8`, returns 0 (folded pair) | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001090 | Entity scalar deleting destructor, stores the Entity table | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100010b0 | MARKER scalar deleting destructor (calls the dtor, then deletes) | `??_EMARKER@@UAEPAXI@Z` | 100 |
| 0x100010d0 | `MARKER::~MARKER`: vptr, 16 element destructors backwards, Entity vptr | `??1MARKER@@UAE@XZ` | 100 |
| 0x10001100 | `MARKER::Init` (113 B) | `?Init@MARKER@@UAEHPAX@Z` | 100 |
| 0x10001180 | `MARKER::ProcessMessage` (220 B) | `?ProcessMessage@MARKER@@UAEJPAE@Z` | 100 |
| 0x10001260 | `MARKER::Realize` (232 B), the whole frame | `?Realize@MARKER@@UAEJKJ@Z` | 100 |
| 0x10001350 | `ret 4`, returns 0 (`MARKER::Execute`) | `?Execute@MARKER@@UAEJK@Z` | 100 |
| 0x10001360 | `MARKER_ELEMENT::MARKER_ELEMENT` (37 B) | `??0MARKER_ELEMENT@@QAE@XZ` | 100 |
| 0x10001390 | element scalar deleting destructor (the inventory's one "unknown") | `??_GMARKER_ELEMENT@@UAEPAXI@Z` | 100 |
| 0x100013b0 | element destructor body: vptr only (7 B) | `??1MARKER_ELEMENT@@UAE@XZ` | 100 |
| 0x100013c0 | `Spawn(id)`: texture once, target, offset, speed, clear dead | `?Spawn@MARKER_ELEMENT@@QAEXK@Z` | 100 |
| 0x10001400 | `Kill`: `if (!dead) speed = -2.0f` | `?Kill@MARKER_ELEMENT@@QAEXXZ` | 100 |
| 0x10001410 | `Realize(delta)` (194 B): life, angle, vertex, colour, draw | `?Realize@MARKER_ELEMENT@@QAEXM@Z` | 100 |
| 0x100014e0 | `UpdatePosition` (88 B) | `?UpdatePosition@MARKER_ELEMENT@@QAEXXZ` | 100 |
| 0x10001540 | `GetOffset` (83 B): the node scale clamped to 0.5..3.0 | `?GetOffset@MARKER_ELEMENT@@QAEMXZ` | 100 |

Vtables: **0x10006098** `MARKER` (9 slots), **0x100060bc** `Entity` (9 slots),
**0x100060e4** `MARKER_ELEMENT` (one slot: the destructor). MARKER overrides
`Init`, `Execute`, `Realize` and `ProcessMessage` and declares its own destructor; the
element class has no other virtual.

## Contract facts

- **MARKER object 0x50C.** `+0x04`/`+0x08` unused, `+0x0C` flags (`|= 1` in
  Init), `+0x84` api, `+0x88` service, `+0x8C` sixteen `MARKER_ELEMENT` objects
  (stride 0x48; `0x8C + 16*0x48 = 0x50C`).
- **MARKER_ELEMENT object 0x48.** `+0x00` vptr, `+0x04` api, `+0x08` service,
  `+0x0C` byte "dead/free" (1 in the constructor, 0 in `Spawn`, set back to 1 at
  the end of life), `+0x10` target id, `+0x14` vertical offset,
  `+0x18` angle, `+0x1C` life, `+0x20` speed, `+0x24` base Y, and the 0x20-byte
  draw block at `+0x28` (`+0x00` 0, `+0x04` x, `+0x08` y, `+0x0C` z,
  `+0x10` u = 0.4, `+0x14` 0, `+0x18` colour, `+0x1C` 0).
- **`MARKER::Init`** stores the api, builds `api->v59(api->v50(2))` into +0x88,
  copies both into all sixteen elements (`+0x04`/`+0x08`) and sets `m_flags |= 1`.
- **`ProcessMessage`** has no null check. For `head.type == 0x0E` it reads
  `id` from message +0x10 and a flag byte from +0x14. Flag set: kill all
  sixteen, then re-spawn the element already targeting `id`, else the first
  element whose dead byte is set; each scan spawns and returns. Flag clear:
  kill every element with that target, or all of them when `id == -1`. Returns 0.
- **`MARKER::Realize(a, b)`** returns 0 unless `b == 0`; `step = (float)a * 0.001f`
  (`fild` of the integer argument), then the state calls `(0x15,4)`, `(0x0F,0)`,
  `(0x13,5)`, `(0x14,6)`, `(0x1B,1)`, `(0x0E,0)`, the sixteen element `Realize`
  passes, and `(0x1B,0)`, `(0x0E,1)`, `(0x15,2)`. Always returns 0.
- **`Spawn`** loads `"pointer.tf"` through `SERVICE::v06` once per process into
  `g_texture`, sets the target, `m_offset = GetOffset()`, `m_speed = 3.3333f`
  (0x40555555) and clears the dead byte.
- **`GetOffset`** returns 1.0 without a node, else
  `min(max(node+0x134, 0.5f) * 2.2f, 3.0f)`.
- **`UpdatePosition`** runs when `m_speed > 0.0f || m_life == 1.0f`: resolves
  the node, kills the element when it is gone, else
  `m_baseY = node->y + m_offset` and copies node x/z into the draw block.
- **`Realize`** returns while the dead byte is set; `m_life += delta * m_speed`,
  clamps above 1.0 (life = 1, speed = 0), ends the element below 0.0
  (target = -1, life/speed = 0, dead = 1), advances
  `m_angle += delta * 10.053096771f`, updates the position,
  `vertex.y = sin(angle) * 0.1f + m_baseY`, colour
  `((dword)(life * 255.0f) << 24) | 0xFFFFFF`, then
  `SERVICE::v44(0, g_texture, 1, 1, 1, &vertex)`.
- **Shared headers grew**: `SERVICE` now declares slot 0x28 `v10(texture, face,
  flag)` (Shadow), slot 0xB0 `v44` with six arguments (Marker), and `VAPI` got
  `v42`'s second string and `v73`'s argument (Shadow). No other module calls
  those slots, so their codegen is unaffected.

## Residues

None. All 21 function rows and all three vtables are raw exact at 100.00%.

- **`MARKER::ProcessMessage`** closed to 86/86 instructions by advancing the
  message pointer to the payload view (`message = (MESSAGE *)&message->reserved;`)
  and reading the payload as `MESSAGE_PAYLOAD_WORD` `word0`/`word1`, together
  with `id == m_entries[i].m_target` comparand order. That source shape restores
  the reference register roles (`this` in `edi`, first kill-loop counter in
  `ebx`), the direct `cmp dword ptr [eax+4], 0xe`, and the payload-pointer
  `add eax,0x10`, matching all 86 instructions.
- **`MARKER_ELEMENT::Realize`** is exact through `#pragma optimize("w", on)` /
  `#pragma optimize("w", off)` around just that function (the `/Ow` scheduling
  that closed `WS_VMENU`/`WS_VRADIO`): VC6 stores the colour at `[esi+0x40]`
  before computing `&m_vertex` (`add esi,0x28; push esi`). Marker keeps `[]`
  target flags; a module-wide `/Ow` or `/Oa` breaks `MARKER::Init` in the other
  translation unit. Accepted `.text`/`.rdata`/`.data`/`.reloc` are
  `0x4612`/`0x87f`/`0xd20`/`0x566`, all equal to the reference.

## Gotchas

- **Folded Entity stub names are PDB-survivor names.** The current catalogue
  pairs the two folded zero-ret bodies with the names our analysis PDB exposes:
  `0x10001070` is `?f2@Entity@@UAEKK@Z` (report row `Entity::LoadState`) and
  `0x10001080` is `?Realize@Entity@@UAEJKJ@Z` (report row
  `Entity::CreateState`); `0x10001060` is `?ProcessMessage@Entity@@UAEJKKK@Z`
  (report row `Entity::ProcessMessage`). Both folded names are present in the
  PDB and all 21 rows match at 100%; the earlier note requiring a single
  survivor `?Realize@Entity` for `0x10001070` is stale. A rebuild can change
  which public name is exposed at a folded address, so re-check the PDB and
  report rows after any source/object-order change.
- **A tail `jmp` can hide a function from the inventory.** The reference has
  **two** functions where `ref_inventory` reports one 79-byte body:
  `CreateEntity` (0x10001000, 32 bytes: `operator new`, null check, `mov
  ecx,eax; jmp 0x10001020`) and `??0MARKER` (0x10001020, 48 bytes: its own
  prologue `push ebx; mov ebx,ecx`, the 16 element constructors, `mov eax,ebx;
  retn`). IDA followed the tail jump and merged the two into one procedure, so
  the body looked like an inline-copied constructor and the source was written
  with an inline constructor - which put the row at 0.7170. The reference is
  just `return new MARKER;` with an **out-of-line** constructor: VC6 emits the
  null check and a tail `jmp ??0MARKER`, exactly as a probe TU reproduced. The
  fix was to declare `MARKER();`, define it out of line, define it *after*
  `CreateEntity` (the reference order) and catalogue 0x10001020 separately;
  both rows then read 100 and the module count is 21.
- **Float comparison idioms decide rows.** `>=` compiles to `test ah,1` while
  `>` compiles to `test ah,41h` (calibrated with a `/FA` probe through the same
  `CL`); the reference's clamps are `>` in all three places
  (`m_life > 1.0f`, `m_speed > 0.0f` in the `||` guard, `value > 3.0f`), and
  `UpdatePosition` is written as the positive `if (m_speed > 0.0f || m_life ==
  1.0f)` block so the guard compiles to `test ah,41h; je body`.
- **The element's `u` is 0.4f** (0x3ECCCCCD), not 0.1f: 0.1f (0x3DCCCCCD) is
  only the `sin` scale in `Realize`.
- **The destructor names do not resolve uniformly.** reccmp's name index picks
  one of the two published names at a folded address, and which one differs by
  module: Marker needs `??_GEntity` and `??_EMARKER` and rejects the
  `??_E`/`??_G` counterparts; Shadow needed `??_ESHADOW`. Build, then read the
  "Failed to match ... with symbol" debug lines rather than guessing.
- **Two units, two classes.** The reference links the MARKER TU first and the
  element TU second; `build.ps1` links whatever order `Get-ChildItem` returns,
  so ours lands the element TU first. Order is not acceptance (the four section
  sizes still match), and reccmp pairs by name.
- **One IDA coverage gap needs a note.** `coverage.before` marks
  `0x10001385..0x100013b0` "unexplained" (11 bytes of 0x90 alignment padding
  after the element constructor plus the deleting destructor at 0x10001390).
  The catalogue mentions the address with its evidence, which is what
  `blindspots` requires to close `gap-unexplained` back to 0.


## P5 named constants

- Touched files: `Marker.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Original bug fixes (2027-01-02)

- #120: every listed ProcessMessage guards NULL pData before dereferencing it; Shadow also guards missing api, Tornado guards missing coordinator/smoke, FOUNTAIN guards missing sound service.
- #387: constructor initializes m_baseY and vertex x/y/z (and api/service/target/offset/speed); Spawn resets draw fields; UpdatePosition clears position fields when the target entity is missing.
