# TOOLS_TACTIC - first-pass record

Status: **IN PROGRESS** (second rework pass complete, reccmp closure pending).
All 41 module bodies and the module's `.data`/`.bss` globals are reconstructed
in clean VC6 C++; `reccmp --nolib` reports **Implemented 100.00% (41/41)**,
Accuracy and Progress **98.52%**. Thirty-seven rows plus three vtables are
exact; the four remaining rows are compiler tie-breaks (scheduling/register/
stack-slot choices), not missing statements, handlers or bodies.

## Numbers

| check | result |
|---|---|
| `reccmp --nolib` | Implemented **100.00% (41/41)**; Accuracy **98.52%**; Progress **98.52%** |
| `reccmp-datacmp --all --verbose` | **351 variables, 0 issues** (`asc_1000EE48` is now a `STRING` marker for the `.dlt` literal at 0x1000ee48) |
| `reccmp-verexp` | empty (no version-export mismatches) |
| `reccmp-vtable` | **3 vtables, 100% match** (`TACTIC_IDF` 0x1000d0c8, `TACTIC` 0x1000d0d0, `Entity` 0x1000d120) |
| `build_debug_vc6.py` | `.text 0xb0c0 bytes on both sides` (accepted/analysis logical parity; module `.text` vsize `0xb0c0` vs ref `0xb0fc`) |
| `ref_inventory --check-catalogue` | exit 0; no missing module body (207 dumped bodies: 1 module, 181 library, 25 IDA-unknown module bodies; catalogue marks all 41 module addresses) |
| `blindspots.py` | 207 procedures: 207 at start, 0 interior-only, blind 0; gap-unexplained 1 (0 non-padding bytes); 3 outside-IDA, 0 strong |
| `structure_audit.py` | 203 IDA starts reached and confirmed; `structure_only_strong` empty; in the module range `0x10001000..0x10004be0` the only unexplained spans are alignment padding `0x10003781` (3 B) and `0x10003786` (2 B) |
| toolchain | VS6 SP3 (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472) + RTM `VC98\LIB`, `/ML`; Rich verdict **LIB-DIFF**: the 5 module objects `0x0b/8447` match; ref-only `0xc1c7b` x2 and expected CRT/count differences (`0x10000` 49/51, `0xa1fe8` 75/85) |

`.text` module code range is `0x10001000..0x10004bb0` (41 bodies; first
library body at `0x100053f0`).

## Build layout

Split into five translation units to match the reference's five `0x0b/8447`
module objects:

- `sd1_source/TOOLS_TACTIC/TOOLS_TACTIC.h` - interfaces, structs/class layout,
  globals
- `sd1_source/TOOLS_TACTIC/TOOLS_TACTIC_strings.h` - generated extern data
  declarations
- `sd1_source/TOOLS_TACTIC/a_data.cpp` - generated initialized module data,
  strings/tables, BSS globals
- `sd1_source/TOOLS_TACTIC/b_ui.cpp` - 11 widget builders, `RECT_F::IsInside`,
  `InitQuad`, constants
- `sd1_source/TOOLS_TACTIC/c_idf.cpp` - `TACTIC_IDF` (all rows 100%)
- `sd1_source/TOOLS_TACTIC/d_entity.cpp` - `CreateEntity`, `Init`, `Realize`,
  `OnMouseMove`, `f5`, `BuildSaveBlock`, `SaveTactic`, `LoadTactic`,
  `RefreshShipMenus`, `LoadMap`, `ProcessMessage`
- `sd1_source/TOOLS_TACTIC/e_draw.cpp` - `LoadIslands`, `DrawShips`, `f4`,
  `BuildUI`

Cflags added for `TOOLS_TACTIC` in `tools/recon/targets.json`:
`/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`.

## Rows below 100% (tie-break residues)

| ref address | body | score | residue |
|---|---|---|---|
| 0x10003210 | `TACTIC::DrawShips` | 71.35% | FPU/x87 expression scheduling and stack-slot local layout (switches/arrays); double intermediates, `qpts` array, marker array order and inline Y-first transform now match; remaining `ry`/scale/px store order and scalar slot permutation are compiler tie-breaks. |
| 0x100037a0 | `TACTIC::f4` | 87.68% | FPU stack ordering in the marker transform and stack-argument setup for the final `InitQuad` call; local array stack-slot order (`arrA`/`arrB` vs reference) and x87 operand order remain; behavior complete. |
| 0x100021a0 | `TACTIC::Init` | 90.71% | zero-register choice (`eax`/`ebx`) for global/field initialization and one vertex-loop store schedule; vertex-loop field order was reworked to match the reference base displacement (`ecx+0xc`); behavior complete. |
| 0x10002400 | `TACTIC::OnMouseMove` | 89.51% | x/y `__ftol` conversion order (reference converts x first; our argument evaluation converts y first), `fcomp`/`fpatan` scheduling, and `edi` save/restore placement; angle math and NaN/zero paths match. |

