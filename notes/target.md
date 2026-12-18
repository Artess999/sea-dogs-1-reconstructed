# TARGET - first pass record

Status: **IN PROGRESS** (2026-12-18). First pass done: every catalogued module
body implemented and matched (`Implemented == function_count`); `datacmp`
**206 variables / 0 issues**; `verexp` empty; all **4 vtables 100%**; the
module's own code range is clean except for the embedded `TARGET::f4` switch
jump table documented below. The target panel, its goods/ship/fort data
loaders, target-info text formatting and crosshair/matrix code are all in
`sd1_source/TARGET/` and `reccmp/annotations/TARGET.cpp`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **91.90%**, Progress **91.90%**, Implemented **100.00% (56 / 56)** |
| exact rows | **39 / 56** function rows at raw 1.0, plus `TARGET::Realize` aligned raw 98.68 / effective 100; **4 / 4** vtables at 100.00%; 16 open rows listed below |
| `reccmp-datacmp --all --verbose` | **206 variables, 0 issues** (all path globals, 181 module string globals, BSS globals and `Default`/`g_targetData` compare MATCH) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **4 tables, 100%**: `TARGET_BASE` `0x1000d0d0`, `Entity` `0x1000d0fc`, `TARGET_IDF` `0x1000d128`, `TARGET` `0x1000d134` |
| `.text` | ref **`0xb2fc`**, accepted/analysis **`0xb340`** (+`0x44`; analysis parity equal) |
| `.rdata` | ref **`0xaaf`**, accepted **`0xaaf`** equal; analysis **`0xacf`** (debug-directory shift) |
| `.data` | ref virtual **`0x366d8`**, accepted/analysis **`0x365d8`** (`-0x100`; module initialized data/strings match by name, remaining difference is CRT/library closure) |
| `.reloc` | ref **`0xe10`**, ours **`0xcec`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x8 = all eight reference module objects); Rich **`LIB-DIFF`** (ref-only `0x0c1c7b` product 12 build 7291 x2; count diffs `0x10000` 53/51, `0xa1fe8` 81/76) |
| target row | `tools/recon/targets.json`: `libs` `[]`, cflags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`. `/Ob2` keeps the IDF scalar deleting destructor inlined; `/Ow` schedules the loaders/init and closes `TARGET_IDF::LoadIndex` 97.44 -> 100.00 |
| analysis parity | `.text 0xb340 bytes on both sides` (`build_debug_vc6.py --target TARGET --skip-build`) |
| structure audit | module range `0x10001000..0x10005130`: spans are padding/data except `0x10004fcf` size 1 inside the embedded `TARGET::f4` jump table (non-game-code table, see below); `structure_only_strong: 0`, `structure_only_outside` 3 weak starts (`0x10004fac` jump table, `0x100064dd`, `0x1000aa07` CRT/library); `blindspots`: `gap-unexplained: 2 (0 with non-padding bytes)`, 3 outside-IDA starts (0 strong), Ghidra 193 procedures / 193 same-start / 34 IDA-only / 0 Ghidra-only |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target TARGET`: **227** bodies,
**53 module**, **170 library**, **4 unknown**; export `0x10003630` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The catalogue has **56 FUNCTION**
markers, **171 LIBRARY** markers, **206 GLOBAL** markers and **4 VTABLE**
markers; `--check-catalogue` reports `module bodies: 53, marked: 227` with no
missing module body and an empty non-module review list. `annotations_lint.py
--strict` passes.

All 181 module strings and the 16 path/dead format globals are defined in
`d_strings.cpp` / `b_path.cpp` in reference address order. All 206 compared
globals (16 path/dead-format globals, 181 module strings, `Default`,
`g_targetData` and the 7 BSS texture/alignment globals) compare MATCH.
`TARGET_FACE` uses the reference
layout x/y/u/v, color(+0x10), back(+0x14), a(+0x18), b(+0x1c); `TARGET_PANEL`
is 0xF8 bytes and copies the `MESSAGE_TERMINAL` `MT_PANEL` layout; `TARGET_IDF`
is 0x222C0 bytes; `TARGET_DATA` is 0x33888 bytes with `TARGET_IDF m_idf` as
its first member at +0; `Default` is 0x330 bytes at 0x1000f540 (`m_iniDefault`
0xD0, `m_faces[16]` at +0xD0, tail 0x60).

### Function map (open rows are residues; the other 39 function rows are raw 1.0)

