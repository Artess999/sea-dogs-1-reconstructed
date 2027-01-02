# shelf - procedural shelf terrain entity

Status: **IN PROGRESS** (2027-01-01). First pass complete over
the working-tree rework on top of `bdffee9`; the exact rows that are closed are
committed, while `SHELF::Realize` remains below the 93-99% module bar. Current
committed form is the best measured variant: **Accuracy 93.348680% / Progress
93.348680%**, `SHELF::Realize` **43.2203%**, `GenerateHeights` **70.3125%**;
the constructor and destructor are exact at 100.00. Original-engine bug
recorded: #445 (`SHELF::Realize` unchecked `GetCamera(0)`, behavior
preserved).

## Current numbers (base build `/O2` + target `/Ob2`)

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **93.348680%**, Progress **93.348680%**, Implemented **13/13** |
| exact rows | 11/13 exact; open rows: `SHELF::Realize` **43.22**, `GenerateHeights` **70.31** |
| `datacmp --all --verbose` | **2 variables, 0 issues**: `g_zero` MATCH, `g_height` MATCH |
| `verexp` | empty (exit 0) |
| `vtable` | **2 tables, 100%**: SHELF 9 slots at `0x10007098`, Entity 9 slots at `0x100070bc` |
| `build_debug_vc6.py` | `.text 0x52c2 bytes on both sides` |
| `.text` | ref **`0x53b2`**, accepted/analysis **`0x52c2`** (-0xf0) |
| `.rdata` | ref **`0x88b`**, accepted **`0x88b`** (equal), analysis `0x8ab` (+0x20 debug dir) |
| `.data` | ref/accepted/analysis **`0xd40`** (equal); literals `shelf.tf`/`ISLAND` in reference order/bytes |
| `.reloc` | ref **`0x5a8`**, ours **`0x5ac`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472, `CL` 12.00.8168, `LINK` 6.00.8447) + RTM `VC98\LIB`, `/ML /GX-`; 1 module TU (`0x0b/8447` x1); target flag **`/Ob2`** added to default `/O2`; Rich `COMPILER-MATCH` (38/1/40/3/1/10/3) |
| PE audit | module range `0x10001000..0x1000230f` clean; `blindspots`: 0 strong structure-only starts, gap-unexplained 1 (0 non-padding); `structure_audit`: no code/unclassified span or strong start in module range; first audit span is CRT `0x10004317` |

## Current source form (working tree)

- **`SHELF::SHELF` 62.14 -> 100.00.** The smoothing loop caches
  `byte *p = g_height;` and uses `((x) & 0xFF)` masks on all four corners
  (reference uses a local base pointer and masked indices). Exact
  instructions/frame match; `.data`/`.rdata` unaffected.
- **`SHELF::Realize` 37.60 -> 40.10 -> 43.22.** Current CVECTOR form:
  * `SHELF_VIEW` has `CVECTOR pos` at +0x18; Realize copies the 12-byte struct
    `cameraPos = cameraView->pos` and uses `.x/.y/.z`.
  * `MakeEdgeVertex` keeps `CVECTOR` locals and explicit component math for the
    projected vertex (`normal.x * 1000.0f + offset.x`, etc.), avoiding the
    `CVECTOR` operator-constructor temporaries; `u`/`v` use `m_uvScale`.
    Assigning `projectedPos.z`, `.y`, `.x` in that order (same values, compiler
    scheduling tie-break) raised the row from 40.10 to 41.21; ordering the
    helper's independent blocks did not otherwise change the result.
  * One shared `vertexStride = m_gridCells + 1` spans terrain, triangle and
    skirt code; `halfCells` is declared before `vertexStride` (this positive
    declaration-order tie-break raised the row from 39.76 to 40.10).
  * Terrain builds `CVECTOR worldPos(worldX, (float)(-(height * 0.005 + 0.2)),
    worldZ)` and copies it into `vertex->pos`; the constructor form raised
    Realize from 42.74 to 43.22 while keeping the same values.
  * Triangle split loop uses `diagonalFlip`/`vertexIndex`/`otherIndex` and
    shared `stride`; skirt strips use incremental indices and inlined
    `MakeEdgeVertex` copies. The billboard declares all four signed offsets
    together (41.21 -> 41.53) and computes `billboardAngle`/`cosAngle`/
    `sinAngle` before initialising `billboardFaces` (41.53 -> 41.89);
    bottom-strip locals are declared `innerIndex`, `outerIndex`,
    `trailingIndex` (41.89 -> 42.74). All are pure declaration/assignment-order
    tie-breaks with identical runtime values and no byte patches.
  * `islandRadiusSq` is uninitialized until the island branch; fog colour uses
    `(int)((float)exp(fog) * 255.0f)` with `.rdata` constants matching the
    reference (`255.0f`, `-0.8f`, double `10.0`, double `1.0`, `-0.001f`,
    double `0.2/0.005`, `1000/-1000/250`).
  * REA IDA pseudocode/asm and the full reference listing confirm the current
    logic is functionally identical: billboard fallback, camera/transform,
    island radius test, terrain vertex/colour loop, triangle split, four edge
    loops and four strip loops, then `SERVICE::DrawMesh(&m_mesh)`.
