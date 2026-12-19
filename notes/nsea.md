# NSEA - ocean / terrain entity

Status: **IN PROGRESS** (2026-12-19). Second pass: **69/69** catalogued
module bodies implemented and matched, `Implemented == function_count`,
`datacmp` 6 variables / 0 issues, `verexp` empty, PE audit clean in the module
range, `.text` parity accepted == analysis (`0x8752`), and **all 4/4 vtables
100%**. 48 of 69 function rows are instruction-exact (100.00%); 21 rows remain
compiler stack/scheduling/register tie-breaks.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **84.61%**, Progress **84.61%**, Implemented 69/69 (48 function rows 100.00% + 4/4 vtables 100%) |
| `datacmp --all` | 6 variables, 0 issues, all MATCH (`g_skyEnv`, `g_ambientColor`, `g_deadVecA`, `g_deadVecC`, `g_deadVecB`, `g_nseaTime`) |
| `verexp` | empty (exit 0, 0 lines) |
| `vtable` | **4/4 tables 100%** (`NSEA_BASE`, `Entity`, `NSEA`, `NSEA_MID`) |
| `.text` | accepted == analysis `0x8752` (`build_debug_vc6.py --skip-build`); module body layout matches reference pull order |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, three module objects `0x0b/8447`) + RTM `VC98\LIB`, `/ML`, target flags `/Od /Og /Oi /Ot /Ob1 /Oy /Gs /Gy`; fingerprint **COMPILER-MATCH** (7/7 Rich entries, no ref/ours-only) |
| audit | `blindspots`: 0 blind, 0 strong outside-IDA, `gap-unexplained` 1 (0 with non-padding bytes); `structure_audit`: all spans in module range `0x10001000..0x10005bb0` are padding/data; no `code`/`unclassified` span or strong outside start in range |

## Inventory and layout

`ref_inventory --target nsea`: 177 bodies, **15 module**, 113 library, 49
unknown (IDA-reachability gaps; every module body is annotated). Catalogue:
69 FUNCTION markers, 110 LIBRARY markers, 6 GLOBAL markers, 4 VTABLE markers;
`--check-catalogue` reports no missing module body; `annotations_lint --strict`
passes.

Three translation units match the reference's three module objects
(`0x0b/8447`):

- `a_base.cpp` - `NSEA_BASE` ctor/methods, module-local globals, `NSEA_VEC3`
  / `NSEA_MAT3` helpers (`Vec3Set`, `Vec3Div`, `Mat3MulVec`, `Mat3MulMat`,
  `Mat3Scale`).
- `b_nsea.cpp` - `NSEA_MID`/`NSEA` methods, quadtree, patch generation,
  vertex corrections, colouring and `BuildPatch`.
- `c_noise.cpp` - spectrum generation, 1D/2D FFT, wave layer update, bounds and
  `NSEA::GetHeight`.

Key layout facts verified against `ref`:

- `NSEA_VERTEX` is 0x28 bytes (`x,y,z,nx,ny,nz,u,v,diffuse,specular`);
  `NSEA_TRI` is 4 dwords; `NSEA_GRID_CELL` holds two `NSEA_COMPLEX`
  (height/phase and normalX/normalZ) at 0x10 bytes; `NSEA_LOD` is 0x30 bytes
  with `m_size`, `m_levels`, `m_scale`, `m_angleStep`, heights, spectrum and
  five grid pointers.
- `NSEA_BASE` vtable has 11 slots (Entity's 9 plus `SetValue`/`Set6` at the
  inherited positions); `NSEA_MID` adds `GetHeight`/`GetFlags`/`SetData`.
  The reference `NSEA_MID` table's first 11 slots are identical to
  `NSEA_BASE` and its slot 0 is the folded `Entity::scalar deleting
  destructor`. All four tables now match 100%.
- `NSEA_VEC3` globals are declared in `a_base.cpp` in order
  `g_deadVecC`, `g_deadVecB`, `g_deadVecA`, `g_ambientColor`, `g_nseaTime`;
  `MakeVec` copy-initialization reproduces the four reference dynamic
  initializer pairs and places the vectors at `0x1000b7d0..0x1000b80c`.
- `b_nsea.cpp` includes `NSEA.h` at the **default inline depth** (no pragma
  around the include). The `NSEA_MID` constructor body was moved into a free
  helper declared in `NSEA.h` and defined in `b_nsea.cpp` under a scoped
  `#pragma inline_depth(1)` / `#pragma inline_depth()`:
  `NSEA_MID()` calls `NSEA_InitLods(m_lods)`, while the helper's out-of-line
  `??_H` / `??_I` array constructor/destructor iterator calls are preserved in
  `NSEA::NSEA` and `NSEA::~NSEA`. This keeps the implicit `NSEA_MID` scalar
  deleting destructor folding onto `Entity`/`NSEA_BASE` (vtable 100%) without
  limiting class-body inline depth. The helper definition must stay before
  `NSEA::NSEA` in `b_nsea.cpp`.
