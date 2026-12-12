# Sea Dogs 1 foundation + TOUCH pilot — implementation plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Stand up the SD1 reconstruction repository — ported DMC tooling, a VC6 build path, a reconstructed v1 engine contract, an offline IDA/Ghidra base — and close `TOUCH.dll` by reccmp as the pilot.

**Architecture:** A fresh `sd1_source` tree builds each target as a VC6 DLL/EXE; reccmp measures the analysis build against `ref/`. The shared contract (`ENTITY`, `SERVICE`, `api`, `CreateEntity`) is reconstructed from `ref/ENGINE.exe` and the module call sites. The PotC 1.03 reconstruction is a hint library, never a base. Offline dumps are read instead of opening REA per function.

**Tech Stack:** C++ (VC6 12.00.8804 + Processor Pack), Python 3.12, reccmp (patched local checkout `D:\reccmp`), IDA idalib + Ghidra headless, PowerShell.

**Spec:** `docs/superpowers/specs/2026-12-12-sd1-reconstruction-design.md`

## Global Constraints

- Acceptance is reccmp: `Accuracy 100.00%`, `Progress 100.00%`, `Implemented == function_count` with `--nolib`; `datacmp` 0 issues; `verexp` empty; `vtable` 100% except documented exceptions; every real reference function marked.
- No roles and no fixed loop: the user names the module; one writer per module.
- `ref/` is read-only and is the only oracle. PotC sources are read-only hints.
- No `__FILE__`/`__LINE__` literals in our code: the reference has none. No assert/log macros that add them.
- No cp1251 requirement (verified: no Cyrillic in reference code/rdata); sources are ASCII/UTF-8.
- Use the patched reccmp from `D:\reccmp`; do not reinstall an unpatched copy.
- Every module starts with a compiler/library fingerprint check; install the matching VC6 build from archive.org if required.
- Offline IDA/Ghidra dumps are the default evidence; open REA only for a specific function that needs it.
- The pre-commit hook must regenerate the reccmp JSON+HTML for touched targets.

---

### Task 1: Repository scaffold and records

**Files:**
- Create: `.gitignore`, `README.md`, `plan.md`, `docs/INDEX.md`, `docs/TOOLS.md`, `docs/unmarked-debt.md`
- Create: `.githooks/` (empty for now)
- Test: `git status --short`, `git log --oneline`

**Interfaces:**
- Consumes: nothing.
- Produces: the repository root, the branch `reconstruction`, and the document skeleton every later task updates.

- [ ] **Step 1: Write `.gitignore`**

Rules: ignore `ref/`, `sd1_source/TOOLCHAIN/`, `sd1_source/BUILD/`, `sd1_source/**/Release/`, `sd1_source/**/Debug/`, `sd1_source/**/*.obj`, `*.pdb`, `*.ilk`, `*.map`, `*.exp`, `*.idb`, `.venv-reccmp/`, `reports/reccmp/`, `reccmp-user.yml`, `reccmp-build.yml`, `__pycache__/`, `.superpowers/`, `.vscode`.

- [ ] **Step 2: Write `plan.md`**

Sections: Goal and acceptance; Where things live; Current state; Work queue; Rules; Decisions; Residues. Initial state: 0 of 105 targets catalogued, pilot `TOUCH`.

- [ ] **Step 3: Write `README.md` and the three `docs/` pages**

`README.md`: what this is, the one build command, the one measure command, link to `plan.md`.
`docs/INDEX.md`: map of documents and the current ledger (0/105).
`docs/TOOLS.md`: the loop tools vs diagnostics, ported from the DMC table, with SD1 paths.
`docs/unmarked-debt.md`: empty list plus the marker policy.

- [ ] **Step 4: Create the reconstruction branch and the first commit**

Run:
```powershell
git checkout -b reconstruction
git add .gitignore README.md plan.md docs
git commit -m "docs: repository scaffold for the Sea Dogs 1 reconstruction"
```
Expected: commit succeeds; `ref/` is not staged.

- [ ] **Step 5: Verify**

Run: `git status --short`
Expected: clean.

---

### Task 2: Port the DMC tooling

