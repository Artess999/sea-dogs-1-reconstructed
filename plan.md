# Sea Dogs 1 reconstruction plan

> **Status: ACTIVE (2026-12-12).** Goal of record. It never overrides the
> reports: the reccmp JSON in `reports/reccmp/` is always newer than any prose
> here.

## Goal and acceptance

`sd1_source` reproduces the 104 DLLs in `ref/MODULES/` and `ref/ENGINE.exe`
function by function, measured by reccmp. A target is closed when:

- `reccmp-reccmp --target <T> --nolib` reads `Accuracy 100.00%`,
  `Progress 100.00%` and `Implemented == function_count`;
- `reccmp-datacmp --target <T> --all --verbose` reports 0 issues;
- `reccmp-verexp --target <T>` is empty (DLLs; the EXE has no exports);
- `reccmp-vtable --target <T>` matches every catalogued table (documented
  exceptions only);
- every real reference function carries a `FUNCTION`/`LIBRARY`/`STUB` marker;
  an unmatched marker is debt, not a reason to hide a row;
- `reports/reccmp/<T>.json` and `.html` are current, and
  `reports/reccmp/index.html` lists the target.

A target with **no module body at all** (`PLAYER`) cannot satisfy the first
bullet: `--nolib` removes the whole reference `.text` and the report reads
`0 / 0`. It is closed by decision 10 instead, on structural evidence.

Byte identity, function order and `.rdata` layout are not goals. They remain
diagnostics (`binequiv`, `order`, `funcover`).

## Where things live

| Question | Document |
|---|---|
| Which document is authoritative? | `docs/INDEX.md` |
| What are the numbers now? | `reports/reccmp/*.json`; `python tools/recon/project_totals.py` |
| What does a tool decide? | `docs/TOOLS.md` |
| What is still unmatched? | `docs/unmarked-debt.md` |
| Why was a form chosen? | the commit; round logs live in git history |
| Design and plan | `docs/superpowers/specs/`, `docs/superpowers/plans/` |

## Compiler research references (external, read-only)

Two community repos decompile VC6 itself and model its behavior. They are
reading hints for residue rows only and never an oracle (rule 2): a hypothesis
taken from them still has to be reproduced with the real compiler against
`ref/`. They live outside the tree, are not committed and are not linked in;
`MSVC6-decomp` is GPL/LGPL decompiler output (does not build), so keep it as a
reference only.

- `D:\msvc6-research\MSVC6-decomp` (`6d26644`): Ghidra decompilation of the
  compiler, one C file per function with recovered names/types (names can be
  wrong). `cl/` driver; `c1/` C front end; `c1xx/` C++ front end;
  `c2/` back end.
- `D:\msvc6-research\MSVC6-tooling` (`6235a83`): Rust workspace with
  `probes/*.c` + `.expect` (documented compiler behavior) and models:
  `msvc6-model` (frame ordering, emitted data, TU effects), `msvc6-link`
  (member/object ordering, COMDAT folding, imports sorting), `msvc6-class`,
  `msvc6-image`, `msvc6-codeview`, `msvc6-pdb`.

Where to look for each residue class:

| Residue | Source |
|---|---|
| x87/FPU window, `fld`/`fadd`/`fxch` order, FPU stack slots (`sea`, `twn_fontoms`, `Rain`, `cam_twn`, `FALL`, `l_flare`) | `c2/sched/sched_fp_*`, `sched_*_deps`, `c2/regalloc/allocate_x87_live_ranges.c` |
| register choice, stack-slot coloring, rematerialization, spills | `c2/regalloc/*` (`choose_register_for_live_range.c`, `global_color_registers.c`, `try_rematerialize_live_range.c`) |
| frame size / slot order (`0x554` vs `0x558`, `0x59c` vs `0x598`, `0x104` vs `0x108`) | `c2/frame/sort_stack_slots_by_density.c`, `order_stack_object.c`, `pack_stack_slots.c`, `compute_frame_size.c` |
| ICF survivor name and folded stubs (`f4`/`CreateState`, `Entity::LoadState`) | `c2/emit/coff_comdat_selection_code.c`, `coff_select_comdat_section.c`; `msvc6-link` |
| `LIB-DIFF`, `.text` padding/order, Rich entries, import sort | `msvc6-link` (member ordering, COMDAT folding, sorting) |
| inline decisions (`EnsureItemCapacity` in `AlphaBlender`) | `c2/inline/*`, `msvc6-il` |
| constant/IV/CSE scheduling (`Lightning::GenerateStrike`) | `c2/globopt/*` |

## Work queue

**First pass: no manual routing, one checkpoint per module.** Until every target
has had its first pass, the next module is the first row of this table -
top-down, nobody picks inside a pass. The end of a pass is not a pick either:
it is a checkpoint - the work stops, the numbers are reported, and the user
says what happens next (rule 12). After the table is empty the initial coverage
is done and rule 1 takes over: the user names the module.

The table lists the modules that have **not had their first pass**.
`reports/reccmp/` only shows what has already been built, so the order comes
from the reference: **increasing module-code volume**, the smallest UI control
first and `ENGINE.exe` last, so every round starts on the cheapest remaining
target. It is generated, never hand-sorted:

```powershell
python tools\recon\ref_weight.py --md --open
```

A module's own translation units are linked first and the VC6 CRT members after
them, so its own code is the prefix of `.text` up to the first CRT body. The
estimate is exact for five of the seven catalogued modules, +14 bytes for `TOUCH`
and +32 for `WS_BUTTON` (`--check` prints the comparison). At roughly 150-250
bytes per module function the order is also the order of function count. `units`
is the module object count from the Rich header (`*` = the RTM back end,
`0x0b/8168` minus three C++ CRT objects). `.data` is listed because a few modules
carry large static tables or embedded assets (`MAP` 375 KB, `WaterTrail` 309 KB,
`TOOLS_SHIPEDITOR` 229 KB, `TARGET` 218 KB): that is `datacmp`/`GLOBAL` work
without code.

`state` is `open` before the first pass and `partial` while one is under way
(a report exists and `Implemented < function_count`). A module that has had its
first pass is not in this table: its residue and closure live in
`reports/reccmp/index.html` and `notes/<target>.md`.

Priority inside a module: the largest effective deficits first, then markers and
data needed by the diff, then everything else. An unmatched marker is debt.

Regenerated 2026-12-18 with 86 catalogues in place. The CRT-body signature set
grows with every catalogue, so an uncatalogued target's module-code estimate
shrinks toward its true prefix: the previous table (learned from `TOUCH` and the
`WS_*` controls only) overestimated that prefix - `Blood` read 6384 B and led the
queue, then 2696 B before its first pass. `Fire2`, `EXPLOSION`, `Fire_Candle2`,
`animal`, `Fakel2`, `TOOLS_LAUNCHER`, `SHADER`, `CANCLOUDS`, `Fakels_Group`,
`FIRE1`, `FirePlace2`, `DIALOG_EDITOR`, `coordinator`, `sea_sector`, `Blood`,
`SPYGLASS`, `ITEM`, `exp_piece`, `Make_Light`, `sky`, `FOUNTAIN`, `l_flare`,
`ADDRESS_MAKER`, `Fish`, `WS_SLIDER`, `WS_SPIN`, `Tornado`, `DemoLogic`,
`BALLISTIC`, `Lightning`, `EXPLOSION_X`, `shelf` and `FORT` left the queue after their first passes (`notes/fire2.md`,
`notes/explosion.md`, `notes/fire_candle2.md`, `notes/animal.md`,
`notes/fakel2.md`, `notes/tools_launcher.md`, `notes/shader.md`,
`notes/canclouds.md`, `notes/fakels_group.md`, `notes/fire1.md`,
`notes/fireplace2.md`, `notes/dialog_editor.md`, `notes/coordinator.md`,
`notes/sea_sector.md`, `notes/blood.md`, `notes/spyglass.md`, `notes/item.md`,
`notes/exp_piece.md`, `notes/make_light.md`, `notes/sky.md`,
`notes/fountain.md`, `notes/l_flare.md`, `notes/address_maker.md`,
`notes/fish.md`, `notes/ws_slider.md`, `notes/ws_spin.md`,
`notes/tornado.md`, `notes/demologic.md`, `notes/BALLISTIC.md`,
`notes/Lightning.md`, `notes/EXPLOSION_X.md`, `notes/shelf.md`, `notes/FORT.md`, `notes/smoke.md`, `notes/rain.md`, `notes/fall.md`, `notes/ws_list.md`, `notes/drunkard.md` and `notes/cinemasun.md`, `notes/wspopup.md`, `notes/cam_twn.md`, `notes/twn_fontoms.md`, `notes/island.md`, `notes/tacticlogic.md`, `notes/damage.md`, `notes/alphablender.md`, `notes/sea.md`, `notes/fort_cannon.md` and `notes/abordage_loader.md`), with `notes/sun.md`, `notes/flag.md`, `notes/plane.md`, `notes/watertrail.md`, `notes/xwindows.md`, `notes/videocamera.md`, `notes/character_editor.md`, `notes/skip_time.md`, `notes/man.md`, `notes/action_editor.md`, `notes/dialog_terminal.md`, `notes/zombi.md`, `notes/target.md`, `notes/cinema.md`, `notes/fantoms.md`, `notes/tools_shipeditor.md`, `notes/quest_editor.md`, `notes/tools_tactic.md`, `notes/land_sector.md`, `notes/camera_follow.md`, `notes/nsea.md`, `notes/introduction_new.md` and `notes/introduction.md` added; the next fully open module is `SQUAD_CONTROL`.
The generator is the order, not a stored copy of it.

| # | target | own code B | .text B | .data B | units | state |
|---:|---|---:|---:|---:|---:|---|
| 1 | `SQUAD_CONTROL` | 24320 | 53248 | 11480 | 11 | open |
| 2 | `Boarding` | 27520 | 57344 | 10424 | 11 | open |
| 3 | `SAIL` | 28428 | 61440 | 25912 | 8 | open |
| 4 | `CANNON` | 31100 | 65536 | 10968 | 7 | open |
| 5 | `NAVIGATOR` | 47327 | 77824 | 16536 | 13* | open |
| 6 | `CORE` | 56844 | 90112 | 98200 | 9 | open |
| 7 | `RANSACK` | 57804 | 90112 | 163288 | 18* | open |
| 8 | `SHIP` | 62463 | 106496 | 12152 | 9 | open |
| 9 | `MAP` | 68332 | 106496 | 374664 | 17 | open |
| 10 | `TOWN` | 70124 | 102400 | 164536 | 19 | open |
| 11 | `MENU` | 72324 | 102400 | 165144 | 23 | open |
| 12 | `STATUS` | 76604 | 114688 | 167096 | 20 | open |
| 13 | `ENGINE` | 153726 | 196608 | 5711956 | 41* | open |

