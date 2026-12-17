# VideoCamera - camera entity, HUD overlay and AVI writer first pass

Status: **IN PROGRESS** (2026-12-17). First pass done: **32/32** reccmp
rows implemented and matched; `datacmp` **27 variables / 0 issues**;
`verexp` empty; all five vtables 100%; PE structural missed-method audit
clean in the module range; `blindspots` has no strong structure-only start.
Twenty-six module rows are exact; six rows remain compiler generation
residues (stack frame/colour, x87 local materialization, branch/block
layout, loop peeling, merged failure tails, register choice). Every
reference call, virtual slot, switch arm, field offset, global read, event
format, float/double literal and loop is present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **89.09%**, Progress **89.09%**, Implemented **100.00% (32 / 32)** |
| exact rows | 26/32 function rows at 1.0 + 5 vtables at 100%; open rows: `VideoCamera::Realize` 29.32, `VideoCamera::f5` 65.39, `VideoCamera::ProcessMessage(MESSAGE*)` 52.43, `VideoCamera::Collide` 34.62, `VIDEO_AVI::Open` 57.62, `VIDEO_AVI::Frame` 11.33 |
| `datacmp --all --verbose` | **27 variables, 0 issues**, all MATCH: `g_ll`, `g_target`, `g_island`, `g_model`, `g_fort`, `g_sea`, `g_lKeyDown`, `g_llEnter`, `g_llLeave`, `g_ship`, `g_fireFmt`, `g_cannonball`, `g_videoFmt`, `g_lRecordStart`, `g_lRecordStop`, `g_lKeyUp`, `g_llMsg`, `g_targetMsg`, `g_llMsg2`, `g_seaMsg`, `g_arial`, `g_frames`, `g_size`, `g_record`, `g_aviName`, `_errno`, `__doserrno` |
| `verexp` | empty (exit 0) |
| `vtable` | **5 tables, 100%**: `VIDEO_BASE` `0x1000a110`, `Entity` `0x1000a13c`, `VideoCamera` `0x1000a160`, `VIDEO_HUD` `0x1000a1fc`, `VIDEO_AVI` `0x1000a208` |
| `.text` | ref `0x8dd2`, accepted/analysis `0x8db6`; analysis parity `.text 0x8db6 bytes on both sides` (`build_debug_vc6.py --target VideoCamera`) |
| `.rdata` | ref `0xd74`, accepted `0xd74`, analysis `0xd94` (debug-directory shift); module constant pool follows reference values |
| `.data` | ref `0x2360`, accepted/analysis `0x2340`; module initialized block `0x1000b030..0x1000b0f4` byte-identical (25 named string arrays in reference order, including the dead `g_frames`/`g_size`/`g_record`); `_errno` `0x1000bdfc` / `__doserrno` `0x1000be00` present and MATCH; remaining size difference is CRT closure |
| `.reloc` | ref `0x886`, accepted/analysis `0x878` |
| toolchain | VS6 **SP3** (`0x0b20ff` build `8447` module objects x4 = **4 TUs**) + RTM `VC98\LIB`, `/ML`, `/GX-`; `CL.EXE` 12.00.8168, `C1`/`C1XX` 12.00.8472, `C2` 12.00.8447, `LINK` 6.00.8447; target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`, `libs` `vfw32.lib`; fingerprint `COUNT-DIFF` (all Rich key sets identical, ref-only/ours-only empty; only unmarked product `0x01` count `68/64` differs, CRT closure) |
| analysis parity | `.text 0x8db6 bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target VideoCamera`) |
| structure audit | module range `0x10001000..0x10003e50` (first library body `??3@YAXPAX@Z` at `0x10003e50`): only one span, `0x10003df6` size 2 padding; **0** `code`/`unclassified` spans and **0** strong structure-only starts. Four outside-IDA weak starts (`0x10002e9c`, `0x10003df8`, `0x10005489`, `0x10008b98`), **0 strong**; `blindspots`: `gap-unexplained: 4 (1 with non-padding bytes)`, 168 blind procedures all CRT/library, Ghidra 165/165 same-start, structure 762 starts / 198 IDA reached / 195 confirmed, 1576 unexplained bytes / 41 spans |
| annotations lint | clean (exit 0) |

## Toolchain, flags and TU split

The module's Rich entries are the SP3 module set (`0x0b20ff` build `8447` x4)
with RTM CRT objects (`0x0a1fe8`/`0x0b1fe8` build `8168`), matching the
shared VC6 SP3 setup. `/Ob2` is required so the scalar deleting destructors
and `InitFont`/`CreateEntity` inline; `/Ob1` or removing `/Ow` breaks
destructor/vtable rows. `/Og` is required: removing it drops the module to
24.82% (Collide 10.30, Realize 6.50, Frame 4.36). Target flags are
`["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Gy","/Ow"]`; `vfw32.lib`
supplies the AVIFile imports and its 10 import thunks.

The reconstructed split is four TUs:
`a_base.cpp` (`VIDEO_BASE` ctor/methods, `MoveTo`), `b_camera.cpp`
(string globals, `CreateEntity`, `VideoCamera` destructor/Init/Realize/f5/
ProcessMessage/Collide), `c_font.cpp` (`VIDEO_HUD`), `d_avi.cpp`
(`VIDEO_AVI`). `CreateEntity` lives in `b_camera.cpp` and `MoveTo` in
`a_base.cpp`; under `/Ob2` the cross-TU boundary keeps the base ctor and
`MoveTo` from being inlined where the reference calls them.

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target VideoCamera`: **223** bodies,
**39 module**, **180 library**, **4 unknown**; export `0x10001150` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The catalogue
`reccmp/annotations/VideoCamera.cpp` has 42 `FUNCTION` markers (32 reccmp
rows plus the 10 AVIFile import thunks at `0x10009d90..0x10009dc6`),
12 `LIBRARY` markers, 27 `GLOBAL` markers and 5 `VTABLE` markers.
`ref_inventory --check-catalogue reccmp\annotations\VideoCamera.cpp` exits 0
with `module bodies: 39, marked: 54` and no missing module body; the review
list is the 12 library markers plus the two folded unknown destructors noted
below.