- **`GenerateHeights` 12.09 -> 70.31.** Rewritten with explicit `a`/`b` byte
  temporaries, four flat midpoint blocks, `unsigned char *p = &g_height[...]`
  for the centre block, `((a + b) >> 1)` average, clamped to 1..255, and four
  recursive calls that VC6 compiles into 3 calls + a tail loop. Same 7 calls
  (4 `_rand`, 3 self), 15 conditional jumps + 5 `jmp` (20 total), frame 0x40
  on both sides, 256 instructions on both sides; the centre test now matches
  the reference `mov dl; add; test dl,dl` form. The remaining difference is
  the compiler register/schedule assignment in the four midpoint blocks.
- **Destructor** 91.30 -> 100.00. The reference hoists `mov eax, [g_height]`
  and `push eax` before the first vptr store (assume-no-aliasing scheduling).
  Wrapping the `SHELF.h` include in `#pragma optimize("a", on)` /
  `#pragma optimize("a", off)` (in `SHELF.cpp`) applies that scheduling to the
  inline destructor only and leaves every other module function unchanged.

## Experiments recorded (all reverted unless noted)

### Flag and pragma probes

Historical sweep on the earlier rework (before the current Realize/GenerateHeights
source fixes, so absolute numbers differ; kept for the flag/pragma decision):

| flags (over default `/O2`) | Acc | Realize | Gen | ctor | dtor | .text | .rdata |
|---|---:|---:|---:|---:|---:|---:|---:|
| `[]` (no `/Ob2`) | 84.15 | 33.76 | 68.88 | 100 | 91.30 | 53c2 | 88b |
| **`/Ob2`** | **91.84** | **33.76** | **68.88** | **100** | **91.30** | **53b2** | **88b** |
| `/Ob1` | 84.15 | 33.76 | 68.88 | 100 | 91.30 | 53c2 | 88b |
| `/Ox` | 84.15 | 33.76 | 68.88 | 100 | 91.30 | 53c2 | 88b |
| `/Ox /Ob2` | 91.84 | 33.76 | 68.88 | 100 | 91.30 | 53b2 | 88b |
| `/Ow` | 82.57 | 42.36 | 31.10 | 100 | 100 | 5372 | 88b |
| `/Ob2 /Ow` | 90.27 | 42.36 | 31.10 | 100 | 100 | 5362 | 88b |
| `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy` | 91.84 | 33.76 | 68.88 | 100 | 91.30 | 53b2 | 88b |
| `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy` | 84.15 | 33.76 | 68.88 | 100 | 91.30 | 53c2 | 88b |
| `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` | 90.27 | 42.36 | 31.10 | 100 | 100 | 5362 | 88b |
| `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` | 82.57 | 42.36 | 31.10 | 100 | 100 | 5372 | 88b |
| `/O1` / `/O1 /Ob2` | 43.86 / 45.00 | 11.80 | 6.56 | 28.84 | 41.18 | 7112 | 9eb |
| `/Os` / `/Os /Ob2` | 49.16 / 50.20 | 12.59 | 6.56 | 35.51 | 41.18 | 6cb2 | 99b |
| `/Ob2 /G3`, `/G4`, `/G5` | 91.84 | 33.76 | 68.88 | 100 | 91.30 | 53b2 | 88b |
| `/Ob2 /G6` | 87.79 | 33.41 | 57.81 | 89.62 | 91.30 | 53b2 | 88b |
| `/Ob2 /Oa` | 84.46 | 36.94 | 31.10 | 76.19 | 100 | 5362 | 88b |
| `/Ob2 /Op` | 83.17 | 12.56 | 68.88 | 100 | 91.30 | 7722 | 9db |
| `/Ob2 /Oh`, `/Gf`, `/Gs /Gy`, `/Gs- /Gy-` | 91.84 | 33.76 | 68.88 | 100 | 91.30 | 53b2 | 88b |

