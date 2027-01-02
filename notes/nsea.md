# NSEA - ocean / terrain entity

Status: **IN PROGRESS** (2027-01-01). **69/69** catalogued module bodies
implemented and matched, `Implemented == function_count`, `datacmp` 5
variables / 0 issues, `verexp` empty, PE audit clean in the module range,
`.text` parity accepted == analysis (`0x8c82`), and **all 4/4 vtables 100%**.
Accuracy/Progress **93.724272%** (11 raw/effective rows below 100); the
remaining rows below 100 are compiler stack/scheduling/register tie-breaks
and the open `BuildPatch` frame/residue. Original-engine bugs recorded:
#128, #129, #444 (behavior preserved).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **93.724272%**, Progress **93.724272%**, Implemented 69/69 (4/4 vtables 100%) |
| `datacmp --all` | 5 variables, 0 issues, all MATCH (`g_ambientColor`, `g_specularTint`, `g_deadVecC`, `g_deadVecB`, `g_nseaTime`) |
| `verexp` | empty (exit 0, 0 lines) |
| `vtable` | **4/4 tables 100%** (`GAME_ENTITY`, `Entity`, `NSEA`, `NSEA_MID`) |
| `.text` | accepted == analysis `0x8c82` (`build_debug_vc6.py`); module body layout matches reference pull order |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, three module objects `0x0b/8447`) + RTM `VC98\LIB`, `/ML`, target flags `/Od /Og /Oi /Ot /Ob1 /Oy /Gs /Gy /Ow`; fingerprint **COMPILER-MATCH** (7/7 Rich entries, no ref/ours-only) |
| audit | `blindspots`: 0 blind, 0 strong outside-IDA, `gap-unexplained` 1 (0 with non-padding bytes); `structure_audit`: all spans in module range `0x10001000..0x10005bb0` are padding/data; no `code`/`unclassified` span or strong outside start in range |

## Inventory and layout

`ref_inventory --target nsea`: 177 bodies, **15 module**, 113 library, 49
unknown (IDA-reachability gaps; every module body is annotated). Catalogue:
69 FUNCTION markers, 110 LIBRARY markers, 5 GLOBAL + 1 STRING markers (the
`.tf` literal `\sky\sky_env.tf` at `0x1000b040`), 4 VTABLE markers;
`--check-catalogue` reports no missing module body; `annotations_lint --strict`
passes.

Three translation units match the reference's three module objects
(`0x0b/8447`):

- `a_base.cpp` - `GAME_ENTITY` ctor/methods, module-local globals, `CVECTOR`
  / `NSEA_MAT3` helpers (`Vec3Set`, `Vec3Div`, `Mat3MulVec`, `Mat3MulMat`,
  `Mat3Scale`).
- `b_nsea.cpp` - `NSEA_MID`/`NSEA` methods, quadtree, patch generation,
  vertex corrections, colouring and `BuildPatch`.
- `c_noise.cpp` - spectrum generation, 1D/2D FFT, wave layer update, bounds and
  `NSEA::GetHeight`.

Key layout facts verified against `ref`:

- `NSEA_VERTEX` is 0x28 bytes (`x,y,z,nx,ny,nz,u,v,diffuse,specular`);
  `NSEA_TRI` is 0x10 bytes (three dword indices plus a `long` texture
  handle); `NSEA_GRID_CELL` holds two `NSEA_COMPLEX`
  (height/phase and normalX/normalZ) at 0x10 bytes; `NSEA_LOD` is 0x30 bytes
  with `m_size`, `m_levels`, `m_scale`, `m_angleStep`, heights, spectrum and
  five grid pointers.
- `GAME_ENTITY` vtable has 11 slots (Entity's 9 plus `SetValue`/`SetAllValues` at the
  inherited positions); `NSEA_MID` adds `GetHeight`/`GetFlags`/`SetData`.
  The reference `NSEA_MID` table's first 11 slots are identical to
  `GAME_ENTITY` and its slot 0 is the folded `Entity::scalar deleting
  destructor`. All four tables match 100%.
- `CVECTOR` globals are declared in `a_base.cpp` in order
  `g_deadVecC`, `g_deadVecB`, `g_specularTint`, `g_ambientColor`, `g_nseaTime`;
  `MakeVec` copy-initialization reproduces the four reference dynamic
  initializer pairs and places the vectors at `0x1000b7d0..0x1000b80c`.
