# Sea Dogs 1 reconstruction — design

Status: **ACTIVE** (2026-12-12)

## Intent

Rebuild the shipped Sea Dogs 1 binaries as C++ sources that reproduce the
original functions, measured function by function with reccmp. The tree must
build with VC6 and read like a reconstruction, not like a decompiler dump.

The reference set is everything under `ref/`: 104 DLLs in `ref/MODULES` plus
`ref/ENGINE.exe`. `ENGINE.exe` is a target in the same queue as the modules.

## Goal and acceptance

A target is closed when:

- `reccmp-reccmp --target <T> --nolib` reads `Accuracy 100.00%`,
  `Progress 100.00%`, `Implemented == function_count`;
- `reccmp-datacmp --target <T> --all --verbose` reports 0 issues;
- `reccmp-verexp` is empty (DLLs; EXE has no exports) and
  `reccmp-vtable` matches every catalogued table (documented exceptions only);
- every real reference function carries a `FUNCTION`/`LIBRARY`/`STUB` marker;
  an unmatched marker is recorded debt, never a reason to hide the row.

Byte identity, function order and `.rdata` layout are not goals. They remain
diagnostics (`binequiv`, `order`, `funcover`).

## Non-goals

- Byte-identical images and original section/layout order.
- A runnable, complete game; behavior only has to be as good as the
  reconstruction needs, while code shape must match the reference.
- Rebuilding resources (`.rsrc`, sprites, sounds) or the game's data files.
- Source-level parity with PotC, K3 or CoAS.

## Constraints learned from the reference

- **Toolchain: VC6 era.** PotC 1.03 (a sibling tree) builds with VC6 12.00.8804
  + Processor Pack, and reccmp reads its PDBs, so the toolchain and the
  measurement path are proven. SD1 may have been built with a different VC6
  service pack per module: check every module, and install the right build
  (archive.org, per `potc_103_reconstruction/BUILDING.md`) if it differs.
- **No names and no line witnesses.** The reference has no PDB, no source-path
  strings, no assert `__FILE__`/`__LINE__` literals. Therefore our sources must
  not introduce them either: no assert macros, no file/line-logging macros.
  Line numbers are irrelevant to matching here.
- **No Cyrillic in the binaries.** `SHIP`, `CORE`, `MENU` `.rdata` contain no
  Cyrillic runs; no common Russian words occur in any of the 105 images. The
  cp1251 constraint from DMC (Cyrillic comments destroyed by UTF-8 editors)
  does not apply. Sources are ASCII/UTF-8; Cyrillic comments are discouraged.
- **Module frame.** Every module exports exactly one symbol,
  `?CreateEntity@@YAPAVEntity@@...`; `ENGINE.exe` calls it, then
  `pE->Init(api)`. The module's object receives the engine interface pointer in
  `Init`. PotC's `DMAInterface`/`VMA` registry is a later generation and is not
  the SD1 frame.
- **Huge static objects.** `SHIP` allocates 0x26ea0 bytes in `CreateEntity`;
  `ENGINE.exe` has ~5.7 MB of virtual `.data`. Field/global layout is part of
  the reconstruction.
- **DirectDraw/DirectSound era.** ENGINE imports `DDRAW.dll`, `DSOUND.dll`,
  `WINMM.dll`; 195 KB of `.text`, unpacked (strings and normal sections).

## Chosen approach

**A. Fresh SD1 tree; PotC is a hint library.**

- Write a new `sd1_source` tree and a reconstructed v1 engine contract
  (`ENTITY`, `SERVICE`, `api`, `CreateEntity`, types, macros).
- For each module, seed only the forms that the SD1 binary confirms; use the
  PotC module of the same name for names, class fields and logic hints, never
  as an unverified base.
- Modules without a PotC analogue are written from the binary.

Rejected: forking PotC (different module frame, DX8, services; most SD1 modules
have no analogue, and adapting is often a rewrite), and pure from-scratch
without PotC hints (throws away useful, verifiable forms).

## Repository layout

```
D:\sea-dogs-1-reconstructed\
  ref\                        # given; git-ignored
  sd1_source\                 # the reconstruction
    COMMON_H\                 # v1 contract, types, macros
    ENGINE\                   # ENGINE.exe project
    TOUCH\  SHIP\ ...         # one directory per target
    TOOLCHAIN\                # VC6, git-ignored
    BUILD\                    # accepted/analysis builds, git-ignored
  reccmp\annotations\<T>.cpp  # hand-maintained catalogues (UTF-8)
  reccmp\data\                # optional data-source CSV
  tools\reccmp\ tools\recon\ tools\rea-dump\
  reports\reccmp\             # generated reports, git-ignored
  docs\ + plan.md
```