Earlier-form checks (historical; current form is 93.348680% / Realize 43.22% /
GenerateHeights 70.31%): `/O2 /Ob2` gave 92.56 in that earlier sweep; adding
`/Zi`, `/Z7`, `/Zd`, `/Og`, `/Oi`, `/Ot`, `/Oy`, `/Ob1`, `/Ob0`, `/Gs`,
`/Gy`, `/Gf`, `/GA`, `/GD`, `/GE`, `/Gm`, `/GR`, `/GR-`, `/J`, `/vmb`,
`/Zp1/2/4/8`, `/Gd`, `/Gr`, `/Gv`, `/Gz`, `/G3/4/5` leaves the isolated
GenerateHeights listing unchanged; `/Ow`/`/Oa` lowers it to 252 instructions;
`/G6` gives 257 instructions; `/O1`/`/Od`/`/Os` are much worse; `/Oy-` gives
261 instructions. Pragma probes: file-wide
`#pragma optimize("w", on)` around the class drops Init/Realize/GenerateHeights
(Acc 85.09); pragma around only the destructor or the Realize function has no
effect on the open rows (VC6 ignores/does not apply it as intended in these
placements); out-of-line destructor is reverted as noted above.

### GenerateHeights isolated harness

Built in `C:\Users\Artem\AppData\Local\Temp\opencode\shelf` with the same
`/ML /O2 /GX- /FD /Ob2` flags and compared to `0x10001fd0` (256 instructions).
All of the following source forms either collapse to the same default listing
(hash `1beb528f`, 256 instructions, 163/256 canonical matches, `v` in `eax`,
load `b` before `imul`) or get longer/worse: swapped `+` operands, explicit
`noise`/`avg`/`r` locals, `v` at function scope, `long v`, `char`/`int`
temporaries, casts, unsigned shift, `(a + b) / 2`, parenthesization variants,
inline helpers for the whole midpoint / clamp only / noise only, `byte`
typedef, combined or separate declarations, `register`, ternary and
separate-`if` clamp forms, pointer forms, direct `g_height[...]` expressions
in the value expression, declaration/scope reordering, and hybrid
C1/C1XX/C2 toolchain combinations. The reference schedule (`v` in `ecx`,
`imul` before loading `b`, `mov ecx,eax` after `shl`) was not reached.

### SHELF::Realize structural variants

The table below is the earlier variant sweep (historical; the current
baseline is Accuracy 93.348680%, `SHELF::Realize` 43.22%, `GenerateHeights`
70.31%):

| variant | Accuracy | SHELF::Realize | GenerateHeights |
|---|---:|---:|---:|
| **earlier baseline** | **92.50** | **40.93** | **70.31** |
| triangle `rowBase` accumulator + direct repeated expressions | 92.16 | 36.43 | 70.31 |
| t3 `src = srcNext; srcNext += stride;` | 92.02 | 34.69 | 70.31 |
| triangle + t3 | 92.09 | 35.51 | 70.31 |
| helper order `(dx,dy,color,dz)` / combined with triangle | 92.56 / 92.16 | 41.72 / 36.43 | 70.31 |

Normalized-region comparisons showed local shapes that looked closer (e.g.
triangle 0.63 -> 0.79 normalized, t3 0.56 -> 0.60, helper 60/66 normalized)
but the global register/stack coloring and therefore actual reccmp row fell,
so none of them were kept. Other tried source forms (all reverted): vector
operators, edge pointer vs indexed loops, `m_B0` direct vs local `n`, billboard
mutation vs separate `g0`/`g1`, skirt index formulas vs incremental locals,
redundant guard removal, brace/scoping variants, kernel declaration order,
volatile/cast variants, and the `SHELF.h` layout experiments.

## Residues (honest; acceptance not met)

1. **`SHELF::Realize` 43.22 (ref 860 instructions / frame 0x108; ours 792
   instructions / frame 0xE8).** All high-level behaviour, calls, constants,
   loops, skirt formulas, billboard fallback and colour/falloff math are
   present. Remaining differences are not missing statements or handlers:
   the global register allocation/stack-slot coloring differs (source-order
   tie-breaks gained matches in init/billboard/edge/triangle slots, but the
   frame remains 0x20 smaller), the reference materializes `cameraPos` x/z
   edge copies and a stack `deltaY=0.0f` (three instructions per edge loop),
   and the skirt strip loops have different induction-variable spill shapes.
   Terrain/triangle/edge/skirt scheduling still differs; this is the main open
   row. Named helper-order and CVECTOR-operator variants scored lower on the
   current base (explicit component projection math remains the best form).
