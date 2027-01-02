# CAMERA_FOLLOW - follow camera entity

Shared `CVECTOR` definition lives in `COMMON_H/cvector.h` (layout and inline operators shared with the other camera/geometry modules).

Status: **IN PROGRESS** (2026-12-27). `Camera::trace`, both `Camera::ProcessMessage` overloads and sixteen other rows are exact **100.00%** matches; target accuracy is **98.94%**. The remaining residues are `Camera::Execute` (81.67%) and `Camera::Move` (96.07%).

`datacmp` **9 variables / 0 issues**; `verexp` empty; all three module tables
100%; PE structural missed-method audit has no strong structure-only start in
the module range (one documented jump-table-edge byte). Nineteen rows are exact
(including `CVECTOR::CVECTOR`, `Camera::ProcessMessage(unsigned char *)` and `Camera::trace`); two rows remain
compiler/source-shape residues, none with missing logic or a missing call.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.94%**, Progress **98.94%**, Implemented **100.00% (21 / 21)** |
| exact rows | `CVECTOR::CVECTOR` and all module rows at 100% except the two open rows: `Camera::Execute` 81.67, `Camera::Move` 96.07 |
| `datacmp --all --verbose` | **9 variables, 0 issues**, all MATCH: `g_funcExecuteName`, `g_funcProcessName`, `g_funcProcessDataName`, `g_funcMoveName`, `g_funcTraceName`, `g_log`, `g_eventData`, `_TI1H`, `_TI2PAD`; the five function-name arrays are `GLOBAL`; the 20 data strings are catalogued as `STRING` markers (dead `0x1000e0dc` `"ll"` has no recompiled counterpart) |
| `verexp` | empty (0 lines, exit 0) |
| `vtable` | **3 tables, 100%**: `GAME_ENTITY` `0x1000c0d0`, `Entity` `0x1000c0fc`, `Camera` `0x1000c218` |
| `.text` | reference `0xae4a`; accepted and analysis builds both **`0xae4a`**; `build_debug_vc6.py --target CAMERA_FOLLOW --skip-build` reports `.text 0xae4a bytes on both sides` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects x4 = **4 TUs**) + RTM `VC98\LIB`, `/ML`, `/GX-`; `CL.EXE` 12.00.8168, `C1`/`C1XX` 12.00.8472, `C2` 12.00.8447, `LINK` 6.00.8447; fingerprint `LIB-DIFF` (all four `0x0b20ff` module objects match; one ref-only CRT closure entry `0xc1c7b`) |
| target flags | `tools/recon/targets.json` CAMERA_FOLLOW row unchanged: `["/Od","/Og","/Oi","/Ot","/Oy","/Ob1","/Gs","/Gy","/Ow"]` |
| annotations lint / catalogue | clean; `ref_inventory --check-catalogue`: `module bodies: 21, marked: 34`, no missing module body |
| structure audit | module range `0x10001000..0x10005940`: no `code` span and no strong structure-only start; only the documented 1-byte `unclassified` edge `0x10003cdb` in the `ProcessMessage(dword,dword,dword)` key-up jump-table dword; code spans `0x10007245`/`0x10009385` are CRT outside the module range; `structure_only_strong: []`; `blindspots`: `gap-unexplained: 2 (0 with non-padding bytes)`, 204 blind procedures all CRT/library at/after `0x10005940` |

## Current source notes

- **Shared `CVECTOR(float)` constructor.** `COMMON_H/cvector.h` writes
  `x = a; y = a; z = a;` separately; this matches the reference constructor
  field-store order for `CVECTOR(0.03f)` and `CVECTOR(0.0f)` in `Move`.
- **Shared `CVECTOR::GetLength` helper.** In CAMERA_FOLLOW `CVECTOR_OUT_OF_LINE` is
  not defined, so `operator!` compiles to `return v / GetLength(v);` and declares
  no normalization local. The `CVECTOR_OUT_OF_LINE` branch in `COMMON_H/cvector.h`
  (used by SHIP, not compiled for CAMERA_FOLLOW) declares the out-of-line local
  `vectorLength` (renamed from `len` in V3; `SHIP/b_physics.cpp`'s
  `CVECTOR_UPDATE_NORMALIZE_LOCALS` path keeps its separate `length`/`normal`
  branch). The helper's length expression is inlined before the division helper,
  so C2's inlined temp ordering allocates the 4-byte `length` home (CAMERA_FOLLOW's
  inlined `NormalizeVector` local, renamed from `len` in V3) after the 12-byte
  return-copy temp (`length` `-0x188`, copy `-0x184..-0x17c` in `trace`).  This
  matches the reference `assign_temp_homes_in_reference_order` order for both
  `Camera::trace` and both normalizations in `Camera::ProcessMessage(unsigned char *)`;
  `CVECTOR_OUT_OF_LINE` (SHIP) keeps the out-of-line `Set` path.