| ref address | body | row | note |
|---|---|---|---:|
| 0x10001000 | `TARGET_BASE` ctor | 100 | exact |
| 0x10001050..0x10001090 | Entity stubs | 100 | all five exact (folded bodies catalogue-named per PDB) |
| 0x100010b0..0x10001140 | `TARGET_BASE` virtuals | 100 | all exact |
| 0x10001150..0x10001420 | `TARGET_PANEL` ctor/Setup/SetupTextured/Draw | 100 | all exact |
| 0x10001450 | `FindMarker` | 52.76 | shared ISLAND/FORT_CANNON residue |
| 0x10001510..0x10001600 | `TARGET_PATH` dtor/ctor/ResolveIni | 100 / 96.63 / 62.94 | dtor exact; ctor/ResolveIni same residues as ISLAND/FORT_CANNON |
| 0x10001780..0x10001ca0 | `TARGET_IDF` ctor/dtor/Open/Close/LoadIndex/LoadRecord/FindField | 100 except Open 94.44 | Open same residue as ISLAND; LoadIndex 100 with `/Ow` |
| 0x10001d10..0x10001d90 | `TARGET_SYSTEMDATA` GetItemCount/FindTypeA/FindTypeB | 100 | exact |
| 0x10001df0..0x10001e30 | `TARGET_DATA` ctor/dtor | 100 | exact; dtor 5-byte jmp to `TARGET_IDF` dtor |
| 0x10001e40 | `TARGET_DATA::LoadShips` | 68.72 | residue |
| 0x100025a0 | `TARGET_DATA::LoadCannons` | 63.28 | residue |
| 0x10002900 | `TARGET_DATA::LoadNations` | 66.42 | residue |
| 0x10002a80 | `TARGET_DATA::LoadOfficers` | 26.86 | residue (callee-saved register swap cascades) |
| 0x10002e00 | `TARGET_DATA::LoadItems` | 81.04 | residue |
| 0x10002f70..0x10002fd0 | FindShipClass/FindIsland | 100 | exact |
| 0x10003030 | `TARGET_DATA::LoadSkills` | 63.18 | residue |
| 0x10003270 | `TARGET_DATA::LoadIslands` | 52.88 | residue |
| 0x100035a0..0x10003690 | CheckAll/CreateEntity/scalar dtor | 100 | exact |
| 0x100036b0..0x100036d0 | `$CRT_CPP_Initializer(1/2)` | 100 | exact |
| 0x100036e0 | `TARGET_QUAD::Setup` | 100 | exact |
| 0x100037b0 | `SetupFace` | 75.00 | residue (2 parameter-load register choices) |
| 0x100037f0 | `TARGET::~TARGET` | 100 | exact |
| 0x10003850 | `TARGET::Init` | 81.40 | residue |
| 0x10004030 | `TARGET::UpdateGeometry` | 94.53 | residue |
| 0x100043e0 | `TARGET::Realize` | 98.68 / effective 100 | one x87 schedule tie-break |
| 0x10004530 | `TARGET::f4` | 68.46 | residue |
| 0x10004fe0..0x10005060 | ProcessMessage/f5/Matrix::Build | 100 / 100 / 97.90 | Build one x87 spill/reload tie-break |
| 0x1000d0d0..0x1000d134 | four vtables | 100 | all exact |

## Residues and why they are tie-breaks, not missing work

- **Shared path/IDF helpers** (`FindMarker` 0.5276, `TARGET_PATH::TARGET_PATH`
  0.9663, `ResolveIni` 0.6294, `TARGET_IDF::Open` 0.9444): identical source
  shape to `ISLAND` and `FORT_CANNON`, which carry the same rows at the same
  scores. All path parsing, INI resolution, file index and field-lookup
  statements/calls are present; only VC6 stack-slot/register and branch
  layout differ.
- **`TARGET_DATA` loaders** (Ships 0.6872, Cannons 0.6328, Nations 0.6642,
  Officers 0.2686, Items 0.8104, Skills 0.6318, Islands 0.5288): every
  `Open`/`FindField`/`sscanf`/`strcpy`/`fopen`/`fread`/`fclose`/`Close`
  statement, all field offsets, scratch fallback, record counts, pointer
  increments and count updates are present and match the reference
  pseudocode and disassembly. `LoadOfficers` has the lowest raw score because
  the reference keeps `this` in `ebx`/`officer` in `ebp`, while our build's
  register allocator swaps the two callee-saved registers (and shifts the
  stack temp slots), so nearly every instruction's operands differ even
  though calls, branches and offsets are identical. Loader source uses
  `while (1)` loops with the same `m_*Count`/pointer/index structure as the
  reference; remaining differences are register/stack color and instruction
  scheduling tie-breaks.
