# AGENTS.md — Sea Dogs 1 reconstruction

Function-by-function reconstruction of the shipped Sea Dogs 1 binaries as VC6 C++.
Acceptance is **reccmp closure** per target (`Accuracy 100.00%`, `Progress 100.00%`,
`Implemented == function_count` with `--nolib`), not byte identity. 105 targets:
104 DLLs in `ref/MODULES/` plus `ref/ENGINE.exe`; `PLAYER` is the empty-target
exception closed structurally (see `plan.md` decision 11).

**Read `plan.md` before doing anything** — it is the plan of record and changes
between sessions. `docs/INDEX.md` is the map; live numbers are in
`reports/reccmp/` and `docs/INDEX.md`; per-target evidence is in `notes/<T>.md`.
Initial coverage is complete, so the **user names the module**; there are no
fixed roles and one writer owns a module. The user may also request a
cross-module refactor or fix batch (see the batch workflow below). Checkpoint
after a finished module, report measured numbers/open rows, and ask how to
continue.

Layout: `sd1_source/<T>/` (game C++; `COMMON_H/` is the v1 contract),
`reccmp/annotations/<T>.cpp` (not compiled), `notes/<T>.md`, `tools/`, `ref/`.

## Setup (local, git-ignored)

- `ref/` and `sd1_source/TOOLCHAIN/` are not committed. The baseline is VS6 SP3
  command line + RTM `VC98\LIB` + `/ML`: `C2.DLL` 12.00.**8447**, `C1`/`C1XX`
  12.00.8472, `CL.EXE` 12.00.8168, `LINK` 6.00.8447. `set SD1_TC=rtm` before
  `build.ps1` selects RTM for **ENGINE, NAVIGATOR, RANSACK**, whose module objects
  are `0x0b/8168`; all other modules carry `0x0b/8447`. Build **8168** Rich
  entries are the CRT objects (no SP rebuilt `VC98\LIB`).
- Installed layout: `sd1_source/TOOLCHAIN/vc6-sp3/VC98/BIN` holds the SP3
  `c1`/`c1xx`/`c2` (`zach2good/vc6-sp3-toolchain`), `VC98/BIN_RTM` the RTM
  triplet, and `VC98/BIN` the base tools. `setenv.cmd` sets `INCLUDE`/`LIB`.
  Rich products: `0x0a`/`0x0b` compiler, `0x0e` MASM, `0x13` linker library,
  `0x04` link.exe, `0x01` unmarked. The PotC SP5/PP build is the wrong baseline;
  the per-module `toolchain_fingerprint.py` decides (`COMPILER-MATCH` or
  `LIB-DIFF` is fine; `MISMATCH` means the wrong compiler).
- reccmp is the **patched local checkout `D:\reccmp`**. Create the venv with
  `powershell -ExecutionPolicy Bypass -File tools\reccmp\setup.ps1`; do not
  reinstall an unpatched reccmp.
- On a fresh clone: `git config core.hooksPath .githooks`. The hook runs
  `format_staged_cpp.py` (formats staged C/C++ under `sd1_source/` with
  `clang-format`; resolves `SD1_CLANG_FORMAT`, `PATH`, or Visual Studio LLVM;
  restages changes and exits 1 so the commit pauses for rebuild/re-run), then
  `annotations_lint.py`, then `precommit_reports.py` (regenerates touched
  targets' canonical `--nolib` + `_full` JSON/HTML, `reports/reccmp/index.html`,
  and `reports/toolchain.md`; without `ref/` it leaves the toolchain report
  alone).
- `reccmp-project.yml` is committed. `reccmp-build.yml` and `reccmp-user.yml`
  are local machine paths and must not be committed.

## Build and measure

Run from the repository root. `<T>` is the exact DLL stem (`TOUCH`, `sea`, `SHIP`,
`animals`) or `ENGINE` for the EXE.

