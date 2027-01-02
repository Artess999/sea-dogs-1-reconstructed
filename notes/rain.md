# Rain - reconstruction record

Status: **CLOSED** (2026-12-25). All 18 module bodies are implemented and match
at 100% (`Implemented == function_count`); `datacmp` 1 variable / 0 issues;
`verexp` empty; all three vtables 100%; PE structural audit clean in the module
range.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented **18 / 18** (`function_count` 18) |
| `reccmp-datacmp --all --verbose` | **1 variable, 0 issues** (`?$S1@?1??DrawDrops@RAIN@@QAEXXZ@4EA` at `0x1004a1e8` MATCH) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%** (`0x10007098`, `0x100070c4`, `0x100070e8`) |
| `.text` | ref/accepted/analysis **0x5382** |
| `.rdata` | ref/accepted **0x8ca**, analysis **0x8ea** (+0x20 debug directory) |
| `.data` | ref/accepted/analysis **0x42740** |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects x2) + RTM `VC98\LIB`, `/ML /GX-`; target flags `["/Ow"]`; Rich **COMPILER-MATCH**, all 7 entries and counts identical |
| analysis parity | `.text` `0x5382` bytes on both sides (`build_debug_vc6.py --target Rain`) |
| structure audit | module range `0x10001000..0x10001e2f`: no `code`/`unclassified` span and no strong structure-only start; every unexplained span starts at `0x100042d7` or above (CRT). `blindspots`: `gap-unexplained: 1` (0 with non-padding bytes), 0 strong structure-only starts, Ghidra 108 same-start / 0 Ghidra-only, 485 starts, 1 outside-IDA start (0 strong); span classes padding 3315 B / 21, data 62 B / 2, code 27 B / 1, unclassified 36 B / 6, all in CRT |

## Inventory and catalogue

`ref_inventory.py`: **133** bodies, **17 module**, **116 library**, **0 unknown**;
export `0x10001150` (`?CreateEntity@@YAPAVEntity@@XZ`, no argument, returns
`new RAIN`). The module code prefix is `0x10001000..0x10001e2f`; the first CRT
body is `??3` at `0x10001e30`.

The catalogue marks the 17 module bodies plus the compiler-generated local
static destructor `$E2` at `0x10001b40` (1-byte `ret`, classified `nullsub_1`
by IDA; it is module code, marked `FUNCTION` by name like FOUNTAIN), and 8
LIBRARY markers (`??3`, `__fpmath`, `??2`, `_atexit`, `_rand`, `__CRT_INIT@12`,
`__DllMainCRTStartup@12`, `_DllMain@12`). `ref_inventory --check-catalogue`
reports no missing module body (17 module, 26 markers: 18 FUNCTION + 8
LIBRARY). The folded Entity/GAME_ENTITY names are the current PDB/report
survivors listed in the table below (`??0GAME_ENTITY@@QAE@XZ`,
`?Init@GAME_ENTITY@@UAEHPAX@Z`, `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z`,
`?SetValue@GAME_ENTITY@@UAEKKM@Z`, `?Realize@GAME_ENTITY@@UAEJKJ@Z`,
`??_GEntity@@UAEPAXI@Z`); the report row names are `GAME_ENTITY::GAME_ENTITY`,
`GAME_ENTITY::Init`, `GAME_ENTITY::SetAllValues`, `GAME_ENTITY::SetValue`,
`GAME_ENTITY::Realize`, `Entity::scalar deleting destructor`.

Data markers: the reference's `RAIN_DRAW_BUFFER buffer` lives at `0x100087e0`
(size `0x41A08`, vertices 0x36B00 + unreferenced 8-byte slot + triangles
0xAF00) followed by the compiler guard byte at `0x1004a1e8`. VC6 does not emit
function-local statics as PDB `S_LDATA32`/`S_GDATA32` records; the only
PDB-visible module DATA symbol is the guard
`?$S1@?1??DrawDrops@RAIN@@QAEXXZ@4EA`, which the catalogue marks as `GLOBAL`
at `0x1004a1e8`. The function-local `buffer` marker is not in the catalogue:
both sides resolve the two `buffer` address operands (`0x100087e0`) as the same
encounter-order placeholder, so `datacmp` reports 1 variable / 0 issues and
`DrawDrops` matches without a synthetic recomp-side symbol. `gap[2]` in
`RAIN_DRAW_BUFFER` is named `unk_36B00[2]` with the `+0x36B00 .. +0x36B07`
offset comment (unreferenced slot; `~RAIN_DRAW_BUFFER` stays inline so `$E2`
folds as in the reference).