## Rules

1. **The user names the module - after initial coverage.** No fixed roles, no
   orchestrator/executor split; one writer per module. While the work-queue
   table below is not empty, the order is fixed: it is worked top-down, and the
   end of each module is a checkpoint (rule 12), not a pick. A `partial` module
   stays at its place, so it remains the next module until its first pass is
   done. Once the table is empty the user names the module and the priority
   order inside it applies.
2. **`ref/` is the only oracle.** PotC 1.03, K3, CoAS and Drive V3 sources are
   hints; a form from them is accepted only when `ref` reproduces.
3. **No invented file/line witnesses.** The reference has no `__FILE__` or
   `__LINE__` literals. Do not add asserts or logging that emit them; log
   strings must match the reference bytes.
4. **No cp1251 constraint.** Verified: the reference code/rdata contains no
   Cyrillic. Sources are ASCII/UTF-8.
5. **Toolchain is per module.** Check the compiler/library fingerprint at the
   start of every module. The default is VS6 SP3 (`C2` 12.00.8447) with the
   RTM `VC98\LIB` and `/ML`; `ENGINE`, `NAVIGATOR` and `RANSACK` need the RTM
   back end. Details in `AGENTS.md`; the decision is recorded below.
6. **Measure before editing.** `build.ps1` + `build_debug_vc6.py` + reccmp is
   the only source of numbers. Quote a report value only from the run that
   wrote it. The analysis compile must use `/Zi`: without it the PDB has only
   publics and the report shows decorated names instead of `TOUCH::Init`.
7. **No byte patches.** Only source, `.dsp`/`.dsw` and build config.
8. **Data is annotated when the diff needs it**: `GLOBAL`, `STRING`, `VTABLE`.
   Target: `datacmp` 0 issues.
9. **Every real reference function is marked.** IDA may miss functions; the
   inventory's call-target scan is the guard.
10. **Reports are generated, never hand-edited.** The pre-commit hook
    regenerates the JSON+HTML for touched targets and refreshes `index.html`.
11. **Commit conventions:** `recon(<Target>): Accuracy A -> B, Progress A -> B`
    (or `+N matched`), `tools(...)`, `docs: ...`, `build(...)`.
12. **An implemented module leaves the queue, and the pass pauses.** As soon as
    a target has had its first pass (every module body implemented and matched,
    `Implemented == function_count`, `datacmp` 0, `verexp` empty, both vtables
    100), delete its row from the queue table (`--open` in the generator
    already omits it) and **stop**: report the measured numbers and the open
    rows, then ask the user how to continue - the next queue row, the residue
    of this module, or something else. The queue lists modules without a first
    pass, not open residue: closure is tracked by `reports/reccmp/index.html`,
    the per-row evidence by `notes/<target>.md`.

## Decisions

1. **Reccmp closure, not byte identity** (2026-12-12, user directive).
2. **Approach A — fresh SD1 tree; PotC is a hint library** (2026-12-12). The
   v1 module frame (`CreateEntity` + `Init(api)`) differs from PotC's VMA
   registry, so PotC modules are not a base.
3. **`ENGINE.exe` is a target** in the same queue (2026-12-12).
4. **cp1251 is dropped** after checking the binaries for Cyrillic
   (2026-12-12).
5. **Offline IDA/Ghidra base is the default; REA only on demand**
   (2026-12-12).
6. **The DMC pre-commit report hook is ported**, including `index.html`
   (2026-12-12).
7. **Pilot is `TOUCH.dll`** (2026-12-12).
8. **No `/GX`** (2026-12-13): the reference modules carry no C++ exception runtime,
   so `build.ps1` compiles with `/GX-`. With `/GX` every module linked ~1 KB of
   `?terminate`/`?_CallSETranslator`/`?__CxxUnhandledExceptionFilter` that the
   reference does not have; `WS_BUTTON`'s `.text` went `0x5a32` -> `0x4b42`
   against the reference's `0x4b32`. Note that changing the compiler flags
   reshuffles the ICF survivors on the folded `ret 4`/`ret 8` stubs, so the
   catalogues have to be re-pointed after any such change.
   **Exception (2026-12-13): `MESSAGE_TERMINAL`.** Its reference does link the
   C++ EH/RTTI runtime (`___CxxFrameHandler`, `?__CxxThrowException@8`,
   `?_CallSETranslator`, type_info, SEH prologues on every handler), so that
   target's row in `targets.json` passes `/GX` and the other 104 keep `/GX-`.
   Verified with a probe TU: `/GX` links exactly those bodies. Details in
   `notes/message_terminal.md`.
9. **Slot 0 of the v1 frame is a virtual destructor** (2026-12-13): `entity.h` declares `virtual ~Entity()`, so VC6 puts the scalar deleting destructor in slot 0 (one entry, `??_E` folds). Five modules unchanged, `WS_BUTTON` +1.56.
9. **SD1 uses VS6 SP3 (back end 12.00.8447) + RTM `VC98\LIB` + `/ML`**
   (2026-12-13). Build 8168 in the Rich table is the **CRT**; the **module
   objects** carry `0x0b/8447`, one per translation unit (`TOUCH` 1,
   `ITEM`/`MODEL` 2, `MENU` 23). `ENGINE`, `NAVIGATOR` and `RANSACK` are the
   RTM-back-end exceptions. SP5/PP is not an SD1 baseline.
10. **An empty target is closed structurally** (2026-12-13, user directive).
   `PLAYER.dll` ships with no export directory and no module body: its own
   objects were COMDATs that the original `/OPT:REF` link dropped, so the whole
   reference `.text` is static CRT and `reccmp --nolib` has nothing to compare
   (`0 / 0`). Such a target is closed when `ref_inventory` reports **0 module, 0
   unknown** bodies, `datacmp` is 0, `verexp` is empty, `vtable` is 100%, and
   `blindspots`/`structure_audit` show no missed module body; its canonical
   report is recorded as `0 / 0`, not as an unfinished row. `PLAYER` is closed
   this way. Evidence and the byte-identity negative result: `notes/player.md`.

## Residues

