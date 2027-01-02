# FOUNTAIN - sea fountain particle emitter

Status: **CLOSED** (2026-12-26). `reccmp --nolib` is **100.00% / 100.00%**,
Implemented **23/23**, `datacmp` 3 variables / 0 issues, `verexp` empty, both
vtables 100, and the PE audit is clean in the module range. Every module body
is exact.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 23/23 |
| function rows below 100 | none |
| `datacmp --all` | 3 variables, 0 issues (`g_tex1`, `g_tex2`, `g_mesh` all MATCH) |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | ref `0x5142`, accepted/analysis `0x5142` (`.text` parity between accepted and analysis confirmed) |
| `.rdata` | ref `0x8ce`, accepted `0x8ce`, analysis `0x8ee` (debug directory; bytes differ only in relocated pointers/vtable slots) |
| `.data` | ref `0x1778`, `0x1778` (same size; module globals match, differences are linker pointers/vtables) |
| `.reloc` | ref `0x612`, ours `0x60c` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **three** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; Rich identical including counts, `COMPILER-MATCH` |
| analysis parity | `.text` `0x5142` on both accepted and analysis builds |
| structure audit | no unexplained code/data span in the module range `0x10001000..0x10001bb3`; all unexplained spans start at `0x100032bc` or above (CRT range). `blindspots`: `gap-unexplained` 1 (0 non-padding bytes), 0 strong structure-only starts, 1 outside-IDA start (0 strong) |

## Inventory

`ref_inventory` reports 140 bodies, 19 module, 118 library, 3 unknown; the
unknowns are the mesh constructor `0x100011e0`, the static initializer
`0x100016a0` and the atexit destructor thunk `0x100016c0`. It also classes the
empty mesh destructor `0x10001440` as library `nullsub_1`; it is a
module-generated function and is catalogued as `FUNCTION`. The twenty-three real
module bodies are:

