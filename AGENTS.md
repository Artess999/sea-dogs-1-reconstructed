# AGENTS.md — Sea Dogs 1 reconstruction

Function-by-function reconstruction of the shipped Sea Dogs 1 binaries as VC6 C++.
Acceptance is **reccmp closure** per target (`Accuracy 100.00%`, `Progress 100.00%`,
`Implemented == function_count` with `--nolib`), not byte identity. 105 targets:
104 DLLs in `ref/MODULES/` plus `ref/ENGINE.exe`.

**Read `plan.md` before doing anything in this repository** — it is the plan of
record (goal, rules, decisions, queue, residues) and it changes between
sessions. `docs/INDEX.md` is the map. Live numbers live in `reports/reccmp/`
and `docs/INDEX.md`; per-target residue evidence lives in `notes/<target>.md`,
not here.

## Setup (local, git-ignored)

- `ref/` and `sd1_source/TOOLCHAIN/` are not committed. The reference was built
  with the **VS6 SP3 command line** and the RTM `VC98\LIB`, with `/ML`:
  `C2.DLL` 12.00.**8447** (the back end that writes `@comp.id`), `C1`/`C1XX`
  12.00.8472, `CL.EXE` 12.00.8168 (SP3 ships no CL), `LINK` 6.00.8447. The Rich
  entries at build **8168** are the **CRT objects** (no service pack rebuilt
  `VC98\LIB`); the **module objects carry `0x0b/8447`**, one per translation
  unit. Proven by `toolchain_fingerprint --target TOUCH`/`WS_VCHECK`:
  `COMPILER-MATCH`, `ref-only` empty.
  Setup: `sd1_source/TOOLCHAIN/VC98/BIN` holds the SP3 `c1`/`c1xx`/`c2`
  (`zach2good/vc6-sp3-toolchain` in `VC98/../vc6-sp3`), `VC98/BIN_RTM` the RTM
  triplet. `set SD1_TC=rtm` before `build.ps1` selects RTM. Three targets need
  RTM, because their module objects are `0x0b/8168`: **ENGINE, NAVIGATOR,
  RANSACK**. The PotC SP5/PP copy is the wrong baseline for SD1; the per-module
  fingerprint decides.
- reccmp is the **patched local checkout `D:\reccmp`**. Create the venv with
  `powershell -ExecutionPolicy Bypass -File tools\reccmp\setup.ps1`; do not
  reinstall an unpatched reccmp.
- On a fresh clone: `git config core.hooksPath .githooks`. The hook formats
  staged C/C++ lines under `sd1_source/` with `clang-format` (`.clang-format`;
  resolved from `SD1_CLANG_FORMAT`, `PATH`, or the Visual Studio LLVM toolset,
  restaging changes and asking to re-run the commit), then runs the annotation
  lint and regenerates the reccmp reports + `reports/reccmp/index.html` for
  staged target files, then refreshes `reports/toolchain.md`
  (`toolchain_fingerprint.py --all`) and re-stages it when it changed; without
  `ref/` it leaves the report alone.
- `reccmp-project.yml` is committed. `reccmp-build.yml` and `reccmp-user.yml`
  are local machine paths and must not be committed.

## Build and measure

Run from the repository root. `<T>` is the exact DLL stem (`TOUCH`, `sea`,
`SHIP`, `animals`) or `ENGINE` for the EXE.