| ref address | size | body (report row) | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 69 | `GAME_ENTITY::GAME_ENTITY` ctor: vptr, zero 0x84/0x104/0x140 blocks, `m_18=1`, `m_handle0=-1` | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | 8 | `Entity::Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001060 | 5 | `Entity::Realize`, folded `ret 8` zero group | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001070 | 5 | `Entity::ProcessMessage(unsigned long)`, folded `ret 4` zero group | `?Execute@Entity@@UAEJK@Z` | 100 |
| 0x10001080 | 5 | `Entity::ProcessMessage(dword,dword,dword)`, folded `ret 0C` zero group | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001090 | 32 | shared `Entity` scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100010b0 | 15 | `GAME_ENTITY::Init`: `m_flags=0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | 5 | `GAME_ENTITY::ProcessMessage` (folded `ret 4`, 0) | `?Execute@GAME_ENTITY@@UAEJK@Z` | 100 |
| 0x100010d0 | 68 | `GAME_ENTITY::SetAllValues` (`Set6`): six dwords into `m_values.u[0..5]` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001120 | 23 | `GAME_ENTITY::SetValue`: `m_values.f[index]=value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001140 | 8 | `GAME_ENTITY::Realize`: `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | 81 | `CreateEntity`: `new RAIN` (`0x60D4`), inlined ctor stores | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x100011b0 | 63 | `RAIN` scalar deleting destructor (handle release via service v03(handle,0)) | `??_GRAIN@@UAEPAXI@Z` (also `??_ERAIN`) | 100 |
| 0x100011f0 | 395 | `RAIN::Init` (contexts 2/3, view, sea, `spl_rain.tf`/`cloud.tf`, 100 drops, sound `"rain"`) | `?Init@RAIN@@UAEHPAX@Z` | 100 |
| 0x10001380 | 266 | `RAIN::Realize`: draw drops, five render states, splash billboards via v11, restore states | `?Realize@RAIN@@UAEJKJ@Z` | 100 |
| 0x10001490 | 1701 | `RAIN::DrawDrops`: guard/atexit, build 8 verts + 4 tris per drop into static buffers, submit mesh | `?DrawDrops@RAIN@@QAEXXZ` | 100 |
| 0x10001b40 | 1 | `$E2` local static `RAIN_DRAW_BUFFER` destructor | `$E2` (no SYMBOL) | 100 |
| 0x10001b50 | 728 | `RAIN::Execute`: splash timers, 50 drops, 400 splashes (rand, view, sea height), drop/splash compaction | `?Execute@RAIN@@UAEJK@Z` | 100 |
| 0x10007098 | - | vtable `GAME_ENTITY` (11 slots) | VTABLE | 100 |
| 0x100070c4 | - | vtable `Entity` (9 slots) | VTABLE | 100 |
| 0x100070e8 | - | vtable `RAIN` (11 slots) | VTABLE | 100 |

Two module TUs: `a_base.cpp` (GAME_ENTITY ctor/methods; shared Entity inline stubs
as COMDAT) and `b_rain.cpp` (CreateEntity, derived Init/Realize/DrawDrops
and the local static `RAIN_DRAW_BUFFER` in DrawDrops). `DrawDrops` contains the
module-local static buffers (`vertices[700*8]`, unreferenced 8-byte slot
`unk_36B00[2]`, `triangles[700*4]`); the object size `0x36B00 + 8 + 0xAF00 =
0x41A08` plus compiler guard lands exactly at the reference `.data` guard byte
`0x1004A1E8`, so `.data` is `0x42740` on both sides.

## Object layout (0x60D4)

Base prefix (0x158, same family as Lightning/Smoke):

```
+0x004 m_04  +0x008 m_08  +0x00C m_flags  +0x010 m_handle0 (ctor -1)
+0x014 m_14  +0x018 m_18 (ctor 1)  +0x01C pad[0x68]
+0x084 float m_quad[16] (zeroed by ctor)  +0x0C4 pad[0x40]
+0x104 dword m_104[3] (zeroed)  +0x110 pad[0x30]
+0x140 union {float f[6]; dword u[6];} m_values (zeroed)
```

Derived fields:

```
+0x158 long  m_texture158   "cloud.tf" handle (drop mesh triangles)
+0x15C long  m_texture15C   "spl_rain.tf" handle (splash billboards)
+0x160 CVECTOR m_drops[700]        12 B each {x,y,z}           -> +0x222F
+0x2230 int m_dropCount (Init sets 100; max 700)
+0x2234 RAIN_SPLASH m_splashes[1000] 16 B each {CVECTOR pos; timer} -> +0x60B3
+0x60B4 int m_splashCount (max 1000)
+0x60B8 RAIN_VIEW *m_view           view+0x18 {x,y,z} (VAPI v75(0))
+0x60BC long m_handle               sound handle, ctor -1, Init v01("rain",0,1)
+0x60C0 float m_60C0                ctor 1.0f
+0x60C4 SEA *m_sea                 VAPI v40(v42("sea",0)); vtable +0x2C WaveHeight(x,z)
+0x60C8 VAPI *m_api  +0x60CC SERVICE *m_service (ctx 2)  +0x60D0 SERVICE *m_sound (ctx 3)
```

