# WATER TRAIL - reconstruction record

Status: **IN PROGRESS** (2026-12-25). First pass complete: **45/45**
inventory module bodies implemented and matched, plus the two
IDA-misnamed scalar deleting destructors (`TRAIL_POINT` `0x100017a0` and
`TRAIL_PARTICLE` `0x10001c40`) and the IDA-merged `WATER_TRAIL`
constructor at `0x10003160` (split from `CreateEntity`) = **48/48**
catalogued module `FUNCTION` rows (`Implemented == function_count`);
`datacmp` **35 variables / 0 issues**; `verexp` empty; all **6 vtables
100%**; PE structural audit clean in the module code range. Forty-two
function rows are exact; six rows are open source-form/scheduling/
register-allocation residues or the documented `BuildStrip` `int3`
caveat. No raw pointer arithmetic, dummy variables, artificial
volatility, inline assembly, cast chains or `COMMON_H` edits were added.
Two of the extra `FUNCTION` markers correspond to library-class inventory
bodies whose IDA names are the CRT facet signature; they are the
module's scalar deleting destructors. The third extra marker is the
split `WATER_TRAIL` constructor (`0x10003160`).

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
`?ProcessMessage@Entity@@UAEKPAE@Z` in our PDB, and the catalogue
uses those folded names. `CreateEntity` splits the IDA-merged reference
body at the out-of-line constructor entry `0x10003160` (`??0WATER_TRAIL@@QAE@XZ`);
the constructor body and factory stub are exact. `#pragma inline_depth(0)`
scoped to `CreateEntity` keeps the header-inline constructor out-of-line,
which also preserves the folded `Entity::ProcessMessage` survivor name
(without it the extra constructor COMDAT flips ICF to `Entity::Execute`).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.10%**, Progress **98.10%**, Implemented **100.00% (48 / 48)** |
| exact rows | **42 / 48** function rows at 100% + **6 / 6** vtables at 100% (48 / 54 JSON function+vtable rows); 6 open function rows listed below |
| `reccmp-datacmp --all --verbose` | **35 variables, 0 issues** (all MATCH) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **6 tables, 100%**: `WATER_TRAIL_BASE` `0x1000a0a0`, `Entity` `0x1000a0cc`, `WATER_TRAIL_CORE` `0x1000a0f0`, `TRAIL_POINT` `0x1000a10c`, `TRAIL_PARTICLE` `0x1000a168`, `WATER_TRAIL` `0x1000a180` |
| `.text` | ref **`0x8e12`**, accepted/analysis **`0x8de2`** (-`0x30`); analysis parity `.text 0x8de2 bytes on both sides` |
| `.rdata` | ref **`0xaa3`**, accepted **`0xa93`**, analysis **`0xab3`** (debug-directory shift on analysis) |
| `.data` | ref **`0x4d260`**, accepted/analysis **`0x4d460`** (+`0x200`; BSS/linker layout differs, data matches by name via `datacmp`) |
| `.reloc` | ref **`0xd58`**, ours **`0xd4a`** |
| toolchain | VS6 SP3 (`0x0b/8447` module objects x5) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`COMPILER-MATCH`** (all 7 entries identical, 0 ref-only/ours-only) |
| target row | `tools/recon/targets.json`: DLL `WaterTrail.dll`, `libs` `[]`, `/Ow /Ob2`; five translating units `a_base.cpp`, `b_core.cpp`, `c_points.cpp`, `d_helpers.cpp`, `e_entity.cpp` keep the reference 5 Rich module objects |
| analysis parity | `.text 0x8de2 bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target WaterTrail`) |
| structure audit | module code range `0x10001000..0x10003e10` = first module `FUNCTION` to first `LIBRARY` (`??3`): **1** span, `0x10002501` size 47, class **padding** (`gap immediately after a walked body`); **0** code/unclassified spans in the module range; `structure_only_strong` empty, one weak outside-IDA start `0x10009118` (CRT; 0 strong). All other 47 audit spans are above the module range (first at `0x10006f57`; `padding=803B/30s`, `data=62B/2s`, `code=2024B/4s`, `unclassified=720B/12s`). `blindspots`: 54 annotated at start, 0 interior only, 201 blind procedures (CRT/library), `gap-unexplained: 1 (0 with non-padding bytes)`, Ghidra 162 procedures / 160 same-start / 95 IDA-only / 0 Ghidra-only |
| catalogue | `ref_inventory --check-catalogue`: **45 module bodies, all marked, no missing body**; annotation has **48 FUNCTION**, **7 LIBRARY**, **35 GLOBAL**, **6 VTABLE** markers; `annotations_lint.py` clean (exit 0). The 48 `FUNCTION` markers are 45 inventory module bodies + 2 scalar deleting destructors (`0x100017a0`, `0x10001c40`) + the split `WATER_TRAIL` constructor (`0x10003160`); `ref_inventory` lists those two destructors as library-class `??_Gfacet@locale@std@@UAEPAXI@Z_0/_1` (expected review entries) |

The 48 `FUNCTION` markers are UTF-8 and not compiled. The 7 `LIBRARY`
markers cover first library body `??3` at `0x10003e10`, `_rand`, `__ftol`,
`__CIpow`, `_pow`, `??2` at `0x100040dd`, and the startup helper
`__DllMainCRTStartup@12` at `0x100041a3` (reference inventory names it
`DllEntryPoint`). Excluding the startup helper and the seven library rows
from `--nolib` leaves the 48 function rows: 45 module bodies + 2 scalar
deleting destructors + the split constructor.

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