```powershell
.\tools\recon\build.ps1 -Target <T>                 # accepted + analysis
.\tools\recon\build.ps1 -Target <T> -Phase analysis # analysis only
python tools\reccmp\build_debug_vc6.py --target <T> # analysis build + .text parity check
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target <T> --nolib `
    --json reports\reccmp\<T>.json --html reports\reccmp\<T>.html
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target <T> --all --verbose
.\.venv-reccmp\Scripts\python.exe tools\reccmp\update_html.py <T>
```

- `build.ps1` compiles every `.cpp` in `sd1_source/<T>/` and the target's `.rc`
  resources with includes `sd1_source/COMMON_H` and `sd1_source`, default
  `/ML /W3 /O2 /GX- /FD`, plus per-target flags/libs and per-file `file_cflags`
  overrides from `tools/recon/targets.json` (105 rows). `ENGINE`, `STATUS`, and
  `MESSAGE_TERMINAL` are the `/GX` (EH/RTTI) targets; `MESSAGE_TERMINAL` also
  overrides `/ML` with `/MT`. Accepted output is staged into the game-ready
  overlay `sd1_source/BUILD/game/`; `build_all.ps1` builds all accepted targets.
- **The analysis compile must use `/Zi`** (scripts do). Without it the VC6 PDB
  has only publics, reccmp falls back to decorated names
  (`?ProcessMessage@TOUCH@@...`) and the report is unreadable. Do not "fix" that
  by renaming markers. `build_debug_vc6.py` re-runs the analysis phase and checks
  accepted/analysis `.text` parity (`--skip-build` only checks).
- `reccmp` does not create `reports/reccmp/`; `update_html.py` and the hook do.
  Run `update_html.py` with the venv Python — system Python has no `reccmp`.
- The pre-commit hook measures the **existing analysis build**. Rebuild `<T>`
  (and run `build_debug_vc6.py`) before committing source or catalogue changes,
  or the hook writes a report for stale code.
- Use `pwsh 7` for build and measure commands, not Windows PowerShell 5.1;
  `Get-ChildItem` ordering can affect module linking.
- VC6 builds are serialized and slow. Do not run parallel builds in one tree.

## Per-module loop

1. **Fingerprint the toolchain** before writing source:
   `python tools\recon\toolchain_fingerprint.py --target <T>` (add
   `--ours <dll>` for an existing build).
2. **Dump once, read offline**: `python tools\rea-dump\dump.py --provider both --only <T> --force`
   writes `ref/rea/<provider>/<T>/`. Use the dump; open REA only for a specific
   hard function.
3. **Inventory**: `python tools\recon\ref_inventory.py --target <T>`; classify
   every `unknown` body. After the catalogue exists,
   `--check-catalogue reccmp/annotations/<T>.cpp` must report no missing module
   body.
4. **Catalogue** `reccmp/annotations/<T>.cpp`: UTF-8, not compiled, `FUNCTION`
   for module code, `LIBRARY` for CRT/third-party, `VTABLE` for tables, and
   `SYMBOL` + the decorated name for functions. Take every address from
   `reports/inventory/<T>.json` and the module's own `.rdata`/startup — a
   catalogue copied from a sibling carries wrong CRT/global addresses and costs
   the `__DllMainCRTStartup@12` row ~8 points. Name the original side with
   **our PDB's name** (see folded-name gotcha below).
5. **Iterate to functional identity, not byte identity**: build → reccmp → one
   difference at a time. The first pass is finished only when every module body
   is implemented and matched (`Implemented == function_count`, every reference
   body in the catalogue has a recompiled counterpart) and the remaining
   difference is a compiler tie-break only: instruction order or register
   choice. Check the `reccmp --verbose` diff: a reference instruction with no
   counterpart anywhere in our body, a missing handler or a missing body is
   unfinished work, not a residue. Byte identity is not the bar — VC6's
   scheduler and register allocator are not always reachable without a long
   search.
6. **Audit for missed methods before calling the module done.** reccmp only
   compares what the catalogue names, and IDA/Ghidra/reccmp all miss functions,
   so check the PE structural witness:
   `python tools\recon\blindspots.py --module <T>` for the verdict
   (`gap-unexplained: 0`, `0 strong` in the outside-IDA count) and
   `python tools\recon\structure_audit.py --module <T>` for the span list
   (JSON: `span_classes`, `structure_only_*`). Use system Python (it has
   pefile/capstone; `.venv-reccmp` does not). The sweep derives function starts
   from the file alone (entry, exports, relocations, `.rdata`/`.data` pointers,
   code immediates/displacements, recursive capstone flow). In the module's own
   code range (first module `FUNCTION` marker to the first `LIBRARY` marker
   above it, or the first `library` body in `reports/inventory/<T>.json`) pass
   requires no span of class `code` or `unclassified`, no `strong`
   structure-only start, and every span `padding` or `data`. A candidate is
   either a method to implement or is written into `notes/<T>.md` with evidence
   that it is not game code.
7. **Report and hand off.** Include the measured Accuracy/Progress numbers and
   open rows; when module state changes, update only the current values in
   `plan.md`/`docs/INDEX.md` (replace stale values; never append a pass log -
   see Hard rules). The pre-commit hook refreshes the reports on commit. Commit
   only on an explicit user command, leave edits unstaged until the user stages
   them, and push only on a separate explicit command. A module may be committed
   at functional identity, but the target stays IN PROGRESS until reccmp
   closure; `PLAYER` closes structurally.

For a batch of related fixes: implement the batch, then build the affected and
dependent modules sequentially with `pwsh 7` (not Windows PowerShell 5.1;
`Get-ChildItem` ordering affects linking), run `reccmp --nolib` on every
touched/dependent target, get an independent review, fix findings and report to
the user for checking. Commit only on an explicit user command; push only on a
separate explicit command.

## Hard rules

- `ref/` is the only oracle. Sibling trees are a read-only hint library and
  the **only** permitted sibling tree is PotC 1.03 at
  `D:\sea-dogs-sources\potc_103_reconstruction`. Searching any other engine
  version is **forbidden**: all other versions are much later and contain no
  answer. A form is accepted only when `ref` reproduces it.
- **MSVC6 internals** are hints too: local non-committed clones
  `D:\msvc6-research\MSVC6-decomp` (Ghidra decompile of `cl`/`c1`/`c1xx`/`c2`)
  and `D:\msvc6-research\MSVC6-tooling` (models + `probes/*.c`/`.expect`).
  Ghidra names/types are guesses and the licenses (GPL/LGPL) mean read-only,
  never vendored; residue-to-source map in `plan.md`. Verify any hypothesis
  with the real compiler against `ref/`.
- **Done means logically identical and audited.** First pass = functional
  identity (`Implemented == function_count`), `datacmp` 0, `verexp` empty, all
  catalogued vtables match (`reccmp-vtable`), missed-method audit clean.
  Accuracy 100.00% is closure — VC6
  tie-breaks (scheduling, register allocation) can cost points without changing
  behaviour and are residues in `notes/<T>.md`. A row missing a statement, a
  handler or a body is unfinished work, not a residue. Reports/current headers
  win over stale prose or tool docstrings.
- **Self-documenting code only.** Do not write comments in C/C++ game source
  (`sd1_source/`, including `COMMON_H`): names, types and structure must carry
  the meaning; no explanatory comments, offset/ref notes, or commented-out
  code. The only exception is `reccmp/annotations/`, where
  `FUNCTION`/`LIBRARY`/`STUB`/`GLOBAL`/`STRING`/`VTABLE`/`LINE` marker
  comments are required catalogue metadata and must be kept.
- No byte patches. Source, project and build config only.
- Do not add `__FILE__`/`__LINE__` literals to our code: the reference has none.
  Log/string literals must match the reference bytes.
- **Record bugs found in the original engine.** When reconstruction proves a
  genuine bug, undefined behaviour or accidental defect in the shipped code
  (`ref/` or a reproduced original-game symptom), append a factual entry to
  `docs/original-engine-bugs.md` (module, function/address, source path,
  evidence, effect, whether our source preserves or works around it). Keep this
  separate from reconstruction mistakes; do not list a mismatch that was our
  error unless the reference really has the defect. Matching `ref/` still wins
  by default, so preserve the original behaviour unless the user asks for a fix.
- **No cp1251 constraint.** Verified: no Cyrillic in reference code/`.rdata`;
  sources are ASCII/UTF-8. Do not reintroduce a cp1251 encoding guard.
- **Do not touch the git index.** The user may stage reviewed files as a
  progress marker. Without explicit user direction do not run `git add`,
  `git reset`, `git restore --staged`, `git checkout` or `git stash`, and do
  not otherwise change or clear the index/staging. Leave new edits unstaged
  until the user stages them.
- **Preserve file state and line endings.** Keep each file's line endings
  (C/C++ sources use CRLF) and do not overwrite or revert existing edits from
  the user or other executors.
- Reports are generated, never hand-edited. `reports/reccmp/` and
  `reports/inventory/` are git-ignored.
- **`plan.md` and `docs/INDEX.md` are not history logs.** Never write round
  logs, pass-by-pass narratives, commit hashes, score progressions or
  closed-target retrospectives into them. Keep only current state: goal,
  acceptance, rules, decisions, the generated work queue, the current ledger
  and pointers to open residue evidence. Round history lives in git history;
  per-target facts and residue evidence live in `notes/<T>.md`. When something
  changes, replace the stale current value/row.
- Never run `python tools\recon\bootstrap_targets.py --force` casually: it
  rewrites `reccmp-project.yml` and both local YAMLs.

## Matching decompilation rules and style guide

Goal: clean, idiomatic C/C++ that matches the target binary 100% **and**
accurately reconstructs the original data structures and logic. A 100%
byte-match is not acceptable if it relies on unreadable hacks.

Treat the original developers' PotC 1.03 code
(`D:\sea-dogs-sources\potc_103_reconstruction`, read-only) as the style
reference and `ref/` as the oracle. Remove reconstruction artifacts (partial/view
structs, union/raw-view aliases, duplicate type mirrors), but keep natural
variant/bitfield unions proven by the headers/`ref/` (e.g. `CVECTOR`, packed
bitfield views).

Semantically correct names and types outrank reccmp points. If a correct change
lowers a row, do not restore a semantically wrong form; try another semantically
correct source shape using `ref` asm/pseudocode and the read-only MSVC6
decomp/tooling (`D:\msvc6-research\MSVC6-decomp`,
`D:\msvc6-research\MSVC6-tooling`), then verify with the real compiler. Keep an
older form only if it is semantically correct and closer to `ref`; preserve
original-engine bugs per user decision and record them in
`docs/original-engine-bugs.md` (see Hard rules).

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
   wrappers or for a reference-matching exception. Approved exceptions:
   `CORE_ACTION::LoadAction` (`sd1_source/CORE/a_action.cpp`) keeps the 8-bit
   byte-rotate `__asm` block because the reference uses `mov ah,[esi]; mov
   cl,rotate; ror ah,cl; mov [esi],ah` and VC6 C shifts / 32-bit `_rotl`/`_rotr`
   cannot reproduce it (probe evidence in `notes/core.md`); and the following
   reference-matching pixel/conversion `__asm` blocks are **user-approved
   2026-12-25**: `TWN_FONT::BlendSurfaces` (`sd1_source/TOWN/f_font.cpp`),
   `MenuFont::BlendSurfaces` (`sd1_source/MENU/font_text.cpp`),
   `SaveSurfaceAsTga` (`sd1_source/MENU/ui_helpers.cpp`), and
   `INTRO_FONT::BlendSurfaces` (`sd1_source/INTRODUCTION/g_font.cpp`) — the
   reference bodies are hand-written assembly that VC6 C cannot reproduce
   (`notes/town.md`, `notes/menu.md`, `notes/introduction.md`). Also
   **user-approved 2026-12-25** from the same compiler-source recognition
   pass: `STATUS_FONT::BlendSurfaces` (`sd1_source/STATUS/u_font.cpp`),
   `RansackFont::BlendSurfaces` (`sd1_source/RANSACK/f_font.cpp`),
   `MAP_FONT::BlendSurfaces` (`sd1_source/MAP/4_font.cpp`), `INTRO_FONT`
   `BlendSurfaces` in `INTRODUCTION_NEW` (`sd1_source/INTRODUCTION_NEW/g_font.cpp`)
   and `VIDEO_AVI::Frame` (`sd1_source/VideoCamera/d_avi.cpp`). Also
   **user-approved 2026-12-26** from the full divergence audit:
   `ENGINE_2D_API::SaveScreenTga` (`sd1_source/ENGINE/g06_api2.cpp`),
   `TakeScreenshot` (`sd1_source/ENGINE/g03_texture.cpp`), the `rdtsc` timing
   asm in `MenuEntity::Realize` (`sd1_source/MENU/entity.cpp`),
   `RansackEntity::Realize` (`sd1_source/RANSACK/i_entity.cpp`),
   `TOWN::Realize` (`sd1_source/TOWN/TOWN.cpp`), `SEA::Realize`
   (`sd1_source/sea/SEA.cpp`), `LAYER::ExecuteNormal`
   (`sd1_source/ENGINE/g09_layer.cpp`), `SERVER::Realize_Layers`
   (`sd1_source/ENGINE/g02_server.cpp`), and the `fninit` in
   `VideoCamera::Execute` (`sd1_source/VideoCamera/b_camera.cpp`), and the
   `int 3` mesh-count guard in `GEOMETRY::LoadFile`
   (`sd1_source/ENGINE/g05_geom.cpp`, approved 2026-12-26, `notes/engine.md`).
   Also **user-approved 2026-12-27** for `ENGINE::RenderGeometry`
   (`sd1_source/ENGINE/g11_skin.cpp`) only: the reference body contains the
   `fnstcw`/`and 0FCFFh`/`fldcw` ... `or 300h`/`fldcw` FPU-precision block and
   the hand-written x87 transform loop with `fistp dword ptr [alphaIndex]`
   (compiler-source evidence in `notes/ENGINE.md`); that approval covers
   `RenderGeometry` alone. Also **user-approved 2026-12-27** ("Одобряю все 4
   кандидата, включая BuildStrip") for these four functions and only these:
   `ENGINE_3D_RENDERER::DrawMesh` (`0x41d5a0`,
   `sd1_source/ENGINE/g12_math.cpp`) — the `fnstcw`/`and 0FCFFh`/`fldcw` ...
   `or 300h`/`fldcw` FPU-precision block and `fistp dword`;
   `ENGINE_LIGHT_ITEM::ApplySpecular` (`0x417040`,
   `sd1_source/ENGINE/g10_light.cpp`) — six 32-bit `fistp dword` colour
   conversions (FTOL-like); `ENGINE::BlendRawSprite` (`0x40b940`,
   `sd1_source/ENGINE/g04_render.cpp`) — three 32-bit `fistp dword` in the
   RGB565 packing loop; and `WaterTrail::BuildStrip` (`0x10002130`,
   `sd1_source/WaterTrail/c_points.cpp`) — the `int 3` debug trap. Evidence:
   `ref/rea/ida/<T>/asm/<addr>.asm` (`41D5A0.asm`, `417040.asm`,
   `40B940.asm`, `10002130.asm`). This approval covers only those four
   functions plus the earlier approvals listed above, not any other function.
   **Recognising reference inline asm (MSVC6):** prove the reference source
   contained an asm block before writing one. Evidence from the decompiled
   compiler (`D:\msvc6-research\MSVC6-decomp`):
   - `c2/ilread/il_read_tree.c:755-772` (and `il_read_tree_case_42.c:827-850`)
     sets `fn->flags |= 1` when it reads IL record `0x19`, the start of an
     inline-asm block; this is the only place bit `0x1` is set in `c2`.
     `c2/emit/emit_function.c:38-40` then calls
     `emit_expand_inline_asm_blocks`, and `c2/ilread/inasm_read_instruction.c`
     decodes the raw instruction bytes, bypassing C lowering.
   - `c2/regalloc/choose_frame_pointer_mode.c:24-32` omits the frame pointer
     for `/Oy` only when `(fn->flags & 0xc1) == 0`. An `__asm` block therefore
     forces an EBP frame (`push ebp; mov ebp,esp; sub esp,...`) even in a
     `/Oy` module: the function has that frame while ordinary C siblings in
     the same module do not, and its body has no SEH (`fsym->attrs & 0x1000`),
     C++ EH (`fn->flags & 0x10000`) or other reason for a frame. A frame alone
     is a hint, not proof (`#pragma optimize("y", off)` or aligned locals can
     also keep it).
   - Instruction fingerprints VC6 C lowering does not produce: 16-bit
     operations on a compare byte (`setz cl; neg cx`), partial-register moves
     (`mov ch,al`, `mov [edi+1],bh`, `ah`), 8-bit rotates (`ror ah,cl`),
     `push/pop` of esi/edi inside a loop (once per row), and `movzx` plus a
     callee-saved reload (`mov ebx,[ebp-18]`) around a bare block. `setz cl`
     alone is not proof: `c2/lower/lower_select_setcc.c` can write a `setcc`
     result to a low byte.
   Record the body forms from `ref/rea/ida/<T>/asm/*.asm` and the compiler
   evidence in `notes/<T>.md`; without user approval keep clean C and document
   the residue instead of adding asm. If the same fingerprint appears in
   another function, ask the user before adding its asm block.
5. **No `goto` spaghetti.** Use standard `if`/`else`, `for`, `while`, and
   `switch`. Only use `goto` for standard C cleanup/error-exit patterns.
6. **Semantic names.** Entity names (variables, parameters, classes, structs,
   functions, methods, fields, enum values, constants) must be semantic and
   readable. Exceptions: `unk_*` placeholders for not-yet-understood data and
   real names recovered from the reference DLL/EXE (exports, symbols, RTTI,
   debug names).
7. **No array byte-walking.** Use typed arrays, indexing, pointer-to-array and
   named array extents instead of `base + i * 0x20`. Declare fixed-size arrays
   with semantic capacity constants (`char m_files[MENU_FILE_CAPACITY];`,
   `char m_values[FIELD_COUNT][FIELD_TEXT_CAPACITY];`) and use the same
   constant for loop bounds, clamps and logical limits. Prefer explicit forms
   such as `char names[GOODS_COUNT][GOODS_NAME_CAPACITY]` with
   `char (*p)[GOODS_NAME_CAPACITY]` and `p[i]`; do not hide the array shape
   behind a typedef or add dummy variables, raw pointer arithmetic, asm or
   comments to force a match.
8. **No magic numbers for sizes/strides/offsets.** Do not hard-code literal
   byte sizes, element strides, offsets, or limits where `sizeof`, typed
   indexing/pointer-to-array, or semantic constants express the meaning. Use
   `sizeof(x)` for memset/memcpy/allocation, file I/O and field/object sizes.
   A fixed-size array's extent is a named capacity constant, not a bare
   literal and not a `(int)(sizeof(array)/sizeof(array[0]))` expression:
   write `count < MENU_FILE_CAPACITY`, not `count < 256` or
   `count < (int)(sizeof(m_files) / sizeof(m_files[0]))`. Reserve
   `sizeof(array)/sizeof(array[0])` (or a local `ARRAY_COUNT` helper) for
   generic code that operates on an array of unknown extent; do not use it as
   a substitute for naming a domain capacity. Use typed indexing instead of
   `base + i * 0x20`/`+= 0x20`. Literal numbers remain appropriate only when
   the number is the file-format/protocol/bitmask/API specification (format
   tags, header fields, message codes, external API flags) or an intentionally
   preserved original-engine bug — not for fixed array dimensions. Capacity
   constants are UPPER_SNAKE_CASE domain names placed with their owner/table
   (`enum`/`static const int` in module-local headers, `#define` in shared
   `COMMON_H` headers where VC6 codegen/name-hash tie-breaks require it),
   never new global objects; preserve array dimensions and layout exactly.
   Write capacity/count constants and fixed-array extents in decimal
   (`#define MENU_FILE_CAPACITY 256`, not `0x100`); keep hexadecimal for masks,
   flags, protocol/API/file-format values and offsets. String data objects
   initialized with a string literal use an inferred extent
   (`char name[] = "...";`, `extern char name[];`); do not hard-code the
   literal's byte count as a numeric extent or capacity constant.

Required workflow:

1. **Types first.** Inspect all memory offsets accessed by the function and
   map them to existing structs/classes in `sd1_source/COMMON_H/` and local
   headers. Add unknown fields as `s32 unk_14;` if unclear.
2. **Check existing inlines/macros.** Search for existing helpers, math macros
   (`MIN`, `MAX`, `CLAMP`, `ARRAY_COUNT`), or inline methods before writing raw
   equivalents.
3. **Permute cleanly.** To fix register allocation/scheduling: first reorder
   local declarations; second split/combine intermediate expressions into
   semantically named variables; third check inverted `if` or `? :`.
4. **Stop and flag.** If a function cannot be matched without violating these
   rules after 10 attempts, stop, leave the cleanest version (even at 95–99%
   match), and explain the exact compiler quirk blocking 100%.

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
  - `docs`: documentation only (`plan.md`, `docs/INDEX.md`, `notes/`, `AGENTS.md`)
  - `feat`: reconstruction progress or new functionality
  - `fix`: correctness and matching fixes
  - `perf`: performance-only changes
  - `refactor`: changes that neither fix a bug nor add a feature (naming,
    typing, formatting)
  - `test`: tests, probes and verification scripts
  - Do not use ad-hoc types such as `recon`, `style`, `tools`, `probe`, `wip`
    or `git`; historical commits were normalized to this list.
- **Scope**: target stem (`TOUCH`, `MAP`, `ENGINE`), `COMMON_H`, or an area
  (`recon`, `reccmp`, `dtor`); omit it for repo-wide changes. Reconstruction
  commits use the target stem: `feat(TOUCH): ...` / `fix(TOUCH): ...`.
- **Summary**: imperative, present tense; lowercase first letter (preserve the
  exact spelling of a leading code identifier such as `ProcessMessage` or
  `ITEM::Realize`); no period at the end. Keep it succinct.
- **Body** is mandatory for every type except `docs`; separate it with a blank
  line, write at least 20 characters in imperative present tense, and explain
  the motivation/impact (what changed and why; measured Accuracy/Progress
  numbers belong here or in the summary).
- **Footer** is optional; use `BREAKING CHANGE: ...`, `DEPRECATED: ...`, or
  issue references (`Fixes #123`, `Closes #123`).
- **Reverts** begin with `revert: ` followed by the reverted commit's header;
  the body contains `This reverts commit <SHA>` and a reason.

Example:

```
feat(TOUCH): match ProcessMessage

Implement the v1 message header and slot 5 dispatch so the target
closes at Accuracy 100.00% and Progress 100.00%.
```

## Gotchas

- The v1 module frame is not PotC's. Modules export
  `?CreateEntity@@YAPAVEntity@@PAD@Z`; `ENGINE.exe` calls it, then
  `pE->Init(api)`. `Entity` has **9 virtual slots** in `COMMON_H/entity.h`:
  slot 0 is a **virtual destructor** (`virtual ~Entity()`, VC6 scalar deleting
  destructor `??_GEntity...`), then `Init`, `f2`, `Execute`, `Realize`, the two
  `ProcessMessage` overloads (pointer-first declaration gives slot 5 = three
  dwords, slot 6 = `LPBYTE`), `LoadState`, `CreateState`. Do not model slot 0 as
  `Delete`/non-virtual destructor, and do not reorder `entity.h`: derived
  overrides bind by name and vtables shift (e.g. `WS_VCHECK::f4`).
- Empty base bodies fold under `/OPT:ICF`. A reference address can render as
  `Entity::LoadState` (ret 4) or `Entity::CreateState` (ret 8) while serving
  several slots; ICF keeps one public name and `.obj`/definition order decides
  which. The catalogue must use the folded name **our PDB actually has** (many
  catalogues legitimately use `?LoadState@Entity@@UAEKK@Z` or
  `?CreateState@Entity@@UAEKKK@Z`), not a name from another build/module.
- **The module `.cpp` definition order sets `.text` size.** The linker pulls
  CRT library members in the order the object resolves its externals, and that
  decides inter-body `0xCC` padding. Put the exported factory where the
  reference has it (`CreateEntity` first in `TOUCH`) to reproduce the reference
  `.text` (not acceptance, but a cheap confirmation the pull order matches).
- **Do not define a custom `DllMain` unless the reference has one.** Most
  modules link the CRT's default `DllMain` C object, which imports
  `DisableThreadLibraryCalls`; a custom `DllMain` replaces that object and
  loses one C Rich entry even when it makes the same import. `CinemaSun` and
  `DemoLogic` are the exceptions whose reference links a module-defined
  `_DllMain@12` (`notes/cinemasun.md`, `notes/demologic.md`).
- The analysis build is instruction-identical but `.rdata` shifts by the debug
  directory; data markers keep original addresses and `datacmp` pairs by name.
- `python -m pytest tools\recon\tests -q` is not the acceptance gate; it runs
  the tooling unit tests. reccmp is the gate.