| ref address | body | catalogue symbol | row |
|---|---|---|---|
| 0x10001000 | `FOUNTAIN_PARTICLE::Setup` (233 B) - coordinator colours, position, type, lifetime | `?Setup@FOUNTAIN_PARTICLE@@QAEXMMHPAVCOORDINATOR@@@Z` | 100 |
| 0x100010f0 | `FOUNTAIN_PARTICLE::Update` (206 B) - age, sea-distance fade, packed colour | `?Update@FOUNTAIN_PARTICLE@@QAEXMMM@Z` | 100 |
| 0x100011c0 | `FOUNTAIN_PARTICLE::AgeClamped` (25 B) - clamp to 0.999 | `?AgeClamped@FOUNTAIN_PARTICLE@@QAEMXZ` | 100 |
| 0x100011e0 | `FOUNTAIN_MESH::FOUNTAIN_MESH` (608 B) - rotate quads, fan indices, 25-vertex template | `??0FOUNTAIN_MESH@@QAE@XZ` | 100 |
| 0x10001440 | `FOUNTAIN_MESH::~FOUNTAIN_MESH` (1 B, empty `ret`) | `??1FOUNTAIN_MESH@@QAE@XZ` | 100 |
| 0x10001450 | `FOUNTAIN_MESH::LoadTextures` (117 B) - resolve 3+3 texture groups via `v06` | `?LoadTextures@FOUNTAIN_MESH@@QAEXPAVSERVICE@@@Z` | 100 |
| 0x100014d0 | `FOUNTAIN_MESH::RandType` (16 B) - `rand() % 3` | `?RandType@FOUNTAIN_MESH@@QAEHXZ` | 100 |
| 0x100014e0 | `FOUNTAIN_MESH::Render` (420 B) - atlas frame, water height, vertex transform, texture slots | `?Render@FOUNTAIN_MESH@@QAEXPAUFOUNTAIN_PARTICLE@@PAVSEA@@@Z` | 100 |
| 0x10001690 | `FOUNTAIN_MESH::Submit` (15 B) - `renderer->v13(this)` | `?Submit@FOUNTAIN_MESH@@QAEXPAVSERVICE@@@Z` | 100 |
| 0x100016a0 | computed `$CRT_CPP_Initializer(1)` (22 B) - call ctor, register atexit thunk | `$E4` (name-matched, no SYMBOL) | 100 |
| 0x100016c0 | computed `$CRT_CPP_Initializer(2)` (10 B) - `mov ecx,g_mesh; jmp dtor` | `$E2` (name-matched, no SYMBOL) | 100 |
| 0x100016d0 | `CreateEntity` (102 B) - `new FOUNTAIN`, allocate 64*0x2C particle pool | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001740 | folded 3-arg `ProcessMessage`, returns 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x10001750 | folded `ret 4`, returns 0 group | `?f2@Entity@@UAEKK@Z` (`Entity::ProcessMessage(unsigned long)`) | 100 |
| 0x10001760 | folded `ret 8`, returns 0 pair | `?CreateState@Entity@@UAEKKK@Z` (`Entity::Realize`) | 100 |
| 0x10001770 | `FOUNTAIN` scalar deleting destructor (57 B) - delete particle array | `??_EFOUNTAIN@@UAEPAXI@Z` (report ``FOUNTAIN::`scalar deleting destructor'``; `??_G` also at same address) | 100 |
| 0x100017b0 | Entity base `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x100017c0 | Entity scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` (report ``Entity::`scalar deleting destructor'``) | 100 |
| 0x100017e0 | `FOUNTAIN::Init` (272 B) - contexts 2/3, sea & coordinator, identity matrix, textures | `?Init@FOUNTAIN@@UAEHPAX@Z` (`FOUNTAIN::Init`) | 100 |
| 0x100018f0 | `FOUNTAIN::ProcessMessage` (91 B) - type 0x0E sends `"fountain"` event and spawns | `?ProcessMessage@FOUNTAIN@@UAEJPAE@Z` (`FOUNTAIN::ProcessMessage`) | 100 |
| 0x10001950 | `FOUNTAIN::Spawn` (201 B) - find/reuse or grow pool by 16, setup particle | `?Spawn@FOUNTAIN@@QAEXMM@Z` (`FOUNTAIN::Spawn`) | 100 |
| 0x10001a20 | `FOUNTAIN::Execute` (5 B) - returns 0 | `?Execute@FOUNTAIN@@UAEJK@Z` (`FOUNTAIN::Execute`) | 100 |
| 0x10001a30 | `FOUNTAIN::Realize` (387 B) - render states, view, update/render/submit active particles | `?Realize@FOUNTAIN@@UAEJKJ@Z` (`FOUNTAIN::Realize`) | 100 |

The folded `ret 4` body at `0x10001750` is `?f2@Entity@@UAEKK@Z` (report row
`Entity::ProcessMessage(unsigned long)`). The folded 3-arg body at
`0x10001740` is `?ProcessMessage@Entity@@UAEJKKK@Z` (report
`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`). The
folded `ret 8` body at `0x10001760` is `?CreateState@Entity@@UAEKKK@Z` (report
row `Entity::Realize`). The static initializer/thunk are compiler-generated
local `$E4`/`$E2` symbols; the catalogue omits `SYMBOL` so reccmp matches them
by PDB friendly name.

Vtables (both 9 slots, 100%):

- **FOUNTAIN** at `0x100070f8`: `FOUNTAIN` destructor, `FOUNTAIN::Init`,
  folded `Entity::ProcessMessage(unsigned long)` (`?f2@Entity`, 0x10001750),
  `FOUNTAIN::Execute`, `FOUNTAIN::Realize`, folded 3-arg
  `Entity::ProcessMessage` (0x10001740), `FOUNTAIN::ProcessMessage`, folded
  `Entity::ProcessMessage(unsigned long)` (0x10001750), folded `Entity::Realize`
  (`?CreateState@Entity`, 0x10001760).
- **Entity** at `0x1000711c`: `Entity` destructor, `Entity::Init`, folded
  `Entity::ProcessMessage(unsigned long)` (0x10001750) x2, folded
  `Entity::Realize` (0x10001760), folded 3-arg `Entity::ProcessMessage`
  (0x10001740), folded `Entity::ProcessMessage(unsigned long)` (0x10001750) x2,
  folded `Entity::Realize` (0x10001760).

## Object layouts

`FOUNTAIN` (0xE0 bytes):

```
+0x000  vptr
+0x004  m_04, +0x008 m_08, +0x00C m_0C (Init sets 1)
+0x010  pad to +0x084
+0x084  VAPI *m_api
+0x088  SOUND_API *m_soundService   (v59(v50(3)), context 3)
+0x08C  SERVICE *m_renderer   (v59(v50(2)), context 2)
+0x090  COORDINATOR *m_coordinator (v40(v42("coordinator",0)))
+0x094  SEA *m_sea         (v40(v42("sea",0)))
+0x098  FOUNTAIN_PARTICLE *m_particles (new pool, 64 * 44 bytes)
+0x09C  int m_count (ctor 64)
+0x0A0  float m_matrix[FOUNTAIN_MATRIX_ELEMENT_COUNT] (identity 4x4)
```

`FOUNTAIN_PARTICLE` (44 bytes): `+00 active` (byte, padded), `+04 x`, `+08 z`,
`+0C packed colour`, `+10 type (0..2)`, `+14 age (0..1)`, `+18 field18`
(coordinator `GetFloat(3)`), `+1C field1C` (`GetInt(0)/255`), `+20 r,+24 g,+28 b`
(coordinator `GetVec3(2)` scaled by `GetFloat(2)` then `*255`).

`FOUNTAIN_MESH` (0x8EC bytes):

```
+0x000  dword 0
+0x004  pointer to work vertices (+0x504)
+0x008  pointer to triangles (+0x01C)
+0x00C  int 25 vertex count
+0x010  int 16 triangle count
+0x014  dword 0
+0x018  dword 0
+0x01C  FOUNTAIN_TRI m_tri[16]        (16 B each: i0,i1,i2,texture)
+0x11C  FOUNTAIN_VERTEX m_template[25] (40 B each)
+0x504  FOUNTAIN_VERTEX m_work[25]     (per-particle copy submitted to renderer)
```

`FOUNTAIN_VERTEX` (40 bytes): `+00 x, +04 y, +08 z`, `+0C/+10/+14 pad`,
`+18 u, +1C v`, `+20 color` (particle colour), `+24 color2` (init 0xFF000000).
The triangle array tags triangles 0..7 with `g_tex1[type].handles[sheet]`
(the 8 splash triangles over vertices 0..15) and triangles 8..15 with
`g_tex2[type].handles[sheet]` (the 8 fan triangles over vertices 16..24 plus
centre 24).

Texture records (`FOUNTAIN_TEXGROUP`, 40 bytes): `+00 char count`, `+04 int
frames` (16), `+08 char *names[4]`, `+18 long handles[4]` (service texture
handles; `FOUNTAIN_TRI::texture` is also `long`). `g_tex1[3]` at
`0x10008030` holds `"vsplesk.tf"`, `"vsplesk_1.tf"`, `"vsplesk_2.tf"`;
`g_tex2[3]` at `0x100080a8` holds three separate `"fountan.tf"` literals.
`g_mesh` lives at `0x10008910`.

## Interface slots

- **VAPI**: `0xC8 v50(kind)` (2 renderer, 3 event service), `0xEC v59(context)`,
  `0x124 v73(index)` and `0x12C v75(index)` (canonical `ENGINE_CAMERA_RECORD`:
  `m_vecA` camera position at `+0x18`, `m_vecB` look at `+0x24`), `0xA8
  v42(name,0)` and `0xA0 v40(id)` (resolve
  `"sea"` and `"coordinator"`).
- **SERVICE**: `0x04 v01("fountain", &vec, 0)` (event), `0x18 v06(name)`
  (texture handle), `0x34 v13(&g_mesh)` (submit mesh), `0x6C v27(state,value)`
  render states, `0x8C v35(matrix)`.
- **COORDINATOR** (`coordinator` vtable): `+0x2C GetFloat(index)`,
  `+0x34 GetInt(index)`, `+0x3C GetVec3(index, out)`.
- **SEA** (`sea` vtable): `+0x2C WaveHeight(x,y)`.

## Behaviour

- **Constructor / CreateEntity**: `new FOUNTAIN` inlines the constructor into
  `CreateEntity`: sets the FOUNTAIN vtable, `m_particles = 0`, `m_count = 64`,
  allocates 0xB00 bytes (`64 * 44`), zeroes it. The rest of the entity fields
  are set in `Init`.
- **Init**: stores `m_api`, resolves contexts 2 and 3 (returns 0 if either is
  null), resolves `"sea"` (required) and `"coordinator"` (not null-checked),
  sets `m_0C = 1`, zeroes the 16-float matrix, sets diagonal entries
  `[15],[10],[5],[0]` to 1.0, calls `g_mesh.LoadTextures(m_renderer)`, returns
  1.
- **Destructor**: if `m_particles`, `operator delete(m_particles)`, sets the
  Entity vtable, scalar-delete epilogue.
- **ProcessMessage**: no null check; on `head.type == 0x0E` builds the local
  vector `{reserved, 0, argument}`, sends `m_soundService->v01("fountain", &vec,
  0)`, calls `Spawn(vec.x, vec.z)`, returns 0.
- **Spawn**: scans the pool for the first inactive record; if none (or
  `m_count <= 0`), grows `m_count += 16`, `realloc`s, zeroes 16 new records,
  then calls `Setup(x, z, g_mesh.RandType(), m_coordinator)` on the chosen record.
- **Particle Setup**: with coordinator: `field18 = GetFloat(3)`,
  `field1C = (float)GetInt(0) * 0.0039215689f`, `GetVec3(2,&r)` then each
  colour component is multiplied by `GetFloat(2)` and separately by `255.0f`;
  without coordinator: colour = (255,255,255), `field18 = field1C = 0`.
  Stores type, x, z, age=0, active=1.
- **Particle Update**: if active, `t = delta + age` stored as age; distance
  from camera `(x-camX, z-camZ)` times `0.2f * (field18 + 0.01f)`, clamped to
  `field1C`; `fade = clamp(0.3f - v, 0, 1)`; packed colour
  `((int)(fade*r)<<16)|((int)(fade*g)<<8)|(int)(fade*b)`; when `t >= 1`
  age=1, active=0.
- **Particle AgeClamped**: returns min(age, 0.999f).
- **Mesh ctor**: `srand(GetTickCount() ^ (unsigned)this)`; four iterations at
  angle 0, pi/4, pi/2, 3pi/4 build 16 vertices (4 per rotation, x/z =
  cos/sin(angle)*0.5*0.075, y 0 or 0.105, UVs 0/0.25/0.005), 8 vertices at
  16..23 (scaled 1.2, y 0.005, 4x4-atlas UVs using *1.05) and the 8 vertices
  16..23 mirrored as 20..23, plus centre vertex 24 (0,0.01,0; UV 0.125);
  triangle table gets 8 splash triangles and 8 fan triangles, every vertex
  `color2=0xFF000000`; header counts 25/16 and pointers to the work/triangle
  arrays.
- **LoadTextures**: for each of 3 groups, resolves `count` names through
  `renderer->v06` into `handles` for `g_tex1` then `g_tex2`.
- **Render**: `t = AgeClamped()*frames`; `sheet=(int)(t*0.0625)`;
  `frame=(int)(t - 16*sheet)`; `uoff=(frame%4)*0.25f`,
  `voff=(frame/4)*0.25f`; `h = sea->WaveHeight(p->x,p->z)`; copies template to
  work; vertices 0..15 add `p->x`, `h`, `p->z`, uoff/voff, colour; vertices
  16..24 add `p->x`, set `y = sea->WaveHeight(p->x,p->z) + 0.008f`, add
  `p->z`, uoff/voff, colour; fills 8 triangle texture slots from `g_tex1` and
  8 from `g_tex2` using `type`/`sheet`.
- **Execute**: returns 0.
- **Realize**: renders states `16/1, 2D/4, 07/1, 0E/0, 0F/0, 1B/1, 13/2, 14/2`,
  passes the identity matrix via `v35`, resolves the view via
  `v75(v73(viewIndex))`, computes `dt = (float)(unsigned)delta * 0.001f`, loops
  particles updating active ones, rendering and submitting each, then restores
  states `1B/0, 0E/1, 2D/1, 16/3` and returns 0.

## Closure notes

1. **`FOUNTAIN_MESH::FOUNTAIN_MESH` 100.00.** REA IDA `0x100011E0` (608 bytes)
   matches the reconstructed body: `srand(GetTickCount() ^ this)`, the
   four-step outer loop at angle 0, pi/4, pi/2, 3pi/4 building the 16 splash
   vertices, the 16..23 and 20..23 fan vertices, the triangle-pair stores,
   centre vertex 24, the 8-triangle fan loop, the 25-vertex
   `color2=0xFF000000` loop and the header pointer/count stores. The
   fan-triangle loop uses the local alias `FOUNTAIN_TRI *tri = m_tri;` and
   writes `tri[8 + fanTriangleIndex]`; VC6 emits the same instruction stream
   as direct `m_tri` indexing while changing local temp/live-range allocation
   so the tail address LEAs reuse `ecx`
   (`lea ecx,[eax+0x1c]; pop edi; mov [eax+8],ecx; ...;
   lea ecx,[eax+0x504]; pop esi; pop ebp; mov [eax+4],ecx`) exactly as the
   reference, with the same 608-byte size and 8-byte frame.
2. **`FOUNTAIN_MESH::Render` 100.00 (was 96.24).** Same instructions, offsets and calls;
   the first loop's colour store is scheduled before the pointer increment
   (`eax+0x20` vs `eax-0x0C` after the reference's increment), and the second
   loop stores y/z before its `add esi,0x28` where the reference increments
   first and stores at negative displacements. `WaveHeight` is still called
   once per vertex (9 calls) and all vertex/texture updates are identical.

Diagnostics outside acceptance: `.text` matches the reference size `0x5142`
(accepted and analysis), `.rdata` and `.data` have the reference sizes
(`0x8ce`/`0x1778` accepted; analysis `.rdata` `0x8ee` includes the debug
directory), `.reloc` is `0x60c` vs `0x612`, and the Rich set is
`COMPILER-MATCH` (3 module objects, 8447).

`FOUNTAIN_PARTICLE::Setup` is closed at 100.00: reading `GetInt(0)` into a
signed `int` local produces the reference `fild dword` instead of the
unsigned 64-bit conversion (and removes the extra `ebp` zero register), while
`colour *= scale; colour *= 255.0f;` through `CVECTOR::operator*=` reproduces
the two in-place multiply rounds and the reference register roles.

`FOUNTAIN::ProcessMessage` is closed at 100.00: advancing the saved message
pointer to the payload view (`pData = (LPBYTE)&message->payload;`) before the
type check makes VC6 materialise `eax = message + 0x10` and keep the original
message base in `ecx`, reproducing the reference `mov ecx,eax; add eax,0x10;
cmp [ecx+4],0xE` prologue; the typed `MESSAGE_PAYLOAD_WORD` reads then match
`[eax]`/`[eax+4]` and the full 91-byte body.

## Missed-method audit

`blindspots --module FOUNTAIN`: 140 reference procedures, 38 annotated at
start (0 interior-only), `gap-unexplained: 1 (0 with non-padding bytes)`,
0 strong structure-only starts, 1 outside-IDA start (0 strong), Ghidra 114 /
129 same-start. All 102 blind procedures are CRT library bodies (`0x10001bc0`
and above); the only unexplained span in the module range is padding.

`structure_audit --module FOUNTAIN`: every unexplained span starts at
`0x100032bc` or above (CRT range); there are no `code`/`unclassified` spans
and no strong structure-only starts in `0x10001000..0x10001bb3`. All 23
module bodies and both vtables carry markers on their real starts.

- All color/position vectors use the original common `CVECTOR`
  (`COMMON_H/cvector.h`); `FOUNTAIN_PARTICLE::colour` is a direct `CVECTOR`
  member (r/g/b accessed as x/y/z) instead of a union alias.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `FOUNTAIN.h`, `c_fountain.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `FOUNTAIN.h`, `b_mesh.cpp`.
- `FOUNTAIN_CAPACITY` adds `FOUNTAIN_SPLASH_TRIANGLE_COUNT = 8` (the splash/fan split in `b_mesh.cpp`); `m_tri` end bound uses `sizeof(m_tri)/sizeof(m_tri[0])`, `m_template` loop uses `sizeof`, and `g_tex1` group loop uses `sizeof`.

## Style-rule audit (FOUNTAIN)

- Tree state: HEAD `901cec5f`, plus the B20 notes/style fix batch (FOUNTAIN rule-8 constants).
- Scanner: `python tools\recon\style_rules_scan.py --module FOUNTAIN --include-exempt`
- Summary: candidate=2 (r6 2), likely_exempt=13, approved_exception=0; fixed the undocumented `m_matrix[16]` layout-array item, retained documented exception 2.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 2 | 2 | exception 2 | `FOUNTAIN.h:67-68` `FOUNTAIN_VERTEX::u/v` conventional D3D texture coordinates in fixed vertex layout |
| 7 byte-walking | 1 | 1 | fixed 1 | `FOUNTAIN.h:19` `FOUNTAIN_TEMPLATE_SEGMENT_VERTEX_COUNT 4`; `b_mesh.cpp:24` uses it for the constructor template ring step |
| 8 | 0 | 0 | fixed layout constants | `FOUNTAIN_MATRIX_ELEMENT_COUNT` 16 for `m_matrix`; `FOUNTAIN_SPLASH_VERTEX_COUNT` 16, `FOUNTAIN_FAN_VERTEX_COUNT` 8, `FOUNTAIN_FAN_TRIANGLE_COUNT` 8, `FOUNTAIN_FAN_VERTEX_WITH_CENTER_COUNT` 9, `FOUNTAIN_CENTER_VERTEX_INDEX` 24, `FOUNTAIN_ATLAS_FRAME_COUNT` 16, `FOUNTAIN_ATLAS_FRAME_STEP` 0.0625f and `FOUNTAIN_ATLAS_GRID_SIZE` 4 used by `b_mesh.cpp` |

- Retained exceptions (documented in 8.56):
  - `FOUNTAIN.h:67-68` `FOUNTAIN_VERTEX::u/v` texture coordinates.
- Original-engine bug references: #1, #120 and #324/#325 preserved; GOG patches: none.
- Cross-module checks: `FOUNTAIN.h` changed, included only by FOUNTAIN sources; only FOUNTAIN rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x5142` bytes on both sides.
  - reccmp --nolib: 23/23 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.

## Original bug fixes (2027-01-02)

- #120: every listed ProcessMessage guards NULL pData before dereferencing it; Shadow also guards missing api, Tornado guards missing coordinator/smoke, FOUNTAIN guards missing sound service.
- #324: Spawn reallocs into a temporary pointer, returns on failure without changing m_count/pointer, and increments m_count only after success.
- #325: Realize checks api/renderer and the GetCamera result before changing render state or dereferencing the view.
- `Realize` restores stage 0 `TEXTURE_STAGE_ALPHAARG1` to texture after splash draws (#1).