2. **`GenerateHeights` 70.31.** Same control flow/instruction count
   (identical 7 calls / 15 jcc / 5 jmp / frame, 256 instructions both sides);
   difference is compiler register and scheduling choice in the midpoint
   blocks (`v` in `eax` vs reference `ecx`, load `b` before `imul`, store via
   `al` vs `cl`, with the reference's four `mov ecx,eax` replacing four
   `g_height` reloads), not missing logic. REA pseudocode confirms the current
   algorithm (four midpoint blocks, centre average, recursive tail loop) is
   functionally identical. Rechecked source variants: stepwise/temp/idempotent
   arithmetic expressions, inline and auto-inlined helpers, cached-index and
   pointer stores, every declaration-scope/qualifier/type permutation and
   manual `while` loop all normalise to the same 256-instruction listing;
   cached index changes only the compare operand order, and the reference
   register tie-break was not reachable. Source permutations and all tested
   flags did not flip it. Compiler-source audit (`MSVC6-decomp`
   `c2/emit/emit_tree_as_tuples.c`, `c2/misc/pack_expression_cost.c`,
   `c2/regalloc/build_live_ranges.c`): the commutative root `add` emits the
   higher-rank operand subtree first, `pack_expression_cost` adds +7 depth to
   the `rand()` call on the noise side, and the reverse tuple-ordinal live
   range tie therefore always colours the noise/shift range before the
   average reload ranges (`eax` vs reference `ecx`). Clean source forms
   canonicalize to that same tree, so this remains a compiler tie-break.
3. **Diagnostics outside acceptance:** `.text` `0x52c2` against `0x53b2`
   (-0xf0), `.rdata` accepted and `.data` equal, `.reloc` `0x5ac` against
   `0x5a8`, Rich `COMPILER-MATCH`, analysis `.text` equal to accepted
   `0x52c2`, module range structurally clean.

- The shelf view, local vectors and `SHELF_VERTEX::pos` use the common
  `CVECTOR` (`COMMON_H/cvector.h`); the duplicate local `+`/`*` operators were
  removed. `SHELF_VERTEX` keeps `CVECTOR pos` as its first member instead of a
  union alias (VC6 rejects CVECTOR union members), and the dynamic initializer
  symbol is `$E3`; `Realize` is 43.22% in the current report with the same
  statements and compiler scheduling residue.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `SHELF.cpp`, `SHELF.h`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (shelf)

- Tree state: branch `main`, HEAD `d16d90a1`; unstaged batch S-1 edits (SM-02).
- Scanner: `python tools\recon\style_rules_scan.py --module shelf --include-exempt --json %TEMP%\opencode\style-audit-after-s1.json`
- Summary: before candidate=9 (r6 3, r7 4, r8 2) -> after candidate=3 (r6 2, r8 1); fixed 6, retained documented exceptions 3. Final global scan candidate 549; shelf candidate 3.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 3 | 3 | fixed 1, exceptions 2 (`u`/`v`) | `SHELF.h:33` `SHELF_TRIANGLE::v` -> `indices` (all 30 stores `SHELF.cpp:240-365`); `SHELF.h:25-26` UV exceptions §8.32 |
| 7 byte-walking | 4 | 4 | fixed 4 | `SHELF.cpp:315` `&m_mesh.vertices[vertexStride - 1]`; `:324,354` `skirtBase + 2/3 * vertexStride`; `:326` `2 * vertexStride - 1` (same integer index values/codegen) |
| 8 magic/capacity | 2 | 2 | fixed 1, exception 1 (`textureName[1]`) | `SHELF.h:13` `SHELF_TRIANGLE_VERTEX_COUNT 3`; `:33` `indices[SHELF_TRIANGLE_VERTEX_COUNT]`; `SHELF.h:17` flexible-tail `[1]` exception §8.32 |

- Retained exceptions (documented in §8.32):
  - `SHELF.h:17` `SHELF_SET_PARAMETER_MESSAGE::textureName[1]` flexible-tail payload string (§8.1/§8.3/§8.24/§8.32).
  - `SHELF.h:25-26` `SHELF_VERTEX::u/v` conventional D3D UV coordinates (§8.1/§8.7/§8.12/§8.23/§8.32).
- Original-engine bug references: review entry #445 (`SHELF::Realize` unchecked `GetCamera(0)`) recorded; no new original-engine bug identified by this style-only batch. GOG patches: none.
- Cross-module checks: `SHELF.h` included only by shelf sources; only shelf rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x52c2` bytes on both sides.
  - reccmp --nolib: 13/13 implemented, Accuracy/Progress 93.35% (equal baseline; pre-existing `SHELF::Realize` 43.22%, `GenerateHeights` 70.31% unchanged); canonical JSON matches baseline semantically.
  - datacmp: 2 variables / 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing Realize/GenerateHeights residues unchanged; no open questions.

## Original bug fixes (2027-01-02)

- #445: Check GetCamera(0) result in SHELF::Realize and return 0 when absent.
- #519: reference-counts the shared heightmap: constructor always increments `g_heightRefCount` even when the first allocation fails, shares across live instances, destructor decrements its own accounting and deletes/clears `g_height` only at zero; MODULE_LOADER/sea_sector need no edits; covered by `shelf_shared_heightmap_lifetime` and `shelf_first_heightmap_oom_preserves_second_lifetime` (injected OOM on first allocation, second lives, delete first keeps buffer, delete second frees).
- #520: Guard MakeEdgeVertex normalization when camera/source distance is zero and guard fogExponent division when cameraDeltaY is zero.