**Files:**
- Create: `tools/reccmp/` (copy from `D:\sea-dogs-3-dmc-reconstructed\tools\reccmp`)
- Create: `tools/recon/` (copy from `D:\sea-dogs-3-dmc-reconstructed\tools\recon`)
- Create: `tools/rea-dump/` (copy from `D:\sea-dogs-3-dmc-reconstructed\tools\rea-dump`)
- Modify: path constants in the ported scripts (`k3_source` → `sd1_source`, `ref/Modules` → `ref/MODULES`, target configs)
- Test: `tools/recon/tests/` (ported), `python -m pytest tools/recon/tests -q`

**Interfaces:**
- Consumes: Task 1 repository.
- Produces: `tools\reccmp\setup.ps1`, `tools\reccmp\update_html.py`, `tools\reccmp\precommit_reports.py`, `tools\recon\project_totals.py`, `tools\recon\blindspots.py`, `tools\recon\marker_audit.py`, `tools\rea-dump\dump.py`, `tools\rea-dump\show.py`.

- [ ] **Step 1: Copy the three tool directories**

Run:
```powershell
Copy-Item D:\sea-dogs-3-dmc-reconstructed\tools\reccmp  tools\reccmp -Recurse
Copy-Item D:\sea-dogs-3-dmc-reconstructed\tools\recon   tools\recon  -Recurse
Copy-Item D:\sea-dogs-3-dmc-reconstructed\tools\rea-dump tools\rea-dump -Recurse
```
Remove `__pycache__` and any `.pytest_cache`.

- [ ] **Step 2: Find every DMC-specific path**

Run: `rg -n "k3_source|sea-dogs-3|ref/Modules|ref\\\\Modules" tools`
Expected: the list of lines to adapt; write it to `notes/tool-paths.md` as the checklist.

- [ ] **Step 3: Adapt the paths**

Rules:
- `k3_source` source-tree checks become `sd1_source`.
- Target discovery reads `reccmp-build.yml` (already the DMC pattern) and `reccmp-project.yml`.
- `tools/rea-dump` discovers `ref/MODULES/*.dll` and `ref/ENGINE.exe`, writes `ref/rea/`.
- Drop `precommit_encoding.py` from the hook flow, keep the file for reference or delete it and its tests.
- Keep `doctor.py` but mark the DMC-only checks as skipped until SD1 configs exist.

- [ ] **Step 4: Create the venv and verify reccmp**

Run:
```powershell
powershell -ExecutionPolicy Bypass -File tools\reccmp\setup.ps1
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --help
.\.venv-reccmp\Scripts\python.exe -c "import reccmp; print(reccmp.__file__)"
```
Expected: help text; the imported path is under `D:\reccmp`.

- [ ] **Step 5: Run the ported Python tests**

Run: `python -m pytest tools/recon/tests -q`
Expected: the ported suite passes (skip tests that depend on deleted DMC paths, with a recorded reason).

- [ ] **Step 6: Commit**

```powershell
git add tools
git commit -m "tools: port the reccmp, recon and offline-dump tooling"
```

---

### Task 3: VC6 toolchain and per-module fingerprint

**Files:**
- Create: `sd1_source/TOOLCHAIN/` (copy, git-ignored)
- Create: `tools/recon/toolchain_fingerprint.py`
- Create: `sd1_source/PROBE/probe.cpp`, `sd1_source/PROBE/build.ps1`
- Create: `reports/toolchain.md`
- Test: `python tools/recon/toolchain_fingerprint.py --all`

**Interfaces:**
- Consumes: Task 1 layout; `potc_103_reconstruction/TOOLCHAIN`.
- Produces: `toolchain_fingerprint.py --target <T> [--ours <path>]` printing a table and a verdict; `probe.cpp` built with the candidate flags.

- [ ] **Step 1: Copy the VC6 toolchain**

Run:
```powershell
Copy-Item D:\sea-dogs-sources\potc_103_reconstruction\TOOLCHAIN sd1_source\TOOLCHAIN -Recurse
```
Verify `cl.exe` is `12.00.8804.0`, `c2.dll` is `13.00.9044.0`, `link.exe` is `6.00.8447.0` (`VersionInfo.FileVersion`).

- [ ] **Step 2: Write the Rich-header decoder**

