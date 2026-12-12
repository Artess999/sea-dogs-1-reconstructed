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

## Current state (2026-12-12)

`TOUCH` is the pilot: catalogued, builds, **9/9 module functions implemented**,
`reccmp --nolib` Accuracy/Progress **96.83%**, `datacmp` 0 issues. The two
residues are `TOUCH::ProcessMessage` (0.7143) and `TOUCH::vftable` (0.8889);
see `notes/touch.md`. The other 103 DLLs and `ENGINE.exe` have no sources yet.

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
   start of every module; install the matching VC6 build from archive.org if
   the local one differs.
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

## Residues

**TOUCH** (pilot; 9/9 implemented, 96.83):

| row | score | residue |
|---|---:|---|
| `TOUCH::ProcessMessage` | 0.7143 | reference spills message `id`/`source` to two dead stack dwords and loads `id`, `type`, `source`, `command` eagerly; our form keeps only type/command. `volatile` gives the stores but not the frame/order. |
| `TOUCH::vftable` | 0.8889 | slot 0 points at the base `Entity` scalar deleting dtor in the reference; our derived `??_GTOUCH` calls `??1TOUCH`. `/Ob2` does not inline it. |

## Appendix: metric definitions

- `Accuracy` — mean effective accuracy of matched functions.
- `Progress` — effective sum / `function_count`.
- `Implemented` — matched non-`STUB` functions / `function_count`.
- `LIBRARY` — third-party (CRT) entity, excluded by `--nolib`.
- `STUB` — unnameable compiler output; not compared but counted.
- `deficit` — `rows - effective sum`.
