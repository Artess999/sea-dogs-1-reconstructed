# AGENTS.md — Sea Dogs 1 development

Development of the reconstructed Sea Dogs 1 engine and game modules as VC6 C++.
The project is in **develop**: improving, fixing and extending the engine.
Acceptance is a clean build of the affected targets plus working behaviour and intact stock game data.

## Goal and acceptance

`sd1_source` is the VC6 C++ source of Sea Dogs 1: 104 DLL modules and
`ENGINE.exe`. A development change is accepted when:

- every affected target builds with `tools/recon/build.ps1` (and
  `build_all.ps1` for the full set) without errors;
- the change is exercised in the game or by the relevant verification for the
  touched subsystem;
- the change is checked against the real shipped game data (assets, IDF/INI
  files, maps, textures, saves, etc.) and does not reject, truncate or alter
  valid stock data;
- the code follows the style rules below and keeps semantic naming;
- documentation is updated when behaviour, layout or build configuration
  changes.

`ref/` and the historical reconstruction notes are reference material, not a
build gate.

## Where things live

| Question | Document |
|---|---|
| Which document is authoritative? | `docs/INDEX.md` |
| What does a tool do? | `docs/TOOLS.md` |
| Which exceptions and source shapes did the user approve to keep? | `docs/approved-exceptions.md` |
| What is known about original engine bugs? | `docs/original-engine-bugs.md` |
| Value and sentinel conventions | `docs/value-conventions.md` |
| Historical reconstruction evidence | `notes/<target>.md`, `reviews/`, audit docs in `docs/` |

Layout: `sd1_source/<T>/` (game C++ for each target; `COMMON_H/` is the shared
engine contract), `tools/recon/` (build and formatter tools), `docs/`
(conventions and historical audits), `notes/` + `reviews/` (historical
reconstruction evidence), `ref/` (local original binaries, git-ignored).

## Current state

- All 105 targets are implemented in `sd1_source/<T>/` and build with the VC6
  toolchain; `build_all.ps1` stages the playable overlay in
  `sd1_source/BUILD/game/`.
- `COMMON_H/` is the shared engine/module contract.

## Setup (local, git-ignored)

- `ref/` and `sd1_source/TOOLCHAIN/` are not committed. The baseline is VS6 SP3
  command line (`C2` 12.00.8447, `CL` 12.00.8168, `LINK` 6.00.8447) + RTM
  `VC98\LIB` + `/ML`. `set SD1_TC=rtm` selects the RTM back end for **ENGINE,
  NAVIGATOR, RANSACK**.
- Installed layout: `sd1_source/TOOLCHAIN/vc6-sp3/VC98/BIN` holds the SP3
  `c1`/`c1xx`/`c2` (`zach2good/vc6-sp3-toolchain`), `VC98/BIN_RTM` the RTM
  triplet, and `VC98/BIN` the base tools. `setenv.cmd` sets `INCLUDE`/`LIB`.
- DirectX 8.1b headers and import libs live in `sd1_source/TOOLCHAIN/DX81SDK/`.
  See `README.md` for download and setup details.
- On a fresh clone: `git config core.hooksPath .githooks`. The hook runs
  `tools/recon/format_staged_cpp.py` (formats staged C/C++ under `sd1_source/`
  with `clang-format`; resolves `SD1_CLANG_FORMAT`, `PATH`, or Visual Studio
  LLVM; restages changes and exits 1 so the commit pauses for review/rebuild),
  then `tools/recon/clang_tidy.py --staged --warnings-as-errors` and
  `tools/recon/ast_grep_check.py --staged`. Set `SD1_PYTHON` if the default
  `python` is not the desired interpreter.

## Build

Run from the repository root. `<T>` is the exact DLL stem (`TOUCH`, `sea`,
`SHIP`, `animals`) or `ENGINE` for the EXE.

```powershell
.\tools\recon\build.ps1 -Target <T>            # one target -> overlay
.\tools\recon\build_all.ps1                    # every target -> overlay
.\tools\recon\build_all.ps1 -Target TOUCH,SHIP # selected targets
```

