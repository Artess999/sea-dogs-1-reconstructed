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

## Current state (2026-12-13)

`TOUCH` is the pilot: catalogued, builds, **9/9 module functions implemented**,
`reccmp --nolib` Accuracy/Progress **99.27%**, `datacmp` 0 issues, both vtables
100. The only residue is `TOUCH::ProcessMessage` (0.9343); see `notes/touch.md`.

`WS_VCHECK` is the second target (the `WS_*` family entry point): dump and
inventory done (139 bodies, 13 module, 0 unknown), 12/13 implemented,
`reccmp --nolib` Accuracy **85.30%**, Progress **78.74%**, `datacmp` 0, both
vtables 100. Residues: `ProcessMessage` (stub, round 2), `Init` 88.59,
`DrawList` 34.54, `Floor` not yet emitted; see `notes/ws_vcheck.md`.

The reference toolchain is VS6 RTM 12.00.8168 with the RTM `VC98\LIB` and
`/ML`; the Rich header matches the compiler products. The other 102 DLLs and
`ENGINE.exe` have no sources yet.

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
   the local one differs. The current default is **VS6 RTM 12.00.8168**
   (`c1`/`c1xx`/`c2`) with the RTM `VC98\LIB` and **`/ML`**: this is what the
   `TOUCH` reference uses (Rich products 0x0a/0x0b build 8168, no PP 0x31).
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
8. **SD1 uses VS6 RTM 12.00.8168 + RTM `VC98\LIB` + `/ML`** (2026-12-13). The
   verified Rich table identifies products 0x0a/0x0b as the C/C++ compiler:
   the reference is build 8168, the PotC SP5/PP copy was 8047/9044. Switching
   to the RTM compiler and RTM libs with `/ML` makes `TOUCH`'s Rich nearly
   identical (one SP3 library object remains). The SP5/PP toolchain is not the
   SD1 baseline.

## Residues

**TOUCH** (pilot; 9/9 implemented, 96.83):

| row | score | residue |
|---|---:|---|
| `TOUCH::ProcessMessage` | 0.9343 | reference shrinks the `push edi` into the non-null path; our VC6 saves edi in the prologue. The frame, the two dead stores and the eager field loads match via the natural `MESSAGE_HEAD msg = message->head;` copy. Toolchain witness tried: SP4/SP5 do not ship `c2.dll`; the RTM 12.00.8168 triplet scores the same, so it is not a service-pack difference. |

**WS_VCHECK** (12/13 implemented, 85.30):

| row | score | residue |
|---|---:|---|
| `WS_VCHECK::ProcessMessage` | 0.0048 | stub this round; switches on `command - 0x385` (cases `0x385`, `0x387`, `0x388`, `0x38A`, `0x38B`, `0x38E`, `0x38F`), only caller of `RECT_F::Floor`. |
| `WS_VCHECK::DrawList` | 0.3454 | by-value `RECT_F` argument for vapi `0x5C`: the reference builds it through `ecx` with four reloads and keeps the row pointer in a register; ours copies through `edx`. |
| `WS_VCHECK::Init` | 0.8859 | the reference keeps the zero constant in `ebx` and interleaves the three texture loads with the six per-face zero stores; ours keeps zero in `edi` and stores first. |
| `RECT_F::Floor` | — | not emitted until `ProcessMessage` calls it (debt). |

## Appendix: metric definitions

- `Accuracy` — mean effective accuracy of matched functions.
- `Progress` — effective sum / `function_count`.
- `Implemented` — matched non-`STUB` functions / `function_count`.
- `LIBRARY` — third-party (CRT) entity, excluded by `--nolib`.
- `STUB` — unnameable compiler output; not compared but counted.
- `deficit` — `rows - effective sum`.
