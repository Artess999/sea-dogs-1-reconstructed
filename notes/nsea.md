# NSEA - ocean / terrain entity

Status: **IN PROGRESS** (2026-12-19). First pass done: **69/69** catalogued
module bodies implemented and matched, `Implemented == function_count`,
`datacmp` 6 variables / 0 issues, `verexp` empty, PE audit clean in the module
range, and `.text` parity accepted == analysis (`0x8672`). 40 rows are
instruction-exact (100.00%). 29 rows remain compiler stack/scheduling/register
tie-breaks, and one vtable slot (the implicit `NSEA_MID` deleting destructor)
is blocked by a VC6 `inline_depth` trade-off (details below).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **79.61%**, Progress **79.61%**, Implemented 69/69 (40 rows 100.00%) |
| `datacmp --all` | 6 variables, 0 issues, all MATCH (`g_skyEnv`, `g_ambientColor`, `g_deadVecA`, `g_deadVecC`, `g_deadVecB`, `g_nseaTime`) |
| `verexp` | empty (exit 0, 0 lines) |
| `vtable` | 3/4 tables 100% (`NSEA_BASE`, `Entity`, `NSEA`); `NSEA_MID` 92.86% (slot 0, see below) |
| `.text` | accepted == analysis `0x8672` (`build_debug_vc6.py --skip-build`); module body layout matches reference pull order |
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
  destructor`.
- `NSEA_VEC3` globals are declared in `a_base.cpp` in order
  `g_deadVecC`, `g_deadVecB`, `g_deadVecA`, `g_ambientColor`, `g_nseaTime`;
  `MakeVec` copy-initialization reproduces the four reference dynamic
  initializer pairs and places the vectors at `0x1000b7d0..0x1000b80c`.
- `b_nsea.cpp` includes `NSEA.h` between `#pragma inline_depth(1)` and
  `#pragma inline_depth(8)` so the compiler-generated `??_H` / `??_I` array
  constructor/destructor iterators stay out-of-line in `NSEA::NSEA` and
  `NSEA::~NSEA` while the in-class `NSEA_MID` constructor body is still
  inlined into `NSEA::NSEA`.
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
- `build_debug_vc6.py --target nsea --skip-build`: `.text 0x8672 bytes on both
  sides`.

## Residues (first-pass compiler tie-breaks)

Every reference body, call, field store, constant and branch is present in the
rows below; the remaining differences are VC6 register/stack allocation,
loop-pointer vs index addressing, x87 scheduling, or CSE decisions.