- `b_nsea.cpp` includes `NSEA.h` at the **default inline depth** (no pragma
  around the include). The `NSEA_MID` constructor body was moved into a free
  helper declared in `NSEA.h` and defined in `b_nsea.cpp` under a scoped
  `#pragma inline_depth(1)` / `#pragma inline_depth()`:
  `NSEA_MID()` calls `NSEA_InitLods(m_lods)`, while the helper's out-of-line
  `??_H` / `??_I` array constructor/destructor iterator calls are preserved in
  `NSEA::NSEA` and `NSEA::~NSEA`. This keeps the implicit `NSEA_MID` scalar
  deleting destructor folding onto `Entity`/`GAME_ENTITY` (vtable 100%) without
  limiting class-body inline depth. The helper definition must stay before
  `NSEA::NSEA` in `b_nsea.cpp`.
- Semantic details matched from `ref`:
  - `UpdateTransform` applies the **transposed** rotation matrix to the five
    plane vectors (`rotCopy` explicit 9-element transpose), then multiplies
    the scale matrix by the row-major rotation matrix in-placed for
    `m_matrix` and computes `m_inv`. It initializes `m_cam` from `MakeVec`,
    inlines the grid-index expressions into `m_origin`, feeds the combined
    `Mat3MulMat` return pointer to `memcpy`, assigns cell axes/originDelta
    through `*Mat3MulVec`, and computes cofactors 6..8 before 0..5.
  - `FillPatchVertices` keeps the reference's `leftNormalZ += leftNormalXStep` quirk (the
    reference also uses the X-normal derivative for that normal-Z step and has no
    separate `leftNormalZStep`).
  - `GeneratePatch` matches the reference exactly (100.00%): computes `cell`
    from the inline shifted index before the `0xfd` early return, computes
    `rowOffset` after it, uses the B/A/C/D edge-neighbour order with a shared
    `goto subdivide` label from each `0xff` neighbour, the `G/H/E/F` corner
    order, and four symmetric recursive child calls in both the leaf and
    `0xfe` branches. VC6 tail-recursion elimination and exit-block duplication
    then produce the reference loop tail, header reload and two epilogues.
  - `BuildPatch` (`0x10004220`) writes triangles through an incrementing
    `NSEA_TRI * triangle` (`triangle->vertexA/vertexB/vertexC/texture` + `++triangle`) with direct `m_material`
    stores, in the reference's interior/top/right/bottom/left band order.
    `NSEA_VERTEX` now carries `CVECTOR pos` / `CVECTOR normal` members
    (offsets +0x00/+0x0c, same 0x28-byte layout), which reproduces the
    reference skirt vertex copies: `CVECTOR pos = src->pos`,
    `dir = MakeVec(pos.x - cam.x, 0.0f, pos.z - cam.z)`,
    `scaled = dir / length * 10000.0f`, `dst->pos = MakeVec(...)`,
    `dst->normal = MakeVec(0,1,0)` for all four skirts. The interior quad
    test uses the reference's odd-parity branch first, and the top skirt
    evaluates the squared terms in the reference order
    `dir.z^2 + dir.y^2 + dir.x^2`. Result: **26.91%** (up from 16.69%).
    Remaining residue: our frame is `0x80` vs `0x74` (the local
    originX/originZ/cells slots and the remaining band/skirt int locals pack into
    three extra lower slots and shift pointer/spill homes; the reference
    stores the shifted arguments in the dead argument homes); `dir.y` is
    constant-folded instead of the reference's hoisted zero stack slot, and
    the remaining band/skirt register-spill tie-breaks differ. All bands,
    skirts, constants and calls are present.
  - `AddColumnCorrection` uses typed pointer walks over `m_lods` grid arrays
    (`gridBase += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *)`,
    `gridLevel += (sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *)) - 1`), a
    `NSEA_VERTEX * vertex` walking rows with `stride = cells * 4 + 2`, and stores
    the pre-multiplied slopes (`height/nx/nz` plus `dh/dnx/dnz`) across the factor
    sub-rows. The direct row pass indexes `grid[...]` inline (no explicit
    `col`/`cell` locals) in a `for` loop; the interpolated pass keeps the grid
    row pointers and inlines `(startX & mask)` in the row loop. Result:
    **74.94%** (up from 23.50%).
  - `AddCornerVertex` matches exactly (100.00%): typed grid-array pointer walk
    (`gridLevel = &m_lods[0].m_grids[lod]`, layer `m_lods` offset `0x30`, grid
    pointer slot `0x2c`), per-branch `dim`/`shift`/`xs`/`zs`/`mask` order,
    height temporary before the `pos.y` update, and duplicated branch update
    blocks reproduce the reference prologue, register homes (`this=ebx`,
    `layer=ebp`, `x=esi`, `vert=eax`) and 293-byte body.
  - `FFT1D` uses the reference's inline complex-arithmetic shape: `FFTMul`,
    `FFTSub` and `FFTAdd` return `NSEA_COMPLEX` values, the butterfly copies
    the result fields back to the cell (`secondCell`/`firstCell`), and the first loop is an
    indexed `grid[i*stride]` induction (`pData`/`pj`). This reproduces the
    reference's eight-byte staging temporaries on the four butterfly updates.
    Result: **31.31%** (up from 23.30%).
  - `NSEA_LOD::Update` uses running `specRow`/`gridRow`/`cell` pointers in the
    phase loop, typed quadrant pointer inductions for the downsample copy, and
    a direct `m_grids[lvl]` FFT2D loop. Result: **25.66%** under `/Ow` (the
    reference module flags; was 23.95% without `/Ow`).
  - `NeighborA-H` use explicit `x`/`y`/`level` mutation and `byte` child
    locals returning `(a == b) ? a : 0xff`; all eight are instruction-exact.
    `NeighborBottomRight` and `NeighborTopLeft` write the independent parent
    walk as `x >>= 1; y >>= 1;`, which makes VC6 assign the reference `y`/`x`
    registers (`esi`/`edx`).
  - `m_cam` is a `CVECTOR`, and `TestPoint` tests `((point - m_cam) | m_planes[i])
    > 0.0f` with the inline `CVECTOR` operators; the by-value subtraction
    temporaries keep `/Og` from CSE-ing the diffs across the five plane tests
    and reproduce the reference x87 `fxch` schedule exactly.
    `TestBox` accumulates `cornerFlags`/`all` across the eight
    `TestPoint(MakeVec(...))` calls. `TestBox` and `UpdateLodLevels` take two
    `CVECTOR` values and `m_origin` is a `CVECTOR`; this reproduces the
    reference call ABI and x87 schedules (`TestBox` 98.77%, `UpdateLodLevels`
    98.52%).
  - `BuildQuadtree` is a natural four-child recursion (`x <<= 1; y <<= 1;
    ++level;` then four `BuildQuadtree` calls); VC6 tail-recursion elimination
    turns the fourth child into the loop. The `CVECTOR` min/max expressions and
    the tail elimination reproduce the reference body exactly (100.00%).
  - `NSEA::~NSEA` uses a one-past-end `NSEA_LOD *` walk (`--lod` before each
    iteration) with an index-decrement inner grid loop; `NSEA::Init`
    decrements its counter before advancing `NSEA_LOD *`; both are
    instruction-exact.
  - `CalcDistanceFactor` uses the reference prefix shape: a `CVECTOR`
    constructor for the camera-relative vector, a copy for `Mat3MulVec`, and a
    local `CVECTOR projectedPoint` receiving the return value. Projections reuse the dead
    `local.x`/`local.y` slots, and `denom`/`invDenomSq` stay in the x87 stack
    across the four inverse-dot expressions. `GenerateSpectrum` keeps the pair of normalized wind
    direction components in a 2-float `NSEA_DIR2` local, computes the grid
    coordinates as `double`, fills the spectrum through an element pointer
    `spectrum` (`j * m_size + i`) and zeroes `m_spectrum[0]` through a local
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
- `build_debug_vc6.py --target nsea`: `.text 0x8c82 bytes on both sides`.

