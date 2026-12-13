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
100, `.text` `0x4322` and the Rich set identical to the reference. The only
residue is `TOUCH::ProcessMessage` (0.9343); see `notes/touch.md`.

`WS_VCHECK` is the second target (the `WS_*` family entry point): dump and
inventory done (139 bodies, 13 module, 0 unknown), all 13 implemented,
`reccmp --nolib` Accuracy **98.65%**, Progress **98.65%**, `datacmp` 0, both
vtables 100. `DrawList` is exact; residues are `Init` 95.39 and
`ProcessMessage` 87.12; see `notes/ws_vcheck.md`.

`WS_VRADIO` is the third target, the twin of `WS_VCHECK` (no per-row state
array, selection in `m_current`): ported in one round to Accuracy **97.87%**,
Progress **97.87%**, `datacmp` 0, both vtables 100, `.text` equal to the
reference. `DrawList`, `f5` and `Layout` are exact; residues are `Init` 95.27
and `ProcessMessage` 83.08; see `notes/ws_vradio.md`.

The reference toolchain is VS6 SP3 (`C2` 12.00.8447) with the RTM
`VC98\LIB` and `/ML`; both built targets report `COMPILER-MATCH` with an empty `ref-only`, an empty
`ours-only` and identical object counts. The other 102 DLLs and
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
   start of every module. The default is the **VS6 SP3 command line** with the
   RTM `VC98\LIB` and **`/ML`**: `C2.DLL` 12.00.8447 (the back end that writes
   `@comp.id`), `C1`/`C1XX` 12.00.8472, `CL` 12.00.8168, `LINK` 6.00.8447.
   The Rich entries at build 8168 are the **CRT objects**; the **module
   objects** carry `0x0b/8447`, one per translation unit. `ENGINE`,
   `NAVIGATOR` and `RANSACK` are the exceptions (module objects `0x0b/8168`,
   RTM back end).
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
8. **SD1 uses VS6 SP3 (back end 12.00.8447) + RTM `VC98\LIB` + `/ML`**
   (2026-12-13). The Rich table was read the wrong way round: build 8168 is the
   **CRT** (no service pack rebuilt `VC98\LIB`), while the **module objects**
   carry `0x0b/8447`, and their count equals the number of translation units
   (`TOUCH` 1, `ITEM`/`MODEL` 2, `MENU` 23). Building `TOUCH` and `WS_VCHECK`
   with the SP3 `c2` (`zach2good/vc6-sp3-toolchain`) makes the whole Rich set
   identical: `COMPILER-MATCH`, `ref-only` empty, and the reccmp scores
   unchanged — so the `TOUCH::ProcessMessage` residue is source shape, not the
   compiler. `ENGINE`, `NAVIGATOR`, `RANSACK` keep the RTM back end; the SP5/PP
   toolchain is not an SD1 baseline.

## Residues

**TOUCH** (pilot; 9/9 implemented, 99.27):

| row | score | residue |
|---|---:|---|
| `TOUCH::ProcessMessage` | 0.9343 | reference shrinks the `push edi` into the non-null path; our VC6 saves edi in the prologue. The frame, the two dead stores and the eager field loads match via the natural `MESSAGE_HEAD msg = message->head;` copy. Toolchain: SP3 back end 8447 + RTM libs + `/ML`; no custom `DllMain` (the CRT default supplies `DisableThreadLibraryCalls`), so the Rich set and counts are identical. `.text` is `0x4322` too: the last 16 bytes were link-order alignment padding, not a CRT build difference (definition order fixes it; see `notes/touch.md`). |

**WS_VRADIO** (13/13 implemented, 97.87):

| row | score | residue |
|---|---:|---|
| `WS_VRADIO::ProcessMessage` | 0.8308 | same frame-4-bytes-low and scheduler class as `WS_VCHECK`; `0x38B` differs in the clamp order and the `g_widget` load. |
| `WS_VRADIO::Init` | 0.9527 | the three call-setup hoists documented for `WS_VCHECK::Init`. |

**WS_VCHECK** (13/13 implemented, 98.65):

| row | score | residue |
|---|---:|---|
| `WS_VCHECK::Init` | 0.9539 | three scheduler hoists: the reference moves each call setup (vtable load, argument push) above the preceding stores; ours leaves it after them. The shapes tried, with their scores, are in `notes/ws_vcheck.md`. |
| `WS_VCHECK::ProcessMessage` | 0.8712 | switch on `msg.type`; case bodies in the reference emission order; the payload is a walking pointer (`*arg++`), not indexed. Residue: the local frame sits 4 bytes low (header copy at `esp+0x10` vs the reference `esp+0x14`) and three scheduler nits. |

## Appendix: metric definitions

- `Accuracy` — mean effective accuracy of matched functions.
- `Progress` — effective sum / `function_count`.
- `Implemented` — matched non-`STUB` functions / `function_count`.
- `LIBRARY` — third-party (CRT) entity, excluded by `--nolib`.
- `STUB` — unnameable compiler output; not compared but counted.
- `deficit` — `rows - effective sum`.