- Semantic details matched from `ref`:
  - `UpdateTransform` applies the **transposed** rotation matrix to the five
    plane vectors (`rotCopy` explicit 9-element transpose), then multiplies
    the scale matrix by the row-major rotation matrix in-placed for
    `m_matrix` and computes `m_inv`.
  - `FillPatchVertices` keeps the reference's `nz0 += dnx0` quirk (the
    reference also uses the X-normal derivative for that `nz` step and has no
    separate `dnz0`).
  - `GeneratePatch` follows the reference's B/A/C/D edge-neighbour order,
    `G/H/E/F` corner order and inline fourth-child loop; `NeighborE/F/G/H`
    map to reference functions `10002d80`, `10002df0`, `10002e60`, `10002ed0`.
  - `BuildPatch` reproduces the interior quad split, all eight edge/inner
    bands and the four skirts in the reference's order and index formulas.
  - `NeighborA-H` use explicit `x`/`y`/`level` mutation and `byte` child
    locals returning `(a == b) ? a : 0xff`; `NeighborA-E` and `NeighborH` are
    instruction-exact. `NeighborF`/`NeighborG` keep the reference instruction
    sequence but VC6 swaps the `x`/`y` register roles (`edx`/`esi`).
  - `TestPoint` uses a `static inline TestPlane(NSEA_VEC3, const NSEA_VEC3 *,
    const float *)` helper so `/Og` does not CSE `p - m_cam` across the five
    plane tests; `TestBox` accumulates `result`/`all` across the eight
    `TestPoint(MakeVec(...))` calls.
  - `NSEA::~NSEA` uses a one-past-end `NSEA_LOD *` walk (`--lod` before each
    iteration) with an index-decrement inner grid loop, matching the reference
    loop exactly. `NSEA::Init` decrements its counter before advancing the
    `NSEA_LOD *` and is instruction-exact.
  - `NSEA_LOD::Update` downsample is a four-quadrant pointer copy (left half
    forward, right half reverse); `CalcDistanceFactor` keeps the reference
    repeated inverse-dot subexpressions; `GenerateSpectrum` multiplies the
    scaling into the two `NormalRandom()` temporaries and indexes
    `j * m_size + i`.

## Audit evidence

- `python tools/recon/blindspots.py --module nsea`: 177 reference procedures,
  69 catalogued bodies matched by reccmp, **0 blind**, **0 strong**
  outside-IDA starts, `gap-unexplained` 1 (0 with non-padding bytes). The one
  structural weak outside start is `0x100094d8` (CRT library code, outside the
  module code range).
- `python tools/recon/structure_audit.py --module nsea`: 597 starts, 174 IDA
  starts reached/confirmed, 1 outside-IDA (weak, `0x100094d8`, CRT), 0 strong;
  span classes over the whole image: padding=1083 B/22 spans, data=62 B/2,
  code=27 B/1 (`0x10009951`, CRT `__seh_longjmp_unwind@4`),
  unclassified=40 B/8 (all in CRT/library range `>=0x10007b97`). In the
  module's own code range `0x10001000..0x10005bb0` there are no
  `code`/`unclassified` spans and no non-padding unexplained spans.
- `build_debug_vc6.py --target nsea --skip-build`: `.text 0x8752 bytes on both
  sides`.

## Residues (remaining compiler tie-breaks)

Every reference body, call, field store, constant and branch is present in the
rows below; the remaining differences are VC6 register/stack allocation,
loop-pointer vs index addressing, x87 scheduling, or CSE decisions.