- `build.ps1` compiles every `.cpp` in `sd1_source/<T>/` and the target's `.rc`
  resources with includes `sd1_source/COMMON_H` and `sd1_source`, default
  `/ML /W3 /O2 /GX- /FD`, plus per-target flags/libs and per-file `file_cflags`
  overrides from `tools/recon/targets.json` (105 rows). `ENGINE`, `STATUS`, and
  `MESSAGE_TERMINAL` are the `/GX` (EH/RTTI) targets; `MESSAGE_TERMINAL` also
  overrides `/ML` with `/MT`. Accepted output is staged into
  `sd1_source/BUILD/game/` (`ENGINE.exe` and `MODULES/*.dll`); `build_all.ps1`
  builds all targets by default.
- Use `pwsh 7` for build commands, not Windows PowerShell 5.1;
  `Get-ChildItem` ordering can affect module linking.
- VC6 builds are serialized and slow. Do not run parallel builds in one tree.
- `build_all.ps1 -Clean` removes the staged overlay before building;
  `-SkipExisting` skips targets whose accepted DLL and staged copy exist.

## Development workflow

The **user names the task** (feature, fix or module); there are no fixed roles
and one writer owns a module at a time.

1. **Understand the task and types first.** Inspect the affected module(s),
   shared interfaces in `sd1_source/COMMON_H/` and existing helpers/macros
   before writing code. Map memory/layout concerns to real structs/classes.
2. **Implement cleanly** following the style rules below. Prefer changing
   source and build configuration only.
3. **Build the affected targets** sequentially with `pwsh 7` and
   `tools/recon/build.ps1` (plus dependent modules when a shared interface
   changed). Use `build_all.ps1` when the change spans many targets. Report the
   build result for every affected target.
4. **Verify behaviour** in the game overlay for runtime/gameplay changes and
   report what was tested and any open issues. For refactoring, bug fixes and
   new features that touch parsing, validation, loaders, paths, file/asset/save
   formats or shared structures, also verify the change against real stock game
   data and use realistic stock data shapes in tests (see **Rules**). For a
   batch of related fixes, get an independent review, fix findings and report to
   the user for checking.
5. **Update documentation** when behaviour, architecture, build flags or
   documented original-engine bug status changes. Record genuine original
   engine bugs or their fixes in `docs/original-engine-bugs.md`.
6. **Commit only on an explicit user command**; stage nothing yourself unless
   the user asks. Leave edits unstaged until the user stages them. Push only on
   a separate explicit command. Use Angular commit conventions below.

## Rules

- **The user picks the task.** Preserve original behaviour by default unless
  the task asks for a change.
- **Build before claiming done.** Use `pwsh 7` and `tools/recon/build.ps1`
  (serialized; never parallel VC6 builds in one tree). Report the build
  result for every affected target.
- **Source and build config only.** No byte patches to binaries.
- **Test before refactoring.** Before refactoring a function, write tests that
  capture its current behavior. The tests must pass on the existing code and
  stay green after the refactor. This does not apply to fixing a bug: a bug fix
  is tested against the corrected behavior, not the defective one.
- **Check real game data.** Refactoring, bug fixes and new features that touch
  parsing, validation, loaders, paths, file/asset/save formats or shared
  structures must be verified against the real shipped game data in the
  installed game's `RESOURCE` tree (`C:\Program Files (x86)\1C\Sea Dogs`,
  e.g. `RESOURCE\DGLMAPS\*.dlt`, `RESOURCE\WORLDS\*.idf`, `RESOURCE\TEXTURES`,
  `RESOURCE\SAVES`) and/or `ref/`, in addition to tests. Tests and mocks must
  model realistic stock data shapes (for example `.dlt` mip-chain size and
  `mipCount`, exact-capacity `nations.idf`); passing synthetic unit tests alone
  is not enough. A change that rejects, truncates or silently changes valid
  stock data is a regression even when tests pass.
- **Self-documenting code only.** Do not write comments in C/C++ game source
  (`sd1_source/`, including `COMMON_H`): names, types and structure must carry
  the meaning; no explanatory comments, offset/ref notes, or commented-out
  code.
- **Record original-engine bugs.** `docs/original-engine-bugs.md` lists known
  defects of the shipped engine; append factual entries when new ones are
  proven and update the status when one is fixed in develop. Separate original
  defects from reconstruction mistakes.
- **Do not touch the git index.** The user may stage reviewed files as a
  progress marker. Without explicit user direction do not run `git add`,
  `git reset`, `git restore --staged`, `git checkout` or `git stash`, and do
  not otherwise change or clear the index/staging. Leave new edits unstaged
  until the user stages them.
- **Preserve file state and line endings.** Keep each file's line endings
  (C/C++ sources use CRLF) and do not overwrite or revert existing edits from
  the user or other executors.