| address | row | function | observed difference |
|---|---:|---|---|
| 0x10004220 | 8.69 | `NSEA::BuildPatch` | Large function; reference keeps many index/intermediate locals in stack slots and writes triangle fields via pointer increments. Ours uses indexed locals/struct writes and a different local declaration order; all triangle bands, skirts, counts and `ColorizeVertices`/`v13` calls match. |
| 0x10003da0 | 15.30 | `NSEA::AddCornerVertex` | Reference walks `m_grids[lod-layer]` with pointer increments (`+0x2c` per layer) and stores the three components through a `float*`; ours indexes `m_lods[layer].m_grids[level]` directly. Same four layer additions/masks. |
| 0x10003b10 | 16.19 | `NSEA::AddColumnCorrection` | Reference pointer walks rows/columns and writes through a float pointer; ours uses row/col indices with the same masks, factor/inverse interpolation and final edge node. |
| 0x10005700 | 17.07 | `NSEA_LOD::Update` | Reference downsample copy is an unrolled 4-quadrant pointer copy with explicit reverse walk; ours uses nested loops over the same quadrants (verified cell mappings). First grid update/phase/normal math matches. |
| 0x100053e0 | 20.57 | `FFT1D` | Same bit-reversal and butterfly math; reference tracks raw cell pointers/offsets and computes `w` update in a different order, ours steps `pA`/`pB` pointers and uses named temporary complex parts. |
| 0x10001ad0 | 20.87 | `NSEA::UpdateTransform` | Reference interleaves rotation-entry stores with the transposed 3x3 stack copy and computes some values twice; ours computes named trig terms, writes `m_matrix`, then copies the transpose explicitly. All matrix/plane/inverse math now matches reference after the transpose fix. |
| 0x10002f40 | 22.66 | `NSEA::GeneratePatch` | Reference uses `goto` labels (`LAB_10003000/31b8/30c3`) and recomputes pointers; ours uses structured loops/early returns. Neighbour order, flag bits, subdivision and child order are identical. |
| 0x100026c0 | 27.81 | `NSEA::TestBox` | Eight by-value `NSEA_VEC3` argument copies are spilled to a different stack layout; call order and 8-corner body identical. |
| 0x10003320 | 28.95 | `NSEA::FillPatchVertices` | Reference keeps many pointer/offset temporaries and interleaves copies; ours uses array indexing/local increments. Same base-grid layer loop, 4-quadrant interpolation, right/bottom edges and layer>=branch. |
| 0x100021b0 | 41.63 | `NSEA::CalcDistanceFactor` | Reference keeps all `p.z`/inverse terms in x87 stack temporaries and repeats the `inv` dot subexpression; ours spills/reuses named locals, so the same arithmetic is scheduled differently. |
| 0x10002b20 | 43.94 | `NSEA::NeighborA` | Same child pair (top-left/top-right) and parent walk; reference reloads the height-map pointer each iteration, ours indexes `m_heightMap[level]` directly. |
| 0x10002cf0 | 43.94 | `NSEA::NeighborD` | Same child pair (left top/bottom) and parent walk; same pointer-reload difference as NeighborA. |
| 0x100028d0 | 45.89 | `NSEA::BuildQuadtree` | Reference tests the combined `cells` termination condition via short-circuit labels and loops with a pointer; ours uses nested `if`/`for` with the same condition. TestBox/UpdateLodLevels/recursion order identical. |
| 0x10003ed0 | 49.75 | `NSEA::ColorizeVertices` | Reference keeps vector/color locals in explicit stack temporaries and unrolls the `exp` fog packing via x87; ours names temporaries and writes through the vertex pointer. All colour/lighting/fog/gray/specular/u/v math matches. |
| 0x10002540 | 54.22 | `NSEA::TestPoint` | Reference recomputes `p - m_cam` for each of the 5 plane tests; VC6 CSEs our repeated expressions into x87 stack values (function 93 vs 73 instructions). All five plane comparisons/order identical. |
| 0x10002bb0 | 55.64 | `NSEA::NeighborB` | Same bottom child pair and parent walk; direct height-map indexing vs reference pointer reload. |
| 0x10002c50 | 57.14 | `NSEA::NeighborC` | Same right child pair and parent walk; direct indexing vs reference pointer reload. |
| 0x10005270 | 60.00 | `NSEA_LOD::GenerateSpectrum` | Expression order now aligned; remaining difference is loop variable representation (reference uses FP loop/stack temporaries) and x87/pow scheduling. |
| 0x10001560 | 64.38 | `NSEA::NSEA` | Reference keeps `NSEA_MID` ctor stack slots in a different order and calls `new` in a slightly different sequence; all grid/spectrum/mesh/height-map allocation sizes and field stores match. |
| 0x10002d80 | 71.74 | `NSEA::NeighborE` | Same diagonal recursion (`x=2x+1,y=2y`) and parent walk; reference uses height-map pointer increments. |
| 0x10002df0 | 71.74 | `NSEA::NeighborF` | Same diagonal recursion (`x=2x,y=2y`) and parent walk; pointer/index difference. |
| 0x10002e60 | 71.74 | `NSEA::NeighborG` | Same diagonal recursion (`x=2x+1,y=2y+1`) and parent walk; pointer/index difference. |
| 0x10002370 | 82.22 | `NSEA::UpdateLodLevels` | Four `CalcDistanceFactor` calls and min/max/log2 math match; FP compare branch scheduling and stack locals differ. |
| 0x10005690 | 85.71 | `NSEA_COMPLEX::Copy` | Two-float load/store ordering by VC6 scheduler; same return value. |
| 0x10001840 | 86.15 | `NSEA::~NSEA` | Loop walk is now pointer-based like ref; reference inlines the final base vptr reset (`mov [eax], Entity vtable`) while ours calls `NSEA_BASE::~NSEA_BASE` (same `inline_depth(1)` side effect as the vtable residue). |
| 0x100041c0 | 88.89 | `NSEA_VEC3::Copy` | Three-float load/store scheduling order; same return value. |
| 0x10002ed0 | 95.65 | `NSEA::NeighborH` | One pointer-reload/index instruction difference; recursion (`x=2x,y=2y+1`) and parent walk match. |
| 0x100014a0 | 96.72 | `NSEA::Init` | One loop/inline helper instruction order difference; service lookups and four `GenerateSpectrum` calls match. |

Rows at 100.00% include all `a_base` methods, `NSEA_BASE`/`Entity` stubs,
`CreateEntity`, `Mat3MulMat`, `Vec3Set`, `Vec3Div`, `NSEA_MID` stubs,
`NSEA::f4`/`Realize`/`ProcessMessage`/`GetHeight`, `NSEA_LOD::UpdateBounds`,
`FFT2D`, `NormalRandom` and all non-`NSEA_MID` vtables.

## Blocked / review concern: ``NSEA_MID::`vftable'`` slot 0 (92.86%)

The only vtable mismatch is slot 0 of ``NSEA_MID::`vftable'``:

- reference slot 0: `Entity::`scalar deleting destructor'` (shared with
  `NSEA_BASE`, folded at `0x10001050`);
- ours: `NSEA_MID::`scalar deleting destructor'` at `0x100017d0`
  (`push esi; mov esi,ecx; call ??1NSEA_BASE; test al,1; ...; call
  operator delete`), which is not byte-identical to the Entity/base body
  (direct `mov [esi], Entity vtable; test al,1; ...`).

Cause: VC6 `NSEA::NSEA` must inline the `NSEA_MID` constructor body and must
still emit calls to the `??_H`/`??_I` array iterator helpers. That requires the
`NSEA_MID` constructor body to be compiled under `#pragma inline_depth(1)`.
Under the same depth limit VC6 also emits the implicit `NSEA_MID` deleting
destructor with a call to `??1NSEA_BASE` instead of inlining the base vptr
reset, so linker ICF cannot fold it onto the Entity/base deleting destructor.
Raising the depth to 2+ on the class makes the deleting destructor fold and
makes the vtable 100%, but causes VC6 to inline the `??_H`/`??_I` loops into
`NSEA::NSEA`, dropping the helper rows and changing the constructor shape.
Tried without success: explicit `~NSEA_BASE` / `virtual ~NSEA_BASE()`, moving
the constructor out-of-line in `b_nsea.cpp` or `a_base.cpp`, moving
`GetHeight`/`GetFlags`/`SetData` to another TU, and `#pragma` placement around
the class/ctor (all either kept the call-form deleting destructor or changed
the array-helper/constructor codegen). This is recorded as a compiler
class-shape/inline-depth residue; slots 1..13 and the other three vtables are
100%.
