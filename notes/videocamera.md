# VideoCamera - camera entity, HUD overlay and AVI writer first pass

Status: **IN PROGRESS** (2026-12-27, `VideoCamera::Execute` reconstruction pass).
First pass: **32/32** reccmp rows implemented and matched; `datacmp`
**2 variables / 0 issues**; `verexp` empty; all five vtables 100%;
PE structural missed-method audit clean in the module range.
**30/32** function rows are exact; two rows remain compiler/source-shape
residues: `Execute` 96.61 and `ProcessMessage(dword,dword,dword)` 96.29.
Every
reference call site, virtual slot, switch arm, field offset, global read,
event format, constant and loop is present; the call
multisets and float/double constant multisets match the reference exactly for
the two open rows.

## Numbers (after Execute reconstruction pass)

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.78%**, Progress **99.78%**, Implemented **100.00% (32 / 32)** |
| exact rows | 30/32 function rows at 1.0 + 5 vtables at 100%; open rows: `Execute` 96.61, `ProcessMessage(dword,dword,dword)` 96.29 |
| `datacmp --all --verbose` | **2 variables, 0 issues**, all MATCH: `_errno` + `__doserrno`; the module `.data` block `0x1000b030..0x1000b0f4` (196 bytes) has 25 catalogued `STRING` markers and `_errno`/`__doserrno` (`0x1000bdfc`/`0x1000be00`) are byte-identical |
| `verexp` | empty (exit 0) |
| `vtable` | **5 tables, 100%**: `GAME_ENTITY` `0x1000a110`, `Entity` `0x1000a13c`, `VideoCamera` `0x1000a160`, `VIDEO_HUD` `0x1000a1fc`, `VIDEO_AVI` `0x1000a208` |
| `.text` | ref `0x8dd2`, accepted/analysis `0x8dd6` (4 bytes longer); analysis parity `.text 0x8dd6 bytes on both sides` (`build_debug_vc6.py --target VideoCamera`) |
| `.rdata` | ref `0xd74`, accepted `0xd74`, analysis `0xd94` (debug-directory shift) |
| `.data` | ref `0x2360`, accepted/analysis `0x2340`; remaining difference is CRT closure |
| `.reloc` | ref `0x886`, accepted/analysis `0x86c` |
| toolchain | VS6 **SP3** (`0x0b20ff` build `8447` module objects x4 = **4 TUs**) + RTM `VC98\LIB`, `/ML`, `/GX-`; `CL.EXE` 12.00.8168, `C1`/`C1XX` 12.00.8472, `C2` 12.00.8447, `LINK` 6.00.8447; fingerprint `COUNT-DIFF` (all Rich key sets identical, ref-only/ours-only empty; only unmarked product `0x01` count `68/64` differs, CRT closure) |
| target flags | unchanged since `da079b5`: `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Gy","/Ow"]`, `libs` `vfw32.lib` |
| annotations lint / catalogue | clean (exit 0); markers **42 FUNCTION** (32 reccmp rows + 10 AVIFile thunks), **12 LIBRARY**, **2 GLOBAL**, **25 STRING**, **5 VTABLE**; `module bodies: 39, marked: 54`, no missing module body |
| structure audit | module range `0x10001000..0x10003e50`: only `0x10003df6` size 2 padding; **0** `code`/`unclassified` spans, **0** strong structure-only starts. Four outside-IDA weak starts (`0x10002e9c`, `0x10003df8`, `0x10005489`, `0x10008b98`), **0 strong**; `blindspots`: `gap-unexplained: 3 (0 with non-padding bytes)`, 168 blind procedures all CRT/library |

## Changes in the review pass

