# ABORDAGE_LOADER Rich Closure Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Make `toolchain_fingerprint.py --target ABORDAGE_LOADER` report `COMPILER-MATCH` by adding explicit discarded-closure TUs, without changing module code, acceptance metrics, or the final import table.

**Architecture:** Add one translation unit with unreferenced global C++ functions whose undefined symbols pull the reference's extra OLDNAMES/CRT/MASM/Win32 library members; `/OPT:REF` discards the function bodies because they are COMDATs. Add seven comment-only TUs to reach the reference's 14 module objects. Tune only the closure references until every Rich count is at least the reference count.

**Tech Stack:** VC6 SP3 (`build.ps1`), `LIBC.LIB`/`OLDNAMES.LIB`, Win32 import libs, reccmp/datacmp/verexp/vtable/audit tools.

**Spec:** `docs/superpowers/specs/2026-12-18-abordage-loader-closure-design.md`

## Global Constraints

- VC6 SP3 toolchain and the existing `ABORDAGE_LOADER` flags from `tools/recon/targets.json`; `/ML`, `/OPT:REF`, `/OPT:ICF`.
- `reccmp --nolib` must stay 96.62 / 96.62, 50/50; `datacmp` 167/0; `verexp` empty; all 3 vtables 100%; blindspots/structure audit clean.
- Module `.text` code/addresses, module `.rdata`/`.data` blocks and the final import table (48 functions: 47 KERNEL32 + 1 USER32) must stay unchanged; closure functions must leave no literals/static data.
- Existing unrelated uncommitted changes (`WS_BUTTON`, `land_sector`) must not be staged or committed.
- Per the spec, if `COMPILER-MATCH` cannot be reached without breaking a constraint, stop and report the negative result instead of committing the closure.

## Review Focus

- Closure function not discarded or a literal/static data added: `.text`/`.rdata` grows in module range or module addresses shift; verify `.text` stays `0x8a52` after Task 1 and module symbols/`datacmp`/vtable unchanged after each task.
- Data-only CRT references shift module data/vtable addresses: `datacmp` or `reccmp-vtable` fails; run both after adding the CRT closure.
- Win32 API references leak into the final import table: `dumpbin /imports` shows new DLL/function; compare against the reference import list and revert/adjust Task 3 if it leaks.
- ICF/COMDAT name shift for folded `Entity` stubs or module function addresses: reccmp row names/addresses change; compare the reccmp report before/after.
- Empty TUs change link order or `.text` parity: `build_debug_vc6.py --skip-build` reports a `.text` mismatch or module symbol order changes; verify parity and addresses in Task 1.

---

### Task 1: Match the 14 module objects with empty TUs

**Files:**
- Create: `sd1_source/ABORDAGE_LOADER/f_closure.cpp`
- Create: `sd1_source/ABORDAGE_LOADER/g_tu_08.cpp`
- Create: `sd1_source/ABORDAGE_LOADER/h_tu_09.cpp`
- Create: `sd1_source/ABORDAGE_LOADER/i_tu_10.cpp`
- Create: `sd1_source/ABORDAGE_LOADER/j_tu_11.cpp`
- Create: `sd1_source/ABORDAGE_LOADER/k_tu_12.cpp`
- Create: `sd1_source/ABORDAGE_LOADER/l_tu_13.cpp`
- Create: `sd1_source/ABORDAGE_LOADER/m_tu_14.cpp`

**Interfaces:**
- Consumes: existing `a_main.cpp`..`e_util.cpp` module objects and `build.ps1` source discovery (every `.cpp` in `sd1_source/ABORDAGE_LOADER/`).
- Produces: 14 module objects (`0x0b/8447` x14); comment-only files with no declarations.

- [ ] **Step 1: Record the baseline and failing check**