All other bodies are 100% in reccmp (`BuildSaveBlock` and `LoadTactic` show
as `100.00%*` in the CLI rounded display; raw JSON matching is 0.9960 /
0.9971 as listed above).

## Follow-up review changes

- `DrawShips`: 59.13% -> 71.35% by using double intermediates for the cell
  transform, explicit `qpts[4]` quad coordinates, reference marker array
  order/transform (Y before X), and reference ternary branch direction; local
  declaration/early-zero order was aligned for the count/formation registers.
- `f4`: 86.46% -> 87.68% by fixing the two marker corner arrays' orientation
  and declaration/source order; `Realize`/`f4` now use unnamed parameters
  instead of `(void)` statements (codegen and PDB symbols unchanged).
- `ProcessMessage`: 98.46% -> 99.39% by writing the menu bounds condition as
  `reserved == 0 || reserved == 1`; removed an unused `int right` local in
  `OnMouseMove`.
- `LoadMap`: tried the `.data` symbol `asc_1000EE48` (direct `strcat` and
  explicit `strlen`+`memcpy` variants); both changed the inlined copy shape
  and scored below the literal form, so reverted to `strcat(FileName, ".dlt")`.

## Second rework pass changes (98.33 -> 98.52)

- `BuildSaveBlock` and `LoadTactic` closed to 100 by using implicit
  double-to-float assignment for the compass angle (`m_save.compassAngle = m_compassAngle + pi`
  / `m_compassAngle = m_save.compassAngle - pi`), which fixes the FPU store/load
  schedule.
- `ProcessMessage` closed to 100 by holding `m_selectedName` in a local
  `const char * selName` in both the our-menu and enemy-menu blocks, which
  schedules the `lea` before the `jl` test.
- `BuildUI` closed to 100 by restoring the reference geometry-before-text/style
  parameter order on `CreateRadioControl`, `CreateButtonControl`,
  `CreateCheckControl`, `CreateEditControl`, and `CreateBackgroundControl`
  (the mapped `__fastcall` register/stack homes are unchanged; PDB symbol
  names were updated in the catalogue), and adding the inline
  `LoadNationsInto(TACTIC *)` helper for the `TACTIC_IDF` failure-path
  destructor layout.
- `LoadMap` closed to 100 by relocating the string definitions after `.dlt`
  (`aT256x256Tf_0` through `asc_1000EEE0`) from `a_data.cpp` to `e_draw.cpp`;
  the `".dlt"` literal from `d_entity.cpp` now lands at `0x1000ee48`, matching
  the reference `.data` symbol, and the annotation at that address became
  `// STRING: TOOLS_TACTIC 0x1000ee48`. `datacmp` is now 351 variables / 0
  issues.
- `Init` raised 87.73 -> 90.71 by reordering the vertex-loop field stores to
  `back, v, color, u`, which makes the compiler anchor the loop pointer at
  `[ecx+0xc]` like the reference; the zero-initialization register choice and
  one remaining store order are still residues.
- Tried and reverted: swapping the local array declarations/roles in `f4`
  (stack-slot permutation not resolved), local cast/alias variants for the
  `OnMouseMove` `IsInside` call (the `__ftol` evaluation order remains
  right-to-left), and per-flag variations.

## Notable contract facts

- `Entity` has 9 virtual slots with slot 0 as regular virtual
  `Entity::Delete(dword)`; empty base bodies fold under `/OPT:ICF` and the
  catalogue uses our PDB's folded names (`Entity::f4`, `Entity::LoadState`,
  `Entity::CreateState`, etc.).
- `TACTIC_IDF` scalar deleting destructor is catalogued as
  `??_ETACTIC_IDF@@UAEPAXI@Z` (the `??_G` spelling does not map in reccmp).
- Module data layout follows the reference: initialized data/strings at the
  reference addresses (`0x1000e030..0x1000eee0`), BSS globals live after the
  initialized block; `g_eventOwner = -1`, `g_compassTexture = -1`,
  `g_mapScale = 0.2f`.
- Library-call markers include `_fsopen` 0x10005727, `_fopen` 0x10005747,
  `__chkstk` 0x10005850.
- `LoadTactic` strips the tactic extension by truncating at end until the last
  character is `.`, then removes the dot; the `while` loop shape reproduces the
  reference's repeated `strlen` code.
- `LoadMap` appends `.dlt`, opens via `CreateFileA`, checks texture index
  `s01`, allocates pixels `s03`, reads the 0x14-byte header into
  `g_state_fbe0` then the pixel block, and installs it with `s04`/`s05`.
- `BuildUI` loads nation names from `worlds.idf` inside an `idf` scope and
  assigns `m_nationCount` after the `idf` destructor; map rectangle comes
  directly from screen width/height constants.