- **`Camera::trace` exact.** Parenthesizing the products in `CVECTOR::operator^`
  reproduces the reference `mirrorDelta` x87 sequence, and the shared
  `GetLength` helper fixes the inlined `NormalizeVector` `length`/return-copy slot order; every instruction,
  memory offset, control-flow edge, call, constant and temporary copy layer
  matches (frame `0x1a8`).
- **`Camera::Execute` normalizers and query loop.** Module-local inline
  `NormalizeVector(const CVECTOR&)` (explicit `GetLength` + component division)
  is used for the triangle edge normal, the perpendicular, and the collision
  candidate direction; `VectorLength(const CVECTOR&)` is used for the post-step
  squared-distance check. The component operands retain the reference
  parenthesization (`-((v - e).z)`, `((v - e).x)`), and the look-query loop uses
  the reference comma condition `while (m_currentPos.z += 0.03f, hitArray != 0)`
  under the outer non-null guard. This restores our frame scale `0x644`
  (reference `0x640`) and aligns the follow-target block temp offsets; remaining differences
  are CVECTOR temp-copy/frame layout in the normal/perpendicular blocks, two
  missing dead `fst` stores on the earlier squared-distance checks, and the
  query-branch test/increment schedule.
- **`Camera::ProcessMessage(dword, dword, dword)` exact.** The only residue was the
  `throw 0` catch handler's `push` operand: the reference targets `_TI1H` at
  `0x1000c910`, which had no catalogue marker, so reccmp rendered it
  `<OFFSET29>`. Adding `GLOBAL: CAMERA_FOLLOW 0x1000c910 void * _TI1H` closes
  the row at 100.00%.
- **`Camera::ProcessMessage(unsigned char *)` exact.** Parenthesizing the
  right-associated `faceDot` sum and the `m_matrix.m[10]` operand of the
  `m_pos.z` product steers C2's symbol/part allocation order so the commutative
  x87 lowering emits the reference operand order for both the dot-product
  terms (`pTarget->matrix.m02*m_matrix.m[10]`, `pTarget->matrix.m01*m_matrix.m[9]`,
  add, `pTarget->matrix.m00*m_matrix.m[8]`, add) and `m_viewDistance * m_matrix.m[10]`
  (`fld m_matrix.m[10]; fmul m_viewDistance`). All six message cases, both catch
  funclets, the seven inline `ret 1` epilogues, frame `0x1ac` and every other
  instruction match.
- **`Move` layout and control flow.** The `try`-scope locals hold the query
  variables; the loop-body locals are hash-ordered to reproduce the reference
  frame size `0x310` and every named/local slot offset (`worldPosA -204`,
  `points -192`, `hitOffset -188`, `prevDist -176`, ..., `nextPos -64`,
  `hitIndex -52`, `hitNum -48`, `hitList -44`, `viewAngles -40`,
  `queryExtents -28`, catch `error -208`). The `if (hitList) { ... return
  prev_pos; } return pos;` shape reproduces the reference branch polarity and
  both return blocks. Inline `VectorLength`/`NormalizeVector`/`MakeNormal`
  helpers reproduce the single out-of-line `CVECTOR(...)` call and its three
  copy layers without emitting extra module bodies.
- **`Move` residue.** All calls, field accesses, handlers, branches, frame
  allocations and stack offsets match; the plane dot product, `prevDist`,
  `farPlaneDistance`, normalization, `scaledOffset` and `nextPos` instruction
  streams are exact. The dot products use the shared `CVECTOR::operator|`
  rather than expanded scalar terms, `viewAngles` is declared then assigned,
  and `triangleIndex` is a `dword`; these source forms steer C2 temporary
  symbol allocation and the commutative x87 lowering. The single remaining
  hunk is 26 reference instructions from `/Og` operand/term ordering in the
  nine `worldPos`/`vertexWorld` point-transform products (operand side swaps
  and term order); semantic coverage, calls, stores and frame offsets are
  complete.