Run:
```powershell
python tools\recon\toolchain_fingerprint.py --target ABORDAGE_LOADER
python tools\reccmp\build_debug_vc6.py --target ABORDAGE_LOADER --skip-build
```
Expected baseline: `0xb20ff 14/6`, verdict `LIB-DIFF`, `.text 0x8a52 bytes on both sides`.

- [ ] **Step 2: Create the eight comment-only TUs**

Write each new file with only comments explaining it preserves the reference module-object count (like `PLAYER_TU2.cpp`/`SEA_TU2.cpp`); no declarations, code or data. Start `f_closure.cpp` as a comment-only placeholder for Tasks 2-3.

- [ ] **Step 3: Build**

Run: `.\tools\recon\build.ps1 -Target ABORDAGE_LOADER`
Expected: six original sources plus eight new sources compile and link; `.text` remains `0x8a52`.

- [ ] **Step 4: Verify Task 1 constraints**

Run:
```powershell
python tools\recon\toolchain_fingerprint.py --target ABORDAGE_LOADER
python tools\reccmp\build_debug_vc6.py --target ABORDAGE_LOADER --skip-build
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target ABORDAGE_LOADER --nolib --json reports\reccmp\ABORDAGE_LOADER.json --html reports\reccmp\ABORDAGE_LOADER.html
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target ABORDAGE_LOADER --all --verbose
.\.venv-reccmp\Scripts\reccmp-verexp.exe --target ABORDAGE_LOADER
.\.venv-reccmp\Scripts\reccmp-vtable.exe --target ABORDAGE_LOADER
python tools\recon\blindspots.py --module ABORDAGE_LOADER
python tools\recon\structure_audit.py --module ABORDAGE_LOADER
```
Expected: `0xb20ff 14/14`; `.text 0x8a52`; reccmp 96.62/96.62 50/50; datacmp 167/0; verexp empty; vtables 100; audit clean.

- [ ] **Step 5: Commit only the new source files**

```powershell
git add -- sd1_source/ABORDAGE_LOADER/f_closure.cpp sd1_source/ABORDAGE_LOADER/g_tu_08.cpp sd1_source/ABORDAGE_LOADER/h_tu_09.cpp sd1_source/ABORDAGE_LOADER/i_tu_10.cpp sd1_source/ABORDAGE_LOADER/j_tu_11.cpp sd1_source/ABORDAGE_LOADER/k_tu_12.cpp sd1_source/ABORDAGE_LOADER/l_tu_13.cpp sd1_source/ABORDAGE_LOADER/m_tu_14.cpp
git commit -m "recon(ABORDAGE_LOADER): add empty TUs for 14 module objects" -- sd1_source/ABORDAGE_LOADER/f_closure.cpp sd1_source/ABORDAGE_LOADER/g_tu_08.cpp sd1_source/ABORDAGE_LOADER/h_tu_09.cpp sd1_source/ABORDAGE_LOADER/i_tu_10.cpp sd1_source/ABORDAGE_LOADER/j_tu_11.cpp sd1_source/ABORDAGE_LOADER/k_tu_12.cpp sd1_source/ABORDAGE_LOADER/l_tu_13.cpp sd1_source/ABORDAGE_LOADER/m_tu_14.cpp
```

### Task 2: Add old-name, C CRT and MASM closure references

**Files:**
- Modify: `sd1_source/ABORDAGE_LOADER/f_closure.cpp`

**Interfaces:**
- Consumes: LIBC product-10 C objects (9 data-only + `strchr.obj` + 6 tiny code objects), OLDNAMES product-12 alias objects, one MASM product-14 object.
- Produces: an unreferenced global function `int ABORDAGE_Closure_CRT(const char *a, const char *b)` (C++ linkage, discarded COMDAT) and no live module code.

- [ ] **Step 1: Write the closure functions**