- **Documentation is current state, not history.** Never write round logs,
  pass-by-pass narratives, commit hashes or closed-target retrospectives
  into `AGENTS.md` or `docs/INDEX.md`. Keep only current state: goal,
  acceptance, rules, decisions and pointers. History lives in git;
  historical reconstruction evidence lives in `notes/` and `reviews/`.

## Style guide

Goal: clean, idiomatic C/C++ that accurately expresses the engine's data
structures and behaviour. `ref/` and the original PotC 1.03 code
(`D:\sea-dogs-sources\potc_103_reconstruction`, read-only) are optional
reference material; `sd1_source/` is the working codebase and must remain
readable.

1. **Types first.** Map every field/offset to existing structs/classes in
   `sd1_source/COMMON_H/` and local headers. Add named fields; use `unk_XX`
   placeholder fields only for not-yet-understood data.
2. **Check existing inlines/macros.** Search for existing helpers, math macros
   (`MIN`, `MAX`, `CLAMP`, `ARRAY_COUNT`), or inline methods before writing raw
   equivalents.
3. **No raw pointer arithmetic.** Never write `*(type*)((char*)ptr + 0x10)`.
   Define or update a proper struct/class with named fields or `unk_XX`
   padding fields in the appropriate header.
4. **No dummy variables or artificial volatility.** Do not declare unused
   variables, fake `volatile` qualifiers, or artificial `do { ... } while (0)`
   blocks. Reorder legitimate locals or extract meaningful sub-expressions
   instead.
5. **No cast chains.** Avoid stacked casts like `(u16)(s32)(u8)x`. Use a
   bitfield, enum or smaller integer field where sign-extension or truncation
   is needed.
6. **No inline assembly or compiler intrinsics** without user approval.
   Existing inline asm blocks stay unless the task intentionally replaces
   them.
7. **No `goto` spaghetti.** Use standard `if`/`else`, `for`, `while`, and
   `switch`. Only use `goto` for standard C cleanup/error-exit patterns.
8. **Semantic names.** Entity names (variables, parameters, classes, structs,
   functions, methods, fields, enum values, constants) must be semantic and
   readable. Exceptions: `unk_*` placeholders and real names recovered from the
   reference DLL/EXE (exports, symbols, RTTI, debug names).
9. **No array byte-walking.** Use typed arrays, indexing, pointer-to-array and
   named array extents instead of `base + i * 0x20`. Declare fixed-size arrays
   with semantic capacity constants and use the same constant for loop bounds,
   clamps and logical limits. Prefer explicit forms such as
   `char names[GOODS_COUNT][GOODS_NAME_CAPACITY]` with
   `char (*p)[GOODS_NAME_CAPACITY]` and `p[i]`; do not hide the array shape
   behind a typedef.
10. **No magic numbers for sizes/strides/offsets.** Do not hard-code literal
    byte sizes, element strides, offsets, or limits where `sizeof`, typed
    indexing/pointer-to-array, or semantic constants express the meaning. Use
    `sizeof(x)` for memset/memcpy/allocation, file I/O and field/object sizes.
    A fixed-size array's extent is a named capacity constant, not a bare
    literal and not `(int)(sizeof(array)/sizeof(array[0]))`: write
    `count < MENU_FILE_CAPACITY`. Reserve `sizeof(array)/sizeof(array[0])`
    (or a local `ARRAY_COUNT` helper) for generic code on an array of unknown
    extent. Capacity constants are UPPER_SNAKE_CASE domain names placed with
    their owner/table (`enum`/`static const int` in module-local headers,
    `#define` in shared `COMMON_H` headers where needed), never new global
    objects; preserve array dimensions and layout. Write capacity/count
    constants and fixed-array extents in decimal (`#define MENU_FILE_CAPACITY
    256`, not `0x100`); keep hexadecimal for masks, flags, protocol/API/file-
    format values and offsets. String data objects initialized with a string
    literal use an inferred extent (`char name[] = "...";`,
    `extern char name[];`); do not hard-code the literal's byte count.

## Decisions

1. **Toolchain:** VS6 SP3 command line + RTM `VC98\LIB` + `/ML`; `ENGINE`,
   `NAVIGATOR` and `RANSACK` use the RTM back end (`SD1_TC=rtm`). DirectX 8.1b
   headers/libs provide the legacy DirectX API. Per-target flags and libraries
   live in `tools/recon/targets.json`.
