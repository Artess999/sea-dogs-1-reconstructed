# CAMERA_FOLLOW - follow camera entity

Shared `CVECTOR` definition lives in `COMMON_H/cvector.h` (layout and inline operators shared with the other camera/geometry modules).

Status: **IN PROGRESS** (2026-12-26). `Camera::ProcessMessage(unsigned long, unsigned long, unsigned long)` is an exact **100.00%** match; `Camera::ProcessMessage(unsigned char *)` is at **96.31%** and target accuracy is **96.67%**. The remaining residues are `Camera::Execute` (43.50%), `Camera::ProcessMessage(unsigned char *)` (96.31%), `Camera::Move` (92.20%), and `Camera::trace` (98.08%).

`datacmp` **28 variables / 0 issues**; `verexp` empty; all three module tables
100%; PE structural missed-method audit has no strong structure-only start in
the module range (one documented jump-table-edge byte). Seventeen function rows
are exact and the `CVECTOR::CVECTOR` symbol is 100%; four rows remain
compiler/source-shape residues, none with missing logic or a missing call.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **96.67%**, Progress **96.67%**, Implemented **100.00% (21 / 21)** |
| exact rows | `CVECTOR::CVECTOR` and all module rows at 100% except the four open rows: `Camera::Execute` 43.50, `Camera::ProcessMessage(unsigned char *)` 96.31, `Camera::Move` 92.20, `Camera::trace` 98.08 |
| `datacmp --all --verbose` | **28 variables, 0 issues**, all MATCH: 5 function-name strings, 20 `.data` strings (including dead `g_llE`), `g_log`, `g_eventData`; module `.data` block bytes and zero BSS pair match |
| `verexp` | empty (0 lines, exit 0) |
| `vtable` | **3 tables, 100%**: `CAMERA_FOLLOW_BASE` `0x1000c0d0`, `Entity` `0x1000c0fc`, `Camera` `0x1000c218` |
| `.text` | reference `0xae4a`; accepted and analysis builds both **`0xaeca`**; `build_debug_vc6.py --target CAMERA_FOLLOW --skip-build` reports `.text 0xaeca bytes on both sides` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects x4 = **4 TUs**) + RTM `VC98\LIB`, `/ML`, `/GX-`; `CL.EXE` 12.00.8168, `C1`/`C1XX` 12.00.8472, `C2` 12.00.8447, `LINK` 6.00.8447; fingerprint `LIB-DIFF` (all four `0x0b20ff` module objects match; one ref-only CRT closure entry `0xc1c7b`) |
| target flags | `tools/recon/targets.json` CAMERA_FOLLOW row unchanged: `["/Od","/Og","/Oi","/Ot","/Oy","/Ob1","/Gs","/Gy","/Ow"]` |
| annotations lint / catalogue | clean; `ref_inventory --check-catalogue`: `module bodies: 21, marked: 34`, no missing module body |
| structure audit | module range `0x10001000..0x10005940`: no `code` span and no strong structure-only start; only the documented 1-byte `unclassified` edge `0x10003cdb` in the `f5` key-up jump-table dword; code spans `0x10007245`/`0x10009385` are CRT outside the module range; `structure_only_strong: []`; `blindspots`: `gap-unexplained: 3 (1 with non-padding bytes)`, 204 blind procedures all CRT/library at/after `0x10005940` |

## Current source notes