- **`VideoCamera::Execute` 64.61 -> 96.61.** Rebuilt the attached collision
  and non-attached camera loops with the reference `CVECTOR` operators:
  explicit edge-vector components, horizontal normal/perp cross products with
  `CVECTOR(0, 1, 0)`, `normal | position` dot products, unit-vector copies,
  explicit per-axis travel/scaled-normal/point math, and the reference
  `CVECTOR` return motion loop and yaw/pitch direction block. Corrected the
  collision branch order (`collisionDistance <= 1.0f` first), accumulated
  `facingDot` in the reference term order, nested the sea lookup, restored the
  `targetIds` increment, and moved the `bestT` update to the inner side-T
  success block before the `currentPlaneDist` check. Frame size now matches
  the reference (`0x14c`), as do all stack slots and the new operand order.
  Remaining 38-instruction residue is compiler codegen only: eax/ecx choices
  in the unit-vector and point copies, the perp zero-negation sequence
  (`fsubr` vs `fld`/`fsub`/`fstp`), `fcom` vs `fld st(0)`/`fcomp` for the
  side-T check, x87 dot-product component order in `hitDot`, and
  `m_cameraDistance * m_matrix.m[]` load order. All calls, virtual slots,
  branch targets (apart from code-size displacement), fields, constants and
  loop structure match; `datacmp` 2/0, `verexp` empty, vtable 5/5 at 100%.
- **`VideoCamera::Execute` 64.64 -> 64.61.** Added the reference
  `__asm fninit` (`0x10002350`, between `lookUnitZ` and the pitch
  `acos` call) to `sd1_source/VideoCamera/b_camera.cpp`; the exception is
  **user-approved 2026-12-26** (see `AGENTS.md` rule 4). Our body now
  carries `fninit` at `0x100024e7`; the remaining difference is still the
  frame/register/x87 stack-slot shape (frame `0xfc` vs `0x14c`). Re-measured
  Accuracy/Progress **97.31% / 97.31%**, Implemented **32/32**, 28 exact
  rows + 5/5 vtables, `datacmp` 2/0, `verexp` empty, `.text` parity
  `0x8cb6`.
