# shelf - procedural shelf terrain entity

Status: **IN PROGRESS** (2026-12-15). First pass done: **13/13** catalogued
module bodies implemented and matched; `datacmp` **2 variables / 0 issues**
(`g_zero`, `g_height` both MATCH); `verexp` empty; both vtables 100%; Rich
`COMPILER-MATCH` (one module TU); PE structural audit clean in the module range.
Nine rows are exact; the four open rows are compiler register/stack-slot/loop
induction tie-breaks (`SHELF::SHELF` 62.14, `SHELF` scalar deleting destructor
91.30, `SHELF::f4` 21.57, `GenerateHeights` 12.09), with every reference call,
constant, statement and handler present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **83.62%**, Progress **83.62%**, Implemented **13/13** (9 exact; 4 open rows) |
| `datacmp --all --verbose` | **2 variables, 0 issues**: `g_zero` MATCH (3 floats zero), `g_height` MATCH (pointer/null) |
| `verexp` | empty (exit 0) |
| `vtable` | **2 tables, 100%**: SHELF 9 slots at reference `0x10007098`, Entity 9 slots at `0x100070bc` |
| `.text` | ref **`0x53b2`**, accepted/analysis **`0x52c2`** (0xf0 short, accounted for by the f4 body) |
| `.rdata` | ref **`0x88b`**, accepted **`0x88b`** (equal), analysis `0x8bb` (+0x20 debug directory) |
| `.data` | ref/accepted/analysis **`0xd40`** (equal size); module literals `shelf.tf` at `0x10008030` and `ISLAND` at `0x1000803c` are in reference order/bytes; global data MATCH in `datacmp` |
| `.reloc` | ref **`0x5a8`**, ours **`0x59c`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472, `CL` 12.00.8168, `LINK` 6.00.8447) + RTM `VC98\LIB`, `/ML /GX-`; **1** module TU (`0x0b/8447` x1); target flag **`/Ob2`** added to the default `/O2` (no `/Ow`); Rich `COMPILER-MATCH` (all 7 entries and counts identical: 38 / 1 / 40 / 3 / 1 / 10 / 3) |
| analysis parity | `.text 0x52c2 bytes on both sides` (`build_debug_vc6.py --skip-build`) |
| structure audit | module range `0x10001000..0x1000230f`: no span of class `code`/`unclassified`, no strong structure-only start; first audit span is CRT `0x10004317`; all spans in the whole file are 22 padding / 3 data / 1 code / 7 unclassified; `blindspots`: `gap-unexplained: 1 (0 with non-padding bytes)`, 0 strong structure-only starts, 1 outside-IDA start (0 strong) |

`/Ob2` is required for the dynamic initializer of `g_zero`: without it VC6
emits a 5-byte jump wrapper (`$E2`) plus a separate body (`$E1`), while the
reference has a single 60-byte `$E2` body registered directly in `.CRT$XCU`.
With `/Ob2` the body and the single-TU Rich set match; the source order
(CreateEntity, Init, ctor, then f4, ProcessMessage, GenerateHeights) also
reproduces the CRT link order, giving exact `.data` and accepted `.rdata`
sizes and exact `.data` module literals.

## Inventory and catalogue

`python tools/recon/ref_inventory.py --target shelf`: **124** bodies, **3
module**, **111 library**, **10 unknown**; export `0x10001000`
(`?CreateEntity@@YAPAVEntity@@XZ`, no argument in this module). IDA merged
`CreateEntity`, `Init` and the constructor into its 540-byte procedure; the
disassembly separates them at `0x10001020` and `0x10001080`. The module's own
code is `0x10001000..0x1000230f`; `0x10002310` is `??2` (operator new). The
catalogue marks **13** `FUNCTION` bodies:

| ref address | body | catalogue symbol / row | row |
|---|---|---|---:|
| 0x10001000 | `CreateEntity` - `new 0xD0` and tail-jump to ctor | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001020 | `SHELF::Init` - api/service context 2, `"shelf.tf"`, `m_flags=0x41` | `?Init@SHELF@@UAEKPAX@Z` | 100 |
| 0x10001080 | `SHELF::SHELF` - 0xD0 object, allocations, height generation, 256x256 box blur | `??0SHELF@@QAE@XZ` | 62.14 |
| 0x10001220 | Entity `f5` (`xor eax,eax; ret 0Ch`) | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001230 | SHELF scalar deleting destructor - delete `g_height`, vertices, triangles | `??_GSHELF@@UAEPAXI@Z` | 91.30 |
| 0x10001280 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001290 | folded `ret 8`, returns 0 (Entity f4/CreateState) | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x100012a0 | folded `ret 4`, returns 0 (Entity Execute/Realize/ProcessMessage/LoadState) | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` survivor | 100 |
| 0x100012b0 | Entity scalar deleting destructor (IDA FLIRT-misnamed `??_Gfacet@locale@std@@...`) | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100012d0 | compiler dynamic initializer `$E2` for `g_zero` (60 B: three zero floats through stack temporaries) | `$E2` (no `SYMBOL`) | 100 |
| 0x10001310 | `SHELF::f4` - terrain mesh / billboard fallback draw | `?f4@SHELF@@UAEKKK@Z` | 21.57 |
| 0x10001f80 | `SHELF::ProcessMessage` - type 0x0D message sets texture from inline name | `?ProcessMessage@SHELF@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001fd0 | `GenerateHeights` - recursive diamond-square 256x256 height map (static `__fastcall`) | `GenerateHeights` (no `SYMBOL`) | 12.09 |

