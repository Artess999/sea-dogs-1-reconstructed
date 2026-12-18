# CAMERA_FOLLOW - follow camera entity second pass

Status: **IN PROGRESS** (2026-12-19). First pass committed as `bc610e5`
(21/21 implemented, Accuracy/Progress 80.14/80.14). Second pass reworked the
CVECTOR/vertex source shape and raised `trace` from 9.44% to 45.44%, but the
target is **not** at reccmp closure or above 90%.

`datacmp` **27 variables / 0 issues**; `verexp` empty; all three module tables
100%; PE structural missed-method audit has no strong structure-only start in
the module range (one documented jump-table-edge span). Fourteen function rows
are exact; seven rows remain source-shape / stack-slot residues.

## Numbers (second pass)

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **81.82%**, Progress **81.82%**, Implemented **100.00% (21 / 21)** |
| exact rows | 14/21 functions at 1.0 + 3 vtables at 100%; open rows: `CAMERA_FOLLOW::Init` 76.32, `Realize` 22.92, `f5` 49.44, `ProcessMessage(MESSAGE*)` 39.14, `Move` 7.11, `trace` 45.44, `CAMERA_FOLLOW_CONTROLS::Find` 77.78 |
| `datacmp --all --verbose` | **27 variables, 0 issues**, all MATCH: 5 function-name strings, 20 `.data` strings (including dead `g_llE`), `g_log`, `g_eventData`; module `.data` block bytes and zero BSS pair match |
| `verexp` | empty (exit 0) |
| `vtable` | **3 tables, 100%**: `CAMERA_FOLLOW_BASE` `0x1000c0d0`, `Entity` `0x1000c0fc`, `CAMERA_FOLLOW` `0x1000c218` |
| `.text` | reference `0xae4a`; current accepted/analysis `.text` differs from the first pass because `trace` was rebuilt around `while (tri < mesh->count)`, explicit triangle-edge selections and CVECTOR expressions; see `reports/` for the generated sizes |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects x4 = **4 TUs**) + RTM `VC98\LIB`, `/ML`, `/GX-`; `CL.EXE` 12.00.8168, `C1`/`C1XX` 12.00.8472, `C2` 12.00.8447, `LINK` 6.00.8447; fingerprint `LIB-DIFF` (all module objects `0x0b20ff` 4/4 match; one ref-only library entry `0xc1c7b`, CRT closure) |
| target flags | `tools/recon/targets.json` CAMERA_FOLLOW row remains `["/Od","/Og","/Oi","/Ot","/Oy","/Ob1","/Gs","/Gy","/Ow"]`; `/Ob2` tested earlier and gave identical row values |
| annotations lint / catalogue | clean; `ref_inventory --check-catalogue`: `module bodies: 21, marked: 34`, no missing module body |
| structure audit | module range `0x10001000..0x10005940`: no `code` span and no strong structure-only start; one 1-byte `unclassified` span `0x10003cdb` at the last byte of the `f5` key-up jump-table dword (same edge false positive class as `Cinema`); weak outside-IDA starts only `0x10003cc0`, `0x10003cdc` (switch tables) and `0x1000ab58` (CRT); `blindspots`: `gap-unexplained: 3 (1 with non-padding bytes)`, 204 blind procedures all CRT/library at/after `0x10005940` |

## What changed in the second pass

- `CVECTOR` constructors/operators were reworked in `CAMERA_FOLLOW.h`:
  `Vertex3DF` now starts with a `CVECTOR pos` (`+0x00..+0x0B`, same 40-byte
  vertex stride) so triangle positions are used as vectors instead of
  manual scalar triplets.
- `d_trace.cpp` was rebuilt around the reference structure: `while
  (tri < mesh->count)`, edge `v1`/`v2` selection with the
  `edge == 2` / `edge == 0` branches sharing the previous-edge path,
  `CVECTOR d/e/f` constructed with the inline three-float constructor,
  `ed`/`ef` cross-product locals, `CVECTOR ab/ac/n/norm/a` and
  `norm | a`/`sqrt(~n)` vector math. The externalized three-float
  constructor definition and the `CAMERA_FOLLOW_VEC_OUTOFLINE` guard are kept
  in `c_move.cpp` so the reference `??0CVECTOR@@QAE@MMM@Z` symbol is emitted
  from Move's TU, while `trace`/`b_camera` still see the inline constructor;
  this preserves the exact Entity ICF survivor names and 100% module vtables.
- `c_move.cpp` now uses `Vertex3DF::pos`, `CVECTOR eps/zero` constructed as
  reference fields, `(b - a) ^ (c - a)`, `sqrt(~cr)`, `dir/farPos`,
  `norm * dPrev + off`, and `prev_pos + v * dirLen / offLen` vector operators;
  the reference one-argument `CVECTOR` call at `norm` remains.
- `f5` was tested with direct `GetAsyncKeyState(0x11) != 0` tests at both
  sites. It scored lower than the first-pass `bool ctrl` form, so the
  first-pass form was kept. `Init` zero-vector field stores were also kept
  because the constructor-assignment form scored lower.

The target's two earlier review requests that were addressed structurally:
1. `trace` now builds vectors through CVECTOR constructors/operators and
   matches the reference file/control flow; its row rose **9.44 -> 45.44**.
2. `Move` now uses CVECTOR expressions throughout instead of scalar
   component formulas; its remaining row is stack-slot/layout limited.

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
with the PDB survivor `??_ECAMERA_FOLLOW@@UAEPAXI@Z`. `CAMERA_FOLLOW_BASE::f4`
is defined in `a_base.cpp` and linked at `0x10001140` in our image, catalogued
at its reference address `0x100046b0`; the base `Realize`/`ProcessMessage`
folded ret-4 zero body is catalogued as `?Realize@CAMERA_FOLLOW_BASE@@UAEKK@Z`.

