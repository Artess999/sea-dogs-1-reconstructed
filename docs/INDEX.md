# Documentation index — the single map

> **Status: ACTIVE MAP (2026-12-12).** This page is the only map of the
> documentation. It never overrides `plan.md`. **Goal of record:** reproduce
> `ref/` (104 DLLs + `ENGINE.exe`) function by function, measured by
> `reccmp --nolib` at `Accuracy 100.00%` / `Progress 100.00%`.

## Current state (2026-12-13)

Target count: 104 DLLs + `ENGINE.exe` = **105**. `TOUCH` is the pilot: 9/9
module functions implemented, Accuracy/Progress **99.27%**, `datacmp` 0.
`WS_VCHECK` is the second target: 12/13 implemented, Accuracy **85.30%**,
Progress **78.74%**, `datacmp` 0.

| measure | value |
|---|---|
| targets | 105 |
| closed | 0 |
| in progress | 3 (`TOUCH` 99.27, `WS_VCHECK` 98.65, `WS_VRADIO` 97.87) |
| open | 102 |
| pilot | `TOUCH` |

The ledger is one command:

```powershell
python tools\recon\project_totals.py
```

## Documents

| Document | Role |
|---|---|
| [`plan.md`](../plan.md) | goal, acceptance, rules, queue, decisions, residues |
| [`INDEX.md`](INDEX.md) | this map |
| [`TOOLS.md`](TOOLS.md) | what each tool decides and when |
| [`unmarked-debt.md`](unmarked-debt.md) | markers without a recompiled counterpart |
| [`../notes/touch.md`](../notes/touch.md) | pilot record: contract facts, residues |
| [`../notes/ws_vcheck.md`](../notes/ws_vcheck.md) | second target: field map, vapi slots, residues |
| [`../notes/ws_vradio.md`](../notes/ws_vradio.md) | third target: radio variant, residues |
| [`superpowers/specs/2026-12-12-sd1-reconstruction-design.md`](superpowers/specs/2026-12-12-sd1-reconstruction-design.md) | design |
| [`superpowers/plans/2026-12-12-sd1-foundation-and-touch-pilot.md`](superpowers/plans/2026-12-12-sd1-foundation-and-touch-pilot.md) | foundation + pilot plan |

## Rules for documents

1. **Current only.** Round logs and superseded plans live in git history.
2. **One status banner** per document: ACTIVE, DIAGNOSTIC or REFERENCE, with a
   date.
3. **Every number names its source** (report, build, commit). Otherwise it is
   an estimate.
4. **Reports win** over prose, then `plan.md`, then this page.
5. Do not describe a measured residue as a wall that must not be retried; state
   the score, the evidence and what a new witness would have to show.