- **Shared `CVECTOR(float)` constructor.** `COMMON_H/cvector.h` writes
  `x = a; y = a; z = a;` separately; this matches the reference constructor
  field-store order for `CVECTOR(0.03f)` and `CVECTOR(0.0f)` in `Move`.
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
- **`Move` residue.** All calls, field accesses, handlers, branches and stack
  offsets now match; the remaining 100 mismatched instructions are VC6 `/Og`
  commutative operand/term ordering in the nine world-transform products, the
  two plane-dot expressions, `normalDir * prevDist`, and the two vector
  additions. Source operand order and declaration/name changes do not alter
  this ordering under `/Od /Og`; changing compact flags removes the pointer
  register cache and departs from the reference elsewhere. It is left as a
  compiler tie-break residue, not missing logic.

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target CAMERA_FOLLOW`: **249** bodies,
**21 module**, **212 library**, **16 unknown**; export `0x10001140` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The 16 unknowns are:
- five interior catch/SEH funclets per big try body (`0x10003185`/`0x100031c2`
  in `Realize`, `0x10003c6d`/`0x10003ca7` in `f5`,
  `0x1000465b`/`0x10004695` in `ProcessMessage`,
  `0x100051fe`/`0x1000523b` in `Move`, `0x100058af`/`0x100058ec` in `trace`),
  not separate functions;
- `0x10003d18` (40 bytes) inside the `f5` switch-table region;
- five 10-byte SEH thunks at `0x1000be00..0x1000be40`.

The catalogue marks 21 `FUNCTION`, 13 `LIBRARY` (`??3`, `__fpmath`,
`__cfltcvt_init`, `??2`, `__CxxThrowException@8`, `__CRT_INIT@12`,
`DllEntryPoint`, `_DllMain@12`, `__CIacos`, `__ftol`, `_strcpy`, `_memset`,
`_memcpy`), 27 `GLOBAL` and 3 `VTABLE` markers. `0x100013d0` is catalogued
with the PDB survivor `??_GCamera@@UAEPAXI@Z`. `CAMERA_FOLLOW_BASE::f4`
is defined in `a_base.cpp` and linked at `0x10001140` in our image, catalogued
at its reference address `0x100046b0`; the base `Realize`/`ProcessMessage`
folded ret-4 zero body is catalogued as `?Realize@CAMERA_FOLLOW_BASE@@UAEKK@Z`.

## Residues (all rows open in `reports/reccmp/CAMERA_FOLLOW.json`)

The four open rows have the same semantic call/field/constant coverage as the
reference; remaining differences are source-shape local-variable/stack-slot
layout, CVECTOR temporary/copy counts, and VC6 instruction/register selection.
No reference call, handler or field write is missing.

1. **`Camera::Execute` 43.50% (ref frame `0x640`, 1585 ins vs ours
   frame `0x698`, 1609 ins).** Rebuilt the source shape with the reference
   CVECTOR operators and temporaries: view angles/viewPos construction,
   reversed the view-scale condition and `lookMode` branch order, inlined
   `tiltBlend`, removed extra `triCount`/pointer/`seaId`/`limit` locals,
   restored the reference two-step triangle edge/plane/normal/perp
   calculations and the existing-position transform operand order, used the
   reference `<= 1.0f` trace branch layout, the squared-distance `~CVECTOR`
   checks, the step-loop `offset` local, the shared yaw/pitch target vector,
   and the positive-first yaw `acos` branch. The call/field/branch semantics
   match; the remaining residue is stack-slot/frame layout and VC6 `/Og`
   operand canonicalization (same class as the `Move`/`trace` residues):
   `frame 0x698 vs 0x640`, register/slot assignment in the triangle and
   free-camera blocks, and the `m_matrix[8..9] * m_viewDistance` load order
   in the target-position transform. No call, handler, field or branch is
   missing.
2. **`Camera::ProcessMessage(unsigned char *)` 96.31% (frame `0x1ac` on
   both sides).** Reconstructed the six message cases (`0x17`, `0x0E`,
   `0x14`, `0x7EA`, `0x13`, `0x7ED`, default), the `CVECTOR` view and
   normalization path, sea `WaveHeight` clamp, both catch funclets
   and all seven inline `ret 1` epilogues. Per-case `break` with one
   `return 1` after the switch, including `break` for the early exits,
   reproduces the reference duplicated epilogue layout; the `0x7EA`/`0x13`
   case order, `m_values.pos` expression forms, yaw branch polarity
   (`dir.x >= 0.0f`), `faceDot`, and `CAMERA_VIEW::pos`/payload word types
   are aligned with REA. The four remaining hunks are instruction-order/
   temp-slot tie-breaks only:
   - `faceDot` x87 product association: reference evaluates
     `matrix[2]*m_matrix[10]`, `matrix[1]*m_matrix[9]`, add,
     `matrix[0]*m_matrix[8]`, add; our flat sum emits
     `matrix[1]*m_matrix[9]`, `matrix[0]*m_matrix[8]`, add,
     `matrix[2]*m_matrix[10]`, add. All 18 source permutations/parenthesizations
     and CVECTOR/dot forms were tried; VC6 canonicalizes the commutative FP
     term order.
   - `m_values.pos[2]` x87 multiplication operand order: reference
     `fld m_matrix[10]; fmul m_viewDistance`, ours `fld m_viewDistance;
     fmul m_matrix[10]`; swapping source operands does not change VC6's
     canonical load order (pos[0]/pos[1] match).
   - In both `operator!` normalizations the inlined `len` temp and the
     return-copy temp are adjacent but ordered oppositely: reference
     `len` at `-0x14c`/`-0x19c`, copy at `-0x148..-0x140`/`-0x198..-0x190`;
     ours `len` at `-0x140`/`-0x190`, copy at `-0x14c..-0x144`/`-0x19c..-0x194`.
     This is the same VC6 `assign_temp_homes_in_reference_order` tie-break
     documented for `CAM_TWN::xyztoaxay`/`chaek_free_pos`; all normalized
     arithmetic and named locals match.
3. **`Camera::Move` 92.20% (ref frame `0x310`, 641 compared ins vs ours 641
   ins, same frame `0x310`).** All calls (including the single out-of-line
   `CVECTOR` constructor call at `normalDir`), field accesses, branches,
   exception handlers and stack offsets match. The remaining mismatches are
   VC6 `/Og` commutative operand ordering (`fld`/`fmul` operand side and
   left-to-right term order) in the world-transform products, the two dot
   products, `normalDir * prevDist`, and the two vector additions. Reordering
   source operands/terms, renaming locals, or changing declaration order does
   not change the ordering; removing `/Og` changes pointer-cache codegen
   elsewhere. No call, handler, field or branch is missing.
4. **`Camera::trace` 98.08% (ref 385 ins / frame `0x1a8`; ours 385 ins
   / frame `0x1a8`).** Parenthesizing the products in
   `CVECTOR::operator^` (`(lhs.y * rhs.z) - (lhs.z * rhs.y)` etc.) makes
   VC6 emit the reference x87 sequence for the final `mirrorDelta`
   calculation (`fld y; fadd st,st(1); fadd st,st(2); fsub planeEquation`),
   contrasting with the unparenthesized source expression's `fadd st,st(1);
   fadd [y]` form. The only remaining difference is the frame slot order of
   the 4-byte normalization `len` temp and the 12-byte dead CVECTOR copy
   temp: reference places `len` at `-0x188` and the copy at
   `-0x184/-0x180/-0x17c`; ours places the copy at
   `-0x188/-0x184/-0x180` and `len` at `-0x17c`. Every other instruction,
   memory offset, control-flow edge, call, constant and temporary copy
   layer matches, including all named locals and all other stack slots;
   this is VC6 `pack_frame_locals` slot-order residue, not missing logic.
   The shared `operator^` is used by `CAMERA_FOLLOW` (`d_trace.cpp` and
   `c_move.cpp`).

## Audit evidence

- `python tools\recon\blindspots.py --module CAMERA_FOLLOW`: inventory 238
  procedures, 34 annotated at start, 0 interior-only, 0
  documented-unannotated, 204 blind (all CRT/library at or after
  `0x10005940`); `gap-unexplained: 3`, 1 with non-padding bytes (`0x10003cdb`
  jump-table edge); `structure_only_strong: []`; Ghidra 191 procedures,
  180 same-start, 58 IDA-only, 0 Ghidra-only.
- `python tools\recon\structure_audit.py --module CAMERA_FOLLOW`: module
  range has no `code` span; only the 1-byte `unclassified` edge `0x10003cdb`
  inside the `f5` key-up jump-table pointer dword, no strong structure-only
  starts; code spans `0x10007245` and `0x10009385` are CRT outside the module
  range; all other spans are CRT/library.
- `.data`/`.rdata` string constants and float constants remain in reference
  order; `datacmp --all --verbose` confirms 28/28 MATCH and 0 issues.
- `tools/recon/annotations_lint.py reccmp\annotations\CAMERA_FOLLOW.cpp` is
  clean.

## Missing LIBC closure closed (2026-12-19)

`tools/recon/targets.json` adds `/INCLUDE:` roots for the missing `LIBC.LIB` chain: `__iob`, `__freebuf`, `_calloc`, `__close`, `__fcloseall`, `__commit`, `__dosmaperr`, `_fclose`, `_fflush`, `__ftol`, `__allmul`, `__allshl`, `__lseek`, `__stricmp`, `__aulldiv`, `__aullrem`, `__write`. The restored members are `_file.obj`, `_freebuf.obj`, `calloc.obj`, `close.obj`, `closeall.obj`, `commit.obj`, `dosmap.obj`, `fclose.obj`, `fflush.obj`, `ftol.obj`, `llmul.obj`, `llshl.obj`, `lseek.obj`, `osfinfo.obj` (its referenced COMDATs pulled transitively), `stricmp.obj`, `ulldiv.obj`, `ullrem.obj`, `write.obj`. `KERNEL32` imports now match the reference (`CloseHandle`, `FlushFileBuffers`, `GetLastError`, `SetFilePointer`, `SetStdHandle` restored); the missing-code scan is clean. ICF survivor selection changed with the CRT members, so markers `0x10001070` (`Entity::ProcessMessage`) now use `?LoadState@Entity@@UAEKK@Z` and `0x10001090` (`Entity::`scalar deleting destructor'`) uses `??_GCAMERA_FOLLOW_BASE@@UAEPAXI@Z`; all 21 rows and all 3 vtables are restored. Final `.text` is `0xa35a` accepted/analysis vs reference `0xae4a`; `reccmp --nolib` 87.66% / 87.66% with 21/21 Implemented, `datacmp` 28 variables / 0 issues, vtables 3/3 100%, `verexp` empty. Remaining Rich differences are `0xc1c7b` AliasObj and closure counts (`0x10000 52/49`, `0xa1fe8 71/58`); no missing library code or imports remain.
