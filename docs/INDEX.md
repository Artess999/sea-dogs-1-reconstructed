# Documentation index — the single map

> **Status: ACTIVE MAP (2027-01-01).** This page is the only map of the
> documentation. It never overrides `plan.md`. **Goal of record:** reproduce
> `ref/` (104 DLLs + `ENGINE.exe`) function by function, measured by
> `reccmp --nolib` at `Accuracy 100.00%` / `Progress 100.00%`.

## Current state

The live per-target table is `reports/reccmp/index.html`; the project ledger is
one command:

```powershell
python tools\recon\project_totals.py
```

Current summary (source: `project_totals.py` over the final 105 `--nolib`
reports, 2027-01-01):

| measure | value |
|---|---|
| targets | 105 |
| function rows implemented | 4627 / 4627 |
| closed | 50 (49 at 100.00% + `PLAYER` closed structurally, decision 11) |
| in progress (first pass done, open residues) | 55 |
| open (no first pass) | 0 |
| canonical `--nolib` reports | 105 |
| project Accuracy / Progress | 99.36% / 99.36% |
| pilot | `TOUCH` |

Per-target facts and residue evidence live in `notes/<target>.md`. Initial
coverage is complete (all targets have had their first pass); [`plan.md`](../plan.md)
records the current phase and rules.
No round logs or per-target pass histories live in this document or in
`plan.md`; they live in git history and the notes.

## Documents

| Document | Role |
|---|---|
| [`plan.md`](../plan.md) | goal, acceptance, rules, queue, decisions |
| [`INDEX.md`](INDEX.md) | this map |
| [`TOOLS.md`](TOOLS.md) | what each tool decides and when |
| [`style-rules-audit.md`](style-rules-audit.md) | AGENTS matching style rules 1–8 audit checklist, scanner workflow and per-module report template |
| [`original-engine-bugs.md`](original-engine-bugs.md) | defects found in the original shipped engine code (not reconstruction errors) |
| [`value-conventions.md`](value-conventions.md) | sentinel and all-ones value conventions, applied migration, deferred cleanup |
| [`gog-binary-patches.md`](gog-binary-patches.md) | known binary patches in the GOG reference PEs and how the source handles them |
| [`parser-boundary-audit-2026-12-26.md`](parser-boundary-audit-2026-12-26.md) | sea-dogs-1 parser boundary audit: validator result, fixed functions, category counts and metric impact |
| [`fountain-alpha-state-bug.md`](fountain-alpha-state-bug.md) | transparency state-leak bug in the original `FOUNTAIN`/`NAVIGATOR` render path |
| [`unmarked-debt.md`](unmarked-debt.md) | markers without a recompiled counterpart |
| [`weather-test-experiments.md`](weather-test-experiments.md) | temporary local weather test key/overlay experiment (uncommitted, not reference) |
| [`ref-strings.md`](ref-strings.md) | reference dump of all `.rdata`/`.data` ASCII strings from `ref/` PEs |
| [`ref-strings-game.md`](ref-strings-game.md) | filtered game-only reference strings from `ref/` PEs |
| [`ref-strings-functions.md`](ref-strings-functions.md) | game function names from reference strings and PE exports |
| [`../notes/`](../notes/) | per-target evidence and residue notes (`notes/<target>.md`) |

## Rules for documents

1. **Current only.** Round logs and superseded plans live in git history.
2. **One status banner** per document: ACTIVE, DIAGNOSTIC or REFERENCE, with a
   date.
3. **Every number names its source** (report, build, commit). Otherwise it is
   an estimate.
4. **Reports win** over prose, then `plan.md`, then this page.
5. Do not describe a measured residue as a wall that must not be retried; state
   the score, the evidence and what a new witness would have to show.
6. **`plan.md` and `INDEX.md` are not history logs.** No round logs,
   pass-by-pass narratives, commit hashes, score progressions or
   closed-target retrospectives. Update the current value/row in place;
   history goes to git, per-target evidence to `notes/<target>.md`.