| address | row | function | observed difference |
|---|---:|---|---|
| 0x10004220 | 8.69 | `NSEA::BuildPatch` | Large function; reference keeps many index/intermediate locals in stack slots and writes triangle fields via pointer increments. Ours uses indexed locals/struct writes and a different local declaration order; all triangle bands, skirts, counts and `ColorizeVertices`/`v13` calls match. |
| 0x10003da0 | 15.30 | `NSEA::AddCornerVertex` | Reference walks `m_grids[lod-layer]` with pointer increments; ours uses clean `m_lods[layer].m_grids[...]` indexing (a typed cross-array pointer walk raised this row to 20.88 but was rejected as raw pointer arithmetic). Same four layer additions/masks. |
| 0x10003b10 | 16.19 | `NSEA::AddColumnCorrection` | Reference pointer walks rows/columns and stores via pointer increments; ours uses row/col indices with the same masks, factor/inverse interpolation and final edge node. |
| 0x100038b0 | 19.34 | `NSEA::AddRowCorrection` | Same row/column index form; reference keeps loop/pointer temporaries in stack slots and reloads grid pointers per layer. Same masks/interpolation/edge node. |
| 0x100053e0 | 20.57 | `FFT1D` | Same bit-reversal and butterfly math; reference tracks raw cell pointers/offsets and computes `w` update in a different order, ours steps `pA`/`pB` pointers and uses named temporary complex parts. |
| 0x10002f40 | 22.66 | `NSEA::GeneratePatch` | Reference uses `goto` labels (`LAB_10003000/31b8/30c3`) and recomputes pointers; ours uses structured loops/early returns. Neighbour order, flag bits, subdivision and child order are identical. |
| 0x10005700 | 22.93 | `NSEA_LOD::Update` | First grid update/phase/normal math matches and the four-quadrant downsample mapping is correct; reference keeps more pointer/offset temporaries in stack slots and schedules the copy slightly differently. |
| 0x10001ad0 | 25.84 | `NSEA::UpdateTransform` | Reference interleaves rotation-entry stores with the transposed 3x3 stack copy and computes some values twice; ours uses named trig terms and explicit local temporaries. All matrix/plane/inverse math matches. |
| 0x10003320 | 28.95 | `NSEA::FillPatchVertices` | Reference keeps many pointer/offset temporaries and interleaves copies; ours uses array indexing/local increments. Same base-grid layer loop, 4-quadrant interpolation, right/bottom edges and layer>=branch. |
| 0x100028d0 | 45.89 | `NSEA::BuildQuadtree` | Reference tests the combined `cells` termination condition via short-circuit labels and loops with a pointer; ours uses nested `if`/`for` with the same condition. TestBox/UpdateLodLevels/recursion order identical. |
| 0x100021b0 | 47.06 | `NSEA::CalcDistanceFactor` | Expression order aligned; remaining difference is stack-slot placement and x87 scheduling of the repeated inverse-dot subexpression. |
| 0x10003ed0 | 49.75 | `NSEA::ColorizeVertices` | Reference keeps vector/color locals in explicit stack temporaries and unrolls the `exp` fog packing via x87; ours names temporaries and writes through the vertex pointer. All colour/lighting/fog/gray/specular/u/v math matches. |
| 0x10005270 | 60.80 | `NSEA_LOD::GenerateSpectrum` | Expression order aligned; remaining difference is loop variable representation (reference uses FP loop/stack temporaries) and x87/pow scheduling. |
| 0x10001560 | 64.38 | `NSEA::NSEA` | Reference keeps `NSEA_MID` ctor stack slots in a different order and calls `new` in a slightly different sequence; all grid/spectrum/mesh/height-map allocation sizes and field stores match. |
| 0x10002540 | 67.05 | `NSEA::TestPoint` | `TestPlane` helper prevents CSE; remaining difference is stack-slot/register layout of the by-value `NSEA_VEC3` parameter and plane tests. All five plane comparisons/order identical. |
| 0x10002e60 | 71.74 | `NSEA::NeighborG` | Same diagonal recursion and parent walk; VC6 swaps the `x`/`y` register roles (`edx`/`esi`) relative to reference. |
| 0x10002df0 | 76.09 | `NSEA::NeighborF` | Same diagonal recursion and parent walk; VC6 swaps the `x`/`y` register roles (`edx`/`esi`) relative to reference. |
| 0x10002370 | 82.22 | `NSEA::UpdateLodLevels` | Four `CalcDistanceFactor` calls and min/max/log2 math match; FP compare branch scheduling and stack locals differ (`<=` form retained; `<` regressed to 79.55). |
| 0x10005690 | 85.71 | `NSEA_COMPLEX::Copy` | Two-float load/store ordering by VC6 scheduler; same return value. |
| 0x100041c0 | 88.89 | `NSEA_VEC3::Copy` | Three-float load/store scheduling order; same return value. |
| 0x100026c0 | 92.59 | `NSEA::TestBox` | Eight by-value `NSEA_VEC3` argument copies are spilled to a different stack layout; call order and 8-corner body identical. |

Rows at 100.00% include all `a_base` methods, `NSEA_BASE`/`Entity` stubs,
`CreateEntity`, `Mat3MulVec`/`Mat3MulMat`/`Mat3Scale`,
`Vec3Set`, `Vec3Div`, `NSEA_MID` stubs, `NSEA::Init`, `NSEA::f4`/`Realize`/
`ProcessMessage`/`GetHeight`, `NSEA::~NSEA`, `NeighborA-E`, `NeighborH`,
`NSEA_LOD::UpdateBounds`, `FFT2D`, `NormalRandom`, and all 4 vtables.

## Removed blocker: ``NSEA_MID::`vftable'`` is now 100%

The first-pass vtable blocker (slot 0 not folding onto `Entity::scalar deleting
destructor`) is resolved by the helper architecture: `NSEA.h` is parsed at the
default inline depth, `NSEA_MID()` calls the free inline helper
`NSEA_InitLods(m_lods)` declared in `NSEA.h` and defined in `b_nsea.cpp` under
a scoped `#pragma inline_depth(1)` / `#pragma inline_depth()`. That helper
keeps the array iterator calls (`??_H`/`??_I`) out-of-line in `NSEA::NSEA`
without limiting the inline depth of the `NSEA_MID` class body, so the implicit
`NSEA_MID` scalar deleting destructor folds onto `Entity`/`NSEA_BASE` and
`NSEA_MID::vftable` reaches 100%.