## Residues (all rows open in `reports/reccmp/CAMERA_FOLLOW.json`)

All seven open rows have the same semantic call/field/constant coverage as
the reference; remaining differences are source-level local-variable/stack
slot shaping, constructor/operator temporary counts, and VC6 register
allocation. No reference call or field write is missing.

1. **`CAMERA_FOLLOW::Init` 76.32%.** Same 11 virtual calls and field stores;
   reference materializes two zero-CVECTOR temporaries and copies them into
   `m_1C4`/`m_1B8`, with a delayed `add esp,0x14`; ours stores the fields
   directly because an out-of-line constructor call in this TU adds a call
   shape absent from the reference row and scored lower (75.66).
2. **`CAMERA_FOLLOW::Realize` 22.92% (ref frame 0x640 vs ours 0x2d4).** Same
   call multiset (v40x9, v42x5, v50/v59 in Init only, v46/v71/v05/v78, s15,
   s31, s37, s20, s21, 2 Move, 2 trace, 3 acos, 2 throws). The reference has
   many CVECTOR return temporaries/copies in axis/angles/viewPos/localPos/
   dir0/dir1/cand/bestPos and yaw/pitch calculations; our code still uses
   scalar float expressions for most of this function. This is the largest
   remaining source-shape gap.
3. **`CAMERA_FOLLOW::f5` 49.44% (ref frame 0xac vs ours 0x84).** Call counts
   match after sharing the ballistic block (Find x3, v13 x3, v35 x1,
   GetAsyncKeyState x2, v40 x5, v42 x1, v43 x1, event x4, v78 x1, s21 x1,
   s37 x1). Direct `GetAsyncKeyState` bool conversions and mouse/point local
   stack slots/switch-table block layout differ; direct-test variant scored
   47.21 and was reverted to the first-pass `bool ctrl` form.
4. **`CAMERA_FOLLOW::ProcessMessage` 39.14% (ref frame 0x1ac/0x1c8 vs ours
   0xc0).** Same six message cases and same call counts (3 acos, 2 throws, 5
   v40, 2 v42, v75, v77, s21, s37). Reference keeps CVECTOR/axis copies and
   the sea clamp use `fcom` where ours uses scalar floats and `fcomp`; not
   yet rewritten to the reference CVECTOR-local shape.
5. **`CAMERA_FOLLOW::Move` 7.11% (ref 662 ins / 2964 B; frame 0x310 vs ours
   0x24c).** Same 2 s31, 2 s25, 1 s21, 1 v40, 1 CVECTOR ctor and 3 throws;
   vector operators/source now follow the reference expression order, but the
   inline-constructor temporaries around `(b-a)^(c-a)`/`norm` and all local
   stack slots still differ because `c_move.cpp` must use the out-of-line
   `CAMERA_FOLLOW_VEC_OUTOFLINE` constructor path to emit the reference
   `??0CVECTOR@@QAE@MMM@Z` symbol. The first-pass scalar-form row was 7.94,
   but that source did not use the requested CVECTOR expression shape.
6. **`CAMERA_FOLLOW::trace` 45.44% (reccmp strict ref 364 ins vs ours 349;
   ref frame 0x1a8 vs current 0x194).** Structure now follows the reference
   while/edge branches, CVECTOR construction and operator expressions, and
   constructor/operator copy counts follow the reference pattern; remaining
   differences are local stack-slot placement (top pointer slots
   `mesh/tri/tris/verts` and temporary CVECTOR slots are permuted/shifted)
   and register selection (pos/va/vb/vc), plus the non-inlined-constructor
   temporary layers that the reference gets in `d`/`e`/`f` and the cross
   product because its constructor is inlined in that TU.
7. **`CAMERA_FOLLOW_CONTROLS::Find` 77.78% (ref 47 B / 18 ins, ours 47 B / 18 ins).**
   Functionally and size identical; reference keeps the loop pointer at
   `this+0x110` comparing `[ecx-0xC]/[ecx]/[ecx+4]`, ours at `this+0x114`
   comparing `[ecx-0x10]/[ecx-4]/[ecx]`. Swapping the `||` operands moves the
   pointer to `this+0x110` but reverses the field compare order; no clean
   source form produced both. Same residue as accepted `CAM_TWN_CONTROLS::Find`.

## Audit evidence

- `python tools\recon\blindspots.py --module CAMERA_FOLLOW`: inventory 238
  procedures, 34 annotated at start, 0 interior-only, 0
  documented-unannotated, 204 blind (all CRT/library at or after
  `0x10005940`); `gap-unexplained: 3`, 1 with non-padding bytes (`0x10003cdb`
  jump-table edge); no strong structure-only starts; Ghidra 191 / 180
  same-start / 58 IDA-only / 0 Ghidra-only.
- `python tools\recon\structure_audit.py --module CAMERA_FOLLOW`: module
  range has no `code` span; only the 1-byte `unclassified` edge
  `0x10003cdb` inside the `f5` key-up jump-table pointer dword, no strong
  structure-only starts; code spans `0x10007245` and `0x10009385` are CRT
  outside the module range; all other spans are CRT/library.
- `.data`/`.rdata` string constants and float constants remain in reference
  order; `datacmp --all --verbose` confirms 27/27 MATCH and 0 issues.
- `tools/recon/annotations_lint.py reccmp\annotations\CAMERA_FOLLOW.cpp` is
  clean.
