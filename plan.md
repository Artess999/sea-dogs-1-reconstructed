# Sea Dogs 1 reconstruction plan

> **Status: ACTIVE (2026-12-21).** Goal of record. It never overrides the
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
`0 / 0`. It is closed by decision 11 instead, on structural evidence.

Byte identity, function order and `.rdata` layout are not goals. They remain
diagnostics (`binequiv`, `order`).

## Where things live

| Question | Document |
|---|---|
| Which document is authoritative? | `docs/INDEX.md` |
| What are the numbers now? | `reports/reccmp/*.json`; `python tools/recon/project_totals.py` |
| What does a tool decide? | `docs/TOOLS.md` |
| What is still unmatched? | `docs/unmarked-debt.md` |
| Why was a form chosen? | the commit; round logs live in git history |
| Design and plan | `plan.md`, `AGENTS.md`, `docs/INDEX.md` |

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

**Initial coverage complete (2026-12-19).** All 105 targets have had their first
pass, so there is no open queue row. Work now proceeds on the module the user
names (rule 1); closure and open residues live in `reports/reccmp/index.html`
and `notes/<target>.md`.

`python tools\recon\ref_weight.py` remains a diagnostic for reference weight
(module own code, `.text`/`.data` bytes, Rich-header unit count); its `--open`
queue is empty.

## Rules