All 42 other function rows are exact 100% (base/Entity folded stubs, core
ctor/destructor/render/field setters, point/particle ctor/destructor/update,
`TRAIL_POINT::Reset`, `TRAIL_POINT::Append`, clip/line/projection helpers, `CopyXYZ`, `Eval` overloads,
`IntersectClipVertices`, `ProjectVertexToLines`, `ProjectVertexToEdges`,
`FinishVertexUV`, `ClipPolygon`, `CreateEntity`, `WATER_TRAIL::WATER_TRAIL`,
`WATER_TRAIL_CORE`/`TRAIL_POINT`/`TRAIL_PARTICLE`/`WATER_TRAIL` scalar
deleting destructors, `WATER_TRAIL::ProcessMessage` and all six vtables). Remaining rows:

| ref address | body | row | reason / status |
|---|---|---:|---|
| 0x10001210 | `WATER_TRAIL_CORE::Update` | 65.45 | CVECTOR vector form restored: endpoints, in-place `(b + a) * 0.5f` midpoint update, vector `(mid - last) / frames` step and scalar spawn loop reproduce the reference `sub esp,0x3c` frame, block layout, arithmetic, midpoint bisection, `Spawn` loop, frame division and state writes. Remaining differences are compiler register-allocation/scheduling tie-breaks: the reference keeps the endpoint copies in `edi`/`ebp`/`ebx` (with stack spills) while ours keeps them in stack slots, and x87 load/scheduling whitespace plus loop-carried copy placement differ. No missing handler/statement. |
| 0x100015f0 | `WATER_TRAIL_CORE::Spawn` | 96.83 | Two-line register initialisation order (`test/mov` setup vs `mov dl,1`); logic identical. |
| 0x10001db0 | `TRAIL_PARTICLE::Render` | 99.63 | One instruction-order difference remains: the reference emits the `memset` expansion `xor eax,eax; mov ecx,0x10; mov edi,matrix; mov [desc+0x14],esi; rep stosd` before the descriptor zero stores, while ours places the zero stores before `rep stosd` (the shared zero stays in `eax`). Moving the source `memset` before the stores makes VC6 color the zero constant `edi` across the tail loop, adding two `xor edi,edi` definitions and `cmp` in place of `test` (94.66); giving `desc+0x00` a float type recovers `eax` reuse but swaps only the `xor eax,eax`/`mov ecx,0x10` order (same 99.63), and is semantically wrong because `desc+0x00` is the integer `ENGINE_G12_MESH::flags` field. `lower_memcpy_memset`/`emit_string_block_op` expand literal `memset` in the `mov ecx` then `xor eax` order here, and no clean source ordering/expression variant tested changes that without breaking another part of the function (see compiler source evidence). Candidate bound compares signed int addresses against the reference end symbol; semantics match. |
| 0x10002130 | `BuildStrip` | 64.02 | Source-form alignment now matches the reference branch layout: shared edge `invLen`, `<=`/`!=` condition orientation, `dword` loops, clipping reconvergence and swap order, reference operand/declaration order for edge `dz`/`dx`, and fallback `g_edgeLengthScale` global checks. Remaining differences are compiler tie-breaks: `prevParticle` stays in a stack slot instead of the reference `ebx` (shifting the A-projection temp slot cluster and several candidate/loop slots), `fdivrp`/`fxch` cleanup and diffuse packing order, plus the early callee-save push placement. All geometry, line clipping, candidate drop/swap, fan triangulation, projections and diffuse packing follow the reference. **Caveat:** reference contains a literal `int3` at `0x10002500` in the degenerate zero-length-first-edge branch; the no-inline-assembly rule forbids emitting it, so our code takes the normal zero-length fallback there. That byte also creates the reference structural audit's single padding-class span `0x10002501..0x10002530` (47 bytes). `#pragma optimize("y", off)` is scoped to this function to force the reference EBP frame (the reference's inline debug trap/frame pointer is the likely original cause); it is the module's only `optimize` pragma (`e_entity.cpp` also scopes `#pragma inline_depth(0)` to `CreateEntity`). |
| 0x100034d0 | `WATER_TRAIL::Realize` | 99.42 | One scheduling line: alpha `fsubr` moved across the service method setup; same sequence/colors/rendering. |
| 0x100038a0 | `WATER_TRAIL::UpdateTrail` | 79.12 | Register allocation now matches the reference (`head` particle pointer in `edi`, `chosen`/late `delta` in `ebp`; the pointer is re-established before the spawn block so VC6 does not rematerialize the LEA ahead of `chosen`). Remaining differences are scheduling/register tie-breaks: early `delta` reload uses `ebp` at entry instead of the reference `edx` at the add, the fallback retains one extra chosen-null check, matrix-expression accumulator shapes still differ on seven `fld`/`fmul` operand-order pairs (A1/A2/B0/B1), and the tail power/argument setup uses `edx`/`eax` instead of `ecx`/`edx`. All arithmetic, list links, state writes and calls match. |

## Verification notes

- `python tools\reccmp\build_debug_vc6.py --target WaterTrail` reports
  `.text 0x8d62 bytes on both sides` and the accepted/analysis PDB agrees.
- `CreateEntity` (`0x10003140`) is split from the IDA-merged
  `WATER_TRAIL::WATER_TRAIL` constructor (`0x10003160`) by a catalogue marker;
  both rows are 100%. `#pragma inline_depth(0)` is scoped to the final
  `CreateEntity` definition in `e_entity.cpp`; resetting is unnecessary
  because no code follows it, and it preserves the reference ICF survivor
  name for the folded `Entity` stubs.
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

- The coordinator color local in Realize is a `CVECTOR`
  (`COMMON_H/cvector.h`) passed directly to GetVec3 and `.v` to the render helpers.