`0x1000231e` is the CRT `_srand` body (inventory reachability classes it module
because the constructor calls it); it is catalogued **LIBRARY** `_srand`, not
game code. `ref_inventory --check-catalogue` reports no missing module body;
the extra list is the catalogue's non-module bodies (the nine other unknown
rows now FUNCTION plus the CRT LIBRARY rows). All 13 rows above are
`FUNCTION` bodies counted by `--nolib` (`$E2` is the compiler-generated
initializer, `GenerateHeights` the static `__fastcall` helper).

Vtables: reference `SHELF` at `0x10007098` (9 slots) and `Entity` at
`0x100070bc` (9 slots); IDA's `vtables.json` merges them into a 16-slot table
starting at `0x100070a0`. Both are marked on their real starts and match 100%.

## Object layout (0xD0) and interface slots

```
+0x000 vptr
+0x004 m_04, +0x008 m_08, +0x00C m_flags (Init sets 0x41), +0x010 m_10 (-1)
+0x014 pad to +0x083
+0x084 VAPI *m_api
+0x088 SERVICE *m_service
+0x08C..+0x0A4 pads/fields (0x94=0.5, 0x98=0.5, 0x9C=1.0, 0xA0=0)
+0x0A8 long m_texture ("shelf.tf"; ProcessMessage 0x0D replaces it)
+0x0AC float m_AC = 0.5f (grid cell size)
+0x0B0 int m_B0 = 16 (grid cells per side; 17 vertices per row)
+0x0B4 SHELF_MESH m_mesh: mode=0, vertices(+0xB8), triangles(+0xBC),
      vertexCount=357(+0xC0), triangleCount=640(+0xC4), m_14=0, m_18=0
```

Mesh buffers are `new SHELF_VERTEX[357]` (40-byte records: x,y,z at +0/+4/+8,
untouched pad +0x0C..0x17, u/v +0x18/+0x1C, colour +0x20/0x24) and `new
SHELF_TRIANGLE[640]` (16 bytes: three indices + texture). `SHELF_ISLAND` reads
x/z at +0x110/+0x118 and radii at +0x11C/+0x124; the view VAPI `v75(0)` gives
camera x/y/z at +0x18/+0x1C/+0x20 and the angle at +0x28.

| callsite | use |
|---|---|
| VAPI 0x12C | `v75(0)` -> view descriptor |
| VAPI 0xA8 / 0xA0 | `v42("ISLAND",0)` -> `v40(handle)` -> island descriptor |
| VAPI 0xC8 / 0xEC | `v50(2)` -> `v59(...)` renderer service |
| SERVICE 0x18 | `v06("shelf.tf")` / `v06(message+0x14)` texture handle |
| SERVICE 0x28 | `v10(texture, face, 1)` two distant billboard triangles |
| SERVICE 0x34 | `v13(&m_mesh)` submit terrain mesh |
| SERVICE 0x8C | `v35(matrix)` identity-ish 16-float transform (0,5,10 set) |

## Behaviour

- **CreateEntity**: `operator new(0xD0)`; if null returns null, otherwise tail
  calls the constructor and returns its pointer.
- **Init**: stores `m_api`; rejects null; `m_service = v59(v50(2))`; rejects
  null; `m_texture = v06("shelf.tf")`; `m_flags = 0x41`; returns 1.
- **Constructor**: sets vptr, `m_10=-1`, `m_94=m_98=0.5f`, `m_9C=1.0f`,
  `m_B0=16`, `m_AC=0.5f`, mesh scalars 357/640 and zero fields; allocates
  `0x37C8` vertex bytes, `640*16` triangle bytes, `0x10000` height bytes;
  zeroes height, `srand(0x777)`, `g_height[0]=0`, calls
  `GenerateHeights(0,0,256,256)`, then performs one in-place 256x256 box blur
  (4-neighbour average with wrapping indices).
- **GenerateHeights(x1,y1,x2,y2)**: if `x2-x1<2` return; computes midpoints and
  fills the four edge midpoints (diamond-square noise
  `((x2-x1)*(rand()-0x4000)<<6)>>15`, clamp 1..255, skipped when byte is
  already nonzero) and the centre (average of four corner values); then
  recurses into the four quadrants (the fourth tail call is the loop in the
  reference). It uses the global height buffer.
- **Destructor**: deletes `g_height` through `operator delete`, then deletes
  the vertex and triangle buffers, stores the Entity vtable and performs the
  scalar delete-if-flag epilogue.
