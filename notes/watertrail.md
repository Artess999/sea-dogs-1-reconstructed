# WATER TRAIL - reconstruction record

Status: **IN PROGRESS** (2026-12-17). First pass complete: **45/45**
inventory module bodies implemented and matched, plus the two
IDA-misnamed scalar deleting destructors (`TRAIL_POINT` `0x100017a0` and
`TRAIL_PARTICLE` `0x10001c40`) = **47/47** catalogued module `FUNCTION`
rows (`Implemented == function_count`); `datacmp` **35 variables / 0
issues**; `verexp` empty; all **6 vtables 100%**; PE structural audit clean
in the module code range. Thirty-one function rows are exact; sixteen
rows are open source-form/scheduling/register-allocation residues or the
documented `BuildStrip` `int3` caveat. No raw pointer arithmetic, dummy
variables, artificial volatility, inline assembly, cast chains or
`COMMON_H` edits were added. The two extra `FUNCTION` markers correspond
to library-class inventory bodies whose IDA names are the CRT facet
signature; they are the module's scalar deleting destructors.

The three scalar deleting destructors (`WATER_TRAIL_CORE` `0x100011a0`,
`TRAIL_POINT` `0x100017a0`, `TRAIL_PARTICLE` `0x10001c40`) are now exact.
They require target flag `/Ob2` (the reference inlines the out-of-line
virtual destructors into `??_G`) plus the reference's five-TU split so
cross-class calls stay out-of-line: `a_base.cpp` (base + data), `b_core.cpp`
(`WATER_TRAIL_CORE`), `c_points.cpp` (`TRAIL_POINT`, `TRAIL_PARTICLE`,
`BuildStrip`), `d_helpers.cpp` (clip/line/projection helpers), `e_entity.cpp`
(`WATER_TRAIL` + `CreateEntity`). With `/Ob2` in one combined TU the compiler
also inlined `TRAIL_POINT::Update`/the destructors into their cross-class
callers and emptied several helper bodies; splitting the TUs restores every
reference symbol. After the move the ICF survivor names changed:
`0x10001050` is `??_EWATER_TRAIL_BASE@@UAEPAXI@Z` and `0x10001090` is
`?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` in our PDB, and the catalogue
uses those folded names.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **92.51%**, Progress **92.51%**, Implemented **100.00% (47 / 47)** |
| exact rows | **31 / 47** function rows at 100% + **6 / 6** vtables at 100% (37 / 53 JSON function+vtable rows); 16 open function rows listed below |
| `reccmp-datacmp --all --verbose` | **35 variables, 0 issues** (all MATCH) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **6 tables, 100%**: `WATER_TRAIL_BASE` `0x1000a0a0`, `Entity` `0x1000a0cc`, `WATER_TRAIL_CORE` `0x1000a0f0`, `TRAIL_POINT` `0x1000a10c`, `TRAIL_PARTICLE` `0x1000a168`, `WATER_TRAIL` `0x1000a180` |
| `.text` | ref **`0x8e12`**, accepted/analysis **`0x8d22`** (-`0xf0`); analysis parity `.text 0x8d22 bytes on both sides` |
| `.rdata` | ref **`0xaa3`**, accepted **`0xa93`**, analysis **`0xab3`** (debug-directory shift on analysis) |
| `.data` | ref **`0x4d260`**, accepted/analysis **`0x4d460`** (+`0x200`; BSS/linker layout differs, data matches by name via `datacmp`) |
| `.reloc` | ref **`0xd58`**, ours **`0xd34`** |
| toolchain | VS6 SP3 (`0x0b/8447` module objects x5) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`COMPILER-MATCH`** (all 7 entries identical, 0 ref-only/ours-only) |
| target row | `tools/recon/targets.json`: DLL `WaterTrail.dll`, `libs` `[]`, `/Ow /Ob2`; five translating units `a_base.cpp`, `b_core.cpp`, `c_points.cpp`, `d_helpers.cpp`, `e_entity.cpp` keep the reference 5 Rich module objects |
| analysis parity | `.text 0x8d22 bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target WaterTrail`) |
| structure audit | module code range `0x10001000..0x10003e10` = first module `FUNCTION` to first `LIBRARY` (`??3`): **1** span, `0x10002501` size 47, class **padding** (`gap immediately after a walked body`); **0** code/unclassified spans in the module range; `structure_only_strong` empty, one weak outside-IDA start `0x10009118` (CRT; 0 strong). All other 47 audit spans are above the module range (first at `0x10006f57`; `padding=803B/30s`, `data=62B/2s`, `code=2024B/4s`, `unclassified=720B/12s`). `blindspots`: 54 annotated at start, 0 interior only, 201 blind procedures (CRT/library), `gap-unexplained: 1 (0 with non-padding bytes)`, Ghidra 162 procedures / 160 same-start / 95 IDA-only / 0 Ghidra-only |
| catalogue | `ref_inventory --check-catalogue`: **45 module bodies, all marked, no missing body**; annotation has **47 FUNCTION**, **7 LIBRARY**, **35 GLOBAL**, **6 VTABLE** markers; `annotations_lint.py` clean (exit 0). The 47 `FUNCTION` markers are 45 inventory module bodies + 2 scalar deleting destructors (`0x100017a0`, `0x10001c40`); `ref_inventory` lists those two as library-class `??_Gfacet@locale@std@@UAEPAXI@Z_0/_1` (expected review entries) |