- **`NormalizeVector` pragma.** `sd1_source/CAMERA_FOLLOW/c_move.cpp` wraps
  `NormalizeVector` in `#pragma inline_depth(0)` / `#pragma inline_depth()`;
  the exact matching necessity of this pragma was not re-verified by a
  comparative rebuild here and is flagged for the source/style-audit pass
  (`docs/style-rules-audit.md` §8.31).

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target CAMERA_FOLLOW`: **249** bodies,
**21 module**, **212 library**, **16 unknown**; export `0x10001140` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The 16 unknowns are:
- five interior catch/SEH funclets per big try body (`0x10003185`/`0x100031c2`
  in `Realize`, `0x10003c6d`/`0x10003ca7` in `ProcessMessage(dword,dword,dword)`,
  `0x1000465b`/`0x10004695` in `ProcessMessage`,
  `0x100051fe`/`0x1000523b` in `Move`, `0x100058af`/`0x100058ec` in `trace`),
  not separate functions;
- `0x10003d18` (40 bytes) inside the `ProcessMessage(dword,dword,dword)` switch-table region;
- five 10-byte SEH thunks at `0x1000be00..0x1000be40`.

The catalogue marks 21 `FUNCTION`, 13 `LIBRARY` (`??3`, `__fpmath`,
`__cfltcvt_init`, `??2`, `__CxxThrowException@8`, `__CRT_INIT@12`,
`DllEntryPoint`, `_DllMain@12`, `__CIacos`, `__ftol`, `_strcpy`, `_memset`,
`_memcpy`), 9 `GLOBAL`, 20 `STRING` and 3 `VTABLE` markers. The nine GLOBAL
markers are the five function-name arrays `g_funcExecuteName`,
`g_funcProcessName`, `g_funcProcessDataName`, `g_funcMoveName`,
`g_funcTraceName` plus `g_log`, `g_eventData`, `_TI1H` and `_TI2PAD`.
`0x100013d0` is catalogued with the PDB survivor `??_GCamera@@UAEPAXI@Z`.
`GAME_ENTITY::Realize` is defined in `a_base.cpp` and catalogued at its
reference address `0x100046b0` as `?Realize@GAME_ENTITY@@UAEJKJ@Z`; the base
folded zero-ret4 bodies are `?LoadState@Entity@@UAEKK@Z` at `0x10001070` and
`?Execute@GAME_ENTITY@@UAEJK@Z` at `0x100010c0`.

## Residues (all rows open in `reports/reccmp/CAMERA_FOLLOW.json`)

The two open rows have the same semantic call/field/constant coverage as the
reference; remaining differences are source-shape local-variable/stack-slot
layout, CVECTOR temporary/copy counts, and VC6 instruction/register selection.
No reference call, handler or field write is missing.

1. **`Camera::Execute` 81.67% (ref frame `0x640`, 1580 ins vs ours
   frame `0x644`, 1588 ins).** Rebuilt the source shape with the reference
   FE local layout and CVECTOR temporaries: exact 56-locals layout through the
   catch `error` slot, view angles/viewPos construction, reversed view-scale
   condition and `lookMode` branch order, inlined `tiltBlend`, removed extra
   `triCount`/pointer/`seaId`/`limit` locals, two-step triangle
   edge/plane/normal/perp calculations, reference `<= 1.0f` trace layout,
   squared-distance `~CVECTOR` checks, step-loop `offset` local, shared
   yaw/pitch target vector, positive-first yaw `acos` branch, and the
   `NormalizeVector`/`VectorLength`/comma-loop forms above. The call, field,
   handler and branch semantics match; remaining residue is CVECTOR
   temp-copy/frame layout in the normal and perpendicular blocks (+4-byte
   frame), the two earlier squared-distance checks missing the reference dead
   `fst` store, and the look-query test/increment instruction schedule. No call,
   handler, field or branch is missing.
2. **`Camera::Move` 96.07% (ref frame `0x310`, 641 compared ins vs ours 641
   ins, same frame `0x310`).** All calls (including the single out-of-line
   `CVECTOR` constructor call at `normalDir`), field accesses, branches,
   exception handlers and stack offsets match; the plane, normalization,
   scaled-offset and next-position sequences are exact. The remaining 26
   mismatched reference instructions are all in the point-transform x87
   products (`worldPosA`/`vertexWorldB`/`vertexWorldC`), where VC6 `/Og`
   chooses commutative `fld`/`fmul` operand side and term order from its
   temporary-symbol hashes. No call, handler, field, store, branch or frame
   slot is missing; the remaining difference is compiler tie-break ordering.

## Audit evidence

- `python tools\recon\blindspots.py --module CAMERA_FOLLOW`: inventory 238
  procedures, 34 annotated at start, 0 interior-only, 0
  documented-unannotated, 204 blind (all CRT/library at or after
  `0x10005940`); `gap-unexplained: 2 (0 with non-padding bytes)`;
  `structure_only_strong: []`; Ghidra 191 procedures, 180 same-start, 58
  IDA-only, 0 Ghidra-only. The two remaining rows are alignment padding
  before known starts.
- Coverage gap `0x10003cc0..0x10003d40` (AUDIT-GAPS-P0; documented in the
  catalogue comment at `0x10003cc0`) is the switch-table block of
  `Camera::ProcessMessage(dword,dword,dword)` (`0x100031e0`), not code:
  7-dword jump table `jpt_10003717` `0x10003cc0..0x10003cdc` (dispatch
  `0x10003711`/`0x10003717`, 28 cases); 28-byte byte-index table
  `loc_10003CDC` `0x10003cdc..0x10003cf8`; 8-dword jump table
  `jpt_10003BAC` `0x10003cf8..0x10003d18` (dispatch `0x10003ba6`/`0x10003bac`,
  31 cases); 31-byte byte-index table `sub_10003D18`
  `0x10003d18..0x10003d37`; 9 bytes `0x90` padding to `0x10003d40`. No
  missing body exists in the gap.
- `python tools\recon\structure_audit.py --module CAMERA_FOLLOW`: module
  range has no `code` span; only the 1-byte `unclassified` edge `0x10003cdb`
  (high byte of the last `jpt_10003717` dword `0x1000376b` at
  `0x10003cd8..0x10003cdc`), no strong structure-only starts; code spans
  `0x10007245` and `0x10009385` are CRT outside the module range; all other
  spans are CRT/library.
- Float constants remain in reference order; all 25 module strings (20 data +
  5 function-name) are direct literals emitted by the compiler at source-use
  order and catalogued by reference address as `STRING` markers. `datacmp --all
  --verbose` confirms 4/4 MATCH and 0 issues. Removing the `.rdata` function-name
  arrays shifts the accepted vtables (`Camera::`vftable'` recomp address
  `0x1000c234` -> `0x1000c13c`); matching remains 100%.