```powershell
.\tools\recon\build.ps1 -Target <T>                 # accepted + analysis
.\tools\recon\build.ps1 -Target <T> -Phase analysis # analysis only
python tools\reccmp\build_debug_vc6.py --target <T> # recompile analysis, check .text parity
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target <T> --nolib `
    --json reports\reccmp\<T>.json --html reports\reccmp\<T>.html
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target <T> --all --verbose
.\.venv-reccmp\Scripts\python.exe tools\reccmp\update_html.py <T>
```

- `build.ps1` compiles every `.cpp` in `sd1_source/<T>/` with the includes
  `sd1_source/COMMON_H` and `sd1_source`, and the default CRT mode `/ML`.
  Target flags/libs live in `tools/recon/targets.json` (105 rows).
- **The analysis compile must use `/Zi`** (the script does). Without it the VC6
  PDB carries only publics, reccmp falls back to decorated names
  (`?ProcessMessage@TOUCH@@...`) and the report is unreadable. Do not "fix" that
  by renaming markers.
- `reccmp` does not create `reports/reccmp/`; `update_html.py` and the hook do.
  Run `update_html.py` with the venv Python — system Python has no `reccmp`.
- The pre-commit hook measures the **existing analysis build**. Rebuild `<T>`
  (and run `build_debug_vc6.py`) before committing source or catalogue changes,
  or the hook writes a report for stale code.
- VC6 builds are serialized and slow. Do not run parallel builds in one tree.

## Per-module loop

1. **Fingerprint the toolchain** before writing source:
   `python tools\recon\toolchain_fingerprint.py --target <T>` (add
   `--ours <dll>` for an existing build). `COMPILER-MATCH` or `LIB-DIFF` is fine;
   `MISMATCH` means the installed compiler is wrong.
2. **Dump once, read offline**: `python tools\rea-dump\dump.py --provider both --only <T> --force`
   writes `ref/rea/<provider>/<T>/`. Use the dump; open REA only for a specific
   hard function.
3. **Inventory**: `python tools\recon\ref_inventory.py --target <T>`; classify
   every `unknown` body. After the catalogue exists,
   `--check-catalogue reccmp/annotations/<T>.cpp` must report no missing module body.
4. **Catalogue** `reccmp/annotations/<T>.cpp`: UTF-8, not compiled, `FUNCTION`
   for module code, `LIBRARY` for CRT/third-party, `VTABLE` for tables, and
   `SYMBOL` + the decorated name for functions. Take every address from
   `reports/inventory/<T>.json` and the module's own `.rdata`/startup - a
   catalogue copied from a sibling module carries the wrong CRT and global
   addresses and costs the `__DllMainCRTStartup@12` row ~8 points. Name the original side with
   **our PDB's name** (see folded-name gotcha below).
5. **Iterate to functional identity, not to byte identity.** build → reccmp →
   one difference at a time. The first pass over a module is finished only when
   every module body is implemented and matched (`Implemented ==
   function_count`, every reference body in the catalogue has a recompiled
   counterpart) and the remaining difference is a compiler tie-break only:
   instruction order or register choice. Check the `reccmp --verbose` diff for
   that: a reference instruction with no counterpart anywhere in our body, a
   missing handler or a missing body is unfinished work, not a residue. Byte
   identity is not the bar — VC6's scheduler and register allocator are not
   always reachable from the source without a long search.
6. **Audit for missed methods before calling the module done.** reccmp only
   compares what the catalogue names, and IDA, Ghidra and reccmp all miss
   functions, so the check is the PE structural witness:
   `python tools\recon\blindspots.py --module <T>` for the verdict
   (`gap-unexplained: 0`, `0 strong` in the outside-IDA count) and
   `python tools\recon\structure_audit.py --module <T>` for the span list
   (JSON: `span_classes`, `structure_only_*`). Both use system Python — the
   reccmp venv has no pefile/capstone. The sweep derives function starts from
   the file alone (entry, exports, relocations, `.rdata`/`.data` pointers,
   code immediates/displacements, recursive capstone flow). Pass:
   - in the module's own code range (first module `FUNCTION` marker to the
     first `LIBRARY` marker above it, or the first `library` body in
     `reports/inventory/<T>.json`) no span of class `code` or `unclassified`
     and no `strong` structure-only start;
   - every span in that range is `padding` or `data`.
   A candidate is either a method to implement or is written into
   `notes/<target>.md` with the evidence that it is not game code.
7. **Commit** `recon(<T>): Accuracy A -> B, Progress A -> B` (or `+N matched`),
   then update only the current state in `plan.md`/`docs/INDEX.md` (replace
   stale values; never append a pass log - see Hard rules). The hook refreshes
   the reports. A module may be committed at functional identity; the target
   still counts as IN PROGRESS until reccmp closure (100.00 / 100.00).

## Hard rules

- `ref/` is the only oracle. Sibling trees (PotC 1.03 at
  `D:\sea-dogs-sources\potc_103_reconstruction`, K3/CoAS) are read-only hints;
  a form is accepted only when `ref` reproduces it.
- **MSVC6 internals** are a hint too: local non-committed clones
  `D:\msvc6-research\MSVC6-decomp` (Ghidra decompile of `cl`/`c1`/`c1xx`/`c2`)
  and `D:\msvc6-research\MSVC6-tooling` (models + `probes/*.c`/`.expect`).
  Ghidra names/types are guesses and the licenses (GPL/LGPL) mean read-only,
  never vendored; residue-to-source map in `plan.md`. Verify any hypothesis
  with the real compiler against `ref/`.
- **Done means logically identical and audited.** A module's first pass runs
  until functional identity: every reference body implemented and matched
  (`Implemented == function_count`), `datacmp` 0, `verexp` empty, both vtables
  100, and the missed-method audit clean. Accuracy 100.00% is not the bar for
  that first pass — VC6 tie-breaks (scheduling, register allocation) can cost
  points without changing behaviour, and those rows are residues recorded in
  `notes/<target>.md`. A row missing a statement, a handler or a body is not a
  residue: it is unfinished work. The target stays IN PROGRESS until reccmp
  closure.
- No byte patches. Source, project and build config only.
- Do not add `__FILE__`/`__LINE__` literals to our code: the reference has none.
  Log/string literals must match the reference bytes.
- **No cp1251 constraint.** Verified: no Cyrillic in reference code/`.rdata`;
  sources are ASCII/UTF-8. Do not reintroduce the DMC encoding guard.
- Reports are generated, never hand-edited. `reports/reccmp/` and
  `reports/inventory/` are git-ignored.
- **`plan.md` and `docs/INDEX.md` are not history logs.** Never write round
  logs, pass-by-pass narratives, commit hashes, score progressions or
  closed-target retrospectives into them. Keep only current state: goal,
  acceptance, rules, decisions, the generated work queue, the current ledger
  and pointers to open residue evidence. Round history lives in git history;
  per-target facts and residue evidence live in `notes/<target>.md`. When
  something changes, replace the stale current value/row - do not append a
  new account of what happened.
- Never run `python tools\recon\bootstrap_targets.py --force` casually: it
  rewrites `reccmp-project.yml` and both local YAMLs.

## Matching decompilation rules and style guide

Goal: clean, idiomatic C/C++ that matches the target binary 100% **and**
accurately reconstructs the original data structures and logic. A 100%
byte-match is not acceptable if it relies on unreadable hacks.

Strictly forbidden (do not use to force a match):

1. **No raw pointer arithmetic.** Never write
   `*(type*)((char*)ptr + 0x10)`. Define or update a proper struct/class with
   named fields or `unk_XX` padding fields in the appropriate header.
2. **No dummy variables or artificial volatility.** Do not declare unused
   variables (`int dummy;`), fake `volatile` qualifiers, or artificial
   `do { ... } while (0)` blocks just to shift register allocation. Fix
   register order by reordering legitimate locals or extracting meaningful
   sub-expressions.
3. **No cast chains.** Avoid stacked casts like `(u16)(s32)(u8)x`. If
   sign-extension or truncation is required, check whether the field is a
   bitfield, an enum, or a smaller integer type in the struct.
4. **No inline assembly or compiler intrinsics.** Never use `__asm`, `asm()`,
   or target intrinsics unless explicitly approved for low-level OS/hardware
   wrappers.
5. **No `goto` spaghetti.** Use standard `if`/`else`, `for`, `while`, and
   `switch`. Only use `goto` for standard C cleanup/error-exit patterns.
6. **Semantic names.** Entity names (variables, parameters, classes, structs,
   functions, methods, fields, enum values, constants) must be semantic and
   readable, describing what the entity represents or does. The only
   exceptions are `unk_*` placeholders for not-yet-understood data (as above)
   and real names recovered from the reference DLL/EXE (exports, symbols,
   RTTI, debug names).

Required workflow:

1. **Types first.** Before matching function logic, inspect all memory offsets
   accessed by the function and map them to existing structs in `include/`.
   Add unknown fields as `/* 0x14 */ s32 unk_14;` if their purpose is unclear.
2. **Check existing inlines/macros.** Search the codebase for existing helper
   functions, math macros (`MIN`, `MAX`, `CLAMP`, `ARRAY_COUNT`), or inline
   methods before writing raw equivalents.
3. **Permute cleanly.** When iterating to fix register allocation or
   instruction scheduling:
   - first, try reordering local variable declarations;
   - second, try splitting or combining intermediate expressions into
     semantically named variables;
   - third, check if an `if` condition was inverted or written as a ternary
     operator (`? :`).
4. **Stop and flag.** If a function cannot be matched without violating the
   rules above after 10 attempts, stop, leave the cleanest possible version
   (even at 95–99% match), and explain the exact compiler quirk blocking the
   100% match.

## Gotchas

- The v1 module frame is not PotC's. Modules export
  `?CreateEntity@@YAPAVEntity@@PAD@Z`; `ENGINE.exe` calls it, then
  `pE->Init(api)`. `Entity` has **9 virtual slots** and slot 0 is a regular
  virtual `Entity::Delete(dword)` with a **non-virtual destructor**; both the
  derived and base vtables share it (see `sd1_source/COMMON_H/entity.h`).
- Empty base bodies fold under `/OPT:ICF`. A reference address can render as
  `Entity::LoadState` (ret 4) or `Entity::CreateState` (ret 8) while serving
  several slots; the catalogue must use the folded name our PDB actually has.
  ICF keeps **one** public name on a folded body, and the `.obj` order decides
  which; after `TOUCH` put `CreateEntity` first the ret-8 stub kept `f4`, not
  `CreateState`. The catalogue must use that name (see `TOUCH`), not the one a
  previous build happened to keep. Do not reorder `entity.h` to force a name:
  derived overrides bind by name, so swapping the identical f4/CreateState
  slots moves `WS_VCHECK::f4` to another vtable slot.
- **The module `.cpp` definition order sets `.text` size.** The linker pulls
  CRT library members in the order the object resolves its externals, and the
  order decides inter-body `0xCC` alignment padding. Put the exported factory
  where the reference has it (`CreateEntity` first in `TOUCH`) to reproduce the
  reference `.text`; the `.text` size is not part of acceptance, but it is a
  cheap confirmation that the pull order matches.
- **Do not define a custom `DllMain`.** The reference links the CRT's default
  `DllMain` C object, which imports `DisableThreadLibraryCalls`. A custom
  `DllMain` replaces that object and loses one C Rich entry even when it makes
  the same import. `TOUCH` needed exactly this removal to match.
- The analysis build is instruction-identical but `.rdata` shifts by the debug
  directory; data markers keep the original addresses and `datacmp` pairs by
  name.
- Rich IDs: products `0x0a`/`0x0b` are the C/C++ compiler, `0x0e` is MASM 6.13,
  `0x13` is LNK 5.12 library objects, `0x04` link.exe, `0x01` unmarked. Build
  **8168** entries come from the **CRT objects** (RTM `VC98\LIB`, which no
  service pack rebuilt); build **8447** from the **module objects** (SP3 back
  end). A module with `0x0b/8447` objects of its own links the SP3 toolchain;
  `0x0b/8168` module objects mean RTM (`ENGINE`, `NAVIGATOR`, `RANSACK`). The
  PotC SP5/PP build 8047/9044 is the wrong baseline. `COMPILER-MATCH` now means
  the whole Rich set is identical, `LIB-DIFF` a leftover library object.
- `tools/recon/tests`: 694 pass, 13 skip, two `test_regress` cases need stored
  row baselines and fail until those exist. The suite is not the acceptance
  gate; reccmp is.
