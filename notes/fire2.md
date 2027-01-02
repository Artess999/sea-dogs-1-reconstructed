# Fire2 - closed record

Status: **CLOSED** (2026-12-26). 16 module functions, all implemented,
Accuracy **100.00%**, Progress **100.00%**, Implemented 16/16. `datacmp` 0
issues; `verexp` empty; all three vtables 100; Rich set identical including
counts (`COMPILER-MATCH`). `.text` `0x45f2` on both sides, `.rdata` `0x8cb`
and `.data` `0xd40` equal the reference; `.reloc` `0x570` against `0x572` (552
entries on both sides, three sit at a different RVA, all in the CRT region).
Structure audit: `gap-unexplained` 0, 0 strong structure-only starts, and no
`code` / `unclassified` span inside the module range `0x10001000 ..
0x10001589`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 16/16 (all 16 function rows raw 100.00) |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x45f2` on both sides |
| `.rdata` / `.data` | identical (`0x8cb` / `0xd40`) |
| `.reloc` | ours `0x570`, reference `0x572` |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`, target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`; Rich identical including counts (39 / 1 / 40 / 3 / 2 / 9 / 5) |
| `build_debug_vc6.py` | `.text 0x45f2 bytes on both sides` |

Rows at 100: the constructor, every Entity stub, the base class methods, the
factory, `FIRE2::Init`, `FIRE2::Realize`, `FIRE2::ProcessMessage`,
`FIRE2::Execute`, and the three tables.

## Inventory

`python tools/recon/ref_inventory.py --target Fire2`: 125 bodies, **16 module**,
109 library, **0 unknown**; export `0x10001130`. IDA 125 / Ghidra 102,
crosscheck ok (24 IDA-only). `--check-catalogue` reports no missing module body.

| ref address | body | catalogue symbol / report row | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY` constructor (69 B) | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001060 | `xor eax,eax; ret 8` | `?CreateState@Entity@@UAEKKK@Z` (`Entity::Realize`) | 100 |
| 0x10001070 | `xor eax,eax; ret 4` | `?f2@Entity@@UAEKK@Z` (`Entity::ProcessMessage(unsigned long)`) | 100 |
| 0x10001080 | `ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x10001090 | `m_flags = 0x10` | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010a0 | `ret 4`, returns 0 | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x100010b0 | six dwords into `+0x140` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001100 | `m_pos[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001120 | `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001130 | `CreateEntity`, `new 0x184`, **no argument** | `?CreateEntity@@YAPAVEntity@@XZ` (`CreateEntity`) | 100 |
| 0x10001160 | deleting destructor | `??_GEntity@@UAEPAXI@Z` (report ``FIRE2::`scalar deleting destructor'``) | 100 |
| 0x10001180 | `Init` (380 B) | `?Init@FIRE2@@UAEHPAX@Z` (`FIRE2::Init`) | 100 |
| 0x10001300 | `Realize` (257 B) | `?Realize@FIRE2@@UAEJKJ@Z` (`FIRE2::Realize`) | 100 |
| 0x10001410 | `ProcessMessage` (237 B) | `?ProcessMessage@FIRE2@@UAEJPAE@Z` (`FIRE2::ProcessMessage`) | 100 |
| 0x10001500 | `Execute` (137 B) | `?Execute@FIRE2@@UAEJK@Z` (`FIRE2::Execute`) | 100 |

Vtables: **0x100060a0** `GAME_ENTITY` (11 slots), **0x100060cc** `Entity`
(9 slots), **0x100060f0** `FIRE2` (11 slots), all 100.

The three tables share one deleted-destructor body at `0x10001160`, the same
shape FIRE has: the derived classes declare no destructor, so `entity.h`'s
inline virtual destructor supplies the only `??_G` body and every table's slot 0
points at it.

## Contract facts

- **The export takes no argument** (`?CreateEntity@@YAPAVEntity@@XZ`), the FIRE
  shape rather than the `PAD` form the other modules use.
- **Object 0x184.** `+0x140`/`+0x14C` the two float[3] the base setters write
  (`m_pos`, `m_dir`), `+0x0C` `m_flags`, `+0x10` the `svecha%d.cff` texture
  handle (the base constructor's `-1` is overwritten here, so `Init` has no
  handle check, unlike FIRE), `+0x158` a byte texture selector, `+0x15C`/
  `+0x160` the `fire3.tf`/`fire4.tf` handles, `+0x168` the "ready" flag,
  `+0x16C` the frame (0..15, the draw's last argument), `+0x170` the generation
  (0..15), `+0x174` the millisecond accumulator, `+0x178` a float height,
  `+0x17C` the api, `+0x180` the service.
- **`Init`** stores the api, asks `VAPI::GetLayerId()`/`VAPI::GetService(...,
  2)` for the service, sets `m_flags = 0x13`, picks one of two candle textures
  with `(float)rand() * (1.0f/32767.0f) > 0.5f`, and on success loads
  `svecha0.cff`/`svecha1.cff` through `VAPI::LoadResourceByName(1, name)`. With
  a valid handle it calls `SERVICE::GetBounds(m_handle, m_boundsB.v,
  m_boundsA.v)` and stores the returned radius in `m_radius`, then zeroes
  `unk_128[3]`. In `COMMON_H/game_entity.h:48-49` the `GAME_ENTITY` fields are
  `m_boundsA` at `+0x110` and `m_boundsB` at `+0x11C`; the `SERVICE::GetBounds`
  signature is `GetBounds(dword handle, float *outA, float *outB)`, so the call
  passes `m_boundsB.v` as `outA` and `m_boundsA.v` as `outB` (asm 10001180 at
  `0x10001247 lea edi,[esi+110h]` pushes `m_boundsA.v` as the second argument,
  then `0x1000124e lea edi,[esi+11Ch]` pushes `m_boundsB.v` as the first),
  which reproduces the reference's register reuse in the call setup. A `-1`
  from either `fire3.tf` or `fire4.tf` (both through
  `SERVICE::LoadTextureResource`) fails the call. Finally `m_height = 0.07f`
  and the four counters/flag are cleared.
- **`Realize`** (0x10001300) builds `(m_pos.x, m_pos.y + m_height, m_pos.z)`
  **as a struct local** (that is what puts `px` at the frame's lowest slot and
  `pz` at the highest; three separate float locals come out reversed and cost
  5 points), calls `SERVICE::RenderCoreItem(m_id)`, returns -1 until the message
  pass has set `m_ready`, then five `SetRenderState` calls (`0x0F,0`,
  `0x1B,1`, `0x13,0x0A`, `0x14,2`, `0x0E,0`), one
  `DrawGridSprite(x, y, z, 0.05f, m_texture[m_textureSelector], 1.0f, 4, 4,
  m_frame)` and the two restoring states (`0x0E,1`, `0x1B,0`).
- **`ProcessMessage`** returns -1 on a null message; for `head.type == 0x0E` it
  reads the payload through the typed cursor union
  `FIRE2_MESSAGE_CURSOR { dword *words; float *floats; }` initialized from
  `&message->reserved` (`*cursor.floats++` for x/y/z, matching the reference
  `add eax,4` payload walk), copies three floats from `+0x10` into `m_pos`,
  sets `m_dir = (0,1,0)`, asks `SERVICE::GetFrameCount(m_handle)` for the frame
  count and walks the frames with
  `SERVICE::GetTrack(&frameScale, &frameAux, m_handle, i)` until a frame named
  `"up"` is found, then stores `frame->height + 0.025f` into `m_height`. Every
  path in the branch ends with `m_ready = 1`.
- **`Execute`** (0x10001500) returns -1 until `m_ready`, adds the delta to
  `m_clock`, and every 100 ms steps `m_frame` (16 frames), then `m_generation`
  (16 generations, which sets `m_textureSelector = 1` and returns 0 - the engine
  drops the entity). Clearing the generation clears `m_textureSelector` again.
- **The `"up"` compare is `strcmp(frame->name, "up")`.** Under the target
  flags (`/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`) VC6 expands the constant
  literal `strcmp` to the reference's exact sequence `mov edi, "up";
  lea esi, [eax+0x24]; mov ecx, 3; xor edx, edx; repe cmpsb` (3 bytes,
  including the terminating NUL). `memcmp(frame->name, "up", 3)` emits the same
  instructions but schedules `mov ecx,3` before `mov edi`/`lea esi`
  (`lower_memcmp.c` vs `lower_strcmp_inline.c`), leaving raw 98.68; plain
  `/O2 /Ow` lowers `strcmp` to the byte-loop intrinsic instead. A probe TU
  with `/FA` and the backend sources settled it.
- **The texture pick must be `if (float > 0.5f) x = 0; else x = 1;`.** The
  plain `bool x = expr;` form materialises *true* as the default (`mov
  byte [slot], 1; jne; mov byte [slot], 0`) at 97.30; the if/else with the
  **zero branch first** gives the reference's `mov byte [slot], bl; je; mov
  byte [slot], 1`. Both forms keep the frame at `0x108` and share the slot with
  the `_rand` temporary; the `if (x) = 1; else = 0` order does not.
- **`memset(unk_128, 0, 0x0C)`**, not three `= 0.0f` stores: the `/Oi` inline
  expansion is the reference's `lea ecx,[esi+0x128]; xor eax,eax;` plus three
  dword stores.

## Residues

- **`Init` raw 100 (closed 2026-12-22).** Before the canonical `GetBounds`
  signature restoration the call site used float-valued bit-cast temporaries;
  MSVC6 evaluated both pointer casts into `eax`/`edx` before pushing and
  reloaded `m_handle`, losing the reference's immediate `lea edi`/`push`
  sequence and `eax` reuse. Passing the `GAME_ENTITY` bounds pointers in the
  source order `m_boundsB.v, m_boundsA.v` through the shared
  `SERVICE::GetBounds(dword, float *, float *)` interface reproduces the
  reference exactly.
- **`ProcessMessage` raw 100 (2026-12-26).** The typed
  `FIRE2_MESSAGE_CURSOR` union reproduces the reference payload walk
  (`add eax,0x10` in the prologue and `add eax,4` between x/y and z) without
  raw pointer casts, and `strcmp(frame->name, "up")` under the explicit target
  flags reproduces the constant-size `repe cmpsb` expansion in the reference
  order (`edi`, `lea esi`, `ecx`). All instructions, calls, stores and register
  roles match (`ebx` = this, `ebp` = frame index); no raw residue remains.

- All vector fields and locals use the original common `CVECTOR`
  (`COMMON_H/cvector.h`); `SetAllValues` takes float parameters with direct
  `x/y/z` stores and `SetValue` indexes `v[3]`.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `FIRE2.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (FIRE2)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-10).
- Scanner: `python tools\recon\style_rules_scan.py --module FIRE2 --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=1 (r6 1) -> after candidate=1 (r6 1); fixed 0, retained documented exception 1. Final global scan candidate 413; FIRE2 candidate 1.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 1 | 1 | exception 1 | `FIRE2.h:14` `class FIRE2` is kept as the module/domain identity name; the reference binary has no class symbols/RTTI/debug names (only `Fire2` module identity and `CreateEntity` export), while project annotations/PDB use the reconstructed `FIRE2` decorated names (`annotations/FIRE2.cpp:33-40`, vtables `0x100060a0`/`0x100060f0`) |
| 7-8 | 0 | 0 | - | - |

- Retained exceptions (documented in 8.75): `FIRE2.h:14` class name `FIRE2` module/domain identity (project annotations/PDB identity).
- Original-engine bug references: #406 (`Fire2::Init` geometry-load failure) and #407 (`ProcessMessage` unchecked `GetTrack`) preserved; GOG patches: none.
- Cross-module checks: `FIRE2.h` unchanged and included only by FIRE2/Fire2 sources; only FIRE2 rebuilt. Canonical target/report name is `Fire2`.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --target Fire2 --skip-build parity `.text 0x45f2` bytes on both sides.
  - reccmp --nolib: 16/16 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.

## Original bug fixes (2027-01-02)

- #406: `FIRE2::Init` now returns 0 when the candle geometry `LoadResourceByName` fails instead of continuing and reporting success with `m_handle == -1`.
- #407: `FIRE2::ProcessMessage` now checks the `GetTrack` result for NULL before dereferencing `group->m_name` and continues to the next track.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