1. **The user names the module.** No fixed roles, no orchestrator/executor
   split; one writer per module. Initial coverage is complete (see "Work
   queue"), so the user picks the next module and the priority order inside it
   applies: the largest effective deficits first, then markers and data needed
   by the diff, then everything else. An unmatched marker is debt.
2. **`ref/` is the only oracle.** The only permitted sibling hint tree is
   PotC 1.03 at `D:\sea-dogs-sources\potc_103_reconstruction`. Searching any
   other engine version (K3, CoAS, later PotC or other builds) is **forbidden**:
   they are much later and contain no answer. A form from PotC 1.03 is
   accepted only when `ref` reproduces it.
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
9. **Every real reference function is marked.** IDA may miss functions; the PE
   structural witness (`blindspots.py`, `structure_audit.py`) is the guard.
   This includes the CRT/DLL entry body at the reference `DllEntryPoint`: mark
   it `// LIBRARY: <Target> 0x<address> SYMBOL` followed by
   `// __DllMainCRTStartup@12` (the analysis-PDB symbol), alongside
   `__CRT_INIT@12` and `_DllMain@12`. Do not rely on reccmp's automatic
   entry-point pairing: an unmarked entry body is counted as a function row in
   `--nolib`, so `function_count` must equal the number of `FUNCTION` markers
   and every CRT startup row is `LIBRARY` and excluded by `--nolib`.
10. **Reports are generated, never hand-edited.** The pre-commit hook
    regenerates the JSON+HTML for touched targets and refreshes `index.html`.
11. **Commit conventions:** Angular commit types and scopes from `AGENTS.md`
    (`feat(<T>)`, `fix(<T>)`, `refactor`, `docs`, `build`, ...), with the
    measured Accuracy/Progress numbers in the summary or body. Commit only on an
    explicit user command; push only on a separate explicit command.
12. **Checkpoint at a finished module.** Report the measured numbers and the
    open rows, then ask the user how to continue. A target is closed only at
    reccmp closure (acceptance); until then it stays IN PROGRESS, and its
    residue evidence lives in `notes/<target>.md` while
    `reports/reccmp/index.html` tracks the live status.

## Decisions

1. **Reccmp closure, not byte identity** (2026-12-12, user directive).
2. **Approach A — fresh SD1 tree; PotC is a hint library** (2026-12-12). The
   v1 module frame (`CreateEntity` + `Init(api)`) differs from PotC's VMA
   registry, so PotC modules are not a base.
3. **`ENGINE.exe` is a target** in the same target set (2026-12-12).
4. **cp1251 is dropped** after checking the binaries for Cyrillic
   (2026-12-12).
5. **Offline IDA/Ghidra base is the default; REA only on demand**
   (2026-12-12).
6. **The DMC pre-commit report hook is ported**, including `index.html`
   (2026-12-12).
7. **Pilot is `TOUCH.dll`** (2026-12-12).
8. **`/GX` is target-specific** (2026-12-13): the default is `/GX-`, because the
   reference modules carry no C++ exception runtime and `/GX` links
   `?terminate`/`?_CallSETranslator`/`?__CxxUnhandledExceptionFilter` that
   those references do not have. Changing compiler flags reshuffles the ICF
   survivors on the folded `ret 4`/`ret 8` stubs, so catalogues have to be
   re-pointed after any such change. `targets.json` passes `/GX` for `ENGINE`,
   `STATUS`, and `MESSAGE_TERMINAL` (the last also overrides `/ML` with `/MT`);
   the other 102 targets keep `/GX-`. Details in `notes/engine.md`,
   `notes/status.md`, and `notes/message_terminal.md`.
9. **Slot 0 of the v1 frame is a virtual destructor** (2026-12-13): `entity.h`
   declares `virtual ~Entity()`, so VC6 puts the scalar deleting destructor in
   slot 0 (one entry, `??_E` folds).
10. **SD1 uses VS6 SP3 (back end 12.00.8447) + RTM `VC98\LIB` + `/ML`**
   (2026-12-13). Build 8168 in the Rich table is the **CRT**; the **module
   objects** carry `0x0b/8447`, one per translation unit. `ENGINE`, `NAVIGATOR`
   and `RANSACK` are the RTM-back-end exceptions. SP5/PP is not an SD1
   baseline.
11. **An empty target is closed structurally** (2026-12-13, user directive).
    `PLAYER.dll` ships with no export directory and no module body: its own
    objects were COMDATs that the original `/OPT:REF` link dropped, so the whole
    reference `.text` is static CRT and `reccmp --nolib` has nothing to compare
    (`0 / 0`). Such a target is closed when `ref_inventory` reports **0 module, 0
    unknown** bodies, `datacmp` is 0, `verexp` is empty, `vtable` is 100%, and
    `blindspots`/`structure_audit` show no missed module body; its canonical
    report is recorded as `0 / 0`, not as an unfinished row. `PLAYER` is closed
    this way. Evidence and the byte-identity negative result: `notes/player.md`.
12. **Reference names and signatures** (2026-12-21). Reference DLL signature
    strings are authoritative for function, method and parameter names; string
    literal bytes are never changed. `Entity` slot 4 is
    `long Realize(dword, long)`. `VAPI::SetWatcherLimit` is `void`, while the
    module-side `VAPI::Send_Command` keeps `dword` per reference call sites
    (`ENGINE` base stubs stay `void`). `Entity::f2`, `SEA::f9`,
    `EXCLUSIVE_ENTITY::v01`/`v02` and the `MAP`/`STATUS` `UI_PANEL::v8`/`v9`
    remain documented placeholders. Synthetic cast-view classes are replaced
    by shared `COMMON_H` interfaces. Contested player fields are renamed from
    reference assembly evidence: `m_reputation`, `m_freeSkillPoints`,
    `m_pWorldTable` with the `g_worldTable` world table, and
    `UpdateExperience` for the XP/rank update.
13. **Sentinel literals use `-1`** (2026-12-28, user directive). All 32-bit
    sentinel values (`int`/`long`/`dword`/`DWORD`) use `-1`; do not spell
    sentinels as `0xFFFFFFFF` or `0xFFFFFFFFu`. WinAPI `HANDLE` uses
    `INVALID_HANDLE_VALUE`, `GetFileSize` on DWORD uses `INVALID_FILE_SIZE`,
    and float/double use `-1.0f`/`-1.0`.
14. **CRT startup is an explicit `LIBRARY` marker** (2027-01-01). A target's
    reference `DllEntryPoint` body (`__DllMainCRTStartup@12`) carries
    `// LIBRARY: <Target> 0x<address> SYMBOL` / `// __DllMainCRTStartup@12`
    with the analysis-PDB symbol, together with `__CRT_INIT@12` and
    `_DllMain@12`; automatic entry-point pairing is not used. The startup row
    is therefore excluded by `--nolib` and `function_count` equals the number
    of `FUNCTION` markers. Any target that still auto-pairs its entry body is
    marker debt under rule 9.

## Residues

Per-target residue evidence (open rows, scores, compiler tie-break explanations)
lives in `notes/<target>.md`; the live numbers and row statuses come from
`reports/reccmp/<T>.json`, `reports/reccmp/index.html` and
`python tools\recon\project_totals.py`. This file keeps no residue snapshot and
no pass history. Compiler tie-break rows may be investigated against the external
references in `D:\msvc6-research\` (see "Compiler research references"); any
resulting form change is still measured with `build.ps1` + reccmp, never assumed
from the decompilation.

## Appendix: metric definitions

- `Accuracy` — mean effective accuracy of matched functions.
- `Progress` — effective sum / `function_count`.
- `Implemented` — matched non-`STUB` functions / `function_count`.
- `LIBRARY` — third-party (CRT) entity, excluded by `--nolib`.
- `STUB` — unnameable compiler output; not compared but counted.
- `deficit` — `rows - effective sum`.
