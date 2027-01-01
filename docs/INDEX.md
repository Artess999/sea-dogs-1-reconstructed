# Documentation index - the single map

> **Status: ACTIVE MAP (2027-01-01).** This page is the only map of the
> documentation. It never overrides `AGENTS.md`. **Goal of record:** develop,
> improve and fix the reconstructed Sea Dogs 1 engine (`sd1_source`, 104 DLL
> modules plus `ENGINE.exe`, VC6 C++).

## Current state

The project is in the **develop** phase: reconstruction is complete and the
source builds with the VC6 toolchain. Build commands and setup live in
`README.md`; the goal, rules, decisions and style guide live in `AGENTS.md`.

```powershell
.\tools\recon\build.ps1 -Target TOUCH
.\tools\recon\build_all.ps1
```

Reconstruction annotations, reccmp reports and reference-extraction tooling
have been removed. Historical reconstruction evidence is kept in `notes/`,
`reviews/` and the reference/audit documents listed below.

Native tests: `pwsh test/unit/run_tests.ps1`, `pwsh test/integration/run_tests.ps1`
and `pwsh test/behavior/run_tests.ps1` (see `docs/TOOLS.md`).

## Documents

| Document | Role |
|---|---|
| [`AGENTS.md`](../AGENTS.md) | goal, acceptance, rules, decisions, style guide, build |
| [`INDEX.md`](INDEX.md) | this map |
| [`TOOLS.md`](TOOLS.md) | what each active tool does |
| [`approved-exceptions.md`](approved-exceptions.md) | user-approved exceptions and retained source shapes that must not be re-fixed |
| [`original-engine-bugs.md`](original-engine-bugs.md) | defects found in the original shipped engine code (not reconstruction errors) |
| [`value-conventions.md`](value-conventions.md) | sentinel and all-ones value conventions |
| [`gog-binary-patches.md`](gog-binary-patches.md) | known binary patches in the original PEs and how the source handles them (historical reference) |
| [`fountain-alpha-state-bug.md`](fountain-alpha-state-bug.md) | transparency state-leak bug in the original `FOUNTAIN`/`NAVIGATOR` render path (historical reference) |
| [`weather-test-experiments.md`](weather-test-experiments.md) | temporary local weather test key/overlay experiment (historical reference) |
| [`style-rules-audit.md`](style-rules-audit.md) | historical style-rules audit checklist and per-module reports |
| [`parser-boundary-audit-2026-12-26.md`](parser-boundary-audit-2026-12-26.md) | historical parser boundary audit |
| [`decompilation-review.md`](decompilation-review.md) | historical decompilation review |
| [`function-diff-audit/`](function-diff-audit/) | historical per-function diff audit |
| [`blind-spots.md`](blind-spots.md), [`blind-spots.csv`](blind-spots.csv) | historical missed-function audit |
| [`structure-spans.csv`](structure-spans.csv) | historical structure audit spans |
| [`unmarked-debt.md`](unmarked-debt.md) | historical unmatched-marker ledger |
| [`ref-strings.md`](ref-strings.md), [`ref-strings-game.md`](ref-strings-game.md), [`ref-strings-functions.md`](ref-strings-functions.md) | reference string dumps from the original PEs (historical) |
| [`../notes/`](../notes/) | historical per-target reconstruction evidence (`notes/<target>.md`) |
| [`../reviews/`](../reviews/) | historical reconstruction review reports |

## Rules for documents

1. **Current only.** Round logs and superseded plans live in git history.
2. **One status banner** per document: ACTIVE, DIAGNOSTIC or REFERENCE, with a
   date.
3. **Every number names its source** (build log, report, source tree).
   Otherwise it is an estimate.
4. **The source and build output win** over prose, then `AGENTS.md`, then this
   page.
5. Historical documents listed above are reference records of the completed
   reconstruction; do not treat their tool instructions as the active
   workflow.
6. **`AGENTS.md` and `INDEX.md` are not history logs.** No round logs,
   pass-by-pass narratives, commit hashes or closed-target retrospectives.
   Update the current value/row in place; history goes to git.