The 47 `FUNCTION` markers are UTF-8 and not compiled. The 7 `LIBRARY`
markers cover first library body `??3` at `0x10003e10`, `_rand`, `__ftol`,
`__CIpow`, `_pow`, `??2` at `0x100040dd`, and the startup helper
`__DllMainCRTStartup@12` at `0x100041a3` (reference inventory names it
`DllEntryPoint`). Excluding the startup helper from the `--nolib` rows is
why the function count is 47 rather than the earlier 48 (the extra row was
never a module body).

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target WaterTrail`: **257** bodies,
**45 module**, **212 library**, **0 unknown**; export `0x10003140` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`.

Module layout recovered from the reference:

- `WATER_TRAIL_BASE : Entity`, size `0x158` (matrix, 6-float value array,
  id/handle/flags fields); 10 virtual slots (base slots plus `SetValue`,
  `Set6`), vtable `0x1000a0a0`.
- `WATER_TRAIL_CORE`, size `0x411c` (`m_counts[64]`, `TRAIL_POINT
  m_points[128]` at `+0x104`, 256 `TRAIL_CORE_VERTEX` at `+0x2104`,
  threshold/timing fields), vtable `0x1000a0f0`.
- `TRAIL_POINT`, size `0x40`, virtual vtable `0x1000a10c`; `TRAIL_PARTICLE`,
  size `0x50`, vtable `0x1000a168`.
- `WATER_TRAIL : WATER_TRAIL_BASE`, size `0x4ccc` (`m_core` at `+0x164`,
  `TRAIL_PARTICLE m_particles[32]` at `+0x4280`, world/trail state at
  `+0x4c80..+0x4cc8`), vtable `0x1000a180`.
- Module data in `a_base.cpp`: 35 globals (texture ids/names, coordinator
  strings, line/clip buffers, candidate indices, 2048-entry triangle/index
  buffers, render descriptor and color pointer). Reference addresses are
  kept in the catalogue; BSS symbol order is linker-dependent and matches
  by name through `datacmp` (0 issues).

## Non-exact function rows

All 31 other function rows are exact 100% (base/Entity folded stubs, core
ctor/destructor/render/field setters, point/particle ctor/destructor/update,
clip/line/projection helpers, `CopyXYZ`, `Eval` overloads,
`IntersectClipVertices`, `ProjectVertexD10`, `FinishVertexFA0`,
`WATER_TRAIL_CORE`/`TRAIL_POINT`/`TRAIL_PARTICLE`/`WATER_TRAIL` scalar
deleting destructors and all six vtables). Remaining rows:

| ref address | body | row | reason / status |
|---|---|---:|---|
| 0x10001210 | `WATER_TRAIL_CORE::Update` | 31.30 | Source-form/stack-frame/register tie-break: 194 vs 166 lines; reference allocates `sub esp,0x3c` and keeps the bisection endpoint copies in stack slots, ours uses `0x20` and reuses registers; all arithmetic, midpoint bisection, `Spawn` loop, frame division and state writes match the reference pseudocode. No missing handler/statement. |
| 0x100015f0 | `WATER_TRAIL_CORE::Spawn` | 96.83 | Two-line register initialisation order (`test/mov` setup vs `mov dl,1`); logic identical. |
| 0x100017d0 | `TRAIL_POINT::Reset` | 77.91 | Stack-slot/FPU expression scheduling (`v33`/`v30`, `v15`, `v27`, `v22`, `m_10`) and rand-call interleaving; every formula, constant and field write matches the pseudocode. |
| 0x10001ac0 | `TRAIL_POINT::Append` | 75.13 | Changed to reference `void` return (callers ignore it) to remove the artificial return-value spill; remaining lines are FPU/field-store scheduling and the green-channel stack spill. Semantics match. |
| 0x10001c70 | `TRAIL_PARTICLE::Update` | 89.42 | Loop-exit/branch layout and register order around the tail-pruning loop; formulas and linked-list pruning match. |
| 0x10001db0 | `TRAIL_PARTICLE::Render` | 88.56 | Render-descriptor/index init scheduling and candidate-loop register order. Candidate bound compares against `(int *)&g_579D4` (the reference end symbol); no semantic difference. |
| 0x10002130 | `BuildStrip` | 48.04 | Source-form/stack-frame/register allocation and branch layout differ; all geometry, line clipping, candidate drop/swap, fan triangulation, projections and diffuse packing follow the reference. **Caveat:** reference contains a literal `int3` at `0x10002500` in the degenerate zero-length-first-edge branch; the no-inline-assembly rule forbids emitting it, so our code takes the normal zero-length fallback there. That byte also creates the reference structural audit's single padding-class span `0x10002501..0x10002530` (47 bytes). `#pragma optimize("y", off)` is scoped to this function to force the reference EBP frame (the reference's inline debug trap/frame pointer is the likely original cause); it is the only pragma in the module. |
| 0x10002e00 | `ProjectVertexE00` | 81.17 | FPU outA/outB spill ordering and branch layout; fixed to the reference `(g_579DC & 4)` branch: `x1/z1` with `g_579D8` zero guard when clear, `x2/z2` without guard when set; u/v math matches. |
| 0x10002fe0 | `ClipPolygon` | 89.58 | Output-loop pointer/`CopyXYZ` inline scheduling and `flags`/`count` unsigned loop form; formula and clip output match. |
| 0x10003140 | `CreateEntity` | 56.47 | Compiler register-save/zero-register allocation around operator `new` and inline `WATER_TRAIL` constructor. Source uses explicit `::operator new(sizeof(WATER_TRAIL))`, null check and placement new; object layout/initialisers match. |
| 0x10003240 | `WATER_TRAIL::Init` | 83.20 | Virtual-table pointer register reuse and store ordering; same API slots/calls, globals and particle initialisation. |
| 0x10003330 | `WATER_TRAIL::ProcessMessage` | 83.62 | Assignment scheduling and `head.id` compare/branch form; all three message cases (`0x0D` id `0x18`, `0x0E` id `0x28`, `0x1F` reset) and payload offsets match. |
| 0x100034d0 | `WATER_TRAIL::f4` | 99.42 | One scheduling line: alpha `fsubr` moved across the service method setup; same sequence/colors/rendering. |
| 0x10003740 | `WATER_TRAIL::Realize` | 89.47 | Field-load/store order and register choice remain; fixed to load `m_core.m_4108` from **`m_4C84->f11C`** (previous wrong `m_4C80->f118`) and to use the reference if/else layout. |
| 0x100038a0 | `WATER_TRAIL::UpdateTrail` | 61.20 | Register allocation/stack layout (`delta`/zero/p0/chosen) and matrix-term scheduling remain; fixed particle life init to reference **`1000000.0f`** (not 15000), matched matrix output term order, and moved `m_particles[0]` accesses to the reference direct form. Logic and all fields match. |
| 0x10003d10 | `WATER_TRAIL::ResetTrail` | 93.10 | Local `v` stack-slot spill shifts four loop instructions; arithmetic and iteration count (301 steps, `speed` 30000..100) match. |

## Verification notes

- `python tools\reccmp\build_debug_vc6.py --target WaterTrail` reports
  `.text 0x8d22 bytes on both sides` and the accepted/analysis PDB agrees.
- `reccmp-datacmp --target WaterTrail --all --verbose` reports
  `WaterTrail.dll - Variables: 35. Issues: 0`; every variable MATCH
  (including BSS globals with identical uninitialised reference bytes).
- `reccmp-verexp --target WaterTrail` emits no lines and exits 0.
- `reccmp-vtable --target WaterTrail` reports `Vtables found: 6. 100% match.`
- `ref_inventory --check-catalogue` reports no missing module body; the
  only non-module markers are the two intentional scalar destructors and
  the library markers (all listed as review entries).
- `structure_audit.py --module WaterTrail` and
  `blindspots.py --module WaterTrail` outputs are summarised in the table
  above; the module code range has no code/unclassified span and no strong
  structure-only start. The sole in-range span is the reference `int3`
  padding gap in `BuildStrip`, detailed in the row note.
- Rebuild with `.\tools\recon\build.ps1 -Target WaterTrail` and measure
  with the venv `reccmp-reccmp.exe --target WaterTrail --nolib` commands;
  the VC6 build is serialized.
