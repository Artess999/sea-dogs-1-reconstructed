# NSEA - ocean / terrain entity

Status: **IN PROGRESS** (2026-12-24). **69/69** catalogued module bodies
implemented and matched, `Implemented == function_count`, `datacmp` 6
variables / 0 issues, `verexp` empty, PE audit clean in the module range,
`.text` parity accepted == analysis (`0x8822`), and **all 4/4 vtables 100%**.
55 of 69 function rows are instruction-exact (100.00%); 14 rows remain
compiler stack/scheduling/register tie-breaks.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **88.30%**, Progress **88.30%**, Implemented 69/69 (55 function rows 100.00% + 4/4 vtables 100%) |
| `datacmp --all` | 6 variables, 0 issues, all MATCH (`g_skyEnv`, `g_ambientColor`, `g_deadVecA`, `g_deadVecC`, `g_deadVecB`, `g_nseaTime`) |
| `verexp` | empty (exit 0, 0 lines) |
| `vtable` | **4/4 tables 100%** (`NSEA_BASE`, `Entity`, `NSEA`, `NSEA_MID`) |
| `.text` | accepted == analysis `0x8822` (`build_debug_vc6.py`); module body layout matches reference pull order |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, three module objects `0x0b/8447`) + RTM `VC98\LIB`, `/ML`, target flags `/Od /Og /Oi /Ot /Ob1 /Oy /Gs /Gy /Ow`; fingerprint **COMPILER-MATCH** (7/7 Rich entries, no ref/ours-only) |
| audit | `blindspots`: 0 blind, 0 strong outside-IDA, `gap-unexplained` 1 (0 with non-padding bytes); `structure_audit`: all spans in module range `0x10001000..0x10005bb0` are padding/data; no `code`/`unclassified` span or strong outside start in range |

## Inventory and layout

`ref_inventory --target nsea`: 177 bodies, **15 module**, 113 library, 49
unknown (IDA-reachability gaps; every module body is annotated). Catalogue:
69 FUNCTION markers, 110 LIBRARY markers, 6 GLOBAL markers, 4 VTABLE markers;
`--check-catalogue` reports no missing module body; `annotations_lint --strict`
passes.

Three translation units match the reference's three module objects
(`0x0b/8447`):

