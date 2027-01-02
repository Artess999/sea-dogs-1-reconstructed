# l_flare - lens-flare entity

Status: **IN PROGRESS** (2026-12-27). 17/17 module bodies implemented and
matched, `datacmp` 1 variable / 0 issues (`g_records`), `verexp` empty, all three
vtables 100%, Rich `COMPILER-MATCH`, PE audit clean in the module range. With
target flag `/Ow` sixteen rows are exact; the only open row is the compiler
tie-break `L_FLARE::Realize` 66.16. `L_FLARE::DrawQuad` closed at 100.00% after
restoring the original frame shape (`long viewSize[2]`, `corners[6]`,
`triangle[4]`, corner field-assignment order, and parenthesized clip-division
numerators). `Realize` was raised from 43.66 by reconstructing the original
vector-operator source shape (`CVECTOR` inline operators, struct
`m_sun`/`m_center`, the `-screenCenter.z` offset, and the record-field pointer
loop), from 61.29 by matching the explicit product association in the view
projection, and from 62.47 to 66.16 by correcting the `TraceModel` normal-output
buffer to three floats (the engine writes `normalOut[0..2]`) and by statement
ordering that changes VC6 stack-slot allocation and packing toward the
reference frame. A flag sweep (see Flag sweep) found no flag set that raises
the effective score above the earlier 94.88 baseline; the current source
measures 98.01 with `/Ow`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.01%**, Progress **98.01%**, Implemented 17/17 (raw sum 16.66164, effective sum 16.66164, 1 below-100 row: `Realize` 66.16%) |
| `datacmp --all` | 1 variable, 0 issues (`g_records` MATCH) |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | ref `0x4cb2`, accepted/analysis `0x4c82` (0x30 short; `.text` parity between accepted and analysis confirmed) |
| `.rdata` | ref `0x8e0`, accepted `0x8e0` (same size; constant pool order differs) |
| `.data` | ref `0xf00`, ours `0xf00` (the template `g_records[17]` sits at `0x10007030`, matching the reference address and bytes) |
| `.reloc` | ref `0x58a`, ours `0x586` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **two** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flag `/Ow`; Rich identical including counts, `COMPILER-MATCH` |
| analysis parity | `.text` `0x4c82` on both accepted and analysis builds |
| structure audit | no span in the module range `0x10001000..0x10001c4f`; every unexplained span starts at `0x10003c07` or above (CRT range). `blindspots`: `gap-unexplained` 0 (0 non-padding bytes), 0 strong structure-only starts, 1 outside-IDA start (0 strong) |

## Inventory

`ref_inventory`: 126 bodies, **17 module**, 109 library, 0 unknown; export
`0x10001150` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). The module's own code is the
prefix `0x10001000..0x10001c4e`; `0x10001c50` is `??3` (operator delete).