Folded survivors use the current PDB names: `0x10001050`
`?CreateState@Entity@@UAEKKK@Z`, `0x10001060` `?f5@Entity@@UAEKKKK@Z`,
`0x10001070` `??_GEntity@@UAEPAXI@Z`, `0x10001090`
`?Init@Entity@@UAEKPAX@Z`, `0x100010a0` `?Realize@Entity@@UAEKK@Z`,
`0x10003770` `??_EVIDEO_HUD@@UAEPAXI@Z`, `0x100038a0`
`??_GVIDEO_AVI@@UAEPAXI@Z`. `__access` at `0x10003f8b` is implemented via
the CRT `_access` call and contributes a 100% row; `_errno`/
`__doserrno` and the `__dosmaperr` library marker complete its diff.

All four inventory `unknown` entries are accounted for:

- `0x10002f24` (1386 bytes): the 108-byte byte-index switch table at
  `0x10002f24` followed by the actual `ProcessMessage` body at
  `0x10002f90`; it is not a separate function. `ProcessMessage` is marked
  and implemented at `0x10002f90`.
- `0x10003770` (41 bytes): `VIDEO_HUD` scalar deleting destructor;
  implemented and marked as `??_EVIDEO_HUD@@UAEPAXI@Z` (row 100%).
- `0x100038a0` (101 bytes): `VIDEO_AVI` scalar deleting destructor;
  implemented and marked as `??_GVIDEO_AVI@@UAEPAXI@Z` (row 100%).
- `0x10003edd` (174 bytes): continuation of the CRT `_acos` body that starts
  at `0x10003ed4`; library CRT code, not game code.

## Open rows and residue evidence

The six non-exact rows are source-generation residues, not missing logic.
For every row the reference call-site/virtual-slot multiset and the float/
double constant multiset were compared against our compiled body:

| row (ref address) | score | call and constant check | residue |
|---|---:|---|---|
| `VideoCamera::Realize` `0x10001470` | 29.32 | 39/39 calls exact; 12 virtual slot counts exact: slots `2c`x2, `24`x1, `b8`x1, `3c`x2, `11c`x1, `14`x1, `a0`x8, `50`x1, `54`x1, `94`x3, `a8`x5, `138`x1; direct `Frame`, `WriteFrame`, `Close`, `Tick`, `Collide`x2, `MoveTo`x2, `GetAsyncKeyState`, `__CIacos`x3. All float literals match (0.001, 1.5, 0.3, 1.2, 0.2111111, 0.2, 0.15x4, 0.06x3, 1.0, 1.01x3, 2.0, 0.1, 0.03x5); double comparisons `0.0`x4 and `1.0`x1 restored. Only two extra constant-zero loads remain. | Reference keeps an EBP frame (`sub esp,0x14c`) and spills the mesh-collision temporaries; our VC6 build allocates a `0x104` ESP frame with fewer named collision locals, so most stack operands and x87 scheduling differ. Branch layout was inverted to match reference `if (m_1AD != 0)` fall-through first; all branches/calls present. |
| `VideoCamera::f5` `0x100023b0` | 65.39 | 11 virtual slot counts match exactly: slots `b8`x5, `a0`x6, `94`x2, `54`x1, `a8`x1, `ac`x1, `bc`x1, `8c`x1, `134`x3, `f0`x2, `138`x2. Direct calls match logically: `_sprintf`, `__access`, `GetAsyncKeyState`, `ShowCursor`x2, `Open`, `Close`. Ref has 32 static call sites, ours 34 because VC6 peels the first filename-loop iteration into two static `sprintf`/`_access` sites; same runtime loop. Constants match (2.0x2, double 0.0, 0.3333333x3, 0.3, 0.8333333, 0.25, 0.67, -1.6, 0.5, 0.32, -0.4); the only literal materialization difference is three f32 zero loads for the triangle-vertex accumulators vs reference `mov 0`/`fld` stack temps. | Reference places more locals in an EBP frame and keeps distinct block layout; our switch/shared-tail layout and register choice differ. Fixed during pass: key-up event has one trailing vararg (`..., g_lKeyUp, 0`), not two; `m_1B4` zero-sum test uses double `0.0`; triangle-average x87 order matches reference (`sz,sy,sx` declaration order). |
| `VideoCamera::ProcessMessage` `0x10002f90` | 52.43 | 15/15 calls exact: slots `b8`x2, `a0`x4, `94`x1, `a8`x1, `2c`x1, `12c`x1, `134`x1, `8c`x1, `__CIacos`x3. Constants 2.0/0.1/0.0 exact. | Reference has a `0x28` frame and retains three dead stores of `message->head` fields (`id`, `source`, `command`) into unused slots; our code reads the switch type and payload directly with a `0x1c` frame (cleaner, no dummy locals). Event/type branches and math are all present; remaining differences are stack slots, expression order, and branch layout. |
| `VideoCamera::Collide` `0x100034b0` | 34.62 | 1/1 call exact (virtual slot `54`). Constants exact: double `0.0`, `999.9990234`x2, `1.0`. | Reference uses a `0x2c` frame and spills the four edge cross-product locals and two triangle-normal intermediates to stack; our VC6 build keeps them on the x87 stack with a `0x10` frame. Local declaration order was aligned to reference evaluation (`v12,v13` first), and the compare uses double `0.0`. All edge/triangle/normal/plane/hit branches are implemented. |
| `VIDEO_AVI::Open` `0x10003970` | 57.62 | No virtual calls; logical call sequence matches: `GlobalUnlock`, `GlobalFree`, `AVIStreamRelease`x6, `AVIFileRelease` on all four logical paths, `AVIFileOpenA`, `SetRect`, `AVIFileCreateStreamA`, `AVISaveOptions`, `AVIMakeCompressedStream`, `AVIStreamSetFormat`, `GlobalAlloc`, `GlobalLock`. Reference has 20 static direct call sites, ours 19 because VC6 merges the `AVIFileCreateStreamA`-failure and `GlobalLock`-failure tail blocks into one shared `AVIFileRelease` site. No float literals. | `xor ebx,ebx`/`cmp ...,bl` register selection and `m_bih`/`psi` field-store scheduling differ; stride mask is `0xfffffffc` vs reference's narrowed `0x1ffffffc` (same value after `shr 3`). All open/compress/format/allocation paths present. |
| `VIDEO_AVI::Frame` `0x10003c30` | 11.33 | No calls, no constants. All four format cases present with identical masks/shifts/byte writes: format 1 masks `0x1f`/`0x3e0`/`0x7c00` shifts 3/6/1 and stride 2->3; format 2 masks `0x1f`/`0x7e0`/`0xf800` shifts 3/5/0; formats 3/4 copy 16-bit + byte with dst stride 3/4 and src stride 3. | Reference keeps an EBP frame and uses 32-bit shifts with `cl`/`bh`/`ah` high-byte writes; our build uses an ESP frame, a local union for byte extraction, and a pre-offset destination pointer (`[esi-2]`/`[esi-1]`/`[esi]`). Semantically identical; jump table at `0x10003df8` explains the outside-IDA weak start. |

## Audit notes

- `blindspots.py --module VideoCamera`: 223 procedures, 53 annotated at
  start + 1 interior, 168 blind procedures (all CRT/library/startup, largest
  `__output` 1825 bytes), `gap-unexplained: 4 (1 with non-padding bytes)`
  — the four inventory unknown spans listed above. No strong structure-only
  start.
- `structure_audit.py --module VideoCamera`: module range
  `0x10001000..0x10003e50` has only a 2-byte padding span at `0x10003df6`
  (alignment NOPs after `Frame`); no `code` or `unclassified` span and no
  strong structure-only start. The weak outside-IDA starts are
  `0x10002e9c` (byte-index switch table used by `f5` at `0x10002402`),
  `0x10003df8` (`Frame` jump-table data) and `0x10005489`/`0x10008b98`
  (CRT-region false starts).
- `annotations_lint.py reccmp\annotations\VideoCamera.cpp`: exit 0.
- No commits were made for this target before this pass; `tools/recon/targets.json`
  carries only the VideoCamera row changes (`libs: ["vfw32.lib"]` and the
  cflags above). `plan.md` and `docs/INDEX.md` were not edited.