Implement `f_closure.cpp` with `extern "C"` declarations and one unreferenced function `ABORDAGE_Closure_CRT(const char *, const char *)` that uses (no literals, no string constants):
- old-name aliases: `stricmp(a,b)`, `strcmpi(a,b)`, `fcloseall()`;
- C CRT members: `strchr(a, b[0])`, `abs(b[0])`, `labs(b[0])`, `_getpid()`, `_fileno(0)`, `_getdrives()`, `__init_collate()`;
- data-only C members read as `extern "C" int`: `_fileinfo`, `_fmode`, `_charmax`, `__lc_id`, `_sys_nerr`, `_tls_index`, `_commode`, `_days`, `_tzname`;
- MASM data member: `extern "C" int _HUGE;` read in the function.
Return the sum/combinations so every call and load emits a relocation in the COMDAT. Do not include CRT headers that declare conflicting macros/symbols.

- [ ] **Step 2: Build**

Run: `.\tools\recon\build.ps1 -Target ABORDAGE_LOADER`
Expected: build succeeds; `.text` grows only by the pulled library members (about `strchr.obj` 204 bytes plus tiny C code, near the reference `0x8b3c`), not by the closure function itself.

- [ ] **Step 3: Verify Rich keys and module invariants**

Run:
```powershell
python tools\recon\toolchain_fingerprint.py --target ABORDAGE_LOADER
python tools\reccmp\build_debug_vc6.py --target ABORDAGE_LOADER --skip-build
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target ABORDAGE_LOADER --nolib --json reports\reccmp\ABORDAGE_LOADER.json --html reports\reccmp\ABORDAGE_LOADER.html
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target ABORDAGE_LOADER --all --verbose
.\.venv-reccmp\Scripts\reccmp-verexp.exe --target ABORDAGE_LOADER
.\.venv-reccmp\Scripts\reccmp-vtable.exe --target ABORDAGE_LOADER
python tools\recon\blindspots.py --module ABORDAGE_LOADER
python tools\recon\structure_audit.py --module ABORDAGE_LOADER
```
Expected: `0x0c1c7b >= 3`, `0xa1fe8 >= 81`, `0xe1c83 >= 17`, `0xb20ff 14/14`, `ref-only` empty; import counts still short; reccmp 96.62/96.62 50/50; datacmp 167/0; verexp empty; vtables 100; audit clean; accepted/analysis `.text` parity equal. If a count is short, add the missing candidate member/reference one at a time and rebuild.

- [ ] **Step 4: Commit the closure source**

```powershell
git add -- sd1_source/ABORDAGE_LOADER/f_closure.cpp
git commit -m "recon(ABORDAGE_LOADER): add discarded CRT closure references" -- sd1_source/ABORDAGE_LOADER/f_closure.cpp
```

### Task 3: Add Win32 import/LNK closure references to reach COMPILER-MATCH

**Files:**
- Modify: `sd1_source/ABORDAGE_LOADER/f_closure.cpp`

**Interfaces:**
- Consumes: default-linked Win32 import libraries (KERNEL32, USER32, GDI32 etc.) through unreferenced COMDAT calls.
- Produces: `int ABORDAGE_Closure_Win32(void)` (discarded C++ COMDAT) using at least 15 additional KERNEL32 entry points and 2 GDI32 entry points.

- [ ] **Step 1: Add Win32 closure calls**

Declare with `extern "C" __declspec(dllimport)` and exact `__stdcall` parameter shapes (use `void *` for handles/pointers and `long *` for `Interlocked*` so every parameter is 4 bytes and the `@N` decoration matches the import libraries), then call from `ABORDAGE_Closure_Win32`:
- KERNEL32: `Sleep(1)`, `GetCurrentThreadId()`, `GetCurrentProcessId()`, `QueryPerformanceCounter(0)`, `QueryPerformanceFrequency(0)`, `GetSystemTime(0)`, `GetLocalTime(0)`, `GetSystemTimeAsFileTime(0)`, `SystemTimeToFileTime(0,0)`, `FileTimeToSystemTime(0,0)`, `InterlockedIncrement(0)`, `InterlockedDecrement(0)`, `InterlockedExchange(0,0)`, `TlsAlloc()`, `TlsFree(0)`, `TlsGetValue(0)`, `TlsSetValue(0,0)`;
- GDI32: `GetDeviceCaps(0,0)`, `GetStockObject(0)`.

