# Tools — what each active tool does

> **Status: REFERENCE (2027-01-01).** The active toolset is the VC6 build,
> the pre-commit formatter and the C++ linter. Reconstruction measurement,
> annotation and reference-extraction tools were removed at the end of
> reconstruction.

## Build

| Tool | Role |
|---|---|
| `tools/recon/build.ps1 -Target <T>` | builds one target from `sd1_source/<T>/` and stages its output into `sd1_source/BUILD/game/`. |
| `tools/recon/build_all.ps1` | builds targets in order and stages the game overlay; options `-Target <list>`, `-Clean`, `-SkipExisting`. |
| `tools/recon/targets.json` | the 105-target table: kind, filename, defines, cflags, libs, ldflags and per-file `file_cflags`. |
| `tools/recon/sd1_paths.py` | Python helper for workspace paths and target lookup. |

## Pre-commit and tests

| Tool | Role |
|---|---|
| `.githooks/pre-commit` | runs the staged formatter, then `clang_tidy.py --staged --warnings-as-errors`, then `ast_grep_check.py --staged`. |
| `tools/recon/format_staged_cpp.py --staged` | formats staged C/C++ hunks under `sd1_source/` with `clang-format`; restages changed files and exits 1 so the commit pauses for review/rebuild. Resolves `SD1_CLANG_FORMAT`, `PATH`, or Visual Studio LLVM. |
| `tools/recon/tests/test_format_staged_cpp.py`, `test_clang_tidy.py`, `test_sd1_paths.py` | unit tests for the formatter, linter helper and path helpers (`python -m pytest tools\recon\tests -q`). |
| `.clang-tidy` | C++03/VC6 clang-tidy checks: analyzer, bugprone, readability, misc and performance checks; `modernize-*` and legacy-noise checks are disabled. |
| `tools/recon/clang_tidy.py --target <T>` | runs clang-tidy over the target's `.cpp` sources with `targets.json` defines and VC6/DX8 include paths; `--fix` applies fixes in place (including included headers), `--checks` overrides the check filter. Resolves `SD1_CLANG_TIDY`, `PATH`, or Visual Studio LLVM. |
| `tools/recon/clang_tidy.py --staged --warnings-as-errors` | lints staged C/C++ files under `sd1_source/` with their target defines (or common VC6 defines for `COMMON_H`) and fails the pre-commit on any warning. |
| `tools/recon/clang_tidy.py --compile-commands` | writes `sd1_source/BUILD/compile_commands.json` for all targets (or `--target` selection) for clang-tidy tooling. |
| `tools/recon/ast_grep_check.py --staged` | runs the ast-grep rules in `sgconfig.yml` on staged `sd1_source/` files with `--error`; resolves `SD1_AST_GREP`, PATH (`ast-grep`/`sg`), or `npx @ast-grep/cli` (Windows `.cmd`/`.bat` launchers run through `cmd.exe`). |
| `sgconfig.yml`, `tools/ast-grep/` | ast-grep rules and tests for structural source checks/codemods (`ast-grep test --config sgconfig.yml`, `ast-grep scan --config sgconfig.yml`); requires the `ast-grep` CLI (`npm install -g @ast-grep/cli`) or `npx`. |
| `test/unit/run_tests.ps1` | builds and runs the native VC6 C++ unit tests (`test/unit/`); covers shared token-search, cannon-bearing, message-text and R-016 pixel/font/rounding/rotate/float/timing helpers plus the ENGINE trace-buffer helpers. |
| `test/integration/run_tests.ps1` | builds the widget targets and runs the native VC6 C++ integration tests (`test/integration/`); loads the staged widget DLLs with a fake VAPI/SERVICE and checks `SET_TEXT`/`SET_STRING` bounds behavior. |
| `test/behavior/run_tests.ps1` | builds and runs native VC6 behavior-preservation tests (`test/behavior/`); exercises the AVI frame conversions, ENGINE geometry validation/animation normalization, light/specular and mesh/geometry transforms, seven font-module blend loops, screen/MENU TGA save paths and SEA camera-missing handling against the current sources. |

## Historical records

`notes/<target>.md`, `reviews/` and the reference/audit documents in `docs/`
record the completed reconstruction phase. They are documentation, not active
workflow tools.