- **`TARGET::UpdateGeometry` 0.9453**: all 187 reference stores and math
  statements are present in reference order. Remaining differences are x87
  stack-slot/temporary coloring (`fst` vs `fstp`+`fld`, one `fsub`/`fsubr`
  operand order, spill-slot order).
- **`TARGET::Init` 0.8140**: all service calls, game-info `.nme` loaders,
  panel setup rects, path format resolution and goods file loop are present.
  Local frame is 0x223f4 vs reference 0x223ec (8-byte local-slot difference)
  and the compiler orders the RECT temporaries/loop state differently, so
  stack-displacement operands differ in several blocks; no statement or call
  is absent.
- **`TARGET::f4` 0.6846**: all branches, service calls, switch cases, fort
  and ship format strings, owner/type/ship lookups and tail concatenations
  are present. The reference uses `edi` for the zero/glass-level temporaries
  while our build uses `ebp`, and the local stack layout/FP argument-temporary
  order differs; `strcat(m_bufs[0], g_space1)` is expanded by our compiler as
  generic `rep movs` from the byte-identical module globals whereas the
  reference folds the 2-byte `" "` to a word store. These are the same
  compiler scheduling/allocation class as the sibling `FORT_CANNON` notes.
- **`SetupFace` 0.75**: reference stores color, x, y, u, back, a, b, v in
  order; our build loads two stack parameters into `edx` instead of `eax`
  (all offsets and stores identical).
- **`TARGET_MATRIX::Build` 0.9790**: all six trig values and 16 matrix stores
  present; one x87 value is spilled/reloaded (`fstp`+`fld`) instead of kept
  (`fst`).
- **`TARGET::Realize` raw 0.9868 / effective 100**: one instruction-order
  difference (the `m_scrollSpeed` multiply scheduled before/after the
  0.005 constant multiply); semantically identical.

## Audit evidence (non-code span in module range)

- Module code range is `0x10001000` (first module FUNCTION marker) to
  `0x10005130` (first LIBRARY marker above it, `_printf`).
- `0x10004fa9..0x10004fab` is 3-byte alignment padding (`lea ecx,[ecx]`).
- `0x10004fac..0x10004fd3` is the 10-entry switch jump table for
  `TARGET::f4` (entries `0x10004cf6, 0x10004cc8, 0x10004cab, 0x10004c8e,
  0x10004c8e, 0x10004e6b, 0x10004e3e, 0x10004ded, 0x10004dc2, 0x10004dc2`,
  all targets inside `TARGET::f4`); `0x10004fd4..0x10004fdf` are NOP
  alignment bytes before `TARGET::ProcessMessage` at `0x10004fe0`.
  `structure_audit` reports the single unclassified byte `0x10004fcf` inside
  the dword at `0x10004fcc` (byte `0x10` of the jump-table entry); it is not
  code and is not a missed method.
- Outside the module range the code/crtunclassified spans are library/CRT
  bodies (e.g. `0x1000bded`) and do not affect the module audit; the three
  weak structure-only outside starts (`0x10004fac` table, `0x100064dd`,
  `0x1000aa07`) include only the jump table in the module range and have
  `0 strong` starts.

## Layout summary

- `TARGET_BASE : Entity` follows the v1 entity layout (9 vtable slots with
  `Delete`/scalar dtor in slot 0); `TARGET` adds `m_api` +0x158, `m_service`
  +0x15c, m_bufs at +0x160..+0x1160, panels at +0x1cac/+0x1da4/+0x1e9c,
  `m_font` +0x1f98.
- `TARGET_DATA` is non-polymorphic composition (`TARGET_IDF m_idf` at +0,
  then ships/cannons/nations/islands/officers/items/skills/scratch); this
  matches the reference ctor calling `TARGET_IDF::TARGET_IDF` and the
  5-byte `TARGET_DATA::~TARGET_DATA` tail-jump to `TARGET_IDF::~TARGET_IDF`.
- `TARGET_DEFAULT` is the 0x330-byte global UI block `Default`; all 181
  strings, 16 path/format globals and dead format constants are at reference
  addresses and match `datacmp` byte-for-byte by name.

## Remaining work for closure

Reccmp closure is not reached yet: 16 raw-open rows are listed above (plus
`TARGET::Realize` effective 100/raw 98.68). They are compiler register/
stack/x87 scheduling residues, not missing bodies/statements/handlers; the
target remains **IN PROGRESS** until those rows are closed to 100.00%.