`toolchain_fingerprint.py`:
- `read_rich(path) -> list[tuple[int,int]]` — find `Rich`, derive the key, walk back to `DanS`, return `(compid, count)` pairs (verified against `CORE.dll`).
- `compiler_ids(pairs) -> set[int]` — the IDs that every reference target carries (the tool part), independent of per-library IDs.
- `--target <T>` prints the reference IDs, our analysis DLL IDs, and `COMPILER-MATCH` / `LIB-DIFF` / `MISMATCH`.
- `--all` writes `reports/toolchain.md` with one row per target.

- [ ] **Step 3: Build the probe**

`sd1_source/PROBE/probe.cpp`: a DLL exporting `?CreateEntity`-shaped symbol plus one function with a switch, a float operation, `new`/`delete`, and a loop; build with `/MT /W3 /O2 /GX /YX /c` and link `/dll /incremental:no`.

Run: `sd1_source\PROBE\build.ps1`
Expected: `probe.dll` with a PDB under `sd1_source/BUILD/PROBE/`.

- [ ] **Step 4: Fingerprint the probe and the reference**

Run: `python tools/recon/toolchain_fingerprint.py --target TOUCH --ours sd1_source\BUILD\PROBE\probe.dll`
Expected: the compiler IDs of the probe contain the reference compiler IDs (`COMPILER-MATCH`), or a precise list of mismatches.

- [ ] **Step 5: Decide the toolchain**

If `MISMATCH`: download the matching VS6 service pack/Processor Pack from the archive.org links in `potc_103_reconstruction/BUILDING.md` §1.1, repeat Steps 1–4, and record the version in `reports/toolchain.md`.

- [ ] **Step 6: Commit**

```powershell
git add tools/recon/toolchain_fingerprint.py sd1_source/PROBE reports/toolchain.md
git commit -m "tools: VC6 toolchain probe and Rich-header fingerprint"
```

---

### Task 4: Offline analysis base for TOUCH

**Files:**
- Modify: `tools/rea-dump/dump.py` (target discovery and paths)
- Create: `ref/rea/ida/TOUCH/`, `ref/rea/ghidra/TOUCH/` (git-ignored output)
- Test: `python tools/rea-dump/dump.py --provider both --only TOUCH --force`

**Interfaces:**
- Consumes: Task 2 tool port.
- Produces: the dump contract (`procedures.json`, `asm/`, `pseudocode/`, `vtables.json`, `xrefs.json`, `coverage.json`, `crosscheck.json`) for TOUCH; `tools/rea-dump/show.py --target TOUCH --addr <A>`.

- [ ] **Step 1: Adapt target discovery**

In `dump.py`, discover `ref/MODULES/*.dll` plus `ref/ENGINE.exe`; output root `ref/rea`. Keep the existing contract and `status.json`.

- [ ] **Step 2: Verify the analysers are installed**

Run: `python -c "import idapro; print('idalib ok')"` and check `GHIDRA_HOME`/Java 21 as in the DMC README. Install `idalib` if missing.

- [ ] **Step 3: Dump TOUCH**

Run:
```powershell
python tools/rea-dump/dump.py --provider both --only TOUCH --force
```
Expected: `ref/rea/status.json` has `TOUCH: ok`; both providers produce `procedures.json`.

- [ ] **Step 4: Check completeness**

Run: `python tools/rea-dump/verify.py --target TOUCH` (or the ported equivalent).
Expected: every executable byte is either inside a published body or documented as padding; IDA/Ghidra counts are recorded; gaps are listed.

- [ ] **Step 5: Commit**

```powershell
git add tools/rea-dump
git commit -m "tools: offline IDA/Ghidra dump for the SD1 reference layout"
```

---

### Task 5: Reference inventory and CRT split for TOUCH

**Files:**
- Create: `tools/recon/ref_inventory.py`
- Create: `reports/inventory/TOUCH.json` (git-ignored, regenerable)
- Test: `python tools/recon/ref_inventory.py --target TOUCH`

**Interfaces:**
- Consumes: Task 4 dump.
- Produces: a per-function record `{addr, size, name, providers, source, class}` with `class ∈ {module, crt, unknown}`, plus `summary` counts and an `unclassified` list. `--check-catalogue <annotation-file>` reports inventory bodies without a marker and markers without a body. Later tasks read the JSON.

