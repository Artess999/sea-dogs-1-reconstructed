# Parser Boundary Fixes Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Correctly find and mark function boundaries for every FUNCTION/VTORDISP row across all six reccmp consumers by targeted fixes to the local `D:\reccmp` parser, with per-project boundary verification and documentation.

**Architecture:** Keep the existing `InstructGen` reachability worklist and `FunctionComparator._strict_window`. Add an EH metadata resolver passed as a per-parse runtime, target-aware trailing-padding trimming, `int3` and branch-target-overlap handling, a reusable independent boundary validator, and per-project report/notes/ledger updates.

**Tech Stack:** Python 3.12, capstone, existing local patched `D:\reccmp` (editable in `.venv-reccmp`), reccmp report JSON/HTML, pytest.

**Spec:** `docs/superpowers/specs/2026-12-26-parser-boundary-fixes-design.md` (commit `ef9f516c`)

## Global Constraints

- Work in local `D:\reccmp` as uncommitted local-patch changes; never commit inside `D:\reccmp`; do not touch consumers until core tests pass.
- Never add function-specific allowlists, dummy locals, `volatile` hacks, or hand-edited generated reports.
- Reference limit: next FUNCTION/VTORDISP/marker, section end, `_MAX_STRICT_WINDOW`, available bytes. Analysis limit: PDB `recomp_size`.
- Do not widen a parent function past its limit to capture an EH funclet; flag `eh_outside_limit` instead.
- Acceptance: 0 unexplained local boundary errors (`local_missing`, `local_extra`, `eh_missing`, `eh_unrecognized`, `overlap`, `padding`, `table`) across all six projects; all former local `(b)/(d)` rows fixed; `(a)` and table handling not degraded; existing tests green.
- Metric changes caused by corrected boundaries are allowed and must be recorded; unchanged-boundary 100% rows must not regress.
- Preserve `--normalize`/`--full-extent` behavior, `effective` (upstream), and existing local table/padding fixes.
- Before any parser edit, save an immutable pre-fix copy of `D:\reccmp\reccmp` in temp (`C:\Users\Artem\AppData\Local\Temp\opencode\parser-fix-baseline\reccmp-pre-fix`) and record SHA256 in `parser-fix-baseline/sha256.txt`.

## Review Focus

- EH thunk/EH data outside the function slice or malformed/unknown magic: parser must not crash, must not include arbitrary bytes, and must emit a warning (`eh_unresolved`/`eh_unrecognized`).
- Single `int3` followed by real code (inline `_asm int 3` in switch arm or assert) vs a run of `int3`/padding at function end: only singleton non-padding `int3` continues; padding runs stop.
- Branch target inside an already decoded instruction: reject the target; only direct unconditional `jmp` recovers from the containing instruction's end; never cross function limits.
- Padding that is a branch/table target or DATA_TAB data: never trim it; trim only trailing non-target self-LEA/self-MOV/NOP/int3 runs, including `8d 49 00` and `8b ff` in DATA_TAB.
- Asymmetric reference/analysis extents or funclet outside the parent limit: report and adjudicate manually; never silently widen or shrink the other side.

---

### Task 1: Snapshot pre-fix baseline and implement `EhResolver`