| ref address | body | catalogue symbol | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY::GAME_ENTITY` (69 B) - zero quads/values, `m_18=1`, `m_10=-1` | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | shared scalar deleting destructor (writes Entity table, `??3`) | `??_GL_FLARE@@UAEPAXI@Z` | 100 |
| 0x10001070 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001080 | folded `ret 8` zero body | `?CreateState@Entity@@UAEKKK@Z` (`Entity::Realize`) | 100 |
| 0x10001090 | folded `ret 4` zero body | `?ProcessMessage@Entity@@UAEJPAE@Z` (`Entity::ProcessMessage(unsigned char *)`) | 100 |
| 0x100010a0 | Entity 3-arg `ProcessMessage` (`ret 0Ch`, returns 0) | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x100010b0 | base `Init`: `m_0C = 0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | six stores to `+0x140` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | `m_value[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001130 | `ret 4`, returns 0 (base ProcessMessage/Execute share one body) | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | `CreateEntity`: `new 0x39C`, base ctor, derived vptr, `m_sunValid=0` | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001190 | `L_FLARE::Init` (265 B) - contexts, view, four textures, copy layout table | `?Init@L_FLARE@@UAEHPAX@Z` | 100 |
| 0x100012a0 | `L_FLARE::Realize` (1506 B) - project the sun, trace, fade, draw 17 flares | `?Realize@L_FLARE@@UAEJKJ@Z` | 66.16 |
| 0x10001890 | `L_FLARE::DrawQuad` (790 B) - clipped quad, two `v12` triangles | `?DrawQuad@L_FLARE@@QAEXJJJKK@Z` | 100 |
| 0x10001bb0 | `L_FLARE::ProcessMessage` (107 B) - type 0x0E stores the sun position | `?ProcessMessage@L_FLARE@@UAEKPAE@Z` | 100 |
| 0x10001c20 | `L_FLARE::Execute` (46 B) - `m_step = (float)delta * 0.001f` | `?Execute@L_FLARE@@UAEKK@Z` | 100 |

Three tables, contiguous at `0x100060a0`, `0x100060cc` and `0x100060f0`:

- `0x100060a0` **GAME_ENTITY**, 11 slots (Entity's 9 plus `SetValue`/`SetAllValues`).
- `0x100060cc` **Entity**, 9 slots.
- `0x100060f0` **L_FLARE**, 11 slots: derived `Init`, `Execute`, `Realize`,
  `ProcessMessage`, the inherited Entity/base stubs and the two setters.

Neither class declares a destructor, so the shared scalar deleting destructor
serves all three tables and the PDB keeps `??_GL_FLARE@@UAEPAXI@Z` at slot 0.
The module links two translation units, `BASE.cpp` first (base class and
export) and `L_FLARE.cpp` second (derived class, `DrawQuad` and the layout
table).

## Object layout (0x39C)

`GAME_ENTITY` (0x158 bytes) is the standard 11-slot base shared with
SHADER/SPYGLASS:

```
+0x004  m_04, m_08, m_0C (Init 0x11), m_10 (-1), m_14, m_18 (1), m_1C, m_20
+0x024  pad to +0x084
+0x084  m_quad[16] (0x40), zeroed by the ctor
+0x104  m_104[3] (0x0C), zeroed
+0x110  pad to +0x140
+0x140  m_value[6] (0x18), SetValue/SetAllValues array
```

`L_FLARE` fields after the base:

```
+0x158  long m_tex[4]       texture handles lensflare0..3.tf
+0x168  CVECTOR m_sun   (x, y, z)
+0x174  dword m_sunValid     ctor 0, message 0x0E sets 1
+0x178  float m_base         Init 0.5
+0x17C  float m_fade         0..1, +/- m_step*3
+0x180  float m_step         Execute: delta * 0.001f
+0x184  CVECTOR m_center (last visible sun projection x,y,z)
+0x190  float m_alpha        m_base * m_fade
+0x194  CVECTOR m_screenCenter (width/2, height/2, 0)
+0x1A0  CVECTOR m_sunOffset    projected sun - screen centre
+0x1AC  float m_1AC         unreferenced padding slot
+0x1B0  dword m_visible
+0x1B4  ENGINE_CAMERA_RECORD *m_view  v75(0)
+0x1B8  LFLARE_RECORD m_records[17]  0x1DC bytes copied from g_records
+0x394  VAPI *m_api
+0x398  SERVICE *m_renderer  v59(v50(2))
```

`LFLARE_RECORD` (28 bytes): `+0x00 long texture` (0..3), `+0x04 float pos`
(offset along the centre -> sun line), `+0x08 float size` (fraction of screen
width), `+0x0C/+0x10/+0x14 float r/g/b`, `+0x18 float pad` (0). The 17 table
entries (`g_records`, at `0x10007030`) are copied into the object by `Init`.

## Interface slots

| offset | slot | use |
|---|---|---|
| API 0xC8 | v50 | context kind 2 |
| API 0xEC | v59 | context object -> renderer `SERVICE *` |
| API 0x12C | v75 | `v75(0)` -> view descriptor (`ENGINE_CAMERA_RECORD`) |
| SERVICE 0x18 | v06 | load texture by name; `-1` fails Init |
| SERVICE 0x30 | v12 | draw one triangle of three `TEXTURED_SPRITE_FACE` vertices |
| SERVICE 0x6C | v27 | render state pair, used around every quad |
| SERVICE 0x80 | v32 | trace `(start, end, &probe x3, out[6], 3, 0)`; `<= 1.0` occludes |

`ENGINE_CAMERA_RECORD`: camera position `GAME_VECTOR m_vecA` at `+0x18`,
camera angles `GAME_VECTOR m_vecB` at `+0x24` (x/y/z), screen rect `m_rect` at
`+0x30/+0x34/+0x38/+0x3C` (left/top/right/bottom), projection factor `m_tan`
at `+0x44`. `TEXTURED_SPRITE_FACE` is the 32-byte face record (`x, y, u, v, color, back,
tw, th`); `back` is `0xFF000000` and the texture coordinates are `tw/th`
(`v12` uses two triangles `(0,2,3)` and `(0,1,2)`).

## Behaviour

- **Base / CreateEntity.** Base ctor zeroes `m_quad`, `m_104`, `m_value`, sets
  `m_18 = 1`, `m_10 = -1`. Base `Init` sets `m_0C = 0x10`; base `SetValue` /
  `SetAllValues` fill `m_value`; base `ProcessMessage`/`Execute` return 0 (one
  folded body), base `Realize` returns 1. `CreateEntity` allocates 0x39C, runs the base
  ctor, sets the L_FLARE vtable and writes `m_sunValid = 0`.
- **Init.** Stores `api` at `+0x394`, returns 0 if null; `m_0C = 0x11`;
  `m_renderer = v59(v50(2))` at `+0x398`, returns 0 if null;
  `m_view = v75(0)` at `+0x1B4`, returns 0 if null. For i = 0..3 formats
  `"lensflare%d.tf"` into a 256-byte buffer, loads it with `v06`, stores
  `m_tex[i]`, and returns 0 on a negative handle. Then sets `m_base = 0.5f`,
  copies the 0x1DC-byte layout table from `g_records`, and clears `m_step`,
  `m_alpha`, `m_fade`; returns 1.
- **ProcessMessage.** Null returns `-1`; copies `message->head` and only acts
  on type `0x0E`. The three payload dwords start at `message->argument`
  (`+0x14`): `m_sun.x/y/z = *(float *)&argument[0..2]`, `m_sunValid = 1`;
  returns 1.
- **Execute.** `m_step = (float)delta * 0.001f`; returns 1.
- **Realize.** Reads the view rect width/height and copies camera `pos` and `angle`
  (`yaw=angle.y, pitch=angle.x, roll=angle.z`) from the canonical `GAME_VECTOR`
  fields into `CVECTOR` locals with `memcpy` (preserving the reference's
  12-byte stack copy; constructor/member copies regress the row). Computes
  `cos/sin` of the three angles. With `widthf = (float)width`,
  `scale = view->project * widthf * 0.5f`, and `dx/dy/dz = sun - pos`:
  `z = cx*cy*dz + cx*sy*dx - sx*dy`, `invZ = 1/z`;
  `x = (sz*sx*cy - cz*sy)*dz + (sz*sx*sy + cz*cy)*dx + sz*cx*dy`;
  `projX = x*invZ*scale + (float)(width/2)`;
  `y = (sx*cz*cy + sz*sy)*dz + (sx*cz*sy - sz*cy)*dx + cz*cx*dy`;
  `projY = (float)(height/2) - y*invZ*scale`. The endpoint of the trace ray is
  `pos + (dx,dy,dz) * 1000.0f / sqrt(dx*dx+dy*dy+dz*dz)`. The normal-output
  buffer is `float traceResult[3]`; `EngineGeometry::TraceModel` writes
  `normalOut[0..2]` only (three floats). The sun is visible
  only if `m_sunY >= 0`, `z >= 0`, `0 <= projX <= widthf`,
  `0 <= projY <= height`, and `renderer->v32(pos, end, &probe, &probe,
  &probe, normalOut, 3, 0) > 1.0f`. Visible raises `m_fade` by `m_step*3` (clamped
  to 1), stores the projected coordinates in `m_center*` and `m_visible = 1`;
  otherwise lowers it (clamped to 0), `m_visible = 0`, and keeps the previous
  projected centre. `m_alpha = m_base * m_fade`; if zero, return 1. Builds
  `m_screenCenter = (width/2, height/2, 0)` and
  `m_sunOffset = centre - m_screenCenter`, then loops the 17 records: position
  `screenCenter.xy + rec.pos * sunOffset.xy`, size `widthf * rec.size`,
  colour `((long)(rec.r*alpha)<<16) | ((long)(rec.g*alpha)<<8) |
  (long)(rec.b*alpha)`; sets states `0x1B/1, 0x13/2, 0x14/2, 0x0E/0`, calls
  `DrawQuad(long x, long y, long size, color, m_tex[rec.texture])`, then
  states `0x1B/0, 0x0E/1`. Returns 1.
- **DrawQuad.** Computes `w/h` from the view rect (stored in `long
  viewSize[2]` before converting) and a square of side `size` centred at
  `(x,y)` (`half = size*0.5f`). Four face vertices in `corners[6]` have `u = v
  = 0.5`, `color`, `back = 0xFF000000`, and `tw/th` corners `(0,0) (1,0) (1,1)
  (0,1)`. The capacities `corners[6]` and `triangle[4]` reproduce the reference
  frame slots (only elements 0..3 and 0..2 are accessed); the field-assignment
  order `x, back, u, v, color, y, tw, th` reproduces its store schedule and
  register assignment. Clips vertically to `[0,h]` (interpolating `th`) and
  horizontally to `[0,w]` (interpolating `tw`), then submits triangles `(0,2,3)`
  and `(0,1,2)` via `renderer->DrawProjectedTriangles(tri, texture)`.

## Flag sweep

Tested by rebuilding `l_flare` and re-measuring `reccmp --nolib` (`/O2` is the
build script default; each variant overrides only this target's `cflags`):

| flags | measured result | notes |
|---|---:|---|
| default `[]` | 94.88 effective (pre-source-reshape) | raw sum 16.0867; `Init`/`ProcessMessage` raw 98.81/96.97 aligned |
| **`/Ow`** | **95.91 effective after source reshape** | **chosen**: raw sum 16.1289 pre-reshape, those two rows become exact raw 100; current raw sum 16.3052 |
| `/Ow /Ob1`, `/Ow /Ob1 /Gs /Gy`, `/Ow /Ob2`, `/Ox`, `/Ob1`, `/G5`, `/G4`, `/G3`, `/GB`, `/GD`, `/GA`, `/Gs-`, `/QI0f`, `/GF`, `/Zp1/2/4/8` | 94.88 (raw 94.63 without `/Ow`) | same `f4`/`DrawQuad` codegen |
| `/Oa` | 93.34 | lower; `/Ow /Oa` returns to the 94.88 effective set |
| `/Gr`, `/Gz` | 94.29 | lower |
| `/Ob0` | 86.80 | `f4`/`DrawQuad` worse |
| `/Os` | 47.31 | much worse |
| `/O1` | 40.54 | much worse |
| `/Op` | 84.43 | forces float consistency; `f4` 26.7, `DrawQuad` 28.6 |
| `/G6` | 88.67 | `f4` 41.1, `DrawQuad` 55.0 |
| `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy` (+`/Ow`) | 86.68 | worse |
| `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy` | 94.88 | same rows as default |
| `/Ge` | raw 92.24 | lower |
| `/QIfdiv` | raw 94.28 | `DrawQuad` 0.6392 |
| `/Gh` | build fails (unresolved hook) | not applicable |

No flag combination raised the effective score beyond 94.88 on the earlier
source: the `f4`/`DrawQuad` gaps are source-expression stack-layout / FPU
scheduling differences, not optimization switches. `/Ow` is kept because it
makes the two previously aligned rows exact (raw below-100 rows 4 -> 2).
After the vector-operator source reshape, the DrawQuad frame/source-order fix,
the projection product-association fix, the three-float normal-output buffer,
and statement ordering for stack-slot packing the current `/Ow` build measures
98.01 effective; the flag sweep was not repeated.

## Residues

1. **`Realize` 66.16.** Same 14 calls (one `v32`, six `__ftol`, one
   `DrawQuad`, six `v27`), same 3 `fcos`/3 `fsin`, `fsqrt`, four `fild`
   conversions, 44 `fmul`, 10 `faddp`, 2 `fchs`, 2 `fsubp`, and the same
   branch/compare/field updates. The source uses the original `CVECTOR`
   vector form, `m_sunOffset.z = -m_screenCenter.z`, `float
   traceResult[3]` for `normalOut`, and the named `LFLARE_RECORD *record`
   fields (`pos`, `size`, `red`/`green`/`blue`, `texture`). Remaining
   difference: frame `0x84` vs `0x8C` (33 vs 35 slots)
   and instruction count 392 vs 403 non-NOP (93 mov / 55 fld / 32 fstp /
   4 fst vs 99 / 57 / 34 / 4; `fsub` 8 vs 5, `fsubr` 2 vs 5). Explicit
   grouping of the `viewDepth` terms and of the `sinRoll`/`cosRoll`
   third-term products fixes the reference's operand evaluation order. The
   projection block still has different halfW/halfH scheduling, `fsub`
   instead of `fsubr` for the sun-pos operand order, a direct `m_sunOffset`
   field write instead of the reference `CVECTOR` temporary, and
   stack-slot packing/register differences; all are
   scheduler/register/layout tie-breaks with no missing statement.
2. **`DrawQuad` closed.** All 183 instructions and the `0x14C` frame now match:
   `long viewSize[2]` reserves the 8-byte prologue slot (`viewSize[0]` at
   `0x10`, `viewSize[1]` at `0x14`), `corners[6]`/`triangle[4]` place the
   triangle at `0xDC`, and parenthesizing the negated clip numerators /
   intra-block temporaries reproduce the `fdivp`/`fxch` sequences and store
   order.

## Audit

`blindspots --module l_flare`: 126 procedures, `gap-unexplained` 0 (0 with
non-padding bytes), 0 strong structure-only starts, 1 outside-IDA start
(`0x100059c1`, inside the CRT range, 0 strong). `structure_audit`: zero spans
in the module's own range `0x10001000..0x10001c4f`; every span reported starts
at `0x10003c07` or above (CRT), and `structure_only_strong` is empty.

- All vectors use the original common `CVECTOR` (`COMMON_H/cvector.h`); the
  local `+`/`-`/`*` operators and struct were removed in favour of the shared
  `CVECTOR` operators, and the trace endpoints read `v[3]`.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: l_flare: acc 98.01->97.83 (d=-0.18) rows=20->20 fc=17->17 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10001bb0 match L_FLARE::ProcessMessage:1.0000->L_FLARE::ProcessMessage:0.9697

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **98.01%**, Progress **98.01%**, Implemented **17/17**; rows vs `baseline-batchG`: no score regression.
- `L_FLARE::ProcessMessage` restored by typed cursor pointer forms; row matches baseline.

## P5 named constants

- Touched files: `L_FLARE.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (l_flare)

