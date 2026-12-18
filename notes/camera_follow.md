# CAMERA_FOLLOW - follow camera entity first pass

Status: **IN PROGRESS** (2026-12-19). First pass done: **21/21** catalogued
module bodies implemented and matched; `datacmp` **27 variables / 0 issues**;
`verexp` empty; all three module tables 100%; PE structural missed-method
audit has no strong structure-only start in the module range (one documented
jump-table-edge span). Fourteen function rows are exact; seven rows remain
compiler source-shape / stack-slot / temporary-copy residues. Every reference
call site, switch arm, field offset, global read, event format, constant and
catch handler is present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **80.14%**, Progress **80.14%**, Implemented **100.00% (21 / 21)** |
| exact rows | 14/21 functions at 1.0 + 3 vtables at 100%; open rows: `CAMERA_FOLLOW::Init` 76.32, `Realize` 22.92, `f5` 49.44, `ProcessMessage(MESSAGE*)` 39.14, `Move` 7.94, `trace` 9.44, `CAMERA_FOLLOW_CONTROLS::Find` 77.78 |
| `datacmp --all --verbose` | **27 variables, 0 issues**, all MATCH: 5 function-name strings, 20 `.data` strings (including dead `g_llE`), `g_log`, `g_eventData`; module `.data` block bytes and zero BSS pair match |
| `verexp` | empty (exit 0) |
| `vtable` | **3 tables, 100%**: `CAMERA_FOLLOW_BASE` `0x1000c0d0`, `Entity` `0x1000c0fc`, `CAMERA_FOLLOW` `0x1000c218` |
| `.text` | ref `0xae4a`, accepted/analysis `0x961a` (analysis parity equal: `0x961a` both sides); module prefix ref `0x10001000..0x10005940`, ours `0x10001000..0x10004a9d` |
| `.rdata` | ref `0x1046`, accepted `0xf36`, analysis `0xf56` (debug-directory shift); function-name strings and float constants are in reference order, addresses shifted by link layout |
| `.data` | ref `0x24f8`, accepted/analysis `0xfa0`; module initialized block and zero BSS pair match by symbol; remaining difference is CRT closure |
| `.reloc` | ref `0xb0c`, accepted/analysis `0x8d4` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects x4 = **4 TUs**) + RTM `VC98\LIB`, `/ML`, `/GX-`; `CL.EXE` 12.00.8168, `C1`/`C1XX` 12.00.8472, `C2` 12.00.8447, `LINK` 6.00.8447; fingerprint `LIB-DIFF` (all module objects `0x0b20ff` 4/4 match; one ref-only library entry `0xc1c7b`, CRT closure) |
| target flags | `tools/recon/targets.json` CAMERA_FOLLOW row set to `["/Od","/Og","/Oi","/Ot","/Oy","/Ob1","/Gs","/Gy","/Ow"]` (same family flags as `cam_twn`); `/Ob2` tested and gave identical row values, `/Ob1` kept |
| annotations lint / catalogue | clean; `ref_inventory --check-catalogue`: `module bodies: 21, marked: 34`, no missing module body; 13 LIBRARY markers reviewed on non-module bodies |
| structure audit | module range `0x10001000..0x10005940`: no `code` span and no strong structure-only start; one 1-byte `unclassified` span `0x10003cdb` at the last byte of the `f5` key-up jump-table dword (same edge false positive class as `Cinema`); weak outside-IDA starts only `0x10003cc0`, `0x10003cdc` (switch tables) and `0x1000ab58` (CRT); `blindspots`: `gap-unexplained: 3 (1 with non-padding bytes)`, 204 blind procedures all CRT/library at/after `0x10005940` |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target CAMERA_FOLLOW`: **249** bodies,
**21 module**, **212 library**, **16 unknown**; export `0x10001140` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The 16 unknowns are:
- five interior catch/SEH funclets per big try body (`0x10003185`/`0x100031c2`
  in `Realize`, `0x10003c6d`/`0x10003ca7` in `f5`,
  `0x1000465b`/`0x10004695` in `ProcessMessage`,
  `0x100051fe`/`0x1000523b` in `Move`, `0x100058af`/`0x100058ec` in
  `trace`), not separate functions;
- `0x10003d18` (40 bytes) inside the `f5` switch-table region;
- five 10-byte SEH thunks at `0x1000be00..0x1000be40`.

The catalogue marks 21 `FUNCTION`, 13 `LIBRARY` (`??3`, `__fpmath`,
`__cfltcvt_init`, `??2`, `__CxxThrowException@8`, `__CRT_INIT@12`,
`DllEntryPoint`, `_DllMain@12`, `__CIacos`, `__ftol`, `_strcpy`, `_memset`,
`_memcpy`), 27 `GLOBAL` and 3 `VTABLE` markers. `0x100013d0` is catalogued
with the PDB survivor `??_ECAMERA_FOLLOW@@UAEPAXI@Z` (the scalar/vector
deleting-destructor aliases share the body; `??_G` resolves to the same body
but the linker's PDB keeps the `??_E` name here). `CAMERA_FOLLOW_BASE::f4` is
defined in `a_base.cpp` and linked at `0x10001140` in our image, catalogued at
its reference address `0x100046b0`; the base `Realize`/`ProcessMessage` folded
ret-4 zero body is catalogued as `?Realize@CAMERA_FOLLOW_BASE@@UAEKK@Z`.

## Source layout and reconstructed objects

Four translation units: `a_base.cpp` (base class + Entity stubs),
`b_camera.cpp` (export, Init, Realize, f5, ProcessMessage + all module
strings/globals), `c_move.cpp` (Move), `d_trace.cpp` (CVECTOR ctor, Find,
trace). `CAMERA_FOLLOW.h` contains all local engine structures:

- `CVECTOR` 3 floats with inline operators `+ - * / ^ | ~ ! = += -=` and an
  out-of-line three-argument constructor `0x10005260` (its body is exact).
- `CAMERA_FOLLOW_BASE : Entity` size `0x158` (same base layout as
  `CAM_TWN_BASE`/`FORT_BASE`): `+0x004 id`, `+0x00C flags`, `+0x010 handle=-1`,
  `+0x018=1`, `+0x020 target/old object id`, `+0x034 event long`,
  `+0x040`, `+0x050`, `+0x084 matrix[16]`, `+0x104 m_104[3]`,
  `+0x140 pos[3]/pitch/yaw/roll`.
- `CAMERA_FOLLOW : CAMERA_FOLLOW_BASE` size `0x204`:
  `+0x158 GAMEINFO*`, `+0x15C sensitivity 0.002`, `+0x160/164/168 ids`,
  `+0x16C distance`, `+0x170 targetIds[16]`, `+0x1B0/1B1/1B2 flags`,
  `+0x1B4 follow distance`, `+0x1B8 saved pos`, `+0x1C4 camera pos`,
  `+0x1D0 event id`, `+0x1D4/1D8 rotation/fov`, `+0x1DC/1DD keys`,
  `+0x1E0 input bits`, `+0x1E4 init flag`, `+0x1E8/1EC yaw/pitch offsets`,
  `+0x1F0 coordinator`, `+0x1F4 API`, `+0x1F8 service (context 2)`,
  `+0x1FC view service (context 3)`, `+0x200 controls table`.
- `CAMERA_ENTITY` matches the engine entity layout used by `VideoCamera`
  (`+0x08 id`, `+0x10 handle`, `+0x50 owner`, `+0x84 matrix[16]`,
  `+0x108 unk_108`, `+0x134 radius`, `+0x140 pos[3]`, `+0x14C pitch`,
  `+0x150 yaw`, `+0x154 roll`).
- `CAMERA_FOLLOW_MESSAGE` overlays `MESSAGE` payload as six dwords/floats at
  `+0x10` (`MESSAGE::reserved` first).
- Interface classes `CAMERA_FOLLOW_API` (slot indices `v00..v78`, event at
  `+0xB8` through `VAPI_EVENT_OF`), `CAMERA_FOLLOW_SERVICE` (`s15`, `s20`,
  `s21`, `s25`, `s31`, `s37`), `CAMERA_FOLLOW_VIEW_API` (`v05` at `+0x14`),
  `CAMERA_FOLLOW_COORDINATOR` (`v13` at `+0x34`),
  `CAMERA_FOLLOW_SEA` (`GetHeight` at `+0x2C`), `CAMERA_FOLLOW_CONTROLS`
  (96 x 0x14 entries at `+0x104`).

## Behaviour verified against ref

- `Init` performs the reference call chain: `v12` log, `v50(2)`/`v59` service,
  `v50(3)`/`v59` view, `v60(-1)` then event `0xBD4` on the dispatch object
  (with `g_eventData` as the format pointer), `v77(2,0)`, `v62(1,id,2)`,
  `v71(0,&desc)`, `v31()` gameinfo, field defaults and `v77/v62` ordering.
- `Realize` implements both free/follow modes: fov ramp `0.3..1.2`,
  `s15`, `v71(mode=8,scale)`, `v05(pos,angles)`, targetIds
  `island/model/fort`, free keys (`m_1E0` bits), object follow distance/clamp
  `1.0/radius`, `v78(0)==2`, sea `GetHeight+0.1`, `s15(0.03)`, `s31` probe
  loop (up to 0x14 `Move` steps), orientation yaw/pitch `acos` clamp, and the
  follow branch with `s20/s21` triangle ray test, `trace`, sea clamp, `s37`
  calls. Calls: 9 `v40`, 5 `v42`, 2 `Move`, 2 `trace`, 3 `acos`, 2 throws —
  all match reference counts.
- `f5` handles the coordinator cache, Ctrl+L ship sync, Ctrl+F target
  select/clear, shared ballistic event `0xE` with format `l_fff_ff_ff` and
  args `m_34, m_b4, m_b8, m_bc, -m_104[0], m_104[1], 8.0, 50.0`, control key
  Find cases 9/10/11/21/35/36/37/40, key up arm, and mouse look with
  `GAMEINFO::flags` inversion and pitch/yaw clamps.
- `ProcessMessage` implements types `0x0E` (6 words), `0x13` (target follow,
  sea clamp, view orientation), `0x14` (sensitivity), `0x17` (v77(2,0)),
  `0x7EA` (first word selects target/entity switch: class/owner sync or mesh
  center), `0x7ED` (event 13). All reference call counts match (3 `acos`,
  2 throws, 5 `v40`, 2 `v42`, etc.).
- `Move` queries `s31` twice (24/28 entries), temporarily switches `s25`,
  calls `s21` part `info>>16`, throws `g_geometryError` on null mesh,
  transforms the triangle by entity matrix, computes normal/plane/ray
  intersection, and re-probes the candidate point; same 2 `s31`, 2 `s25`,
  1 `s21`, 1 `v40`, 1 CVECTOR ctor and 3 throw calls as reference.
- `trace` walks `s21` mesh triangles, performs the 2D edge-side test and
  full 3D normal/plane calculation, writes output pointers and returns the
  reference `(2*v29)/(v29-v83)-1` value (or `999.9990234375f` at end).
- `Find` is the 96-entry stride-0x14 lookup (`unk_00`, `unk_0C`, `unk_10`).

## Residues (all rows open in `reports/reccmp/CAMERA_FOLLOW.json`)

All seven open rows have the same semantic call/field/constant coverage as
the reference; differences are source-level temporary materialisation and
VC6 stack-slot/register allocation. No reference call or field write is
missing.

1. **`CAMERA_FOLLOW::Init` 76.32% (ref 159 ins / 601 B, ours 145 ins / 534 B).**
   Same 11 virtual calls and field stores. Reference materialises two zero
   `CVECTOR` temporaries at `esp+0x20..0x28` (frame `0x70`, delayed `add
   esp,0x14` after the event result) and loads `m_1F4->v77`/`v62` with a
   different register/schedule; ours stores the six zero fields directly and
   cleans the event stack at the call (`0x64` frame). Tried two explicit
   zero `CVECTOR` locals; it dropped to 75.66 and was reverted. Stack-slot /
   schedule residue.
2. **`CAMERA_FOLLOW::Realize` 22.92% (ref 1580 ins / 7627 B, ours 1237 ins /
   5757 B).** Same call multiset (`v40`x9, `v42`x5, `v50/59` in Init only,
   `v46`x1, `v71`x1, `v05`x1, `v59/60` etc., `s15`/`s31`/`s37`/`s20`/`s21`,
   2 `Move`, 2 `trace`, 3 `acos`, 2 throws) and same `this` field set. The
   reference keeps many `CVECTOR` return temporaries and copies (extra 260
   `mov`, 13 `fst`, 25 `fstp`, 26 `fld`), giving a `0x640` frame; ours uses
   scalar/CVECTOR-locals directly (`0x2d4` frame) with the same float
   operations. Source/temporary stack-layout residue, not missing branches or
   handlers.
3. **`CAMERA_FOLLOW::f5` 49.44% (ref 671 ins / 2784 B, ours 717 ins / 2800 B).**
   All call counts now match after sharing the single ballistic block
   (`Find`x3, `v13`x3, `v35`x1, `GetAsyncKeyState`x2, `v40`x5, `v42`x1,
   `v43`x1, event `v46`x4, `v78`x1, `s21`x1, `s37`x1). Remaining
   differences: the reference tests `GetAsyncKeyState` SHORT directly at the
   two sites, ours converts the second result to a `bool` for the shared
   `ctrl` test (extra `neg/sbb` pair); local mouse/point stack slots and
   switch-table block layout differ (`0xac` vs `0x84` frame).
4. **`CAMERA_FOLLOW::ProcessMessage` 39.14% (ref 590 ins / 2414 B, ours 433
   ins / 1709 B).** Same six cases, 3 `acos`, 2 throws, 5 `v40`, 2 `v42`,
   `v75`, `v77`, `s21`, `s37` and event calls. Reference uses intermediate
   CVECTOR/axis copies and x87 `fcom` form for the sea clamp; ours uses scalar
   floats and `fcomp`, with fewer temporary `mov`s (105 fewer `mov`, 8 fewer
   `fstp`; frame `0x1ac` vs `0xc0`). Branch/handler set matches.
5. **`CAMERA_FOLLOW::Move` 7.94% (ref 662 ins / 2964 B, ours 539 ins / 2290
   B).** Same 2 `s31`, 2 `s25`, 1 `s21`, 1 `v40`, 1 CVECTOR ctor, 3 throws;
   same matrix transform, normal/plane, ray/candidate math. Reference
   materialises every CVECTOR operator result into two stack copies (99 more
   `mov`s, 7 more `fst`, 8 more `fld`); ours has the clean vector expression
   with fewer temporary slots and a different stack frame (`0x310` ref vs
   `0x1d4`). Tried CVECTOR expression form already (this version); remaining
   gap is stack-slot/register allocation only.
6. **`CAMERA_FOLLOW::trace` 9.44% (ref 385 ins / 1669 B, ours 335 ins / 1357
   B).** Vector-local form using CVECTOR operators, explicit edge branches
   (no `%3` idiv), same 1 `s21` call, same edge-side test and normal/plane
   expression. Reference retains more CVECTOR copies (`mov` 167 vs ~125) and
   larger frame (`0x1a8` vs `0x15c`); the remaining diff is temporary
   materialisation/stack-slot/register choice.
7. **`CAMERA_FOLLOW_CONTROLS::Find` 77.78% (ref 47 B / 18 ins, ours 47 B / 18
   ins).** Functionally and size identical; reference keeps loop pointer at
   `this+0x110` comparing `[ecx-0xC]/[ecx]/[ecx+4]`, ours at `this+0x114`
   comparing `[ecx-0x10]/[ecx-4]/[ecx]` with an earlier branch layout. This
   exact 77.78 residue is the same one recorded for the identical
   `CAM_TWN_CONTROLS::Find` in `notes/cam_twn.md`.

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
  structure-only starts; the two `code` spans (`0x10007245`, `0x10009385`)
  are CRT (`__check_overflow_exit`, `__seh_longjmp_unwind`) outside the
  module range; all other spans are CRT/library.
- `.data`/`.rdata` string constants were declared in reference order;
  `datacmp --all --verbose` confirms 27/27 MATCH and 0 issues.
- `tools/recon/annotations_lint.py reccmp\annotations\CAMERA_FOLLOW.cpp` is
  clean.