## Residues (remaining compiler tie-breaks)

Every reference body, call, field store, constant and branch is present in the
rows below; the remaining differences are VC6 register/stack allocation,
loop-pointer vs index addressing, x87 scheduling, or CSE decisions.

| address | row | function | observed difference |
|---|---:|---|---|
| 0x10004220 | 26.91 | `NSEA::BuildPatch` | Large function; `NSEA_VERTEX` uses `CVECTOR pos`/`normal`, the four skirts build `dir` with `MakeVec(pos.x - cam.x, 0.0f, pos.z - cam.z)` and the top skirt uses the reference `dir.z^2 + dir.y^2 + dir.x^2` term order; the interior quad parity branch is odd-first. Remaining: frame `0x80` vs `0x74` (x0/z0/cells occupy stack slots instead of dead argument homes, adding lower slots and shifting spills), `dir.y` constant-folding vs the hoisted zero stack slot, and triangle-band/skirt register-spill tie-breaks. All triangle bands, skirts, counts and `ColorizeVertices`/`v13` calls match. |
| 0x100038b0 | 63.70 | `NSEA::AddRowCorrection` | Shared `grid`/`col` locals, the `for` init pass, `if`-guarded direct `while` pass, inline `grid[...]` interpolation and inline end-node updates match the reference's frame size (`0x30`), stack slots from `0x18` onward, `this=ebx`, `lod=esi` and free `ebp`. Remaining residue is the VC6 register tie-break swapping the loop-carried `x`/`layer` homes (`x=edi`, `layer=edx` vs the reference `x=edx`, `layer=edi`) and the resulting `this`/`inv` slot swap (`0x10`/`0x14`) plus direct-loop schedule (grid in stack vs reference `ebp`, mask/endX register rotation). Same masks, interpolation, gradients, inner factor loop and end-node updates. |
| 0x100053e0 | 31.31 | `FFT1D` | Complex multiply/subtract/add helpers and field-copy updates reproduce the four eight-byte update staging temporaries; sharing function-scoped `heightProduct`/`normalProduct` with the bit-reversal swap materializes two more complex slots, and `angle *= 0.5` (double literal) reproduces the reference qword multiply. Remaining: reference has nine complex slots and ten local dwords in a `0x70` frame vs our eight slots/two fewer dwords in `0x60`, keeps `sampleCount` in `EBX`/`pData` in `EBP` with `grid` spilled (ours keeps `grid` in `EBP` and spills `sampleCount`), and uses `+4`-biased `pA`/`pB` pointers with separate induction pointers; VC6 x87 scheduling/register allocation differs in the inner butterfly and twiddle. |
| 0x10003b10 | 74.94 | `NSEA::AddColumnCorrection` | Prologue, init loop, direct row pass, outer slots, interpolated setup and outer update now match the reference: one shared `grid` pointer is assigned in the direct/interpolated branches, the branch locals use the reference-favouring declaration order, the row loop is `while (row < endZ)` with `nextRowCell` at `row + 1`, and the slope update order is `height`, `nx`, `nz`. Remaining difference is the register/stack tie-break in the interpolated loop: the reference reloads `grid` into `EDI` and spills `endZ`/`row`/slope cells (`dh` reuses `0x10`, `row` `0x38`, `endZ` `0x3c`), while our build keeps `endZ` in `EDI`, `grid` at `0x10` and `dh` at `0x30`; the direct loop also schedules `inc esi` after the FP stores instead of before them. All operations, calls, branches, masks and slopes are present. |
| 0x10005700 | 25.66 | `NSEA_LOD::Update` | All phase-loop operations, FFT levels and downsample quadrants are present. The source now keeps `negC`/`negR` assigned after the height stores, declares `ky` before `kx`, and stores `normal.im` before `normal.re`; together with the indexed phase rows and four top/bottom downsample row starts this raises the row from 24.45% to 25.66% (`93.72%` module accuracy). Remaining difference is wholesale VC6 register/stack-slot allocation and x87 spill scheduling: the reference frame is `0x78` (27 local slots, `kx`/`cosine` spilled to `[esp+0x80]`/`[esp+0x74]`, and its `neg` flag survives across the FPU height math) while our frame is `0x50` (20 slots, fewer FPU spills and a different `this`/`size`/column register assignment, plus phase-2 copy pointers held in different registers/stack slots). The same compiler pass and flags (`/Od /Og /Oi /Ot /Ob1 /Oy /Gs /Gy /Ow`) canonicalise expression operand order, and phase-2 source variants that match more opcodes (`direct_indexed*`, pointer accumulators, explicit 8-offset rows) lose exact instruction/operand matches; kept the clean indexed form that gives the best measured matching. |
| 0x10001ad0 | 37.24 | `NSEA::UpdateTransform` | Camera fields are written through a local `CVECTOR &` (reference prologue direct register stores and `[ebx+1a0]`/`[ebx+1a8]` reads), the origin delta uses `CVECTOR operator-`, `m_inv` writes follow the reference store order (`0,1,2,4,3,5,7,6,8`), and `invDet` scaling is the clean 9-element loop (keeps the cofactors stored and `invDet` in x87). Remaining residue: reference unrolls the scaling with `fld st; fmul [ebx+off]; fstp`, while the loop uses pointer-addressed `[eax]`; frame packing still shifts `mscale`/`rotCopy` (and lacks the reference's separate origin-output temporary), and minor x87/register schedule ties remain. All matrix/plane/inverse math matches. |
| 0x10003320 | 31.08 | `NSEA::FillPatchVertices` | Same base-grid layer loop, pointer walks over `m_lods[].m_grids[]` (`gridBase`/`gridLevel`), do-while loops driven by `cellCount`, 4-quadrant interpolation, right/bottom edges and direct branch. Remaining differences are local stack-slot assignment (`/Od /Og` frame packing) and preserved-register allocation (`this`/`cells`/`layer`), which reorder the init loop, direct-grid copy and x87 right-edge update. |
| 0x100021b0 | 79.83 | `NSEA::CalcDistanceFactor` | Prefix (constructor-built `local`, `Mat3MulVec` copy `in`, local result `projectedPoint`), projection stores in the dead `local.x`/`local.y` slots, `denom`/`invDenomSq` x87 retention, frame `0x20`, and the four inverse-dot instruction streams now match the reference in the same arithmetic order. Remaining residue: VC6 spills `invW` (`fstp [esp+0x28]` then reloads) instead of keeping the third long-lived value in x87; its CSE reuses the dot product across `jacobian00`/`jacobian01` (and `jacobian10`/`jacobian11`), while the reference rematerializes it, which also shifts the later `fld st(N)`/`fsubp` stack indices. `double invDenomSq` reproduces the reference `fdivr dword` + x87 retention (no qword ops); casts/grouping variants that broke CSE moved the first dot multiply to double-form codegen or added qword spills. |
| 0x10003ed0 | 99.02 | `NSEA::ColorizeVertices` | All 711 bytes and 202/204 matched rows align; only the `color.Copy(&specularColor)` call-setup schedule differs: we hoist `lea ecx, [esp+0x60]` before the `specularColor.z` store/push while the reference emits `lea ecx, [esp+0x64]` after `push &specularColor`. The vector helper results (`*Vec3Div(&divTmp, ...)`, `*Vec3Set(&setTmp, ...)`), `CVECTOR` operators (`~`, `/`, `|`, scalar `*`/`+`), repeated `1.0f - reflectance` products and loop-bound re-evaluation are instruction-identical. Re-checked against the VC6 C2 scheduler and compiler sources: the P5 default and P6 (`/G6`) models both sink the `specularColor.z` store past the push; by-value `Vec3Set`/`Vec3Div`, pointer/reference/void `Copy` signatures, constructor and inline-helper forms, casts, declaration/statement-order permutations, and alias/optimization flag variants either compile to the same schedule or change other bytes. |
| 0x10002370 | 98.52 | `NSEA::UpdateLodLevels` | Four `CalcDistanceFactor` calls and min/max/log2 math match with `CVECTOR` arguments. Remaining: after the first call the reference loads `max.x`/`min.z` into `ecx`/`edx` before storing `minFactor`/`maxFactor`; ours stores the x87 results first. Re-checked against the C2 scheduler (`schedule_instructions`/`sched_list_schedule`) and the front-end IL (`MakeVec` inline expansion): declaration/initializer/assignment-order permutations, `CVECTOR` construction, inline helper forms and MakeVec field-order/parameter-order variants either keep the same order or change other bytes; a clean source form does not flip the two loads. |
| 0x100026c0 | 98.77 | `NSEA::TestBox` | `CVECTOR` arguments and all eight corner calls match. Remaining: the reference emits `mov esi,eax; mov ebx,eax` and masks `esi` before the second call; ours emits `mov ebx,eax`, then `mov esi,ebx; and esi,0xff` at the first corner. `/FAs` attributes ours to the first `all &= corner` line, consistent with the decompiled VC6 C2 `decide_tree_substitution`/`build_nary_expression_tree` substituting a single-use unary conversion (op 0x15f) into that use. Preventing substitution with a real `cornerFlags` definition before the use (swapping `cornerFlags |= corner` before `all &= corner`) moves the mask before the call, but emits the OR accumulator copy from `esi` and the OR before the AND, so it does not reproduce the reference bytes; a dead barrier (`if (all == all)`) likewise emits `mov esi,ebx` instead of `mov esi,eax`. Re-checked flags (`/Ot`, `/Oa`, `/G5`, `/G6`, `/Ow`), local types, declaration order, inline helpers and cast spelling: all canonicalize to the same two instructions. Kept clean source instead of adding an artificial barrier. |

- `NSEA::NSEA` is the report's aligned row (effective 100.00%; raw instruction diff is the `esi`/`edi` register swap from the inlined helper). The inlined `NSEA_MID` helper
  declares `i`, `grid`, `dim` and advances `i`/`grid` before `dim >>= 1`; the
  height-map loop caches `gridSize = m_gridSize` in `ebp`, spills `buffer` to
  the shared local slot, and keeps the early dead `offset = 0` initializer
  (C2 removes the first store but the IL reference orders the live ranges so
  the pointer sum stays `add edx, edi` instead of `lea eax, [edi+edx]`).

Rows at 100.00% include all `a_base` methods, `GAME_ENTITY`/`Entity` stubs,
`CreateEntity`, `Mat3MulVec`/`Mat3MulMat`/`Mat3Scale`,
`Vec3Set`, `Vec3Div`, `NSEA_MID` stubs, `NSEA::NSEA`, `NSEA::Init`,
`NSEA::f4`/`Realize`/`ProcessMessage`/`GetHeight`, `TestPoint`,
`NSEA::GeneratePatch`, `NSEA::~NSEA`, all eight `Neighbor*` methods,
`NSEA_LOD::GenerateSpectrum`, `NSEA_COMPLEX::Copy`, `CVECTOR::Copy`,
`NSEA_LOD::UpdateBounds`, `FFT2D`, `NormalRandom`, and all 4 vtables.

## Removed blocker: ``NSEA_MID::`vftable'`` is 100%

The first-pass vtable blocker (slot 0 not folding onto `Entity::scalar deleting
destructor`) is resolved by the helper architecture: `NSEA.h` is parsed at the
default inline depth, `NSEA_MID()` calls the free inline helper
`NSEA_InitLods(m_lods)` declared in `NSEA.h` and defined in `b_nsea.cpp` under
a scoped `#pragma inline_depth(1)` / `#pragma inline_depth()`. That helper
keeps the array iterator calls (`??_H`/`??_I`) out-of-line in `NSEA::NSEA`
without limiting the inline depth of the `NSEA_MID` class body, so the implicit
`NSEA_MID` scalar deleting destructor folds onto `Entity`/`GAME_ENTITY` and
`NSEA_MID::vftable` reaches 100%.

- All `NSEA_VEC3` values, globals and helper signatures use the original
  common `CVECTOR` (`COMMON_H/cvector.h`); `MakeVec` returns `CVECTOR`, and
  `Copy` is the shared `CVECTOR::Copy` member (still the same module body).

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **2** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 2

Changed rows: `0x10008afe` ___crtGetStringTypeA, `0x10008c47` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Array-offset cleanup H4 (2026-12-30)

- A22 (`FillPatchVertices`, `AddRowCorrection`, `AddColumnCorrection`,
  `AddCornerVertex`, `b_nsea.cpp`): replacing the `gridBase`/`gridLevel` pointer walk with
  direct `m_lods[layer].m_grids[level]` dropped all four rows below baseline
  (FillPatchVertices 0.310766 -> 0.310268, AddRowCorrection 0.637037 -> 0.545906,
  AddColumnCorrection 0.749403 -> 0.464455, AddCornerVertex 1.0 -> 0.507614); a typed
  `NSEA_LOD *lodPtr = m_lods; ++lodPtr` candidate also dropped
  (0.291759 / 0.579208 / 0.472554 / 0.505155). Both clean forms changed VC6 register
  allocation/induction code. Reverted to the reference pointer walk to keep the
  zero-drop requirement; residue is the `sizeof(NSEA_LOD)/sizeof(NSEA_GRID_CELL *)`
  offset walk itself. Build: nsea analysis rebuilt; reccmp --nolib all rows unchanged
  vs baseline-batchH.
- Batch P3 re-attempted A22 clean indexing: replacing `AddCornerVertex`'s
  `gridBase`/`gridLevel` walk with `m_lods[layer].m_grids[level]` / `m_lods[layer].m_grids[0]`
  gave 1.0 -> 0.507614 at `0x10003da0` with the reference pointer stride/registers gone
  (the H4 direct-index and `NSEA_LOD *` variants already dropped all four rows:
  0.310268 / 0.545906 / 0.464455 / 0.507614 and 0.291759 / 0.579208 / 0.472554 /
  0.505155). Reverted to the baseline `sizeof(NSEA_LOD)/sizeof(NSEA_GRID_CELL *)`
  typed pointer walk; no clean zero-drop form found, residue stays documented.
  nsea report rebuilt to baseline H6 (all rows unchanged vs baseline-batchH6).

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `NSEA.h`, `b_nsea.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (nsea)

- Tree state: branch `main`, HEAD `16d1b3ce`; only nsea source, `notes/nsea.md` and `docs/style-rules-audit.md` changed for this batch.
- Scanner: `python tools\recon\style_rules_scan.py --module nsea --include-exempt --json %TEMP%\opencode\style-audit-trial-nsea.json` (full before/after snapshots in `%TEMP%\opencode\style-audit-before-nsea.json` and `%TEMP%\opencode\style-audit-after-nsea.json`).
- Summary: before candidate=62, likely_exempt=112, approved_exception=0 (rules 1=4, 5=5, 6=39, 7=6, 8=8); after candidate=17, likely_exempt=112, approved_exception=0 (rules 5=5, 6=3, 7=1, 8=8).

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 4 | 4 | fixed: grouped quotient `(sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *)) - 1` in `FillPatchVertices`/`AddRowCorrection`/`AddColumnCorrection`/`AddCornerVertex`; `sizeof(T *) - 1` was a scanner cast false positive | `b_nsea.cpp:1003,1106,1194,1239`; 0 row diffs vs baseline |
| 2 dummy/volatile | 0 | 0 | none | - |
| 3 cast chains | 0 | 0 | none | - |
| 4 asm/intrinsics | 0 | 0 | none | - |
| 5 goto | 5 | 5 | exception: `GeneratePatch` shared `goto subdivide` (`b_nsea.cpp:644,656,668,680`) and `subdivide:` (`:739`); structured `bool subdivide` retest dropped 100.00 -> 97.43 (module 93.72 -> 93.69) | `ref/rea/ida/nsea/asm/10002F40.asm`, `notes/nsea.md:79-85` |
| 6 names | 39 | 39 | fixed 36: 31 numbered names + 5 single-letter names (`NSEA_TRI::vertexA/B/C`, `point`, `originX/originZ`, `originBlockSpan`, `logTwo`, `innerBandCount`, `normal`, `radiusSquared`, `oppositeCos/Sin`, grid left/right/edge and row cell locals); exception 3: conventional matrix/UV names `NSEA_MAT3::m`, `NSEA_VERTEX::u/v` | layout/codegen unchanged; 0 row diffs |
| 7 byte-walking | 6 | 6 | fixed 5: 3 `vertex += 2` -> `NSEA_CORRECTION_VERTEX_STRIDE` (`1017,1044,1088`), `vertex -= cells` (`961`), `++col` (`c_noise.cpp:198`); exception 1: `cells + rowLen * 2` scanner false positive (`1441`) | `NSEA.h:18`, `ref/rea/ida/nsea/asm/100056B0.asm` |
| 8 magic/capacity | 8 | 8 | exception: 8 structural `sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *)` pointer-walk strides (`1002,1003,1106,1108,1194,1196,1239,1241`) | `notes/nsea.md:239-259` H4/P3; direct-index/`NSEA_LOD *` rewrites regressed all four rows |

- Retained exceptions (with justification and AGENTS/notes/ref link):
  - Rule 5: `GeneratePatch` shared `goto subdivide` from the four `0xff` neighbour checks and `subdivide:` label. Reference `0x10002f40` matches exactly at 100.00%; a clean structured `bool subdivide` rewrite retested in this batch dropped the row 100.00% -> 97.43% and module accuracy 93.72% -> 93.69%. Reference-matching jump structure kept.
  - Rule 6: `NSEA_MAT3::m` and `NSEA_VERTEX::u/v` are conventional matrix/UV field names in fixed geometry layouts, same class as documented §8.1/§8.3 exceptions; `NSEA_TRI::a/b/c` were renamed to `vertexA/B/C`.
  - Rule 7: `b_nsea.cpp:1441` `innerVertex = cells + rowLen * 2` is a vertex index for a triangle band, not a pointer/byte stride; scanner treats `(cells + 1) * cells` at `:1742` as a pointer declaration. Expression kept unchanged for reference codegen.
  - Rule 8: 8 structural `NSEA_LOD` grid-pointer walk strides; direct `m_lods[layer].m_grids[level]` and `NSEA_LOD *` rewrites previously dropped all four rows (`notes/nsea.md:239-259`); the quotient parentheses remove the rule-1 false positive without code change.
- New constant: `NSEA_CORRECTION_VERTEX_STRIDE 2` (`NSEA.h:18`, decimal UPPER_SNAKE) used for the every-second-vertex lattice step in `AddRowCorrection`.
- Renames: `NSEA_TRI::vertexA/vertexB/vertexC`; `CalcDistanceFactor(CVECTOR point)`; `FillPatchVertices(originX, originZ)`; `BuildPatch` `originX/originZ`, `innerBandCount`; `UpdateTransform` `originBlockSpan`; `UpdateLodLevels` `logTwo`; `ColorizeVertices` `normal`; `FillPatchVertices` `left*/right*` and `edge*` grid locals; `AddColumnCorrection` `rowCell/nextRowCell`; `c_noise.cpp` `radiusSquared`, `oppositeCos/oppositeSin`; `FFT2D` `++col`.
- Original-engine bug references (`docs/original-engine-bugs.md`): existing nsea entries #128/#129 and review entry #444 preserved; no new original-engine bug identified by this style-only batch.
- GOG patches (`docs/gog-binary-patches.md`): unchanged.
- Cross-module checks (COMMON_H/extern vs definition/shared constants): `NSEA.h` has 0 external includes; only nsea sources were rebuilt; no COMMON_H or other module changes.
- Mandatory checks after edits:
  - build.ps1: nsea accepted + analysis built with `pwsh 7`.
  - build_debug_vc6.py: `--target nsea --skip-build` parity `.text 0x8c82` bytes on both sides.
  - reccmp --nolib Accuracy/Progress: nsea 69/69 implemented, all 73 report rows equal to baseline (93.72% / 93.72%, 0 row diffs); overall 4632/4632, 99.361729%.
  - datacmp: 5 variables, 0 issues; verexp: empty; reccmp-vtable: 4/100%; annotations_lint --strict: clean; git diff --check: clean.
  - regress.py: no drops (row-by-row JSON comparison 0 diffs).
  - update_html.py --include-exact nsea: regenerated `nsea.html`, `nsea_full.html`, `nsea.json`, `nsea_full.json`, `index.html`; all 210 canonical JSON reports match `baseline-style-audit` semantically (0 row/matching/diff differences ignoring timestamp/source), other 208 canonical JSON untouched.
  - scanner after: `%TEMP%\opencode\style-audit-after-nsea.json` nsea candidate=17 (all documented above), likely_exempt=112, approved_exception=0; total candidate=944.
  - pytest: 177 passed.
- Open questions/residues: rule 5 reference block layout in `GeneratePatch` and structural `NSEA_LOD` pointer-walk strides are documented compiler tie-breaks; no open questions.

## Review R-017 static closure (2027-01-01)

- `B12-7` (`BuildPatch` capacity 8704) is not an overflow: `BuildQuadtree` leaf/clamp conditions bound `cells` to `{2,4,8,16,32,64}`; exhaustive enumeration of border/side flag combinations gives a maximum of **8704 triangles** (`cells=64, flags=0xF000`) and **4485 vertices** (`65^2 + 4*65`), exactly `NSEA_MESH_TRIANGLE_COUNT`/`NSEA_MESH_VERTEX_COUNT` (`NSEA.h:25-26`). The earlier 8954 estimate was an overcount. See `reviews/R017-suspicions.md` §6.

## Original bug fixes (2027-01-02)

- #128: added `leftNormalZStep` computation from the Z normal difference and use it for the leftNormalZ interpolation instead of the X derivative.
- #129: NSEA destructor now deletes `m_mesh.m_vertices` and `m_mesh.m_triangles` and clears the pointers.
- #444: NSEA::Realize checks api/service and GetCamera(0) before dereferencing the view.
- #523: UpdateTransform checks for zero/NaN determinant and zeroes m_inv instead of dividing 1.0 by it.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