- [ ] **Step 1: Implement inventory merge**

Read `procedures.json` from both providers; join by address; prefer the IDA name; keep the Ghidra-only bodies as `unknown-provider`. Classify as `crt` when the IDA FLIRT name is a known CRT symbol or the body matches a CRT object signature; otherwise `module`. Never classify by "VCRT string present".

- [ ] **Step 2: Add the call-target/prologue scan**

For every `module` body, disassemble with capstone and add call/jump targets inside `.text` that are not in the inventory as `unknown` with `source: "call-target"`. This is the guard against IDA's missing functions.

- [ ] **Step 3: Run and verify**

Run: `python tools/recon/ref_inventory.py --target TOUCH`
Expected: `summary.bodies`, `summary.crt`, `summary.module`, `summary.unknown`; every `unknown` is printed for manual classification.

- [ ] **Step 4: Commit**

```powershell
git add tools/recon/ref_inventory.py
git commit -m "tools: reference inventory and CRT split from the offline dump"
```

---

### Task 6: Engine v1 contract skeleton

**Files:**
- Create: `sd1_source/COMMON_H/d_types.h`, `entity.h`, `service.h`, `vapi.h`, `memop.h`, `module.h`
- Create: `tools/recon/v1_contract.py` (disassembly probes that print virtual-call offsets and vtable slots)
- Test: `sd1_source/PROBE/contract.cpp` compiles and its disassembly matches the chosen reference call sites

**Interfaces:**
- Consumes: Task 4 dumps; Task 5 inventory.
- Produces: `ENTITY` with the v1 vtable order, `VAPI` with the v1 slot order, `CreateEntity`/`Init` bootstrap, `NEW` without file/line, `ENTITY_ID`, `CVECTOR` aliases. Later tasks include these headers.

- [ ] **Step 1: Extract the ENTITY vtable order**

Disassemble `ENGINE.exe` call sites that invoke entity methods (`call [reg+N]`) and the module vtables in the dump. Produce a table `slot → method → evidence address`. Write it to `notes/entity-vtable.md`.

- [ ] **Step 2: Extract the `api` slot order**

For representative module functions, list every `call [reg+N]` and its semantics (arguments/return use). Cross-check against `ENGINE.exe`'s implementation table. Produce `slot → method → evidence`; write it to `notes/api-vtable.md`.

- [ ] **Step 3: Write the headers**

`entity.h`: class with the derived virtuals and the fields the disassembly proves. `vapi.h`: virtual methods in the derived order, with the PotC names where semantics agree. `module.h`: `CreateEntity` declaration/definition macro and the loader handshake. `memop.h`: `NEW`/`DELETE` mapping to plain `new`/`delete` (one-argument operator new, as observed in `CreateEntity`).

- [ ] **Step 4: Compile the probe and compare**

`sd1_source/PROBE/contract.cpp` calls two api slots and one entity virtual. Build it; disassemble; compare the call offsets and the object layout with the reference sites.
Expected: identical slot offsets.

- [ ] **Step 5: Commit**

```powershell
git add sd1_source/COMMON_H sd1_source/PROBE tools/recon/v1_contract.py notes
git commit -m "recon: engine v1 contract skeleton from the reference binaries"
```

---

### Task 7: Build harness and reccmp target configs

**Files:**
- Create: `tools/recon/build.ps1` (accepted + analysis builds), `tools/reccmp/build_debug_vc6.py`
- Create: `tools/recon/bootstrap_targets.py`
- Create: `reccmp-project.yml`, `reccmp-user.yml`, `reccmp-build.yml` (generated once, committed except the two local ones)
- Modify: `tools/reccmp/update_html.py`, `precommit_reports.py`, `project_totals.py` (target/path assumptions)
- Test: `tools/recon/build.ps1 -Target TOUCH`; `build_debug_vc6.py --target TOUCH`; `reccmp-reccmp --target TOUCH --nolib --json reports/reccmp/TOUCH.json`

**Interfaces:**
- Consumes: Task 3 toolchain; Task 6 headers.
- Produces: `sd1_source/BUILD/<T>/accepted/<file>`, `sd1_source/BUILD/<T>/analysis/<file>.dll|.pdb`; the three YAML files; working report generation.

- [ ] **Step 1: Write the target table**