- `tools/recon/annotations_lint.py reccmp\annotations\CAMERA_FOLLOW.cpp` is
  clean.

## Missing LIBC closure closed (2026-12-19)

`tools/recon/targets.json` adds `/INCLUDE:` roots for the missing `LIBC.LIB` chain: `__iob`, `__freebuf`, `_calloc`, `__close`, `__fcloseall`, `__commit`, `__dosmaperr`, `_fclose`, `_fflush`, `__ftol`, `__allmul`, `__allshl`, `__lseek`, `__stricmp`, `__aulldiv`, `__aullrem`, `__write`. The restored members are `_file.obj`, `_freebuf.obj`, `calloc.obj`, `close.obj`, `closeall.obj`, `commit.obj`, `dosmap.obj`, `fclose.obj`, `fflush.obj`, `ftol.obj`, `llmul.obj`, `llshl.obj`, `lseek.obj`, `osfinfo.obj` (its referenced COMDATs pulled transitively), `stricmp.obj`, `ulldiv.obj`, `ullrem.obj`, `write.obj`. `KERNEL32` imports now match the reference (`CloseHandle`, `FlushFileBuffers`, `GetLastError`, `SetFilePointer`, `SetStdHandle` restored); the missing-code scan is clean. ICF survivor selection changed with the CRT members, so markers `0x10001070` (`Entity::ProcessMessage`) now use `?LoadState@Entity@@UAEKK@Z` and `0x10001090` (`Entity::`scalar deleting destructor'`) uses `??_EGAME_ENTITY@@UAEPAXI@Z` (current catalogue); all 21 rows and all 3 vtables are restored. After that closure step `.text` was `0xa35a` accepted/analysis vs reference `0xae4a`; `reccmp --nolib` read 87.66% / 87.66% with 21/21 Implemented, `datacmp` 28 variables / 0 issues, vtables 3/3 100%, `verexp` empty; later passes closed the remaining rows (current state above). Remaining Rich differences are `0xc1c7b` AliasObj and closure counts (`0x10000 52/49`, `0xa1fe8 71/58`); no missing library code or imports remain.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **5** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 5

Changed rows: `0x10001410` Camera::Execute, `0x100031e0` Camera::ProcessMessage(unsigned long, unsigned long, unsigned long), `0x10003d40` Camera::ProcessMessage(unsigned char *), `0x100046c0` Camera::Move, `0x10005280` Camera::trace.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Current string-global state

- The 5 function-name strings at `0x1000c120..0x1000c1c8` are restored as
  `static/const char[]` `GLOBAL` arrays (reference `.rdata` placement); the
  remaining 20 strings stay `STRING` literals. `datacmp` 9 variables / 0
  issues; rows and `.text 0xae4a` parity unchanged.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `d_trace.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (CAMERA_FOLLOW)

- Tree state: branch `main`, HEAD `d16d90a1`; unstaged batch S-1 edits (SM-02).
- Scanner: `python tools\recon\style_rules_scan.py --module CAMERA_FOLLOW --include-exempt --json %TEMP%\opencode\style-audit-after-s1.json`
- Summary: before candidate=10 (r6 6, r7 1, r8 3) -> after candidate=1 (r8 1); fixed 9, retained documented exception 1. Final global scan candidate 549; CAMERA_FOLLOW candidate 1.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 6 | 6 | fixed 6 | `CAMERA_FOLLOW.h:35-36` `CAMERA_FOLLOW_WORD::d/f` -> `dwordValue/floatValue` (all payload reads `b_camera.cpp:799-930`); `b_camera.cpp:91-99`/`c_move.cpp:6-14` `v` params -> `sourceVec` (bucket 6 preserved); §8.31 |
| 7 byte-walking | 1 | 1 | fixed 1 | `b_camera.cpp:790` `payloadPtr += CAMERA_FOLLOW_MESSAGE_HEAD_WORD_COUNT` (4 header dwords, `add ...,10h` unchanged) |
| 8 magic/capacity | 3 | 3 | fixed 2, exception 1 (`params[1]`) | `CAMERA_FOLLOW.h:24-26` `CAMERA_FOLLOW_EVENT_DATA_CAPACITY 4`, `CAMERA_FOLLOW_MESSAGE_HEAD_WORD_COUNT 4`, `CAMERA_FOLLOW_TRIANGLE_VERTEX_COUNT 3`; `b_camera.cpp:19` `g_eventData[...]`; `d_trace.cpp:31` loop bound; `CAMERA_FOLLOW.h:42` flexible-tail `[1]` exception §8.31 |

- Retained exceptions (documented in §8.31):
  - `CAMERA_FOLLOW.h:42` `CAMERA_FOLLOW_WORD params[1];` flexible-tail message payload after `MESSAGE_HEAD` (§8.1/§8.3/§8.24/§8.31).
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `CAMERA_FOLLOW.h` included only by CAMERA_FOLLOW sources; `sea_entity.h`/`coordinator.h` untouched; only CAMERA_FOLLOW rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0xae4a` bytes on both sides.
  - reccmp --nolib: 21/21 implemented, Accuracy/Progress 98.94% (equal baseline; pre-existing `Camera::Execute` 81.67%, `Camera::Move` 96.07% residues unchanged); canonical JSON matches baseline semantically.
  - datacmp: 9 variables / 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing Execute/Move residues unchanged; no open questions.

## Original bug fixes (2027-01-02)

- #22: Initialize `bestPoint` to the current `lookAtPos` before the look-mode edge search so the no-hit path never copies uninitialized stack data into the second trace.
- #360: Skip collision hits whose entity handle returns null before accessing m_handle/matrix.
- #361: Check GeometryGroup and output pointers from GetTrack in the Execute look-mode loop; skip invalid parts.
- #362: Check GetTrack model/vertex/triangle outputs in Camera::trace and return the 999.999 fallback when missing.
- #363: Guard `entity` before reading `entity->m_owner` in the Ctrl+L loop.
- #364: Guard `attachedEntity` before matrix access when leaving look mode.
- #365: Initialize and check GetTrack vertex/index outputs before use in both ProcessMessage overloads (look-mode entry and camera set-target).
- #366: Check `apiPtr` before `GetLog()`, and reject missing `m_controls` from `MSG_CORE_GET_CONTROLS` in `Init`; the failed-Init constructor/destructor lifecycle is covered under #525; covered by `camera_init_rejects_null_api` and `camera_init_rejects_missing_controls`.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
- #525: `Camera` constructor initializes `m_api`/render/sound/coordinator/controls pointers to 0; `~Camera` calls `SetWatcher` only when `m_api` is non-null; covered by `group5_test_camera_follow.cpp` `camera_init_rejects_null_api` deleting after `Init(0)` without api substitution and deletes without helper masks; `CAMERA_FOLLOW` built clean.