- Tree state: branch `main`, HEAD `c5999e20`; unstaged batch S-3 edits (SM-05).
- Scanner: `python tools\recon\style_rules_scan.py --module l_flare --include-exempt --json %TEMP%\opencode\style-audit-after-s3.json`
- Summary: before candidate=5 (r6 3, r7 2) -> after candidate=0; fixed 5, retained documented exceptions 0. Final global scan candidate 432; l_flare candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 3 | 3 | fixed 3 | `L_FLARE.h:22-24` `LFLARE_RECORD::r/g/b` -> `red/green/blue`; reads updated `L_FLARE.cpp:147-149` |
| 7 byte-walking | 2 | 2 | fixed 2 | `L_FLARE.h:15` `LFLARE_FADE_RATE 3.0f`; `L_FLARE.cpp:115,123` use it (signed fade step, not array stride) |
| 8 magic/capacity | 0 | 0 | - | - |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `L_FLARE.h` changed, included only by l_flare sources; only l_flare rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x4c82` bytes on both sides.
  - reccmp --nolib: 17/17 implemented, Accuracy/Progress 98.01% (baseline `L_FLARE::Realize` 66.16 residue unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- #326: constructor initializes m_sun, m_lastCenter, m_screenCenter, m_sunOffset and m_sunValid; Realize returns 0 until a sun is valid.
- #327: constructor initializes m_view/renderer pointers; Realize and DrawQuad return early when m_view or renderer is null.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