`tools/recon/targets.json`: for each of the 105 targets, `{name, kind, out, defines, libs, flags}`. Defaults: `/MT /W3 /O2 /GX /YX /FD /c`, libs `kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32`; per-target additions recorded only when measured.

- [ ] **Step 2: Write `build.ps1`**

Actions: load the target row; run `cmd /c "call setenv.cmd && cl ... /Zi ... && link ..."` twice — accepted without `/DEBUG`, analysis with `/DEBUG` and `/OPT:REF /OPT:ICF`; write logs to `sd1_source/BUILD/<T>/build.log`.

- [ ] **Step 3: Write `build_debug_vc6.py`**

Equivalent of the DMC `build_debug.py` for VC6: rebuild only the analysis output from the same objects, verify `.text` sizes match the accepted DLL, and fail if `.rdata` changes outside the debug directory.

- [ ] **Step 4: Bootstrap the reccmp configs**

`bootstrap_targets.py` reads `ref/MODULES/*.dll` + `ref/ENGINE.exe`, writes `reccmp-project.yml` (filename, `source-root: reccmp/annotations`, sha256) and `reccmp-build.yml`/`reccmp-user.yml` (local paths). It is a one-time generator; the YAML files are maintained by hand afterwards.

- [ ] **Step 5: Run a first measurement**

Run:
```powershell
.\tools\recon\build.ps1 -Target TOUCH
.\.venv-reccmp\Scripts\python.exe tools\reccmp\build_debug_vc6.py --target TOUCH
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target TOUCH --nolib --json reports\reccmp\TOUCH.json --html reports\reccmp\TOUCH.html
python tools\reccmp\update_html.py TOUCH
```
Expected: report pair exists; `reports/reccmp/index.html` exists and links TOUCH; every row is measurable (0% is acceptable before the catalogue).

- [ ] **Step 6: Commit**

```powershell
git add tools/recon/build.ps1 tools/reccmp/build_debug_vc6.py tools/recon/bootstrap_targets.py tools/recon/targets.json reccmp-project.yml
git commit -m "build: VC6 accepted/analysis harness and reccmp target configs"
```
`reccmp-user.yml` and `reccmp-build.yml` stay local (git-ignored), as in DMC.

---

### Task 8: Close `TOUCH.dll` by reccmp

**Files:**
- Create: `sd1_source/TOUCH/TOUCH.cpp`, `sd1_source/TOUCH/TOUCH.h`, `sd1_source/TOUCH/TOUCH.dsp` or target row
- Create: `reccmp/annotations/TOUCH.cpp`
- Modify: `sd1_source/COMMON_H/*` (only when the binary proves a contract change)
- Test: the acceptance commands in Step 5

**Interfaces:**
- Consumes: Tasks 3–7.
- Produces: a closed `TOUCH` target; the filled `notes/touch.md` record of functions, names, residues.

- [ ] **Step 1: Fingerprint TOUCH**

Run: `python tools/recon/toolchain_fingerprint.py --target TOUCH --ours sd1_source\BUILD\TOUCH\analysis\TOUCH.dll`
Expected: compiler IDs match; if not, stop and resolve the toolchain before editing source.

- [ ] **Step 2: Write the catalogue**

For every inventory body: `LIBRARY` for CRT, `FUNCTION` for module code, `STUB` only for unnameable compiler output. Names come from the export, log strings (`SHIP::...` style), vtable slots and call xrefs. Run `python tools/reccmp/annotations_lint.py reccmp/annotations/TOUCH.cpp` and fix all findings.

- [ ] **Step 3: Write the first source version**

Bootstrap `CreateEntity` + `Init(api)`, the class with the measured field layout, and the methods in the inventory order. Use the dump's pseudocode/asm; use PotC only for names/forms that the SD1 asm confirms.

- [ ] **Step 4: Measure and iterate**

Loop: build accepted+analysis → `reccmp --target TOUCH --nolib --verbose` → fix the largest difference with a bisectable source change → rebuild. One idea at a time; never lower another row. Record each residue with its evidence in `notes/touch.md`.

- [ ] **Step 5: Verify acceptance**