Use only those calls/zero arguments (no literals/static data), return a combination of nonzero results.

- [ ] **Step 2: Build and check the Rich verdict**

Run:
```powershell
.\tools\recon\build.ps1 -Target ABORDAGE_LOADER
python tools\recon\toolchain_fingerprint.py --target ABORDAGE_LOADER
```
Expected: `0x10000 >= 63`, `0x131f62 >= 7`, verdict **`COMPILER-MATCH`**; if a count is short add another unused KERNEL32/GDI32 entry point and rebuild.

- [ ] **Step 3: Verify imports and all module invariants**

Run `dumpbin /imports` on the accepted DLL (under `sd1_source\TOOLCHAIN\setenv.cmd`) and compare with the reference: only `KERNEL32.dll` with 47 functions and `USER32.dll` with `GetCursorPos`; no new DLL/function may appear. Run the same reccmp/datacmp/verexp/vtable/audit/parity commands from Task 2.
Expected: `COMPILER-MATCH`; import table unchanged; reccmp 96.62/96.62 50/50; datacmp 167/0; verexp empty; vtables 100; audit clean; `.text` accepted/analysis parity equal. If imports leak or a module invariant breaks, stop, revert Task 3 and report the negative result per the spec.

- [ ] **Step 4: Commit the closure source**

```powershell
git add -- sd1_source/ABORDAGE_LOADER/f_closure.cpp
git commit -m "recon(ABORDAGE_LOADER): reach Rich COMPILER-MATCH with closure TUs" -- sd1_source/ABORDAGE_LOADER/f_closure.cpp
```

### Task 4: Final verification and documentation

**Files:**
- Modify: `notes/abordage_loader.md`
- Modify: `plan.md`
- Modify: `docs/INDEX.md`

**Interfaces:**
- Consumes: final measured output of all tools from Task 3.

- [ ] **Step 1: Run the full verification suite**

Run:
```powershell
.\tools\recon\build.ps1 -Target ABORDAGE_LOADER
python tools\reccmp\build_debug_vc6.py --target ABORDAGE_LOADER --skip-build
python tools\recon\toolchain_fingerprint.py --target ABORDAGE_LOADER
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target ABORDAGE_LOADER --nolib --json reports\reccmp\ABORDAGE_LOADER.json --html reports\reccmp\ABORDAGE_LOADER.html
.\.venv-reccmp\Scripts\python.exe tools\reccmp\update_html.py ABORDAGE_LOADER
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target ABORDAGE_LOADER --all --verbose
.\.venv-reccmp\Scripts\reccmp-verexp.exe --target ABORDAGE_LOADER
.\.venv-reccmp\Scripts\reccmp-vtable.exe --target ABORDAGE_LOADER
python tools\recon\blindspots.py --module ABORDAGE_LOADER
python tools\recon\structure_audit.py --module ABORDAGE_LOADER
```
Record the exact final Rich table, `.text` size, and counters; every expected line must pass.

- [ ] **Step 2: Update documentation with measured values**

Update `notes/abordage_loader.md` (Rich section now records `COMPILER-MATCH`, the closure TU/empty TUs, final counts, and the `.text` size; keep the earlier LIB-DIFF provenance as explanation), `plan.md` ABORDAGE_LOADER row, and `docs/INDEX.md` ABORDAGE_LOADER entry.

- [ ] **Step 3: Commit the documentation**

```powershell
git add -- notes/abordage_loader.md plan.md docs/INDEX.md
git commit -m "docs(ABORDAGE_LOADER): record Rich COMPILER-MATCH closure" -- notes/abordage_loader.md plan.md docs/INDEX.md
```