- `a_base.cpp` - `NSEA_BASE` ctor/methods, module-local globals, `CVECTOR`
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
  destructor`. All four tables match 100%.
- `CVECTOR` globals are declared in `a_base.cpp` in order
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
    `G/H/E/F` corner order and child order. It mutates its `x`/`y`/`level`
    parameters directly, computes `size`, `dim`, `px`, `py` before the
    neighbour checks and uses the reference's odd-child `oddX` loop. Result:
    **36.80%** (up from 22.66%).
  - `BuildPatch` writes triangles through an incrementing `NSEA_TRI * t`
    (`t->a/b/c/texture` + `++t`) with direct `m_material` stores, in the
    reference's interior/top/right/bottom/left band order, then emits the four
    skirts and calls `ColorizeVertices()`/`v13`. Result: **16.69%**.
  - `AddColumnCorrection` uses typed pointer walks over `m_lods` grid arrays
    (`gridBase += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *)`,
    `gridLevel += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *) - 1`), a
    `NSEA_VERTEX * p` walking rows with `stride = cells * 4 + 2`, and stores
    the pre-multiplied slopes (`h/nx/nz` plus `dh/dnx/dnz`) across the factor
    sub-rows. Result: **23.50%** (up from 16.19%).
  - `AddCornerVertex` uses the same typed grid-array pointer walk (reference
    layer `m_lods` offset `0x30`, grid pointer slot `0x2c`) and sums the four
    layer cells into `y/nx/nz`. Result: **23.08%** (up from 15.30%).
  - `FFT1D` follows the Ghidra/reference expression order for the bit-reversal
    loop, butterfly products (`tRe/tIm/uRe/uIm`), and twiddle update
    (`sinA*wRe + wIm*cosA`). Result: **23.30%** (up from 20.57%).
  - `NSEA_LOD::Update` uses running `specRow`/`gridRow`/`cell` pointers in the
    phase loop, typed quadrant pointer inductions for the downsample copy, and
    a direct `m_grids[lvl]` FFT2D loop. Result: **16.91%** under `/Ow` (the
    reference module flags; was 23.95% without `/Ow`).
  - `NeighborA-H` use explicit `x`/`y`/`level` mutation and `byte` child
    locals returning `(a == b) ? a : 0xff`; all eight are instruction-exact.
    `NeighborBottomRight` and `NeighborTopLeft` write the independent parent
    walk as `x >>= 1; y >>= 1;`, which makes VC6 assign the reference `y`/`x`
    registers (`esi`/`edx`).
  - `m_cam` is a `CVECTOR`, and `TestPoint` tests `((p - m_cam) | m_planes[i])
    > 0.0f` with the inline `CVECTOR` operators; the by-value subtraction
    temporaries keep `/Og` from CSE-ing the diffs across the five plane tests
    and reproduce the reference x87 `fxch` schedule exactly.
    `TestBox` accumulates `result`/`all` across the eight
    `TestPoint(MakeVec(...))` calls.
  - `NSEA::~NSEA` uses a one-past-end `NSEA_LOD *` walk (`--lod` before each
    iteration) with an index-decrement inner grid loop; `NSEA::Init`
    decrements its counter before advancing `NSEA_LOD *`; both are
    instruction-exact.
  - `CalcDistanceFactor` keeps the reference repeated inverse-dot
    subexpressions. `GenerateSpectrum` keeps the pair of normalized wind
    direction components in a 2-float `NSEA_DIR2` local, computes the grid
    coordinates as `double`, fills the spectrum through an element pointer
    `s` (`j * m_size + i`) and zeroes `m_spectrum[0]` through a local
    pointer; it is instruction-exact with the module `/Ow` flag.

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
- `build_debug_vc6.py --target nsea --skip-build`: `.text 0x8822 bytes on both
  sides`.

## Residues (remaining compiler tie-breaks)

Every reference body, call, field store, constant and branch is present in the
rows below; the remaining differences are VC6 register/stack allocation,
loop-pointer vs index addressing, x87 scheduling, or CSE decisions.

| address | row | function | observed difference |
|---|---:|---|---|
| 0x10004220 | 16.69 | `NSEA::BuildPatch` | Large function; pointer-walk triangles and skirts are in place, but reference keeps many more explicit stack temporaries (bands and skirt float/vector locals), and local declaration ordering differs. All triangle bands, skirts, counts and `ColorizeVertices`/`v13` calls match. |
| 0x100038b0 | 19.34 | `NSEA::AddRowCorrection` | Reference pointer walks rows/columns with stack temporaries; ours uses indexed `m_lods` accesses and factor interpolation. A first pointer rewrite regressed to 15.38 and was reverted to the cleaner first-pass form. Same masks/interpolation/edge node. |
| 0x10003da0 | 23.08 | `NSEA::AddCornerVertex` | Typed pointer walk over `m_lods[].m_grids[]` is in place; remaining differences are branch layout/prologue register allocation and stack slot reuse. |
| 0x100053e0 | 23.30 | `FFT1D` | Expression order and loop variables aligned; reference keeps extra float/pointer locals (and a `+4` biased field pointer) in stack slots, so x87 scheduling/register allocation still differs. |
| 0x10003b10 | 23.50 | `NSEA::AddColumnCorrection` | Typed grid/vertex pointer walks and slopes are in place; reference prologue/register assignment and stack temporary ordering still differ. |
| 0x10005700 | 16.91 | `NSEA_LOD::Update` | Running row/cell pointers and quadrant downsample pointer walks are in place; reference uses explicit temporary offsets and dword-wise quadrant copies with different stack slots. |
| 0x10001ad0 | 25.84 | `NSEA::UpdateTransform` | Reference interleaves rotation-entry stores with the transposed 3x3 stack copy and keeps extra locals; ours computes named trig terms and explicit `rotCopy`/`work`. All matrix/plane/inverse math matches. |
| 0x10003320 | 29.04 | `NSEA::FillPatchVertices` | Reference keeps many pointer/offset temporaries and interleaves copies; ours uses array indexing/local increments. Same base-grid layer loop, 4-quadrant interpolation, right/bottom edges and layer>=branch. |
| 0x10002f40 | 36.80 | `NSEA::GeneratePatch` | Parameter mutation, early `size/dim/px/py` and `oddX` loop are aligned; remaining differences are local stack slots and the reference's short-circuit neighbour flag jumps. |
| 0x100028d0 | 45.89 | `NSEA::BuildQuadtree` | Reference tests the combined `cells` termination condition via short-circuit labels and loops with a pointer; ours uses nested `if`/`for` with the same condition. TestBox/UpdateLodLevels/recursion order identical. |
| 0x100021b0 | 47.06 | `NSEA::CalcDistanceFactor` | Reference computes the difference and `Mat3MulVec` result through a local `CVECTOR` temp, copies the result into the `point` parameter, stores the projections in the dead temp's x/y slots, and keeps `denom`/`invDenomSq` in the x87 stack across all four inverse-dot expressions. A closer local-temp transform matches the reference opcode stream, but VC6 still spills `denom`/`invDenomSq` and reallocates the frame (42.29%, reverted); the direct-point form remains at 47.06%. |
| 0x10003ed0 | 99.02 | `NSEA::ColorizeVertices` | All 711 bytes and 202/204 matched rows align; only the `color.Copy(&tmp)` call-setup schedule differs: we hoist `lea ecx, [esp+0x60]` before the `tmp.z` store/push while the reference emits `lea ecx, [esp+0x64]` after `push &tmp`. The vector helper results (`*Vec3Div(&divTmp, ...)`, `*Vec3Set(&setTmp, ...)`), `CVECTOR` operators (`~`, `/`, `|`, scalar `*`/`+`), repeated `1.0f - reflectance` products and loop-bound re-evaluation are instruction-identical. |
| 0x10002370 | 91.11 | `NSEA::UpdateLodLevels` | Four `CalcDistanceFactor` calls and min/max/log2 math match; `if (factor > maxFactor) ... else if (factor < minFactor)` now reproduces the reference branch layout. Remaining: the two `x1`/`z0` argument loads after the first call are scheduled before the result stores in the reference, and the last two `MakeVec` temporaries use the dead `x0`/`y0`/`z0` parameter slots in the reference while ours keep the local temp slots. |
| 0x100026c0 | 95.06 | `NSEA::TestBox` | `if (all != 0) return -1; return result;` now reproduces the reference branch polarity, and `all = (unsigned char)result` keeps the low-byte mask ordered before the corner AND. Remaining: VC6 rematerializes the `all` initial mask after the second `TestPoint` call (`mov esi, ebx; and esi, 0xff`) instead of keeping it in `esi` before that call, and the final call's 12-byte `MakeVec` temporary stays in the local slot instead of overlapping the dead `x0/y0/z0` parameter slots. Call order and 8-corner body identical. |

- `NSEA::NSEA` matches the reference exactly. The inlined `NSEA_MID` helper
  declares `i`, `grid`, `dim` and advances `i`/`grid` before `dim >>= 1`; the
  height-map loop caches `gridSize = m_gridSize` in `ebp`, spills `buffer` to
  the shared local slot, and keeps the early dead `offset = 0` initializer
  (C2 removes the first store but the IL reference orders the live ranges so
  the pointer sum stays `add edx, edi` instead of `lea eax, [edi+edx]`).

Rows at 100.00% include all `a_base` methods, `NSEA_BASE`/`Entity` stubs,
`CreateEntity`, `Mat3MulVec`/`Mat3MulMat`/`Mat3Scale`,
`Vec3Set`, `Vec3Div`, `NSEA_MID` stubs, `NSEA::NSEA`, `NSEA::Init`,
`NSEA::f4`/`Realize`/`ProcessMessage`/`GetHeight`, `TestPoint`, `NSEA::~NSEA`,
all eight `Neighbor*` methods, `NSEA_LOD::GenerateSpectrum`,
`NSEA_COMPLEX::Copy`, `CVECTOR::Copy`, `NSEA_LOD::UpdateBounds`, `FFT2D`,
`NormalRandom`, and all 4 vtables.

## Removed blocker: ``NSEA_MID::`vftable'`` is 100%

The first-pass vtable blocker (slot 0 not folding onto `Entity::scalar deleting
destructor`) is resolved by the helper architecture: `NSEA.h` is parsed at the
default inline depth, `NSEA_MID()` calls the free inline helper
`NSEA_InitLods(m_lods)` declared in `NSEA.h` and defined in `b_nsea.cpp` under
a scoped `#pragma inline_depth(1)` / `#pragma inline_depth()`. That helper
keeps the array iterator calls (`??_H`/`??_I`) out-of-line in `NSEA::NSEA`
without limiting the inline depth of the `NSEA_MID` class body, so the implicit
`NSEA_MID` scalar deleting destructor folds onto `Entity`/`NSEA_BASE` and
`NSEA_MID::vftable` reaches 100%.

- All `NSEA_VEC3` values, globals and helper signatures use the original
  common `CVECTOR` (`COMMON_H/cvector.h`); `MakeVec` returns `CVECTOR`, and
  `Copy` is the shared `CVECTOR::Copy` member (still the same module body).