- **`VideoCamera::Execute` 32.86 -> 64.64.** Rebuilt the source shape from
  the reference asm/pseudocode while keeping functional identity: `CVECTOR
  desiredPos` replaces the three scalar desired variables (initialised before
  `m_hud.Tick` and reused by the walk branch instead of re-reading
  `m_cameraPos`), inverted the zoom/gamma branches to the reference
  decrement-first / `m_attached != 0` layout, presented `viewVec`/`posVec`
  with the common `CVECTOR` constructors, ordered the follow/walk branches as
  `if (obj != 0)` ..., rebuilt the collision block with `CVECTOR point`,
  `nextEdge` instead of `% 3`, pseudocode expression order for the edge /
  perpendicular planes and `CVECTOR` hit temp, passed `&desiredPos.x` to both
  `Collide` calls, made `MoveTo` calls pass `m_cameraPos`/`desiredPos`
  directly, and split the yaw/pitch delta steps to match the reference
  `fld/fsub` sequence. Remaining residue is compiler/stack-slot shape: frame
  `0xfc` vs reference `0x14c` (our `/Og` reuses stack slots and folds the
  reference's zero temporaries) and `ebx`/`edi` assignment for `&m_cameraPos`
  (the reference `fninit` before the pitch `acos` was added separately in
  the 2026-12-26 approved pass). All calls, operand/constant order,
  branch/loop structure and `datacmp`/`vtable`/`verexp` results are
  unchanged.
- **`VIDEO_AVI::Open` 57.62 -> 100.00.** Reconciled the source with the
  sibling `DX8RENDER/VideoWriter.cpp` `CVideoWriter::CreateNewFile` shape:
  unconditional `Close()`, explicit `HRESULT hr` checks, stride
  `((width*24 + 31) & ~31) / 8`, explicit `m_bih` field zeroes in reference
  order (`biBitCount`, `biPlanes`, `biXPixels...`, `biClr...`), stream header
  explicit zero fields (`fccHandler`, `dwScale`, `dwRate`, `SetRect`,
  `dwSuggestedBufferSize`, `strcpy`), nested `AVISaveOptions` /
  `AVIMakeCompressedStream` failure branch, typed `LPAVICOMPRESSOPTIONS aopts`
  local, `sizeof(m_bih)` arguments and the original failure/return layout.
  All 20 static call sites and 6+4 AVI release paths now match.
- **`VIDEO_AVI::Frame` 36.22 -> 100.00.** Reconstructed the reference
  hand-written inline-assembly pixel loops for all four format cases
  (`Copy555`/`Copy565`/`Copy888`/`Copy8888` shape from the sibling
  `DX8RENDER/VideoWriter.cpp`) inside the existing C wrapper (`m_open` guard,
  format switch, local setup and row calculation). The `__asm` blocks
  reproduce the reference EBP frame, mask constants, 32-bit shifts, per-pixel
  byte stores (`cl`/`bh`/`ah`), `esi`/`edi` increments (including the 8888
  `+3`/`+4` pair) and outer-loop variable homes. Declaring the locals in the
  order `x`, `bmpPtch`, `y`, `src`, `dst` reproduces the reference
  initialization schedule (`width`, `stride`, `height`, then
  `(y - 1) * bmpPtch + m_buffer`). The inline-assembly exception is
  **user-approved 2026-12-25** (see `AGENTS.md` rule 4). Re-measured
  Accuracy/Progress **97.31% / 97.31%**, Implemented **32/32**, 28 raw-exact
  function rows + 5/5 vtables 100%, `datacmp` 2 variables / 0 issues,
  `verexp` empty, `.text` parity `0x8cb6`; `method_queue.py refresh` removes
  the row from the queue.
- **`VideoCamera::Realize` 29.32 -> 32.86 (historical; row is now
  `GAME_ENTITY::Realize` at 100.00%).** Added scoped
  `#pragma optimize("y", off)` to reproduce the reference EBP frame (precedent:
  `WaterTrail::BuildStrip`); branch layout was already inverted to the
  reference `if (m_1AD != 0)` fall-through order. All 39 calls/12 virtual
  slots and all constants remain exact; remaining difference is the frame
  layout (`0x14c` ref vs `0x104` ours) and x87 spill/stack-slot colouring.
  The current source has no pragma in `a_base.cpp`/`b_camera.cpp`; the only
  current `#pragma optimize` pair is around `VIDEO_AVI::Frame` in
  `d_avi.cpp:122,279` (documented in `docs/style-rules-audit.md` §8.15).
- **`VideoCamera::ProcessMessage(dword, dword, dword)` 81.88 -> 96.29.**
  Moved `cursorPos[2]` to function scope so the stack slot layout matches the
  reference (cursorPos occupies the two low frame slots instead of overlaying
  the triangle temp slots). Added the local `screenWidth`/`screenHeight`
  loads after the first `ShowCursor(1)` call; this raises the `Open` block
  pressure enough to clear the VC6 aligned-double-frame heuristic, yielding
  the reference ESP frame (`sub esp,0x20`), 8-byte layout, `EBP` `ShowCursor`
  cache and `push ebp`/`pop ebp` placement. Split `pitchDelta` into the
  reference `(float)deltaY` then multiply sequence and introduced the
  semantically equivalent `yawStep` local in the non-attached yaw update so
  the branch layout/load scheduling is closer to the reference. Remaining
  residue is compiler/source-shape only: the `Open` call argument registers
  swap (`edx/ecx/eax` vs reference `eax/ecx/edx`) because the two local loads
  take the first two caller-saved colors, `m_values.pos[0]/[2]` x87
  multiply operand order in the two camera-matrix updates, the
  saved-position sum operand order (`y,x,z` vs `z,x,y`), and one yaw load
  hoisted across the attached/non-attached branch (4 bytes shorter code).
  Functional identity is intact: all call sites, virtual slots, constants,
  switch tables and loops match.
- **`VideoCamera::ProcessMessage(LPBYTE)` 69.97 -> 100.00.** Rebuilt the
  source shape from the exact `CAMERA_FOLLOW::Camera::ProcessMessage(LPBYTE)`
  sibling: switch cases `break` into the single final `return 1;` (restoring
  VC6's shrink-wrapped `push ebx`/`push edi` after the null check and the
  shared return-1 epilogue), the `v75(0)` `ENGINE_CAMERA_RECORD` view supplies
  `m_vecA` at `+0x18` and `m_vecB` at `+0x24`, and the target/pitch math uses
  the shared `CVECTOR` `operator-`/`operator!`/`operator|` (with the
  layout-compatible `GAME_VECTOR` subtraction overload) and `CVECTOR
  dir`/`cameraDir` locals (reproducing the reference x87 spills and frame
  `0x28`), the sea lookup is one nested
  `m_api->GetEntity(m_api->FindEntityByName(...))` expression (caching the API
  vtable across both calls in `ebx`), and the three position products use the
  `CAMERA_FOLLOW` operand arrangement with the compiler-folded
  `(m_matrix.m[8] * 1.0f)` identity steering C2's commutative x87 operand order
  for `m_pos.x`. All 355 reference instructions now match exactly; row 100.00%.
- **`VideoCamera::ProcessMessage(LPBYTE)` 59.28 -> 69.97.** Reconstructed the
  cursor increments for the `0x0E` and `0x7EA` payload paths (emitting the
  reference `add eax,4` cursor advances and the `if (*cursor.words++ == 0)`
  else-branch layout), split the camera-distance dot product into
  `facingDot`/`facingDotZ`, made the switch expression signed (`jg`), and
  rebuilt the view vector math around the reference `CVECTOR` target,
  shared `dx/dy/dz/distance`, and normalized pass locals. All 15 call sites,
  virtual slot counts, constants and the `0x7EA` block layout are exact.
  Remaining residue is frame size (`0x28` ref vs `0x30` ours), prologue
  save placement (reference defers `ebx`/`edi` saves past the null check),
  sea-call vtable register (`ebx` vs `edx`), and compiler stack-slot/x87
  ordering in the view-target block (`0x31a0..0x32db`).
- **`VideoCamera::ProcessMessage(dword,dword,dword)` 65.39 -> 66.11.** Changed the filename loop from
  `for (;;)` to `while (true)` so VC6 no longer peels the first iteration:
  the static call-site multiset is now exactly **32/32** (one `_sprintf`,
  one `__access`, two `ShowCursor`, one `GetAsyncKeyState`, `Open`, `Close`;
  all 11 virtual slot counts identical). Removed redundant explicit
  `(double)` casts at the varargs call (default promotion keeps the same
  qword ABI). Remaining residue is the aligned EBP frame
  (`push ebp/mov ebp,esp/and esp,-8`) vs the reference ESP frame
  (`sub esp,0x20`). Probe analysis showed VC6 enables aligned frame when an
  address-taken local (`dword point[2]` passed to `v78`) coexists with
  variadic double arguments; many clean source variants (float/double
  locals, typed fixed `double` prototype, float literals, loop forms) did
  not remove it, and `/Os` or `g off` changed frame/codegen more. Kept the
  clean local buffer; remaining differences are frame-relative stack
  operands and switch-handler block layout.
- **`VideoCamera::Collide` 34.62 -> 100.00.** Rebuilt around the reference
  source shape: direct `indices[triangleIndex * 3 + ...]` expressions (no
  `triangleBase`/`triangleIndexPtr` locals), `CVECTOR` temporaries for
  `pointRel`/`edgeB`/`edgeC`/`ab`/`ac`/`normal`, `operator^` cross products
  with the reference `pointCross.y * edgeCross.y < 0.0` early break, and
  reuse of one `triVertex` pointer for the second and third triangle corners
  (as in `CAMERA_FOLLOW::trace`). The missing `CVECTOR(float a[3])` array
  constructor was added to `COMMON_H/cvector.h`; `CVECTOR triPos(triA)` plus
  `triPos.x * normal.x + normal.y * triPos.y + normal.z * triPos.z` reproduces
  the reference `planeOffset` x87 sequence, and the incremental
  `mirrorPlaneDistance` accumulation (`normal.y`, `+ pointDotZ`, `+ pointDotX`,
  `- planeOffset`) reproduces the reference return expression and operand
  order. `Collide` is now an exact row (`100.00%`).

## Attempts / compiler probes checked (not committed)

- `Execute` pragma/probe checks: `#pragma optimize("g", off)` around Execute
  dropped the row to 13.20% (code shape too different). The reference
  `__asm { fninit }` is now present; it leaves
  the row at 64.61% because the frame/register/x87 slot shape is unchanged.
  A `CVECTOR &` alias for `m_cameraPos` also regressed the row (47.67%) and
  was reverted.
- Flags on `b_camera.cpp`/`d_avi.cpp`: `/Os` for the whole module dropped
  Accuracy to 48.00%; removing `/Ot` from the VideoCamera row changed
  nothing; removing `/Og` dropped to 24.82%; removing `/Oy` dropped to
  78.55% with Implemented 29/32. None is the reference set.
- Pragmas around `ProcessMessage(dword,dword,dword)`: `optimize("s", on)`, `optimize("t", off)` and
  `optimize("g", off)` all produced plain EBP or disabled optimization;
  `optimize("y", off)` is kept only for `VIDEO_AVI::Frame` (`d_avi.cpp:122,279`)
  where it reproduces the reference EBP frame; current `Execute` and
  `GAME_ENTITY::Realize` sources carry no pragma.
- `ProcessMessage`: typed payload struct fields, inline `ux2/uy2/uz2`
  expressions, and removing the head struct copy were tested; the committed
  combination (`MESSAGE_HEAD` copy + `CVECTOR` copy constructor + view
  locals) scored highest (59.28).
- `Frame`: local `g off` (2.51%), `t off`/`s on` (11.34%) and all-off
  (2.51%) pragmas were measured and rejected; the clean-C source-shape pass
  (per-case declaration order plus `pixel >> 8` byte extraction) reached
  36.22 but could not reproduce the hand-written mask-load/store sequence.
  The user-approved 2026-12-25 inline-asm blocks close the row at 100.00%;
  local declaration order `x`, `bmpPtch`, `y` is required for the reference
  initialization schedule, while other orders still differ in the initial
  `height`/`stride` load sequence (79.66 and 77.40 measured).

## Inventory and catalogue

`ref_inventory.py --target VideoCamera`: **222** bodies, **39 module**,
**180 library**, **3 unknown**; export `0x10001150` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. Catalogue: 42 `FUNCTION` markers
(32 reccmp rows + 10 AVIFile thunks), 12 `LIBRARY`, 2 `GLOBAL`, 25 `STRING`,
5 `VTABLE`. Unknown spans accounted for: `0x10003770` and `0x100038a0` are the
already-implemented HUD/AVI scalar deleting destructors (rows 100%);
`0x10003edd` is the continuation of the CRT `_acos` body at `0x10003ed4`.
Coverage gap `0x10002e84..0x10003490` (AUDIT-GAPS-P0; documented in the
catalogue comment at `0x10002e84`) is non-code data followed by an annotated
body, not a missing function:
- `0x10002e84..0x10002e9c`: 6-dword jump table `jpt_10002408` of the first
  switch in `VideoCamera::ProcessMessage(dword,dword,dword)` (`0x100023b0`;
  dispatch `0x10002402`/`0x10002408`, 88 cases);
- `0x10002e9c..0x10002ef4`: its 88-byte byte-index table `loc_10002E9C`;
- `0x10002ef4..0x10002f24`: 12-dword jump table `jpt_100024AE` of the second
  switch (`0x100024a8`/`0x100024ae`, 100 cases);
- `0x10002f24..0x10002f88`: its 100-byte byte-index table `sub_10002F24`, then
  8 bytes `0x90` padding `0x10002f88..0x10002f90`;
- `0x10002f90..0x1000348e`: the annotated `ProcessMessage(unsigned char *)`
  body (row 100%), then 2 bytes `0x90` padding to `0x10003490`.
The 108-byte region `0x10002f24..0x10002f90` includes the 8-byte padding; the
switch data belongs to `ProcessMessage(dword,dword,dword)`, not to a hidden
body. No missing code exists in the gap.
All `__access`/`__dosmaperr` and `_errno`/`__doserrno` annotations remain
exact. Target flags in `tools/recon/targets.json` are unchanged; `plan.md`
and `docs/INDEX.md` were not edited.

- Camera position fields, `MoveTo` parameters/return and collision locals use
  the original common `CVECTOR` (`COMMON_H/cvector.h`).

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_camera.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Batch H6 boundary helpers (O4)

- `d_avi.cpp`: added `AviBottomRow(buffer, height, stride)` for the bottom-up DIB row start and used it in all four `VIDEO_AVI::Frame` format cases; `VIDEO_AVI::Frame` remains 1.0 and all rows unchanged vs `baseline-batchH6`.

## Style-rule audit (VideoCamera)

- Tree state: branch `main`, HEAD `ff3f1c47`; style-audit edits unstaged, index untouched.
- Scanner before (`%TEMP%\opencode\style-audit-before-m2.json`): candidate=29, likely_exempt=31, approved_exception=5 (r1 1, r5 4, r7 5, r8 19).
- Scanner after (`%TEMP%\opencode\style-audit-after-m2.json`): candidate=4, likely_exempt=31, approved_exception=5 (r5 4, all documented exceptions).
- Triaged: 25 fixed (r1 1, r7 5, r8 19), 4 retained exceptions.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 1 | 1 | fixed: `Collide` index pointer uses `reinterpret_cast<dword *>(&indices[triangleIndex * VIDEOCAMERA_TRIANGLE_VERTEX_COUNT])` | `b_camera.cpp:94` (final); same returned pointer value; `Collide` 100.00% |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 0 | 0 | - | - |
| 4 asm/intrinsics | 0 | 0 | - | approved asm blocks unchanged (5) |
| 5 goto | 4 | 4 | exception 4: asm loop labels `outloop1..4` inside the four approved `__asm` cases of `VIDEO_AVI::Frame` | `d_avi.cpp:140,180,219,251`; AGENTS rule 4 user approval 2026-12-25; reference `ref/rea/ida/VideoCamera/asm/10003C30.asm`; not C labels/goto |
| 6 names | 0 | 0 | - | - |
| 7 byte-walking | 5 | 5 | fixed 5: `array_numeric_stride` 2 and `literal_offset_or_stride` 2 resolved by the triangle vertex constant (`triangleIndex * VIDEOCAMERA_TRIANGLE_VERTEX_COUNT`); `indexed_numeric_stride` 1 resolved by the same constant plus pointer-to-element form; `pointer_increment_literal` 1 uses `base += VIDEOCAMERA_TRIANGLE_VERTEX_COUNT`; `array_byte_offset_arithmetic` 1 rewritten symmetrically to `m_distanceOffset = m_distanceOffset + (dt + dt);` (scanner matched the `Offset` suffix and `dt` heuristic; same x87 accumulation) | `b_camera.cpp:46,67,82,315,404` (before); `b_camera.cpp:40,94,286,327,416` (final); all report rows equal baseline |
| 8 magic/capacity | 19 | 19 | fixed 19: 15 `sizeof_array_division` use `VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE 10`; 2 `literal_loop_bound_array_extent` use `VIDEOCAMERA_TRIANGLE_VERTEX_COUNT 3`; 2 `literal_offset_or_stride` resolve through the same triangle constant | `VideoCamera.h:23-24`; `COMMON_H/g04_track.h:31-43` (40-byte `GeometryVertex`); `b_camera.cpp:40,43,46,49,52,55,67,69,71,281-286,315,564,567-569` (before); layouts/immediates unchanged |

- Retained exceptions (all documented in `docs/style-rules-audit.md` §8.15):
  - `d_avi.cpp:140,180,219,251` `outloop1..4` are assembly-local loop labels in the user-approved reference-matching `__asm` pixel-conversion bodies (`VIDEO_AVI::Frame`), not C `goto`/label control flow.
  - `d_avi.cpp:122,279` `#pragma optimize("y", off)`/`#pragma optimize("y", on)` around `VIDEO_AVI::Frame` reproduce the reference EBP frame (not a scanner candidate; AGENTS does not prohibit `#pragma optimize`; documented in §8.15).
- New constants: `VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE 10`, `VIDEOCAMERA_TRIANGLE_VERTEX_COUNT 3` (`VideoCamera.h:23-24`, decimal).
- Original-engine bug references: none new. GOG patches: none.
- Cross-module checks: `VideoCamera.h` is included only by VideoCamera sources; only VideoCamera rebuilt.
- Mandatory checks:
  - `build.ps1 -Target VideoCamera`: accepted+analysis OK (`pwsh 7`).
  - `build_debug_vc6.py --target VideoCamera --skip-build`: `.text 0x8dd6` on both sides.
  - reccmp --nolib: 32/32 implemented, Accuracy/Progress 99.78% (open `Execute` 96.61 and `ProcessMessage(dword,dword,dword)` 96.29 unchanged), all report rows equal baseline (0 matching/diff/recomp differences).
  - datacmp: 2 variables, 0 issues; verexp: empty; reccmp-vtable: 5/5 100%; annotations lint: clean; git diff --check: clean; pytest: 177 passed; EOL: C/C++ CRLF, notes LF.
- Open questions/residues: none new; two pre-existing open rows unchanged.

## R-016 develop cleanup (2027-01-02)

- `VIDEO_AVI::Frame` formats 1-4 converted from `__asm` to C++ loops; `VideoCamera::Execute` `fninit` replaced with `ResetFloatingPointUnit` (`COMMON_H/float_control.h`). Pixel behavior locked by `test/behavior/test_avi_frame.cpp`; `VideoCamera` rebuilt clean.

## Original bug fixes in touched functions (2027-01-02)

- #95: `VIDEO_AVI::Frame` format 4 now reads 32-bpp source pixels (4-byte stride) and writes a 24-bpp destination (3-byte stride) within the allocated frame; covered by `test/behavior/test_avi_frame.cpp`.
- #96/#401: `VideoCamera::Execute` keeps the desired position when no collision triangle matches, and `Collide`/`Execute` check `GetTrack`/`GetEntity` results for NULL; `VideoCamera` rebuilt clean.

## Original bug fixes (2027-01-02)

- #51: corrected 16-bpp descriptor green mask write from 0x7F0 to standard RGB565 0x07E0.
- #97: null-check GetEntity results in Q detach path (fallback to saved camera position) and T ship cycle before reading m_owner.
- #98: initialized VIDEO_HUD::m_font and other fields, added VideoCamera constructor pointer initialization and guarded destructor SetWatcher against null API/HUD DeleteObject null handle.
- #99: released m_hMem with GlobalFree when GlobalLock fails in VIDEO_AVI::Open.
- #400: Init rejects missing layer-1 API2D and null GetTextureDesc; Execute also guards m_api2d before recording.
- #402: recording 's'/'t' handlers check GetCoreInterface(-1) result; 's' closes writer and clears recording when missing.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