**Files:**
- Create: `D:\reccmp\reccmp\compare\asm\eh.py`
- Test: `D:\reccmp\tests\test_eh_resolver.py`
- Temp: `C:\Users\Artem\AppData\Local\Temp\opencode\parser-fix-baseline\`

**Interfaces:**
- Produces:
  - `@dataclass(frozen=True) class EhRoots: handlers: tuple[int, ...] = (); unwind_actions: tuple[int, ...] = (); warnings: tuple[str, ...] = ()`
  - `class EhResolver: def __init__(self, read: Callable[[int, int], bytes | None], limit_start: int, limit_end: int) -> None`
  - `EhResolver.resolve_push_target(self, address: int) -> EhRoots`
- Helper functions: `_parse_cpp_funci`, `_parse_seh_scope` (private, tested via `EhResolver`).

- [ ] **Step 1: Save baseline snapshot**

Copy `D:\reccmp\reccmp` to `...\parser-fix-baseline\reccmp-pre-fix`, write recursive SHA256 to `sha256.txt`. Also save current `git -C D:\reccmp diff` to `pre-fix.patch`.

- [ ] **Step 2: Write failing tests**

Create `tests/test_eh_resolver.py` with a synthetic x86 layout helper. Tests:
- `test_resolve_cpp_funci_returns_catch_handlers`: thunk `B8 <funcinfo> E9 00000000`; FuncInfo magic `0x19930520` with 1 TryBlockMap entry and HandlerArray with two handlers `0x10000200`, `0x10000220`; assert sorted `EhRoots.handlers == (0x10000200, 0x10000220)`.
- `test_resolve_unwind_action_addresses`: UnwindMap entry action `0x10000180`; assert in `unwind_actions`.
- `test_outside_limit_roots_are_not_returned`: handler `0x200` outside `[0x100,0x200)`; assert not present and warning `eh_outside_limit:0x200`.
- `test_unknown_magic_returns_warning`: magic `0x12345678`; assert empty roots and warning `eh_unrecognized:<addr>`.
- `test_malformed_data_does_not_raise`: truncated thunk/EH data returns `EhRoots(warnings=...)`.
- `test_resolver_caches_by_push_target`: call twice, read callback call count unchanged.

- [ ] **Step 3: Run tests to verify failure**

Run: `D:\sea-dogs-1-reconstructed\.venv-reccmp\Scripts\python.exe -m pytest tests/test_eh_resolver.py -q`
Expected: FAIL `ModuleNotFoundError: reccmp.compare.asm.eh`.

- [ ] **Step 4: Implement `eh.py`**

Parse 32-bit x86 C++ EH: thunk `B8 imm32 E9 rel32` (also follow a direct `E9 rel32`/`push imm32` chain defensively); FuncInfo fields at 0,4,8,12,16,20,24 (magic, maxState, pUnwindMap, nTryBlocks, pTryBlockMap, nIPMapEntries, pIPMap); magic `0x19930520/21/22`. TryBlockMapEntry 20 bytes (`tryLow, tryHigh, catchHigh, nCatches, pHandlerArray`), HandlerType 16 bytes (`adjectives, pType, dispCatchObj, addressOfHandler`); UnwindMapEntry 8 bytes (`toState, action`). Validate pointers/reads via supplied `read`; catch malformed ranges. Also implement C SEH scope-table detection for forms found by the survey task; if unknown, return warning `eh_unrecognized:<addr>`. Cache per push target.

- [ ] **Step 5: Run tests to verify pass**

Run same pytest; Expected: all `test_eh_resolver.py` tests PASS.

- [ ] **Step 6: Survey EH forms in all six corpora**

Write a temp script (not committed) scanning all FUNCTION markers/analysis PDB in the six projects for `push imm` thunk patterns and `FuncInfo` magics/scope-table handlers; save `parser-fix-baseline/eh_survey.json`. If an encountered C SEH layout is not covered, add a failing test and implement it in `eh.py` before committing.

- [ ] **Step 7: Commit in `D:\reccmp`?** No commit in `D:\reccmp` (local patch convention). Continue to Task 2; run baseline snapshot hash file check.

### Task 2: Integrate per-parse runtime and EH roots into parser/comparator

**Files:**
- Modify: `D:\reccmp\reccmp\compare\asm\instgen.py`
- Modify: `D:\reccmp\reccmp\compare\asm\parse.py`
- Modify: `D:\reccmp\reccmp\compare\functions.py`
- Test: `D:\reccmp\tests\test_function_comparator.py`, `D:\reccmp\tests\test_instgen.py`, new `tests/test_boundary_eh.py`

**Interfaces:**
- Consumes: `EhRoots`, `EhResolver` from Task 1.
- Produces:
  - `InstructGen.__init__(..., runtime: ParseRuntime | None = None)`, where `ParseRuntime` has `resolve_push_target(address: int) -> EhRoots`.
  - `ParseAsm.parse_asm_detailed(data, start_addr, *, stop_at_int3=None, runtime: ParseRuntime | None = None)` and same optional `runtime` on `parse_asm`.
  - `FunctionComparator._make_runtime(match, start, limit, image_id) -> EhResolver | None` constructing `EhResolver` with `Image.read` safety wrapper; pass runtime in `_strict_window` and `_full_extent_window` for both orig/recomp.

- [ ] **Step 1: Write failing integration tests**

`tests/test_boundary_eh.py`:
- `test_eh_catch_funclet_after_padding_is_included`: synthetic image with push thunk → FuncInfo handler at `start+0x80` after `ret`+`int3`/padding; assert parsed addresses include handler instructions; strict stream includes both body and funclet.
- `test_eh_funclet_outside_limit_is_not_added`: handler address >= limit; assert absent and boundary warning `eh_outside_limit`.
- `test_runtime_none_keeps_previous_behavior`: existing parser output unchanged.
- `test_analysis_uses_recomp_limit`: runtime receives `[recomp_addr, recomp_addr+size)`.

- [ ] **Step 2: Run tests to verify failure**

Run `pytest tests/test_boundary_eh.py -q`; Expected FAIL (`ParseAsm.parse_asm_detailed` unexpected `runtime` / no funclet).

- [ ] **Step 3: Implement minimal integration**

In `_walk_code`, for `push imm`: call `runtime.resolve_push_target(value)` when runtime present; add returned `handlers`/`unwind_actions` inside `[start,end)` via `_insert_confirmed_addr(..., SectionType.CODE)`; collect warnings on `InstructGen.boundary_warnings`. Add `as_boundary_warnings` on `ParseAsm` (reset per parse) so validator/tests can read warnings. In `functions.py`, build EhResolver per side; read via `bin.read(addr,size)` guarded to return `None` on `InvalidVirtualAddressError`/`InvalidVirtualReadError`; `limit_start/limit_end` are `orig_addr/ref_limit` and `recomp_addr/recomp_addr+recomp_size`. Thread runtime through both strict and full-extent paths.

- [ ] **Step 4: Run tests to verify pass**

Run `pytest tests/test_boundary_eh.py tests/test_function_comparator.py tests/test_instgen.py -q`; Expected PASS.

- [ ] **Step 5: Add real regression fixture for `Boarding::Init`/`CAM_TWN::CheckZombi`**

Create compact byte-fixture tests (or read from temp audit snapshot) asserting funclet instruction counts: `Boarding::Init` 111 ref/rec, `CAM_TWN::CheckZombi` 122 ref/rec, `SHIP::AdvancedExecute` 585 ref/rec; compare local parser output against independent expected ranges saved in audit JSON. If full snapshots are too large, store minimal synthetic equivalents + assert real run later in Task 5.

### Task 3: Target-aware trailing padding and noreturn handling

**Files:**
- Modify: `D:\reccmp\reccmp\compare\asm\instgen.py`, `parse.py`
- Test: `D:\reccmp\tests\test_boundary_padding.py`

**Interfaces:**
- Produces:
  - `is_padding_bytes(raw: bytes) -> bool` / `is_padding_instruction(inst: DisasmLiteTuple, blob: bytes, base: int) -> bool` in `instgen.py`
  - `trim_trailing_padding(entries: list[ParsedInstruction], targets: set[int]) -> list[ParsedInstruction]` in `parse.py` (or applied inside `parse_asm_detailed`; signature fixed there)
  - DATA_TAB trailing trim extended to known self-LEA/self-MOV byte forms.

- [ ] **Step 1: Write failing tests**

`tests/test_boundary_padding.py`:
- `test_trailing_nops_after_noreturn_call_are_trimmed`: bytes `call __CxxThrowException@8` + 8 NOP + next boundary; assert 6 instructions, not 14.
- `test_trailing_nops_before_addr_table_are_trimmed`: NOP before `dd start+...`; assert NOP not in stream, table preserved.
- `test_branch_target_padding_is_kept`: branch to NOP; assert NOP kept.
- `test_data_table_trailing_self_lea_and_mov_are_trimmed`: DATA_TAB tail `8d 49 00` / `8b ff` trimmed; interior bytes kept.
- `test_data_table_0x90_and_0xcc_trailing_still_trimmed`.

- [ ] **Step 2: Run tests to verify failure**

Run `pytest tests/test_boundary_padding.py -q`; Expected FAIL.

- [ ] **Step 3: Implement helpers and apply post-walk trim**

Add `PADDING_BYTES` helper checks (including all forms listed in `Global Constraints`/spec), apply trim to CODE runs in `InstructGen.analysis` output using `confirmed_addrs` targets (do not remove target addresses or table anchors). Extend `_walk_data_table` trailing trim.

- [ ] **Step 4: Run tests verify pass**

Run `pytest tests/test_boundary_padding.py -q`; Expected PASS.

- [ ] **Step 5: Regression test noreturn/trailing on real fixtures**

Add tests or integration assertions for `ENGINE::LAYER::CreateEntity_By_LogicName` (6 instructions), `POTC` `SAIL::SetDevice` (no trailing NOP), `CORE_ACTION::RunAction`/`MAN::Execute`/`NAVIGATOR::ProcessMessage` DATA_TAB tails; expected bytes/counts from audit JSON. If a real fixture requires local `--include-exact`, guard with skip only when binary absent, never silently pass.

### Task 4: `int3` continuation and branch-target overlap recovery

**Files:**
- Modify: `D:\reccmp\reccmp\compare\asm\instgen.py`
- Test: `D:\reccmp\tests\test_boundary_control_flow.py`

**Interfaces:**
- Produces: unchanged public APIs; `InstructGen` maintains decoded instruction range lookup; adds warnings `overlap_target:<addr>`, `int3_continued:<addr>` (optional detail).

- [ ] **Step 1: Write failing tests**

`tests/test_boundary_control_flow.py`:
- `test_single_int3_then_jmp_is_continued`: `int3; jmp rel` at entry; assert jmp instruction included and int3 not in instruction list.
- `test_int3_run_stops_track`: `int3 int3 nop ...`; assert no instructions after run included.
- `test_int3_at_function_end_stops`: trailing int3 only; no extra bytes.
- `test_overlap_target_inside_jmp_recovers_end`: `je target` pointing into second byte of `jmp short +0x34`; assert real block at containing instruction end included, no misaligned decode, warning recorded.
- `test_overlap_target_inside_non_jump_is_rejected`: target inside a multi-byte mov; assert not decoded from middle, warning recorded.
- `test_valid_target_at_instruction_start_unchanged`.

- [ ] **Step 2: Run tests verify failure**

Run `pytest tests/test_boundary_control_flow.py -q`; Expected FAIL.

- [ ] **Step 3: Implement `int3` policy and overlap resolution**

In `_walk_code` handle `int3`: skip one byte, continue only when next bytes are not `0xCC`/padding run and within section limit; update `cur_addr`. Before decoding a root, detect if it lies strictly inside an already decoded instruction range; if yes, record warning and skip; if containing instruction is direct unconditional `jmp` and end inside `[start,end)`, enqueue that end address; otherwise skip. Ensure visited/pending sets prevent loops and code-by-addr collision does not drop valid blocks.

- [ ] **Step 4: Run tests verify pass**

Run `pytest tests/test_boundary_control_flow.py -q`; Expected PASS.

- [ ] **Step 5: Real fixture checks**

Add assertions for `ENGINE::MODULES_TABLE::Load_ModulesTable` (block `0x4136a1..0x4136d4`, 11 instr, matching 0.8690/1.0 expected after fix), `LOCATION::Grass::RenderBlock` (`0x1003e6c5` included), `ENGINE::COMPILER::BC_Execute` (`jmp` after `int3` included); run when audit fixture images are available, otherwise test via compact synthetic bytes.

### Task 5: Independent all-function boundary validator

**Files:**
- Create: `D:\reccmp\reccmp\tools\boundary_audit.py`
- Test: `D:\reccmp\tests\test_boundary_audit.py`

**Interfaces:**
- CLI: `python -m reccmp.tools.boundary_audit --project <dir> --out-dir <dir> [--targets <T...>] [--upstream-override <dir>]`
- Produces per project `boundary-audit.json` and `.md` with per-function status and counts.
- Uses existing project loader (`RecCmpProject.from_directory`) to get targets, original paths, annotations, analysis dll/pdb; independent oracle implementation (capstone recursive traversal + direct PE/PDB/EH readers, no `InstructGen`/`_strict_window` imports) with the same semantic rules as spec; compares local parser stream via calling reccmp comparator API (runtime-enabled).

- [ ] **Step 1: Write failing CLI/unit tests**

`tests/test_boundary_audit.py` with a tiny synthetic project fixture (one target, one function with EH funclet and padding): assert JSON has `function_count`, per-row fields `{module,address,name,status,local_ranges,oracle_ranges,missing_local,extra_local,eh_missing,overlap,padding,table}`, and status `ok` after parser fixes; test a deliberately truncated oracle fixture yields nonzero failure count and exit code 1.
- [ ] **Step 2: Run tests verify failure**

Run `pytest tests/test_boundary_audit.py -q`; Expected FAIL module missing.

- [ ] **Step 3: Implement oracle + local stream comparison**

Implement oracle: capstone from entry, branches, jump tables (`jmp [reg*4+table]`), EH roots (reuse raw EH parser logic independently; may share pure data parsing function? Keep independent enough to catch integration bugs; if sharing `eh.py` parser is acceptable? Spec says independent oracle does not import `InstructGen`/`_strict_window`; importing low-level `eh.py` is allowed only if tested separately; better independently implement or reuse `eh.py` with separate traversal), target validation, `int3`/padding rules, limits. Collect statuses and warnings; compare instruction address ranges (exact set/order) and table sets. Output JSON/MD; exit 1 on any `local_*`/`eh_*`/`overlap`/`padding`/`table` error not explicitly marked `adjudicated`.
- [ ] **Step 4: Run tests verify pass**

Run `pytest tests/test_boundary_audit.py -q`; Expected PASS.

- [ ] **Step 5: Full reccmp test suite**

Run `D:\sea-dogs-1-reconstructed\.venv-reccmp\Scripts\python.exe -m pytest tests -q` in `D:\reccmp`; Expected all pass (plus new tests). Fix regressions before consumer rollout.

### Task 6: sea-dogs-1 rollout, validation and documentation

**Files:**
- Outputs: `reports/reccmp/parser-boundary-audit-2026-12-26.md/.json/.csv` (refresh), `docs/parser-boundary-audit-2026-12-26.md` (tracked summary), `notes/<module>.md` for changed modules, canonical reports, README/docs/INDEX/plan current numbers.
- Temp: before/after audit JSON in `C:\Users\Artem\AppData\Local\Temp\opencode\parser-fix-rollout\sd1\`.

- [ ] **Step 1: Run validator across all 105 targets** with pre-fix baseline, local-fixed and upstream overrides; save JSON/MD. Expected: all former local `(b)/(d)` rows resolved, 0 unexplained local statuses; all targets ran or documented skip.
- [ ] **Step 2: Comparative audit** vs pre-fix baseline and upstream; classify categories and save table; verify `(a)` not reduced in correctness and tables stay accurate.
- [ ] **Step 3: Regenerate canonical `--nolib`/full reports** for affected targets (or all if needed); recompute `project_totals.py`; update current ledger numbers in README/docs/INDEX/plan; record metric changes caused by boundary corrections.
- [ ] **Step 4: Write per-project report** `reports/reccmp/parser-boundary-audit-2026-12-26.md` with "После исправления" section listing each fixed function (module/address/name, real bounds/instruction count/funclets, before/after local parser, status), plus tracked `docs/parser-boundary-audit-2026-12-26.md`; update `notes/<module>.md` for changed modules.
- [ ] **Step 5: Run tests** `pytest tools/reccmp/tests -q`, `python -m pytest tools/recon/tests -q`; expected all pass. Commit only docs/notes/report summary changes per repo convention (no `D:\reccmp` commit).

### Task 7: sea-dogs-3 rollout

- [ ] Repeat Task 6 steps against `D:\sea-dogs-3-reconstructed`: run validator all 15 targets (baseline pre-fix, fixed, upstream; use temp overrides), regenerate reports/index/project_totals, update README/current numbers and per-project boundary report (in reports + tracked summary doc), update notes for changed modules, run `tools/recon/tests` (28 passed). Commit documented summary changes in that repo if changed; no `D:\reccmp` commit.
- Expected key fixes: `SoundService::SoundPlay` EH funclet + upstream extra `jmp` boundary; verify no regression in `(a)`/tables.

### Task 8: sea-dogs-3-dmc rollout

- [ ] Repeat Task 6 steps against `D:\sea-dogs-3-dmc-reconstructed` for 45 runnable targets; `SOUNDSERVICE` known baseline PE export failure must be recorded as skipped/known (same as audit), not claimed fixed. Validate all FUNCTION/VTORDISP; verify `Sailors::ShipMan::SetPos`, `ShipWalk::Init`, `AnimationServiceImp::LoadAN`, `ENGINE::MODULES_TABLE::Load_ModulesTable`, `LOCATION::Grass::RenderBlock`, `ENGINE::COMPILER::BC_Execute` fixed. Regenerate reports/ledger/index/module-percent, update plan/AGENTS/docs/README/notes per project conventions, run full DMC pytest (`758+ passed`). Commit docs/report updates in that repo only if requested convention; no `D:\reccmp` commit.

### Task 9: POTC / K3 / CoAS rollout

- [ ] Repeat Task 6 steps against `D:\sea-dogs-sources\potc_103_reconstruction` (5 tracked targets; run `run_reports.ps1`, remove generated untracked Location.*, no Location target), `...\eddy_files\Sources\k3_source` (9 targets), `...\k3_source_addon_base` (11 targets). Validate all functions; keys: POTC 9 trailing-NOP functions, addon `Sailors` EH funclets; K3 no local errors but confirm 0. Regenerate tracked reports/index/project-totals, update READMEs and per-project boundary reports, run any tests/scripts; do not touch unrelated dirty files; no `D:\reccmp` commit.

### Task 10: Final versioning and verification

- [ ] Save current `D:\reccmp` working tree as `D:\reccmp\local-patch-5.patch` per `local-update` procedure (exclude `local-patch-*.patch`) and verify it applies to HEAD (`git apply --check` in temp); keep `local-patch-4` untouched.
- [ ] Final test sweep: `D:\reccmp` full pytest; all consumer test suites; validator exit 0 for all six projects; confirm all six per-project audit docs/notes updated and ledger numbers regenerated. Report summary and any adjudicated residual exceptions to the user.