2. **Conditional `/GX`:** `ENGINE`, `STATUS` and `MESSAGE_TERMINAL` build with
   `/GX`; `MESSAGE_TERMINAL` also uses `/MT`. All other targets keep `/GX-`.
3. **Game-ready overlay:** accepted outputs are staged into
   `sd1_source/BUILD/game/ENGINE.exe` and `sd1_source/BUILD/game/MODULES/*.dll`.
4. **Module ABI:** modules export `CreateEntity`, and `Entity` keeps the 9-slot
   v1 virtual layout (virtual destructor first). Do not reorder it without a
   deliberate ABI change.

## Commit messages

Use the Angular commit message convention
(<https://github.com/angular/angular/blob/main/contributing-docs/commit-message-guidelines.md>).

Each commit message has a header, body, and optional footer:

```
<type>(<scope>): <short summary>

<body>

<footer>
```

- **Header** is mandatory: `<type>(<scope>): <short summary>`; scope is
  optional.
- **Type** must be one of `build`, `ci`, `docs`, `feat`, `fix`, `perf`,
  `refactor`, `test`. Revert commits use `revert: <reverted header>` (see
  below). Merge commits are exempt from the type list and keep
  `merge: integrate <branch>`.
  - `build`: build scripts, toolchain/config, tooling, external dependencies
  - `ci`: CI configuration and scripts
  - `docs`: documentation only (`AGENTS.md`, `docs/INDEX.md`, `notes/`)
  - `feat`: new functionality or engine development
  - `fix`: correctness and bug fixes
  - `perf`: performance-only changes
  - `refactor`: changes that neither fix a bug nor add a feature (naming,
    typing, formatting)
  - `test`: tests, probes and verification scripts
  - Do not use ad-hoc types such as `recon`, `style`, `tools`, `probe`, `wip`
    or `git`; historical commits were normalized to this list.
- **Scope**: target stem (`TOUCH`, `MAP`, `ENGINE`), `COMMON_H`, or an area
  (`recon`, `dtor`); omit it for repo-wide changes.
- **Summary**: imperative, present tense; lowercase first letter (preserve the
  exact spelling of a leading code identifier such as `ProcessMessage` or
  `ITEM::Realize`); no period at the end. Keep it succinct.
- **Body** is mandatory for every type except `docs`; separate it with a blank
  line, write at least 20 characters in imperative present tense, and explain
  the motivation/impact (what changed and why).
- **Footer** is optional; use `BREAKING CHANGE: ...`, `DEPRECATED: ...`, or
  issue references (`Fixes #123`, `Closes #123`).
- **Reverts** begin with `revert: ` followed by the reverted commit's header;
  the body contains `This reverts commit <SHA>` and a reason.

Example:

```
feat(ENGINE): add configurable render scale

Add a render-scale option to the 3D renderer so high-resolution displays
can trade internal resolution for frame rate.
```

## Gotchas

- The v1 module frame: modules export `?CreateEntity@@YAPAVEntity@@PAD@Z`,
  `ENGINE.exe` calls it, then `pE->Init(api)`. `Entity` has **9 virtual slots**
  in `COMMON_H/entity.h`: slot 0 is a **virtual destructor** (`virtual ~Entity()`,
  VC6 scalar deleting destructor `??_GEntity...`), then `Init`, `f2`, `Execute`,
  `Realize`, the two `ProcessMessage` overloads (pointer-first declaration gives
  slot 5 = three dwords, slot 6 = `LPBYTE`), `LoadState`, `CreateState`. Do not
  reorder `entity.h`: derived overrides bind by name and vtables shift (e.g.
  `WS_VCHECK::f4`).
- **The module `.cpp` definition order sets `.text` layout.** The linker pulls
  CRT library members in the order the object resolves its externals; keep
  the exported factory order where it is meaningful (`CreateEntity` first in
  `TOUCH`).
- **Do not define a custom `DllMain` unless a module needs one.** Most modules
  link the CRT's default `DllMain` C object; `CinemaSun` and `DemoLogic` are
  the exceptions with a module-defined `_DllMain@12` (`notes/cinemasun.md`,
  `notes/demologic.md`).
- `tools/recon/tests` contains unit tests for the formatter and path helpers;
  `python -m pytest tools\recon\tests -q` runs them. They are not a substitute
  for building the affected game targets.