`RAIN_VERTEX` is the 40-byte face record: `CVECTOR pos` at `+0x00`, three
untouched pad words at `+0x0C/+0x10/+0x14`, `u,v` at `+0x18/+0x1C`,
`color=0x00555555`, `color2=0xFF000000`; `RAIN_TRI` is
`{v0,v1,v2,texture}`; `RAIN_MESH` is the 28-byte descriptor
`{0, verts, tris, count*8, count*4, unk_14, unk_18}` passed to SERVICE::v13
(same 7-dword descriptor shape as FOUNTAIN/LIGHTNING/AlphaBlender; only the
first five fields are written by Rain, leaving `unk_14`/`unk_18` untouched).

## Behaviour

- **Init**: stores api; if null returns 0; `m_flags=0x51`; resolves context 2
  (`m_service`, checked) and context 3 (`m_sound`, but the reference repeats
  the `m_service` null check, reproduced verbatim); resolves `v75(0)` view;
  `v42("sea",0)` returns -1 -> returns -1 (truthy BOOL; original-engine bug #209); `v40` -> `m_sea`; loads
  `"spl_rain.tf"` into +0x15C and `"cloud.tf"` into +0x158 (each must be >=0);
  sets `m_dropCount=100` and copies an uninitialised local `CVECTOR originDrop`
  into all 100 drops (warning C4700; reference behaviour); creates sound
  `"rain"` via `m_sound->v01("rain", 0, 1)`. Returns 1.
- **Execute(delta)**: copies view position; `dt=(float)delta*0.001f`; adds
  delta to every splash timer; up to 50 iterations add a drop while count<700
  (`x/z = rand()/32767*0.8-0.4`, `y=1.5`, constructed through a local
  `CVECTOR drop`); up to 400 iterations add a splash while count<1000 (`dx,dz
  = rand()/32767*8-4`, fields written directly as
  `m_splashes[m_splashCount].pos.x/y/z = ...` without a copy, then `y =
  m_sea->WaveHeight(x,z)`, `timer=0`); integrates `drop.y -= 2*dt` (compiler
  hoists `2*dt` in ST0) and compacts drops whose y<0 by moving the last drop
  in; compacts splashes with timer>400 the same way. Returns 1.
- **Realize(delta, unused)**: calls DrawDrops; sets render states 0x0F=1,
  0x1B=1, 0x13=2, 0x14=2, 0x0E=0; for each splash copies `CVECTOR pos =
  m_splashes[i].pos` into the 12-byte local frame (x kept in `ebp`, y/z in the
  frame slots), reads `m_splashes[i].timer` and draws via `m_service->v11(
  pos.x, pos.y+0.01, pos.z, 0.015f, m_texture15C, 0.0f, 4, 4, frame)` where
  `frame = (timer*15)/400` clamped to 15; restores 0x1B=0, 0x0E=1; returns 1.
- **DrawDrops**: local static `RAIN_DRAW_BUFFER` with guard + `atexit($E2)`;
  copies view position; iterates `dropIndex` over local `dropCount`; copies
  `m_drops[dropIndex]` into a local `CVECTOR drop`; for each of 8 vertices
  builds position by `viewPos + drop + CVECTOR(dx,dy,dz)` (the inline
  `CVECTOR` operator returns a `CVECTOR` temporary assigned to the
  vertex `.pos` sub-object) and fills color/color2/u/v; builds 4 triangle
  records whose vertex indices are `(dropIndex * 8) + offset` (compiler
  strength-reduces the index IV to `eax=2`, incremented by 8 per iteration, and
  hoists the `m_dropTexture` load into `ebp`); copies the 8 vertices and 4
  triangles into the module-local draw buffer with `rep movsd` and submits the
  28-byte mesh descriptor with render states 0x0F/1, 0x1B/1, 0x13/2, 0x14/2,
  DrawMesh, 0x1B/0, 0x0E/1.
- **Destructor**: sets RAIN vtable, if `m_handle != -1` calls `m_sound->v03(handle,0)`,
  sets Entity vtable, deletes when flag bit 0 is set.

## Residues

None. All 18 function rows match at 100%; DrawDrops and RAIN::Init are byte/
instruction exact (`Accuracy 100.00%`, `Progress 100.00%`).

## Gotchas / review notes

- **Target flag `/Ow`** (`tools/recon/targets.json`, Rain row) is required for
  the reference register allocation of DrawDrops: `this` stays in ESI with a
  spill to `_this$`, `m_dropTexture` is hoisted to EBP before the loop, and the
  inline loop-invariant texture stores/slot layout match the reference.
- `RAIN_MESH` carries the two trailing dwords `unk_14`/`unk_18` (28 bytes total)
  even though Rain leaves them uninitialised; the extra 8 bytes are required for
  the reference stack-frame size (`0x290`) and mesh/triangle local offsets.
- DrawDrops's source shape is sensitive to scheduler order: vertices assign
  `color`, compute `viewPos + drop + CVECTOR(...)`, assign `pos`, then
  `color2`, `u`, `v`; triangle fields assign `texture` before the three vertex
  indices; triangle indices use `dropIndex * 8` directly (no local
  `vertexBase`); mesh fields assign `m_triangles` before `m_vertices` and
  `m_triangleCount` before `m_vertexCount`. This reproduces the reference
  319 instructions exactly under `/Ow`.
- `RAIN::Init` copies three uninitialised stack dwords into the 100 initial
  drops with a local `CVECTOR originDrop` (warning C4700); reference behaviour,
  not a dummy variable.
- `RAIN::Init` bug: context 3 lookup is followed by a second null check on
  `m_service` (not `m_sound`); reproduced verbatim.
- `RAIN_VERTEX` is modelled as `CVECTOR pos` + pads/uv/color; pads
  (+0x0C..+0x14) are never written by either side.
- VC6 PDB limitation: function-local statics (including `buffer`) are not
  emitted as DATA symbols; the catalogue marks the PDB-visible guard
  `?$S1@?1??DrawDrops@RAIN@@QAEXXZ@4EA` at `0x1004a1e8`, while the `buffer`
  address operands match as encounter-order placeholders on both sides.
- The source files are `sd1_source/Rain/RAIN.h`, `a_base.cpp`, `b_rain.cpp`;
  `targets.json` carries `"cflags": ["/Ow"]` for Rain. Rich remains
  `COMPILER-MATCH`; `/Oa`/`/Os`/`/Oy-` or `/Op` do not reproduce the reference.

## RAIN_DROP vector type replaced by CVECTOR (2026-12-26)

- Removed the local `RAIN_DROP` three-float POD from `sd1_source/Rain/RAIN.h`.
  `RAIN::m_drops[700]` and the `Init`/`DrawDrops`/`Execute` locals now use the
  shared `CVECTOR` type; the local `CVECTOR + RAIN_DROP` overload in
  `b_rain.cpp` was removed in favour of the shared `CVECTOR` operator.
- Verification: `reccmp --nolib` has no row changes; Rain Accuracy/Progress
  remain **100.00% / 100.00%**, Implemented **100.00% (18 / 18)**,
  `reccmp-datacmp --all --verbose` **1 variable / 0 issues**, `.text` parity
  **0x5382 bytes on both sides**.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `RAIN.h`, `b_rain.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (Rain)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-07).
- Scanner: `python tools\recon\style_rules_scan.py --module Rain --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=2 (r6 2) -> after candidate=2 (r6 2); fixed 0, retained documented exception 2. Final global scan candidate 413; Rain candidate 2.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 2 | 2 | exception 2 | `RAIN.h:36-37` `RAIN_VERTEX::u/v` conventional D3D texture coordinates in fixed 0x28-byte layout (`notes/rain.md:115-120,152-155`) |
| 7-8 | 0 | 0 | - | - |

- Retained exceptions (documented in 8.62): `RAIN.h:36-37` `RAIN_VERTEX::u/v` texture coordinates.
- Original-engine bug references: none new (existing #5 preserved); GOG patches: none.
- Cross-module checks: `RAIN.h` unchanged and included only by Rain sources; only Rain rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x5382` bytes on both sides.
  - reccmp --nolib: 18/18 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.

## Original bug fixes in touched functions (2027-01-02)

- #5: `RAIN::Init` checks `m_sound` after the context-3 lookup and initializes `originDrop` to zero before filling the initial drops; covered by `test/behavior/test_rain_init.cpp`. `Rain` rebuilt clean.

## Original bug fixes (2027-01-02)

- #210: Keep the compaction index on removed drops/splashes so the element moved from the end is tested in the same frame.
- #244: `GAME_VECTOR_COMPONENT_COUNT` (3) and `GAME_ENTITY_VALUE_COUNT` (6) constants added; all `GAME_ENTITY::SetValue` implementations reject out-of-range indices returning 0; `ENGINE_API_OBJECT::SetValue` bounds camera params.
- `Init` rejects missing/null sea, `Execute`/`Realize` guard missing view/service/sea (#209).