Per-row evidence lives in `notes/<target>.md`; the live numbers come from
`reports/reccmp/`. Compiler tie-break rows may be investigated against the
external references in `D:\msvc6-research\` (see "Compiler research
references"); any resulting form change is still measured with `build.ps1` +
reccmp, never assumed from the decompilation.

| target | open rows |
|---|---|
| `INTRODUCTION` | 89.43 / 89.43, 82/82: 49 function rows + 5 vtables exact; 33 compiler/source-shape residues (`BlendSurfaces` 0.2564, `Layout` 0.4073, `IntroDrawText` 0.4132, `ClipScreenRects` 0.4476, `ClipRects` 0.4885, `ResolveAt` 0.5657, `ResolveIni` 0.6154, `ProcessMessage` 0.6618, `INTRO_ELEMENT` ctor 0.6957, `GetFont`/`LoadConfig` 0.6983, `Init` 0.7050, plus 22 higher rows); first pass clean (no raw pointer arithmetic/goto spaghetti): OLD-only `LoadCachedImage`/`ClipScreenRects`/`BlitImage`, `aImage`/data layout verified against OLD ref, `LoadRecord` keeps the reference's uninitialized `image` read (original UB, documented), folded `0x10004250` catalogued as `INTRO_ELEMENT::OnNotify`; 228 globals MATCH, `.text` `0xc030` accepted/analysis (ref `0xbfda`), Rich `LIB-DIFF` (10 TUs vs 14 reference module objects), audit clean (`notes/introduction.md`) |
| `INTRODUCTION_NEW` | 90.07 / 90.07, 79/79: 50 function rows + 5 vtables exact; 29 compiler/source-shape residues (`BlendSurfaces` 0.2564, `Layout` 0.4073, `IntroDrawText` 0.4132, `ClipRects` 0.4885, `ResolveAt` 0.5657, `LoadRecord` 0.5863, `ResolveIni` 0.6154, `ProcessMessage` 0.6618, `Init` 0.7107, `LoadConfig` 0.6983, `f4` 0.7036, `INTRO_ELEMENT` ctor 0.6957, `GetFont` 0.6983, `INTRO_FONT` ctor 0.7027, `ClipBlit` 0.7053 and 15 others); two passes 90.03 (`829d5cd`) -> 90.07 (`84028dc`): second pass removed raw pointer arithmetic (`INTRO_SIZE`/`INTRO_VIEW` typed structs, BlendSurfaces pitches in elements) and Layout/InputChar goto flow, independent audit clean; 225 globals MATCH, `.text` `0xbde0` accepted/analysis (ref `0xbd5a`), Rich `LIB-DIFF` (10 TUs vs 14 reference module objects, accepted class), accepted under the 2-3-pass rule (`notes/introduction_new.md`) |
| `nsea` | 85.19 / 85.19, 69/69: 48 function rows + 4 vtables exact; 21 source-shape/stack-slot residues (`BuildPatch` 0.1567, `AddRowCorrection` 0.1934, `AddCornerVertex` 0.2308, `FFT1D` 0.2330, `AddColumnCorrection` 0.2350, `NSEA_LOD::Update` 0.2395, `UpdateTransform` 0.2584, `FillPatchVertices` 0.2895, `GeneratePatch` 0.3680, `BuildQuadtree` 0.4589, `CalcDistanceFactor` 0.4706, `ColorizeVertices` 0.4975, `GenerateSpectrum` 0.6080, `NSEA::NSEA` 0.6438, `TestPoint` 0.6705, `NeighborG` 0.7174, `NeighborF` 0.7609, `UpdateLodLevels` 0.8222, `NSEA_COMPLEX::Copy` 0.8571, `NSEA_VEC3::Copy` 0.8889, `TestBox` 0.9259); three passes 79.61 (`e74299b`) -> 84.61 (`dcbb0ec`) -> 85.19 (`751e895`): pointed `NSEA_InitLods` helper with scoped `inline_depth(1)` fixed `NSEA_MID::vftable` to 100%, pragma removed from header include, `~NSEA`/`Init`/`NeighborA-E/H` closed, BuildPatch/GeneratePatch/AddColumn/AddCorner/FFT1D/Update raised; 6 globals MATCH, `.text` `0x87d2` accepted/analysis, Rich `COMPILER-MATCH`, audit clean; accepted under the 2-3-pass rule (`notes/nsea.md`) |
| `CAMERA_FOLLOW` | 87.69 / 87.69, 21/21: 16 rows + 3 vtables exact (`Init`, `Find` closed to 100, `trace` 96.69); 5 source-shape/stack-slot residues (`Realize` 0.2274, `Move` 0.3352, `ProcessMessage` 0.3914, `f5` 0.4944, `trace` 0.9669); three passes 80.14 (`bc610e5`) -> 81.82 (`d8b81d2`) -> 87.69 (`6cb4564`): CVECTOR single clean definition (no ODR macro), trace rewritten with CVECTOR operators/vertex pos, CVECTOR ctor exact (scoped `inline_depth(0)` at Move norm), Init zero temps and Find closed; 27 globals MATCH, `.text` `0x99ca` accepted/analysis (ref `0xae4a`), Rich `LIB-DIFF` (CRT closure), audit clean; accepted under the 2-3-pass rule (`notes/camera_follow.md`) |
| `land_sector` | 97.48 / 97.48, 41/41: 27 rows + 3 vtables exact (Check_exit effective 100, raw 96.95); 11 compiler/layout residues (`ResolveIni` 0.6944, `Realize` 0.8583, `f5` 0.8621, `ProcessMessage` 0.8652, `Check_dlg` 0.8947, `setzombie` 0.9115, `LoadLocation` 0.9481, `LAND_SECTOR_PATH` ctor 0.9663, `Check_exit` 0.9695, `Init` 0.9760, `LoadGoodsWeight` 0.9884); two rework passes 90.36 -> 97.53 -> 97.48 removed raw payload cursor and dummy/dead locals (typed `LAND_MESSAGE_FULL`, `SetVector` helper), fixed LoadLocation/setzombie/Realize/ProcessMessage logic, removed `(void)` params; 199 globals MATCH, `.text` `0xc25a` (ref `0xc2ba`), Rich `LIB-DIFF` (CRT closure), audit clean with documented LoadLocation switch-table/EH span exception (`notes/land_sector.md`) |
| `TOOLS_TACTIC` | 98.52 / 98.52, 41/41: 37 rows + 3 vtables exact; 4 compiler/layout residues (`DrawShips` 0.7135, `f4` 0.8768, `Init` 0.9071, `OnMouseMove` 0.8951); second pass closed `BuildSaveBlock`/`LoadTactic` (implicit double assignment), `ProcessMessage` (`selName` local), `BuildUI` (geometry-first widget signatures + inline `LoadNationsInto` helper), `LoadMap` (tail string block moved so `.dlt` literal is at 0x1000ee48; annotation `STRING`), and raised `Init` 0.8773 -> 0.9071 (vertex-loop field order); 351 globals MATCH (`asc_1000EE48` now `STRING`), Rich `LIB-DIFF` (CRT closure), audit clean (`notes/tools_tactic.md`) |
| `QUEST_EDITOR` | 97.48 / 97.48, 49/49: 36 rows + 3 vtables exact; 13 compiler/layout residues (`ReplaceRecord` 0.7776, `DeleteRecord` 0.7876, `ReadHeader` 0.8029, `ProcessMessage` 0.8439, `GetRecordName` 0.8904, `SaveRecord` 0.9063, `FormatContent` 0.9316, `QUEST_IDF::Open` 0.9444, `Init` 0.9446, `Create` 0.9524, `BuildItems/Goods` 0.9928, `BuildRanks` 0.996); rework removed raw pointer arithmetic via typed `AppendDword`/`AppendBytes`/`ReadDword` helpers, confirmed ref no-op `strcpy(m_name,m_name)`, unnamed unused params; 314 globals MATCH, Rich `LIB-DIFF` (CRT closure), audit clean (`notes/quest_editor.md`) |
| `TOOLS_SHIPEDITOR` | **closed**, 100.00 / 100.00, 53/53 (all 53 function rows + 5 vtables raw 100): final `BuildUI` closed 96.10 -> 100 via the inline `LoadNationsInto` helper (IDF failure-path destructor layout) and restoring the reference parameter order of `CreateEditControl`/`CreateBackgroundControl` (geometry before text/style; same `__fastcall` register/stack homes, callee bodies remain 100, catalogue names updated to our PDB `?CreateEditControl@@YIHHMMMMPBDH@Z` / `?CreateBackgroundControl@@YIHHMMMMH@Z`); second pass closed `ProcessMessage` 68.54 -> 100 and `SHIP_EDITOR_TIME` ctor 79.01 -> 100; `.text` `0xd26a` (ref `0xd29c`), 326 globals MATCH, Rich `LIB-DIFF` (CRT closure), audit clean (`notes/tools_shipeditor.md`) |
| `FANTOMS` | 99.41 / 99.41, 42/42: 40 rows + 5 vtables exact; 2 compiler/layout residues (`GetShipName` 0.8966, `ProcessMessage` 0.8563); third pass closed `FantomCargo` ctor (`60000`/float/block04 constants/block1C field-order interleave, 40 insns), `AddGood`/`RemoveGood`/`AddSpecial` (explicit `i`/`offset` while loop + direct `(char*)m_tableA/B + offset` in both checks, CSE `eax` pointer), and `__DllMainCRTStartup@12` 98.63 -> 100 (moved `GLOBAL __adjust_fdiv` from 0x1000e40c to real reference 0x1000e408; 0x1000e40c is static `___proc_attached`, left unannotated so both sides render `<OFFSET1>`), and raised `GetShipName` 85.87 -> 89.66 (single-scan fallthrough `strcpy` shape, 87 insns exact; remaining register/epilogue tie-breaks); `ProcessMessage` remains 21 inline CalcWeight + 23 calls (frame 0x288 vs ref 0x284, -0x10 pointer/setup residue; coalescing scales matched frame but fell to 77.26 and was reverted); `.text` ref 0xabcc vs accepted 0xaba0, 7 globals MATCH, `.data` module block byte-identical, Rich `LIB-DIFF` (CRT closure), audit clean (`notes/fantoms.md`) |
| `Fly` | **closed**, 100.00 / 100.00, 17/17 (all 17 rows + 3 vtables raw 100): second pass closed `ProcessMessage` 0.8916 -> 100 (hoisted `FLY_MESSAGE_CURSOR` payload pointer before the type check; `FLY_VEC3 centre(m_pos[0], m_pos[2], m_pos[2])`) and `Realize` 0.7243 -> 100 (same float constructor, local computed `y`/`z`/`x` stored `x`/`y`/`z` restoring frame `0x14`/`t` spill, `* 0.1f` double-promoted literal at `0x10006130`); `.text` `0x4702`, accepted `.rdata` `0x8b9` and `.data` `0xd20` equal ref, Rich `COMPILER-MATCH`, audit clean (`notes/fly.md`) |
| `Cinema` | 99.38 / 99.38, 39/39: 35 function rows + 4 vtables exact; 4 compiler/scheduling residues (`ParseRecords` 0.9286, `ApplyEvent` 0.886, `LoadModel` 0.9443, `Realize` 0.954); fourth pass 97.58 -> 99.38 closed `f5`, `Load`/`Dispatch` (`.ani` STRING markers), `StartEffect`, `CreateFrameA`, `OpenFile` (`CINEMA_TRACK_FRAME()` + `new[]` artifact; folded survivor markers renamed), `GetRatio`, `??1ifstream`, fixed `CINEMA_VIEW` angle offset; 100 globals MATCH, `.text` `0xa270` (ref `0xa250`), Rich `COMPILER-MATCH`, audit clean (`notes/cinema.md`) |
| `TARGET` | 98.75 / 98.75, 56/56: 52 rows + 4 vtables exact; 4 compiler/layout residues (`ResolveIni` 0.7826, `f4` 0.6846, `Init` 0.8800, `UpdateGeometry` 0.9518); second pass 91.90 -> 98.33 fixed the seven loaders (`SetString`+inline `GetField` form), `FindMarker` (goto fail/found), `TARGET_IDF::Open`, `SetupFace`, `Realize` to 100; third pass closed `TARGET_MATRIX::Build` and `TARGET_PATH::TARGET_PATH` to 100 (86 build slashes, 4-byte x87 temp); fourth pass raised `Init` 0.8173 -> 0.8800 (`int size[4]` with second `v29(size + 2)`, panel RECT declarations hoisted), `UpdateGeometry` 0.9453 -> 0.9518 (removed `fE2` copy) and `ResolveIni` 0.6714 -> 0.7826 (self-contained token loop, marker in `edi`, frame `0xc04`); 205 globals MATCH, `.rdata` equal, Rich `LIB-DIFF` (CRT closure), audit clean (`notes/target.md`) |
| `zombi` | 96.13 / 96.13, 42/42: 32 rows + 5 vtables exact; 10 compiler/layout residues (`AvoidCollisions` 0.6673, `f4` 0.7228, `ScanZombies/ScanMen` 0.8216, `ProcessMessage` 0.8422, `Realize` 0.8686, `CheckPathPoint` 0.8846, `LoadActions` 0.9012, `UpdateAI` 0.9118, `Init` 0.9349); three passes 93.08 -> 95.11 -> 96.13 fixed real side effects/shape (payload scratch union, function-scope locals, probe order); 14 globals MATCH, .data byte-identical, Rich `LIB-DIFF` (CRT closure), audit clean (`notes/zombi.md`) |
| `DIALOG_TERMINAL` | 90.14 / 90.14, 50/50: 30 rows + 4 vtables exact; 20 compiler/layout residues (`DT_TEXT::FindTag` 0.4335, `SelectRecord` 0.4734, `Render` 0.4869, `IsLinkOne` 0.5526, `Layout` 0.6106, `ResolveAt` 0.6112, `ResolveIni` 0.6431, `SelectIndex` 0.6667, `LoadDialog` 0.7586, `Realize` 0.7692, `ProcessMessage` 0.7783, `UpdateSlide` 0.8279, `f5` 0.8520, `GetString` 0.8683, `WrapText` 0.8869, `Init` 0.9327, `LoadFile` 0.9522, `DT_PATH` ctor 0.9663, `GetLink` 0.9720, `SelectLink` 0.9919); third pass fixed `v66` cdecl dispatch shape and closed `Setup`/`FindMarker` to 100; 84 globals MATCH, Rich `LIB-DIFF` (CRT closure), audit clean (`notes/dialog_terminal.md`) |
| `ACTION_EDITOR` | 98.88 / 98.88, 47/47: 42 rows + 3 vtables exact; 5 compiler/layout residues (`ProcessMessage` 0.8839, `ReadHeader` 0.9065, `BuildActionContent` 0.9563, `FormatAction` 0.9831, `LoadActionRecord` 0.7429); third pass closed `BuildCommands`, `BuildItems`/`BuildGoods` (`__chkstk` marker), `BuildDialogLinks`, `ACTION_IDF::Open` (goto fail), `ACTION_QUEST_FILE::LoadRecord` (signed `size`/`m_dataSize`, two bytesRead locals), `GetRecordName` (goto fail), raised `FormatAction` 91.45 -> 98.31, `BuildActionContent` 90.86 -> 95.63 (`dword *used = &m_used` top init + early return), `ReadHeader` 80.29 -> 90.65 (`memcpy`), `LoadActionRecord` 65.95 -> 74.29, and aligned module `.data` by linking `0_data.cpp` first while dropping the bogus `g_unknownA064` padding marker; 285 globals MATCH, `.text` `0x7dd6` (ref `0x7dbc`), Rich `LIB-DIFF` (CRT closure), audit clean (`notes/action_editor.md`) |
| `MAN` | 95.67 / 95.67, 32/32: 24 rows raw-exact + `LoadActions` effective 1.0 (raw 0.9614) + 5 vtables exact; 7 compiler tie-break residues: `CheckCollision` 0.6292, `f5` 0.6308, `Update` 0.8092, `ProcessMessage` 0.8202, `Realize` 0.8315, `Open` 0.9444, `Init` 0.9501; second pass fixed real logic/source errors (`m_22EFC`, `m_positions[]` indices, switch shapes) 91.99 -> 95.67; 20 globals MATCH + 87 strings + 33 literal-pool constants, module `.data` byte-identical, Rich `LIB-DIFF` (CRT closure), audit clean (`notes/man.md`) |
| `SKIP_TIME` | 96.90 / 96.90, 37/37: 29 effective-exact rows + 3 vtables exact; 8 compiler tie-break residues: `SelectBehavior7` 0.6705, `Realize` 0.7195, `SelectBehavior8` 0.7832, `Init` 0.8504, `Open` 0.9444, `ProcessMessage` 0.9464, `SelectBehaviorDefault` 0.9655, `LoadIndex` 0.9744; 191 globals/constants MATCH, module `.data`/`.rdata` blocks byte-identical, Rich `LIB-DIFF` (CRT closure), audit clean (`notes/skip_time.md`) |
| `CHARACTER_EDITOR` | 99.82 / 99.82, 44/44: 43 rows + 5 vtables exact; 1 compiler tie-break residue: `CalcExperience` 0.9189; `Init`, `SaveCharacter`, `DeserializeData`, `CHARACTER_TIME` ctor and `SerializeData` closed to 100 (handle fill loops, literal `strcmp` expansion with two `STRING` markers, signed `m_class` loop bound, ascending `m_1C`/day source order, `*size` after copies); 183 globals + 2 strings MATCH, Rich `LIB-DIFF` (ref-only CRT product 12/7291), audit clean (`notes/character_editor.md`) |
| `VideoCamera` | 91.39 / 91.39, 32/32: 27 rows + 5 vtables exact; 5 source-shape residuals: `VIDEO_AVI::Frame` 0.3152 (reference body is inline asm from PotC/DR8 `Copy555/565/888/8888`; clean C++ keeps masks/shifts/strides), `Realize` 0.3286, `Collide` 0.3462, `ProcessMessage` 0.5928, `f5` 0.6611; `VIDEO_AVI::Open` closed to 100 via sibling `VideoWriter.cpp` shape; 27 globals MATCH, module `.data` block byte-identical, `vfw32.lib`, Rich `COUNT-DIFF` (unmarked CRT only), audit clean (`notes/videocamera.md`) |
| `XWINDOWS` | 95.49 / 95.49, 38/38: 29 rows + 4 vtables exact; 9 compiler tie-break residues: `WS_BACKGROUND::QuadBand` 0.5135, `QuadInit` 0.6403, `XWINDOWS::ProcessMessage` 0.6423, `WS_LIST::f5` 0.8508, `MoveItem` 0.8571 (reference has unreachable dead guard), `WS_BACKGROUND::Faces` 0.9130, `WS_LIST::ProcessMessage` 0.9248, `WS_BACKGROUND::ProcessMessage` 0.9443, `WS_LIST::Init` 0.9949 (effective 1.0); 21 globals MATCH, module `.data` block byte-identical, Rich `COMPILER-MATCH`, audit clean (`notes/xwindows.md`) |
| `WaterTrail` | 92.51 / 92.51, 47/47: 31 rows + 6 vtables exact; 16 source-form/scheduling/register residues incl. documented `BuildStrip` `int3` caveat (no inline asm; reference debug trap omitted) - `WATER_TRAIL_CORE::Update` 0.3130, `BuildStrip` 0.4804, `CreateEntity` 0.5647, `UpdateTrail` 0.6120, `TRAIL_POINT::Append` 0.7513, `TRAIL_POINT::Reset` 0.7791, `ProjectVertexE00` 0.8117, `Init` 0.8320, `ProcessMessage` 0.8362, `TRAIL_PARTICLE::Render` 0.8856, `TRAIL_PARTICLE::Update` 0.8942, `Realize` 0.8947, `ClipPolygon` 0.8958, `ResetTrail` 0.9310, `Spawn` 0.9683, `f4` 0.9942; scalar deleting destructors exact via `/Ob2` + 5-TU split, 35 globals MATCH, Rich `COMPILER-MATCH`, audit clean (`notes/watertrail.md`) |
| `PLANE` | 93.08 / 93.08, 43/43: 28 rows raw-exact + `HandleCommand2000` effective 1.0 (raw 0.9038) + 4 vtables exact; 14 compiler allocation/order tie-break residues: `AdvanceGroupOrder` 0.4588, `IsHostile` 0.5041, `SetShipOrder` 0.5277, `UpdateFleetOrders` 0.7294, `GetGroupRatio` 0.7703, `BuildTargeters` 0.8087, `ChooseShipOrder` 0.8167, `ProcessMessage` 0.8256, `EvaluateOrders` 0.8412, `UpdateTactics` 0.9293, `PLANE_IDF::Open` 0.9444, `ProcessEngagements` 0.9474, `Init` 0.9584, `UpdateShipEffects` 0.9630; 26 globals + 26 strings MATCH, module `.data` block byte-identical, Rich `LIB-DIFF` (CRT closure), audit clean (`notes/plane.md`) |
| `FLAG` | 91.03 / 91.03, 24/24: 6 register/stack/scheduling/source-shape residues - `Init` 0.7586, `RebuildMesh` 0.6644, `f4` 0.7020, `Render` 0.4341, `FLAG_AddVectors` 0.7308, `ProcessMessage` 0.5581; 18 rows + 3 vtables exact; 1 global + 2 strings MATCH, module `.data` block byte-identical, `.rdata` equal size (literal order differs), Rich `COMPILER-MATCH`, audit clean (`notes/flag.md`) |
| `SUN` | 87.25 / 87.25, 13/13: 5 residues - `f4` 0.4930, `Realize` 0.6055, `LoadWeatherIni` 0.7902, `UpdateWeather` 0.8953, `ProcessMessage` 0.5586; 8 rows + 2 vtables exact; 2 globals MATCH, 43 STRING markers, module .data/.rdata blocks byte-identical, Rich `COMPILER-MATCH`, audit clean (`notes/sun.md`) |
| `ABORDAGE_LOADER` | 96.62 / 96.62, 50/50 (incl. IDF scalar dtor/Close, `ABORDAGE_LOADER_PATH` dtor, CRT `_srand`): 8 codegen residues - `NormalizeAngle` 0.7119, `InitFace` 0.7500, `Init` 0.9833, `Realize` 0.6809, `f4` 0.9839, `ProcessMessage` 0.6667, `ExtractToken` 0.5510, path ctor 0.9663; 42 rows + 3 vtables exact; 167 globals MATCH, module data block matches ref, Rich `LIB-DIFF` (benign discarded-TU closure: `AliasObj60` x3, same CRT code members plus uncalled `strchr.obj`), audit clean (`notes/abordage_loader.md`) |
| `FORT_CANNON` | 89.13 / 89.13, 35/35: 15 codegen residues — `Init` 0.9667, `ProcessMessage` 0.7532, `DistributeShots` 0.5455, `SpawnShot` 0.9082, `FireShot` 0.6124, `AddTarget` 0.8440, `SelectTarget` 0.4725, `ApplyDamage` 0.8418, `FindMarker` 0.5276, path ctor 0.9663, `ResolveIni` 0.6294, `GUN::Launch` 0.8545, `Update` 0.9074, `AddValue` 0.5673, `GetValue` 0.8000; 20 rows + 4 vtables exact; 45 globals MATCH, module data block matches, Rich `LIB-DIFF` (LNK/CRT closure), audit clean (`notes/fort_cannon.md`) |
| `sea` | 96.33 / 96.33, 24/24: 7 residues — `Init` 0.9645, `f4` 0.5183 (dead `rdtsc` omitted; stack-slot/FPU scheduling and register roles; `/Ow` target flag), `Realize` 0.9684, `BuildWaveTables` 0.8203, `WaveHeight` 0.9630, `ProcessMessage` 0.8677, `SEA_MATRIX::Build` 0.9790; 17 rows + 3 vtables exact; 15 globals MATCH, `.rdata` equal, Rich `COMPILER-MATCH`, audit clean (`notes/sea.md`) |
| `AlphaBlender` | 94.04 / 94.04, 36/36: 9 codegen residues - `CreateEntity` 0.5789, `ProcessMessage` 0.9694 (shared tail/item variable, direct `message->reserved` loop conditions, `AllocateId` `>0`; remaining case-0x10002 loop-preheader + inlined `EnsureItemCapacity` realloc schedule ties), `f4` 0.7113, `AddSegment` 0.9303, `Load` 0.9831 eff 100, `SetMatrix` 0.6897, `AddRecord` 0.7218, `BuildRenderList` 0.7313, `SortEntries` 0.5231; 27 rows + 4 vtables exact; 1 global MATCH, `.rdata` equal, `.data` `0xd18` vs `0xd38` (CRT closure), Rich `COMPILER-MATCH`, audit clean (`notes/alphablender.md`) |
| `DAMAGE` | 95.22 / 95.22, 25/25: 6 codegen/source-form residues - `CreateEntity` 0.9722, `ProcessMessage` 0.7973 (typed cursor, aligned type-14 tail), `SetStain` 0.6312, `FreeStain` 0.7459, `FindFreeStain` 0.9659 (aligned return-branch layout), `RestoreStain` 0.6654 (`MoveByNormal` exact via inline edge/cross/normalize/update helpers); 19 rows + 3 vtables exact; 14 globals MATCH, `.text` `0x6efa` against `0x6f0a`, Rich `COMPILER-MATCH`, audit clean (`notes/damage.md`) |
| `tacticlogic` | 97.37 / 97.37, 38/38 (incl. compiler `$E4`/`$E2`): 7 codegen residues - `TACTIC_IDF::Open` 0.9444, `TACTIC_SHIP_TIME` 0.7901, `AddLink` 0.8667, `ShowResult` 0.8457, `ProcessMessage` 0.7164, `LoadNames` 0.9823 eff 100, `LoadShips` 0.8359; 31 rows + 5 vtables exact; 160 globals MATCH, module `.data` block `0x660` B identical, `.rdata` equal, Rich `LIB-DIFF` (LNK/CRT closure), audit clean (`notes/tacticlogic.md`) |
| `ISLAND` | 90.63 / 90.63, 40/40 (incl. `ISLAND_PATH` dtor + CRT `_srand`): 13 codegen residues — `FindMarker` 0.5276, `ISLAND_PATH` 0.9663, `ResolveIni` 0.6294, `Init` 0.5561, `ProcessMessage` 0.5845, `LoadModels` 0.5641, `LoadContext` 0.5183, `FortYouCanEnter` 0.6824, `FortAssault` 0.7129, `ISLAND_IDF::Open` 0.9444, `LoadIndex` 0.9744, `ISLAND_FORT_TIME` 0.7901, `GetValue` 0.8000; 27 rows + 6 vtables exact; 51 globals MATCH, module `.data`/`.rdata` blocks match ref, Rich `LIB-DIFF` (LNK/CRT closure), audit clean (`notes/island.md`) |
| `twn_fontoms` | 96.52 / 96.52, 36/36: `Init` 0.9913 (ref rep stosd 17 dwords incl. 2 adjacent slots; clean 15-queue memset), `ProcessMessage` 0.8000 (temp spills), `CheckZombi`/`CheckMan` 0.7731 (x87 order/slots), `CheckTrace` 0.8045 (frame/operand order), `UpdateDirection` 0.9661 effective 100 (fld/fadd order), `Realize` 0.7317 (register/slot/branch shape), `LoadActions` 0.8738 (register/slot/loop layout); 28 rows + 4 vtables exact; 12 constants + 51 strings annotated, module `.data`/`.rdata` blocks identical, Rich `LIB-DIFF` (CRT/LNK closure), audit clean (`notes/twn_fontoms.md`) |
| `cam_twn` | 88.12 / 88.12, 21/21: 8 residue rows — `Init` 0.9484 (branch placement), `CheckZombi` 0.6733, `Execute`/`Realize` 0.6029 (frame/stack temps), `xyztoaxay` 0.5200, `f5` 0.6644 (tail-merged `v77`), `chaek_free_pos` 0.3532 (stack-slot colouring), `ProcessMessage(MESSAGE*)` 0.9144, `CAM_TWN_CONTROLS::Find` 0.7778; 13 rows + 3 vtables exact; 27 globals MATCH (incl. restored dead `.data`/`.rdata` strings), module `.data`/`.rdata` blocks match ref, Rich `COUNT-DIFF` (CRT closure), audit clean (`notes/cam_twn.md`) |
| `WSPOPUP` | 99.15 / 99.15, 39/39 (incl. `RECT_F::Floor` + font helpers): `WSPOPUP::Init` 0.6667 (dead local RECT stack init in ref; dummy locals forbidden); `WSPOPUP_PATH::WSPOPUP_PATH` 100 (literal `strcat(m_path, "\\")` restores `repne scasb` + word store; `0x1000b030` catalogued as `STRING`), `WSPOPUP_IDF::Open` 100 (standard error-exit `goto fail` shares the null-handle/`ReadFile` failure epilogue), `WSPOPUP::ProcessMessage` 100 (type-14 `return 0;` prevents shrink-wrapping `esi/edi`; `0x10002e40` catalogued `__chkstk`), `WSPOPUP::CheckScroll` 100 (combined `||` condition yields the shared `return 1` block; case braces keep it standalone under `/Ob2`); 38 rows + 4 vtables exact; 44 globals + 1 string MATCH, module initialized `.data` block byte-identical, 7 TUs Rich `LIB-DIFF` (ref-only linker entries), audit clean (`notes/wspopup.md`) |
| `CinemaSun` | 94.81 / 94.81, 17/17 (incl. module-defined `_DllMain@12`): `CINEMASUN::ProcessMessage` 0.6513 (register/shrink-wrap/id-dispatch), `CINEMASUN::Apply` 0.7924 (stack-temp/slot colouring, -0x60 body), `CINEMASUN::LoadWeatherIni` 0.6739 (frame 0x59c vs 0x598, key table +4, loop shape); 14 rows + 2 vtables exact; 12 globals MATCH, `.rdata`/`.data` equal, `.text` `0x5f86` against `0x5fe6`, Rich `LIB-DIFF` (one ref-only library entry), audit clean (`notes/cinemasun.md`) |
| `drunkard` | 96.87 / 96.87, 28/28: `DRUNKARD::Init` 0.9875, `DRUNKARD::ProcessMessage` 0.6855 (typed `DRUNKARD_MESSAGE_CURSOR`, `m_currentFrame` pointer), `DRUNKARD::Realize` 0.6676, `DRUNKARD::LoadAnimSet` 0.8399, `DRUNKARD_FILE::Open` 0.9444; 23 rows + 5 vtables exact; 25 globals MATCH, module `.data` block 502 B byte-identical to ref (CRT date strings explain `0x2338` vs `0x2418`), `.text` `0x7d2c` against `0x7d1c`, Rich `LIB-DIFF` (linker entry), audit clean (`notes/drunkard.md`) |
| `WS_LIST` | **closed**, 100.00 / 100.00, 18/18 (16 rows raw exact; `Init` raw 0.9949 / effective 100, `ProcessMessage` raw 0.9975 / effective 100): `f5` raw 100 via function-scope `x`/`y`/`count`/`i` (y home slot `[esp+0x14]`), shared `done:` exit for 0x201-final/0x204, and `const long & visibleRows = m_visibleRows` around the 0x20A clamp (557 instructions); `LayoutArrows` raw 100 via local `float downTop`/`downBottom` (x87 `fld`/`fst` + 4-byte spill slot, 332 B / 78 instructions); 16 rows + 2 vtables raw exact; 15 string globals MATCH, `.text` `0x62f2` equal ref, target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`, Rich `COMPILER-MATCH`, audit clean (`notes/ws_list.md`) |
| `FALL` | 95.92 / 95.92, 15/15: `FALL::Realize` 0.3873 (1125 vs 1141 instructions, all 21 calls/fields/branches present; stack-slot/x87 temp materialisation and scheduling tie-break, frame `0x554` vs `0x558`); other 14 rows + 3 vtables exact; 6 globals MATCH, `.text` `0x7502` against `0x7522`, `.rdata`/`.data` equal, Rich `COMPILER-MATCH`, audit clean (`notes/fall.md`) |
| `Rain` | 94.26 / 94.26, 18/18: `RAIN::Init` 0.9921 effective 100, `RAIN::f4` 0.8276, `RAIN::DrawDrops` 0.3422 (318 vs 319 instructions, matching FP/op multiset; remaining register/spill/stack-frame tie-breaks), `RAIN::Realize` 0.7968; 14 exact rows + 3 vtables, 1 guard variable MATCH (`buffer` GLOBAL annotated), `.text` `0x5352` against `0x5382`, `.data` equal, Rich `COMPILER-MATCH`, audit clean (`notes/rain.md`) |
| `Smoke` | 96.74 / 96.74, 35/35: `CFireFort::Init` 0.8636, `CFireFort::Update` 0.9911 effective 100, `CFireFort::Prepare` 0.8853, `CSmoke::Init` 0.8875, `CSmoke::Update` 0.9227, `CSmoke::SpawnParticle` 0.9854 effective 100, `CSmokeContainer::Init` 0.8246, `CSmokeContainer::ProcessMessage` 0.4762 (common `MESSAGE*` signature with local typed `SMOKE_FIELD*` cursor; reference updates `[ebp+8]` in place); 27 exact rows, 4 globals, 5 vtables 100, audit clean, Rich `COMPILER-MATCH` (`notes/smoke.md`) |
| `WS_VRADIO` | **closed**, 100.00 / 100.00, 13/13 (all rows raw 100): target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` disable `/O2` `/Gf` string pooling (separate literal blocks, `.data` `0xee0` equal to reference); `/Ow` closes `Init` (148/148, call-setup hoists) and `ProcessMessage`; `long size[2]`/`MESSAGE_HEAD msg` at function scope before `text` fixes the frame/header-copy/`size[2]` slots and x87 orders, and typed `cursor.rect` (`++cursor.words; m_clip = *cursor.rect;`) with `m_rowHeight + m_area.left` closes `ProcessMessage` (352 code instructions + relative jump table exact). `.text` `0x5542`, accepted `.rdata` `0x932`, `.data` `0xee0` equal, `.reloc` `0x60e` against `0x610`, Rich identical (`COMPILER-MATCH`), `datacmp` 0, `verexp` empty, both vtables 100, audit clean (`notes/ws_vradio.md`) |
| `WS_VMENU` | **closed**, 100.00 / 100.00, 13/13 (all rows raw 100): target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`/Ow` schedules `Init` call setup); `ProcessMessage` matches `WS_VRADIO` declaration layout (`long size[2]; MESSAGE_HEAD msg; char text[0x104];`, `msg = message->head;`, block-local `fontHeight`/`width`), fixing the frame slots and stack displacements; `.text` `0x5552`, `.rdata` `0x931`, `.data` `0xe60` equal ref (`reloc` `0x5fc` against `0x5fe`), `datacmp` 6 variables / 0 issues, `verexp` empty, both vtables 100, Rich `COMPILER-MATCH`, audit clean (`notes/ws_vmenu.md`) |
| `WS_BACKGROUND` | `QuadBand` 0.3238 (schedule only), `QuadInit` 0.3966, `Init` 0.7960, `DrawFrame` 0.8583, `ProcessMessage` 0.9542; CRTs clean |
| `WS_BUTTON` | **closed**, 100.00 / 100.00, 16/16 (14 rows raw exact; `Init` raw 0.9681 / effective 100, `SetText` raw 0.9865 / effective 100): target flag `/Ow`; `Realize` via `(m_10A4 > 3000) ? 10 : 1`; `f4` via `box.top` before `box.bottom` and free `__fastcall SetBox(RECT_F r, WS_BOX * box)` called as `SetBox(box, &faces)` (catalogue symbol `?SetBox@@YIXURECT_F@@PAUWS_BOX@@@Z`), restoring the reference argument-copy schedule; `f5` via assigning the `0x200` hover state through `inside` before `m_108C = inside`; `ProcessMessage` raw 100 via `MESSAGE_HEAD msg` before `cursor` and `char text` last, `break` on the three `SetText` tail cases, and shared `goto done` from `default`/0x38A/0x387 restoring shrink-wrapped `esi`/`edi` saves and the exact jump table; `.text` `0x4b32` equal ref, `datacmp` 3/0, `verexp` empty, both vtables 100, audit clean |
| `WS_VCHECK` | **closed**, 100.00 / 100.00, 13/13 (all rows raw 100): target flag `/Ow`; `long size[2]` declared before `head` at function scope puts the 4-byte temporary slot before the header copy and fixes the frame shift plus both x87 row-height orders; named `dword flag` in `0x38F` matches `edx`/`bl`/`ecx` register roles. `.text` `0x5582` and accepted `.rdata` `0x932` equal the reference, Rich identical (`COMPILER-MATCH`), `datacmp` 0, `verexp` empty, both vtables 100, audit clean (`notes/ws_vcheck.md`) |
| `WS_PROGRESS` | **closed**, 100.00 / 100.00 effective, 16/16 (15 rows raw exact; `Init` raw 0.9888 / effective 100): `ProcessMessage` raw 100 via `break` in all switch arms + single final `return 0` (shrink-wrapped `push esi`/`push edi`), `m_value` read before `strcpy` in case `0x0D` (payload pointer in `esi`), and flag case `0x385` (`sub eax,0x377`); `/Ow` closed `SetText`; `datacmp` 3 variables / 0 issues, `verexp` empty, both vtables 100, `.text` `0x5302` equal, Rich `COMPILER-MATCH`, audit clean (`notes/ws_progress.md`) |
| `MODEL` | **closed**, 100.00 / 100.00, 15/15 (all rows raw 100): target flag `/Ow` and typed `MODEL_MESSAGE_CURSOR` union; `cursor.words += 1` before the `m_pos` reads and `+= 4` after them prevents VC6 from folding the reference's two `add edi` into `add edi,0x14`, and `cursor.words += 2` before the handle check schedules `add edi,8` early; `Init` calls both helpers through `m_158`; `.text` `0x4382`, `.rdata` `0x88e`, `.data` `0xd00`, `.reloc` `0x558` all equal, Rich identical (`COMPILER-MATCH`), audit clean (`notes/model.md`) |
| `Linker` | **closed**, 100.00 / 100.00, 16/16 (15 rows raw exact; `Realize` aligned raw 88.06 / effective 100): target flag `/Ow` aligns the schedule; typed `LINKER_MESSAGE_CURSOR` union restores the `ProcessMessage` payload walk (`*cursor.words++` / `*cursor.floats++`) and makes it raw 100; both `Init` calls through `m_170` remove the extra `mov eax,edi` and make `Init` raw 100. `.text` `0x4472`, `.rdata` `0x88f`, `.data` `0xd00` and `.reloc` `0x558` all equal the reference, Rich identical (`COMPILER-MATCH`), audit clean (`notes/linker.md`) |
| `FIRE` | `f4` 0.8757 (copy direction, device-state interleave), `ProcessMessage` 0.8320 (FPU rotation order, store interleave), `Realize` 0.7803 (temp copy, loop pointer base); everything else exact, 16/16 at 96.80 |
| `WS_HMENU` | 99.63 / 99.63, 15/15: `f4` 0.9444 (argument-copy scheduling tie-break); `ProcessMessage` raw 100 via `break` in all switch arms + single final `return 0` restoring the shrink-wrapped `push esi`/`push edi`; `f5` raw 100 via top-bounded `for (;;)` search; `/Ow` closed `Init` and `Layout`; `.text` `0x5522` equals the reference (`notes/ws_hmenu.md`) |
| `WS_EDITSTRING` | 97.58 / 97.58, 18/18: `Init` 0.9479, `f4` 0.8459, `ProcessMessage` 0.8953, `InsertChar` 0.8750; `/Ow` closed `Layout` (0.8591 -> 100) |
| `MESSAGE_TERMINAL` | 96.33 / 96.33, 20/20: `Init` 0.5308 (RECT-by-value argument build: allocator spills/scratches), `f4` 0.8175 (stack slots of the local arrays), `ProcessMessage` 0.9365 (frame 4 low), `f5` 0.9815 (frame 4 low); everything else exact |
| `PLAYER` | structural, not a compiler residue: 0 module bodies (108 CRT), `reccmp --nolib` 0/0; **closed by decision 10** with the closure reproduced to `.text` `0x40dc` vs `0x40ec` (order/padding) - `notes/player.md` |
| `Fire2` | **closed**, 100.00 / 100.00 effective, 16/16 (15 rows raw exact; `ProcessMessage` raw 0.98684 effective 100): typed `FIRE2_MESSAGE_CURSOR` union reproduces the payload walk (`add eax,0x10`, `add eax,4` between x/y and z); target flag `/Ow` closes the scheduling difference, leaving only `mov ecx,3` placement in the constant-size `memcmp` expansion; `.text` `0x45f2` equal, `.rdata`/`.data` equal, `.reloc` `0x570` against `0x572`, `datacmp` 0, `verexp` empty, three vtables 100, Rich `COMPILER-MATCH` (`notes/fire2.md`) |
| `EXPLOSION` | 92.79 / 92.79, 10/10: `Init` 0.7536, `f4` 0.7750 (improved by `/Ow`; two inlined length helpers reproduce both `fsqrt`, the `t` spill and the pointer anchor are left), `ProcessMessage` 0.7500; `.rdata`/`.data`/`.reloc` equal and `.text` `0x46e2` equal on both sides (`notes/explosion.md`) |
| `Fire_Candle2` | **closed**, 100.00 / 100.00 effective, 18/18 (17 rows raw exact; `ProcessMessage` raw 0.9755 effective 100): `Init` exact via explicit 64-iteration `m_handles[i] = -1` fill loop; `ProcessMessage` uses the typed `FIRE_CANDLE2_MESSAGE_CURSOR` union (`float *`/`dword *`, same idiom as `DAMAGE`/`WSPOPUP`/`drunkard`) for the four-word type-0x0E payload, replacing the rejected raw `dword *` + `bits[]` shortcut; remaining raw diff is scheduler placement only; `.rdata`/`.data`/`.reloc`/`.text` (`0x4712`) equal, `datacmp` 0, `verexp` empty, three vtables 100; indexing member arrays directly made `Realize`/`f4` exact (`notes/fire_candle2.md`) |
| `DIALOG_EDITOR` | **closed**, 100.00 / 100.00 effective, 13/13 (12 rows raw exact; `BuildMenu` raw 0.9802 effective 100): `Init` exact via `/Ow`, parenthesized height formula `((float)m_fontHeight * 2.0f) / size[1]`, and `m_5D4 = -1` before the rect assignments; `ProcessMessage` exact via `if (command == m_hmenu) switch (reserved) { case 1: ... }`; `.text` `0x49a2` against `0x49b6`, `.rdata`/`.data` dead-TU literals remain, `datacmp` 3 variables / 0 issues, `verexp` empty, both vtables 100, `LIB-DIFF`, audit clean (`notes/dialog_editor.md`) |
| `Fakel2` | **closed**, 100.00 / 100.00, 17/17 (all rows raw 100): target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (`/Ob1` keeps the base ctor and five distinct Entity stubs out of line; `/Ob2` inlines/folds them and drops four rows, and `/Oi`/`/Ow` drive the `ProcessMessage` schedule); `strcmp(frame->name, "fkl")` expands to the reference direct 4-byte `repe cmpsb`, the `for` loop with `found` break fixes the loop layout, and `FAKEL2_NODE::m_pos = pos` plus `pos = FAKEL2_VEC3(...)` and `m_34` before `m_30` close the found-block schedule; `.text` `0x4742`, accepted `.rdata` `0x88c`, `.data` `0xd20` equal, `.reloc` `0x564` against `0x568`, `datacmp` 0, `verexp` empty, three vtables 100, Rich `COMPILER-MATCH`, audit clean (`notes/fakel2.md`) |
| `TOOLS_LAUNCHER` | 97.04 / 97.04, 13/13: `BuildMenu` 0.8804 (zero iota registers: the reference spreads the constant over `ecx`/`eax` and copies it into `edi`/`ebp`, ours uses `eax`/`ecx`), `Load` 0.7349 (the dead 16-byte local's two stores stay immediates; volatile is the only way VC6 keeps them); both improved by `/Ow`. Prologues, early exits and tails match; `.text` `0x4772` on both sides, `.rdata` equal, `.data` 0x40 short (two unreferenced literals), Rich identical (`notes/tools_launcher.md`) |
| `SHADER` | **closed**, 100.00 / 100.00, 17/17 (16 rows raw exact; `Init` aligned raw 96.90 / effective 100): `f4` raw 100 via explicit zero initialization keeping `g_face`/`g_gap`/`g_interface`/`g_texture` in `.data` declaration order at reference addresses `0x100077d0`/`0x10007870`/`0x10007878`/`0x1000795c`; `ProcessMessage` raw 100 via typed `SHADER_MESSAGE_CURSOR` payload walk, 0x0D-first `switch`, and target flag `/Ow` (without it 84 instructions with target/flag registers swapped, with it the reference 83-instruction body). `.text` `0x4792`, `.rdata` `0x89f` and `.data` `0xec0` match, `.reloc` `0x5bc` against `0x5c2` (same 593 entries), Rich identical (`COMPILER-MATCH`), audit clean (`notes/shader.md`) |
| `CANCLOUDS` | 95.87 / 95.87, 10/10: `ProcessMessage` 0.8472 (pointer `+0x10` hoist, angle spill slot, callee register choice), `Realize` 0.7393 (callee-saved register roles, spawn pointer bias +0xB8 vs +0xB4, x87 vs integer direction copies, conversion scratch slots, clamp order); `Init`, `f4` and the six base bodies exact; 3 variables `datacmp` 0, two vtables 100, Rich identical; `.text` `0x4862` against `0x4872`, `.data` `0xd20` against `0xd40` (`notes/canclouds.md`) |
| `Fakels_Group` | 97.57 / 97.57, 18/18: `Init` 0.9697 (callee setup / memset lea placement), `ProcessMessage` 0.6624 (stack-slot coloring, payload load order and x87/integer copies), `Realize` 0.9312 (frame increment register, one reload before `cmp`, operand order, store interleave); all three improved by `/Ow`; the other 15 bodies exact; 0 data globals, 3 vtables 100, Rich identical; `.text` `0x4892` against `0x48a2`, `.rdata`/`.data`/`.reloc` equal (`notes/fakels_group.md`) |
| `FIRE1` | 97.25 / 97.25, 17/17: `Init` 0.9853 effective 1.0 (`m_flags` store slot), `f4` 0.9343 (second-triangle constant/call store ordering only), `ProcessMessage` 0.5978 (payload pointer hoist, `pos`/colour stack-slot coloring and node-block scheduling); the other 14 bodies exact; 0 data globals, 3 vtables 100, Rich identical; `.rdata`/`.data` equal, `.text` `0x49a2` against `0x49b2`, `.reloc` `0x588` against `0x58c` (`notes/fire1.md`) |
| `FirePlace2` | 95.03 / 95.03, 18/18: `Init` 0.9861 effective 1.0 (`m_flags` store slot), `f4` 0.7035 (FPU half-radius reuse, x87 operand order and triangle-2 field scheduling), `ProcessMessage` 0.4319 (stack materialization of base-position/colour locals, branch layout, node-block scheduling), `Realize` 0.9706 (one x87 duplicate-vs-push multiplication pair); the other 14 bodies exact; 0 data globals, 3 vtables 100, Rich identical; `.rdata`/`.data`/`.reloc` equal, `.text` `0x49b2` against `0x49e2` (`notes/fireplace2.md`) |
| `sea_sector` | 99.72 / 99.72, 14/14: `Init` 0.9603 (clean statement order: `m_0C = 1` before `v29(data)`, view fields `left,right,mode,top,bottom,scale,handle,flag`; raised 0.9484 -> 0.9603; residual is zero-register materialisation and a 14-instruction store/load scheduling window around the pre-view local), `~SEA_SECTOR` 0.9818 effective 100 (vptr store slot), `ProcessMessage` 0.9969 effective 100 (`m_9C` store slot); 12 bodies exact; 0 data globals, 2 vtables 100, audit clean; `.text` `0x6702` against `0x67dc`, `.data` `0x2220` against `0x2378` (dead month/date literals + pooled copies), `LIB-DIFF` (dead TU CRT closure) (`notes/sea_sector.md`) |
| `Blood` | 97.11 / 97.11, 19/19 (inventory 18: IDA merged `CreateEntity` and `??0BLOOD`): `/Ow` closes `~BLOOD` 0.3188 -> 100 and `ProcessMessage` 0.9667 -> 100; `Spawn` 0.8810 (argument-push/zero-store scheduling and 4-byte local permutation; matrix terms and operand order exact), `BLOOD_ITEM::Spawn` 0.7385 (local stack slot order + two commuted products), `BLOOD_ITEM::Update` 0.8308 (0x0C vs 0x08 frame / x87 spill schedule); 16 bodies + 3 vtables exact; 1 global `s_texture`, 2 TUs, audit clean; `.text` `0x4df0` against `0x4e1c`, `.data` `0xd58` against `0xd38`, `.rdata`/`.reloc` equal, `LIB-DIFF` (one MASM object) (`notes/blood.md`) |
| `SPYGLASS` | **closed**, 100.00 / 100.00, 18/18 (all rows raw 100): target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` avoid `/O2`'s `/Gf` string pooling while keeping four `"f"` literals/branches separate and enabling `/Ow` scheduling; `Init` exact (235/235 via reference `view`/zoom-limit assignment order: `m_max`/`m_zoom`/`m_min` after `view.mode`, rect fields before `view.handle`/`scale`/`flag5C`/`flag`, fixing `edi`/`ebx` roles and store order), `f4` exact (123/123 via `/Ow` alias-allowing load/vtable scheduling across the `m_0C` store/clear), `BuildOcean` exact (74/74 via direct `m_ocean[i][j].field` indexing instead of a local `face` pointer, restoring the reference store schedule), `f5` and `~SPYGLASS` raw 100; 0 globals, 2 TUs, Rich `COMPILER-MATCH`, audit clean (`gap-unexplained` 1, 0 non-padding); `.text`/`.rdata`/`.data` equal (`0x4a92`/`0x8e1`/`0xd40`) with `.data` blocks in reference order and bytes, `.reloc` `0x580` against `0x584`; folded Entity stub link order permuted (`notes/spyglass.md`) |
| `exp_piece` | 96.86 / 96.86, 15/15: `Init` 0.9579 (field stores vs aggregate-init scheduling, vtable-load order), `ProcessMessage` 0.9621 (head-copy/branch layout and node store order; all trig/rand/event calls match), `Realize` 0.6083 (inline `EXP_VEC` struct/operator form, 337 instructions vs 337; frame `0x7c` vs `0x6c` from three temp vectors vs two + `out[4..5]` reuse and a separate factor slot, plus x87 operand/compare scheduling tie-breaks); 12 bodies + 3 vtables exact, 0 data globals, 2 TUs, Rich `COMPILER-MATCH`, audit clean (`gap-unexplained` 0, 0 strong); `.data` equal, `.rdata` equal size but constant order/duplicate differs, `.text` `0x4b92` against `0x4b82`, `.reloc` `0x5bc` against `0x5c0`, folded Entity stub link order permuted (`notes/exp_piece.md`) |
| `sky` | 94.43 / 94.43, 11/11 (5 aligned): `SKY::SKY` 0.9167 raw / 100 effective (grouping the light vector into `SKY_VEC3 m_light` reproduced the 0x0C frame, `lea +0xC0`, registers and 33/36 slots; 3-store scheduling residue), `f4` 0.7774 (frame `0xE0` matching reference; only a permutation of the five middle slots and x87 scheduling remain; all 30 calls incl. 4 `__CIpow`, 16 `__ftol`, 3 `_rand` and both `v10` draws match; inlining the shade expression raised 40.00 -> 52.57, REA verification restored the missing P3 colour write -> 55.08, moving the ring setup under `cols > 0` plus view-copy order raised it to 76.54, and making the loop accumulator `total` volatile raised it to 77.74), `Realize` 0.7805 (fild/fmul scheduling and stack-store order), `ProcessMessage` 0.8298 (byte-extraction scheduling and final C8 multiply; `/Ow` raised 68.45 -> 80.65, volatile C8 pairing raised 80.65 -> 82.98); other 7 bodies + both vtables exact, 0 data globals, one TU, Rich `COMPILER-MATCH`, audit clean in module range (`gap-unexplained` 1 CRT padding, 0 strong); `.rdata`/`.data` sizes equal, `.text` `0x6b62` against `0x6b72`, `.reloc` `0x72c` against `0x72a` (`notes/sky.md`) |
| `FOUNTAIN` | 95.98 / 95.98, 23/23: `Setup` 0.6197 (register-role swap: this in `esi` vs `ebx`, colour pointer in `ebx` vs `esi`; exact instruction sequence, frame, offsets and constants; `FOUNTAIN_VEC3 *` alias prevents scale/255 fusion, local white aggregate reproduces else stack temp), `FOUNTAIN_MESH::FOUNTAIN_MESH` 0.6646 (same loops, values, anchors `0x134`/`0x3a0`/`0x20` and 8-byte frame; register-role permutation `this`/zero/0.005, header store tail order and fan-loop counter), `Render` 0.9624 (only first-loop colour-store and second-loop pointer-increment/store scheduling; all calls/offsets identical), `ProcessMessage` 0.8276 (reference materialises payload pointer `mov ecx,eax; add eax,0x10`, ours uses base displacements `[eax+0x10]`/`[eax+0x14]`; same fields/calls); other 19 bodies + both vtables exact, 3 globals (`g_tex1`, `g_tex2`, `g_mesh`) datacmp 0, 3 TUs, Rich `COMPILER-MATCH`, audit clean in module range (`gap-unexplained` 1 padding, 0 strong); `.text` `0x5132` against `0x5142`, `.rdata` `0x8ce`/`.data` `0x1778` equal sizes (pointer relocs differ), `.reloc` `0x60c` against `0x612`; target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/fountain.md`) |
| `l_flare` | 95.91 / 95.91, 17/17: `f4` 0.6129 (reconstructed vector-operator source shape: inline `LFLARE_VEC3` operators, `m_sun`/`m_center` vectors, `m_sunOffset.z=-m_screenCenter.z`, record `size`-field pointer loop; still frame `0x90` vs `0x8C`, 390 vs 403 non-NOP, 93 mov/53 fld/30 fstp vs 99/57/34, `fsubr` 2 vs 5, halfW/halfH divide scheduling and stack-slot layout; same 14 calls, 44 fmul, 10 faddp, 3 fcos/3 fsin/fsqrt/4 fild/2 fchs/2 fsubp), `DrawQuad` 0.6923 (same 32-byte faces, clip formulas and two `v12` triangles, 193 vs 185 instructions; frame `0x14C` vs `0xEC`, four clip divisions as `fdivp` vs `fdivr`+`fxch`); other 15 bodies + 3 vtables exact, `g_records` datacmp 0, 2 TUs, Rich `COMPILER-MATCH`, audit clean (`gap-unexplained` 0, 0 strong); `.text` `0x4c72` against `0x4cb2`, `.rdata` `0x8e0`/`.data` `0xf00` equal sizes, `.reloc` `0x586` against `0x58a`; target flag `/Ow` (`notes/l_flare.md`) |
| `WS_SLIDER` | 99.22 / 99.22, 19/19: `Draw` 0.9664 (bar-bottom FPU spill point only), `Realize` 0.8857 (preamble reorder restores `x=edx`/`zone=edi`/`pos=eax` roles; remaining `offset=ecx` vs reference `ebx` + `ecx` copy and delta-reload branch are a register-coloring fixed point); `/Ow` closed `Init`, `SetText`, `ProcessMessage`; `.text` `0x5712`, `.rdata` `0x992`, `.data` `0xe60` equal, `.reloc` `0x5fe` vs `0x604`, Rich `COMPILER-MATCH`, audit clean (`notes/ws_slider.md`) |
| `WS_SPIN` | **closed**, 100.00 / 100.00, 13/13 (all rows raw exact): typed `WS_SPIN_MESSAGE_CURSOR` union, `break`-shared `0x0D`/`0x38D` notification tail, and `0x38B` length/condition ordering make `ProcessMessage` raw 100; target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` disable `/O2` `/Gf` string pooling and restore the reference literal layout at `0x10007030..0x100070ac`; `.text` `0x49a2` against `0x4992`, `.rdata` `0x8a0` against `0x950`, `.data` `0xd80` against `0xec0`, `.reloc` `0x57e` against `0x5fa`, Rich `COUNT-DIFF` (module objects match; 6 fewer CRT C objects, missing math-error table), audit clean (`notes/ws_spin.md`) |
| `Fish` | 97.16 / 97.16, 26/26: `FISH_UNIT::Update` 0.9681 effective 100, `MakeMatrix` 0.7075 (trig spill stack-slot permutation), `CreateEntity` 0.6136 (null-check/register-role layout: `ecx` vs early `esi`, `ebx` zero-register), `FISH_GROUP::Update` 0.9412 (fx/fz/rand temp slot permutation, `m_04` store slot, child normalisation operand order); 22 bodies + 4 vtables exact, `__pRawDllMain` datacmp 0, 3 TUs, Rich `COMPILER-MATCH`, audit clean (`gap-unexplained` 2 CRT padding, 0 strong); `.text` 0x4db2 against 0x4da2, `.rdata`/`.data`/`.reloc` sizes equal, target flag `/Ow` (`notes/fish.md`) |
| `Tornado` | **closed**, 100.00 / 100.00 effective, 27/27 (`26` rows raw exact; `TORNADO::Init` raw 0.9817 effective 100; `TORNADO_SMOKE::TORNADO_SMOKE` exact via clean `for (int j = 0; j < 16; j++, k++)` / `row + j` source; `TORNADO_SMOKE::Update` exact via flat `m_vertices[k]` index and local radius); `datacmp` 2 variables / 0 issues; `.data` `0x1080`, `.text` `0x7002` and `.reloc` `0x7fc` equal, `.rdata` `0xa7d` against `0xa8d`; flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy` (`notes/tornado.md`) |
| `DemoLogic` | 97.09 / 97.09, 20/20: `Init` 0.8283 (service store/camera-call/view-store scheduling and zero-register role), `Load` 0.7900 (all 58 calls/statements/formats present; local slot coloring/register roles and branch layout, frame aligned 0x1DC), `Realize` 0.9868 (`m_268` store slot and swapped comparison operands), `DEMOLOGIC_INNER::DEMOLOGIC_INNER` 0.8000 (memset-constant register reuse/store order); 16 bodies + all 4 vtables exact; `datacmp` 2 variables / 0 issues (`filebuf::openprot`, `__pRawDllMain` MATCH), `verexp` empty, Rich `LIB-DIFF` (3 module objects `0x0b/8447` match, missing CRT/MASM closure), target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy`; `.text` `0x7bd6` against `0x7bf6`, `.rdata` analysis `0xd32`/accepted `0xd12` against `0xd32`, `.data` `0x2340` against `0x23f8`, no `.rsrc`; custom module `_DllMain@12` returning TRUE, 3 TUs (`notes/demologic.md`) |
| `Lightning` | 93.21 / 93.21, 20/20: `f4` 0.9172 (progress/life branch and quad scale/position store schedule), `GenerateStrike` 0.4332 (compiler CSE of `half - neg`, 0x34 vs 0x38 frame, operand order), `AddSegment` 0.4448 (reference 0x14 spill frame vs direct stores, x87 scheduling), `DrawThunder` 0.8475 (colour-store/push instruction order only); 16 bodies + 3 vtables exact, `datacmp` 0 variables / 0 issues, `verexp` empty, Rich `COMPILER-MATCH` (2 TUs), audit clean in module range (`gap-unexplained` 1 with 0 non-padding bytes, 0 strong); `.text` 0x5272 against 0x52e2, `.rdata` accepted 0x8df equal, `.data` 0xd20 equal, `.reloc` 0x5c2 against 0x5c0; target flag `/Ow` (`notes/Lightning.md`) |
| `EXPLOSION_X` | 99.68 / 99.68, 46/46: `ProcessMessage` 0.8537 (clean `for (;;)` group search with local `groups`/`size`; residual is VC6 register/schedule: hoisted `groups` load, `shl`/`push edx` grow instead of `lea edx` + field reload, and `m_api`/`m_groups`/origin register order in shared `Activate` tail; old extra `cmp` guard gone, 82 instructions); `EnsureTextures` 100 (57/57 via count loop `while (count < 5)` + `s_particle_names[count]`, emitting reference signed `jl` instead of pointer `jb`), `ITEM::Realize` 100 (192/192 via unified `slot < 64` loop with `if (ratio >= 1.0f) { ...; break; }`, removing the extra `cmp ebx,0x40; jge` guard), `SPARK::Init` 100 (134/134 via `m_api->v59(m_api->v50(2))` restoring `api`/vtable/zero `ecx`/`edi`/`ebx` roles and `(-sa) * radius` emitting `fchs` before `fmul`), `MANAGER::Add` 100 (54/54 via field-bound `index < m_count`, `if (index >= m_count)`, and `memset(&m_slots[index], 0, 0x10 * sizeof(EXPLOSION_X_ITEM *))` restoring `jl`, `ebx`/`esi` this/index roles, `mov edx,eax` temp and `rep stosd`); 45 rows effective 100 (including raw-effective `Activate` 0.9730 and `Remove` 0.9545) + 7 vtables exact; `datacmp` 9 variables / 0 issues (`g_texture`, `s_particle_names`, `g_particle0..4`, `g_manager`, `g_registry` MATCH), `verexp` empty, Rich `COMPILER-MATCH` (7 TUs); `.text` 0x5682 equal, `.rdata` accepted 0x904 equal (analysis 0x924), `.data` 0xe18 and module block byte-identical to ref (table 0x10008048, forward strings 0x1000805c..), `.reloc` 0x644 against 0x650; audit clean in module range (`gap-unexplained` 0, 0 strong); target flag `/Ob2` (`notes/EXPLOSION_X.md`) |
| `shelf` | 92.56 / 92.56, 13/13: `SHELF::SHELF` now exact; `SHELF` scalar deleting destructor 0.9130 (`g_height` load vs vptr store order), `SHELF::f4` 0.4172 (global register/stack-slot coloring and scheduling in the terrain/billboard draw; frame 0x104 vs 0x108), `GenerateHeights` 0.7031 (same 7 calls / frame 0x40 / 256 instructions; midpoint register and schedule tie-break, `v` in eax vs ecx); 10 rows exact, `datacmp` 2 variables / 0 issues (`g_zero`, `g_height` MATCH), `verexp` empty, both vtables 100, Rich `COMPILER-MATCH` (1 TU), audit clean in module range (`gap-unexplained` 1 with 0 non-padding bytes, 0 strong); `.text` 0x53a2 against 0x53b2, `.rdata` accepted 0x88b equal, `.data` 0xd40 equal, `.reloc` 0x5a4 against 0x5a8; target flag `/Ob2` (`notes/shelf.md`) |
| `FORT` | 95.41 / 95.41, 21/21: `ProcessMessage` 0.6215 (typed message structs vs reference byte-pointer cursor walk and payload/header temporaries; all branches/events/handlers present), `FindTarget` 0.5996 (matrix/point transform deferred in x87 and register/argument-slot roles differ; all scans/events/key steps present), `ReleaseTargets` 0.8160 (`this`/record `ebx`/`ebp` role swap plus count/spill order), `UpdateTarget` 0.9928 (one `movsx`/`movsx` order pair; console rounds to 100.00%*); 17 rows exact, 3 vtables 100, `datacmp` 17 variables / 0 issues (all module strings/globals plus `_TI2PAD` MATCH), `verexp` empty, Rich `LIB-DIFF` (3 module TUs `0x0b/8447` match), audit clean in module range (`gap-unexplained` 2 with 0 non-padding bytes, 0 strong); `.text` `0x5f7a` against `0x60ba`, `.rdata` accepted `0xc2d`/analysis `0xc5d` against `0xc3d`, `.data` `0xe40` against `0xef8`, `.reloc` `0x726` against `0x794`; target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/FORT.md`) |
| `Marker` | **closed**, 100.00 / 100.00, 21/21 (all rows raw 100): `ProcessMessage` matches the payload-pointer view (`message = (MESSAGE *)&message->reserved`, `MESSAGE_PAYLOAD_WORD` reads, `id == m_entries[i].m_target` comparand order; restores `edi`/`ebx` roles and `add eax,0x10`); `MARKER_ELEMENT::Realize` exact via function-local `#pragma optimize("w", on)`; `datacmp` 1 variable / 0 issues, `verexp` empty, three vtables 100, all four section sizes equal ref, Rich `COMPILER-MATCH`, audit clean (`notes/marker.md`) |

## Appendix: metric definitions

- `Accuracy` — mean effective accuracy of matched functions.
- `Progress` — effective sum / `function_count`.
- `Implemented` — matched non-`STUB` functions / `function_count`.
- `LIBRARY` — third-party (CRT) entity, excluded by `--nolib`.
- `STUB` — unnameable compiler output; not compared but counted.
- `deficit` — `rows - effective sum`.
