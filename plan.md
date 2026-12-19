# Sea Dogs 1 reconstruction plan

> **Status: ACTIVE (2026-12-19).** Goal of record. It never overrides the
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
them, so its own code is the prefix of `.text` up to the first CRT body. At
roughly 150-250 bytes per module function the order is also the order of
function count. `units` is the module object count from the Rich header (`*` =
the RTM back end, `0x0b/8168` minus three C++ CRT objects). `.data` is listed
because a few modules carry large static tables or embedded assets (`MAP`
375 KB, `WaterTrail` 309 KB, `TOOLS_SHIPEDITOR` 229 KB, `TARGET` 218 KB): that
is `datacmp`/`GLOBAL` work without code.

`state` is `open` before the first pass and `partial` while one is under way
(a report exists and `Implemented < function_count`). A module that has had its
first pass is not in this table: its residue and closure live in
`reports/reccmp/index.html` and `notes/<target>.md`.

Priority inside a module: the largest effective deficits first, then markers and
data needed by the diff, then everything else. An unmatched marker is debt.

Generated 2026-12-19 by `python tools\recon\ref_weight.py --md --open`. The
generator is the order, not a stored copy of it.

| # | target | own code B | .text B | .data B | units | state |
|---:|---|---:|---:|---:|---:|---|
| 1 | `RANSACK` | 57804 | 90112 | 163288 | 18* | open |
| 2 | `SHIP` | 62463 | 106496 | 12152 | 9 | open |
| 3 | `MAP` | 68332 | 106496 | 374664 | 17 | open |
| 4 | `TOWN` | 70124 | 102400 | 164536 | 19 | open |
| 5 | `MENU` | 72324 | 102400 | 165144 | 23 | open |
| 6 | `STATUS` | 76604 | 114688 | 167096 | 20 | open |
| 7 | `ENGINE` | 153726 | 196608 | 5711956 | 41* | open |

## Rules

1. **The user names the module - after initial coverage.** No fixed roles, no
   orchestrator/executor split; one writer per module. While the work-queue
   table above is not empty, the order is fixed: it is worked top-down, and the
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
   so `build.ps1` compiles with `/GX-`; `/GX` links `?terminate`/
   `?_CallSETranslator`/`?__CxxUnhandledExceptionFilter` that the reference does
   not have. Changing the compiler flags reshuffles the ICF survivors on the
   folded `ret 4`/`ret 8` stubs, so catalogues have to be re-pointed after any
   such change. **Exception: `MESSAGE_TERMINAL`** links the C++ EH/RTTI runtime
   (`___CxxFrameHandler`, `?__CxxThrowException@8`, `?_CallSETranslator`,
   type_info, SEH prologues on every handler), so its row in `targets.json`
   passes `/GX` and the other 104 keep `/GX-` (details in
   `notes/message_terminal.md`).
9. **Slot 0 of the v1 frame is a virtual destructor** (2026-12-13): `entity.h`
   declares `virtual ~Entity()`, so VC6 puts the scalar deleting destructor in
   slot 0 (one entry, `??_E` folds).
9. **SD1 uses VS6 SP3 (back end 12.00.8447) + RTM `VC98\LIB` + `/ML`**
   (2026-12-13). Build 8168 in the Rich table is the **CRT**; the **module
   objects** carry `0x0b/8447`, one per translation unit. `ENGINE`, `NAVIGATOR`
   and `RANSACK` are the RTM-back-end exceptions. SP5/PP is not an SD1
   baseline.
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