Run:
```powershell
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target TOUCH --nolib --json reports\reccmp\TOUCH.json --html reports\reccmp\TOUCH.html
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target TOUCH --all --verbose
.\.venv-reccmp\Scripts\reccmp-verexp.exe --target TOUCH
.\.venv-reccmp\Scripts\reccmp-vtable.exe --target TOUCH
```
Expected: `Accuracy/Progress 100.00%`, `Implemented == function_count`; datacmp 0; verexp empty; vtable matches.

- [ ] **Step 6: Audit coverage**

Run: `python tools/recon/ref_inventory.py --target TOUCH --check-catalogue`
Expected: no `module` body without a marker; every unmatched marker is listed in `docs/unmarked-debt.md`.

- [ ] **Step 7: Commit**

```powershell
git add sd1_source/TOUCH sd1_source/COMMON_H reccmp/annotations/TOUCH.cpp notes/touch.md
git commit -m "recon(TOUCH): Accuracy 0 -> 100, Progress 0 -> 100"
```

---

### Task 9: Pre-commit report hook

**Files:**
- Create: `.githooks/pre-commit` (copy from DMC, minus the encoding check)
- Modify: `tools/reccmp/precommit_reports.py` (`sd1_source` path detection)
- Test: a commit touching `sd1_source/TOUCH` or `reccmp/annotations/TOUCH.cpp`

**Interfaces:**
- Consumes: Task 8 working reports.
- Produces: automatic `reports/reccmp/<T>.json|html` refresh on every commit.

- [ ] **Step 1: Install the hook**

Write `.githooks/pre-commit`:
```sh
#!/bin/sh
ROOT=$(git rev-parse --show-toplevel) || exit 1
PY="$ROOT/.venv-reccmp/Scripts/python.exe"
"$PY" "$ROOT/tools/reccmp/annotations_lint.py" --staged || exit 1
exec "$PY" "$ROOT/tools/reccmp/precommit_reports.py" --staged
```
Run: `git config core.hooksPath .githooks`.

- [ ] **Step 2: Verify the target detection and the index**

`precommit_reports.py` must map `sd1_source/<Target>/...` and `reccmp/annotations/<Target>.cpp` to the target name, and after regenerating the touched pairs it must refresh `reports/reccmp/index.html` (the DMC requirement; `update_html.write_index`). Run it on a staged TOUCH change; expected: the report pair is regenerated and `reports/reccmp/index.html` is current.

- [ ] **Step 3: Commit**

```powershell
git add .githooks tools/reccmp/precommit_reports.py
git commit -m "hooks: regenerate reccmp reports for touched targets"
```

---

### Task 10: Records, queue and handover

**Files:**
- Modify: `plan.md`, `docs/INDEX.md`, `docs/TOOLS.md`, `docs/unmarked-debt.md`
- Create: `notes/next-modules.md` (user-named order)
- Test: `python tools/recon/project_totals.py`

**Interfaces:**
- Consumes: the closed TOUCH target.
- Produces: the ledger (1/105), the queue state, and the per-module runbook pointer.

- [ ] **Step 1: Run the ledger**

Run: `python tools/recon/project_totals.py`
Expected: 1 target closed, 0 residue rows, the 104 DLLs + ENGINE listed as open.

- [ ] **Step 2: Update the documents**

Record: TOUCH closed; the v1 contract status; the toolchain fingerprint result; the current residues; the module order the user gave (or "user-driven").

- [ ] **Step 3: Commit**

```powershell
git add plan.md docs notes
git commit -m "docs: TOUCH closed; queue and ledger current"
```

---

## Review Focus

1. **Wrong compiler build** — every row would differ uniformly. The fingerprint check in Task 3 and the per-module Step 1 in Task 8 must catch it before any source is written.
2. **Wrong `api` slot order** — every module call would be off by slots and the error would look like a source bug. Task 6 must prove the offsets against `ENGINE.exe`, not guess from PotC.
3. **IDA missing functions** — the catalogue would undercount and Progress could read 100% over an incomplete inventory. Task 5's call-target scan and Task 8 Step 6 must run every module.
4. **Unannotated data** — bodies render `<OFFSET>` and cannot match. The catalogue review in Task 8 must add `GLOBAL`/`STRING`/`VTABLE` markers where the diff needs them.
5. **Stale reports** — numbers would disagree with the code. Task 9's hook must be verified on a real commit.