Target names are the DLL stems exactly as shipped (`TOUCH`, `animals`, `sea`,
`SHIP`); the EXE is target `ENGINE`.

## Engine v1 contract (first milestone)

Written from the binaries before any game module is closed:

- `ENTITY`: vtable order (from `ENGINE.exe` virtual calls and module vtables),
  `Init(void* api)`, execution/realization/message methods, ID and layer fields.
- `api`: virtual slot order inferred from `call [reg+offset]` in modules and
  checked against the implementation in `ENGINE.exe`; names and comments follow
  PotC's `VAPI` where the semantics agree.
- ID/vector/scalar types, `NEW`/`DELETE` without file/line, the module bootstrap
  and the way `ENGINE.exe` finds `CreateEntity`.
- Build flags that reproduce the compiler's choices (optimization, `/G6`,
  `/MT`, PDB generation for analysis builds).

## Tooling

- `tools/reccmp` and `tools/recon` are ported from the DMC project (proven
  loop): catalogue + analysis build + `reccmp --nolib`, the row ledger, the
  regression gate, the doctor and the docs sweep.
- reccmp is the local patched checkout `D:\reccmp` (same patches as DMC); the
  project venv is `.venv-reccmp`.
- VC6 analysis builds follow `potc_103_reconstruction/reccmp/tools/analysis_build.py`:
  compile with `/Zi`, link with `/DEBUG`, output under `BUILD/<T>/analysis`;
  accepted output links the same objects without `/DEBUG`.
- **Offline analysis base**: `tools/rea-dump` (IDA + Ghidra headless) writes
  `ref/rea/<provider>/<Target>/{procedures,asm,pseudocode,vtables,xrefs,...}`.
  Work reads that cache; REA is opened only for a function that needs it. IDA is
  the authoritative inventory, Ghidra the independent witness.
- **Coverage audit** is part of every module: the dump's inventory plus
  call-target/prologue scan and the DMC-derived `blindspots`/`marker_audit`
  checks; IDA auto-analysis missing a function is a known condition, not proof
  of absence.
- **Pre-commit hook**: `.githooks/pre-commit` runs the annotation lint and
  regenerates the reccmp JSON+HTML reports for every touched target
  (`precommit_reports.py`). The encoding check is not ported.

## Per-module procedure

1. Fingerprint the reference module's compiler/library IDs; confirm the local
   VC6 build matches, or install the matching one.
2. Dump/refresh the target in the offline base; inventory its functions; split
   CRT/`LIBRARY` from module code.
3. Name functions/classes from export names, log strings, vtables, xrefs and
   PotC analogues; write the catalogue.
4. Write the source (skeleton first, then bodies; PotC hints only when the
   binary confirms the form).
5. Build accepted + analysis, run reccmp, fix one difference at a time.
6. Audit coverage, `datacmp`, `verexp`, `vtable`.
7. Commit with the report; update `plan.md` queue/residues and `docs/INDEX.md`.

No roles: the user names the module and the work is done in this session; one
writer per module.

## Documentation

- `plan.md` — goal, acceptance, rules, current state, queue, decisions.
- `docs/INDEX.md` — the map and the current ledger.
- `docs/TOOLS.md` — what decides what.
- `docs/unmarked-debt.md` — markers without a recompiled counterpart.
- Round logs live in git history, not in `docs/`.

## Risks and early checks

| Risk | Early check |
|---|---|
| Different VC6 build per module | Rich-header fingerprint per module; trivial-DLL comparison; install from archive.org if needed |
| Wrong `api` slot order | Derive from `ENGINE.exe` implementation, confirm on the pilot; never guess |
| PotC forms do not match | Each borrowed form must be confirmed by reccmp, otherwise rewrite from the binary |
| Object/global layout | Field-by-field from disassembly; reccmp exposes offsets |
| `ENGINE.exe` scale | Skeleton needs only the contract; the full engine is a separate long target |
| IDA misses functions | Inventory + prologue/call-target scan + Ghidra crosscheck in every module |

## User decisions

- Roles and the fixed loop are dropped; the user chooses the module.
- Full byte identity is not a goal; reccmp closure is.
- Tooling is ported from DMC; `ENGINE.exe` is a target.
- The pilot is `TOUCH.dll`.
- Compiler version is re-checked per module; missing versions may be downloaded.
- cp1251 is not required (verified: no Cyrillic in the binaries).
- Offline IDA/Ghidra base is the default; REA only on demand.
- The DMC pre-commit report hook is ported.