- **f4**: gets view and camera; zeroes 16-float matrix and sets
  `[0]/[5]/[10]=1.0f`, submits via `v35`; resolves `"ISLAND"` and computes
  `r2=rx*rx+rz*rz` and distance from camera; if island is absent or the
  horizontal distance exceeds 250.0 it draws two textured billboard
  triangles (4 corners from rotated ±1000 vectors; face copy for triangle 2);
  otherwise builds the 17x17 terrain grid (camera-centred, height texture,
  0.005/0.2 height formula, island falloff `(1-exp((d²-r²)*-0.001))*10`,
  fog/alpha `exp(sqrt(...)*y*-0.8/(y-camY))`, colour `c|c<<8|c<<16`, alpha
  0xFF000000), 16x16 split triangles with parity flip, four 17-vertex boundary
  skirts extended 1000 units from the camera in XZ (keeping source y) and
  their 4x32 skirt triangles, then submits `m_mesh` via `v13`; returns 1.
- **ProcessMessage**: null -> 0; copies the 16-byte head; on `head.type==0x0D`
  sets `m_texture = m_service->v06((char*)&message->argument)`; returns 0.

## Data

Module literals in `.data`: `"shelf.tf"` at `0x10008030`, `"ISLAND"` at
`0x1000803c`; both are emitted in reference order/bytes (`.data` size equal
`0xd40`). Module globals in `.bss`: `g_zero` (12-byte zero vector at
reference `0x100087d0`, constructed by `$E2`) and `g_height` (`byte *` at
reference `0x100087e0`). Both are `GLOBAL` markers and `datacmp` MATCH.
There are no named static tables or named string arrays beyond the two
literals. `.rdata` accepted size equals the reference and contains the same
floating constant set/order (255.0f, -0.8f, double 10.0/1.0, -0.001f, double
0.2/0.005, 1000.0f, -1000.0f, 250.0f) plus the two vtables.

## Residues

1. **`SHELF::SHELF` 62.14.** The prologue, all field stores, the three
   allocations, memset/srand/GenerateHeights call and epilogue are exact
   instructions; the remaining difference is the smoothing `for y/for x` loop.
   Both bodies read the same four neighbours and store the same average byte,
   but VC6 chose stronger induction-pointer/register allocation in our source
   (frame `0x10` vs reference `0x14`, `ebp`/`esi` roles in the loop); no
   statement, call or store is missing.
2. **`SHELF` scalar deleting destructor 91.30.** Same three delete calls and
   vptr stores; only the load of `g_height` and the `vptr` store are scheduled
   in the opposite order (reference loads `g_height` before the vptr store, ours
   stores vptr first). No missing instruction.
3. **`SHELF::f4` 21.57 (reference 860 instructions / 3172 B, ours 818
   instructions / 2949 B).** All 10 calls (v75, v35, v42, v46/v40, two v10,
   two `__ftol`, v13), all `.rdata` constants, branch layout (quads fallback
   vs terrain), the 17x17 grid, all 16x16 split triangles, all four skirt
   vertex loops and four skirt triangle loops, and the billboard fallback are
   present and produce identical values (grid/skirt/quads formulas checked
   against the disassembly). The remaining diff is compiler register/spill
   scheduling: reference keeps `this` in `ebx` (ours `ebp`), spills more
   temporary source vertex fields/FPU intermediates (extra `mov`/`fld`/`fstp`
   pairs), and uses two pointer increments per triangle pair where VC6
   combines ours; no handler/statement/call is missing.
4. **`GenerateHeights` 12.09 (256 vs 257 instructions, frame `0x40` on both
   sides).** Same 7 calls (4 `_rand`, 3 recursive self-calls), same 20
   conditional jumps, same four midpoint blocks with identical noise/clamp
   formulas, centre average and loop structure. Our explicit `while` form uses
   `ebx`/`esi`/`ebp` in different roles from the reference compiler's
   tail-recursion layout (and partial-byte masking/register choice), costing
   similarity; no reference block or operation is missing.
5. **Diagnostics outside acceptance.** `.text` is `0x52c2` against `0x53b2`
   (the 0xf0 difference is the shorter f4 body); `.reloc` `0x59c` against
   `0x5a8`; `.rdata` accepted and `.data` sizes and module literals match;
   analysis `.rdata` is +0x20 from the debug directory. Rich is
   `COMPILER-MATCH` with identical entries/counts. `g_zero`/`g_height` are
   paired by name (`datacmp` MATCH) although the module `.bss` symbol order in
   our link is reversed relative to the reference.

## Audit

`blindspots --module shelf`: 122 reference procedures, 21 annotated at start,
0 interior-only, 101 blind (all CRT/library at or above `0x10002310`),
`gap-unexplained: 1 (0 with non-padding bytes)`, 0 strong structure-only
starts; `structure: 476 starts, 119 IDA starts reached, 119 confirmed, 1
outside-IDA (0 strong)`. `structure_audit --module shelf`: all 33 unexplained
spans start at `0x10004317` or above (CRT range); span classes 22 padding
(3254 B), 3 data (81 B), 1 code (27 B), 7 unclassified (29 B). The module
range `0x10001000..0x1000230f` therefore has no `code`/`unclassified` span and
no strong structure-only start; all 13 module/initializer bodies carry
`FUNCTION` markers on their real starts.
