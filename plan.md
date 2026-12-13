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

## Work queue

The user names the module; the queue is the list of open targets in
`reports/reccmp/`. Priority inside a module: the largest effective deficits
first, then markers and data needed by the diff, then everything else. An
unmatched marker is debt.

## Rules

1. **The user names the module.** No fixed roles, no orchestrator/executor
   split; one writer per module.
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
9. **Slot 0 of the v1 frame is a virtual destructor** (2026-12-13): `entity.h` declares `virtual ~Entity()`, so VC6 puts the scalar deleting destructor in slot 0 (one entry, `??_E` folds). Five modules unchanged, `WS_BUTTON` +1.56.
9. **SD1 uses VS6 SP3 (back end 12.00.8447) + RTM `VC98\LIB` + `/ML`**
   (2026-12-13). Build 8168 in the Rich table is the **CRT**; the **module
   objects** carry `0x0b/8447`, one per translation unit (`TOUCH` 1,
   `ITEM`/`MODEL` 2, `MENU` 23). `ENGINE`, `NAVIGATOR` and `RANSACK` are the
   RTM-back-end exceptions. SP5/PP is not an SD1 baseline.

## Residues

Per-row evidence lives in `notes/<target>.md`; the live numbers come from
`reports/reccmp/`.

| target | open rows |
|---|---|
| `TOUCH` | `ProcessMessage` 0.9343 |
| `WS_VRADIO` | `ProcessMessage` 0.8501, `Init` 0.9527 |
| `WS_VMENU` | `ProcessMessage` 0.8555 (frame 4 low), `Init` 0.9350 |
| `WS_BACKGROUND` | `QuadBand` 0.3238 (schedule only), `QuadInit` 0.3966, `Init` 0.7960, `DrawFrame` 0.8583, `ProcessMessage` 0.9542; CRTs clean |
| `WS_BUTTON` | 96.66 / 90.61: `SetText` 0.8456, `ProcessMessage` 0.8571, `f5` 0.8929, `f4` 0.9252, `Realize` 0.9839; derived table one slot |
| `WS_VCHECK` | `Init` 0.9539, `ProcessMessage` 0.8834 |
| `WS_PROGRESS` | `ProcessMessage` 0.7447, `Init` 0.8652, `SetText` 0.9773; CRTs, data and vtables clean |

## Appendix: metric definitions

- `Accuracy` — mean effective accuracy of matched functions.
- `Progress` — effective sum / `function_count`.
- `Implemented` — matched non-`STUB` functions / `function_count`.
- `LIBRARY` — third-party (CRT) entity, excluded by `--nolib`.
- `STUB` — unnameable compiler output; not compared but counted.
- `deficit` — `rows - effective sum`.
