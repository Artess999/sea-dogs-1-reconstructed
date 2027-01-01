# Audit checklist for AGENTS.md § "Matching decompilation rules and style guide" (rules 1-8)

> **Status: REFERENCE (2027-01-01; develop addendum 2027-01-02).** Historical
> reconstruction audit of `sd1_source/` against reconstruction style rules;
> active style rules live in `AGENTS.md`. See §11 for the develop cleanup
> status; §1–§10 are historical reconstruction evidence.

## 1. What we check and with what

The goal is not byte identity at any cost, but a **semantically correct
reconstruction** that also closes in `reccmp` (see `AGENTS.md`). Rules 1-8
forbid reconstruction workarounds:

1. raw pointer arithmetic (`*(type*)((char*)ptr + N)`, `(char*)arr + ...`);
2. dummy variables / artificial `volatile` / `(void)var;` / artificial
   `do { ... } while (0)`;
3. cast chains (C-style and nested C++ casts);
4. inline assembly/intrinsics without explicit user approval;
5. `goto` spaghetti (only standard cleanup/error-exit is allowed);
6. non-semantic names (only `unk_*` placeholders and real names from `ref/` are
   allowed as exceptions);
7. array byte-walking / manual byte offsets instead of typed indexing;
8. magic numbers for sizes/strides/offsets, literal fixed-array extents,
   `sizeof(arr)/sizeof(arr[0])`, literal `memset`/`memcpy`/alloc sizes,
   literal loop/clamp bounds, constant hygiene, and the **decimal convention
   for capacity/count/size constants and array extents**.

Scanner: `tools/recon/style_rules_scan.py` is read-only, uses only the standard
library, is deterministic, and groups findings by module and rule. It is **not
an acceptance gate**: `reccmp` and structural audits remain mandatory.
Findings have these statuses:

- `candidate` - requires manual review; only this status counts for `--fail-on candidate`;
- `likely_exempt` - heuristic documented exemption (`unk_*`/`pad_*`,
  geometry/format/API/§7 KEEP, local scratch, cleanup-goto, decimal constants,
  etc.);
- `approved_exception` - explicit approval from `AGENTS.md` (currently the
  rule-4 `__asm` exception allowlist).

By default only `candidate` findings are listed; `likely_exempt` and
`approved_exception` are always counted in the summary and are listed with
`--include-exempt`. This keeps exceptions transparent without hiding real
`candidate` findings.

## 2. Running the scanner

From the repository root with system Python:

```powershell
# Entire sd1_source (BUILD/TOOLCHAIN excluded), all rules 1-8
python tools\recon\style_rules_scan.py

# One module, all rules, with exemptions in the output
python tools\recon\style_rules_scan.py --module TOUCH --include-exempt

# Several modules and specific rules
python tools\recon\style_rules_scan.py --module CORE SHIP --rule 1 --rule 8

# Machine-readable report for triage (a file is written only by --json)
python tools\recon\style_rules_scan.py --module TOUCH --format json --json "$env:TEMP\touch-style.json"

# Blocking mode for CI/local verification of one module
python tools\recon\style_rules_scan.py --module TOUCH --fail-on candidate
```

CLI options: `--module <T> ...` (repeatable, accepts multiple values and
comma-separated names, case-insensitive; `COMMON_H` and directory names under
`sd1_source/` are accepted), `--all`, `--rule <1..8> ...`, `--json <path>`,
`--format text|json`, `--include-exempt`, `--fail-on candidate`, and the
auxiliary `--root <path>` for temporary trees/tests.

Exit codes: `0` - normal scan (even when `candidate` findings exist), `1` -
only with `--fail-on candidate` and at least one `candidate`, `2` - CLI error /
unknown module / missing `sd1_source`. The scanner writes nothing to the
repository except the optional `--json` report; under `sd1_source/` it only
reads.

Example category dictionary (used in JSON/text and in the sections below):
`raw_pointer_deref_offset`, `byte_pointer_arithmetic`, `volatile_qualifier`,
`dummy_name`, `stacked_c_cast`, `inline_asm`, `intrinsic`, `goto_cleanup`,
`placeholder_name`, `single_letter_name`, `allowed_unk_placeholder`,
`indexed_numeric_stride`, `deref_offset_arithmetic`, `literal_array_extent`,
`explicit_string_literal_extent`, `local_scratch_array`, `sizeof_array_division`,
`literal_memory_size`, `literal_loop_bound_array_extent`,
`hex_capacity_constant`, `define_not_upper_snake`, `duplicate_define`,
`unused_define`, etc. The full set is in the scanner's `REASONS`/category logic
and JSON output.

## 3. Audit stages

### Stage 0. Preparation and baseline state

1. Make sure the working tree does not contain unrelated uncommitted changes
   that you do not want to mix into the audit; do not touch the index.
2. Save baseline module metrics before edits (`build.ps1 -Target <T>`,
   `reccmp --nolib`, `datacmp`, `verexp`) - if the module is already closed or
   in progress, see `notes/<T>.md` and `reports/reccmp/`.
3. When other executors work in parallel, remember that the scanner reads the
   current state of `sd1_source/`; trial-run numbers are a snapshot of the tree
   at run time, not a frozen metric.

### Stage 1. Scan

1. Run the scanner for the module (or module group) with `--json` to a
   temporary path; on the first pass `--include-exempt` is useful so both
   candidates and heuristic exemptions are visible.
2. Review the summary by rule/module and the `candidate` list.
3. Do not treat `likely_exempt` as an automatic "OK": exemptions are checked
   selectively/according to section 4, especially in new functions and headers.

### Stage 2. Per-module candidate triage

For every `candidate`:

1. Open the file/line and `ref/rea/...` (ASM/pseudocode) or `notes/<T>.md`.
2. Classify it:
   - **fix**: replace with a semantically correct form (struct field, typed
     array, named capacity constant, proper cast/type, remove dummy/volatile,
     rewrite goto);
   - **keep as an approved exception**: only if there is explicit approval in
     `AGENTS.md` (rule 4) or a confirmed original-engine bug / GOG patch
     (section 4);
   - **scanner false positive**: record the reason in the module report (and,
     if needed, improve the scanner heuristic in a separate change without
     bending the source to fit);
   - **open residue**: if the semantically correct form lowers `reccmp`,
     record the exact cause (compiler tie-break, register allocation, etc.) in
     `notes/<T>.md` according to `AGENTS.md`, without restoring an incorrect
     hack.
3. If source changed, rebuild/re-measure (stage 5) and re-run the scan until
   only explained candidates remain.

### Stage 3. Cross-module stage (COMMON_H, shared headers, extern vs definition)

This stage is performed separately after the per-module passes (or in parallel
for affected shared headers):

1. **COMMON_H and shared headers**:
   - all capacity/count/size constants and array extents use decimal; hex is
     reserved for masks/flags/protocol/API/format/offsets;
   - new capacity constants in `COMMON_H` are added as `#define` UPPER_SNAKE
     (not new global objects, not enum), unless a VC6 tie-break requires
     otherwise;
   - do not break or rewrite existing enum constants (for example,
     `NATION_COUNT`) just for style; do not introduce new capacity-type enum
     constants;
   - keep `unk_*`/`pad_*` layout fields and array dimensions without changing
     layout (§7: preserve array dimensions and layout exactly).
2. **extern vs definition**:
   - for every `extern` array, find the definition (in the same module or in
     another `.cpp`/`COMMON_H`); sizes/constants must match and be named
     (decimal for capacity);
   - verify there are no duplicate conflicting definitions with the same name
     and different sizes; if found, resolve with the module owner;
   - the scanner marks `extern` arrays with literal extents as `candidate`;
     use that to synchronize the constant name between declaration and
     definition.
3. **Shared string/data objects**:
   - string data objects initialized with a string literal use inferred `[]`
     (`char name[] = "...";` / `const char name[] = "...";`,
     `extern char name[];` / `extern const char name[];`);
   - an explicit literal `[N]` equal to literal bytes + NUL is `candidate`
     (`explicit_string_literal_extent`; recommendation: inferred `[]`);
   - oversized buffers (`N > len+1`) are `candidate`: that is capacity, so
     name it with a decimal constant or justify it as format/API.
4. **Duplicate/unused constants**:
   - `#define` duplicates within one module with different values are `candidate`;
   - unused `#define` constants in a module are `candidate` (check whether the
     constant is part of an external contract/header);
   - unused `COMMON_H` constants are `likely_exempt` (verify before removal).
5. **Approved asm exceptions**: compare the scanner allowlist with the current
   list in `AGENTS.md` (rule 4). The scanner never extends the allowlist on its
   own: a new exception exists only after explicit user approval and updates
   to `AGENTS.md`, `notes/<T>.md`, and `APPROVED_ASM` in the scanner.

### Stage 4. Constant and exception verification

1. Verify that all named capacity constants are UPPER_SNAKE and written as
   decimal values (not hex); hex is allowed only for masks/flags/protocol/API/
   format/offsets, and such names are marked `hex_constant_exempt`.
2. Verify every exception against its source:
   - string data objects - inferred `[]` for a string literal initializer; an explicit `[N]` equal to literal bytes + NUL is candidate `explicit_string_literal_extent`;
   - `unk_*`/`pad_*` - allowed placeholder/layout (not a rule 6/8 violation);
   - geometry/format/API/§7 KEEP - really geometry/format/API or a fixed layout
     from `ref/`;
   - local scratch - a local buffer, not a domain capacity;
   - approved asm - a line from `AGENTS.md` (path + function);
   - original-engine bugs - see `docs/original-engine-bugs.md` (in particular
     entries #54-#66 for arrays/buffers/limits: `SEA::GenerateCosTable` #54,
     `MAN`/`ZOMBI` #55, `WS_PROGRESS`/`WS_SLIDER` #56, `KEY_TABLE::Load` #57,
     `WATER_TRAIL_CORE::Update` #58, `ALPHABLENDER_ITEM::Remove` #59,
     `LCORE::CheckQuests` #60, string buffers #61-#62, `PLANE::Init` #63,
     `MAN`/`ZOMBI`/`TWN_FONTOMS` #64, `GAME_CANNON`/`GAME_GOODS` #65,
     `Ships.idf` #66; and any other applicable entries) - behaviour is preserved
     unless the user asked to fix it;
   - GOG patches - `docs/gog-binary-patches.md` (`CORE::UpdateLoadingScreen`
     no-CD patches; there are no other patches).
3. Make sure the exception justification is recorded in `notes/<T>.md`/the
   module report, not in a C/C++ comment (comments are forbidden in
   `sd1_source/` by the hard rules).

### Stage 5. Build, reccmp, and mandatory checks after edits

For affected modules and dependent targets (sequentially, `pwsh 7`):

```powershell
.\tools\recon\build.ps1 -Target <T>
python tools\reccmp\build_debug_vc6.py --target <T>
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target <T> --nolib `
    --json reports\reccmp\<T>.json --html reports\reccmp\<T>.html
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target <T> --all --verbose
.\.venv-reccmp\Scripts\reccmp-verexp.exe --target <T>
.\.venv-reccmp\Scripts\python.exe tools\reccmp\update_html.py <T>
python tools\reccmp\annotations_lint.py
git diff --check
```

When signatures/structs/sizes change, also run the structural audit from
`AGENTS.md` (`blindspots.py`, `structure_audit.py`) and the vtable check when
needed. Acceptance criteria: no regressions (`regress.py`, no row may drop;
`datacmp` 0; `verexp` empty; `annotations_lint` clean) and functional identity;
`Accuracy 100.00%` is closure, while a tie-break residue is recorded in
`notes/<T>.md` rather than "cured" with a forbidden hack.

## 4. Rule-by-rule review (rules 1-8)

### Rule 1. Raw pointer arithmetic

**Requirement.** Do not write `*(type*)((char*)ptr + 0x10)`, `(char*)arr + ...`
and other manual memory walks; use structs/fields (`unk_XX` when needed) and
typed indexing.

**What the scanner finds.** `raw_pointer_cast_deref`,
`raw_pointer_deref_offset` (`*(T*)(ptr + N)`), `byte_pointer_cast_offset`,
`byte_pointer_arithmetic`, `pointer_cast_arithmetic` (pointer cast plus
arithmetic). Ordinary `arr[i]` indexing and ordinary casts to `char*` without
arithmetic are not violations (but are checked by rule 7).

**Check manually.**
- whether `ptr + N` walks struct/array fields that should become a field/typed
  pointer;
- whether it is string/protocol-buffer handling where a typed form is
  appropriate (`byte*` plus named offset/header struct);
- whether the replacement kept layout/offsets unchanged (compare `ref/` and
  `sizeof`/`offsetof`).

**Exceptions/caveats.** String operations on `char*` without arithmetic;
format/protocol headers represented as a struct; confirmed original-engine
bugs (`docs/original-engine-bugs.md`) are preserved only when that is the
`ref/` behaviour. Rule 1 has no approved asm exceptions.

**Evidence.** For each confirmed case record path/line and the proposed
replacement or a reference to `notes/<T>.md`; after the fix re-run the scanner
and `reccmp`.

### Rule 2. Dummy variables / artificial volatility

**Requirement.** No unused variables (`int dummy;`), fake `volatile`, or
artificial `do { ... } while (0)` for register allocation. Fix register order
by reordering legitimate locals and extracting meaningful sub-expressions.

**What the scanner finds.** `volatile_qualifier`, `void_discard` (`(void)var;`),
`do_while_zero`, `dummy_name` (names such as `dummy*`, `unused*`, `discard*`,
`ignored*`, `junk*`, etc.). The scanner does not perform full dataflow analysis
of unused variables, so dead locals without a characteristic name must also be
checked manually/with the compiler.

**Check manually.**
- `volatile` - a real hardware/OS/API requirement or artificial;
- `(void)expr;` - warning suppression for a genuinely needed call (for example,
  an intentional side-effecting call) or a dummy trick;
- `do { ... } while (0)` - a standard macro/scope idiom, not a register trick;
- `unused` parameters of virtual/interface functions - names from `ref/` are
  allowed (real names from DLL/EXE/PDB), but `dummy` locals are not.

**Exceptions.** Real names from `ref/`; original bugs/UB (for example,
uninitialized locals in `docs/original-engine-bugs.md`, including entries
#1-#66 and later) are preserved according to `AGENTS.md`; a `(void)` call for
its side effect is a scanner false positive and is recorded in the report.

### Rule 3. Cast chains

**Requirement.** Avoid stacked casts `(u16)(s32)(u8)x`; check whether the field
is actually a bitfield/enum/smaller integer type.

**What the scanner finds.** `stacked_c_cast` (two or more immediately nested
C-style casts) and `stacked_cpp_cast` (immediately nested
`static_cast`/`reinterpret_cast`/...). A grouping such as `(int)(MACRO)` is not
a cast chain if `MACRO` does not look like a type (the type heuristic is built
from `typedef/struct/class/enum` and known WinAPI/DirectX aliases).

**Check manually.**
- whether the conversion can be expressed with one correct type/bitfield/enum;
- whether the second cast is required by `dword`/signed API contracts (then
  verify `ref/` and `docs/value-conventions.md`);
- whether removing the cast hurts `reccmp` (semantics outrank score; if the
  correct form lowers a row, record the residue in `notes/<T>.md` instead of
  restoring the chain for points).

**Exceptions.** Explicit WinAPI/COM interface casts and `reinterpret_cast` for
serialization/raw buffers are acceptable when that is the only semantically
correct form and it matches `ref/`; mark every such case as explained in the
report.

### Rule 4. Inline assembly / intrinsics

**Requirement.** No `__asm`, `asm()`, or target intrinsics (`_rotl`, `_rotr`,
`__rdtsc`, etc.) without explicit user approval.

**What the scanner finds.** `inline_asm` (including `__asm`, `_asm`, `asm(`,
`__declspec(naked)`), `intrinsic` (`_rotl*`, `_rotr*`, `__rdtsc`,
`_ReadWriteBarrier`, `_Interlocked*`, `_mm_*`, etc.), `intrinsic_pragma`
(`#pragma intrinsic`). For `__asm` the scanner resolves the enclosing function;
a match against the `APPROVED_ASM` allowlist (path + short function name) yields
`approved_exception`, otherwise `candidate`.

**Check manually.**
- every `candidate` - either rewrite in clean C or obtain explicit user
  approval;
- every `approved_exception` - that the allowlist matches the current text of
  `AGENTS.md` (including approval date/wording), and that `notes/<T>.md`
  records the body forms from `ref/rea/ida/<T>/asm/*.asm` and compiler
  evidence (`MSVC6-decomp`/`probe`);
- `__declspec(naked)` and intrinsics do not become approved merely because they
  sit next to an approved function.

**Documented exceptions.** The only source is the rule-4 list in `AGENTS.md`
(as of 2027-01-01: `CORE_ACTION::LoadAction`, pixel/conversion font blocks
`TWN_FONT`/`MenuFont`/`STATUS_FONT`/`RansackFont`/`MAP_FONT`/`INTRO_FONT`,
`SaveSurfaceAsTga`, `VIDEO_AVI::Frame`, `SaveScreenTga`, `TakeScreenshot`,
`rdtsc` in `MenuEntity::Realize`/`RansackEntity::Realize`/`TOWN::Realize`/
`SEA::Realize`, `LAYER::ExecuteNormal`, `SERVER::Realize_Layers`, `fninit` in
`VideoCamera::Execute`, `int 3` in `GEOMETRY::LoadFile`,
`WaterTrail::BuildStrip`, FPU/`fistp` blocks in `ENGINE::RenderGeometry`,
`ENGINE_3D_RENDERER::DrawMesh`, `ENGINE_LIGHT_ITEM::ApplySpecular`,
`ENGINE::BlendRawSprite`). A new exception is added to `AGENTS.md` only after
user approval; only then is `APPROVED_ASM` in the scanner updated.

### Rule 5. Goto

**Requirement.** Use `if/else`, `for`, `while`, `switch`; `goto` is allowed
only for standard C cleanup/error-exit patterns.

**What the scanner finds.** All `goto` statements and all labels
(`goto_cleanup`/`goto_non_cleanup`/`goto_unresolved`;
`label_cleanup`/`label_general`). A forward `goto` to a cleanup-like name
(`fail`, `error`, `cleanup`, `exit`, `done`, `finish`, `out`, `end`, `found`,
`ret*`, ...) is `likely_exempt` when the label block contains a cleanup
call/`return` or reaches such a block through a goto chain. Everything else is
`candidate`.

**Check manually.**
- `goto_non_cleanup`: control flow expressible with structured control flow;
  `goto` into the middle of a loop/shared `send:`/`check:`, etc.;
- `label_general`: whether the label is needed or is spaghetti;
- cleanup labels: whether they hide a bug/leak that the original preserves
  (original-engine bug) or fixes (if the user requested a fix);
- `goto` in macros/generated switch tables: check the context.

**Exceptions.** Standard cleanup/error-exit patterns (`likely_exempt`);
original bugs with leaked handles/cleanup are preserved per `ref/` and
`docs/original-engine-bugs.md`.

### Rule 6. Semantic names

**Requirement.** Semantic, readable names for entities (variables, parameters,
classes, structs, functions, methods, fields, enum values, constants).
Exceptions: `unk_*` placeholders for not-yet-understood data and real names
from `ref/` (exports, symbols, RTTI, debug names).

**What the scanner finds.** `placeholder_name` (`tmp*`, `temp*`, `varN`, `fooN`,
`dummy*`, ...), `numbered_name` (short names with digits such as `a1`, `ship1`,
`v0`, etc.), `single_letter_name` (single-letter declarations outside a `for`
header), `loop_single_letter_name` (`likely_exempt` for `for` counters and
conventional `i`/`j`/`k` loop/index names), `conventional_coordinate_name`
(`likely_exempt` for conventional `x`/`y`/`z` coordinate/math variables),
`placeholder_type_name`/`placeholder_enum_name`, and `unk_*`/`pad_*` layout
placeholders marked `allowed_unk_placeholder`/`allowed_layout_placeholder`
(`likely_exempt`, not a violation) for data/field/variable declarations only
(function-like accessor names matching `unk`/`pad`, such as `Unk90160`, stay
candidates with `placeholder_name`).

**Check manually.**
- `single_letter_name`/`numbered_name`: for domain entities replace with
  semantic names; for local coordinates/math/index variables it may stay with a
  justification in the report (`x`/`y`/`z`, `i`/`j`/`k` are emitted as
  `likely_exempt`: they stay counted in the summary and listed only with
  `--include-exempt`, so the module report must carry a note; other single
  letters such as `e`, `v`, `w`, `h`, `b`, `a` remain candidates);
- `temp`/`tmp`/`varN`: even when local, check whether it hides meaning; for a
  real original name from `ref/`, keep it and record the source;
- `unk_*`: may stay while the field is not understood; once understood, rename
  to a semantic name and verify against `ref/`;
- names from reference tables/API (for example, exports and callback parameters
  named in `ref/`): do not rename "for beauty" if that breaks meaning/contract;
  record it in the report.

**Exceptions.** `unk_*`; real names from `ref/`; conventional short
coordinate/counter names (with a note in the report); names required by ABI/
export.

### Rule 7. Array byte-walking / byte offsets

**Requirement.** Use typed arrays, indexing, and pointer-to-array; do not write
`base + i * 0x20`, `+= 0x20` on pointers, `*(arr + byteOffset)`,
`(char*)array + ...`; declare fixed arrays with semantic capacity constants
(see rule 8) and use the same constant for loop bounds/clamps.

**What the scanner finds.** `indexed_numeric_stride` (`base + i * 0x20`),
`array_numeric_stride` (`arr[i * 4]`), `pointer_increment_literal`
(`ptr += const`), `deref_offset_arithmetic` (`*(arr + byteOffset)`),
`byte_array_arithmetic` (`(char*)arr + ...`), `array_byte_offset_arithmetic`
(`arr + byteOffset`). Ordinary `arr[i]` and clearly non-array arithmetic are
not flagged.

**Check manually.**
- whether this really walks an array/buffer; if so, replace with `arr[index]`,
  `pointer-to-array`, or an element/header struct;
- whether `arr + offset` is original-style C-string pointer handling; if kept,
  justify it;
- for `+= const`, the step must be `sizeof(element)` or a semantic
  constant/typed pointer;
- after the change, verify bounds and stride match `ref/`.

**Exceptions.** Typed indexing; `pointer-to-array` such as `char (*p)[N]`;
original bugs with offsets/wrong stride (see `docs/original-engine-bugs.md`,
including #54-#66) are preserved per `ref/`.

### Rule 8. Magic numbers / capacity constants and the decimal convention

**Requirement.**
- do not hard-code literal sizes/strides/offsets/limits where `sizeof`, typed
  indexing, or a semantic constant expresses the meaning;
- a fixed array is declared with a named capacity constant
  (`MENU_FILE_CAPACITY`, `FIELD_COUNT`, etc.), not a literal;
- string data objects initialized with a string literal use an inferred extent
  (`char name[] = "...";`, `const char name[] = "...";`, `extern char name[];`,
  `extern const char name[];`); do not hard-code the literal's byte count as a
  numeric extent or capacity constant;
- use `sizeof(array)/sizeof(array[0])` only in genuinely generic code with an
  unknown extent, not as a substitute for a capacity name;
- `memset`/`memcpy`/`memmove`/alloc use `sizeof(x)` or a named capacity, not a
  literal;
- loop bounds/clamps use the same named constant as the array declaration;
- **convention (AGENTS §8, fixed by the user):** capacity/count/size constants
  and fixed-array extents are written in **decimal** (`#define
  MENU_FILE_CAPACITY 256`, not `0x100`); hex remains for masks, flags,
  protocol/API/file-format values, and offsets;
- constants are UPPER_SNAKE; new capacity constants in `COMMON_H` are `#define`,
  existing enums (for example, `NATION_COUNT`) are preserved; keep array
  layout/dimensions exact (§7 KEEP).

**What the scanner finds.**
- (a) `literal_array_extent` - all fixed-array declarations with numeric
  literal extents (extern/definitions/fields/static/locals/2D), with
  `likely_exempt` for `layout_placeholder_array` (`unk_*`/`pad_*`),
  `local_scratch_array` (non-static local buffer),
  `geometry_format_api_array` (geometry/format/API/§7 KEEP heuristic);
  `explicit_string_literal_extent` - a char/byte 1-D array with a string
  literal initializer whose explicit literal extent equals literal bytes + NUL
  (candidate; recommendation: inferred `[]`); `char x[] = "...";`,
  `const char x[] = "...";`, `extern char x[];` and `extern const char x[];`
  produce no finding;
- (b) `sizeof_array_division` - remaining `sizeof(arr)/sizeof(arr[0])` and
  `sizeof(arr)/sizeof(*arr)` forms (any `sizeof(...) / sizeof(...)` for manual
  review: generic helper or forgotten capacity);
- (c) `literal_memory_size` / `literal_alloc_size` - numeric literal size in
  `memset`/`memcpy`/`memmove`/`ZeroMemory`/`CopyMemory`/`FillMemory`/
  `malloc`/`calloc`/`realloc`/`new T[N]`; a zero size is `likely_exempt` as a
  candidate original-bug witness (#24, etc.);
- (d) `hex_capacity_constant` - `#define`, enum members, and `static const`/
  `const` with capacity/count/size-like names (`CAPACITY`, `COUNT`, `SIZE`,
  `LENGTH`, `SLOTS`, `BYTES`, `CHARS`, `WIDTH`, `HEIGHT`, `TEXT`, `NAME`,
  `PATH`, `LIMIT`, `MAX`, `MIN`, ...) but with a hex value;
  `hex_constant_exempt` - names/values where hex is appropriate (masks, flags,
  protocol/API/format/offsets, fourcc/ASCII tags, bitwise expressions);
- `define_not_upper_snake`, `duplicate_define` (one `#define` name with
  different values in a module), `unused_define` (no token usages; in
  `COMMON_H` it is `likely_exempt` as a shared contract);
- (g) `literal_loop_bound_array_extent` - a literal loop/clamp bound matching
  the declared extent of an array indexed in the body (via a simple declaration
  table); a match against a 1-element/flexible-tail array extent is
  `likely_exempt` (`literal_loop_bound_extent_one`); `literal_offset_or_stride`
  - hex/dec literals in `+/- offset`, hex indices, and numeric strides
  `arr[i * N]`; `rand() - 0x3FFF` (minus only, centering a `rand()` range) is
  `likely_exempt` (`random_scaling_offset`) and hex subtraction inside a
  declared `unk_*`/`pad_*` layout placeholder array extent (not runtime
  indexing) is `likely_exempt` (`layout_placeholder_offset`);
- `define_not_upper_snake` applies to constant definitions; a lowercase
  variable/accessor alias macro whose tokenized value is only a simple
  identifier/member-access/arrow chain (such as
  `g_optionWidth` -> `g_optionSettings.windowWidth` or
  `(CollisionQueryWorkspaceView()->m_bspHitTriangleIndex)`) is `likely_exempt`
  (`define_alias_not_constant`). String literals and arbitrary expressions
  containing operators stay `define_not_upper_snake` candidates. A function-like
  name matching `unk`/`pad` (for example the accessor `Unk90160`) is not a
  layout field placeholder and stays a candidate (`placeholder_name`).

**Check manually.**
- every `literal_array_extent`: replace the literal with a named UPPER_SNAKE
  capacity constant in decimal; for extern, synchronize with the definition
  (stage 3); if geometry/format/API/layout, justify and keep;
- every `explicit_string_literal_extent`: replace the definition with inferred
  `[]` (`char name[] = "...";`, preserving `const`/`static`) and all matching
  `extern` declarations with `extern [const] char name[];`;
- hex sizes and hex capacity values: convert to decimal; exception only if it
  is truly a mask/flag/protocol/API/format/offset (not a power-of-two capacity
  such as `0x100`);
- `sizeof_array_division`: acceptable for a generic helper; for a domain array
  replace with `CAPACITY`; for structural `sizeof(A)/sizeof(w)`, verify the
  meaning and whether it hides a layout contract;
- literal `memset`/alloc/bounds: use `sizeof(x)`/capacity; if the literal is
  kept as an original bug (#24, #54-#66, etc.), record a link to
  `docs/original-engine-bugs.md`;
- `duplicate_define`/`unused_define`: check whether the constant is part of an
  external/shared contract; duplicates with different values are dangerous and
  must be resolved;
- `COMMON_H`: new capacity constants are decimal UPPER_SNAKE `#define`s; do not
  add new enums/global objects; do not touch existing enums (`NATION_COUNT`).

**Documented exceptions.** `unk_*`/`pad_*` layout;
geometry/format/API/§7 KEEP; local scratch; constants with hex for
masks/flags/protocol/API/format/offsets/ASCII tags; preserved original-engine
bugs (`docs/original-engine-bugs.md`, including #54-#66); GOG patches
(`docs/gog-binary-patches.md`). Every exception must have a reference/
justification in the module report; the scanner keeps such findings in the
summary and marks them with a status instead of removing them.
Legacy `char`/`byte` data objects skipped by the declaration-capacities pass
(`char_data_object`: zero-initialized/global/shared buffers, e.g.
`CORE` `g_defaultIniValue[16]`) still produce `literal_array_extent`
candidates; triage each one explicitly - name a decimal capacity constant
(with extern/definition synchronization) or record a justified exception, no
blanket KEEP.

## 5. Per-module report template

Fill in `notes/<T>.md` (section "Style-rule audit") or in a separate working
report; do not add a round log to `plan.md`/`docs/INDEX.md`.

```markdown
## Style-rule audit (<T>)

- Tree state: commit/branch; note about parallel edits (if any).
- Scanner: `python tools\recon\style_rules_scan.py --module <T> --include-exempt --json <path>`
- Summary: candidate=..., likely_exempt=..., approved_exception=... (by rules 1-8: ...).

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | | | fixed / exception / residue | `notes/<T>.md`, `ref/...` |
| 2 dummy/volatile | | | | |
| 3 cast chains | | | | |
| 4 asm/intrinsics | | | | |
| 5 goto | | | | |
| 6 names | | | | |
| 7 byte-walking | | | | |
| 8 magic/capacity | | | | |

- Retained exceptions (with justification and AGENTS/notes/ref link):
  - ...
- Original-engine bug references (docs/original-engine-bugs.md #...):
  - ...
- GOG patches (docs/gog-binary-patches.md): ...
- Cross-module checks (COMMON_H/extern vs definition/shared constants): ...
- Mandatory checks after edits:
  - build.ps1: ...
  - build_debug_vc6.py: ...
  - reccmp --nolib Accuracy/Progress: ... (before/after)
  - datacmp: 0; verexp: empty; annotations_lint: clean; git diff --check: clean
  - regress.py: no drops
- Open questions/residues: ...
```

## 6. Related AGENTS.md hard rules (always check)

- **No comments in C/C++** under `sd1_source/` (including `COMMON_H`): names,
  types, and structure carry the meaning; comments are allowed only in
  `reccmp/annotations/` as catalogue markers.
- **No `__FILE__`/`__LINE__`** in our code; log/string literals must match
  `ref/`.
- **No byte patches** and no edits made only "for points": source, project,
  and build config only.
- **CRLF/UTF-8/file state**: C/C++ sources are CRLF; do not revert or overwrite
  others' edits; UTF-8 without any cp1251 constraint.
- **Index and git**: without an explicit user command do not run `git add`,
  `git reset`, `git restore --staged`, `git checkout`, or `git stash`; do not
  commit/push; do not hand-edit `reports/`.
- **Original-engine bugs**: a confirmed defect in shipped code is recorded in
  `docs/original-engine-bugs.md` (module, function/address, source path,
  evidence, effect, preserved/worked around); matching `ref/` wins by default
  over fixing it.
- **GOG patches**: `docs/gog-binary-patches.md` is the only known set
  (`CORE::UpdateLoadingScreen`); do not "fix" it with byte patches.
- **Zero regressions**: after edits run `build.ps1`, `reccmp --nolib`,
  `datacmp`, `verexp`, `annotations_lint`, `git diff --check` (and
  `structure_audit`/`blindspots`/`vtables` when structures/signatures change).
- **Order and environment**: build/measure with `pwsh 7`, run VC6 builds
  sequentially (never parallel in one tree); refresh reports with
  `update_html.py`/the hook, not by hand.

## 7. Known scanner limitations and false positives

- The scanner is lexical/heuristic, not a compiler or dataflow analysis:
  `single_letter_name`/`numbered_name` can be noisy (coordinates, counters,
  original names); `dummy_name` catches meaningful names such as `discardChar`;
  dead locals without characteristic names must be checked manually.
- `literal_array_extent` covers declarations recognized by the statement/
  segment parser: function parameters and complex templates/macros may be
  missed or require manual review; `geometry_format_api_array` is a heuristic,
  and its `likely_exempt` needs confirmation.
- `literal_offset_or_stride` matches any `+/- 0x...`; `rand() - 0x...`
  centering constants and layout-placeholder declaration extents are classified
  `likely_exempt`, while remaining arithmetic/domain offsets stay candidates for
  manual review. Runtime indexing of a placeholder array
  (`pad_15[0xB4 - 0x14]`) is not a declaration extent and stays a candidate.
- `define_alias_not_constant` applies only to tokenized simple member/arrow
  alias chains; string literals (`"->"`) and compound expressions (`p->q + 1`)
  remain `define_not_upper_snake` candidates. Function-like `unk`/`pad` names
  are not layout placeholders.
- `literal_loop_bound_array_extent` matches an array name from the global
  declaration table; a numeric coincidence may be accidental (for example, the
  coordinate loop `axis < 3` and an array `[3]`) - verify the context; an
  extent-1 match is emitted as `likely_exempt` (`literal_loop_bound_extent_one`)
  because single-element arrays are usually flexible-tail/format layout.
- `sizeof_array_division` reports any form of `sizeof(...) / sizeof(...)`,
  including structural counts and generic helpers; this is not an automatic
  blocker.
- Rule 4 resolves the enclosing function heuristically (signatures,
  constructors/macros may need manual review); the allowlist is synchronized
  with `AGENTS.md` by hand and is not permission to add new asm blocks.
- The scanner does not replace `reccmp`, `datacmp`, `verexp`, structural
  audits, or review; `likely_exempt`/`approved_exception` are visible only with
  `--include-exempt`, but are always counted in the summary.

## 8. Module exception ledgers

### 8.1. COMMON_H (B2.1)

The following `COMMON_H` findings were reviewed individually and kept as
documented exceptions; they remain scanner `candidate` items on purpose (no
blanket name/layout suppression was added).

| Class | Exact fields/lines (source) | Rule(s) | Evidence/justification |
|---|---|---|---|
| Conventional texture/quad-coordinate fields | `ALPHABLENDER_RECORD_VERTEX::u/v` (`alphablender_item.h:16-17`); `TEXTURED_FACE::u/v/a/b` (`face.h:12-17`); `TEXTURED_SPRITE_FACE::u/v` (`face.h:24-25`); `TEXTURED_VERTEX3::u` (`face.h:37`); `D3D_TLVERTEX::u/v` (`face.h:57-58`); `Vertex3DF::u/v` (`face.h:81-82`) | 6 | Texture coordinates (and quad overlay coordinates `a/b`) in shared vertex/quad layouts; conventional short UV names documented in `notes/target.md:42`, `notes/message_terminal.md:109-111`, `notes/ws_background.md:101-103`, `notes/spyglass.md:113`, `notes/abordage_loader.md:155`, `notes/binokular.md:54`, `notes/l_flare.md:131-132`; renaming would touch every renderer/UI module without semantic gain. |
| Conventional vector/matrix component names | `CVECTOR::v[3]` (`cvector.h:15`); `CVECTOR4::w` and `v[4]` (`cvector4.h:10,13`); `GAME_MATRIX::m[16]`, `m4[4][4]`, `m00..m33` (`game_vector.h:10-18`); `GAME_VECTOR::v[3]`, `bits[3]` (`game_vector.h:32-33`) | 6, 8 | Standard math/vector/matrix notation and union views of the fixed geometry layout (`GAME_MATRIX` 16 floats / 4x4, `GAME_VECTOR` x/y/z/bits); `docs/original-engine-bugs` and `notes/game_entity.md:60`, `notes/union-unclear-decisions.md:93`, `notes/damage.md:143`; rule 7/8 KEEP preserves layout/dimensions exactly. |
| Virtual slot placeholder names | `COORDINATOR::f2` (`coordinator.h:34`), `Entity::f2` (`entity.h:23`), `SHIP::f2` (`ship_entity.h:74`), `SEA::f9` (`sea_entity.h:57`), `UI_PANEL::v8` (`ui_panel.h:64,77`), `UI_PANEL::v9` (`ui_panel.h:80`) | 6 | Names are the PDB/catalogue/vtable slot identities used by `reccmp/annotations/*.cpp` (`?f2@Entity@@UAEKK@Z`, `?f2@SHIP@@UAEKK@Z`, `?f2@COORDINATOR@@UAEKK@Z`, `?f9@SEA@@UAEXKKKKK@Z`, `?v8@UI_PANEL@@UAEXK@Z`, `?v9@UI_PANEL`) and documented in `notes/coordinator.md:150`, `notes/sea.md:51,73`, `notes/status.md:77,103-104,1026`, `notes/map.md:85-91`; renaming would break annotation/PDB matching. |
| UI layout slot names | `UI_EDITBOX_LAYOUT::xPos2`, `xPos3` (`ui_types.h:70,72`) | 6 | UI control layout slots shared by MENU/RANSACK/TOWN; the store schedule and names are documented in `notes/town.md:1562,2516` and `notes/ransack.md:2825`; `xPos2`/`xPos3` are layout coordinates, not domain entities. |
| Geometry/format fixed-layout arrays | `Triangle3DF::indices[3]` (`face.h:92`); `FONT_ENTRY::wrap[5]` and `FONT_TAIL::wrap[5]` (`font.h:26,44`); `GeometryGroup::m_name[4]` (`g04_track.h:59`); `GAME_ENTITY::m_value[6]`/`m_bits[6]` (`game_entity.h:63-64`); `GAME_MATRIX::m[16]`/`m4[4][4]` and `GAME_VECTOR::v[3]`/`bits[3]` (`game_vector.h:10-11,32-33`) | 8 | Fixed geometry/format layout dimensions (triangle indices, 5-glyph `FONT_ENTRY/FONT_TAIL` union, 4CC group tag read by `NameTag()` via `sizeof`, 6-component entity pos/dir union, matrix/vector views); `notes/game_entity.md:60`, `notes/engine.md:124`, `notes/map.md:1840`, `notes/alphablender.md:137`, `notes/union-unclear-decisions.md:93`; preserved per rule 7/8 KEEP (no invented capacity constant). |
| Flexible-tail message payload arrays | `MESSAGE_EDIT::text[1]` (`message.h:28`), `MESSAGE_STRING_PACKET::text[1]` (`:35`), `MESSAGE_PAYLOAD_STRING::text[1]` (`:59`), `MESSAGE_PAYLOAD_VALUE_TEXT::text[1]` (`:66`), `MESSAGE_PAYLOAD_LIST::items[1]` (`:80`) | 8 | Protocol flexible-tail layout (length/header followed by variable data); `[1]` is the classic trailing-member placeholder and cannot be replaced by a capacity constant without changing offsets/API; `message_cursor.h` reads through typed views; see `notes/player.md`/`docs/original-engine-bugs.md` message-pointer evidence. |
| Original lowercase null macro | `#define null 0` (`d_types.h:259`) | 8 | Original shared contract mirrored from allowed sibling `D:\sea-dogs-sources\potc_103_reconstruction\COMMON_H\d_types.h:8`; only `sd1_source/Fakel2/FAKEL2.cpp:83` uses it (`m_node = null;`); `#ifndef null` guard keeps compatibility; not a capacity constant. |

All other `COMMON_H` candidates were fixed in B2.1:
- Rule 6 parameter/field/template renames: `CVECTOR` operator parameters, `ALPHABLENDER_ITEM::SetMatrix` parameter, bit-pun union fields in `d_types.h`, `INTRODUCTION` virtual parameter names, `WS_BACKGROUND::Faces` parameters, `MESSAGE_PAYLOAD_WORD` fields (`firstWord`/`secondWord`/`thirdWord`, all module uses), `KEY_ENTRY` fields (`m_primaryKey`/`m_secondaryKey`, all module uses), `SEA_BLOCK` fields (`m_vertexA/B/C`, `SEA.cpp`), `MessagePayloadView` template parameter.
- Rule 8 constants/layout fixes: `ENGINE_CONFIG_ANTIALIAS_MODE_BYTE_COUNT 4` for `ENGINE_CONFIG::antialiasModeBytes` (decimal named constant; `sizeof(dword)` variant changed MENU `ParseTextFormat` register allocation, so the named capacity constant is used instead), `GAME_RECORD_PARAM_COUNT 5` (`GAME_CANNON`/`GAME_GOODS::m_params`), `PLAYER_SHOT_HEALTH_CAPACITY`/`PLAYER_ISLAND_NAME_CAPACITY` 32 in both `PLAYER`/`PLAYER_RECORD` unions, `UI_DEFAULT_KEY_CAPACITY`/`UI_FONT_LANGUAGE_CAPACITY` 4 in `ui_globals.h` and MENU/RANSACK/TOWN definitions, `PLAYER_BLOCK::m_rest[117]` renamed to unknown layout remainder `m_unk_02C[117]`.
- Rule 1/2/7: `message_cursor.h` typed cursor reads use `DwordToInt`/`reinterpret_cast` serialization views and typed byte indexing (no C-style raw pointer casts/arithmetic); `vapi.h` removes dummy parameter names from the three shared virtual declarations while keeping `UnknownStub15`/virtual slot names.
- Rule 4: `COMMON_H` has no approved asm findings; all 33 approved asm rows belong to other modules.

### 8.2. Shared data objects / extern-definition sync (B2.2)

All 129 `extern` fixed-array declarations with literal extents and their
matching definitions were synchronized in B2.2 with named decimal UPPER_SNAKE
capacity constants owned by the module header that declares the `extern`
(including the 10 `likely_exempt` heuristic rows for shared geometry/format or
`unk_*` buffers). The `COMMON_H` legacy `char_data_object` rows (9) were already
resolved in B2.1 (`ENGINE_CONFIG_ANTIALIAS_MODE_BYTE_COUNT`,
`PLAYER_SHOT_HEALTH_CAPACITY`, `PLAYER_ISLAND_NAME_CAPACITY`,
`UI_DEFAULT_KEY_CAPACITY`, `UI_FONT_LANGUAGE_CAPACITY`, plus the documented
geometry/format `g04_track.h:59` `m_name[4]` exception). `CORE`
`g_defaultIniValue[16]` (`CORE/CORE_data.h:35`, `CORE/z_globals.cpp:5`) is the
zero-initialized `GetPrivateProfileStringA` default buffer in
`LOCALIZED_PATH::ResolveIni` (`CORE/c_idf.cpp:135`) and now uses
`CORE_INI_DEFAULT_VALUE_CAPACITY 16` in `CORE/CORE.h`.

The following shared `unk_*` layout/data placeholders remain unchanged as
documented exceptions (no blanket KEEP; scanner keeps them as `likely_exempt`
`allowed_unk_placeholder`/`layout_placeholder_array`):

| Declarations and definition | Rule(s) | Evidence/justification |
|---|---|---|
| `MAP/MAP.h:367` `extern byte g_unk_10055818[0x70];` and `MAP/0_globals.cpp:48` `byte g_unk_10055818[0x70] = {0};` | 6, 8 | Unknown zero-initialized global layout/data buffer (`0x70` = 112 bytes); `unk_*` placeholder is allowed by AGENTS rule 6 and the fixed dimensions are preserved by rule 7/8 layout KEEP; no semantic capacity is known, renaming would invent meaning. |
| `MAP/MAP.h:368` `extern int g_unk_10055888[0x55];` and `MAP/0_globals.cpp:49` `int g_unk_10055888[0x55] = {0};` | 6, 8 | Unknown zero-initialized global word buffer (`0x55` = 85 words); same `unk_*`/layout KEEP justification as `g_unk_10055818`. |
| `NAVIGATOR/NAVIGATOR_data.h:13` `extern int g_unk_15098[12];` and `NAVIGATOR/0_data.cpp:13` `int g_unk_15098[12] = {-1, 4, 3, 6, 8, 7, 5, 4, 3, 2, 1, 0};` | 6, 8 | Unknown 12-entry int table with fixed literal values; `unk_*` placeholder and fixed layout/data extent preserved per rules 6/7/8. |
| `STATUS/STATUS.h:247` `extern byte g_unk_25D68[0x154];` and `STATUS/0_globals.cpp:59` `byte g_unk_25D68[0x154];` | 6, 8 | Unknown global layout buffer (`0x154` = 340 bytes); `unk_*` placeholder and fixed byte extent preserved per rules 6/7/8. |
| `WaterTrail/WATER_TRAIL.h:296` `extern byte g_unk_57CE8[0x204];` and `WaterTrail/a_base.cpp:85` `byte g_unk_57CE8[0x204];` | 6, 8 | Unknown global layout buffer (`0x204` = 516 bytes); `unk_*` placeholder and fixed byte extent preserved per rules 6/7/8. |

All other shared/extern rows are fixed, including string/empty/INI/path
buffers, sound/global variable slots, and geometry/shared matrix arrays;
their constants are decimal UPPER_SNAKE definitions in the declaring module
header and are used by both the `extern` and the definition. Module-local-only
`literal_array_extent` candidates remain for the per-module batches as
recorded in the B2.2 progress report.

### 8.3. ENGINE (L-ENGINE)

The first per-module batch audited every `ENGINE` candidate from the fresh
module scan (252 candidates before: r1 40, r2 10, r3 13, r5 15, r6 106,
r7 20, r8 48). 156 candidates were fixed and 96 remain as explicitly
documented exceptions below (scanner keeps them `candidate`; no blanket
suppression was added). Fixed categories: rule 1 38 (typed
`reinterpret_cast`/`ViewAs` views, pointer-to-member/array reads and cursor
indexing), rule 2 9 (removed/renamed dummy `unused` parameter names),
rule 3 12 (clean single-cast forms and removed redundant `(double)` casts),
rule 6 38 (semantic local/parameter/field renames), rule 7 18 (typed indexing,
`sizeof(byte/word/dword/float)` steps and `ENGINE_TRIANGLE_VERTEX_COUNT`
stride), rule 8 41 (14 new decimal UPPER_SNAKE constants and extent/loop
cleanup). Rule 1 exceptions 2 + rule 7 exceptions 2 are the two preserved
byte-offset lines below (each emits one rule-1 and one rule-7 candidate).

New ENGINE constants (all decimal): `ENGINE_SERVER_TYPES.h:61-73`:
`ENGINE_VECTOR_COMPONENT_COUNT 3`, `ENGINE_CAMERA_PARAM_COUNT 6`,
`ENGINE_GEOM_SUBMESH_ZERO_BYTES 64`, `ENGINE_MATRIX3_DIMENSION 3`,
`ENGINE_MATRIX3_ELEMENT_COUNT 9`, `ENGINE_COLLISION_TRANSFORM_ROW_COUNT 3`,
`ENGINE_COLLISION_TRANSFORM_COLUMN_COUNT 4`, `ENGINE_COLLISION_PLANE_COUNT 3`,
`ENGINE_CLIP_PLANE_COUNT 4`, `ENGINE_TRIANGLE_VERTEX_COUNT 3`,
`ENGINE_MATRIX4_DIMENSION 4`, `ENGINE_MATRIX4_ELEMENT_COUNT 16`,
`ENGINE_GDRAW_VERTEX_DWORD_COUNT 8`; `g03_sound.h:23`
`ENGINE_SOUND_INI_LINE_CAPACITY 256`.

Rule 3 B1 closure: the 10 cast chains are really removed, not parenthesized
around the inner cast: `g04_cache.cpp:152` uses the intermediate typed
`int keyCount`; `g05_gdi.cpp:202-203` uses the intermediate typed
`int intValue`; both `LerpColor` copies (`g11_skin.cpp:19-25`,
`g12_math.cpp:367-370`) drop the redundant `(double)` casts and rely on the
implicit double promotion of the `double blend` expression (single C-style
casts remain). The two `stacked_cpp_cast` rows in `g05_geom.cpp:63,104`
remain grouping-only parentheses around a distinct inner
`reinterpret_cast<byte *>` conversion (not a cast-to-cast chain).

External includes/dependencies: `ENGINE_SERVER_TYPES.h` is included directly
by 18 files in 17 external modules (all via `#include
"ENGINE/ENGINE_SERVER_TYPES.h"`: `ACTION_EDITOR`, `ADDRESS_MAKER`, `Boarding`
(12 files), `CHARACTER_EDITOR`, `DIALOG_EDITOR`, `QUEST_EDITOR`,
`WS_BACKGROUND`, `WS_BUTTON`, `WS_EDITSTRING`, `WS_HMENU`, `WS_LIST`,
`WS_PROGRESS`, `WS_SLIDER`, `WS_VCHECK`, `WS_VMENU`, `WS_VRADIO`, `XWINDOWS`
(2 files)), and through it these modules also see `g01_api_base.h`; no other
changed `ENGINE` header is included by an external module. All 105 targets
were rebuilt sequentially after the final ENGINE changes (ENGINE, NAVIGATOR,
RANSACK with `SD1_TC=rtm`), and all 210 canonical `reports/reccmp` JSON files
remain equal to `baseline-style-audit` (0 diffs; ENGINE 545/545; overall
4632/4632, 99.361729%).

Documented ENGINE exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Virtual slot names: `ENGINE_SERVER_TYPES.h:87` `ENGINE_BASE::f2`, `g09_layer.h:77` `ENGINE_ENTITY::f2` | 6 | Virtual-slot names are the class/vtable/PDB identity (slot 2 after the virtual destructor/InitBase), same class as `Entity::f2`/`SHIP::f2`/`COORDINATOR::f2` in §8.1 (`COMMON_H/entity.h:23`, `ship_entity.h:74`); renaming changes vtable/PDB symbols and reference matching. |
| Conventional UV coordinates: `ENGINE_SERVER_TYPES.h:766-767` `ENGINE_TL_VERTEX::u/v`, `:778-779` `ENGINE_MODEL_VERTEX::u/v`, `g05_gdi.cpp:75-78` `texU0/texV0/texU1/texV1` (`ENGINE::DrawSpriteQuads`), `g12_math.cpp:614-617` `texU0/texV0/texU1/texV1` (`ENGINE_3D_RENDERER::DrawGridSprite`) | 6 | Conventional texture-coordinate names (`u`/`v`, atlas cell `0/1` corners) in D3D vertex layouts and quad/grid UV math; same convention as §8.1 COMMON_H `TEXTURED_FACE`/`D3D_TLVERTEX` UV fields (`notes/target.md:42`, `notes/message_terminal.md:109-111`). |
| Conventional matrix field: `g03_util.h:8` `ENGINE_MATRIX4::m[ENGINE_MATRIX4_ELEMENT_COUNT]` | 6 | 4x4 matrix storage name `m` (16 floats) used by `SetFromAngles`/`EngineMatrixMultiply`; same class as `GAME_MATRIX::m[16]` in §8.1; layout/indexing must stay fixed. |
| Conventional matrix-element locals: `g08_collision.cpp:415-423` `m00..m22` in `CollisionWorld::Query` (3x3 rotation matrix); `g12_math.cpp:147-209` `r00..r23`/`c00..c23` in `ENGINE_3D_RENDERER::UpdateCamera`, `:242-259` and `:311-343` `r00..r23`/`c00..c23` in `ENGINE_3D_RENDERER::ApplyCamera` | 6 | Standard row/column 3x3 rotation/camera transform element notation, analogous to documented `m00..m33` matrix fields in §8.1; the direct matrix formula is the reference x87 schedule (`notes/engine.md:3203-3225`, `2272-2301`). |
| Ref-matching local in exact geometry function: `g07_parse.cpp:712` `p1` in `GEOMETRY::LoadGeometry` | 6 | Renaming `p1` to `vertexPos1`/`point1`/`pVertex1Pos` changes VC6 local stack-slot allocation and drops the exact reference match (`GEOMETRY::LoadGeometry` 1.0 -> 0.988/0.969, recomp address/size shift); ref-matching local form preserved (same tie-break class as `notes/engine.md` `UpdateCamera` naming recheck at `:3222-3225`). |
| TGA file-format fields: `g03_texture.h:14` `byte m_unknown00[5]`, `:41` `byte m_colorMapSpec[5]` | 8 | Fixed on-disk TGA header specification fields (5-byte color-map spec and 5-byte unknown/reserved header slot) in `ENGINE_TGA_HEADER`; rule 8 permits file-format/API literal widths; replacing with a capacity name would misdescribe a binary format field. |
| Flexible-tail layout members: `g07_geometry.h:32` `BspNode::m_ids[1]`, `g07_parse.cpp:650` `BspNodeDV::m_ids[1]`, `g07_geometry.h:53` `GeometryModelData::m_groups[1]`, `g09_layer.h:153-154` `ENGINE_SERVER_PAYLOAD::m_text[1]`/`m_words[1]` | 8 | Classic trailing `[1]` flexible-member placeholders for variable-length BSP id/group arrays and message payload bytes/words; offsets and API layout are fixed, same class as §8.1 `MESSAGE_*::text[1]`/`items[1]`. |
| Generic untyped placement loop byte stride: `g06_layer.cpp:205` `base = (char *)base + stride;` in `VectorConstruct(void *base, dword stride, int elementCount, ENGINE_CTOR_FN ctor)` | 1, 7 | `VectorConstruct` is the generic placement-constructor loop over raw `void *` storage with a runtime byte `stride` (there is no element type or typed array extent to express the advance); typed views are unavailable and the reference advances the raw storage cursor. Documented exception; scanner reports one rule-1 and one rule-7 candidate. |
| BSP byte-index expansion walk: `g05_geom.cpp:351` `(word) * ((byte *)indicesPtr + 3 * (int)meshHeader.m_indexCount - jj - 1)` in `GEOMETRY::LoadFile` | 1, 7 | Backward in-place expansion of 8-bit file indices into 16-bit words. Clean typed byte indexing (`reinterpret_cast<const byte *>(indicesPtr)[offset]`, tested alone and with word-index destination) changes `GEOMETRY::LoadFile` instruction scheduling and drops its exact reference match 1.0 -> 0.983/0.989; the ref-matching byte-pointer offset form is preserved. Documented exception; scanner reports one rule-1 and one rule-7 candidate. |
| Single-pass `do { ... } while (0)` in `SERVER::SetErrorText`: `g02_server.cpp:626-648` | 2 | Not register-shaping: it is a single-pass error/early-exit block whose `break`s skip `strcpy`; rewriting to structured `if`/`else` changes VC6 control flow and drops matching `SERVER::SetErrorText` 1.0 -> 0.702; reference-matching form preserved. |
| Stacked cast in quantization: `g05_gdi.cpp:457` `FontTexturePage::Load` `(int)(floor(sqrt((double)(int)areaSum)) + g_d_one)` | 3 | Clean alternatives (`(double)areaSum`, grouped `(double)((int)areaSum)`, `static_cast` forms, local `int`) change x87 scheduling of `fadd g_d_one` and drop `FontTexturePage::Load` 1.0 -> 0.9958; reference cast chain preserved for exact match. |
| `goto defproc`/`defproc:`: `g01_entry.cpp:149,153` (`EngineWndProc`) | 5 | Reference dispatch skips `PushEvent` and returns `DefWindowProcA` directly; replacing `goto` with a direct return drops matching `EngineWndProc` 1.0 -> 0.796; control flow is reference-coupled. |
| `goto trace_copy`/`trace_log` + labels: `g02_server.cpp:94,99,103,105,107` (`SERVER::ChangeMode`) | 5 | Shared trace-copy/log error path reached from both allocation and length branches; structured `if`/`else` rewrite drops `SERVER::ChangeMode` 1.0 -> 0.895; reference jump structure preserved. |
| `reload:`/`goto reload`: `g03_texture.cpp:287,456` (`ENGINE::BindTexture`) | 5 | Reload directly re-enters the nested texture-load/switch block after `LowDetail(*this) = 1` on LRU eviction; loop restructuring changes control flow/register schedule (BindTexture already has documented reccmp symbolization residue `notes/engine.md:2940-2977`). |
| `goto done`/`done:`: `g09_layer.cpp:583,590` (`LAYER::CreateEntity`) | 5 | Handle-slot allocation early exit; clean `break` + post-loop condition rewrite drops `LAYER::CreateEntity` 1.0 -> 0.972; reference loop exit preserved. |
| `restart:`/`goto restart`: `g12_math.cpp:953,1027,1086,1091` (`ENGINE_3D_RENDERER::DrawMesh`) | 5 | Label is the outer loop head of the clipping/draw loop that follows the approved FPU/asm transform block; the direct restart jump is reference loop control flow (DrawMesh residue `notes/engine.md:3799-3830`); restructuring would alter instruction scheduling. |
| ENGINE renderer ABI overlay: `ENGINE_SERVER_TYPES.h:833-902` (`ENGINE_3D_RENDERER`), `ViewAs<ENGINE_3D_RENDERER>` in `g06_api3.cpp:56,63,69,74,197,202`, `g04_cache.cpp:253,280`, `g05_font.cpp:182,184`, `g02_server.cpp:879,899,906,971,972,1034,1044` | Artifact (partial/view) | Decision (DECISION-ARTIFACTS, 2027-01-01): the nine reference renderer bodies (`SetupCamera` `0x41B470`, `UpdateCamera` `0x41B870`, `ApplyCamera` `0x41BC40`, `DrawClippedPolygon` `0x41C170`, `DrawGridSprite` `0x41C600`, `ClipPolygonVertices` `0x41CAE0`, `DrawProjectedTriangles` `0x41D160`, `DrawMesh` `0x41D5A0`, `ApplyTransform` `0x41DF50`) all take `this = lpContext` and address the single `ENGINE` object at the same offsets as the `ENGINE` members (`ref/rea/ida/ENGINE/asm/41B470.asm` writes `[esi+9C40Ch]`..`[esi+9C47Ch]`; `ENGINE`'s `m_cameraX/Y/Z` are at `0x9C40C/410/414`, camera matrix at `0x9C458+`; `41C170.asm`/`41D5A0.asm` read the shared clip buffers). `ENGINE_3D_RENDERER` has no allocation/lifetime of its own; it is a layout overlay onto the one global ENGINE context (no reference class-name string exists), and merging it into `ENGINE` would rename all nine reference-matched PDB/catalogue symbols and perturb shared headers/codegen. Kept as the documented reference-layout overlay. |
| Collision query workspace overlay: `g07_geometry.h:138-169` (`CollisionQueryWorkspace`, `CollisionQueryWorkspaceView`, `g_*` macros), used by `g07_query.cpp` and `g08_collision.cpp` | Artifact (partial/view) | Decision (DECISION-ARTIFACTS, 2027-01-01): the reference global `g_collisionQuery` is at `0x439E20` (`reccmp/annotations/ENGINE.cpp`), and the reference collision/BSP scratch accesses are proven inside that same block: `0x40604d mov dword_439E2C,eax` (`+0x0C` bsp triangle), `0x405b67..70` writes `0x439E68..70` (`+0x48` hit normal), `0x40609b..0xA6` writes `0x439E78..80` (`+0x58` tree normal), `0x406052 mov dword_439ECC` (`+0xAC` bsp group), `0x405d8c/0x40601f` `flt_439ED0` (`+0xB0` tree t), `0x405930`/`0x40641e` `dword_439ED4` (`+0xB4` best distance); `406130.asm`/`405C70.asm`/`4055E0.asm` prove the same `g_collisionQuery` memory is reused as the Query/TestObject state and the BSP trace scratch (disjoint field interpretations at different offsets). Keeping the two typed layout views over one global matches the reference aliasing; folding them into one struct would require an unproven union of unrelated field lifetimes. |
| Raw-word field unions: `g09_layer.h:84-88` (`ENGINE_ENTITY` `m_fields`/`m_words[ENGINE_ENTITY_WORD_COUNT]`), `g10_render3d.h:87-91` (`ENGINE_LAYER_NODE::u` `m_fields`/`fields[ENGINE_LAYER_NODE_FIELD_COUNT]`), accesses `g09_layer.cpp:1327,1339`, `g10_layer.cpp:319,325` | Artifact/natural union | Decision (DECISION-ARTIFACTS, 2027-01-01): the original generic field API addresses a 32-dword field block by index. Reference `ref/rea/ida/ENGINE/asm/415AB0.asm` `SetChainField` computes `and/or/mov [eax+edi*4+4]` (node field block starts at `+4` after the vptr), and `414690.asm` `ProcessEvent` reads/indexes the same entity word block (`[edx+eax*4]` / `[ecx+eax*4]` at `0x414733/0x41474c`). A union of the named field struct and `dword[32]` is the natural layout view of that reference generic word API (AGENTS permits natural variant/union views proven by ref), not a type-pun alias; renaming/removing it would break the indexed field semantics. |
| Error-string view over adjacent globals: `g02_server.h:23-31` (`ENGINE_ERROR_STRING`), `g02_error.cpp:6-19`, `g02_server.cpp:32,100,444-445,460-461,574,1424` (`ViewAs<ENGINE_ERROR_STRING>(&g_traceBuffer)`) | Artifact (partial/view) | Decision (DECISION-ARTIFACTS, 2027-01-01): reference `g_traceBuffer` is at `0x7C8E38` and `g_traceLength` is at `0x7C8E3C`, adjacent (`notes/ENGINE.md:3179-3190`); reference `ENGINE_ERROR_STRING::Append` (`0x41EE60`) reads `[esi]` data and `[esi+4]` capacity (`41EE60.asm` `0x41ee71/0x41ee85/0x41eec4`) and callers pass `&g_traceBuffer`; `g01_globals.cpp` preserves the address order with `.data$A`/`.data$B`. The view is the original two-global `(char*, int)` pair used through a two-field struct; replacing the separate globals would change reference symbol addresses/codegen, so the typed view stays as a documented ABI view. |
| ENGINE API interface classes vs shared `COMMON_H` interfaces: `g01_api_base.h:21-1077` (`IEngineApi`/`API_BASE_CON`, `IRenderApi`/`ENGINE_2D_API`, `ICoreApi`/`ENGINE_CORE_API`, `ISoundApi`/`ENGINE_SOUND_API`) and boundary casts `g06_api2.cpp:44-55`, `g06_api3.cpp:92-106,122,238`, `g06_api4.cpp:28-55` | Artifact/ABI interface mirror | Decision (DECISION-ARTIFACTS, 2027-01-01): the ENGINE declarations encode the reference executable's concrete implementation ABI, which differs from the module-side `COMMON_H` call-site declarations in observed ways: `API_BASE_CON::Send_Command` (`0x402210`) returns void per plan decision 12 while `VAPI::Send_Command` returns dword; `ENGINE_2D_API::DrawSpriteBlend` (`0x4012D0`) is void `retn 18h`; `ENGINE_2D_API::DrawSpriteProjected` (`0x401300`) has six args `retn 18h`; `ENGINE_CORE_API::GetInstanceDistance` (`0x401850`) has one arg `retn 4`; `GetBounds` (`0x401880`) has three args `retn 0Ch`; `ENGINE_SOUND_API::PlayMusic` (`0x402F30`) has two args `retn 8`; `SetSoundParams` (`0x402F90`) has six dword args `retn 18h`. Unifying the ENGINE classes with `VAPI`/`SERVICE`/`API2D`/`SOUND_API` inheritance would change return/argument conventions and reference PDB/row identities; the module-side `COMMON_H` types are the call-site contracts (the `SERVICE::GetInstanceDistance` extra-float slot and `API2D::DrawSpriteProjected()` zero-arg slot have no reconstructed or reference call site, and the reference stack evidence for both is the ENGINE side `retn 4`/`retn 18h` above; they are therefore left as declared module-header metadata rather than churning 95 include dependents for unobserved slots). The casts in `g06_api2/3/4.cpp` are zero-instruction ABI bit-view conversions at this seam; they preserve the reference `retn`/argument layout and keep all ENGINE API rows at 100%. |

| Reference register-allocation type-pun: `g01_entry.cpp:78` `*(float *)&Rect.left = 0.0f;` in `EngineWndProc` (`0x417c80`) | 2 (codegen-coupled form) | Reference `ref/rea/ida/ENGINE/asm/417C80.asm` emits a plain dword zero store `0x417d74 mov [esp+1Ch+Rect.left], 0`; the value is bit-identical to `Rect.left = 0`. With both `Rect.left = 0;` and `Rect.top = 0;` VC6 promotes the integer zero constant candidate above `lParam` and changes the register map (`wParam=ebp`, `lParam=ebx`), whereas the float-typed zero store emits the same `mov dword ptr [esp+0Ch], 0` with the reference map `wParam=ebx`, `Msg=esi`, `lParam=edi` and the exact 100.00% row (`notes/ENGINE.md:2872-2878`). |
| Packed-BSP byte-offset boundary helpers: `g07_parse.cpp:33-36` `BspNodeAtByteOffset(BspNode *base, dword byteOffset)` (`byteOffset + reinterpret_cast<dword>(base)`) and `:38-41` `BspNodeFromWordCursor(dword *cursor)` (`reinterpret_cast<BspNode *>(cursor)`) | 1, 7 | `GEOMETRY::LoadGeometry` (`0x403db0`, 100.00%) walks the reference packed BSP node stream with a dword word-cursor and byte offsets; the pointer-to-integer form is a boundary view, not array byte-walking. The clean byte-pointer form swapped the two `add` operands and dropped the row 1.0 -> 0.995781 (`notes/ENGINE.md:3934-3935`); the typed `dword` cursor view and integer offset helper are preserved to reproduce the reference instruction order. |

### 8.4. MAP (L-MAP)

The L-MAP batch audited every MAP candidate from the fresh module scan (103 candidates: r1 7, r2 3, r6 82, r7 3, r8 8). 83 candidates were fixed and 20 remain as explicitly documented exceptions below (scanner keeps them `candidate`; no blanket suppression was added). Fixed categories: rule 1 7 (typed `MESSAGE_CURSOR`/`dword *` cursor reads in `CMainMap::ProcessMessage(LPBYTE)` and typed element address `&source[1]` in `SplitTemplateToken`/`MapSplitToken`), rule 2 3 (`unusedRect1-3` -> `spriteRectA-C` in `MapCreateTextBox`), rule 6 62 (`catch (int e)` -> `catch (int exceptionCode)` in 50 handlers across 9 MAP source files; `MAP_EDITBOX_LAYOUT::x1..y3` fields and the 8 parsed `MapCreateTextBox` locals -> `scrollUpX/Y`, `scrollDownX/Y`, `editBoxX/Y`), rule 7 3 (the same two `&source[1]` expressions plus `payload += sizeof(dword)` in `MAP::ProcessMessage(LPBYTE)`), rule 8 8 (named decimal pattern/reputation constants replacing `0x14/0x15/0x10/0x23/0x1E` arithmetic offsets).

New MAP constants (all decimal UPPER_SNAKE, `MAP.h`): `:75-77` `MAP_REPUTATION_FLOOR 35`, `MAP_REPUTATION_MUTINY_THRESHOLD 30`, `MAP_MESSAGE_HEAD_DWORD_COUNT 4`; `:107-110` `MAP_PATTERN_FIXED_MAX 20`, `MAP_PATTERN_RANDOM_BASE 21`, `MAP_PATTERN_FLEET_BASE 16`, `MAP_PATTERN_FLEET_VARIANT_COUNT 3`. `MAP_REPUTATION_FLOOR`/`MAP_REPUTATION_MUTINY_THRESHOLD` clamp the negative reputation in `CMainMap::TryBuntInSea`/`TryBunt` (`10_cmainmap5.cpp`); `MAP_MESSAGE_HEAD_DWORD_COUNT` advances the typed `dword *` message cursor by the 4-dword `MESSAGE_HEAD`; `MAP_PATTERN_FIXED_MAX`/`MAP_PATTERN_RANDOM_BASE` are used by `LoadPatterns` (`mapIndex > MAP_PATTERN_FIXED_MAX`) and `GetNationFromLayer` (`*pattern <= MAP_PATTERN_FIXED_MAX`, `rand() % m_patternCount2 + MAP_PATTERN_RANDOM_BASE`); `MAP_PATTERN_FLEET_BASE`/`MAP_PATTERN_FLEET_VARIANT_COUNT` replace the `rand() % 3 + 0x10` fleet-pattern selection in `MapSailAndEvent` (`10_cmainmap6.cpp`). All replacements compile to the same immediates and all MAP rows stay identical to the baseline.

Rule 1/7 codegen notes: rewriting `CMainMap::ProcessMessage(LPBYTE)` with `MESSAGE_PAYLOAD_CURSOR` methods inserted extra temporary slots and enlarged the frame (`0x40` vs `0x30`), dropping the row 1.0 -> 0.826347; assigning the payload pointer from `payload.word.secondWord` in `MAP::ProcessMessage(LPBYTE)` changed the prologue/register roles and dropped it 1.0 -> 0.732824. The clean typed `dword *cursor` with `MAP_MESSAGE_HEAD_DWORD_COUNT` and `(int)*cursor`/`*cursor`/`++cursor` reproduces the reference `CMainMap::ProcessMessage(LPBYTE)` body exactly (`ref/rea/ida/MAP/asm/10007980.asm`, `notes/map.md:671-719`), and `payload += sizeof(dword)` preserves the reference `lea edi,[eax+0x10]; add edi,4` in `MAP::ProcessMessage(LPBYTE)` (`1000A420.asm`, `notes/map.md:974-995`). `(char *)&source[1]` in `SplitTemplateToken`/`MapSplitToken` keeps the exact `lea eax,[esi+1]` return shape (`10010D80.asm`/`1000E680.asm`, `notes/map.md:2627-2646,2905-2930`). The 50 `exceptionCode` catch renames, the 12 `MAP_EDITBOX_LAYOUT` field/local renames and the three `spriteRectA-C` renames produce zero row changes (all MAP rows equal baseline).

Documented MAP exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Reference callback parameter names: `MAP.h:229-232,234` declarations and `10_cmainmap5.cpp:337,430,469,515,562` definitions (`CButton *b`, `CEdit *e`, `char *Temp`) | 6 | Real original parameter names proven by the reference trace strings `g_logButtonCallback`/`g_logEditCallback`/`g_logEditMessagesCallback`/`g_logEditAnchorCallback`/`g_logEditIslandCallback` (`0_data.cpp:51-56`: `"void CMainMap::ButtonCallback(CButton *b, char *Temp)"`, `"void CMainMap::EditCallback(CEdit *e, char *Temp)"`, and the three sibling edit callbacks), `docs/ref-strings-functions.md` and `notes/map.md` naming rechecks (`:12-29`, `:136-138`, `:1056-1059`, `:1912`, `:2976`); AGENTS rule 6 allows real names from `ref/`. Scanner reports 10 `placeholder_name` (`Temp`) and 10 `single_letter_name` (`b`/`e`) candidates; these callback signatures stay unchanged. |
| Reference dead-store local `argument`: `10_cmainmap4.cpp:111,120,157` (`dword argument` in `CMainMap::ProcessMessage(LPBYTE)`) | 2 | Reference `10007980.asm` `0x10007a20 mov edx,[eax]; 0x10007a22 mov [ebp-0x24],edx` (repeated at `0x10007adc`) writes the local stack slot with no read; the original code stores the payload dword into `argument` and never consumes it. Removing the store changes the frame/live-range layout and drops the already-exact row; it is preserved as the original dead-store shape (not a register-shaping dummy: the store and slot are present in `ref/`). |
| Reference dead-store local `sourceText`: `10_cmainmap5.cpp:438,478` (`const char *sourceText` in `EditCallback`/`EditMessagesCallback`) | 2 | Reference `10009270.asm` `0x100092f1 mov [ebp-0x124],eax` and `10009480.asm` `0x10009523 mov [ebp-0x124],eax` write the local from `e->m_mode == 1 ? e->m_maskedText : e->m_text` with no read of `var_124`; the shipped code computes and stores the pointer then ignores it. Preserved as the original dead-store local; the clean read-only expression is not reconstructed because the reference explicitly retains the store/slot. |
| Reference dead-store local `initial`: `10_cmainmap6.cpp:180` (`int initial = 1;` in `MapSailAndEvent`) | 2 | Reference `10005640.asm` `0x1000590e/13 mov edi,1; mov [ebp-0x55C],edi` initializes `var_55C` with no later read; the local name/slot is part of the reference frame/hash placement (`notes/map.md:2848`). Preserved as the original dead initialization, not a new unused dummy. |
| Reference dead-store local `roll` and empty `rand()` loop: `10_cmainmap3.cpp:377-385` (`int roll = rand() % 2; ... roll = 0;` and `for (int j = i; j < i + rand() % 4; ++j) {}` in `StartNewSector`) | 2 | Reference `100048B0.asm` `0x10004bae..0x10004be0` calls `_rand` and stores `[ebp-0x184]` (`roll`) without reading it (second branch stores 0 at `0x10004be0`); the following loop `0x10004bef..0x10004c0d` only increments its counter and calls `_rand`. Both the dead local and the empty timing/random-advance loop are original reference code, preserved for exact statement/branch parity. |

MAP headers (`MAP.h`, `MAP_data.h`, `MAP_ui_manager.h`) are not included by external modules; only MAP sources were rebuilt and remeasured. No original-engine bug was identified by these style-only changes, no source comments were added, and scanner/tests were not changed. Verification: MAP accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target MAP --skip-build` parity `.text 0x1912a`; `update_html.py --include-exact MAP` regenerated `MAP.html`/`MAP_full.html` and `index.html`; all 210 canonical JSON reports match `baseline-style-audit` semantically (0 row/matching/diff differences; timestamps/source snippets are the only differences, with only the 3 changed MAP residue source snippets updated); MAP 199/199, overall 4632/4632, 99.361729%; MAP `datacmp` 0 issues (`197` variables), `verexp` empty, `annotations_lint --strict` clean, pytest 177 passed, `git diff --check` clean, final scan `%TEMP%\opencode\style-audit-after-map.json` (`MAP` candidate 20, all documented above; total candidate 1072).

### 8.5. STATUS (L-STATUS)

The L-STATUS batch audited every STATUS candidate from the fresh module scan
(74 candidates: r1 5, r2 1, r5 2, r6 61, r7 1, r8 4). 11 candidates were fixed
and 63 remain as explicitly documented exceptions below (scanner keeps them
`candidate`; no blanket suppression was added). Fixed categories: rule 1 5
(typed `MESSAGE_CURSOR` header read in `STATUS::ProcessMessage(LPBYTE)` and
typed `POINT *cursorPoint` reads in `CButton::ProcessMessage`), rule 5 2
(`found_ship` goto/label in `STATUS::Execute` replaced by a structured
`for (i = 0;; ++i)` search-exit loop with the same reference branch layout),
rule 7 1 (`src += 2`/`size -= 2` in `CLogBook::LoadFile` ->
`STATUS_LOG_LINEBREAK_PAIR_LENGTH`), rule 8 3 (`CSGoods::m_scrollData[0x54]` ->
`STATUS_GOODS_SCROLL_DATA_CAPACITY 84`; `0x14` in `CLogBook::Start` and
`CLogBook::ListPages` -> decimal constants).

New STATUS constants (all decimal UPPER_SNAKE): `STATUS.h:57-59`
`STATUS_LOG_LINEBREAK_PAIR_LENGTH 2`, `STATUS_LOG_WRAP_MARGIN 20`,
`STATUS_LOG_LAST_PAGE_OFFSET 20`; `s_goods.h:9`
`STATUS_GOODS_SCROLL_DATA_CAPACITY 84`. `STATUS_LOG_LINEBREAK_PAIR_LENGTH`
replaces the two-character LF/CR pair step in `CLogBook::LoadFile`
(`src +=`/`size -=`, reference `add ecx,2`/`sub esi,2` at
`ref/rea/ida/STATUS/asm/10001E50.asm`); `STATUS_LOG_WRAP_MARGIN` is the
`2 * pageWidth - 20` wrap margin in `CLogBook::ListPages` (reference
`lea ebx,[edx+edx-14h]` at `10001F20.asm:0x10001fa6`, the same 20-pixel margin
as `CEdit::Layout`); `STATUS_LOG_LAST_PAGE_OFFSET` is the `m_lineCount + 20`
initial `m_firstLine` bias in `CLogBook::Start` (reference `add eax,14h` at
`10001C90.asm:0x10001d03`) that makes `NewPage(0)` clamp to the last spread;
`STATUS_GOODS_SCROLL_DATA_CAPACITY` preserves the 0x54-byte `CSGoods::m_scrollData`
layout buffer passed to `STATUS_CreateScroll` (the reference helper ignores that
sixth `void *` argument, `10006C90.asm`; `docs/original-engine-bugs.md` #17
already records the separate eight-conversion `sscanf` defect).

Rule 1/2/5/7/8 codegen notes: `MESSAGE_HEAD head =
((MESSAGE_CURSOR *)pMData)->head;` with `#include "message_cursor.h"`
(`s_status.cpp:10,366`) reproduces the reference 16-byte header copy at
`0x100050F0`; `POINT *cursorPoint = (POINT *)point;` and
`*cursorPoint`/`cursorPoint->x/y` (`u_control.cpp:154-209`) follow the
already-audited MAP/MENU typed-cursor pattern and keep `CButton::ProcessMessage`
(`0x1000EFA0`) exact. Replacing the `goto found_ship` search-exit in
`STATUS::Execute` with `for (i = 0;; ++i) { if (i >= g_data->m_shipCount) {
i = -1; break; } if (!_strcmpi(...)) break; }` reproduces the reference
`jge`/`jz`/`inc`/`jmp` layout (`10004AE0.asm:0x10004bc4-0x10004bfe`) and keeps
the row unchanged at 98.92% with identical diff chunks. The new decimal
constants compile to the same immediates and all STATUS rows remain equal to
the baseline.

Documented STATUS exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Reference method/callback parameter names: `STATUS.h:194`/`z_late.cpp:21` `CLogBook::SetCurrentQuest(long q)`; `STATUS.h:196`/`c_logbook.cpp:198` `CLogBook::ListPages(char *t)`; callback declarations `STATUS.h:198-199`, `s_chest.h:23-25`, `s_goods.h:34-37`, `s_ship.h:61-63`, `s_stuff.h:53-54` and definitions `c_logbook.cpp:444,503`, `s_chest.cpp:450,620,701`, `s_goods.cpp:508,601,640,762`, `s_ship.cpp:478,544,584`, `s_stuff.cpp:833,1024` (`CButton *b`, `CEdit *e`, `CScroll *s`, `char *Temp`) | 6 | Real original parameter names proven by reference trace strings: `"void CLogBook::SetCurrentQuest(long q)"` (0x1001d174), `"CLogBook::ListPages(char *t)"` (0x1001d1c0), `"CLogBook::ButtonCallback(Cbutton *b, char *Temp)"` (0x1001d290), `"CLogBook::EditHelpCallback(CEdit *e, char *Temp)"` (0x1001d2c4), `CSChest` (`0x1001d5e4`/`0x1001d728`/`0x1001d764`), `CSGoods` (`0x1001d910`/`0x1001d948`/`0x1001d980`/`0x1001da00`), `CSShip` (`0x1001db94`/`0x1001dbc8`/`0x1001dbfc`) and `CSStuff` (`0x1001de60`/`0x1001de90`) at `sd1_source/STATUS/0_data.cpp:11-12,27-29,41-43,53,61,79-80,85,87,92,94`, `docs/ref-strings-functions.md:796,798,804-805,821-828,839-844,855-857,873-874`, and `notes/status.md` naming rechecks (`:388-401,1205-1224,1243-1264,1429-1495,1539-1573,1696-1705`); AGENTS rule 6 allows real names from `ref/`. Scanner reports 28 `placeholder_name` (`Temp`) and 30 callback `single_letter_name` (`b`/`e`/`s`) plus 2 method `single_letter_name` (`q`/`t`), all unchanged. |
| Required parse sink for first INI field: `i_create.cpp:12` `int ignored;` in `STATUS_GetIniRect` | 2 | The reference `STATUS_GetIniRect` (`0x100049d0`) runs `sscanf(value, "%d,%d,%d,%d,%d", ...)` with five live destination pointers (`100049D0.asm:0x100049f6-0x10004a99`) and never reads the first parsed int (`notes/status.md:1184-1204`); `flags`/`surface` and the first parsed value are unused by the reference body. `ignored` is a required `%d` destination (a real sscanf output, not an artificial register-allocation dummy); keeping the reference format string and argument shape preserves the exact 100% row. |
| Virtual slot name: `z_late.cpp:115` `UI_PANEL::v8(dword)` | 6 | Virtual-slot PDB/catalogue/vtable identity `?v8@UI_PANEL@@UAEXK@Z` at `0x10001660`; same documented exception as §8.1 `UI_PANEL::v8`/`v9` (`notes/status.md:77-78,103-104`); renaming breaks the annotation/vtable/PDB match. |
| Flexible-tail layout member: `STATUS.h:128` `STATUS_TAVERN_INFO m_entries[1];` in `STATUS_TAVERN_LIST` | 8 | Classic trailing `[1]` flexible member after `int m_count`, indexed as `list->m_entries[i]` in `STATUS::Execute` (`s_status.cpp:211,216`) for the variable-length world tavern table; same class as §8.1 `MESSAGE_*::text[1]`/`items[1]` and §8.3 `BspNode::m_ids[1]`; a capacity constant would imply a fixed one-entry capacity and change the layout contract. |

STATUS headers (`STATUS.h`, `STATUS_data.h`, `s_chest.h`, `s_goods.h`,
`s_ship.h`, `s_stuff.h`) are not included by external modules; only STATUS
sources were rebuilt and remeasured. No new original-engine bug was identified
by these style-only changes (existing #7, #15, #17 remain preserved); no source
comments were added and scanner/tests were not changed. Verification: STATUS
accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target STATUS
--skip-build` parity `.text 0x1b19a` bytes on both sides;
`update_html.py STATUS --include-exact` regenerated `STATUS.html`,
`STATUS_full.html`, `STATUS.json`, `STATUS_full.json`, and `index.html`; all
210 canonical JSON reports match `baseline-style-audit` semantically (0
row/matching/diff differences; only the changed `STATUS::Execute` residue
source snippet updated; the other 208 JSON files untouched); STATUS 229/229,
overall 4632/4632, 99.361729% (STATUS Accuracy/Progress 99.965528% / 99.97%
displayed); STATUS `datacmp` 0 issues (`212` variables), `verexp` empty,
`annotations_lint --strict` clean, pytest 177 passed, `git diff --check`
clean, final scan `%TEMP%\opencode\style-audit-after-status.json` (`STATUS`
candidate 63, all documented above; total candidate 1061).

### 8.6. CORE (L-CORE)

The L-CORE batch audited every CORE candidate from the fresh module scan
(98 candidates: r1 29, r5 4, r6 11, r7 29, r8 25). 72 candidates were fixed
and 26 remain as explicitly documented exceptions below (scanner keeps them
`candidate`; no blanket suppression was added). Fixed categories: rule 1 29
(28 raw payload reads in `LCORE::ProcessMessage(LPBYTE)` plus the byte-pointer
cast offset in `CORE_ExtractIniToken`), rule 6 11 (`catch (int e)` ->
`catch (int exceptionCode)`), rule 7 29 (the same 28 payload pointer steps
plus the `CORE_ExtractIniToken` byte array arithmetic), rule 8 3
(`literal_array_extent` in `CORE.h`).

New CORE constants (all decimal UPPER_SNAKE, `CORE.h:59-60`):
`CORE_NODE_DATA_WORD_COUNT 54` for `CORE_UI_NODE::data` (`CORE.h:304`) and
`CORE_CHAR_RECORD::data` (`CORE.h:313`), and
`CORE_TOWN_RECORD_DATA_WORD_COUNT 4` for `CORE_TOWN_RECORD::data`
(`CORE.h:332`). Both 54-word blocks are the persisted character/node data
words copied between `g_coreTable.chars[playerIdx].data` and the UI node in
`LCORE::LoadCharacters`/`SaveGame`/`LoadGame` (`g_lcore.cpp:482-489`,
`i_save.cpp:943`); the town record persists the 4-word land node subset
(`i_save.cpp:664,926`, `g_lcore.cpp:549`). Layout and dimensions are
unchanged. The legacy `g_defaultIniValue[16]` was already converted in
B2.2 (`CORE_INI_DEFAULT_VALUE_CAPACITY 16`).

Rule 1/6/7/8 codegen notes: in `LCORE::ProcessMessage(LPBYTE)`
(`h_lcore.cpp`) the 28 payload reads use typed `reinterpret_cast` reads
(`*reinterpret_cast<dword *>(payload)`, `int *`, `PLAYER **`) and all 28
`payload += 4` steps were replaced with `payload += sizeof(dword)`; this keeps
the reference `mov reg,[eax]; add eax,4; mov [ebp+var_164],eax` shape and the
existing header `MESSAGE_CURSOR` reads from Batch K1 (`message_cursor.h`). All
121 CORE report rows remain equal to the baseline (row
`LCORE::ProcessMessage` stays 89.913089%); the alternative named
`MESSAGE_CURSOR *message`/cursor-object forms raised the frame and dropped the
row (Batch K1 note in `notes/core.md`), so typed per-field reads preserve the
reference codegen and alignment/UB behaviour. In `c_idf.cpp:116`,
`CORE_ExtractIniToken` now returns `const char *` and returns
`source + 1 : source` without a C-style byte-pointer cast/offset; its only
caller `LOCALIZED_PATH::ResolveIni` stores the result in `const char *cursor`.
The 11 `catch (int e)` handlers in `f_lcore.cpp:189,330,467`,
`g_lcore.cpp:69,158,279,364,572,699,756` and `h_lcore.cpp:533` were renamed to
`exceptionCode` (same convention as MAP/STATUS; no reference trace string names
catch locals). The new decimal constants compile to the same immediates and
all CORE rows stay identical to the baseline.

CORE headers (`CORE.h`, `CORE_data.h`, `b_run_internal.h`) are not included by
any external module; only CORE sources were rebuilt and remeasured. No new
original-engine bug was identified by these style-only changes (existing CORE
entries preserved); no source comments were added and scanner/tests were not
changed. Verification: CORE accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target CORE --skip-build` parity `.text 0x1564a` bytes on
both sides; `update_html.py --include-exact CORE` regenerated `CORE.html`,
`CORE_full.html`, `CORE.json`, `CORE_full.json` and `index.html`; all 210
canonical JSON reports match `baseline-style-audit` semantically (0
row/matching/diff differences; timestamps/source snippets are the only
differences; other 208 canonical JSON untouched); CORE 114/114 implemented,
98.88% / 98.88% (all 121 rows equal baseline), overall 4632/4632, 99.361729%;
CORE `datacmp` 76 variables / 1 pre-existing issue `g_eventNames` (0 new),
`verexp` empty, `reccmp-vtable` 7/100%, `annotations_lint --strict` clean,
pytest 177 passed, `git diff --check` clean, final scan
`%TEMP%\opencode\style-audit-after-core.json` (`CORE` candidate 26, all
documented below; total candidate 989).

Documented CORE exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Shared lookup/error join in `CORE_SCRIPT::LoadRecordByName`: `d_player.cpp:551,563,578` `goto check` and `:568` `check:` (`:554,558` `goto fail` and `:576` `fail:` are cleanup-exempt) | 5 | Reference `0x1000ecb0` shares the early `xor ebx,ebx; jmp check` fail tail at `0x1000eccd` for m_isOpen/header/CreateFile and keeps the inline ReadFile-fail tail; documented compiler block-layout tie-break with C2 CFG relayout/probe audit (`notes/core.md:1306-1355`). A clean structured `if/else` rewrite was retested in this batch and dropped the row 95.88% -> 86.73% (semantics preserved otherwise), so the reference-matching goto form is kept. |
| Structural serialization dword cursor steps: `d_player.cpp:223,225,227,229,231,233,235,237,239,241,243` (`PLAYER::SaveRecord`) and `:261,263,265,267,269,271,273,275,277,279,281` (`PLAYER::LoadRecord`) `cursor += sizeof(member) / sizeof(dword);` | 8 | Byte-to-dword advances over typed field blocks copied against the fixed `PLAYER_RECORD` record layout (not array extents or capacity); reference `0x1000e570`/`0x1000e6a0` is instruction-identical to sibling `CHARACTER_EDITOR` `SerializeData`/`DeserializeData` (`notes/core.md:1389-1414`). Helper/typed-cursor rewrites regressed both rows (`notes/core.md:1846`; SaveRecord 1.0 -> 0.903226, LoadRecord 1.0 -> 0.783784), so these structural steps stay; per-member capacity constants would misstate the layout contract. |

### 8.7. nsea (L-nsea)

The L-nsea batch audited every nsea candidate from the fresh module scan
(62 candidates: r1 4, r5 5, r6 39, r7 6, r8 8). 45 candidates were fixed and
17 remain as explicitly documented exceptions below (scanner keeps them
`candidate`; no blanket suppression was added). Fixed categories: rule 1 4
(the four `sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *) - 1` rows were scanner
false positives from `sizeof(NSEA_GRID_CELL *)` being read as a pointer cast;
grouping the quotient as
`(sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *)) - 1` removes the false cast
match with identical code), rule 6 36 (all 31 numbered names and 5
single-letter names), rule 7 5 (four pointer increments and `FFT2D` `++col`),
rule 8 none. There were no rule 2/3/4 candidates.

New nsea constant (decimal UPPER_SNAKE, `NSEA.h:18`):
`NSEA_CORRECTION_VERTEX_STRIDE 2` for the every-second-vertex lattice step in
`AddRowCorrection` (`b_nsea.cpp:1017,1044,1088`, replacing `vertex += 2`).
Rule 6 fixes: `NSEA_TRI::a/b/c` -> `vertexA/vertexB/vertexC` (`NSEA.h:114-116`,
layout/offsets unchanged); `CalcDistanceFactor(CVECTOR point)` synced with its
definition (`NSEA.h:179`); `FillPatchVertices` parameters `originX/originZ`
(`NSEA.h:195`, `b_nsea.cpp:806`); `BuildPatch` locals `originX/originZ`,
`innerBandCount` (`b_nsea.cpp:1248-1249,1370`); `UpdateTransform`
`originBlockSpan` (`b_nsea.cpp:185`); `UpdateLodLevels` `logTwo`
(`b_nsea.cpp:352`); `ColorizeVertices` `normal` (`b_nsea.cpp:776`);
`FillPatchVertices` interpolated grid locals
`leftColumn/leftCell/leftHeight/leftHeightStep/leftNormalX/leftNormalXStep/leftNormalZ/rightColumn/rightCell/rightHeight/rightHeightStep/rightNormalX/rightNormalXStep/rightNormalZ/rightNormalZStep`
(`b_nsea.cpp:881-934,953-955`) and edge locals
`edgeCell/nextEdgeCell/edgeHeight/edgeHeightStep/edgeNormalX/edgeNormalXStep/edgeNormalZ/edgeNormalZStep`
(`b_nsea.cpp:970-989`); `AddColumnCorrection` `rowCell/nextRowCell`
(`b_nsea.cpp:1163-1170`); `c_noise.cpp` `radiusSquared` (`:73`),
`oppositeCos`/`oppositeSin` (`:240-244`). Rule 7 fixes:
`FillPatchVertices` row rewind `vertex += 1 - (cells + 1)` ->
`vertex -= cells` (`b_nsea.cpp:961`); `FFT2D` `col += 1` -> `++col`
(`c_noise.cpp:198`).

Rule/codegen notes: all 73 nsea report rows stay equal to the baseline
(69/69 implemented, 93.72% / 93.72%; overall 4632/4632, 99.361729%). A clean
structured `bool subdivide` rewrite of `GeneratePatch` retested in this batch
dropped that row 100.00% -> 97.43% and module accuracy 93.72% -> 93.69%; the
reference-matching shared `goto subdivide` form is kept. The structural
`gridBase`/`gridLevel` pointer walks preserve the reference codegen; direct
`m_lods[layer].m_grids[level]` and `NSEA_LOD *` rewrites previously regressed
all four rows (FillPatchVertices 0.310766 -> 0.310268/0.291759,
AddRowCorrection 0.637037 -> 0.545906/0.579208, AddColumnCorrection 0.749403
-> 0.464455/0.472554, AddCornerVertex 1.0 -> 0.507614/0.505155;
`notes/nsea.md` H4/P3). `b_nsea.cpp:1441` `cells + rowLen * 2` is a
triangle-band vertex index, not a byte/pointer stride; the scanner misreads
`(cells + 1) * cells` (`b_nsea.cpp:1742`) as a pointer declaration, so it is
documented as a false positive.

Documented nsea exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Conventional matrix field: `NSEA.h:44` `NSEA_MAT3::m[NSEA_MATRIX_ELEMENT_COUNT]` | 6 | 3x3 matrix storage named `m` (9 floats), same class as `GAME_MATRIX::m[16]`/`ENGINE_MATRIX4::m` in §8.1/§8.3; layout/indexing fixed by `Mat3MulVec`/`Mat3MulMat`/`Mat3Scale` (`notes/nsea.md:41-44`). |
| Conventional UV fields: `NSEA.h:106-107` `NSEA_VERTEX::u/v` | 6 | D3D vertex texture coordinates in the fixed 0x28-byte `NSEA_VERTEX` layout (`CVECTOR pos`/`normal`, `u`, `v`, `diffuse`, `specular`) used by `ColorizeVertices`/`BuildPatch`; same convention as `TEXTURED_FACE`/`ENGINE_TL_VERTEX::u/v` in §8.1/§8.3 (`notes/nsea.md:43-45,80-97`). |
| Shared subdivide goto/label in `GeneratePatch`: `b_nsea.cpp:644,656,668,680` `goto subdivide` and `:739` `subdivide:` | 5 | Reference `0x10002f40` (`ref/rea/ida/nsea/asm/10002F40.asm`) shares the subdivide block from the four `0xff` neighbour checks and matches exactly at 100.00%; a clean structured `bool subdivide` rewrite retested in this batch dropped the row 100.00% -> 97.43% and module accuracy 93.72% -> 93.69% (`notes/nsea.md:79-85` and style audit section). Reference-matching jump structure kept. |
| Structural `NSEA_LOD` grid pointer walk: `b_nsea.cpp:1002,1003,1106,1108,1194,1196,1239,1241` `gridBase += sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *);` and `gridLevel += (sizeof(NSEA_LOD) / sizeof(NSEA_GRID_CELL *)) - 1;` | 8 | Typed `NSEA_GRID_CELL **` walk over `m_lods[].m_grids[]` in `FillPatchVertices`, `AddRowCorrection`, `AddColumnCorrection` and `AddCornerVertex`; the structural stride equals adjacent `NSEA_LOD::m_grids` row offsets and is not an array extent/capacity. Direct indexing and `NSEA_LOD *` rewrites regressed all four rows (`notes/nsea.md:239-259`, H4/P3 evidence). The rule-1 false positive on the `sizeof(type *)` cast match is removed by the quotient parentheses. |
| Numeric-stride false positive: `b_nsea.cpp:1441` `int innerVertex = cells + rowLen * 2;` | 7 | Triangle-band vertex index `cells + 2*rowLen`; the scanner treats multiplication `(cells + 1) * cells` at `b_nsea.cpp:1742` as a pointer declaration and then flags `cells + rowLen * 2` as a numeric stride. There is no byte-walking or pointer stride; `BuildPatch` reference body (`ref/rea/ida/nsea/asm/10004220.asm`) and its residue are preserved (`notes/nsea.md:86-104`). |

`NSEA.h` is not included by any external module (verified across
`sd1_source/`); only nsea sources were rebuilt and remeasured. No new
original-engine bug was identified by these style-only changes (existing nsea
entries preserved), no source comments were added and scanner/tests were not
changed. Verification: nsea accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target nsea --skip-build` parity `.text 0x8c82` bytes on
both sides; `update_html.py --include-exact nsea` regenerated `nsea.html`,
`nsea_full.html`, `nsea.json`, `nsea_full.json` and `index.html`; all 210
canonical JSON reports match `baseline-style-audit` semantically (0
row/matching/diff differences ignoring timestamp/source; only nsea reports
changed, other 208 canonical JSON untouched); nsea 69/69 implemented, all 73
rows equal baseline (93.72% / 93.72%), overall 4632/4632, 99.361729%; nsea
`datacmp` 5 variables / 0 issues, `verexp` empty, `reccmp-vtable` 4/100%,
`annotations_lint --strict` clean, pytest 177 passed, `git diff --check` clean,
final scan `%TEMP%\opencode\style-audit-after-nsea.json` (nsea candidate 17,
all documented above; total candidate 944).

### 8.8. TOOLS_TACTIC (L-TOOLS_TACTIC)

The L-TOOLS_TACTIC batch audited every TOOLS_TACTIC candidate from the fresh
module scan (43 candidates: r6 42, r7 1). All 43 candidates were fixed and none
remain (the scanner reports `TOOLS_TACTIC: candidate=0, likely_exempt=77`; no
blanket suppression was added). Fixed categories: rule 6 42 (40 `w`/`h`
factory-coordinate parameters in 10 declarations and definitions renamed to
`width`/`height`; `TACTIC::Realize` parameters `a`/`b` renamed
`DeltaTime`/`viewportCode`), rule 7 1 (`sector += 3` ->
`sector += TACTIC_SECTOR_TRIANGLE_FACE_COUNT`).

New TOOLS_TACTIC constant (decimal UPPER_SNAKE, `TOOLS_TACTIC.h:24`):
`TACTIC_SECTOR_TRIANGLE_FACE_COUNT 3`, the three faces of a sector triangle.
It is used by the `TACTIC::Realize` sector loop (`e_draw.cpp:237,241`) and the
`TACTIC::Init` sector loops/indexing (`d_entity.cpp:41,45,47-72`), replacing
the literal `3`; layout and immediates are unchanged.

Rule 6/7 renames and codegen notes: `TOOLS_TACTIC.h:81` and `e_draw.cpp:175`
declare/define `TACTIC::Realize(dword DeltaTime, long viewportCode)`, matching
the base signature `Entity::Realize(dword DeltaTime, long viewportCode)` in
`COMMON_H/entity.h:33`; the ten `Create*Control` factories
(`TOOLS_TACTIC.h:203-214`; definitions
`b_ui.cpp:15,43,74,102,133,161-162,192,220,248-249,278`) rename `w`/`h` to
`width`/`height` (the conventional `x`/`y` coordinate parameters stay
unchanged and are `likely_exempt` `conventional_coordinate_name`). All 41
module rows remain equal to the baseline (`TACTIC::DrawShips` 90.66%,
`TACTIC::Realize` 90.36%, 41/41 implemented); the reference sector loop
`add esi, 0x60` (`ref/rea/ida/TOOLS_TACTIC/asm/100037A0.asm`) is preserved.

No TOOLS_TACTIC candidate remains as a documented exception. The existing
`likely_exempt` rows (`conventional_coordinate_name` x/y, `unk_*`/layout
placeholders, local scratch arrays, cleanup goto/labels) are unchanged and
covered by section 4. TOOLS_TACTIC headers (`TOOLS_TACTIC.h`,
`TOOLS_TACTIC_strings.h`) are not included by any external module (verified
across `sd1_source/`); only TOOLS_TACTIC sources were rebuilt and remeasured.
No new original-engine bug was identified by these style-only changes, no
source comments were added and scanner/tests were not changed. Verification:
TOOLS_TACTIC accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py
--target TOOLS_TACTIC --skip-build` parity `.text 0xb0f0` bytes on both sides;
`update_html.py --include-exact TOOLS_TACTIC` regenerated `TOOLS_TACTIC.html`,
`TOOLS_TACTIC_full.html`, `TOOLS_TACTIC.json`, `TOOLS_TACTIC_full.json` and
`index.html`; all 210 canonical JSON reports match `baseline-style-audit`
semantically (0 row/matching/diff differences ignoring timestamp/source; only
the changed `TACTIC::Realize` residue source snippet updated, the other 208
canonical JSON untouched); TOOLS_TACTIC 41/41, overall 4632/4632, 99.361729%;
TOOLS_TACTIC `datacmp` 37 variables / 0 issues, `verexp` empty,
`annotations_lint --strict` clean, pytest 177 passed, `git diff --check`
clean, final scan `%TEMP%\opencode\style-audit-after-tools-tactic.json`
(TOOLS_TACTIC candidate 0, likely_exempt 77; total candidate 901).

### 8.9. TOWN (L-TOWN)

The L-TOWN batch audited every TOWN candidate from the fresh module scan
(18 candidates: r3 11, r6 6, r8 1; before summary candidate=901). 14
candidates were fixed and 4 remain as explicitly documented exceptions below
(scanner keeps them `candidate`; no blanket suppression was added). Fixed
categories: rule 3 11 (all nested `static_cast` chains in `shipyard.cpp` and
`trade.cpp`), rule 6 3 (`UI_2D::CreateButton` local `w` -> `button`,
`TWN_DrawText` local `w` -> `textWidth`, `TWN_SHIPYARD::SelectItem` local
`diff0` -> `priceDifference`), rule 8 0.

Rule 3 fixes (single semantic cast or implicit promotion, identical codegen):
`shipyard.cpp:512` `static_cast<int>(classModifier * 0.5f)`;
`shipyard.cpp:1056` `static_cast<short>((wParam + 0u) >> 16)`;
`shipyard.cpp:1086` `static_cast<int>(m_hullTarget * static_cast<float>(g_selectedShip->m_ship.m_hullMax) * 0.01f)`;
`trade.cpp:308` removed the redundant outer `static_cast<float>`;
`trade.cpp:345` removed the inner `static_cast<float>` from the int/float
division; `trade.cpp:379` `float priceDelta = static_cast<int>(g_priceModifier + g_tradeSkillBonus);`;
`trade.cpp:380` `static_cast<int>(buy - (price - buy) * priceDelta * 0.01f)`;
`trade.cpp:381-383` `static_cast<int>((...m_buyPrice - ...m_sellPrice) * priceDelta * 0.01f + ...m_sellPrice)`;
`trade.cpp:566-567` `static_cast<int>(goods[i].m_weight * static_cast<float>(TradeSelectedShip()->m_ship.m_goods[i]) * 0.05f + total)`;
`trade.cpp:574` `static_cast<int>(m_quantity * static_cast<float>(m_goods[m_selectedRow].m_weight) * sign * 0.05f + total)`;
`trade.cpp:803` `int wheel = static_cast<short>((wParam + 0u) >> 16) * 0.0083333338f;`.
The two high-word mouse-wheel extractions keep the reference
`shr eax, 10h; movsx ecx, ax` sequence (`ref/rea/ida/TOWN/asm/10006940.asm`,
`1000C9B0.asm`): plain `wParam >> 16` compiled to `sar eax, 10h` and dropped
`TWN_SHIPYARD::Input` 1.0 -> 0.994845 and `TWN_TRADE::Input` 1.0 -> 0.996183
in a trial; the single-cast unsigned-shift form restores the exact 1.0 rows.
The trade implicit int-to-float/float-to-int assignments (`trade.cpp:379,803`)
produce C4244 warnings but identical codegen and row matches. Moving the
float cast to the other int operand in `CalcShipWeight` (`trade.cpp:566,574`)
preserves the reference `fild; fimul; ...; ftol` sequence (`1000C270.asm`).

Documented TOWN exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Flexible-tail layout member: `TOWN.h:74` `TWN_REGION_ENTRY entries[1];` in `TWN_REGION_TABLE` | 8 | Classic trailing `[1]` flexible-member placeholder after `int count`; reference `TOWN::Execute` (`ref/rea/ida/TOWN/asm/10008460.asm`) starts the first entry at `lea ebx,[edi+4]` (`0x10008522`), walks 0x314-byte `TWN_REGION_ENTRY` records (`add ebx, 314h`, `0x10008542`) up to the `[edi]` count and indexes `entries[esi]` through `lea eax,[edi+ecx*4+4]` (`0x10008551-0x1000855c`); `TWN_REGION_ENTRY` is 0x314 bytes (`notes/town.md:98`). A capacity constant would imply a fixed one-entry capacity and change the layout contract; same class as §8.1 `MESSAGE_*::text[1]` and §8.5 `STATUS_TAVERN_LIST::m_entries[1]`. |
| Write-only coordinate parse sinks: `b_layout.cpp:9-11` `x2`, `y1`, `x1` in `TWN_SyncLayoutRect` | 6 | `sscanf(g_townPath->GetKey(app, key), "%d,%d,%d,%d", &entryId, &x1, &y1, &x2)` fills three coordinate destinations that are never read; only `entryId` is consumed to index `g_decorImages[entryId][0/3/2]`. Reference `ref/rea/ida/TOWN/asm/10008220.asm` passes four live stack slots (`var_3C`, `var_38`, `var_34`, `var_40` at `0x10008223-0x10008237`) and reads only `var_40` afterward (`0x1000825f`, `0x1000827b`, `0x10008299`); the neighboring `TWN_LoadLayoutRect` (`b_layout.cpp:26-31`) uses the same `"%d,%d,%d,%d,%d"` layout-rect coordinate parser (`imageId,left,top,right,bottom`). Renaming write-only coordinate sinks invents semantics not present in `ref/` and the local declaration order/stack slots preserve the 100.00% row; conventional coordinate names kept (same local-coordinate justification as section 4 rule 6). |

No new TOWN constants were needed (the only rule 8 candidate is the
flexible-tail layout member above); renames are `button`, `textWidth` and
`priceDifference`. TOWN headers (`TOWN.h`, `TOWN_strings.h`, `shipyard.h`,
`trade.h`, `trade_internal.h`) are not included by any external module
(verified across `sd1_source/`); only TOWN sources were rebuilt and
remeasured. No new original-engine bug was identified by these style-only
changes, no source comments were added and scanner/tests were not changed.
Verification: TOWN accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target TOWN --skip-build` parity `.text 0x1854a` bytes
on both sides; `update_html.py --include-exact TOWN` regenerated
`TOWN.html`, `TOWN_full.html`, `TOWN.json`, `TOWN_full.json` and `index.html`;
all 210 canonical JSON reports match `baseline-style-audit` semantically (0
row/matching/diff differences ignoring timestamp/source; only the
`TWN_TRADE::GenerateGoods` residue source snippet updated, the other 208
canonical JSON untouched); TOWN 210/210 implemented, Accuracy/Progress
99.92%, all 220 report rows equal baseline, overall 4632/4632, 99.361729%;
TOWN `datacmp` 111 variables / 0 issues, `verexp` empty, `reccmp-vtable`
10/10 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, final scan
`%TEMP%\opencode\style-audit-after-town.json` (TOWN candidate 4, all
documented above; total candidate 887).

### 8.10. NAVIGATOR (L-NAVIGATOR)

The L-NAVIGATOR batch audited every NAVIGATOR candidate from the fresh module
scan (56 candidates: r3 12, r5 4, r6 23, r7 7, r8 10; before summary
candidate=887). 47 candidates were fixed and 9 remain as explicitly documented
exceptions below (scanner keeps them `candidate`; no blanket suppression was
added). Fixed categories: rule 3 12 (cast chains replaced by existing typed
`TruncToDword`/`TruncToFloat`/`TruncToDouble` helpers or intermediate typed
locals), rule 5 2 (the `j_process.cpp` target-search goto/label rewritten with
a `matched` flag and `break`), rule 6 19 (semantic local/union/field renames),
rule 7 7 (typed triangle stride and named mip decimation factor), rule 8 7
(six new decimal constants and the `CONTAINING_RECORD` RECT_F component
stride).

New NAVIGATOR constants (decimal UPPER_SNAKE, `NAVIGATOR.h`):
`NAVIGATOR_TARGET_NAME_CAPACITY 64` for `NAV_TARGET_RECORD::name[0x40]`;
`NAVIGATOR_ISLAND_TOWN_ENTRY_REST_BYTES 720` for
`NAV_ISLAND_TOWN_ENTRY::m_rest[0x2D0]` (record stays 0x314 bytes);
`NAVIGATOR_MAP_SCRATCH_BYTES 16384` for `m_mapScratch[0x4000]`;
`NAVIGATOR_RECT_COMPONENT_COUNT 4` for the RECT_F float stride in
`NAVIGATOR::Init` (`chargeRight + i * NAVIGATOR_RECT_COMPONENT_COUNT` inside
`CONTAINING_RECORD`, preserving the reference `right` anchor and 1.0 match);
`NAVIGATOR_TRIANGLE_VERTEX_COUNT 3` for `m_compassA/B[i * 3]` in
`NAVIGATOR::Realize`; and `NAVIGATOR_MIP_DECIMATE_FACTOR 2` for the mip-chain
decimation/stride arithmetic in `NAVIGATOR::BuildMapData` (`width /= 2`,
`height /= 2`, `srcBot[col * 2]`, `top += 2`, and `4 * w` written as
`width * NAVIGATOR_MIP_DECIMATE_FACTOR * NAVIGATOR_MIP_DECIMATE_FACTOR`, with
the fourth factor for `srcOff`). Layout, types and generated code are
unchanged for all six.

Rule 3 fixes (all nested cast chains removed, identical codegen):
`e_entity.cpp:1096-1097` `textWidth` uses intermediate
`float measuredWidth = (float)m_api->MeasureCurrentText(buffer);` followed by
`textWidth = (int)measuredWidth;`; `e_entity.cpp:1100`
`DrawCurrentPageText(TruncToDword(drawX), TruncToDword(drawY), buffer)`;
`e_entity.cpp:1223-1233` `speedWidthValue`/`speedYValue`/`windWidthValue`/
`windYValue` intermediate typed floats followed by single int casts;
`h_mapui.cpp:1113-1114` `pos.x`/`pos.z` grid snap uses
`TruncToFloat(pos.x / g_gridStep) * g_gridStep` and the same for `pos.z`;
`h_mapui.cpp:1156,1158,1179,1181` angle normalization uses the existing
`TruncToDouble(...)` helper (already used by `NavNormalizeAngle` and
`UpdateCompass`) instead of `(double)(int)(...)`. A first trial using
`FloatToInt((float)MeasureCurrentText(...))` changed VC6 scheduling and
dropped `NAVIGATOR::Realize` 0.938034 -> 0.880470; intermediate typed locals
restore the reference `fild; __ftol; mov` sequence and all rows stay equal to
baseline.

Rule 5 fix: `j_process.cpp:296-308` replaces `goto target_found`/`target_found:`
with a `bool matched = false;` loop plus `break;` and `if (!matched) found = -1;`.
This matches the reference single loop-exit branch at
`ref/rea/ida/NAVIGATOR/asm/100037E0.asm` (`0x1000441f-0x10004431`); a plain
`found == targetCount` break form introduced an extra post-loop compare and
dropped `NAVIGATOR::ProcessMessage(LPBYTE)` 0.951103 -> 0.941634 in a trial.

Rule 6 fixes: `e_entity.cpp` `y1/y2/y3` -> `damageBottom0/1/2` (`:286,296,306`),
`u/v` -> `chargeU/chargeV` (`:372,377`), `y0/y1` -> `panelBottom/panelTop`
(`:1076,1077`); `g_helpers.cpp` bit-pun union `f/i` -> `floatValue/intValue`
(`:84-85`), `x0/u0` -> `clippedX/clippedU` in `BuildQuadU` (`:177-178`) and
`BuildQuadU2` (`:218-219`), `y0` -> `clippedY` in `BuildQuadRot` (`:259`);
`h_mapui.cpp` `w` -> `width` (`:343`), `x0` -> `currentMapX` (`:605`),
`y1` -> `shipMapY` (`:609`); `h_mapui_reducemip.cpp` `r/g/b` ->
`red/green/blue` (`:21-23`). Names only; declaration order, layout and codegen
are unchanged.

Rule 7 fixes: `e_entity.cpp:1191,1203` compass triangle stride uses
`NAVIGATOR_TRIANGLE_VERTEX_COUNT`; `h_mapui.cpp:350-388` mip-chain steps use
`NAVIGATOR_MIP_DECIMATE_FACTOR` (the reference `top` pointer cursor and row
pointer updates in `BuildMapData` are preserved; the earlier Batch H6
indexing rewrite that regressed 0.950783 -> 0.793757 is not reintroduced).
`e_entity.cpp:338` replaces `sizeof(RECT_F) / sizeof(*chargeRight)` with
`NAVIGATOR_RECT_COMPONENT_COUNT` inside the unchanged `CONTAINING_RECORD`
anchor (the exact 1.0 `NAVIGATOR::Init` row and codegen stay identical).

Documented NAVIGATOR exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Flexible-tail layout member: `NAVIGATOR.h:141` `NAV_ISLAND_TOWN_ENTRY m_entries[1];` in `NAV_ISLAND_TOWN_LIST` | 8 | Classic trailing `[1]` placeholder after `int m_count`; reference `NAVIGATOR::ProcessMessage(LPBYTE)` (`ref/rea/ida/NAVIGATOR/asm/100037E0.asm`, `0x10004506-0x1000453f`) reads the `[edi]` count, starts entries at `lea ebx,[edi+4]` (`0x1000450e`), walks 0x314-byte records (`add ebx, 314h`, `0x10004528`) and indexes the matched entry with `lea ecx,[esi+esi*2]; shl ecx,4; add ecx,esi; lea edx,[esi+ecx*4]` (`0x10004534-0x1000453c`). Entry size is 64 + 4 + 720 = 788 = 0x314 bytes; a capacity constant would change the trailing-flexible layout contract. Same class as §8.1 `MESSAGE_*::text[1]`, §8.5 `STATUS_TAVERN_LIST::m_entries[1]` and §8.9 `TWN_REGION_TABLE::entries[1]`. |
| Conventional UV-rectangle coordinate fields: `NAVIGATOR.h:178-181` `NAV_UV_RECT::u0`, `v0`, `u1`, `v1` | 6 | Conventional UV corner names in the fixed 16-byte `NAV_UV_RECT` unioned with `NAV_PANEL_BAR`/`NAV_CHARGE_BAR` anonymous `m_u0/m_v0/m_u1/m_v1` views (`NAVIGATOR.h:178-213`); the struct is block-copied (`e_entity.cpp:363` `m_uv`) and fields are not read individually, so no reference name or orientation is provable; same convention as §8.1 UV vertex fields and §8.3 `texU0/texV0/texU1/texV1`. |
| Flexible-tail message string payload: `NAVIGATOR.h:332` `char m_name[1];` in `NAV_MSG_AMMO` | 8 | Message payload is a trailing NUL-terminated string after `dword m_reserved`; reference `ProcessMessage(LPBYTE)` case 2028 (`ref/rea/ida/NAVIGATOR/asm/100037E0.asm`, `0x1000466a-0x10004670`) does `add eax,4; push eax; call sub_100072D0` (`NAVIGATOR::SelectAmmo`) directly on the variable-length payload. Same class as §8.1 `MESSAGE_PAYLOAD_STRING::text[1]`; replacing `[1]` with a capacity would break the message layout contract. |
| Flexible-tail event payload: `NAVIGATOR.h:380` `dword m_payload[1];` in `NAV_EVENT_PACKET` | 8 | `NAV_EVENT_PACKET` views a variable-length `Send_Event_For_Reply` event packet; reference `NAVIGATOR::SendTargetEvent` (`ref/rea/ida/NAVIGATOR/asm/10008780.asm`, `0x100087b6-0x100087e5`) copies `header.id` bytes from the packet (`mov ecx,[edx]; ... rep movsd; ... rep movsb`) into a local event buffer. `m_payload[1]` is the classic trailing flexible payload placeholder, same class as §8.1 `MESSAGE_*` flexible tails. |
| Shared second-pass goto/label: `d_map.cpp:689` `goto second_pass;` and `d_map.cpp:708` `second_pass:` in `NAVIGATOR_MAP::FindPath3` | 5 | Reference `ref/rea/ida/NAVIGATOR/asm/1000C3B0.asm` shares the second-pass head between the temp-full overflow path (`0x1000C478` `jge loc_1000C60E`; `0x1000C60E-0x1000C61A` sets `firstFound = 0` and `jmp loc_1000C51C`) and the normal first-pass copy path (`0x1000C4AE-0x1000C4F9`, then fall-through to `0x1000C51C`). A structured `if (firstFound)`/break rewrite tested in this batch added a post-loop branch and dropped `NAVIGATOR_MAP::FindPath3` 0.695205 -> 0.617241; reference jump structure preserved. |
| Forward search-exit gotos: `h_mapui.cpp:501,505` `goto links_done;`/`links_done:` in `NAVIGATOR::RemoveTarget` and `h_mapui.cpp:1025,1039,1046,1063,1070,1077` `goto found;`/`found:` in `NAVIGATOR::FindNearbyPoint` | 5 | Both functions are reference-exact 100.00% rows (`0x10008260`/`0x100089d0`). The reference control flow exits the nested scan directly to a single shared tail: `ref/rea/ida/NAVIGATOR/asm/10008260.asm` jumps forward to the shared cleanup block (`0x1000829c jmp short loc_100082B2`), and `ref/rea/ida/NAVIGATOR/asm/100089D0.asm` branches from five match sites to the shared `loc_10008DF7` return (`0x10008be9`, `0x10008c76`, `0x10008cd1`, `0x10008d66`, `0x10008dc1`). The single forward jump per site is not goto spaghetti; clean `break`/found-flag forms introduce extra post-loop branches and are not rebuilt here. |

`NAVIGATOR.h` is included externally only by `PLANE/PLANE.h:17`; `PLANE.h`
is included only by `PLANE/a_base.cpp`, `b_data_early.cpp` and `c_plane.cpp`
(verified across `sd1_source/`). Both `NAVIGATOR` (RTM, `$env:SD1_TC='rtm'`)
and `PLANE` were rebuilt; no `COMMON_H` or other module changes were made.
No new original-engine bug was identified by these style-only changes, no
source comments were added, and scanner/tests were not changed. Verification:
NAVIGATOR accepted+analysis rebuilt with `pwsh 7`; NAVIGATOR
`build_debug_vc6.py --target NAVIGATOR --skip-build` parity `.text 0x12520`
bytes on both sides; PLANE rebuilt normally and parity `.text 0x8294` bytes;
`update_html.py --include-exact NAVIGATOR PLANE` regenerated
`NAVIGATOR.html`, `NAVIGATOR_full.html`, `NAVIGATOR.json`,
`NAVIGATOR_full.json`, `PLANE.html`, `PLANE_full.html`, `PLANE.json`,
`PLANE_full.json` and `index.html`; all 210 canonical target JSON reports
match `baseline-style-audit` semantically (0 row/matching/diff differences
ignoring timestamp/source; only NAVIGATOR source snippets changed in this
batch, plus the pre-existing earlier-batch source-snippet differences; all
103 NAVIGATOR nolib rows and all 47 PLANE nolib rows equal baseline);
NAVIGATOR 97/97 implemented, Accuracy/Progress 96.346148% (reported 96.35%),
PLANE 43/43 100.00%, overall 4632/4632, Implemented 100.000000%,
Accuracy/Progress 99.361729%; NAVIGATOR `datacmp` 22 variables / 0 issues,
PLANE `datacmp` 2 variables / 0 issues; `verexp` empty for both;
`annotations_lint --strict` clean; pytest 177 passed; `git diff --check`
clean; EOL C/C++ CRLF, docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-navigator.json` (NAVIGATOR candidate 9,
likely_exempt 140, approved_exception 0; total candidate 840).

### 8.11. MENU (L-MENU)

The L-MENU batch audited every MENU candidate from the fresh module scan
(12 candidates: r1 4, r3 3, r6 3, r7 1, r8 1; before summary candidate=840).
11 candidates were fixed and 1 remains as an explicitly documented exception
below (scanner keeps it `candidate`; no blanket suppression was added). Fixed
categories: rule 1 4, rule 3 3, rule 6 3, rule 7 1.

Rule 1/7 fixes (typed views and semantic cursor, identical codegen):
`window_options.cpp:83-84` replaces `*(ENGINE_CONFIG *)g_vapi->GetGameConfig()`
with `*reinterpret_cast<ENGINE_CONFIG *>(g_vapi->GetGameConfig())` in both
statements, preserving the two separate virtual `GetGameConfig` calls in the
reference `OptionsWindow::Create` (`ref/rea/ida/MENU/asm/10008E00.asm`,
`0x10008edc` and `0x10008ef5`, each followed by a `0xE4`-byte
`g_optionSettings`/`g_optionBackupSettings` copy); the row stays at
99.104143%. `path_2d.cpp:31,44` changes the file-local `SplitTemplateToken`
return type to `const char *` and returns the plain string cursor
`remaining > 0 ? source + 1 : source`, removing both the `(char *)` C casts and
the byte-pointer offset arithmetic; both callers (`path_2d.cpp:61,104`)
already store the result in `const char *next`, and `ResolveTemplate`
(100.00%) and `ResolveApp` (83.146067%, existing register-colour residue)
match the baseline rows. `ui_helpers.cpp:326,331` types the locked surface
cursor as `word *locked = (word *)g_helperApi2d->LockSprite(surface);` and
`word *row = locked + ((rect.bottom * pitch) >> 1);`, preserving the reference
`SaveSurfaceAsTga` `0x10012320` sequence (`imul edx,ecx; shr edx,1; ...; lea
esi,[esi+edx*2]`) and the exact 100.00% row.

Rule 3 fixes: `window_credits.cpp:157,159,165` replace the nested
`(float)(unsigned int)(...)` casts with the existing `UIntToFloat(...)` helper
(`COMMON_H/d_types.h:140`, also used by DIALOG_TERMINAL/WSPOPUP), keeping the
same unsigned-to-float conversion and the reference `0x10001500` `fild qword`
(zero upper dword) sequence; `CreditsWindow::MouseMove` remains 100.00%.

Rule 6 fixes: `font_text.cpp:344,361,363,366` rename the measured width local
`w` to `textWidth`; `path_2d_widgets.cpp:7-19` rename `w` to `button` in
`UI_2D::CreateButton` (matching the `editBox`/`scrollBar` siblings and the
TOWN `UI_2D::CreateButton` name); `window_controls.cpp:132-135` rename `j1` to
`measureIndex` and `:147-157` rename `j` to `itemIndex` (VC6 rejects reusing
`itemIndex` in both loops because of its function-scope for-init variables, so
the two loops carry distinct semantic names). All rows are unchanged,
including `KeyControlsWindow::BuildControls` at 100.00%.

Documented MENU exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Fixed-layout TGA header field: `MENU_helpers.h:13` `byte colorMapSpec[5];` in `MENU_TGA_HEADER` | 8 | On-disk TGA header specification field: the 5-byte color-map specification block (2-byte first entry index, 2-byte color-map length, 1-byte entry size) between `imageType` and `xOrigin`. `MENU_TGA_HEADER` is 18 bytes and is written verbatim as the TGA header by `fwrite(&g_tgaHeader, sizeof(g_tgaHeader), 1, stream)` (`ui_helpers.cpp:324`), with initializer `{0, 0, 2, {0, 0, 0, 0, 0}, ...}` in `data_helpers.cpp:3`. Replacing it with a capacity constant would misdescribe a binary format field; same class as the §8.3 `ENGINE_TGA_HEADER` `m_unknown00[5]`/`m_colorMapSpec[5]` exception (`g03_texture.h:14,41`). Layout and type are preserved. |

No new MENU constants were needed. No external source includes `MENU.h` (or
any other MENU header) across `sd1_source/`; the similarly named
`WS_HMENU`/`WS_VMENU` sources include their own `WS_*.h` headers. No header was
changed in this batch and `MENU_helpers.h` is included only by MENU sources, so
only MENU was rebuilt. No `COMMON_H` or
other module changes were made. No new original-engine bug was identified by
these style-only changes, no source comments were added and scanner/tests were
not changed. Verification: MENU accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target MENU --skip-build` parity `.text 0x18ef2` bytes
on both sides; `update_html.py --include-exact MENU` regenerated `MENU.html`,
`MENU_full.html`, `MENU.json`, `MENU_full.json` and `index.html`; all 210
canonical target JSON reports match `baseline-style-audit` semantically (0
row/matching/diff differences ignoring timestamp/source; the only changed
MENU source snippet is `window_options.cpp` in `OptionsWindow::Create`, while
the source-snippet differences in other modules are pre-existing earlier-batch
updates); MENU 241/241
implemented, Accuracy/Progress 99.891771% (reported 99.89%), overall 4632/4632,
Implemented 100.000000%, Accuracy/Progress 99.361729%; MENU `datacmp` 0
issues, `verexp` empty, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-menu.json` (MENU candidate 1 documented
exception, likely_exempt 252, approved_exception 3; total candidate 829).

### 8.12. SHIP (MED-01)

The MED-01 batch audited every SHIP candidate from the fresh module scan
(19 candidates: r1 1, r3 1, r6 14, r7 3; before summary candidate=829).
14 candidates were fixed and 5 remain as explicitly documented exceptions
below (scanner keeps them `candidate`; no blanket suppression was added).
Fixed categories: rule 1 1, rule 3 1, rule 6 11, rule 7 1.

Rule 6 fixes: `SHIP.h:64-65` renames the `SHIP_DEF_VALUE` union fields
`f`/`d` to `floatValue`/`dwordValue` (same 4-byte layout and semantics as
`dword`/`float` bit-pun unions in `COMMON_H/d_types.h`), updating all uses in
`c_ship.cpp:1039,1043-1046,1058-1065,1100-1102,1117-1122`; `b_physics.cpp:28`
renames the `ShipNormalize` parameter `v` to `vec`, matching the sibling
`ShipVectorLength`/`ShipUnitVector` helpers; `e_giants.cpp:507,510,520-523`
renames `norm1`/`norm2`/`norm3` to `toOtherNormal`/`headingDirection`/
`interceptNormal`; `e_giants_nav.cpp:614-618,646-652,727-744,820-824`
renames the triangle point/edge arrays `triP0`/`triP1`/`triEdge01`/
`triEdge02`/`triEdge12` to `meshTrianglePoint0`/`meshTrianglePoint1`/
`meshEdgePoint0To1`/`meshEdgePoint0To2`/`meshEdgeFrom1To2` and the local edge
references `edge01`/`edge02`/`edge12` to `triangleFirstEdge`/
`triangleSecondEdge`/`triangleEndEdge`. The new names were chosen with the
same C1XX name-hash buckets as the old names (7/8/9 and 6/7/2/1/5 plus
5/10/14) so the `/Od` frame slots and the baseline diffs of the open
`SHIP::Move` and `SHIP::OnWave` rows stay byte-for-byte identical.

Rule 1/7 fix: `a_core.cpp:81,94` changes the file-local `ExtractIniToken`
return type to `const char *` and returns the plain string cursor
`remaining > 0 ? source + 1 : source`, removing the `(char *)` casts and
byte-pointer offset arithmetic; the caller (`a_core.cpp:110`) already stores
the result in `const char *next`, and `LOCALIZED_PATH::ResolveIni` keeps its
reference codegen and 100.00% row.

Rule 3 fix: `c_ship.cpp:239` replaces `(double)(int)(...)` with
`TruncToDouble((int)(...))` using the existing `COMMON_H/d_types.h:160`
helper; the reference `SHIP::Execute` `0x10004588 __ftol` / `0x100045a1
fild [ebp+var_E0]` conversion sequence is preserved and the row stays
100.00%.

Documented SHIP exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Conventional texture-coordinate vertex fields: `SHIP.h:128-129` `SHIP_MESH_VERTEX::u/v` | 6 | D3D texture coordinates in the fixed `SHIP_MESH_VERTEX` vertex layout (`x,y,z,m_normalX/Y/Z,u,v,diffuse,specular`) used by `ShipMeshVertices` (`c_ship.cpp:17-20,819`) and `SHIP_TransformMeshVertex`/`SHIP::OnWave` (`e_giants_nav.cpp:259,641,681`); same documented class as §8.1 `TEXTURED_FACE`/`D3D_TLVERTEX` and §8.7 `NSEA_VERTEX::u/v`. Layout and type are preserved. |
| Virtual slot name: `a_base.cpp:69` `SHIP::f2(dword delta)` | 6 | Virtual-slot PDB/catalogue/vtable identity `?f2@SHIP@@UAEKK@Z` (declaration `COMMON_H/ship_entity.h:74`, `SHIP` vtable `0x1001b338` slot 2); same documented exception as §8.1 virtual slot placeholder names (`notes/ship.md` lists the row as exact/raw 100%). Renaming breaks annotation/vtable/PDB matching. |
| Vector scaling flagged as index stride: `z_process.cpp:246` `m_state.m_navTarget = randomPos + dir * 80.0f;` and `:465` `m_state.m_navTarget = m_state.m_pos + dir * 99.99f;` | 7 | `randomPos`, `m_state.m_pos` and `m_state.m_navTarget` are `CVECTOR` values and `dir` is a normalized `CVECTOR` direction (`dir = delta / (float)sqrt(~delta)`); `dir * 80.0f` / `dir * 99.99f` invoke `CVECTOR::operator*(float)` scalar scaling and `operator+` vector addition (`COMMON_H/cvector.h`), not array/pointer indexing. The lexical scanner matches the `pos` substring in the base name with `+ identifier * number` (`indexed_numeric_stride`); rows are unchanged. |

No new SHIP constants were needed. `SHIP.h` is included only by SHIP sources
across `sd1_source/` (external modules include `COMMON_H/ship_entity.h`,
which was not changed), so only SHIP was rebuilt. No new original-engine bug
was identified by these style-only changes, no source comments were added and
scanner/tests were not changed. Verification: SHIP accepted+analysis rebuilt
with `pwsh 7`; `build_debug_vc6.py --target SHIP --skip-build` parity
`.text 0x1916a` bytes on both sides; `update_html.py --include-exact SHIP`
regenerated `SHIP.html`, `SHIP_full.html`, `SHIP.json`, `SHIP_full.json` and
`index.html`; all 210 canonical target JSON reports match
`baseline-style-audit` semantically (0 row/matching/diff/recomp differences
ignoring timestamp/source); SHIP 59/59 implemented, Accuracy/Progress
96.223783% (reported 96.22%), overall 4632/4632, Implemented 100.000000%,
Accuracy/Progress 99.361729%; SHIP `datacmp` 26 variables / 0 issues,
`verexp` empty, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-m1.json` (SHIP candidate 5, all documented
above; total candidate 775).

### 8.13. INTRODUCTION and INTRODUCTION_NEW (MED-02)

The MED-02 batch audited every candidate of both sibling modules from the
fresh module scan: INTRODUCTION 10 candidates (r1 1, r6 7, r7 2) and
INTRODUCTION_NEW 12 candidates (r1 1, r3 1, r6 7, r7 2, r8 1; before summary
candidate=829). INTRODUCTION: 10 fixed and 0 exceptions. INTRODUCTION_NEW:
11 fixed and 1 documented exception below.

Rule 6 fixes (both modules): `a_intro.cpp:14-25` (INTRODUCTION) and `:14-25`
(INTRODUCTION_NEW) rename the file-local `InitFace` parameters `u`/`v`/`a`/`b`
to `texU`/`texV`/`quadX`/`quadY`, matching the documented `TEXTURED_FACE`
roles (texture coordinates `u/v` and quad overlay/second-corner coordinates
`a/b`, §8.1) while keeping the assignment order unchanged; `a_intro.cpp:291-293`
(INTRODUCTION) and `:301-303` (INTRODUCTION_NEW) rename the parsed RGB locals
`r`/`g`/`b` to `red`/`green`/`blue`, matching the RGB channel convention used
in MAP/STATUS/TOWN/NAVIGATOR/RANSACK.

Rule 7 fix (both modules): `INTRODUCTION.h:7` adds
`INTRODUCTION_LINEBREAK_PAIR_LENGTH 2` and `INTRODUCTION_NEW.h:7` adds
`INTRODUCTION_NEW_LINEBREAK_PAIR_LENGTH 2` (decimal UPPER_SNAKE, module-local
like `STATUS_LOG_LINEBREAK_PAIR_LENGTH` in §8.5); `a_intro.cpp:454-455` in
both modules uses the constant for the two-character LF/CR pair step
(`src +=`/`size -=`, reference `add reg,2`/`sub reg,2` in each
`LoadTextResource` body).

Rule 1/7 fix (both modules): `f_path.cpp:85,98` changes the file-local
`ExtractIniToken` return type to `const char *` and returns `remaining > 0 ?
source + 1 : source`, removing the C casts and byte-pointer offset
arithmetic; the caller (`f_path.cpp:114`) already stores the result in
`const char *next`, and `ResolveIni` keeps its reference codegen.

Rule 3 fix (INTRODUCTION_NEW): `a_intro.cpp:263` replaces
`(int)(float)m_rectC.left` with `FloatToInt((float)m_rectC.left)` using the
existing `COMMON_H/d_types.h:65` helper; `INTRODUCTION::Realize` keeps its
reference conversion sequence and exact 100.00% row.

Documented INTRODUCTION_NEW exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Literal loop bound in the 256-glyph font setup: `g_font.cpp:128` `for (int charCode = 0; charCode < 256; ++charCode)` | 8 | The local array is `char glyphText[2];` (`:125`), a two-character glyph buffer plus NUL; the loop bound 256 is the ANSI single-byte character code range and the reference 256-glyph sequential width fill (`m_fonts[fontIndex].glyphs[charCode].cx`, same shape as MAP/TOWN/RANSACK/MENU `GetFont` loops; the reference 256-glyph write sequence is preserved as-is, including its pre-existing out-of-range glyph slot quirk, and was not introduced by this batch). The scanner's cross-file array-extent table merges the unrelated `DIALOG_TERMINAL` `char glyphText[256]` (`a_main.cpp:184`) into the `glyphText` name, producing a false `literal_loop_bound_array_extent` match ("extent 256 of glyphText"). The reference body is preserved without renaming to fit the scanner. |

New constants (all decimal UPPER_SNAKE): `INTRODUCTION_LINEBREAK_PAIR_LENGTH 2`
(`INTRODUCTION.h:7`), `INTRODUCTION_NEW_LINEBREAK_PAIR_LENGTH 2`
(`INTRODUCTION_NEW.h:7`). Both replace the literal 2 in the CRLF/LF pair
step of `LoadTextResource` and compile to the same immediates.

Both headers (`INTRODUCTION.h`, `INTRODUCTION_NEW.h`) and their module
sources are included only within their own module across `sd1_source/`; the
sibling `data_externs.h` headers were not changed, and both modules were
nevertheless rebuilt and remeasured. No external targets depend on them. No
new original-engine bug was identified by these style-only changes, no source
comments were added and scanner/tests were not changed. Verification:
INTRODUCTION and INTRODUCTION_NEW accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --skip-build` parity `.text 0xbfb0` (INTRODUCTION) and
`.text 0xbd30` (INTRODUCTION_NEW) on both sides; `update_html.py
--include-exact INTRODUCTION INTRODUCTION_NEW` regenerated both HTML/JSON
pairs and `index.html`; all 210 canonical target JSON reports match
`baseline-style-audit` semantically (0 row/matching/diff/recomp differences
ignoring timestamp/source); INTRODUCTION 81/81 implemented, Accuracy/Progress
99.891335% (reported 99.89%); INTRODUCTION_NEW 78/78 implemented,
Accuracy/Progress 99.921962% (reported 99.92%); overall 4632/4632,
Implemented 100.000000%, Accuracy/Progress 99.361729%; `datacmp` 0 issues
(INTRODUCTION 32 variables, INTRODUCTION_NEW 27 variables), `verexp` empty
for both, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-m1.json` (INTRODUCTION candidate 0;
INTRODUCTION_NEW candidate 1, documented above; total candidate 775).

### 8.14. land_sector (MED-03)

The MED-03 batch audited every land_sector candidate from the fresh module
scan (23 candidates: r1 1, r6 21, r7 1; before summary candidate=829).
19 candidates were fixed and 4 remain as explicitly documented exceptions
below (scanner keeps them `candidate`; no blanket suppression was added).
Fixed categories: rule 1 1, rule 6 17, rule 7 1.

Rule 6 fixes: `LAND_SECTOR.h:114` and `c_entity.cpp:346` rename the virtual
`Realize` parameters `a`/`b` to `delta`/`viewportCode` (same semantic names
as the `Entity` base declaration); all 15 exception handlers `catch (int e)`
become `catch (int errorValue)` — `c_entity.cpp:95,333,358,590` and
`d_loaders.cpp:44,94,133,265,377,440,578,619,669,707,741` — with the Init
copy `int err = errorValue;` (`c_entity.cpp:97`). `errorValue` has the same
C1XX name-hash bucket (5) as `e`, so the /Od frame slots and every baseline
diff stay identical (including `Init`'s `err` bucket 2 at `-0x18` and
`errorValue` at `-0x1c`; `notes/land_sector.md:118-124`).

Rule 1/7 fix: `a_path.cpp:81,94` changes the file-local `ExtractIniToken`
return type to `const char *` and returns `remaining > 0 ? source + 1 :
source`, removing the C casts and byte-pointer offset arithmetic; the caller
(`a_path.cpp:110`) already uses `const char *next`, and
`LAND_SECTOR_PATH::ResolveIni` keeps its reference 100.00% body.

Documented land_sector exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Virtual slot name: `LAND_SECTOR.h:112` `virtual dword f2(dword apiValue);` and `c_entity.cpp:109` `dword LAND_SECTOR::f2(dword apiValue)` | 6 | Virtual-slot PDB/catalogue/vtable identity `?f2@LAND_SECTOR@@UAEKK@Z` (`LAND_SECTOR` vtable slot 2); same documented exception as §8.1 virtual slot placeholder names (`Entity::f2`/`SHIP::f2`/`COORDINATOR::f2`). Renaming breaks annotation/vtable/PDB matching. |
| Real reference parameter name: `LAND_SECTOR.h:128` `long CalculateVirtualWeight(PLAYER *p);` and `d_loaders.cpp:720` `long LAND_SECTOR::CalculateVirtualWeight(PLAYER *p)` | 6 | Real original parameter name from the reference trace string `g_funcCalcVirtualWeight` = `"long LAND_SECTOR::CalculateVirtualWeight(PLAYER *p)"` (`e_ehnames.cpp:16`, `docs/strings/land_sector.json` record 14 at `0x1000e3c4`, `notes/land_sector.md:453-456`); AGENTS rule 6 allows real names from `ref/`. Renaming would contradict the reference signature string. |

No new land_sector constants were needed. `LAND_SECTOR.h` is included
externally only by `sd1_source/zombi/d_ai.cpp`, and no module includes
`ZOMBI.h`; because `LAND_SECTOR.h` changed (parameter names only, no
layout/ABI change), both land_sector and zombi were rebuilt and verified. No
new original-engine bug was identified by these style-only changes, no source
comments were added and scanner/tests were not changed. Verification:
land_sector accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py
--target land_sector --skip-build` parity `.text 0xc25a` bytes on both sides;
zombi rebuilt with `pwsh 7`, `build_debug_vc6.py --target zombi --skip-build`
parity `.text 0xaa48` bytes on both sides; `update_html.py --include-exact
land_sector zombi` regenerated both HTML/JSON pairs and `index.html`; all 210
canonical target JSON reports match `baseline-style-audit` semantically (0
row/matching/diff/recomp differences ignoring timestamp/source); land_sector
41/41 implemented, Accuracy/Progress 98.535183% (reported 98.54%); zombi
42/42 implemented, Accuracy/Progress 99.060962% (reported 99.06%); overall
4632/4632, Implemented 100.000000%, Accuracy/Progress 99.361729%;
`datacmp` 0 issues (land_sector 29 variables, zombi 2 variables), `verexp`
empty for both, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-m1.json` (land_sector candidate 4, all
documented above; zombi candidate 14 unchanged; total candidate 775).

### 8.15. VideoCamera (M-2)

The M-2 batch audited every VideoCamera candidate from the fresh module scan
(29 candidates: r1 1, r5 4, r7 5, r8 19; before summary candidate=775). 25
candidates were fixed and 4 remain as explicitly documented exceptions below
(scanner keeps them `candidate`; no blanket suppression was added). Fixed
categories: rule 1 1, rule 7 5, rule 8 19.

New VideoCamera constants (decimal UPPER_SNAKE, `VideoCamera.h:23-24`):
`VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE 10` for the 40-byte
`GeometryVertex` record (`COMMON_H/g04_track.h:31-43`; ten 4-byte slots
x/y/z/u/v/color/specular/nx/ny/nz) indexed through the raw `float *` vertex
buffer returned by the render service, and
`VIDEOCAMERA_TRIANGLE_VERTEX_COUNT 3` for the three vertices/indices per
triangle (matching `ENGINE_TRIANGLE_VERTEX_COUNT` and
`NAVIGATOR_TRIANGLE_VERTEX_COUNT`). The named stride replaces all 15
`sizeof(GeometryVertex) / sizeof(float)` expressions in `b_camera.cpp`
(`Collide`, `Execute`, `ProcessMessage(dword,dword,dword)`) with the same
immediate. `VIDEOCAMERA_TRIANGLE_VERTEX_COUNT` replaces the numeric triangle
stride `triangleIndex * 3`, the three-vertex loop bounds, the `edgeIndex == 3`
and `nextEdge == 3` checks, the `base += 3` advance and the `corner < 3` bound.
Layout and types are unchanged.

Rule 1/7 fixes: `b_camera.cpp:94` (`VideoCamera::Collide`) replaces
`*outIdx = (dword *)(indices + triangleIndex * 3);` with
`*outIdx = reinterpret_cast<dword *>(&indices[triangleIndex *
VIDEOCAMERA_TRIANGLE_VERTEX_COUNT]);`; the returned pointer value is
unchanged. Rule 7 also fixes `b_camera.cpp:416` (`VideoCamera::Execute`):
`m_distanceOffset = m_distanceOffset + (dt + dt);` replaces the old
`m_distanceOffset = dt + dt + m_distanceOffset;`. The scanner's
`array_byte_offset_arithmetic` fired on the old form because the move-distance
accumulator name ends in `Offset` and `dt` matched its pointer-like heuristic;
the symmetric add form is the same x87 accumulation and keeps the baseline
row. All VideoCamera rows remain equal to the baseline (32/32 implemented;
`Execute` 96.61%, `ProcessMessage(dword,dword,dword)` 96.29%, module
Accuracy/Progress 99.78%).

Documented VideoCamera exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Assembly loop labels inside the approved pixel-conversion asm blocks: `d_avi.cpp:140` `outloop1:`, `:180` `outloop2:`, `:219` `outloop3:`, `:251` `outloop4:` in `VIDEO_AVI::Frame` | 5 | These are the inner/outer loop labels of the four hand-written `__asm` pixel-conversion loops (format cases 1-4) reproduced from the reference and user-approved 2026-12-25 in AGENTS.md rule 4 (`notes/videocamera.md` `VIDEO_AVI::Frame` entry; reference `ref/rea/ida/VideoCamera/asm/10003C30.asm`). They are assembly-local labels inside the approved reference-matching asm bodies, not C `goto`/label control flow; replacing them with structured C would abandon the approved reference-matching pixel loop. |

Documented non-scanner directive: `d_avi.cpp:122` `#pragma optimize("y", off)` and `:279` `#pragma optimize("y", on)` scope `VIDEO_AVI::Frame` to reproduce the reference EBP frame (`ref/rea/ida/VideoCamera/asm/10003C30.asm`; row 100.00%). `#pragma optimize` is not forbidden by AGENTS.md and `style_rules_scan.py` does not classify it; it is recorded here for completeness. The current `VideoCamera::Execute` and `GAME_ENTITY::Realize` sources carry no pragma.

No external source includes `VideoCamera.h` across `sd1_source/` (excluding
BUILD/TOOLCHAIN); only VideoCamera sources were rebuilt and remeasured. No new
original-engine bug was identified by these style-only changes, no source
comments were added and scanner/tests were not changed. Verification:
VideoCamera accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target VideoCamera --skip-build` parity `.text 0x8dd6`
bytes on both sides; `update_html.py --include-exact` regenerated
`VideoCamera.html`, `VideoCamera_full.html`, `VideoCamera.json`,
`VideoCamera_full.json` and `index.html`; all 210 canonical target JSON
reports match `baseline-style-audit` semantically (0 row/matching/diff/recomp
differences ignoring timestamp/source; the other targets' canonical JSON files
were not rewritten); VideoCamera 32/32 implemented, Accuracy/Progress 99.78%,
overall 4632/4632, 99.361729%; VideoCamera `datacmp` 2 variables / 0 issues,
`verexp` empty, `reccmp-vtable` 5/5 100%, `annotations_lint --strict` clean,
pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF;
final scan `%TEMP%\opencode\style-audit-after-m2.json` (VideoCamera candidate
4, all documented above; total candidate 726).

### 8.16. TOOLS_SHIPEDITOR (M-2)

The M-2 batch audited every TOOLS_SHIPEDITOR candidate from the fresh module
scan (22 candidates: r6 20, r8 2; before summary candidate=775). All 22
candidates were fixed and none remain (the scanner reports
`TOOLS_SHIPEDITOR: candidate=0, likely_exempt=35`; no blanket suppression was
added). Fixed categories: rule 6 20, rule 8 2.

Rule 6 fixes: the five widget factory signatures in `TOOLS_SHIPEDITOR.h:118-124`
and their definitions in `e_widgets.cpp:10,41,69-70,100,128` rename the
geometry parameters `w`/`h` to `width`/`height` (`CreateEditControl`,
`CreateBackgroundControl`, `CreateSpinControl`, `CreateMenuControl`,
`CreateListControl`), updating the body extent computations
(`e_widgets.cpp:20,24,51,55,80,84,110,114,139,143`). The conventional
`x`/`y` origin parameters stay unchanged (`likely_exempt`
`conventional_coordinate_name`), matching the TOOLS_TACTIC factory naming
precedent; all 53 function rows stay exact at 100.00%.

New TOOLS_SHIPEDITOR constant (decimal UPPER_SNAKE,
`TOOLS_SHIPEDITOR.h:25`): `SHIPEDITOR_GOOD_NAME_CAPACITY 636` for
`SHIP_EDITOR_GOOD::m_name` (`:51`, formerly `char m_name[0x27C]`), preserving
the 0x288-byte `SHIP_EDITOR_GOOD` struct stride (636 + 4 + 4 + 4 = 648 bytes)
used by `m_goods[SHIPEDITOR_GOOD_COUNT]` (`:104`, `notes/tools_shipeditor.md`
layout notes). Layout padding `m_padD8[0x0C]` (`:94`) was renamed to the
layout-placeholder form `m_pad_D8[0x0C]` (`:95`): it is 12 bytes of alignment
padding before `m_menu`, not a domain capacity; the scanner recognizes the
`m_pad_*` name as `likely_exempt` `layout_placeholder_array` and the reference
offset/layout is unchanged.

No TOOLS_SHIPEDITOR candidate remains as a documented exception. The existing
`likely_exempt` rows (`conventional_coordinate_name` x/y, `unk_*`/layout
placeholders, local scratch arrays, cleanup goto/labels) are unchanged and
covered by section 4. TOOLS_SHIPEDITOR headers (`TOOLS_SHIPEDITOR.h`,
`TOOLS_SHIPEDITOR_strings.h`) are not included by any external module (verified
across `sd1_source/` excluding BUILD/TOOLCHAIN); only TOOLS_SHIPEDITOR sources
were rebuilt and remeasured. No new original-engine bug was identified by
these style-only changes, no source comments were added and scanner/tests were
not changed. Verification: TOOLS_SHIPEDITOR accepted+analysis rebuilt with
`pwsh 7`; `build_debug_vc6.py --target TOOLS_SHIPEDITOR --skip-build` parity
`.text 0xd26a` bytes on both sides; `update_html.py --include-exact`
regenerated `TOOLS_SHIPEDITOR.html`, `TOOLS_SHIPEDITOR_full.html`,
`TOOLS_SHIPEDITOR.json`, `TOOLS_SHIPEDITOR_full.json` and `index.html`; all
210 canonical target JSON reports match `baseline-style-audit` semantically
(0 row/matching/diff/recomp differences ignoring timestamp/source; the other
targets' canonical JSON files were not rewritten); TOOLS_SHIPEDITOR 53/53
implemented, Accuracy/Progress 100.00%, overall 4632/4632, 99.361729%;
TOOLS_SHIPEDITOR `datacmp` 16 variables / 0 issues, `verexp` empty,
`reccmp-vtable` 5/5 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-m2.json` (TOOLS_SHIPEDITOR candidate 0,
likely_exempt 35; total candidate 726).

### 8.17. CHARACTER_EDITOR (M-2)

The M-2 batch audited every CHARACTER_EDITOR candidate from the fresh module
scan (24 candidates: r6 2, r8 22; before summary candidate=775). 2 candidates
were fixed and 22 remain as explicitly documented exceptions below (scanner
keeps them `candidate`; no blanket suppression was added). Fixed categories:
rule 6 2.

Rule 6 fix: `CHARACTER_EDITOR.h:26` and `CHARACTER_EDITOR.cpp:220` rename the
virtual `Realize` parameters `a`/`b` to `delta`/`viewportCode` (same semantic
names as the base `Entity::Realize` parameters and the LAND_SECTOR precedent);
the body and vtable/ABI are unchanged, and `CHARACTER_EDITOR::Realize` stays
at 100.00%.

Documented CHARACTER_EDITOR exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Structural serialization dword cursor steps: `entity_data.cpp:102,104,106,108,110,112,114,116,118,120,122` (`PLAYER::SerializeData`) and `:140,142,144,146,148,150,152,154,156,158,160` (`PLAYER::DeserializeData`) `cursor += sizeof(member) / sizeof(dword);` | 8 | Byte-to-dword advances over typed field blocks copied against the fixed `PLAYER_RECORD` record layout (not array extents or capacities); reference `0x10003dc0`/`0x10003ef0` is instruction-identical to sibling CORE `PLAYER::SaveRecord`/`LoadRecord` documented in §8.6 (`notes/core.md:1389-1414`). Helper/typed-cursor rewrites regressed both rows in Batch H6 (`notes/character_editor.md`; `SerializeData` 1.0 -> 0.903226, `DeserializeData` 1.0 -> 0.783784), and per-member capacity constants would misstate the layout contract. |

No new CHARACTER_EDITOR constants were needed. `CHARACTER_EDITOR.h` and
`CHARACTER_EDITOR_data.h` are not included by any external module (verified
across `sd1_source/` excluding BUILD/TOOLCHAIN); only CHARACTER_EDITOR sources
were rebuilt and remeasured. No new original-engine bug was identified by
these style-only changes, no source comments were added and scanner/tests were
not changed. Verification: CHARACTER_EDITOR accepted+analysis rebuilt with
`pwsh 7`; `build_debug_vc6.py --target CHARACTER_EDITOR --skip-build` parity
`.text 0x7716` bytes on both sides; `update_html.py --include-exact` regenerated
`CHARACTER_EDITOR.html`, `CHARACTER_EDITOR_full.html`,
`CHARACTER_EDITOR.json`, `CHARACTER_EDITOR_full.json` and `index.html`; all
210 canonical target JSON reports match `baseline-style-audit` semantically
(0 row/matching/diff/recomp differences ignoring timestamp/source; the other
targets' canonical JSON files were not rewritten); CHARACTER_EDITOR 44/44
implemented, Accuracy/Progress 99.82% (the pre-existing `PLAYER::CalcExperience`
91.89% residue is unchanged), overall 4632/4632, 99.361729%;
CHARACTER_EDITOR `datacmp` 7 variables / 0 issues, `verexp` empty,
`reccmp-vtable` 5/5 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-m2.json` (CHARACTER_EDITOR candidate 22,
all documented above; total candidate 726).

### 8.18. RANSACK (M-3)

The M-3 batch audited every RANSACK candidate from the fresh module scan
(7 candidates: r6 5, r7 1, r8 1; before summary candidate=726). 4 candidates
were fixed and 3 remain as explicitly documented exceptions below (scanner
keeps them `candidate`; no blanket suppression was added). Fixed categories:
rule 6 2, rule 7 1, rule 8 1.

Rule 6 fixes: `e_2d.cpp:37-49` (`UI_2D::CreateButton`) renames local `w` to
`button`, matching the sibling TOWN rename in §8.9; `f_font.cpp:341,358,360,363`
(`RansackDrawText`) renames local `w` to `textWidth`, matching the sibling TOWN
`TWN_DrawText` rename in §8.9. The declaration order (`textWidth`,
`centerVertically`, `hgt`) preserves the reference `/Od` stack slots; both rows
stay 100.00%.

New RANSACK constant (decimal UPPER_SNAKE, `RANSACK.h:15`):
`RANSACK_ITEM_PRICE_STRIDE 2` replaces the literal item-price stride in
`k_trans.cpp:190` (`m_itemPrices[itemIndex * RANSACK_ITEM_PRICE_STRIDE] = roll;`),
resolving the rule 7 `array_numeric_stride` and rule 8 `literal_offset_or_stride`
findings on the same line. The `m_itemPrices[RANSACK_ITEM_PRICE_COUNT]` layout
(`63` elements) is unchanged and the row stays identical.

Documented RANSACK exception (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Write-only coordinate parse sinks: `b_layout.cpp:9-11` `x2`, `y2`, `x1` in `RansackSyncLayoutRect` | 6 | `sscanf(g_ransackPath->GetKey(app, key), "%d,%d,%d,%d", &entryId, &x1, &y2, &x2)` fills three coordinate destinations that are never read; only `entryId` is consumed to index `g_decorImages[entryId][0/3/2]`. Reference `ref/rea/ida/RANSACK/asm/10002980.asm` passes four live stack slots (`var_3C`, `var_38`, `var_34`, `var_40` at `0x10002983-0x10002996`) and reads only `var_40` afterward (`0x100029bf`, `0x100029db`, `0x100029f9`); same class as TOWN `TWN_SyncLayoutRect` §8.9 (`TOWN/b_layout.cpp:9-11`, `ref/rea/ida/TOWN/asm/10008220.asm`; RANSACK's second parsed slot is `y2` rather than TOWN's `y1`). Renaming write-only coordinate sinks invents semantics not present in `ref/`, and the declaration order/stack slots preserve the 100.00% row. |
| Reference-shape search exits and dead-path local: `d_path.cpp:14-64` `RansackFindToken` (`spilledLength` `:21,32`; `goto fail` `:23,26,54,57`; `goto found` `:40,46`; dead `if (spilledLength == 0)` `:56-57`; labels `:58,62`) | 2, 5 | `spilledLength` duplicates `textLength`, which is already `> 0` after the `if (!strlen(text)) goto fail` guard (`:25`), so `:56-57` is unreachable and the local is write-only; the reference body has the same dead-path test and shared forward exits: `ref/rea/ida/RANSACK/asm/1000BA60.asm` `0x1000bae4 jge loc_1000BB07`, `0x1000bae6 jmp short loc_1000BAAF`, `0x1000baec test eax,eax`, `0x1000baee jz short loc_1000BB07`; `RansackFindToken` is 100.00%. The `gotos` are single forward search/error exits (not goto spaghetti); preserving the reference shape keeps the 100.00% row (`notes/ransack.md:2594`). |

No external module includes any RANSACK header (verified across `sd1_source/`
excluding BUILD/TOOLCHAIN); only RANSACK sources were rebuilt and remeasured.
No new original-engine bug was identified by these style-only changes, no source
comments were added and scanner/tests were not changed. Verification: RANSACK
accepted+analysis rebuilt with `pwsh 7` and `SD1_TC=rtm`;
`build_debug_vc6.py --target RANSACK --skip-build` parity `.text 0x1553a` bytes
on both sides; `update_html.py --include-exact RANSACK` regenerated
`RANSACK.html`, `RANSACK_full.html`, `RANSACK.json`, `RANSACK_full.json` and
`index.html`; all 210 canonical target JSON reports match `baseline-style-audit`
semantically (0 row/matching/diff/recomp differences ignoring timestamp/source;
the other targets' canonical JSON files were not rewritten); RANSACK 196/196
implemented, Accuracy/Progress 99.87% (pre-existing `RansackPath::ResolveApp`
83.60% and `RansackBlitBackground` 91.67% residues unchanged), overall
4632/4632, 99.361729%; RANSACK `datacmp` 102 variables / 0 issues, `verexp`
empty, `reccmp-vtable` 10/10 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-m3.json` (RANSACK candidate 3, all documented
above; total candidate 688).

### 8.19. Boarding (M-3)

Decision-artifact exception (2027-01-01, DECISION-ARTIFACTS; owner rule: no
reccmp row regression): the two codegen-only dead-code forms from
B08-Boarding-M2 are retained as explicit proven source-shape exceptions, not
removed. Removing the redundant `if (eventFlags) return; return;` pair in
`CActorController::OnEvent` and the unreachable `return 0;`/`return -1;`
statements after `throw` in `f_loading.cpp` preserves runtime semantics but
changes VC6 `/Od` frame/live-range layout and drops the ref-matching rows:
`OnEvent` 100.00 -> 97.17, `LoadDecoration` 100.00 -> 98.98, `LoadMan`
100.00 -> 97.49. The retained forms reproduce the reference frame layouts
(`OnEvent` `/Og` parameter home keep both slots; `LoadDecoration`/`LoadMan`
return-temp stack slots) and are documented as rule-2 exceptions in the
table below; Boarding stays 115/115, Accuracy/Progress 99.77%, `.text`
parity 0xdbea bytes on both sides, `datacmp` 19 variables / 0 issues,
`verexp` empty, 12/12 vtables 100%. No Boarding header is included
externally; only Boarding was rebuilt.

The M-3 batch audited every Boarding candidate from the fresh module scan
(25 candidates: r1 3, r3 2, r5 6, r6 14; before summary candidate=726).
19 candidates were fixed and 6 remain as explicitly documented exceptions below
(scanner keeps them `candidate`; no blanket suppression was added). Fixed
categories: rule 1 3, rule 3 2, rule 6 14.

Rule 1 fix: `f_loading.cpp:199,270,274` replace the C-style raw pointer cast
dereferences `*(const dword *)nationName/field` with the typed dword view
`*reinterpret_cast<const dword *>(nationName/field)` (the same project
convention as `ENGINE/g05_gdi.cpp:319`, CORE `h_lcore.cpp` and M-2
`window_options.cpp`). The view compiles to the identical reference
`cmp dword ptr [edi/eax], 656E6F6Eh` 4-byte prefix compare
(`ref/rea/ida/Boarding/asm/10003C80.asm` at `0x10003db2`, `0x10003f9d`,
`0x10003ffc`; `0x656e6f6e` is little-endian `"none"`), removes the three
rule-1 candidates, and keeps `CBoarding::LoadDecoration` at 100.00%.

Rule 6 fixes: `Boarding.h:419` renames the `BoardingStrHash` parameter `s` to
`text`, matching its definition in `b_actor.cpp:26`; the 12 exception handlers
`catch (int e)` become `catch (int exceptionCode)` (with
`AppendTrace((void *)exceptionCode)`) at `e_boarding.cpp:87,115,166,190,385,533,620,642`,
`e_init.cpp:216` and `f_loading.cpp:144,279,410`; `e_boarding.cpp:500` becomes
`catch (char *errorText)` with `AppendTrace(errorText)`, matching the ENGINE
`errorText` convention. No row changes.

Rule 3 fix: `e_boarding.cpp:442,444` replaces the stacked casts
`(float)(int)(angle * 0.15915494f +/- 0.5f)` with
`TruncToFloat(angle * 0.15915494f +/- 0.5f)` using the existing
`COMMON_H/d_types.h:125` helper (`TruncToFloat(float)` delegates to
`TruncToFloat(FloatToInt(value))`). The conversion sequence matches the
reference `CBoarding::OnActorHit` `0x10004b20`
(`ref/rea/ida/Boarding/asm/10004B20.asm`: `call __ftol; mov [esp+4+arg_0], eax;
fild [esp+4+arg_0]`), and the row stays 100.00%.

Documented Boarding exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Reference shared-exit `goto send`/`send:` in `CBoarding::LoadMan`: `f_loading.cpp:325,333,341,349,358` and label `:402` | 5 | Reference `ref/rea/ida/Boarding/asm/100040D0.asm` has five model-record match branches that repeat the inline `strcpy` and jump directly to the shared send/finalize block at `0x1000450D`, skipping the nation fallback switch; the finalize block loads the model, deletes the entity on `MSG_MODEL_LOAD < 0` and returns. A structured clean rewrite (`BOOL modelMatched` plus nested `if`/`else`, no `goto`) compiled to extra flag stores/tests and dropped `CBoarding::LoadMan` 100.00% -> 77.10%; the reference shared-exit control flow is preserved (`notes/boarding.md:75-82`). |
| Reference-shape redundant guard/returns: `b_actor.cpp:511-513` (`if (eventFlags) return; return;` at the end of `BRD_EVENT_HIT`) and `f_loading.cpp:284,290,415` (unreachable `return 0;`/`return -1;` after `throw` in `LoadDecoration`/`LoadMan` catch blocks) | 2 | The reference `100014D0.asm`/`100040D0.asm`/`10003C80.asm` codegen requires these source-level dead statements to keep the `/Od /Og` frame/live-range layout: the `OnEvent` guard keeps the `eventFlags` parameter stack object live so the shared float local occupies `[esp+0x18]` instead of `[esp+0x1c]` (`notes/boarding.md:111-125`), and the trailing returns reproduce the two reference return-temp frame slots (`notes/boarding.md:56-62,76-82`). Clean removal was measured to drop `OnEvent` 100.00 -> 97.17, `LoadDecoration` 100.00 -> 98.98 and `LoadMan` 100.00 -> 97.49; retained as explicit codegen-coupled exceptions per the 2027-01-01 owner decision. |
| Compiler optimization directives: `b_actor.cpp:105,157` `#pragma optimize("aw", off)`/`#pragma optimize("", on)` around `CActorController::StartAction`, and `g_idf.cpp:176,191` `#pragma optimize("s", on)`/`#pragma optimize("t", on)` around `IDF::FindName` | directive (not a rule 1-8 construct) | `#pragma optimize` is not forbidden by AGENTS.md rules 1-8 and `style_rules_scan.py` does not classify it; recorded for completeness (B08-Boarding-m1). `StartAction` (`0x10001280`) is 100.00% with the `aw,off` scope restoring the reference conservative alias order (`notes/boarding.md:217-227`); `FindName` (`0x100059a0`, 81.82% residue) uses `/Os` to reproduce the reference register allocation/loop (`notes/boarding.md:407-427`). The earlier "no pragma" contradiction in notes is removed; `notes/boarding.md:153-156` now records that these directives are documented in §8.19 (notes synced). |

No external module includes any Boarding header (verified across `sd1_source/`
excluding BUILD/TOOLCHAIN); only Boarding sources were rebuilt and remeasured.
No new original-engine bug was identified by these style-only changes, no source
comments were added and scanner/tests were not changed. Verification: Boarding
accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target Boarding
--skip-build` parity `.text 0xdbea` bytes on both sides;
`update_html.py --include-exact Boarding` regenerated `Boarding.html`,
`Boarding_full.html`, `Boarding.json`, `Boarding_full.json` and `index.html`;
all 210 canonical target JSON reports match `baseline-style-audit` semantically
(0 row/matching/diff/recomp differences ignoring timestamp/source; the other
targets' canonical JSON files were not rewritten); Boarding 115/115 implemented,
Accuracy/Progress 99.77% (pre-existing 2 open rows unchanged), overall 4632/4632,
99.361729%; Boarding `datacmp` 19 variables / 0 issues, `verexp` empty,
`reccmp-vtable` 12/12 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-m3.json` (Boarding candidate 6, all documented
above; total candidate 688).

### 8.20. tacticlogic (M-3)

The M-3 batch audited every tacticlogic candidate from the fresh module scan
(17 candidates: r6 14, r8 3; before summary candidate=726). 15 candidates were
fixed and 2 remain as explicitly documented exceptions below (scanner keeps them
`candidate`; no blanket suppression was added). Fixed categories: rule 6 12,
rule 8 3.

Rule 6 fixes: `tacticlogic.h:112-114` and `widgets.cpp:10,20,24,41,51,55,72,82,86`
rename the `CreateButtonControl`/`CreateEditControl`/`CreateBackgroundControl`
geometry parameters `w`/`h` to `width`/`height` (matching TOOLS_SHIPEDITOR
§8.16); the conventional `x`/`y` origin parameters remain unchanged
(`conventional_coordinate_name`). All rows stay equal to baseline.

Rule 8 fixes: `data.cpp:17,24,28` rename the BSS gap placeholder globals
`g_padC23C[0x84]`, `g_padEE64[8]`, `g_padEE78[4]` to the layout-placeholder form
`g_pad_C23C[0x84]`, `g_pad_EE64[8]`, `g_pad_EE78[4]` (same class as TOOLS_SHIPEDITOR
§8.16 `m_padD8` -> `m_pad_D8`). These unreferenced zero-initialized buffers occupy
the gaps between reference globals (`reccmp/annotations/tacticlogic.cpp` GLOBAL
addresses: `g_widgetApi` `0x1000c230`, `g_api` `0x1000c238`, next `g_staticShip`
`0x1000c2c0` = 0x84-byte gap; `g_toolsApi` `0x1000ee60` -> `g_resultShown`
`0x1000ee6c` = 8-byte gap; `g_battleTime` `0x1000ee74` -> `g_err1` `0x1000ee7c`
= 4-byte gap; `notes/tacticlogic.md`). The scanner recognizes `g_pad_*` as
`likely_exempt` `layout_placeholder_array`; layout, types and addresses are
unchanged (all report rows equal baseline, `datacmp` 0 issues).

Documented tacticlogic exception (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Virtual slot name: `tacticlogic.h:69` `virtual dword f2(dword delta);` and `tacticlogic.cpp:56` `dword TACTICLOGIC::f2(dword delta)` | 6 | Virtual-slot PDB/catalogue/vtable identity `?f2@TACTICLOGIC@@UAEKK@Z` (`reccmp/annotations/tacticlogic.cpp:64`, `TACTICLOGIC` vtable `0x1000a11c` slot 2); same documented exception as §8.1 virtual slot placeholder names (`Entity::f2`/`SHIP::f2`/`COORDINATOR::f2`) and LAND_SECTOR §8.14. Renaming breaks annotation/vtable/PDB matching. |

No external module includes any tacticlogic header (verified across `sd1_source/`
excluding BUILD/TOOLCHAIN); only tacticlogic sources were rebuilt and remeasured.
No new original-engine bug was identified by these style-only changes, no source
comments were added and scanner/tests were not changed. Verification:
tacticlogic accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target tacticlogic --skip-build` parity `.text 0x8572`
bytes on both sides; `update_html.py --include-exact tacticlogic` regenerated
`tacticlogic.html`, `tacticlogic_full.html`, `tacticlogic.json`,
`tacticlogic_full.json` and `index.html`; all 210 canonical target JSON reports
match `baseline-style-audit` semantically (0 row/matching/diff/recomp differences
ignoring timestamp/source; the other targets' canonical JSON files were not
rewritten); tacticlogic 38/38 implemented, Accuracy/Progress 99.73% (pre-existing
`LoadShips` 89.85% residue unchanged), overall 4632/4632, 99.361729%;
tacticlogic `datacmp` 20 variables / 0 issues, `verexp` empty,
`reccmp-vtable` 5/5 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-m3.json` (tacticlogic candidate 2, both
documented above; total candidate 688).

### 8.21. TARGET (M-4)

The M-4 batch audited every TARGET candidate from the fresh module scan
(14 candidates: r6 9, r8 5; before summary candidate=688). 13 candidates were
fixed and 1 remains as an explicitly documented exception below (scanner keeps
it `candidate`; no blanket suppression was added). Fixed categories: rule 6 8,
rule 8 5.

Rule 6 fixes: `TARGET.h:59-60` and `a_base.cpp:53-54` rename the `SetupFace`
parameters `u`/`v`/`a`/`b` to `texU`/`texV`/`quadX`/`quadY`, matching the
documented `TEXTURED_FACE` roles (texture coordinates `u`/`v` and quad
overlay/second-corner coordinates `a`/`b`, §8.1/§8.13) while preserving the
reference field assignment order (`x, y, u, a, b, v, color, back`); the
`x`/`y` coordinate parameters stay unchanged. The `SetupFace` row remains
100.00%.

New TARGET constants (all decimal UPPER_SNAKE, `TARGET.h:37-41`):
`TARGET_PANEL_WIDTH 256`, `TARGET_PANEL_MARGIN 5`,
`TARGET_CENTER_PANEL_MARGIN 253`, `TARGET_INI_DEFAULT_CAPACITY 208`,
`TARGET_MATRIX_ELEMENT_COUNT 16`. Rule 8 fixes:
`TARGET.h:64` uses `TARGET_MATRIX_ELEMENT_COUNT` for `TARGET_MATRIX::m`
(4x4 matrix storage, same layout as `GAME_MATRIX::m`); `TARGET.h:101` uses
`TARGET_INI_DEFAULT_CAPACITY 208` (decimal for the former `0xD0`) for
`TARGET_DEFAULT::m_iniDefault` passed as the `GetPrivateProfileStringA`
default buffer in `b_path.cpp:119`; `TARGET.h:103` renames the unused 0x60-byte
tail of the reference `Default` global block to the layout-placeholder form
`m_pad_2D0[0x60]` (offset 0x2D0 after `m_iniDefault` + 16 `TEXTURED_FACE`
entries; scanner `likely_exempt` `layout_placeholder_array`; `Default` bytes
and layout unchanged). `f_target.cpp:148,157` replace the UI layout offsets
`0x105`/`0x1FA` with `size[2] - (TARGET_PANEL_WIDTH + TARGET_PANEL_MARGIN)`
and `size[2] - (TARGET_CENTER_PANEL_MARGIN * 2)` (same compile-time `0x105`/
`0x1FA`, reference `TARGET::Init` `lea ecx, [eax-1FAh]` at `0x10003c6f`;
`TARGET::Init` stays 100.00%).

Documented TARGET exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Conventional matrix field name: `TARGET.h:64` `float m[TARGET_MATRIX_ELEMENT_COUNT];` | 6 | 4x4 matrix storage named `m` in `TARGET_MATRIX`, overlaid on `GAME_ENTITY::m_matrix` (`GAME_MATRIX::m[16]`, `COMMON_H/game_vector.h:10`) by `g_ui.cpp:137-138` and built by `TARGET_MATRIX::Build` (`g_ui.cpp:16-40`); same conventional matrix-field exception as §8.1 `GAME_MATRIX::m[16]`/`ENGINE_MATRIX4::m` §8.3 and `NSEA_MAT3::m` §8.7. The extent is now the named constant; layout/indexing is fixed. |
| Reference-shape search exits and dead-path local: `b_path.cpp:11-61` `FindMarker` (`remainingLength` `:18,29`; `goto fail` `:20,23,51,54`; `goto found` `:37,43`; dead `if (remainingLength == 0)` `:53-54`; labels `:55,59`) | 2, 5 | Same idiom as RANSACK `RansackFindToken` above: `remainingLength` duplicates `textLen`, already `> 0` after the `:22` empty-string guard, so `:53-54` is unreachable and the local is write-only; `ref/rea/ida/TARGET/asm/10001450.asm` has the same dead test and forward exits (`0x100014d4 jge loc_100014F7`, `0x100014d6 jmp short loc_1000149F`, `0x100014dc test eax,eax`, `0x100014de jz short loc_100014F7`). `FindMarker` is 100.00% (`notes/target.md:67-69`); single forward search/error gotos are not goto spaghetti. |

No external module includes `TARGET.h` or `TARGET_strings.h` (verified across
`sd1_source/` excluding BUILD/TOOLCHAIN); only TARGET sources were rebuilt and
remeasured. No new original-engine bug was identified by these style-only
changes, no source comments were added and scanner/tests were not changed.
Verification: TARGET accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target TARGET --skip-build` parity `.text 0xb2f0`
bytes on both sides; `update_html.py --include-exact TARGET` regenerated
`TARGET.html`, `TARGET_full.html`, `TARGET.json`, `TARGET_full.json` and
`index.html`; all 210 canonical target JSON reports match
`baseline-style-audit` semantically (0 row/matching/diff/recomp differences
ignoring timestamp/source; the other targets' canonical JSON files were not
rewritten); TARGET 56/56 implemented, Accuracy/Progress 99.50% (the three
pre-existing open rows `LOCALIZED_PATH::ResolveIni` 93.19%,
`TARGET::UpdateGeometry` 95.18%, `TARGET::Realize` 83.62% are unchanged),
overall 4632/4632, 99.361729%; TARGET `datacmp` 14 variables / 0 issues,
`verexp` empty, `reccmp-vtable` 4/4 100%, `annotations_lint --strict` clean,
pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF;
final scan `%TEMP%\opencode\style-audit-after-m4.json` (TARGET candidate 1,
documented above; total candidate 638).

### 8.22. DAMAGE (M-4)

The M-4 batch audited every DAMAGE candidate from the fresh module scan
(19 candidates: r6 19; before summary candidate=688). 17 candidates were fixed
and 2 remain as an explicitly documented exception below (scanner keeps them
`candidate`; no blanket suppression was added). Fixed categories: rule 6 17.

Rule 6 fixes: the 12 `catch (int e)` handlers in `b_damage.cpp:86,167,195,276,
308,333,490,532,577,690,746,774` become `catch (int errorValue)` with
`AppendTrace((void *)errorValue)` at the following lines; `errorValue` has the
same C1XX name-hash bucket (5) as `e` (`notes/land_sector.md:120`,
`notes/land_sector.md` §8.14), preserving every `/Od` frame slot and baseline
diff. `b_damage.cpp:30-32` (`ScaleColor`) rename the RGB locals `r`/`g`/`b` to
the semantic names `redColorPart`/`greenChannel`/`blueScaledValue`; the names
deliberately keep the original C1XX name-hash buckets (2/7/2) and declaration
order (a `red`/`green`/`blue` trial shifted the inlined `ScaleColor` slots
and dropped `DAMAGE::Realize` 100.00% -> 96.57%; same bucket-preserving
precedent as SHIP §8.12). `b_damage.cpp:717-723` renames `Normalize`'s
parameter `v` to `vec`; `b_damage.cpp:726-730` renames `AddNormal`'s
`TSET_VERTEX *v` parameter to `vertex`. All 25 function rows and 3 vtables
remain equal to baseline (DAMAGE 100.00%).

Documented DAMAGE exception (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Conventional texture-coordinate vertex fields: `DAMAGE.h:32-33` `TSET_VERTEX::u/v` | 6 | D3D texture coordinates in the fixed 0x28-byte `TSET_VERTEX` layout (`x,y,z,nx,ny,nz,u,v,color,color2`) copied/read by `CopyVertex`, `SetStain`, `RestoreStain` and `MoveByNormal`; same documented class as §8.12 `SHIP_MESH_VERTEX::u/v`, §8.7 `NSEA_VERTEX::u/v` and §8.1 `TEXTURED_FACE::u/v/a/b` (`notes/damage.md:131`). Layout and type are preserved. |

No new DAMAGE constants were needed. `DAMAGE.h` is included only by DAMAGE
sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only DAMAGE sources
were rebuilt and remeasured. No new original-engine bug was identified by
these style-only changes, no source comments were added and scanner/tests were
not changed. Verification: DAMAGE accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target DAMAGE --skip-build` parity `.text 0x6f0a` bytes
on both sides; `update_html.py --include-exact DAMAGE` regenerated
`DAMAGE.html`, `DAMAGE_full.html`, `DAMAGE.json`, `DAMAGE_full.json` and
`index.html`; all 210 canonical target JSON reports match
`baseline-style-audit` semantically (0 row/matching/diff/recomp differences
ignoring timestamp/source; the other targets' canonical JSON files were not
rewritten); DAMAGE 25/25 implemented, Accuracy/Progress 100.00%, overall
4632/4632, 99.361729%; DAMAGE `datacmp` 14 variables / 0 issues, `verexp`
empty, `reccmp-vtable` 3/3 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-m4.json` (DAMAGE candidate 2, documented
above; total candidate 638).

### 8.23. SAIL (M-4)

The M-4 batch audited every SAIL candidate from the fresh module scan
(18 candidates: r1 1, r6 7, r8 10; before summary candidate=688). 14 candidates
were fixed and 4 remain as an explicitly documented exception below (scanner
keeps them `candidate`; no blanket suppression was added). Fixed categories:
rule 1 1, rule 6 3, rule 8 10.

Rule 1 fix: `SAIL.h:184-189` (`AlignRenderStorage`) computes the aligned
address through a named integer local (`dword address = (dword)storage;
address = (address + SAIL_RENDER_STORAGE_SLACK) &
~(dword)SAIL_RENDER_STORAGE_SLACK; return (SAIL_RENDER_VERTEX *)address;`),
removing the pointer-cast arithmetic while preserving the 16-byte alignment
and the reference constructor codegen (`SAIL_MESH::SAIL_MESH` and
`SAIL_MESH_LOD1::SAIL_MESH_LOD1` stay 100.00%).

Rule 6 fix: `SAIL.h:141-143` renames the `SAIL_TRI` index fields
`i0`/`i1`/`i2` to `vertex0`/`vertex1`/`vertex2`, matching the existing
`SetTri` parameter names (`b_mesh.cpp:28-33`); field layout and types are
unchanged.

New SAIL constants (all decimal UPPER_SNAKE, `SAIL.h:30-33`):
`SAIL_FACE_UV_FLOAT_COUNT 6`, `SAIL_TARGET_AXIS_COUNT 3`,
`SAIL_RENDER_STORAGE_ALIGNMENT 16`,
`SAIL_RENDER_STORAGE_SLACK (SAIL_RENDER_STORAGE_ALIGNMENT - 1)` (=15).
Rule 8 fixes: `SAIL.h:126` uses `SAIL_FACE_UV_FLOAT_COUNT` for the
`SAIL_FILE_FACE::m_uv` file-format UV array (3 vertices x 2 floats);
`SAIL.h:252,314` use `SAIL_RENDER_STORAGE_SLACK` for both aligned
`m_renderStorage` buffers (same `count * sizeof(SAIL_RENDER_VERTEX) + 15`
layout); `SAIL.h:322` uses `SAIL_TARGET_AXIS_COUNT` for
`SAIL_MESH_LOD1::m_target[count][3]`; `b_mesh.cpp:6-13` use the existing
`SAIL_MESH_LOD0_FACE_COUNT` (32), `SAIL_MESH_LOD0_FACE8_COUNT` (8) and
`SAIL_MESH_LOD1_FACE_COUNT` (16) capacities for the six signed-char lookup
tables (`g_map32`, `g_group32`, `g_group8Map`, `g_group8`, `g_map16`,
`g_group16`), preserving sizes/data and all rows.

Documented SAIL exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Conventional texture-coordinate vertex fields: `SAIL.h:96-97` `SAIL_DESC_VERTEX::u/v` and `SAIL.h:155-156` `SAIL_VERTEX::u/v` | 6 | D3D texture coordinates in the fixed file and render vertex layouts (`SAIL_FILE_VERTEX`/`SAIL_DESC_VERTEX` and `SAIL_VERTEX`) written by `SAIL_MESH::BuildVertex`/`SAIL_MESH_LOD1::BuildVertex` (`b_mesh.cpp:158-159,748-749`) and copied to `SAIL_FILE_FACE::m_uv` (`a_sail.cpp:261-266`); same documented class as §8.12 `SHIP_MESH_VERTEX::u/v`, §8.7 `NSEA_VERTEX::u/v` and §8.1 `TEXTURED_FACE::u/v/a/b` (`notes/sail.md`). Layout and types are preserved. |
| Reference slot-count literal: `a_sail.cpp:27-33` `int count = 6;` in `PLAYER::GetStat` | 8 | Reference `ref/rea/ida/SAIL/asm/10001250.asm` initializes the slot walk with `0x1000127c mov ebx,6`, decrements and loops (`dec ebx; jnz`), matching the six-entry `m_slotBlock.m_slots[PLAYER_SLOT_CAPACITY]` (`COMMON_H/player_types.h:10,172`); `PLAYER::GetStat` is 100.00%. The literal six is the reference loop-count immediate; replacing it with `PLAYER_SLOT_CAPACITY` is an equivalent semantic alias (same immediate) and is recorded as a reference-shape literal exception for this docs-only pass. |
| Reference 32-bit mask-width literal: `a_sail.cpp:315,350,371,454,775,797` `int bitCount = 32;` in `SAIL::ReleaseCloth`/`BlockRandom`/`ProcessMessage`/`Execute` | 8 | The loops walk all 32 bits of the `dword mask`/`m_cloth->m_mask` (`a_sail.cpp:313-320,348-355,369-376,452-459,773-780,795-802`); reference `ref/rea/ida/SAIL/asm/10002A70.asm` `0x10002a99 mov edi,20h` and the matching `SAIL::BlockRandom`/`ProcessMessage`/`Execute` bodies run the fixed 32-bit shift/count loop. The literal is the machine word width of the reference mask loop; all affected rows are 100.00%. |

No external module includes `SAIL.h` across `sd1_source/` (excluding
BUILD/TOOLCHAIN); only SAIL sources were rebuilt and remeasured. No new
original-engine bug was identified by these style-only changes, no source
comments were added and scanner/tests were not changed. Verification: SAIL
accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target SAIL
--skip-build` parity `.text 0xe5be` bytes on both sides; `update_html.py
--include-exact SAIL` regenerated `SAIL.html`, `SAIL_full.html`, `SAIL.json`,
`SAIL_full.json` and `index.html`; all 210 canonical target JSON reports match
`baseline-style-audit` semantically (0 row/matching/diff/recomp differences
ignoring timestamp/source; the other targets' canonical JSON files were not
rewritten); SAIL 86/86 implemented, Accuracy/Progress 99.99% (the pre-existing
`SAIL_MESH_LOD0::Advance` 99.39% residue is unchanged), overall 4632/4632,
99.361729%; SAIL `datacmp` 14 variables / 0 issues, `verexp` empty,
`reccmp-vtable` 9/9 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-m4.json` (SAIL candidate 4, all documented
above; total candidate 638).

### 8.24. cam_twn (M-4)

The M-4 batch audited every cam_twn candidate from the fresh module scan
(17 candidates: r6 15, r7 1, r8 1; before summary candidate=688). 6 candidates
were fixed and 11 remain as explicitly documented exceptions below (scanner
keeps them `candidate`; no blanket suppression was added). Fixed categories:
rule 6 5, rule 7 1.

Rule 6 fixes: `b_cam_twn.cpp:24-28` renames the `CAM_TWN_WORD` bit-pun union
fields `d`/`f` to `dwordValue`/`floatValue` (same layout and semantics as
`SHIP_DEF_VALUE` in §8.12), updating all message word reads at
`b_cam_twn.cpp:581,590,592,597,605,611,617,623`. `b_cam_twn.cpp:198-202` and
its uses rename the `CAM_TWN::Execute` ray locals `p1`/`p2`/`p3` to
`rayStart`/`rayEnd`/`traceUpper`; the semantic names keep the original C1XX
name-hash buckets (8/9/10), so the reference `/Od` stack slots (`p1` -0x2c,
`p2` -0x38, `p3` -0x44; `notes/cam_twn.md` Execute residue) and the baseline
diff stay identical.

New cam_twn constant (decimal UPPER_SNAKE, `b_cam_twn.cpp:7`):
`CAM_TWN_MESSAGE_HEAD_WORD_COUNT 4`. Rule 7 fix: `b_cam_twn.cpp:576` replaces
`messageWords += 4;` with `messageWords += CAM_TWN_MESSAGE_HEAD_WORD_COUNT;`
(the typed `CAM_TWN_WORD *` cursor advances by the four-dword `MESSAGE_HEAD`
payload offset; same `add ..., 10h` / two reference `[ebp-0x68]` cursor
stores in `CAM_TWN::ProcessMessage(BYTE*)`, row 92.37% residue unchanged).

Documented cam_twn exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Real reference parameter names: `CAM_TWN.h:33` and `b_cam_twn.cpp:359` `xyztoaxay(float x, float y, float z, float x1, float y1, float z1, float *ax, float *ay)` (`x1`, `y1`, `z1`) | 6 | Real original parameter names fixed by the reference trace string `g_funcXyzName` at `0x10009170`: `"void CAM_TWN::xyztoaxay(float x,float y,float z,float x1,float y1,float z1,float* ax,float* ay)"` (`docs/strings/cam_twn.json`, `notes/cam_twn.md`); AGENTS rule 6 allows real names from `ref/`. `x`/`y`/`z` are conventional coordinates; renaming `x1`/`y1`/`z1` would contradict the reference signature string. |
| Real reference parameter names: `CAM_TWN.h:34` and `b_cam_twn.cpp:472` `chaek_free_pos(int id1, int id2)` (`id1`, `id2`) | 6 | Real original parameter names fixed by the reference trace string `g_funcFreePosName` at `0x100092a4`: `"float CAM_TWN::chaek_free_pos(int id1,int id2)"` (`docs/strings/cam_twn.json`, `notes/cam_twn.md`); AGENTS rule 6 allows real names from `ref/`. |
| Flexible-tail layout member: `b_cam_twn.cpp:33` `CAM_TWN_WORD params[1];` in `CAM_TWN_DATA` | 8 | Classic trailing `[1]` flexible-member placeholder for the variable-length message payload after `MESSAGE_HEAD head` (`CAM_TWN_DATA` overlay at `b_cam_twn.cpp:31-34,573`); offsets/API layout are fixed, same class as §8.1/§8.3 `MESSAGE_*::text[1]`/`items[1]` and `BspNode::m_ids[1]` §8.3. |

No external module includes `CAM_TWN.h` across `sd1_source/` (excluding
BUILD/TOOLCHAIN); only cam_twn sources were rebuilt and remeasured. No new
original-engine bug was identified by these style-only changes, no source
comments were added and scanner/tests were not changed. Verification: cam_twn
accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target cam_twn
--skip-build` parity `.text 0x715a` bytes on both sides; `update_html.py
--include-exact cam_twn` regenerated `cam_twn.html`, `cam_twn_full.html`,
`cam_twn.json`, `cam_twn_full.json` and `index.html`; all 210 canonical target
JSON reports match `baseline-style-audit` semantically (0 row/matching/diff/
recomp differences ignoring timestamp/source; the other targets' canonical
JSON files were not rewritten); cam_twn 21/21 implemented, Accuracy/Progress
98.75% (pre-existing `CheckZombi` effective 100.00% raw 95.08, `Execute`
87.20%, `ProcessMessage(dword,dword,dword)` 94.08% and
`ProcessMessage(BYTE*)` 92.37% residues unchanged), overall 4632/4632,
99.361729%; cam_twn `datacmp` 12 variables / 0 issues, `verexp` empty,
`reccmp-vtable` 3/3 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-m4.json` (cam_twn candidate 11, all
documented above; total candidate 638).

### 8.25. sea (SM-01)

The SM-01 batch audited every sea candidate from the fresh module scan
(12 candidates: r6 10, r8 2; before summary candidate=638). 10 candidates were
fixed and 2 remain as explicitly documented exceptions below (scanner keeps
them `candidate`; no blanket suppression was added). Fixed categories: rule 6 8,
rule 8 2.

Rule 8 fixes: `SEA.h:18-19` adds decimal capacity constants
`SEA_MATRIX_ELEMENT_COUNT 16` and `SEA_COS_TABLE_CAPACITY 1023`; `SEA.h:28`
uses `SEA_MATRIX_ELEMENT_COUNT` for `SEA_MATRIX::m` (same 16-float 4x4 matrix
layout as `GAME_MATRIX::m`/`TARGET_MATRIX::m`); `SEA.cpp:12` uses
`SEA_COS_TABLE_CAPACITY` for the static `g_cosTable` declaration (size 1023,
reference global layout preserved; the reference 1024-iteration
`SEA::GenerateCosTable` out-of-bounds write into `g_sinWave[0]` is preserved
verbatim as original-engine bug #54 in `docs/original-engine-bugs.md`,
`ref/rea/ida/sea/asm/10002E70.asm`, `SEA::GenerateCosTable` stays 100.00%).
Rule 6 fixes: `SEA.cpp:804-807,816-835` rename the `SEA::Realize` normal-loop
locals `dirZ2`/`dirZ3`/`dirX2`/`dirX3` to `dirWaveZ2`/`dirWaveZ3`/`dirWaveX2`/
`dirWaveX3` and `idxZ2`/`idxZ3`/`idxX2`/`idxX3` to `phaseIndexZ2`/
`phaseIndexZ3`/`phaseIndexX2`/`phaseIndexX3` (wave-direction derivatives and
cos-table indices for wave layers 2/3); the names keep the original C1XX
name-hash buckets (11/12/3/4 and 0/1/8/9), so `SEA::Realize` stays at its
pre-existing 53.52% source-form residue and the reccmp diff is unchanged.

Documented sea exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Virtual slot placeholder name: `SEA.cpp:403` `void SEA::f9(dword, dword, dword, dword, dword)` | 6 | Virtual-slot PDB/catalogue/vtable identity `?f9@SEA@@UAEXKKKKK@Z` (declaration `COMMON_H/sea_entity.h:57`, `SEA` vtable `0x1000a0f0` slot 9); already documented in §8.1 virtual slot placeholder names (`notes/sea.md:51,73`). |
| Conventional matrix field: `SEA.h:28` `float m[SEA_MATRIX_ELEMENT_COUNT];` | 6 | 4x4 matrix storage named `m` in `SEA_MATRIX`, built and read by `SEA_MATRIX::Build`/`SEA::Realize` (`SEA.cpp:77-101,599-604`); same conventional matrix-field class as §8.1 `GAME_MATRIX::m[16]`, §8.7 `NSEA_MAT3::m` and §8.21 `TARGET_MATRIX::m`. Extent is now the named constant; layout/indexing unchanged. |

Documented non-scanner directive: `SEA.cpp:532` `#pragma optimize("y", off)` / `:964` `#pragma optimize("y", on)` scope `SEA::Realize` (B09-N2). `#pragma optimize` is not forbidden by AGENTS.md rules 1-8 and `style_rules_scan.py` does not classify it; recorded here for completeness. Reference `ref/rea/ida/sea/asm/100015C0.asm` has the EBP frame `push ebp; mov ebp,esp; sub esp,17Ch` and the user-approved `rdtsc` asm at `0x10001c36`; `notes/sea.md:153-158` describes the pragma scope and now points to §8.25 (notes synced). `SEA::Realize` remains at its pre-existing 53.52% source-form residue; `SEA` is 24/24.

No new sea constants beyond the two above. Only `SEA.h` is included by sea
sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); `COMMON_H/sea_entity.h`
was not changed, so only sea was rebuilt and remeasured. No new original-engine
bug was identified, no source comments were added and scanner/tests were not
changed. Verification: sea accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target sea --skip-build` parity `.text 0x86c2` bytes on
both sides; `update_html.py --include-exact` regenerated `sea.html`,
`sea_full.html`, `sea.json`, `sea_full.json` and `index.html`; all 210
canonical target JSON reports match `baseline-style-audit` semantically (0
row/matching/diff/recomp differences ignoring timestamp/source); sea 24/24
implemented, Accuracy/Progress 98.06% (pre-existing `SEA::Realize` 53.52%
residue unchanged), overall 4632/4632, 99.361729%; sea `datacmp` 12 variables /
0 issues, `verexp` empty, `reccmp-vtable` 3/3 100%, `annotations_lint --strict`
clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes
LF; final scan `%TEMP%\opencode\style-audit-after-s1.json` (sea candidate 2,
documented above; total candidate 549).

### 8.26. XWINDOWS (SM-01)

The SM-01 batch audited every XWINDOWS candidate from the fresh module scan
(10 candidates: r6 10; before summary candidate=638). All 10 candidates were
fixed; no candidate exceptions remain. Fixed categories: rule 6 10.

Rule 6 fixes in `XWINDOWS/b_background.cpp`: `Faces` (`:288,295,297,301`)
renames the scaled area-width local `w` to `areaWidth`; `QuadBand`
(`:398,403,409,411,414,416,418,420,422,424`) renames the doubled font height
`h2` to `fontSpan`; `DrawQuads` (`:511-548`) renames the ten render-state
query locals to semantic roles: `old17`/`out17` -> `zFuncStatus`/`zFuncValue`,
`old1B`/`out1B` -> `alphaResult`/`alphaSavedValue`, `old03`/`out03` ->
`textureAddressStatus`/`textureAddressSaved`, `old12`/`out12` ->
`minFilterResult`/`minFilterState`, `old11`/`out11` ->
`textureMagStateResult`/`magOldValue` (GetRenderState query result paired with
the current render-state value; reference `RENDER_STATE_*` values in
`COMMON_H/service.h:9,14,15,20,22`). Every replacement keeps the original C1XX
name-hash bucket and declaration order (`areaWidth` b7 = `w` 7; `fontSpan` b8
= `h2` 8; `zFuncStatus` 2/`zFuncValue` 0; `alphaResult` 13/`alphaSavedValue`
11; `textureAddressStatus` 10/`textureAddressSaved` 8; `minFilterResult`
13/`minFilterState` 11; `textureMagStateResult` 12/`magOldValue` 10), so
`Faces`/`DrawQuads` stay 100.00%, `QuadBand` stays at its pre-existing 53.10%
schedule residue, and every row/diff is unchanged from baseline. No new
constants were needed. `XWINDOWS.h`/`ws_background_types.h` were not changed;
only XWINDOWS sources include `XWINDOWS.h` (verified across `sd1_source/`
excluding BUILD/TOOLCHAIN), so only XWINDOWS was rebuilt and remeasured.

Documented XWINDOWS exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| API screen-size pair locals: `b_background.cpp:246` `long size[2];` in `ProcessMessage(SET_RECT)` and `c_list.cpp:44,314` `long size[2];` in `Init`/`ProcessMessage(SET_RECT)` | 8 (API format tuple) | `size` is passed directly to the reference `VAPI::GetScreenSize(void *screenSize)` API (`COMMON_H/vapi.h:67`), whose contract is a two-dword width/height output pair; the literal two is the API output shape, not a fixed game array capacity. The same pair is named `WS_EDITSTRING_SCREEN_SIZE_COMPONENT_COUNT`/`WS_HMENU_SCREEN_SIZE_COMPONENT_COUNT` (2) in sibling modules; the local pair is stack-only and does not change layout/codegen (B16-m3). |
| Opaque offset/placeholder fields: `XWINDOWS.h:71` `m_unused25C`, `XWINDOWS.h:108` `m_unknown88C` | 6, 8 | `m_unused25C` is an unreferenced `XW_WIDGET` layout slot at `+0x25C`; `m_unknown88C` is the manager tail at `+0x88C`, whose only access is `d_manager.cpp:20 item->m_unknown88C = -1`, matching reference `ref/rea/ida/XWINDOWS/asm/10003860.asm` `0x10003877 mov dword ptr [eax+88Ch], 0FFFFFFFFh` and `notes/xwindows.md:113-117`. No read or reference semantic name exists; offset/placeholder names preserve the validated layout (rule 6 `unk_*` placeholder class) without changing offsets. |
| Reference shared-exit gotos: `c_list.cpp:456,538,588` `goto done;`/`done:` in `WS_LIST::ProcessMessage`, and `d_manager.cpp:98,105` `goto found;`/`found:` in `XWINDOWS::CreateWidget` | 5 | Single forward exits to the shared return/allocation epilogue, matching the reference block layout (`notes/xwindows.md:124-126`); scanner classifies them as `goto_cleanup` `likely_exempt` (`notes` B16-N2). Not goto spaghetti; structured rewrites would add post-branch conditions. |

No new original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: XWINDOWS accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target XWINDOWS --skip-build`
parity `.text 0x77b2` bytes on both sides; `update_html.py --include-exact`
regenerated the XWINDOWS HTML/JSON pair and `index.html`; all 210 canonical
target JSON reports match `baseline-style-audit` semantically; XWINDOWS 38/38
implemented, Accuracy/Progress 98.42% (pre-existing `WS_BACKGROUND::QuadBand`
53.10% and `XWINDOWS::ProcessMessage(unsigned char *)` 86.89% residues
unchanged), overall 4632/4632, 99.361729%; XWINDOWS `datacmp` 2 variables / 0
issues, `verexp` empty, `reccmp-vtable` 4/4 100%, `annotations_lint --strict`
clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and
docs/notes LF; final scan `%TEMP%\opencode\style-audit-after-s1.json` (XWINDOWS
candidate 0; total candidate 549).

### 8.27. WS_BACKGROUND (SM-01)

The SM-01 batch audited every WS_BACKGROUND candidate from the fresh module scan
(10 candidates: r6 10; before summary candidate=638). All 10 candidates were
fixed; no candidate exceptions remain. Fixed categories: rule 6 10.

The standalone WS_BACKGROUND source mirrors the XWINDOWS background helpers with
the same module-local names. Rule 6 fixes in `WS_BACKGROUND/WS_BACKGROUND.cpp`:
`Faces` (`:311,322,323,325`) renames `w` to `areaWidth`; `QuadBand`
(`:422,425,430,436,438,441,443,445,447,449,451`) renames `long h2` to
`long fontSpan`; `DrawQuads` (`:540-578`) applies the same semantic render-state
names as §8.26 (`zFuncStatus`/`zFuncValue`, `alphaResult`/`alphaSavedValue`,
`textureAddressStatus`/`textureAddressSaved`, `minFilterResult`/`minFilterState`,
`textureMagStateResult`/`magOldValue`). Every local keeps its original C1XX
name-hash bucket (b7, b8 and the same 2/0, 13/11, 10/8, 13/11, 12/10 pairs), so
`Faces`/`DrawQuads` stay 100.00%, `QuadBand` stays at its pre-existing 55.26%
schedule residue, and every row/diff is unchanged from baseline. No new
constants were needed. `WS_BACKGROUND.h`/`ws_background_types.h` were not
changed; only WS_BACKGROUND sources include `WS_BACKGROUND.h` (excluding
BUILD/TOOLCHAIN), so only WS_BACKGROUND was rebuilt and remeasured.

Documented WS_BACKGROUND exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| API screen-size pair local: `WS_BACKGROUND.cpp:259` `long size[2];` in `ProcessMessage(SET_RECT)` | 8 (API format tuple) | Passed directly to `VAPI::GetScreenSize(void *)` (`COMMON_H/vapi.h:67`), whose contract is the width/height two-dword output pair; literal two is the API output shape, not a fixed game capacity. Same class as the XWINDOWS locals in §8.26 and the named component constants in §8.60/§8.68; stack-only, layout/codegen unchanged (B16-m3). |

No new original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: WS_BACKGROUND accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target WS_BACKGROUND --skip-build`
parity `.text 0x5bd2` bytes on both sides; `update_html.py --include-exact`
regenerated the WS_BACKGROUND HTML/JSON pair and `index.html`; all 210 canonical
target JSON reports match `baseline-style-audit` semantically; WS_BACKGROUND
19/19 implemented, Accuracy/Progress 97.65% (pre-existing
`WS_BACKGROUND::QuadBand` 55.26% residue unchanged), overall 4632/4632,
99.361729%; WS_BACKGROUND `datacmp` 5 variables / 0 issues, `verexp` empty,
`reccmp-vtable` 2/2 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s1.json` (WS_BACKGROUND candidate 0; total
candidate 549).

### 8.28. twn_fontoms (SM-01)

The SM-01 batch audited every twn_fontoms candidate from the fresh module scan
(11 candidates: r6 10, r8 1; before summary candidate=638). 9 candidates were
fixed and 2 remain as explicitly documented exceptions below. Fixed
categories: rule 6 8, rule 8 1.

New twn_fontoms constant (decimal UPPER_SNAKE, `TWN_FONTOMS.h:21`):
`TWN_FONTOMS_TRACE_OUT_COUNT 3`. Rule 8 fix: `TWN_FONTOMS.h:90` uses it for
`TWN_FONTOMS::m_traceOut[3]`, the three-float trace output block passed to the
mesh trace calls (`c_twn.cpp:244,249,254`). Rule 6 fixes: `TWN_FONTOMS.h:101`
and `c_twn.cpp:23` rename `TwnDist` parameters `x1`/`y1`/`x2`/`y2` to
`startX`/`startY`/`endX`/`endY` (the 2D start/end point passed by `CheckZombi`
and `CheckMan`; same name in declaration and definition; `TwnDist` stays
100.00%).

Documented twn_fontoms exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Virtual slot placeholder name: `TWN_FONTOMS.h:50` `virtual dword f2(dword delta);` and `c_twn.cpp:393` `dword TWN_FONTOMS::f2(dword delta)` | 6 | Virtual-slot PDB/catalogue/vtable identity `?f2@TWN_FONTOMS@@UAEKK@Z` (`TWN_FONTOMS` vtable slot 2); same documented class as §8.1 virtual slot placeholder names (`Entity::f2`, `SHIP::f2`, `COORDINATOR::f2`, `SEA::f9`). Renaming breaks the annotation/vtable/PDB match. |

Only twn_fontoms sources include `TWN_FONTOMS.h` (excluding BUILD/TOOLCHAIN);
only twn_fontoms was rebuilt and remeasured. No new original-engine bug was
identified, no source comments were added and scanner/tests were not changed.
Verification: twn_fontoms accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target twn_fontoms --skip-build` parity `.text 0x7646`
bytes on both sides; `update_html.py --include-exact` regenerated the
twn_fontoms HTML/JSON pair and `index.html`; all 210 canonical target JSON
reports match `baseline-style-audit` semantically; twn_fontoms 36/36
implemented, Accuracy/Progress 100.00%, overall 4632/4632, 99.361729%;
twn_fontoms `datacmp` 12 variables / 0 issues, `verexp` empty,
`reccmp-vtable` 4/4 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s1.json` (twn_fontoms candidate 2,
documented above; total candidate 549).

### 8.29. PLANE (SM-01)

The SM-01 batch audited every PLANE candidate from the fresh module scan
(11 candidates: r5 9, r8 2; before summary candidate=638). All 11 candidates
were fixed; no candidate exceptions remain. Fixed categories: rule 5 9, rule 8 2.

New PLANE constants (decimal UPPER_SNAKE, `PLANE.h:22-23`):
`PLANE_ORDER_PAYLOAD_COUNT 3`, `PLANE_ORDER_DATA_WORD_COUNT 4`. Rule 8 fixes:
`PLANE.h:79` uses `PLANE_ORDER_PAYLOAD_COUNT` for
`PLANE_RECORD::m_payload[3]` (three payload words copied by `SetShipOrder`,
`c_plane.cpp:1102`); `c_plane.cpp:12` uses `PLANE_ORDER_DATA_WORD_COUNT` for
`PLANE_ORDER_DATA::dwords[4]` (the four-dword order payload `code/x/zero/z`).
Rule 5 fixes: `b_data_early.cpp:56,60,68` rename the shared failure exit
`readFailed` to the standard error-exit label `fail` (`fail: return 0;` already
allowed as cleanup/error-exit); `c_plane.cpp:289,293,313` (`GetGroupRatio`) and
`:328,339,354` (`BuildTargeters`) rename the shared zero/failure exit `zero` to
`fail` (`fail: return 0.0f;`/`return 0;`). Control flow and compiled output are
unchanged: `IDF::Open`, `PLANE::GetGroupRatio` and `PLANE::BuildTargeters`
remain 100.00% (reference `ref/rea/ida/PLANE/asm/10001290.asm`,
`10002200.asm`, `100022E0.asm`), and no structured rewrite was needed because
these are standard forward error-exit labels. No external module includes
`PLANE.h` (excluding BUILD/TOOLCHAIN; `NAVIGATOR.h` includes were not changed);
only PLANE was rebuilt and remeasured. No new original-engine bug was
identified, no source comments were added and scanner/tests were not changed.
Verification: PLANE accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target PLANE --skip-build` parity `.text 0x8294` bytes on
both sides; `update_html.py --include-exact` regenerated the PLANE HTML/JSON
pair and `index.html`; all 210 canonical target JSON reports match
`baseline-style-audit` semantically; PLANE 43/43 implemented,
Accuracy/Progress 100.00% (pre-existing effective-100 `PLANE::HandleCommand2000`
raw 96.08 residue unchanged), overall 4632/4632, 99.361729%; PLANE `datacmp` 2
variables / 0 issues, `verexp` empty, `reccmp-vtable` 4/4 100%,
`annotations_lint --strict` clean, pytest 177 passed, `git diff --check` clean,
EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s1.json` (PLANE candidate 0; total candidate
549).

### 8.30. WaterTrail (SM-02)

The SM-02 batch audited every WaterTrail candidate from the fresh module scan
(10 candidates: r2 2, r6 6, r8 2; before summary candidate=638). 8 candidates
were fixed and 2 remain as explicitly documented exceptions below. Fixed
categories: rule 2 2, rule 6 4, rule 8 2.

Rule 6 fixes: `WATER_TRAIL.h:92` renames the `TRAIL_LINE` plane-equation
constant `d` to `offset` (all uses updated in `d_helpers.cpp:16,21,44,57,74,89,
143,144,157` and `c_points.cpp:302,305,312,322,336-339,364-365,368,371`);
`WATER_TRAIL.h:105-107` renames `TRAIL_INDEX` index fields `i0`/`i1`/`i2` to
`index0`/`index1`/`index2` (same naming as `TRAIL_FACE::index0/1/2`,
`c_points.cpp:254-256`). Rule 2 fixes: `b_core.cpp:71` and `e_entity.cpp:119`
drop the `(void)` discard from the reference-required `SEA::WaveHeight` /
`COORDINATOR::GetFloat(3)` calls (plain expression statements preserve the
calls and compiled code; these were not artificial unused-variable tricks).
Rule 8 fixes: `e_entity.cpp:57,72` replace the hex payload-size offsets
`head.id - 0x10 != 8` and `head.id - 0x10 != 0x18` with
`head.id - sizeof(MESSAGE_HEAD) != sizeof(TRAIL_ADJUST_MESSAGE) - sizeof(MESSAGE_HEAD)`
and the corresponding `TRAIL_CONFIGURE_MESSAGE` expression (same 0x10/8 and
0x10/0x18 constants; the message structs are the local typed payloads at
`e_entity.cpp:8-26`). All rows/diffs are unchanged except that the
`BuildStrip` residue's reference symbol annotation renders the renamed field as
`g_indices[0].index2` instead of `g_indices[0].i2` (same offset, same
instructions and matching 80.36%; this is a PDB symbol-display string, not a
code/matching change).

Documented WaterTrail exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Conventional texture coordinates: `WATER_TRAIL.h:34-35` `TRAIL_MESH_VERTEX::u/v` | 6 | D3D texture coordinates in the fixed 0x28-byte `TRAIL_MESH_VERTEX` layout written by `TRAIL_POINT::Append`/`ProjectVertexToEdges`/`FinishVertexUV` (`d_helpers.cpp:143-144`, `c_points.cpp`); same documented class as §8.1/§8.7/§8.12/§8.23/§8.24 UV fields. Layout/types preserved. |

Only WaterTrail sources include `WATER_TRAIL.h` (excluding BUILD/TOOLCHAIN);
only WaterTrail was rebuilt and remeasured. No new original-engine bug was
identified, no source comments were added and scanner/tests were not changed.
Verification: WaterTrail accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target WaterTrail --skip-build` parity `.text 0x8dd2`
bytes on both sides; `update_html.py --include-exact` regenerated the
WaterTrail HTML/JSON pair and `index.html`; all 210 canonical target JSON
reports match `baseline-style-audit` semantically (0 row/matching/name/recomp
differences; the sole displayed-symbol string difference is the documented
`g_indices[0].i2` -> `g_indices[0].index2` annotation in `BuildStrip`); WaterTrail
48/48 implemented, Accuracy/Progress 98.90% (pre-existing residues
`WATER_TRAIL_CORE::Update` 79.49%, `BuildStrip` 80.36%, `WATER_TRAIL::UpdateTrail`
87.27% unchanged), overall 4632/4632, 99.361729%; WaterTrail `datacmp` 31
variables / 0 issues, `verexp` empty, `reccmp-vtable` 6/6 100%,
`annotations_lint --strict` clean, pytest 177 passed, `git diff --check` clean,
EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s1.json` (WaterTrail candidate 2, documented
above; total candidate 549).

### 8.31. CAMERA_FOLLOW (SM-02)

The SM-02 batch audited every CAMERA_FOLLOW candidate from the fresh module scan
(10 candidates: r6 6, r7 1, r8 3; before summary candidate=638). 9 candidates
were fixed and 1 remains as an explicitly documented exception below. Fixed
categories: rule 6 6, rule 7 1, rule 8 2.

New CAMERA_FOLLOW constants (decimal UPPER_SNAKE, `CAMERA_FOLLOW.h:24-26`):
`CAMERA_FOLLOW_EVENT_DATA_CAPACITY 4`, `CAMERA_FOLLOW_MESSAGE_HEAD_WORD_COUNT 4`,
`CAMERA_FOLLOW_TRIANGLE_VERTEX_COUNT 3`. Rule 8 fixes: `b_camera.cpp:19` uses
`CAMERA_FOLLOW_EVENT_DATA_CAPACITY` for `g_eventData` (the four-byte
`MSG_CORE_GET_CONTROLS` output buffer passed at `:47`). Rule 6 fixes:
`CAMERA_FOLLOW.h:35-36` renames `CAMERA_FOLLOW_WORD` union fields `d`/`f` to
`dwordValue`/`floatValue` (same bit-pun contract as `CAM_TWN_WORD`/
`SHIP_DEF_VALUE`, all payload reads updated at `b_camera.cpp:799-930`);
`b_camera.cpp:91-99` and `c_move.cpp:6,11` rename the inline `VectorLength`/
`NormalizeVector` parameters `v` to `sourceVec` (keeps C1XX bucket 6; both
inline helpers and their callers compile identically). Rule 7 fix:
`b_camera.cpp:790` replaces `payloadPtr += 4` with
`payloadPtr += CAMERA_FOLLOW_MESSAGE_HEAD_WORD_COUNT` (four dwords of
`MESSAGE_HEAD`, same `add ..., 10h` pointer step). Rule 8 fix:
`d_trace.cpp:31` uses `CAMERA_FOLLOW_TRIANGLE_VERTEX_COUNT` for the triangle
edge loop bound (`< 3`, same `m_triangleCount`/`indices[3]` walk matching
`VideoCamera`/`NAVIGATOR`/`ENGINE` triangle vertex constants).

Documented CAMERA_FOLLOW exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Flexible-tail message payload: `CAMERA_FOLLOW.h:42` `CAMERA_FOLLOW_WORD params[1];` in `CAMERA_FOLLOW_MESSAGE` | 8 | Classic trailing `[1]` flexible-member placeholder for the variable-length message parameter stream after `MESSAGE_HEAD head` (`CAMERA_FOLLOW.h:39-41`, read through the in-place `payloadPtr` cursor at `b_camera.cpp:788-930`); cannot be replaced by a capacity constant without changing offsets/API. Same class as §8.1/§8.3/§8.24 `MESSAGE_*`/`CAM_TWN_DATA` flexible-tail `[1]` members. |
| Compiler inline-depth directive: `c_move.cpp:13-15` `#pragma inline_depth(0)` / `#pragma inline_depth()` around `NormalizeVector` | directive (not a rule 1-8 construct) | `#pragma inline_depth` controls VC6 inlining only and is not forbidden by AGENTS.md; recorded for completeness (B05-F07). The inline `VectorLength`/`NormalizeVector`/`MakeNormal` helpers reproduce the single out-of-line `CVECTOR::CVECTOR` call in `Camera::Move` (`0x100046c0`, `ref/rea/ida/CAMERA_FOLLOW/asm/100046C0.asm` `0x10004b77 call sub_10005260`; row 96.07% with pre-existing residue) and its three copy layers without emitting extra module bodies (`notes/camera_follow.md:84-86`). The pragma was not separately re-measured in this docs-only pass; kept as the source shape that produces the reference call/frame. |

Only CAMERA_FOLLOW sources include `CAMERA_FOLLOW.h` (excluding
BUILD/TOOLCHAIN); only CAMERA_FOLLOW was rebuilt and remeasured. No new
original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: CAMERA_FOLLOW accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target CAMERA_FOLLOW --skip-build`
parity `.text 0xae4a` bytes on both sides; `update_html.py --include-exact`
regenerated the CAMERA_FOLLOW HTML/JSON pair and `index.html`; all 210
canonical target JSON reports match `baseline-style-audit` semantically;
CAMERA_FOLLOW 21/21 implemented, Accuracy/Progress 98.94% (pre-existing residues
`Camera::Execute` 81.67%, `Camera::Move` 96.07% unchanged), overall 4632/4632,
99.361729%; CAMERA_FOLLOW `datacmp` 9 variables / 0 issues, `verexp` empty,
`reccmp-vtable` 3/3 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s1.json` (CAMERA_FOLLOW candidate 1,
documented above; total candidate 549).

### 8.32. shelf (SM-02)

The SM-02 batch audited every shelf candidate from the fresh module scan
(9 candidates: r6 3, r7 4, r8 2; before summary candidate=638). 6 candidates
were fixed and 3 remain as explicitly documented exceptions below. Fixed
categories: rule 6 1, rule 7 4, rule 8 1.

New shelf constant (decimal UPPER_SNAKE, `SHELF.h:13`):
`SHELF_TRIANGLE_VERTEX_COUNT 3`. Rule 6/8 fixes: `SHELF.h:33` renames the
`SHELF_TRIANGLE` index array `int v[3]` to `int indices[SHELF_TRIANGLE_VERTEX_COUNT]`
and updates all 30 `triangle->v[...]` stores in `SHELF.cpp:240-365`
(consistent with `TRAIL_FACE`/`TRAIL_INDEX` index naming). Rule 7 fixes in
`SHELF.cpp`: `:315` uses indexed address `&m_mesh.vertices[vertexStride - 1]`
instead of `m_mesh.vertices + vertexStride - 1`; `:324,354` use the same scalar
index expressions written without the flagged array-stride form
(`skirtBase + 2 * vertexStride`, `skirtBase + 3 * vertexStride`); `:326` writes
`2 * vertexStride - 1` instead of `vertexStride + vertexStride - 1`. These are
integer vertex-index calculations (no byte walking); the values and compiled
code are unchanged (`SHELF::Realize` stays at its pre-existing 43.22%
schedule/register residue and `GenerateHeights` 70.31%).

Documented shelf exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Flexible-tail message string: `SHELF.h:17` `char textureName[1];` in `SHELF_SET_PARAMETER_MESSAGE` | 8 | Classic trailing `[1]` flexible-member placeholder in the `MSG_ENGINE_SET_PARAMETER` payload addressed at `SHELF.cpp:385-387` after the leading length dword; offsets/API layout are fixed, same class as §8.1/§8.3/§8.24 flexible-tail `[1]` members. |
| Conventional texture coordinates: `SHELF.h:25-26` `SHELF_VERTEX::u/v` | 6 | D3D texture coordinates in the fixed `SHELF_VERTEX` mesh layout written by `MakeEdgeVertex`/`Realize` (`SHELF.cpp:110-111,203-204`); same documented class as §8.1/§8.7/§8.12/§8.23/§8.30 UV fields. Layout/types preserved. |

Only shelf sources include `SHELF.h` (excluding BUILD/TOOLCHAIN); only shelf was
rebuilt and remeasured. No new original-engine bug was identified, no source
comments were added and scanner/tests were not changed. Verification: shelf
accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target shelf
--skip-build` parity `.text 0x52c2` bytes on both sides; `update_html.py
--include-exact` regenerated the shelf HTML/JSON pair and `index.html`; all 210
canonical target JSON reports match `baseline-style-audit` semantically; shelf
13/13 implemented, Accuracy/Progress 93.35% (pre-existing residues
`SHELF::Realize` 43.22%, `GenerateHeights` 70.31% unchanged), overall 4632/4632,
99.361729%; shelf `datacmp` 2 variables / 0 issues, `verexp` empty,
`reccmp-vtable` 2/2 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s1.json` (shelf candidate 3, documented
above; total candidate 549).

### 8.33. Smoke (SM-02)

The SM-02 batch audited every Smoke candidate from the fresh module scan
(9 candidates: r1 7, r6 2; before summary candidate=638). All 9 candidates were
fixed; no candidate exceptions remain. Fixed categories: rule 1 7, rule 6 2.

Rule 1 fixes: `Smoke/d_container.cpp:56,58,60,62,64,66,68` replace the seven
raw cast-deref payload reads `*(dword/long/float *)data` with typed pointer
views `*reinterpret_cast<dword *>(data)`, `*reinterpret_cast<long *>(data)` and
`*reinterpret_cast<float *>(data)` (same types, reads and four-byte
`data += sizeof(...)` byte cursor after `MESSAGE_HEAD`; reference
`CSmokeContainer::ProcessMessage` `ref/rea/ida/Smoke/asm/10002220.asm`
`0x10002287-0x100022d1` advances the `LPBYTE data` parameter with
`mov [eax]; add eax,4; mov [ebp+arg_0],eax`). The `reinterpret_cast`
serialization/raw-buffer pointer view is the accepted rule-1 form documented in
§8.1 (same M-3 Boarding precedent); scanner rule 1 does not flag it, no struct
or helper is introduced, and `CSmokeContainer::ProcessMessage` keeps the same
80.57% residue, frame, instructions and diff as baseline.

Rule 6 fix: `Smoke/smoke.h:41-42` renames `CFireFort::SMOKE_TIME` union fields
`f`/`u` to `floatValue`/`dwordValue` (same bit-pun contract as
`CAM_TWN_WORD`/`SHIP_DEF_VALUE`/`MAN_VALUE`), with all reads/writes updated in
`b_fire.cpp:15-16,44-45,59-60,72,97,110,129,209`; layout and compiled code are
unchanged.

Only Smoke sources include `smoke.h` (excluding BUILD/TOOLCHAIN); only Smoke
was rebuilt and remeasured. No new original-engine bug was identified, no
source comments were added and scanner/tests were not changed. Verification:
Smoke accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target
Smoke --skip-build` parity `.text 0x643a` bytes on both sides;
`update_html.py --include-exact Smoke` regenerated the Smoke HTML/JSON pair and
`index.html`; all 210 canonical target JSON reports match
`baseline-style-audit` semantically (Smoke rows and diff match baseline
exactly); Smoke 35/35 implemented, Accuracy/Progress 99.27% (pre-existing
residues `CSmoke::Init` 93.75%, `CSmokeContainer::ProcessMessage` 80.57%
unchanged), overall 4632/4632, 99.361729%; Smoke `datacmp` 6 variables / 0
issues, `verexp` empty, `reccmp-vtable` 5/5 100%, `annotations_lint --strict`
clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and
docs/notes LF; final scan `%TEMP%\opencode\style-audit-after-s1.json` (Smoke
candidate 0; total candidate 549).

### 8.34. SQUAD_CONTROL (SM-02)

The SM-02 batch audited every SQUAD_CONTROL candidate from the fresh module scan
(3 candidates: r6 3; before summary candidate=638). All 3 candidates were fixed;
no candidate exceptions remain. Fixed categories: rule 6 3.

Rule 6 fixes: `b_quad.cpp:57-66` and `c_icon.cpp:66-75` rename the `du + 1.0f`
upper-UV local `du2` to `duFinal` (both helpers share the same UV layout); the
name keeps the original C1XX name-hash bucket 14, so `SQC_QUAD::Setup` and
`ICON_HP::Setup` stay 100.00%. `c_icon.cpp:104-124` renames the inverse-width
UV increment `w` to `uvIncrement` (bucket 7 preserved), so `ICON_HP::SetupEx`
stays 100.00%.

Documented SQUAD_CONTROL exception (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Reference-shape dead-path local: `a_helpers.cpp:15-64` `SQC_FindChar` (`int spilledLength;` `:21`, assigned `:32`, dead `if (spilledLength == 0) goto fail;` `:56-57`) | 2 (reference-shape code) | After the `if (!strlen(text)) goto fail;` guard (`:25`), `textLen` is always `> 0`, so the `:56-57` branch is unreachable and `spilledLength` is write-only; VC6 emits warning C4700 for the uninitialized read (`notes/squad_control.md:437-444`). The reference body contains the same dead test: `ref/rea/ida/SQUAD_CONTROL/asm/100032B0.asm` `0x100032f1 mov [esp+1Ch+var_4], ebx`, `0x10003322 mov ebx, [esp+1Ch+var_4]`, `0x10003338 mov eax, [esp+1Ch+var_4]; 0x1000333c test eax,eax; 0x1000333e jz short loc_10003357`. Retained to preserve the reference frame/dead branch (the branch is unreachable at runtime); not a new dummy local. |

No new constants were needed; `SQUAD_CONTROL.h` was not changed
and only SQUAD_CONTROL sources reference the changed `.cpp` locals, so only
SQUAD_CONTROL was rebuilt and remeasured. No new original-engine bug was
identified, no source comments were added and scanner/tests were not changed.
Verification: SQUAD_CONTROL accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target SQUAD_CONTROL --skip-build` parity `.text 0xc42a`
bytes on both sides; `update_html.py --include-exact` regenerated the
SQUAD_CONTROL HTML/JSON pair and `index.html`; all 210 canonical target JSON
reports match `baseline-style-audit` semantically; SQUAD_CONTROL 84/84
implemented, Accuracy/Progress 99.89% (pre-existing residues
`SQC_ACTION_ICON::Draw` 94.42%, `SQUAD_CONTROL::CycleCommandNext` 96.74%
unchanged), overall 4632/4632, 99.361729%; SQUAD_CONTROL `datacmp` 26 variables
/ 0 issues, `verexp` empty, `reccmp-vtable` 3/3 100%, `annotations_lint
--strict` clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and
docs/notes LF; final scan `%TEMP%\opencode\style-audit-after-s1.json`
(SQUAD_CONTROL candidate 0; total candidate 549).

### 8.35. MAN (SM-02)

The SM-02 batch audited every MAN candidate from the fresh module scan
(9 candidates: r6 4, r7 2, r8 3; before summary candidate=638). 4 candidates
were fixed and 5 remain as explicitly documented exceptions below. Fixed
categories: rule 6 2, rule 8 2.

New MAN constants (decimal UPPER_SNAKE, `MAN.h:33-34`): `MAN_ACTION_COUNT 39`,
`MAN_HIT_OUT_COMPONENT_COUNT 3`. Rule 6 fixes: `MAN.h:74-75` renames
`MAN_VALUE` union fields `w`/`f` to `dwordValue`/`floatValue` (same bit-pun
contract as `CAM_TWN_WORD`/`SHIP_DEF_VALUE`; all `m_payloadValue` reads updated
at `c_man.cpp:205-219`). Rule 8 fixes: `MAN.h:130` uses `MAN_ACTION_COUNT` for
`MAN::m_actions[39]`; `MAN.h:182` uses `MAN_HIT_OUT_COMPONENT_COUNT` for
`MAN::m_hitOut[3]` (three-float trace output passed to `m_meshService->TraceModel`
at `d_logic.cpp:192-203`).

Documented MAN exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Virtual slot placeholder name: `MAN.h:88` `virtual dword f2(dword delta);` and `c_man.cpp:13` `dword MAN::f2(dword delta)` | 6 | Virtual-slot PDB/catalogue/vtable identity `?f2@MAN@@UAEKK@Z` (`MAN` vtable slot 2); same documented class as §8.1 virtual slot placeholder names (`Entity::f2`, `SHIP::f2`, `COORDINATOR::f2`, `SEA::f9`). Renaming breaks the annotation/vtable/PDB match. |
| Scalar float arithmetic false positive: `d_logic.cpp:106` `probeAZ = (cos(...) * probeRadius + projectedOffset) + model->m_pos.z` and `:114` `probeBZ = (cos(...) * probeRadius + projectedOffset) + model->m_pos.z` | 7 | Both operands are scalar `float` locals (`probeRadius` radius, `projectedOffset` forward projection, `d_logic.cpp:10-11,100`), not arrays/pointers: the scanner matches the `+ projectedOffset` name suffix as an array byte-offset. Same false-positive class as §8.12 `m_state.m_pos + dir * 99.99f` (`notes/man.md` `MAN::CheckCollision` residue preserves the reference arithmetic and x87 schedule). |
| Preserved original-engine bug: `d_logic.cpp:755` `memset(m_actions, 0, 0x578);` in `MAN::LoadActions` | 8 | Reference `ref/rea/ida/MAN/asm/10003F00.asm` `0x1000481f..0x1000482c` (`mov ecx, 15Eh; rep stosd`) clears 0x578 bytes = 35 of 39 `MAN_ACTION` records; the last four records (35..38) stay uninitialized/partially initialized. Preserved verbatim and recorded as original-engine bug #55 in `docs/original-engine-bugs.md` (`notes/man.md`). The 0x578 literal is the confirmed original defect witness, not an unnamed capacity. |

No external module includes `MAN.h` across `sd1_source/` (excluding
BUILD/TOOLCHAIN); only MAN sources were rebuilt and remeasured. No new
original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: MAN accepted+analysis rebuilt
with `pwsh 7`; `build_debug_vc6.py --target MAN --skip-build` parity `.text
0xa598` bytes on both sides; `update_html.py --include-exact` regenerated the
MAN HTML/JSON pair and `index.html`; all 210 canonical target JSON reports match
`baseline-style-audit` semantically; MAN 32/32 implemented, Accuracy/Progress
99.00% (pre-existing `MAN::CheckCollision` 67.90% residue unchanged), overall
4632/4632, 99.361729%; MAN `datacmp` 2 variables / 0 issues, `verexp` empty,
`reccmp-vtable` 5/5 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s1.json` (MAN candidate 5, documented above;
total candidate 549).

### 8.36. zombi (SM-03)

The SM-03 batch audited every zombi candidate from the fresh module scan
(14 candidates: r6 12, r8 2; before summary candidate=549). 11 candidates were
fixed and 3 remain as explicitly documented exceptions below (scanner keeps
them `candidate`; no blanket suppression was added). Fixed categories: rule 6
10, rule 8 1.

New zombi constant (decimal UPPER_SNAKE, `ZOMBI.h:32`):
`ZOMBI_ACTION_COUNT 39`, used for `ZOMBI::m_actions` at `ZOMBI.h:113` (same
39-record 40-byte action layout). Rule 6 fixes: `ZOMBI.h:37-38` renames
`ZOMBI_VALUE` bit-pun fields `w`/`f` to `dwordValue`/`floatValue` (all payload
reads updated at `c_logic.cpp:293-295`); `ZOMBI.h:218`/`b_idf.cpp:158-161`
rename the `CalcDistance` endpoints `x1`/`y1`/`x2`/`y2` to
`startX`/`startY`/`endX`/`endY`.

Documented zombi exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Virtual slot placeholder name: `ZOMBI.h:67` `virtual dword f2(dword delta);` and `d_ai.cpp:12` `dword ZOMBI::f2(dword delta)` | 6 | Virtual-slot PDB/catalogue/vtable identity `?f2@ZOMBI@@UAEKK@Z` (`ZOMBI` vtable slot 2 after the virtual destructor and `Init`); same documented class as 8.1/8.35 `Entity::f2`/`MAN::f2`/`SHIP::f2`/`COORDINATOR::f2`. Renaming changes the override/vtable and annotation identity. |
| Preserved original-engine bug: `d_ai.cpp:998` `memset(m_actions, 0, 0x578);` in `ZOMBI::LoadActions` | 8 | Reference `ref/rea/ida/zombi/asm/10004300.asm` clears `0x15E` dwords = `0x578` bytes = 35 of 39 `ZOMBI_ACTION` records; the last four records stay uninitialized/partially initialized. Preserved verbatim and recorded as original-engine bug #55 in `docs/original-engine-bugs.md` (`notes/zombi.md`). The literal is the confirmed defect witness, not an unnamed capacity. |

Only zombi sources include `ZOMBI.h` across `sd1_source/` (excluding
BUILD/TOOLCHAIN); only zombi was rebuilt and remeasured. No new original-engine
bug was identified, no source comments were added and scanner/tests were not
changed. Verification: zombi accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target zombi --skip-build` parity `.text 0xaa48` bytes on
both sides; `update_html.py --include-exact` regenerated the zombi HTML/JSON
pair and `index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail (none in the S-2 targets); zombi 42/42 implemented,
Accuracy/Progress 99.06% (pre-existing `ZOMBI::Init` 97.71%,
`ProcessMessage(unsigned char *)` 98.49%, `AvoidCollisions` 67.27%, `Execute`
98.93%, `LoadActions` 98.16% residues unchanged), overall 4632/4632,
99.361729%; zombi `datacmp` 0 issues, `verexp` empty, `reccmp-vtable` 5/5 100%,
`annotations_lint --strict` clean, pytest 177 passed, `git diff --check` clean,
EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s2.json` (zombi candidate 3, documented
above; total candidate 468).

### 8.37. FLAG (SM-03)

The SM-03 batch audited every FLAG candidate from the fresh module scan
(13 candidates: r6 9, r7 2, r1 2; before summary candidate=549). 10 candidates
were fixed and 3 remain as explicitly documented exceptions below. Fixed
categories: rule 1 2, rule 6 6, rule 7 2.

Rule 1 fixes: `a_core.cpp:772,786` replace the raw cast-deref payload reads
`*(word *)payload`/`*(float *)payload` with typed pointer views
`*reinterpret_cast<word *>(payload)`/`*reinterpret_cast<float *>(payload)`
(same read widths and four-byte payload layout; the serialization/raw-buffer
`reinterpret_cast` form accepted in 8.1/8.3/8.33; `FLAG::ProcessMessage`
stays 100.00%). Rule 6 fixes: `FLAG.h:109-111` rename `FLAG_FACE` triangle
indices `i0`/`i1`/`i2` to `vertexIndexA`/`vertexIndexB`/`vertexIndexC` (all
stores updated at `a_core.cpp:168-203,283-296`); `a_core.cpp:529-542` rename
the `FLAG::Render` wave locals `wave1`/`wave2`/`wave3` to
`sway`/`verticalMotion`/`twistDeltaValue` (semantic side-sway, upward and
twist terms; C1XX name-hash buckets 7/8/9 preserved so `FLAG::Render` stays at
its pre-existing 52.48% source-form residue with an unchanged diff). Rule 7
fixes: `a_core.cpp:553,665` replace `outVertex += 2`/`+= 3` with
`FLAG_FURLED_VERTEX_COLUMNS`/`FLAG_INITIAL_VERTEX_COLUMNS` (the existing
2/3-vertex row counts declared at `a_core.cpp:12,17`; same pointer steps).

Documented FLAG exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Conventional vector component: `FLAG.h:21` `double w;` in `FLAG_VEC4` | 6 | Fourth homogeneous vector component `w` (used by `FLAG_ScaleVec`/`FLAG_AddVec`/`FLAG_CrossVec` and the point/direction helpers at `FLAG.h:27-88`); same conventional `w` vector/matrix component class documented in 8.1 (`CVECTOR4::w`) and 8.3. Layout and math order must stay fixed. |
| Conventional texture coordinates: `FLAG.h:101-102` `float u; float v;` in `FLAG_VERTEX` | 6 | Texture coordinates in the 10-dword vertex layout (`x/y/z`, `m_normalX/Y/Z`, `u/v`, `color/specular`); conventional D3D UV names documented in 8.1/8.3/8.7/8.12/8.23. Renaming would touch the vertex writer and shader layout for no semantic gain. |

Only FLAG sources include `FLAG.h` across `sd1_source/` (excluding
BUILD/TOOLCHAIN); `coordinator.h` was not changed; only FLAG was rebuilt and
remeasured. No new original-engine bug was identified, no source comments were
added and scanner/tests were not changed. Verification: FLAG accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target FLAG --skip-build` parity
`.text 0x8622` bytes on both sides; `update_html.py --include-exact` regenerated
the FLAG HTML/JSON pair and `index.html`; all canonical target JSON reports
retain identical rows/names/matching/recomp/diffs apart from the pre-existing
S-1 baseline drift in sea/WaterTrail; FLAG 24/24 implemented,
Accuracy/Progress 97.58% (pre-existing `FLAG::Init` 89.43% and `FLAG::Render`
52.48% residues unchanged), overall 4632/4632, 99.361729%; FLAG `datacmp` 0
issues, `verexp` empty, `reccmp-vtable` 3/3 100%, `annotations_lint --strict`
clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and
docs/notes LF; final scan `%TEMP%\opencode\style-audit-after-s2.json` (FLAG
candidate 3, documented above; total candidate 468).

### 8.38. DIALOG_TERMINAL (SM-03)

The SM-03 batch audited every DIALOG_TERMINAL candidate from the fresh module
scan (13 candidates: r6 8, r1 2, r7 1, r8 2; before summary candidate=549).
All 13 candidates were fixed; no candidate exceptions remain. Fixed categories:
rule 1 2, rule 6 8, rule 7 1, rule 8 2.

New DIALOG_TERMINAL constants (decimal UPPER_SNAKE, `DIALOG_TERMINAL.h:28-29`):
`DIALOG_TERMINAL_EMPTY_STRINGS_CAPACITY 16` and
`DIALOG_TERMINAL_INI_DEFAULT_VALUE_CAPACITY 28`. Rule 8 fixes:
`a_main.cpp:21` uses the empty-strings capacity for `g_emptyStrings` (four
4-byte empty path segments read at `:208,266`); `b_path.cpp:8` uses the INI
default capacity for `g_iniDefaultValues` (read whole at `:118` and from
offset 4/8 at `:186,227`; same layout as ISLAND/ABORDAGE default buffers).
Rule 6 fixes: `DIALOG_TERMINAL.h:105`/`a_main.cpp:454` remove the unused
`long a, long b` parameter names from `Render(long, long)` (the body never
references them; same symbol `?Render@DIALOG_TERMINAL@@QAEKJJ@Z`);
`a_main.cpp:24-34` rename the `InitFace` parameters `u`/`v`/`a`/`b` to
`texU`/`texV`/`quadX`/`quadY` (writes `face->u = texU`, `face->a = quadX`,
`face->b = quadY`, `face->v = texV`), matching the semantic naming convention
used by the sibling quad helpers; the signature keeps its two-line layout and
every row (including `Init`, `Layout` 100.00% and `Render` 98.48%) retains the
baseline matching/diff. Rule 1/7 fixes: `a_main.cpp:422` replaces
`(MESSAGE_PAYLOAD_STRING *)(message + textOffset)` with the typed payload view
`reinterpret_cast<MESSAGE_PAYLOAD_STRING *>(&message[textOffset])` (same
protocol pointer arithmetic and byte offset); `a_main.cpp:931` replaces
`*(int *)recordData` with `*reinterpret_cast<int *>(recordData)` (uninitialized
record-buffer read preserved, same `DIALOG_RECORD_BYTES` frame/load shape).

No DIALOG_TERMINAL candidate exceptions remain.

Only DIALOG_TERMINAL sources include `DIALOG_TERMINAL.h` across `sd1_source/`
(excluding BUILD/TOOLCHAIN); only DIALOG_TERMINAL was rebuilt and remeasured.
No new original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: DIALOG_TERMINAL accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target DIALOG_TERMINAL
--skip-build` parity `.text 0xa482` bytes on both sides;
`update_html.py --include-exact` regenerated the DIALOG_TERMINAL HTML/JSON pair
and `index.html`; all canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail; DIALOG_TERMINAL 50/50 implemented, Accuracy/Progress 99.50%
(pre-existing `ProcessMessage(unsigned char *)` 95.05%, `Render` 98.48%,
`LOCALIZED_PATH::ResolveIni` 93.19%, `ResolveAt` 88.18% residues unchanged),
overall 4632/4632, 99.361729%; DIALOG_TERMINAL `datacmp` 0 issues, `verexp`
empty, `reccmp-vtable` 4/4 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s2.json` (DIALOG_TERMINAL candidate 0; total
candidate 468).

### 8.39. Cinema (SM-03)

The SM-03 batch audited every Cinema candidate from the fresh module scan
(13 candidates: r1 5, r5 3, r6 1, r7 1, r8 3; before summary candidate=549).
12 candidates were fixed and 1 remains as an explicitly documented exception
below. Fixed categories: rule 1 5, rule 5 3, rule 7 1, rule 8 3.

New Cinema constants (decimal UPPER_SNAKE, `CINEMA.h:25-27`):
`CINEMA_MESSAGE_PATH_CAPACITY 128`, `CINEMA_PATH_CAPACITY 256`,
`CINEMA_SCREEN_SIZE_COMPONENT_COUNT 2`. Rule 8 fixes: `CINEMA.cpp:118,120`
use `CINEMA_MESSAGE_PATH_CAPACITY` for both the incoming-name length guard and
its `buffer`; `CINEMA.cpp:134,379,1228-1229` use `CINEMA_PATH_CAPACITY` for the
model path buffers and `_splitpath` result buffers; `CINEMA.cpp:376,562,604,643`
use `CINEMA_SCREEN_SIZE_COMPONENT_COUNT` for the `GetScreenSize` width/height
holders (equal layout and constant operands). Rule 1/7 fixes:
`CINEMA.h:113,118,123,128,133,138` replace the five typed record-stream
C-style casts in `CINEMA_RECORD::Bytes/Payload/AfterHeader/Next/AfterPayload/
Advance` with single `reinterpret_cast` serialization views, and make those
accessors non-const because they return mutable byte/record views over the
record stream (no const caller exists; inline codegen unchanged). Rule 5 fix:
`CINEMA.cpp:311` adds the explicit `return;` at the end of the `finish:` cleanup
block of `CINEMA::StartEffect`; both forward `goto finish` exits (`:262,281`)
and the `finish:` label (`:304`) are now the explicit standard void
cleanup/error-exit pattern (`goto_cleanup`/`label_cleanup` in the scanner)
instead of candidates; `CINEMA::StartEffect` stays 100.00% and all 39 rows
remain exact.

Documented Cinema exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Virtual slot placeholder name: `CINEMA.h:319` `virtual dword f2(dword delta) { return 1; }` | 6 | Virtual-slot PDB/catalogue/vtable identity of slot 2 overriding `Entity::f2` (`COMMON_H/entity.h:23`; `CINEMA` vtable `0x1000c0c8` slot 2, `notes/cinema.md:18`). Renaming the override would break the vtable/override contract; same class as 8.1/8.35 virtual slot names. |

Only `Cinema/CINEMA.cpp` includes `CINEMA.h` across `sd1_source/` (excluding
BUILD/TOOLCHAIN); `coordinator.h` was not changed; only Cinema was rebuilt and
remeasured. No new original-engine bug was identified, no source comments were
added and scanner/tests were not changed. Verification: Cinema accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target Cinema --skip-build` parity
`.text 0xa260` bytes on both sides; `update_html.py --include-exact` regenerated
the Cinema HTML/JSON pair and `index.html`; all canonical target JSON reports
retain identical rows/names/matching/recomp/diffs apart from the pre-existing
S-1 baseline drift in sea/WaterTrail; Cinema 39/39 implemented, Accuracy/Progress
100.00% (all rows exact), overall 4632/4632, 99.361729%; Cinema `datacmp` 0
issues, `verexp` empty, `reccmp-vtable` 4/4 100%, `annotations_lint --strict`
clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and
docs/notes LF; final scan `%TEMP%\opencode\style-audit-after-s2.json` (Cinema
candidate 1, documented above; total candidate 468).

### 8.40. MESSAGE_TERMINAL (SM-04)

The SM-04 batch audited every MESSAGE_TERMINAL candidate from the fresh module
scan (8 candidates: r6 8; before summary candidate=549). All 8 candidates were
fixed; no candidate exceptions remain. Fixed categories: rule 6 8.

Rule 6 fixes in `MESSAGE_TERMINAL/MESSAGE_TERMINAL.cpp`: `Init` renames the
four panel UV rects at `:122-123,129-130` to semantic names for the
`PANEL::SetupTextured(textureRect, sourceRect)` arguments: `uvA2`/`uvB2` ->
`timeImageRegion`/`timeSourceSpan` (time_a.tf full atlas rect and source
sub-rect) and `uvA3`/`uvB3` -> `speedImageRect`/`speedSourceRegion`
(uskorenie_frame1.tf full atlas rect and source sub-rect); the names keep the
original C1XX name-hash buckets 4/8/5/9. The four typed catches at
`:139,298,337,393` rename `catch (int e)` to `catch (int errorValue)` with the
matching `AppendTrace((void *)errorValue)` at `:141,300,339,395` (bucket 5
preserved). No new constants were needed; `MESSAGE_TERMINAL.h` was not changed;
only MESSAGE_TERMINAL sources include it (excluding BUILD/TOOLCHAIN), so only
MESSAGE_TERMINAL was rebuilt and remeasured. No new original-engine bug was
identified, no source comments were added and scanner/tests were not changed.
Verification: MESSAGE_TERMINAL accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target MESSAGE_TERMINAL --skip-build` parity `.text
0x749a` bytes on both sides; `update_html.py --include-exact` regenerated the
MESSAGE_TERMINAL HTML/JSON pair and `index.html`; all canonical target JSON
reports retain identical rows/names/matching/recomp/diffs apart from the
pre-existing S-1 baseline drift in sea/WaterTrail; MESSAGE_TERMINAL 20/20
implemented, Accuracy/Progress 100.00% (all rows exact), overall 4632/4632,
99.361729%; MESSAGE_TERMINAL `datacmp` 0 issues, `verexp` empty,
`reccmp-vtable` 2/2 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s2.json` (MESSAGE_TERMINAL candidate 0;
total candidate 468).

### 8.41. Binokular (SM-04)

The SM-04 batch audited every Binokular candidate from the fresh module scan
(8 candidates: r6 8; before summary candidate=549). All 8 candidates were
fixed; no candidate exceptions remain. Fixed categories: rule 6 8.

Rule 6 fixes: `BINOKULAR.h:18` and `BINOKULAR.cpp:62-73` rename the `SetQuad`
parameters `u`/`v`/`w`/`h` to `texU`/`texV`/`texWidth`/`texHeight` for the
`TEXTURED_SPRITE_FACE` fields `u`/`v`/`tw`/`th`; `x`/`y` remain conventional
screen coordinates (already `likely_exempt`). The public member symbol
`?SetQuad@BINOKULAR@@QAEXPAUTEXTURED_SPRITE_FACE@@MMMMMMKK@Z` is unchanged and
`SetQuad`/`f4` stay 100.00%. No new constants were needed; `BINOKULAR.h` is
included only by `BINOKULAR.cpp` across `sd1_source/` (excluding
BUILD/TOOLCHAIN), so only Binokular was rebuilt and remeasured. No new
original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: Binokular accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target Binokular --skip-build`
parity `.text 0x4382` bytes on both sides; `update_html.py --include-exact`
regenerated the Binokular HTML/JSON pair and `index.html`; all canonical target
JSON reports retain identical rows/names/matching/recomp/diffs apart from the
pre-existing S-1 baseline drift in sea/WaterTrail; Binokular 9/9 implemented,
Accuracy/Progress 100.00% (all rows exact), overall 4632/4632, 99.361729%;
Binokular `datacmp` 0 issues, `verexp` empty, `reccmp-vtable` 2/2 100%,
`annotations_lint --strict` clean, pytest 177 passed, `git diff --check` clean,
EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s2.json` (Binokular candidate 0; total
candidate 468).

### 8.42. ABORDAGE_LOADER (SM-04)

The SM-04 batch audited every ABORDAGE_LOADER candidate from the fresh module
scan (4 candidates: r6 4; before summary candidate=549). All 4 candidates were
fixed; no candidate exceptions remain. Fixed categories: rule 6 4.

Rule 6 fixes: `b_2_init.cpp:9,14,17` rename the static `__fastcall InitFace`
parameters `u`/`v` to `texU`/`texV` (writes `TEXTURED_SPRITE_FACE::u/v`;
callers stay positional and `InitFace` stays 100.00%); `b_4_realize.cpp:32-44`
rename the two boarding participant locals `ship1`/`ship2` to `shipA`/`shipB`
and their crew-adjusted combat strengths `ship1Ratio`/`ship2Ratio` to
`shipAScore`/`shipBScore` (used for `combatValue`/experience calculation);
C1XX name-hash buckets 11/12/13/14 are preserved so `ABORDAGE_LOADER::Realize`
stays 100.00%. No new constants were needed; `ABORDAGE_LOADER.h` was not
changed; only ABORDAGE_LOADER sources include it (excluding BUILD/TOOLCHAIN),
so only ABORDAGE_LOADER was rebuilt and remeasured. No new original-engine bug
was identified, no source comments were added and scanner/tests were not
changed. Verification: ABORDAGE_LOADER accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target ABORDAGE_LOADER --skip-build` parity `.text
0x8b12` bytes on both sides; `update_html.py --include-exact` regenerated the
ABORDAGE_LOADER HTML/JSON pair and `index.html`; all canonical target JSON
reports retain identical rows/names/matching/recomp/diffs apart from the
pre-existing S-1 baseline drift in sea/WaterTrail; ABORDAGE_LOADER 50/50
implemented, Accuracy/Progress 100.00% (all rows exact), overall 4632/4632,
99.361729%; ABORDAGE_LOADER `datacmp` 0 issues, `verexp` empty,
`reccmp-vtable` 3/3 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s2.json` (ABORDAGE_LOADER candidate 0;
total candidate 468).

Documented ABORDAGE_LOADER exception (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Reference-shape search exits and dead spilled-length path: `d_path.cpp:9-59` (`FindMarker`; `goto fail` `:18,21,49,52`, `goto found` `:35,41`, write-only `spilledLength` `:16,27`, unreachable `if (spilledLength == 0)` `:51`) | 2, 5 (reference-shape code) | `sourceLength > 0` is already guaranteed by the `strlen(source)` check, so `spilledLength` duplicates `sourceLength` and the `spilledLength == 0` branch is unreachable; the forward `goto found`/`goto fail` exits preserve the reference body shape (`ref/rea/ida/ABORDAGE_LOADER/asm/10003190.asm`: `0x100031b9 jz fail`, `0x100031d5 test ebx,ebx`, `0x100031d7 jle loc_10003218`, `0x10003218 mov eax,[esp+1Ch+var_4]`, `0x1000321c test eax,eax`, `0x1000321e jz fail`). `style_rules_scan.py --module ABORDAGE_LOADER --include-exempt` reports all 8 label/goto sites as rule-5 `likely_exempt` (candidate=0); `FindMarker` row remains 100.00%. |

### 8.43. sky (SM-04)

The SM-04 batch audited every sky candidate from the fresh module scan
(7 candidates: r6 7; before summary candidate=549). 6 candidates were fixed and
1 remains as an explicitly documented exception below. Fixed categories:
rule 6 6.

Rule 6 fixes in `sky/sky.cpp`: `:99-100` rename the `SKY_VIEW_BUFFER` bit-pun
union fields `f`/`d` to `floatValue`/`dwordValue` (all state reads/writes
updated at `:104,111-113,116,193`; same eight-byte union layout);
`:141-144` rename the `SKY::Realize` ring trig locals `sin0`/`cos0`/`sin1`/
`cos1` to `sinInnerFactor`/`cosNear`/`sinOuterFactor`/`cosOuterProduct`
(inner/outer ring sine/cosine products; all uses at `:150-176` updated); C1XX
buckets 12/5/13/6 are preserved so `SKY::Realize` stays at its pre-existing
92.70% source-form residue with an unchanged diff.

Documented sky exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Conventional texture coordinate: `sky.h:16` `float u;` in `SKY_FACE` | 6 | Texture-coordinate field alongside `tw`/`th` in the 0x20-byte sky vertex (`x,y,z,u,color,shade,tw,th`, `notes/sky.md:115`); conventional D3D UV name documented in 8.1/8.3/8.7/8.12/8.23. `sky.h` is included unchanged by external `CinemaSun`/`SUN`; keeping the shared field name avoids touching those modules. |

`sky.h` was not changed; its only external includes are `CinemaSun/CINEMASUN.cpp`
and `SUN/SUN.cpp` (verified across `sd1_source/` excluding BUILD/TOOLCHAIN), so
only sky was rebuilt and remeasured. No new original-engine bug was identified,
no source comments were added and scanner/tests were not changed. Verification:
sky accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target sky
--skip-build` parity `.text 0x6b62` bytes on both sides;
`update_html.py --include-exact` regenerated the sky HTML/JSON pair and
`index.html`; all canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail; sky 11/11 implemented, Accuracy/Progress 99.34% (pre-existing
`SKY::Realize` 92.70% residue unchanged), overall 4632/4632, 99.361729%; sky
`datacmp` 0 issues, `verexp` empty, `reccmp-vtable` 2/2 100%,
`annotations_lint --strict` clean, pytest 177 passed, `git diff --check` clean,
EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s2.json` (sky candidate 1, documented above;
total candidate 468).

### 8.44. ISLAND (SM-04)

The SM-04 batch audited every ISLAND candidate from the fresh module scan
(4 candidates: r1 2, r7 1, r8 1; before summary candidate=549). 3 candidates
were fixed and 1 remains as an explicitly documented exception below. Fixed
categories: rule 1 2, rule 7 1 (two findings on the same line).

Rule 1/7 fixes: `b_path.cpp:100` replaces
`remaining > 0 ? (char *)(source + 1) : (char *)source` with the clean
const-correct pointer form
`remaining > 0 ? const_cast<char *>(&source[1]) : const_cast<char *>(source)`
(same pointer/offset result and control flow; all ISLAND rows stay 100.00%);
`c_island.cpp:41` replaces the outer C-style cast around the
`Send_Message(MSG_CORE_GET_PLAYER, 0, -1, 0)` result with
`reinterpret_cast<PLAYER *>(...)` (the scanner had flagged it as
pointer_cast_arithmetic only because the inner call argument `-1` contains a
minus sign; there is no pointer arithmetic). No new constants were needed.

Documented ISLAND exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Flexible-tail script record array: `ISLAND.h:74` `ISLAND_SCRIPT_RECORD records[1];` in `ISLAND_SCRIPT_LIST` | 8 | Classic trailing `[1]` flexible-member placeholder after the `int count` header (`ISLAND.h:71-75`); records are indexed from the contiguous variable-length list (`c_island.cpp` `ISLAND::LoadContext`, `notes/island.md`). Cannot be replaced by a capacity constant without changing offsets/API; same class as 8.1/8.3/8.24/8.31 flexible-tail `[1]` members. |

`ISLAND.h` was not changed; only ISLAND sources include it (excluding
BUILD/TOOLCHAIN), so only ISLAND was rebuilt and remeasured. No new
original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: ISLAND accepted+analysis rebuilt
with `pwsh 7`; `build_debug_vc6.py --target ISLAND --skip-build` parity `.text
0x75da` bytes on both sides; `update_html.py --include-exact` regenerated the
ISLAND HTML/JSON pair and `index.html`; all canonical target JSON reports retain
identical rows/names/matching/recomp/diffs apart from the pre-existing S-1
baseline drift in sea/WaterTrail; ISLAND 40/40 implemented, Accuracy/Progress
100.00% (all rows exact), overall 4632/4632, 99.361729%; ISLAND `datacmp` 0
issues, `verexp` empty, `reccmp-vtable` 6/6 100%, `annotations_lint --strict`
clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and
docs/notes LF; final scan `%TEMP%\opencode\style-audit-after-s2.json` (ISLAND
candidate 1, documented above; total candidate 468).

### 8.45. FANTOMS (SM-04)

The SM-04 batch audited every FANTOMS candidate from the fresh module scan
(6 candidates: r8 6; before summary candidate=549). All 6 candidates were fixed;
no candidate exceptions remain. Fixed categories: rule 8 6.

Rule 8 fix: removed the six unused limit defines from `FANTOMS.h` (former
lines 20-26): `FANTOMS_SHIP_LIMIT 64`, `FANTOMS_CANNON_LIMIT 32`,
`FANTOMS_ISLAND_LIMIT 48`, `FANTOMS_OFFICER_LIMIT 16`,
`FANTOMS_ITEM_LIMIT 128`, `FANTOMS_SKILL_LIMIT 32`. Contract check: a full
token search across `sd1_source/` (excluding BUILD/TOOLCHAIN),
`notes/FANTOMS.md`, `reccmp/annotations/FANTOMS.cpp`,
`docs/strings/FANTOMS.json` and `docs/original-engine-bugs.md` found no
definition/use/ABI/string/format consumer; `FANTOMS.h` is included only by the
five FANTOMS TUs. The remaining `FANTOMS_NATION_LIMIT 5` and
`FANTOMS_GOODS_LIMIT 128` stay used (`FANTOMS.h:50-51,110-111`,
`a_fantoms.cpp:36,75,123`) and were kept. No new constants were added;
`FANTOMS.h` is included only by FANTOMS sources across `sd1_source/`
(excluding BUILD/TOOLCHAIN), so only FANTOMS was rebuilt and remeasured.

Documented FANTOMS exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Local scratch path/name buffers: `a_fantoms.cpp:34` `char filePath[256];` (`LoadShipNames`), `:166` `char shipName[64];`, `:175` `char nameBuffer[256];`, `:185` `char prefixedName[256];` (`ProcessMessage`); `d_data.cpp:108,158` `char name[0x40];` (`CheckShells`/`CheckCrew`) | 8 (local scratch buffers) | Stack-only `sprintf`/`fopen`/`strcpy` temporaries, not object layout or persistent capacities. Reference `ref/rea/ida/FANTOMS/asm/10001170.asm` reserves `sub esp,10Ch` and builds the path in `Buffer` before `_sprintf`/`_fopen` (`0x100011ba-0x100011cd`); `10001530.asm` reserves `sub esp,284h`, calls `_sprintf` at `0x100016d4`/`0x10001784` for the two 256-byte name buffers and uses the 64-byte `shipName` (`0x10001929 mov eax,100h`, `0x1000219a mov eax,40h`); the `"shell%d"`/`"crew%d"` format literals are recorded in `docs/strings/FANTOMS.json`. Sizes match the reference stack shapes; named constants would be cosmetic and require a rebuild (B19-20). |
| Reference profile-name limit literal: `c_ship.cpp:60` `if (nameLength >= 0x20)` in `PLAYER::SetName` | 8 | Reference `ref/rea/ida/FANTOMS/asm/100036F0.asm` `0x10003713 cmp ebx,20h` rejects names of 32+ bytes; the field is `m_profile.m_name[PLAYER_PROFILE_NAME_CAPACITY]` (`COMMON_H/player_types.h:20,58`, capacity 32). The literal `0x20` is the reference compare immediate; replacing it with `PLAYER_PROFILE_NAME_CAPACITY`/`sizeof` is an equivalent semantic alias deferred to a future rebuild (B19-20). |

No new original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: FANTOMS accepted+analysis rebuilt
with `pwsh 7`; `build_debug_vc6.py --target FANTOMS --skip-build` parity
`.text 0xabb0` bytes on both sides; `update_html.py --include-exact`
regenerated the FANTOMS HTML/JSON pair and `index.html`; all canonical target
JSON reports retain identical rows/names/matching/recomp/diffs apart from the
pre-existing S-1 baseline drift in sea/WaterTrail; FANTOMS 42/42 implemented,
Accuracy/Progress 99.56% (pre-existing `FANTOMS::GetShipName` 89.66% and
`FANTOMS::ProcessMessage` 91.85% residues unchanged), overall 4632/4632,
99.361729%; FANTOMS `datacmp` 0 issues, `verexp` empty, `reccmp-vtable` 5/5
100%, `annotations_lint --strict` clean, pytest 177 passed, `git diff --check`
clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s2.json` (FANTOMS candidate 0; total
candidate 468).

### 8.46. CANNON (SM-05)

Decision-artifact cleanup (2027-01-01, DECISION-ARTIFACTS): the local
partial-view `CANNON_ENTITY` was removed from `CANNON.h`; the nine entity
field accesses now use the canonical `GAME_ENTITY` members (`m_owner`,
`m_pos.x/y/z`, `m_dir.x/y/z`, `m_angles.x/y/z`, `m_boundsB.y`, and the
`m_categoryFlags` low-byte mask) with `GAME_ENTITY *` locals instead of
`CANNON_ENTITY *` casts. Offsets match `COMMON_H/game_entity.h` (`+0x40`,
`+0x50`, `+0x104..`, `+0x120`, `+0x140..`, `+0x14C..`), matching the
reference field displacements and the same migration precedent in
`notes/ship.md:108-121`/`notes/sail.md:74-76`. `CANNON_TARGET_RECORD` keeps
only the two reference-used fields (`id` at +0 and `ship` at +4); its opaque
256-byte tail is renamed `unk_008[0x100]` and documented below with reference
stride/clear evidence (`CANNON::Init` `0x10001424` `ecx=0x4200` `rep stosd`
clears 256 x `0x108`-byte records; `Add_Object`/`Del_Object` use the
`shl 5; add; lea [..*8]` `0x108` stride and `Del_Object` copies
`ecx=0x42` dwords = the whole record `0x10003b9a`; only `id` and `ship` are
read/written, `100039c0`/`10003b20`/`10001435..58`). `CANNON.h` is included
only by CANNON sources; CANNON was rebuilt and remeasured with 70/70
implemented and Accuracy/Progress 98.91%, `.text` parity 0xf12a, `datacmp`
32 variables / 0 issues, 5/5 vtables 100%; the six pre-existing open rows are
unchanged.

The SM-05 batch audited every CANNON candidate from the fresh module scan
(6 candidates: r6 6; before summary candidate=468). 1 candidate was fixed and
5 remained as documented exceptions at that time; after the 2027-01-01
`CANNON_ENTITY` cleanup the scanner reports 4 candidates (the four `v1`/`v2`
`AddCannon` name tokens), all covered by the documented exception below.
Fixed categories: rule 6 1.

Rule 6 fix: `c_cannon.cpp:440-441` renames the `CANNON::Execute` fort-shot
squared-distance local `dist2` to `shotDistanceSq` (same C1XX name-hash
bucket 5; every baseline row/diff remains identical).

Documented CANNON exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Real reference parameter names: `CANNON.h:140` and `d_actions.cpp:249` `AddCannon(CVECTOR v1, CVECTOR v2, ...)` | 6 | Reference trace string `g_traceCannonAddCannon` is `"CANNON::AddCannon(CVECTOR v1,CVECTOR v2,long direction, long wtype, float dispers, float rtime)"` (`d_actions.cpp:16-17`, `docs/strings/CANNON.json` record `0x10011264`; `ref/rea/ida/CANNON/asm/10003720.asm:178,187`); AGENTS rule 6 allows real reference names. |
| Opaque target-record payload: `CANNON.h:63` `byte unk_008[0x100];` in `CANNON_TARGET_RECORD` | 6, 8 | Reference uses only `id` (+0) and `ship` (+4) and treats the record as `0x108` bytes: `CANNON::Init` `0x10001424..0x10001456` clears `0x4200` dwords (256 records x `0x108`) and loops with stride `(i << 5) + i << 3 = 0x108`; `Del_Object` `0x10003b9a` copies `0x42` dwords (whole record); `Add_Object`/`Init` access only `+3554C`/`+35550`. The trailing 256 bytes have no named field or access in the reference, so `unk_008[0x100]` is the layout placeholder keeping the 0x108 stride and array offsets (`m_targets` +0x3554C, `m_targetCount` +0x45D4C). |
| Reference dead-store local: `d_actions.cpp:441` `int ammoIndex = m_ship->FindItemIndex(m_ship->m_ship.m_ammoName);` in `CANNON::LoadCannon` | 2 | Reference `ref/rea/ida/CANNON/asm/10003E20.asm` `0x10003e9d call sub_10006F70` (`FindItemIndex`) then `0x10003ea2 mov [ebp+var_14], eax` stores the result into a stack slot that is never read. `ammoIndex` is the original dead-store local, not a new codegen dummy; removing it changes the reference frame/live range (`notes/cannon.md:400-403`, `CANNON::LoadCannon` 95.60% residue with only the frame/dir shifted stack slot). Preserved as the reference dead-store shape. |
| Local-helper parameter labels: `d_actions.cpp:60-73` `static inline float BearingRaw(float fromX, float fromZ, float toZ, float toX)` | 6 | The file-static inline helper's parameter labels are swapped relative to the `(targetX, targetZ, shipZ, shipX)` arguments at `d_actions.cpp:704`; the sibling copy in `e_fire.cpp:30` uses the canonical `(toX, toZ, fromX, fromZ)` labels with identical arithmetic. The helper is inlined into `CANNON::isCanFire` (`d_actions.cpp:704`, pre-existing 78.44% source-shape residue) and has no exported/PDB identity; call order, field accesses and the reference arithmetic/stack slots are documented in `notes/cannon.md:236-279`. Renaming labels is a documentation cleanup deferred to a future source rebuild, not a behavior/codegen exception. |
| Compiler optimization directive: `c_cannon.cpp:148,263` `#pragma optimize("p", on)` / `#pragma optimize("", on)` around `CANNON::ProcessMessage(LPBYTE)` | directive (not a rule 1-8 construct) | `#pragma optimize` is not forbidden by AGENTS.md and scanner does not classify it; recorded for completeness (CANNON-06). The function-scoped `p` (float consistency) restores VC6 type-class `0x4000` operand handling so case 14 pushes the loaded `edi` directly (`notes/cannon.md:56-62`); `CANNON::ProcessMessage(unsigned char *)` is 100.00%. |

No new CANNON constants were needed. `CANNON.h` is included only by CANNON
sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); `FORT_CANNON`
includes unchanged `FORT_CANNON.h` and `coordinator.h`; only CANNON was
rebuilt and remeasured. No new original-engine bug was identified, no source
comments were added and scanner/tests were not changed. Verification: CANNON
accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target CANNON
--skip-build` parity `.text 0xf12a` bytes on both sides; `update_html.py
--include-exact` regenerated the CANNON HTML/JSON pair and `index.html`; all
210 canonical target JSON reports retain identical rows/names/matching/
recomp/diffs apart from the pre-existing S-1 baseline drift in sea/WaterTrail;
CANNON 70/70 implemented, Accuracy/Progress 98.91% (6 pre-existing open rows
unchanged), overall 4632/4632, 99.361729%; CANNON `datacmp` 0 issues,
`verexp` empty, `reccmp-vtable` 5/5 100%, `annotations_lint --strict` clean,
pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF;
final scan `%TEMP%\opencode\style-audit-after-s3.json` (CANNON candidate 5,
documented above; total candidate 432).

### 8.47. ACTION_EDITOR (SM-05)

The SM-05 batch audited every ACTION_EDITOR candidate from the fresh module
scan (6 candidates: r7 6; before summary candidate=468). All 6 candidates were
fixed; no candidate exceptions remain. Fixed categories: rule 7 6.

Rule 7 fix: `ACTION_EDITOR.cpp:11` adds the module-local enum
`ACTION_FIELD_TEXT_OFFSET = 5` (one type byte plus the 4-byte text length
between the `FindFieldOffset` type-byte offset and the field text). The six
`strcpy` reads in `BuildDialogs`/`BuildDialogNodes`/`BuildDialogLinks` at
`ACTION_EDITOR.cpp:671,745,750,792,797,803` use typed byte indexing
`&m_buffer[offset + ACTION_FIELD_TEXT_OFFSET]` instead of
`m_buffer + offset + 5`; same offsets and codegen.

Documented ACTION_EDITOR exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Fixed quest-record preamble offset: `ACTION_EDITOR.cpp:708-712` `strcpy(questFileName, m_buffer + 6);` in `BuildQuests` | 7, 8 | Reference `ref/rea/ida/ACTION_EDITOR/asm/100032D0.asm` checks `m_buffer[1]` at `this+0x639` (`0x10003408 cmp byte ptr [ebx+639h],0Fh`) and copies the quest file name from `this+0x63E` (`0x10003415 lea edi,[ebx+63Eh]`, followed by `repne scasb`/`rep movsd`/`rep movsb` into the stack buffer). Since `m_buffer` starts at `this+0x638`, `:0x63E` is `m_buffer + 6`: the fixed 6-byte record preamble (command byte, type byte, 4-byte field header) before the C-string; `BuildQuests` is 100.00%. The literal offset preserves the exact reference addressing and is recorded as a layout-offset exception instead of introducing a new named preamble representation during this docs-only pass. |

No new header constants were added and `ACTION_EDITOR.h` was not changed; it
is included only by ACTION_EDITOR sources across `sd1_source/` (excluding
BUILD/TOOLCHAIN), so only ACTION_EDITOR was rebuilt and remeasured. No new
original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: ACTION_EDITOR accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target ACTION_EDITOR
--skip-build` parity `.text 0x7db6` bytes on both sides; `update_html.py
--include-exact` regenerated the ACTION_EDITOR HTML/JSON pair and
`index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline
drift in sea/WaterTrail; ACTION_EDITOR 47/47 implemented, Accuracy/Progress
99.86% (pre-existing `QUEST_FILE::ReadHeader` 93.33 residue unchanged),
overall 4632/4632, 99.361729%; ACTION_EDITOR `datacmp` 0 issues, `verexp`
empty, `reccmp-vtable` 3/3 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s3.json` (ACTION_EDITOR candidate 0; total
candidate 432).

### 8.48. l_flare (SM-05)

The SM-05 batch audited every l_flare candidate from the fresh module scan
(5 candidates: r6 3, r7 2; before summary candidate=468). All 5 candidates
were fixed; no candidate exceptions remain. Fixed categories: rule 6 3,
rule 7 2.

Rule 6 fixes: `L_FLARE.h:22-24` renames the `LFLARE_RECORD` colour fields
`r`/`g`/`b` to `red`/`green`/`blue`; the three reads at `L_FLARE.cpp:147-149`
are updated (layout and `g_records` initializer unchanged). Rule 7 fix:
`L_FLARE.h:15` adds `LFLARE_FADE_RATE 3.0f` and `L_FLARE.cpp:115,123` use it
for the signed fade step (not an array/pointer stride; the scanner matched
`m_fade - m_deltaSeconds * 3.0f` through its `- identifier * number` lexical
pattern). Documented l_flare exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Local scratch texture-name buffer: `L_FLARE.cpp:38` `char textureName[256];` in `L_FLARE::Init` | 8 (local scratch buffer) | Stack-only buffer formatted with `wsprintfA("lensflare%d.tf")` and passed to `LoadTextureResource`; reference `ref/rea/ida/l_flare/asm/10001190.asm` reserves `sub esp,100h` and formats the same buffer (`0x10001233 call wsprintfA`, `0x1000123e lea eax,[esp+110h+var_100]`); `L_FLARE::Init` is 100.00%. Named capacity would be cosmetic and requires a rebuild (B19-20). |

`L_FLARE.h` is included only by l_flare sources across `sd1_source/`
(excluding BUILD/TOOLCHAIN); only l_flare was rebuilt and remeasured. No new
original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: l_flare accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target l_flare --skip-build`
parity `.text 0x4c82` bytes on both sides; `update_html.py --include-exact`
regenerated the l_flare HTML/JSON pair and `index.html`; all 210 canonical
target JSON reports retain identical rows/names/matching/recomp/diffs apart
from the pre-existing S-1 baseline drift in sea/WaterTrail; l_flare 17/17
implemented, Accuracy/Progress 98.01% (pre-existing `L_FLARE::Realize` 66.16
residue unchanged), overall 4632/4632, 99.361729%; l_flare `datacmp` 0
issues, `verexp` empty, `reccmp-vtable` 3/3 100%, `annotations_lint --strict`
clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and
docs/notes LF; final scan `%TEMP%\opencode\style-audit-after-s3.json` (l_flare
candidate 0; total candidate 432).

### 8.49. drunkard (SM-05)

The SM-05 batch audited every drunkard candidate from the fresh module scan
(5 candidates: r6 4, r8 1; before summary candidate=468). 3 candidates were
fixed and 2 remain as explicitly documented exceptions below. Fixed
categories: rule 6 2, rule 8 1.

Rule 6 fixes: `drunkard.h:132-133` renames the `m_wordFloat` bit-pun union
views `u`/`f` to `dwordValue`/`floatValue` (all reads/writes at
`b_drunkard.cpp:127,129,130,132,133,135,136,139` updated; same four-byte
union layout). Rule 8 fix: `drunkard.h:22` adds
`DRUNKARD_SCREEN_SIZE_COMPONENT_COUNT 2` and `drunkard.h:139` uses it for
`m_screenSize[DRUNKARD_SCREEN_SIZE_COMPONENT_COUNT]` (same layout).

Documented drunkard exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Virtual slot placeholder name: `drunkard.h:86` `virtual dword f2(dword delta);` and `b_drunkard.cpp:49` `dword DRUNKARD::f2(dword delta)` | 6 | Virtual-slot PDB/catalogue/vtable identity `?f2@DRUNKARD@@UAEKK@Z` (`reccmp/annotations/drunkard.cpp:43`, `DRUNKARD` vtable slot 2); same documented exception as 8.1/8.36 virtual slot names. Renaming breaks the override/vtable/PDB contract. |

No external module includes `drunkard.h` across `sd1_source/` (excluding
BUILD/TOOLCHAIN); only drunkard was rebuilt and remeasured. No new
original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: drunkard accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target drunkard --skip-build`
parity `.text 0x7d3c` bytes on both sides; `update_html.py --include-exact`
regenerated the drunkard HTML/JSON pair and `index.html`; all 210 canonical
target JSON reports retain identical rows/names/matching/recomp/diffs apart
from the pre-existing S-1 baseline drift in sea/WaterTrail; drunkard 28/28
implemented, Accuracy/Progress 99.84% (pre-existing `DRUNKARD::LoadAnimSet`
residue unchanged), overall 4632/4632, 99.361729%; drunkard `datacmp` 0
issues, `verexp` empty, `reccmp-vtable` 5/5 100%, `annotations_lint --strict`
clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and
docs/notes LF; final scan `%TEMP%\opencode\style-audit-after-s3.json`
(drunkard candidate 2, documented above; total candidate 432).

### 8.50. WS_BUTTON (SM-05)

The SM-05 batch audited every WS_BUTTON candidate from the fresh module scan
(5 candidates: r6 4, r8 1; before summary candidate=468). All 5 candidates
were fixed; no candidate exceptions remain. Fixed categories: rule 6 4,
rule 8 1.

Rule 6 fix: `WS_BUTTON.h:30` removes the unused parameter names from the
never-defined/non-virtual `void Update(RECT_F, long, long, dword);`
declaration (same symbol/ABI; same unused-parameter-name practice as 8.1/8.38).
Rule 8 fix: `WS_BUTTON.h:11` adds `WS_BUTTON_TEXT_CAPACITY 4096` and
`WS_BUTTON.h:39` uses it for `char m_data[WS_BUTTON_TEXT_CAPACITY]` (the
label text buffer passed to `MeasureText`/`DrawFontText`; layout unchanged).

Documented WS_BUTTON exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Opaque offset-named layout fields: `WS_BUTTON.h:34` `m_unused08`, `:41` `char m_pad2[0x10]`, `:47` `m_10C0`, `:53` `m_10E4` | 6, 8 | These are reference `WS_BUTTON` object layout slots at `+0x08` (shared `XW_WIDGET` base prefix, see §8.26), the 0x10-byte gap after `m_state`, `+0x10C0` and `+0x10E4`; the only accesses are the reference `Init` writes `0x1000125e mov dword ptr [esi+10E4h],1` (`m_10E4 = 1`) and `0x1000126e mov [esi+10C0h],ebx` (`m_10C0 = 0`) in `ref/rea/ida/WS_BUTTON/asm/100011F0.asm`, matching `WS_BUTTON.cpp:86-87` and the layout table `notes/ws_button.md:57-74`. No reference semantics or reads are proven beyond the offset/initial value; names preserve the offsets as opaque layout placeholders (rule 6 allows `unk_*` placeholders and the fixed extents are layout KEEP), and accesses are 100.00%. |
| Reference shared-exit gotos: `WS_BUTTON.cpp:324,353,373,377` `goto done;` with `done:` at `:377` in `ProcessMessage(dword,dword,dword)` | 5 | Forward jumps to the shared return epilogue of the switch (one shared `done:` cleanup/return path), matching the reference return structure (`notes/ws_button.md:481-486`); scanner classifies them `goto_cleanup` `likely_exempt` (`notes` B16-N2). Not goto spaghetti; clean rewrites add post-switch branches. |

`WS_BUTTON.h` is included only by WS_BUTTON sources across `sd1_source/`
(excluding BUILD/TOOLCHAIN); only WS_BUTTON was rebuilt and remeasured. No new
original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: WS_BUTTON accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target WS_BUTTON --skip-build`
parity `.text 0x4b32` bytes on both sides; `update_html.py --include-exact`
regenerated the WS_BUTTON HTML/JSON pair and `index.html`; all 210 canonical
target JSON reports retain identical rows/names/matching/recomp/diffs apart
from the pre-existing S-1 baseline drift in sea/WaterTrail; WS_BUTTON 16/16
implemented, Accuracy/Progress 100.00% (all rows exact), overall 4632/4632,
99.361729%; WS_BUTTON `datacmp` 0 issues, `verexp` empty, `reccmp-vtable`
2/2 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s3.json` (WS_BUTTON candidate 0; total
candidate 432).

### 8.51. TOOLS_LAUNCHER (SM-05)

The SM-05 batch audited every TOOLS_LAUNCHER candidate from the fresh module
scan (4 candidates: r1 2, r7 2 on two lines; before summary candidate=468).
All 4 candidates were fixed; no candidate exceptions remain. Fixed
categories: rule 1 2, rule 7 2.

Rule 1/7 fix: `TOOLS_LAUNCHER.cpp:208,214` replace the C-style sentinel cast
`(void *)-1` with `reinterpret_cast<void *>(-1)` (the scanner had read the
cast followed by the `-1` minus sign as byte/char pointer arithmetic; there is
no pointer arithmetic). The explicit pointer failure sentinel stays explicit
per `docs/value-conventions.md` rules 5/8 and the same `Load` codegen/rows
remain unchanged (`Load` 91.76% baseline residue unchanged). No new constants
were needed; `TOOLS_LAUNCHER.h` was not changed and is included only by
TOOLS_LAUNCHER sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only
TOOLS_LAUNCHER was rebuilt and remeasured. No new original-engine bug was
identified, no source comments were added and scanner/tests were not changed.
Verification: TOOLS_LAUNCHER accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target TOOLS_LAUNCHER --skip-build` parity `.text
0x4772` bytes on both sides; `update_html.py --include-exact` regenerated the
TOOLS_LAUNCHER HTML/JSON pair and `index.html`; all 210 canonical target JSON
reports retain identical rows/names/matching/recomp/diffs apart from the
pre-existing S-1 baseline drift in sea/WaterTrail; TOOLS_LAUNCHER 13/13
implemented, Accuracy/Progress 99.03% (pre-existing `BuildMenu` 95.68 and
`Load` 91.76 residues unchanged), overall 4632/4632, 99.361729%;
TOOLS_LAUNCHER `datacmp` 0 issues, `verexp` empty, `reccmp-vtable` 2/2 100%,
`annotations_lint --strict` clean, pytest 177 passed, `git diff --check`
clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s3.json` (TOOLS_LAUNCHER candidate 0;
total candidate 432).

### 8.52. QUEST_EDITOR (SM-05)

The SM-05 batch audited every QUEST_EDITOR candidate from the fresh module
scan (4 candidates: r8 2, r6 2; before summary candidate=468). 2 candidates
were fixed and 2 remain as explicitly documented exceptions below. Fixed
categories: rule 6 2.

Rule 6 fix: `QUEST_EDITOR.h:40` and `QUEST_EDITOR.cpp:93` rename the virtual
`Realize` parameters `a`/`b` to `delta`/`viewportCode` (same semantic names
as the `Entity` base and the 8.14/8.17 `Realize` precedent; body and vtable/
ABI unchanged).

Documented QUEST_EDITOR exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Flexible-tail message payload strings: `QUEST_EDITOR.h:20` `QUEST_MESSAGE_LIST_TAIL::text[1]` and `QUEST_EDITOR.h:26` `QUEST_MESSAGE_EDIT::text[1]` | 8 | Classic trailing `[1]` flexible-member placeholders in message payload structs read through `MessagePayloadView<QUEST_MESSAGE_LIST_TAIL>`/`MessagePayloadView<QUEST_MESSAGE_EDIT>` (`QUEST_EDITOR.cpp:177,192,297,336,364,371`); cannot be replaced by a capacity constant without changing offsets/API. Same class as 8.1 `MESSAGE_*::text[1]` and 8.44 `ISLAND` flexible-tail `[1]`. |

No new constants were needed; `QUEST_EDITOR.h` is included only by
QUEST_EDITOR sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only
QUEST_EDITOR was rebuilt and remeasured. No new original-engine bug was
identified, no source comments were added and scanner/tests were not changed.
Verification: QUEST_EDITOR accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target QUEST_EDITOR --skip-build` parity `.text
0x8996` bytes on both sides; `update_html.py --include-exact` regenerated the
QUEST_EDITOR HTML/JSON pair and `index.html`; all 210 canonical target JSON
reports retain identical rows/names/matching/recomp/diffs apart from the
pre-existing S-1 baseline drift in sea/WaterTrail; QUEST_EDITOR 49/49
implemented, Accuracy/Progress 99.28% (5 pre-existing open rows unchanged),
overall 4632/4632, 99.361729%; QUEST_EDITOR `datacmp` 0 issues, `verexp`
empty, `reccmp-vtable` 3/3 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s3.json` (QUEST_EDITOR candidate 2,
documented above; total candidate 432).

### 8.53. Lightning (SM-05)

The SM-05 batch audited every Lightning candidate from the fresh module scan
(4 candidates: r6 2, r7 2; before summary candidate=468). 2 candidates were
fixed and 2 remain as explicitly documented exceptions below. Fixed
categories: rule 7 2.

Rule 7 fixes: `LIGHTNING.h:16-17` add `LIGHTNING_SEGMENT_VERTEX_COUNT 8` and
`LIGHTNING_SEGMENT_TRIANGLE_COUNT 4`; `b_lightning.cpp:307-308` use them for
the `AddSegment` vertex/triangle cursor advances (8 vertices and 4 triangles
per segment, matching `notes/Lightning.md:157-161`; same immediate codegen).

Documented Lightning exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Conventional texture coordinates: `LIGHTNING.h:26-27` `LIGHTNING_VERTEX::u/v` | 6 | D3D texture coordinates in the fixed 0x28-byte `LIGHTNING_VERTEX` layout written by `AddSegment` (`b_lightning.cpp:245-246,251-252,257-258,...`; `notes/Lightning.md:118-122`); same documented class as 8.1/8.7/8.12/8.37 UV fields. Layout/type preserved. |

No external module includes `LIGHTNING.h` across `sd1_source/` (excluding
BUILD/TOOLCHAIN); only Lightning was rebuilt and remeasured. No new
original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: Lightning accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target Lightning --skip-build`
parity `.text 0x52e2` bytes on both sides; `update_html.py --include-exact`
regenerated the Lightning HTML/JSON pair and `index.html`; all 210 canonical
target JSON reports retain identical rows/names/matching/recomp/diffs apart
from the pre-existing S-1 baseline drift in sea/WaterTrail; Lightning 20/20
implemented, Accuracy/Progress 100.00% (all rows exact), overall 4632/4632,
99.361729%; Lightning `datacmp` 0 issues, `verexp` empty, `reccmp-vtable`
3/3 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s3.json` (Lightning candidate 2, documented
above; total candidate 432).

### 8.54. FORT_CANNON (SM-06)

The SM-06 batch audited every FORT_CANNON candidate from the fresh
module scan (2 candidates: r1 1, r7 1 on one line; before summary
candidate=468). Both candidates were fixed; no candidate exceptions remain.
Fixed categories: rule 1 1, rule 7 1.

Rule 1/7 fix: `c_path.cpp:100` replaces
`remaining > 0 ? (char *)(source + 1) : (char *)source` with
`remaining > 0 ? const_cast<char *>(&source[1]) : const_cast<char *>(source)`
(same pointer/offset result and control flow; same fix as 8.44 `ISLAND`
`b_path.cpp:100`).

Documented FORT_CANNON exception (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Reference-shape search exits and dead spilled-length path: `c_path.cpp:12-62` `FindMarker` (`spilledLength` `:19,30`; `goto fail` `:21,24,52,55`; `goto found` `:38,44`; dead `if (spilledLength == 0)` `:54-55`; labels `:56,60`) | 2, 5 (reference-shape code) | After the `if (!strlen(text)) goto fail;` guard (`:23-24`), `textLength` is always `> 0`, so `spilledLength` is write-only and `:54-55` is unreachable (VC6 warning C4700; `notes/fort_cannon.md:176-181`). Reference `ref/rea/ida/FORT_CANNON/asm/10002E50.asm` has the same dead test and shared forward exits (`0x10002ed4 jge loc_10002EF7`, `0x10002ed6 jmp short loc_10002E9F`, `0x10002edc test eax,eax`, `0x10002ede jz short loc_10002EF7`); `FindMarker` is 100.00%. The single forward search/error gotos are not goto spaghetti; the reference CFG/shape is preserved (B23-m03). |

No new constants were needed; `FORT_CANNON.h` was not
changed and is included only by FORT_CANNON sources (plus unchanged
`coordinator.h`); only FORT_CANNON was rebuilt and remeasured. No new
original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: FORT_CANNON accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target FORT_CANNON --skip-build`
parity `.text 0x87ce` bytes on both sides; `update_html.py --include-exact`
regenerated the FORT_CANNON HTML/JSON pair and `index.html`; all 210 canonical
target JSON reports retain identical rows/names/matching/recomp/diffs apart
from the pre-existing S-1 baseline drift in sea/WaterTrail; FORT_CANNON 35/35
implemented, Accuracy/Progress 98.70% (4 pre-existing open rows unchanged),
overall 4632/4632, 99.361729%; FORT_CANNON `datacmp` 0 issues, `verexp` empty,
`reccmp-vtable` 4/4 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s3.json` (FORT_CANNON candidate 0; total
candidate 432).

### 8.55. coordinator (SM-06)

The SM-06 batch audited every coordinator candidate from the fresh module
scan (3 candidates: r6 1, r8 2; before summary candidate=468). 2 candidates
were fixed and 1 remains as an explicitly documented exception below. Fixed
categories: rule 8 2.

Rule 8 fix: `coordinator.cpp:13-14` add the module-local enum constants
`CHEAT_KEY_BASE = 0x31` and `CHEAT_KEY_STEP = 0x69` for the keyboard cheat
encoding key (`*p ^ (base - step * length)`; reference
`ref/rea/ida/coordinator/asm/10001430.asm` `0x100014dc`, `0x1000151d-0x10001523`,
`0x10001551-0x10001557`); `coordinator.cpp:205,223,232` use the names in place
of the raw hex literals. The encoding constants keep hexadecimal values per
the 4/7 format/encoding convention and compile to the same immediates.

Documented coordinator exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Virtual slot placeholder name definition: `coordinator.cpp:77` `dword COORDINATOR::f2(dword delta)` | 6 | Definition of virtual slot 2 `?f2@COORDINATOR@@UAEKK@Z`; the declaration `COMMON_H/coordinator.h:34` is already documented in 8.1 (virtual slot placeholder names) and `notes/coordinator.md:150`. Renaming breaks annotation/vtable/PDB matching. |

`coordinator.h` and `COMMON_H/coordinator.h` were not changed; only
coordinator was rebuilt and remeasured (no external header dependency was
touched). No new original-engine bug was identified, no source comments were
added and scanner/tests were not changed. Verification: coordinator
accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target
coordinator --skip-build` parity `.text 0x6952` bytes on both sides;
`update_html.py --include-exact` regenerated the coordinator HTML/JSON pair
and `index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline
drift in sea/WaterTrail; coordinator 24/24 implemented, Accuracy/Progress
100.00% (all rows exact), overall 4632/4632, 99.361729%; coordinator `datacmp`
0 issues, `verexp` empty, `reccmp-vtable` 2/2 100%, `annotations_lint
--strict` clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF
and docs/notes LF; final scan `%TEMP%\opencode\style-audit-after-s3.json`
(coordinator candidate 1, documented above; total candidate 432).

### 8.56. FOUNTAIN (SM-06)

The SM-06 batch audited every FOUNTAIN candidate from the fresh module scan
(3 candidates: r6 2, r7 1; before summary candidate=468). 1 candidate was
fixed and 2 remain as explicitly documented exceptions below. Fixed
categories: rule 7 1.

Rule 7 fix: `FOUNTAIN.h:19` adds
`FOUNTAIN_TEMPLATE_SEGMENT_VERTEX_COUNT 4`; `b_mesh.cpp:24` uses it for the
`FOUNTAIN_MESH` constructor loop's template vertex cursor advance (four
template vertices per segment around the 16-vertex ring, matching
`notes/fountain.md:179-186`; same immediate codegen).

Rule 8 cleanup (B20 notes/style): `FOUNTAIN.h:24-37` adds decimal layout
constants `FOUNTAIN_MATRIX_ELEMENT_COUNT 16`, `FOUNTAIN_SPLASH_VERTEX_COUNT 16`,
`FOUNTAIN_FAN_VERTEX_COUNT 8`, `FOUNTAIN_CENTER_VERTEX_INDEX 24`,
`FOUNTAIN_ATLAS_FRAME_COUNT 16`, `FOUNTAIN_ATLAS_FRAME_STEP 0.0625f`,
`FOUNTAIN_ATLAS_GRID_SIZE 4`, `FOUNTAIN_FAN_TRIANGLE_COUNT 8` and
`FOUNTAIN_FAN_VERTEX_WITH_CENTER_COUNT 9`; `FOUNTAIN.h:144` uses
`FOUNTAIN_MATRIX_ELEMENT_COUNT` for `m_matrix`, and `b_mesh.cpp` uses the
constants for the splash/fan/center vertex tables, atlas frame/sheet math and
triangle counts (same immediate literals, no layout or codegen change;
FOUNTAIN remains 23/23 at 100.00%).

Documented FOUNTAIN exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Conventional texture coordinates: `FOUNTAIN.h:67-68` `FOUNTAIN_VERTEX::u/v` | 6 | D3D texture coordinates in the fixed 0x28-byte `FOUNTAIN_VERTEX` layout (`notes/fountain.md:121-122`) written by the template constructor and `Render`; same documented class as 8.1/8.7/8.12/8.37 UV fields. Layout/type preserved. |

No external module includes `FOUNTAIN.h` across `sd1_source/` (excluding
BUILD/TOOLCHAIN); only FOUNTAIN was rebuilt and remeasured. No new
original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: FOUNTAIN accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target FOUNTAIN --skip-build`
parity `.text 0x5142` bytes on both sides; `update_html.py --include-exact`
regenerated the FOUNTAIN HTML/JSON pair and `index.html`; all 210 canonical
target JSON reports retain identical rows/names/matching/recomp/diffs apart
from the pre-existing S-1 baseline drift in sea/WaterTrail; FOUNTAIN 23/23
implemented, Accuracy/Progress 100.00% (all rows exact), overall 4632/4632,
99.361729%; FOUNTAIN `datacmp` 0 issues, `verexp` empty, `reccmp-vtable`
2/2 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s3.json` (FOUNTAIN candidate 2, documented
above; total candidate 432).

### 8.57. FORT (SM-06)

The SM-06 batch audited every FORT candidate from the fresh module scan
(3 candidates: r1 3; before summary candidate=468). All 3 candidates were
fixed; no candidate exceptions remain. Fixed categories: rule 1 3.

Rule 1 fix: `c_target.cpp:83-84,106-107,136-137` replace the three C-style
outer casts around `Send_Message(MSG_CORE_GET_PLAYER, 0, -1, 0)` with
`reinterpret_cast<PLAYER *>(...)` (the scanner had flagged them as
`pointer_cast_arithmetic` only because the inner `-1` argument contains a
minus sign; there is no pointer arithmetic; same fix as 8.44 `ISLAND`
`c_island.cpp:42`). The statements, calls and codegen are unchanged; the
pre-existing `FORT::FindTarget` 85.10 and `FORT::ProcessMessage` 94.68
residues remain identical. No new constants were needed; `FORT.h` was not
changed and is included only by FORT sources across `sd1_source/` (excluding
BUILD/TOOLCHAIN); only FORT was rebuilt and remeasured. No new original-engine
bug was identified, no source comments were added and scanner/tests were not
changed. Verification: FORT accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target FORT --skip-build` parity `.text 0x60ca` bytes on
both sides; `update_html.py --include-exact` regenerated the FORT HTML/JSON
pair and `index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline
drift in sea/WaterTrail; FORT 21/21 implemented, Accuracy/Progress 99.04%
(2 pre-existing open rows unchanged), overall 4632/4632, 99.361729%; FORT
`datacmp` 0 issues, `verexp` empty, `reccmp-vtable` 3/3 100%,
`annotations_lint --strict` clean, pytest 177 passed, `git diff --check`
clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s3.json` (FORT candidate 0; total
candidate 432).

### 8.58. sea_sector (SM-07)

The SM-07 batch audited every sea_sector candidate from the fresh module scan
(2 candidates: r6 2; before summary candidate=432). No candidates were fixed;
2 remain as explicitly documented exceptions below. Fixed categories: none.

Documented sea_sector exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Virtual slot placeholder names: `SEA_SECTOR.h:18` `virtual dword f2(dword delta);` and `SEA_SECTOR.cpp:121` `dword SEA_SECTOR::f2(dword delta)` | 6 | Virtual-slot PDB/catalogue/vtable identity `?f2@SEA_SECTOR@@UAEKK@Z` (`reccmp/annotations/sea_sector.cpp:27-28`, `SEA_SECTOR` vtable `0x100080dc` slot 2, annotation lines 145-146); same documented class as 8.1/8.55. Renaming breaks catalogue/PDB/vtable matching. |

No source changes were needed; `SEA_SECTOR.h` was not changed and is included
only by sea_sector sources across `sd1_source/` (excluding BUILD/TOOLCHAIN);
only sea_sector was rebuilt and remeasured. No new original-engine bug was
identified, no source comments were added and scanner/tests were not changed.
Verification: sea_sector accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target sea_sector --skip-build` parity `.text 0x67b4`
bytes on both sides; `update_html.py --include-exact` regenerated the
sea_sector HTML/JSON pair and `index.html`; all 210 canonical target JSON
reports retain identical rows/names/matching/recomp/diffs apart from the
pre-existing S-1 baseline drift in sea/WaterTrail; sea_sector 14/14
implemented, Accuracy/Progress 99.72% (1 pre-existing open row unchanged),
overall 4632/4632, 99.361729%; sea_sector `datacmp` 0 issues, `verexp` empty,
`reccmp-vtable` 2/2 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s4.json` (sea_sector candidate 2, documented
above; total candidate 413).

### 8.59. WS_PROGRESS (SM-07)

The SM-07 batch audited every WS_PROGRESS candidate from the fresh module scan
(2 candidates: r8 2; before summary candidate=432). 1 candidate was fixed and
1 remains as an explicitly documented exception below. Fixed categories:
rule 8 1.

Rule 8 fix: `WS_PROGRESS.h:11` adds the decimal capacity constant
`WS_PROGRESS_TEXT_CAPACITY 256`; `WS_PROGRESS.h:56` uses it for `m_text` and
`WS_PROGRESS.cpp:149,211` use it for the two local caption buffers (same
layout/stack frames; reference `100016A0.asm`, `10001360.asm`, `100015F0.asm`
unchanged).

Documented WS_PROGRESS exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Preserved original-engine bug: `WS_PROGRESS.cpp:270` `memset(text, 0, 0x104);` in `ProcessMessage(SET_TEXT)` | 8 | Reference `ref/rea/ida/WS_PROGRESS/asm/100016A0.asm` `0x100018b1..0x100018dc` (`cmp edx,104h`; `mov edx,103h`; `mov ecx,41h`; `rep stosd` = 0x104 bytes) clears 4 bytes past the 0x100-byte local buffer; this is original-engine bug #56 (`docs/original-engine-bugs.md`; `notes/ws_progress.md:84-87,147`), preserved verbatim to match `ref/`. |

`WS_PROGRESS.h` is included only by WS_PROGRESS sources across `sd1_source/`
(excluding BUILD/TOOLCHAIN); only WS_PROGRESS was rebuilt and remeasured. No
new original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: WS_PROGRESS accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target WS_PROGRESS --skip-build`
parity `.text 0x5302` bytes on both sides; `update_html.py --include-exact`
regenerated the WS_PROGRESS HTML/JSON pair and `index.html`; all 210 canonical
target JSON reports retain identical rows/names/matching/recomp/diffs apart
from the pre-existing S-1 baseline drift in sea/WaterTrail; WS_PROGRESS 16/16
implemented, Accuracy/Progress 100.00% (all rows exact), overall 4632/4632,
99.361729%; WS_PROGRESS `datacmp` 3 variables / 0 issues, `verexp` empty,
`reccmp-vtable` 2/2 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s4.json` (WS_PROGRESS candidate 1,
documented above; total candidate 413).

### 8.60. WS_EDITSTRING (SM-07)

The SM-07 batch audited every WS_EDITSTRING candidate from the fresh module
scan (2 candidates: r8 2; before summary candidate=432). All 2 candidates were
fixed; no candidate exceptions remain. Fixed categories: rule 8 2.

Rule 8 fixes: `WS_EDITSTRING.h:11` adds
`WS_EDITSTRING_SCREEN_SIZE_COMPONENT_COUNT 2` and `:12` adds
`WS_EDITSTRING_TEXT_WIDTH_PADDING 18`; `WS_EDITSTRING.h:73` uses the component
count for `m_size` (screen width/height pair from `GetScreenSize`; same
convention as 8.49); `WS_EDITSTRING.cpp:170` uses the width padding in
`Layout` for the measured text right edge (reference
`ref/rea/ida/WS_EDITSTRING/asm/100015A0.asm` `0x10001655 add eax, 12h`; same
immediate and row).

Documented WS_EDITSTRING exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Local scratch visible-text buffer: `WS_EDITSTRING.cpp:136,294` `char visibleText[0x200];` in `Realize`/`AdjustScroll` | 8 (local scratch buffer) | Stack-only snapshot of `m_text + m_scroll` used for `MeasureText` (`strncpy` at `:138,306`); reference `ref/rea/ida/WS_EDITSTRING/asm/100012F0.asm` reserves `sub esp,218h`, calls `_strncpy` at `0x1000151c`, and `10001AE0.asm` reserves `sub esp,208h` with `_strncpy` at `0x10001b3b`; the 0x200 buffer matches the reference frame shapes (`AdjustScroll` 100.00%, `Realize` 98.33% pre-existing residue). Named capacity would be cosmetic and requires a rebuild (B16-m3). |
| Opaque `+0x08` layout field: `WS_EDITSTRING.h:37` `dword m_unused08` | 6 | The field sits between `m_id` (`+0x04`) and `m_visible` (`+0x0C`; reference `10001170.asm` `0x100011cb mov [esi+0Ch], ebp`) and is never read/written in the module (`grep` of WS_EDITSTRING sources finds no access). It is an unused reference object slot; an `unk_*`/placeholder name preserves the validated layout (rule 6), no semantic name exists and no layout change is made. |

No new original-engine bug was identified. `WS_EDITSTRING.h` is included only
by WS_EDITSTRING sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only
WS_EDITSTRING was rebuilt and remeasured. No source comments were added and
scanner/tests were not changed. Verification: WS_EDITSTRING accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target WS_EDITSTRING --skip-build`
parity `.text 0x59d2` bytes on both sides; `update_html.py --include-exact`
regenerated the WS_EDITSTRING HTML/JSON pair and `index.html`; all 210
canonical target JSON reports retain identical rows/names/matching/recomp/diffs
apart from the pre-existing S-1 baseline drift in sea/WaterTrail;
WS_EDITSTRING 18/18 implemented, Accuracy/Progress 99.91% (1 pre-existing open
row unchanged), overall 4632/4632, 99.361729%; WS_EDITSTRING `datacmp` 2
variables / 0 issues, `verexp` empty, `reccmp-vtable` 2/2 100%,
`annotations_lint --strict` clean, pytest 177 passed, `git diff --check` clean,
EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s4.json` (WS_EDITSTRING candidate 0; total
candidate 413).

### 8.61. SKIP_TIME (SM-07)

Decision-artifact cleanup (2027-01-01, DECISION-ARTIFACTS): the local
`SKIP_ENTITY : GAME_ENTITY` partial view was removed from `SKIP_TIME.h`;
`d_main.cpp` now includes the canonical `COMMON_H/ship_entity.h` and uses
`SHIP *` for `GetEntity` results, reading `linkedEntity->m_state.m_speed.z`
at `+0x19C` instead of the invented `m_forwardSpeed` field. The offset is
`GAME_ENTITY` size `0x158` + `SHIP_STATE::m_speed.z` (`SHIP_STATE` at
`+0x158`, `m_speed` at `+0x3C`, z at `+0x44` = `0x19C`), proven by
`ref/rea/ida/SHIP/asm/10009400.asm:1233` (`mov [ebx+19Ch],eax`) and the
`SelectBehaviorDefault` read `ref/rea/ida/SKIP_TIME/asm/10003ED0.asm`
`0x10003f47 fld dword ptr [ecx+19Ch]`; other accesses map to inherited
`GAME_ENTITY::m_owner`/`m_pos`/`m_dir.y`. SKIP_TIME was rebuilt and
remeasured with 37/37 implemented, Accuracy/Progress 99.99% (unchanged single
`SelectBehavior8` residue), `.text` parity `0x8c74`, `datacmp` 9 variables /
0 issues, 3/3 vtables 100%; `SKIP_TIME.h` is included only by SKIP_TIME
sources. `SKIP_TIME_WORLD_DATA` kept its opaque layout gaps (`unk_340A8[0x14]`,
`unk_34340[0x1130]`, `unk_35558[0x10]`, `unk_35578[0x10C]`) as documented
layout exceptions below; they were removed in the 2027-01-02 develop cleanup
(see §11).

The SM-07 batch audited every SKIP_TIME candidate from the fresh module scan
(2 candidates: r6 2; before summary candidate=432). All 2 candidates were
fixed; no candidate exceptions remain. Fixed categories: rule 6 2.

Rule 6 fix: `SKIP_TIME/d_main.cpp:38` renames the static `__inline InitFace`
parameters `u`/`v` to `texU`/`texV` (the `TEXTURED_SPRITE_FACE` fields written
at `:43,45,46`); `x`/`y` remain conventional screen coordinates (already
`likely_exempt`). Callers `d_main.cpp:89-93` stay positional and `InitFace` is
inlined with unchanged codegen.

No new constants were needed; the SM-07 edit left `SKIP_TIME.h` unchanged at
that time, and the header is included only by SKIP_TIME sources across
`sd1_source/` (excluding BUILD/TOOLCHAIN). The DECISION-ARTIFACTS update above
subsequently edited `SKIP_TIME.h`/`d_main.cpp`; only SKIP_TIME was rebuilt and
remeasured with zero row loss (37/37, 99.99%). The opaque world-data layout gaps are documented layout
exceptions:

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Opaque world-data layout gaps: `SKIP_TIME.h:60,68,81,86` `unk_340A8[0x14]`, `unk_34340[0x1130]`, `unk_35558[0x10]`, `unk_35578[0x10C]` in `SKIP_TIME_WORLD_DATA` | 6, 8 | `SKIP_TIME` accesses its embedded world fields at fixed reference offsets proven by `ref/rea/ida/SKIP_TIME/asm`: `342F0h`/`3568Ch` (`10003ED0.asm:25,75`; `100038E0.asm:18,67`), `0x19C` ship speed (`10003ED0.asm:41`) and the `Execute`/`Init` offsets recorded in `notes/skip_time.md:63-86` (screen/fade/face fields at `E+0x35540..35618`, width/height/target at `E+0x35684..356A4`). No reference access or canonical field definition exists for the intervening byte ranges; they are padding placeholders that preserve the exact `SKIP_TIME_WORLD_DATA`/`SKIP_TIME` offsets (`m_faces`, `width3`, `selection`, etc.) and are not exposed typed data. Renaming/splitting them would not add semantics and risks changing the entity layout. |

No new original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: SKIP_TIME accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target SKIP_TIME --skip-build` parity `.text 0x8c74`
bytes on both sides; `update_html.py --include-exact` regenerated the SKIP_TIME
HTML/JSON pair and `index.html`; all 210 canonical target JSON reports retain
identical rows/names/matching/recomp/diffs apart from the pre-existing S-1
baseline drift in sea/WaterTrail; SKIP_TIME 37/37 implemented,
Accuracy/Progress 99.99% (1 pre-existing open row unchanged), overall
4632/4632, 99.361729%; SKIP_TIME `datacmp` 9 variables / 0 issues, `verexp`
empty, `reccmp-vtable` 3/3 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s4.json` (SKIP_TIME candidate 0; total
candidate 413).

### 8.62. Rain (SM-07)

The SM-07 batch audited every Rain candidate from the fresh module scan
(2 candidates: r6 2; before summary candidate=432). No candidates were fixed;
2 remain as an explicitly documented exception below. Fixed categories: none.

Documented Rain exception (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Conventional texture coordinates: `RAIN.h:36-37` `RAIN_VERTEX::u/v` | 6 | D3D texture coordinates in the fixed 0x28-byte `RAIN_VERTEX` layout written by `DrawDrops`/`DrawSplashes` (`notes/rain.md:115-120,152-155`); same documented class as 8.1/8.53/8.56. Layout/type preserved. |

No source changes were needed; `RAIN.h` was not changed and is included only by
Rain sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only Rain was
rebuilt and remeasured. No new original-engine bug was identified, no source
comments were added and scanner/tests were not changed. Verification: Rain
accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target Rain
--skip-build` parity `.text 0x5382` bytes on both sides;
`update_html.py --include-exact` regenerated the Rain HTML/JSON pair and
`index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail; Rain 18/18 implemented, Accuracy/Progress 100.00% (all rows
exact), overall 4632/4632, 99.361729%; Rain `datacmp` 1 variable / 0 issues,
`verexp` empty, `reccmp-vtable` 3/3 100%, `annotations_lint --strict` clean,
pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF;
final scan `%TEMP%\opencode\style-audit-after-s4.json` (Rain candidate 2,
documented above; total candidate 413).

### 8.63. DemoLogic (SM-07)

The SM-07 batch audited every DemoLogic candidate from the fresh module scan
(2 candidates: r2 1, r6 1; before summary candidate=432). 1 candidate was fixed
and 1 remains as an explicitly documented exception below. Fixed categories:
rule 2 1.

Rule 2 fix: `DemoLogic/DEMOLOGIC.cpp:325` removes the artificial `(void)` cast
from the real touch-resolution side-effect call (`m_api->GetEntity(
m_api->FindEntityByName("touch", 0));`, `notes/demologic.md:262-264`); the
statement, call and codegen are unchanged.

Documented DemoLogic exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Virtual slot placeholder name: `DEMOLOGIC.h:46` `virtual dword f2(dword delta)` (inline `return 1;`) | 6 | Virtual-slot PDB/catalogue/vtable identity `?f2@DEMOLOGIC@@UAEKK@Z` (`reccmp/annotations/DemoLogic.cpp:12-15`; `DEMOLOGIC` vtable `0x100090e4`, annotation lines 159-160); same documented class as 8.1/8.39/8.55. |

No new constants were needed; `DEMOLOGIC.h` was not changed and is included
only by DemoLogic sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only
DemoLogic was rebuilt and remeasured. No new
original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: DemoLogic accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target DemoLogic --skip-build`
parity `.text 0x7be6` bytes on both sides; `update_html.py --include-exact`
regenerated the DemoLogic HTML/JSON pair and `index.html`; all 210 canonical
target JSON reports retain identical rows/names/matching/recomp/diffs apart
from the pre-existing S-1 baseline drift in sea/WaterTrail; DemoLogic 20/20
implemented, Accuracy/Progress 99.80% (1 pre-existing open row unchanged),
overall 4632/4632, 99.361729%; DemoLogic `datacmp` 2 variables / 0 issues,
`verexp` empty, `reccmp-vtable` 4/4 100%, `annotations_lint --strict` clean,
pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF;
final scan `%TEMP%\opencode\style-audit-after-s4.json` (DemoLogic candidate 1,
documented above; total candidate 413).

### 8.64. CinemaSun (SM-08)

The SM-08 batch audited every CinemaSun candidate from the fresh module scan
(2 candidates: r7 1, r2 1; before summary candidate=432). 1 candidate was fixed
and 1 remains as an explicitly documented exception below. Fixed categories:
rule 7 1.

Rule 7 fix: `CinemaSun/CINEMASUN.cpp:114` replaces `payload += 1;` with the
typed `dword *` pointer advance `++payload;` (steps from `MESSAGE::reserved` to
the message body; reference `ref/rea/ida/CinemaSun/asm/10001160.asm`
`0x10001202 add edx, 4`, same instruction; no byte arithmetic).

Documented CinemaSun exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Meaningful local buffer name: `CINEMASUN.cpp:281` `char discardChar;` | 2 | Not a dummy: the local is the one-byte `ReadFile` buffer in the line-discard loop (`CINEMASUN.cpp:390-391` uses `&discardChar`, `sizeof(discardChar)` and compares `discardChar != '\n'`; `notes/cinemasun.md:230`); section 7 lists `discardChar` as a `dummy_name` false positive. |

No new constants were needed; `CINEMASUN.h` was not changed and is included
only by CinemaSun sources across `sd1_source/` (excluding BUILD/TOOLCHAIN);
only CinemaSun was rebuilt and remeasured. No new original-engine bug was
identified, no source comments were added and scanner/tests were not changed.
Verification: CinemaSun accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target CinemaSun --skip-build` parity `.text 0x5fe6`
bytes on both sides; `update_html.py --include-exact` regenerated the
CinemaSun HTML/JSON pair and `index.html`; all 210 canonical target JSON
reports retain identical rows/names/matching/recomp/diffs apart from the
pre-existing S-1 baseline drift in sea/WaterTrail; CinemaSun 17/17
implemented, Accuracy/Progress 99.84% (1 pre-existing open row unchanged),
overall 4632/4632, 99.361729%; CinemaSun `datacmp` 3 variables / 0 issues,
`verexp` empty, `reccmp-vtable` 2/2 100%, `annotations_lint --strict` clean,
pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF;
final scan `%TEMP%\opencode\style-audit-after-s4.json` (CinemaSun candidate 1,
documented above; total candidate 413).

### 8.65. Blood (SM-08)

The SM-08 batch audited every Blood candidate from the fresh module scan
(2 candidates: r8 2; before summary candidate=432). All 2 candidates were fixed;
no candidate exceptions remain. Fixed categories: rule 8 2.

Rule 8 fixes: `Blood/BLOOD_ITEM.h:10` adds `BLOOD_TRAIL_AXIS_COUNT 3`;
`:23` declares `m_vel[BLOOD_TRAIL_VERTEX_COUNT][BLOOD_TRAIL_AXIS_COUNT]`;
`BLOOD_ITEM.cpp:20` uses it for the local `position` array and `:30` for the
`axis < BLOOD_TRAIL_AXIS_COUNT` copy loop (3D position/velocity components;
layout preserved).

No new constants beyond the named axis count were needed; `BLOOD_ITEM.h` is
included only by Blood sources across `sd1_source/` (excluding
BUILD/TOOLCHAIN); only Blood was rebuilt and remeasured. No new original-engine
bug was identified (existing #33/#52 preserved), no source comments were added
and scanner/tests were not changed. Verification: Blood accepted+analysis
rebuilt with `pwsh 7`; `build_debug_vc6.py --target Blood --skip-build` parity
`.text 0x4e22` bytes on both sides; `update_html.py --include-exact` regenerated
the Blood HTML/JSON pair and `index.html`; all 210 canonical target JSON reports
retain identical rows/names/matching/recomp/diffs apart from the pre-existing
S-1 baseline drift in sea/WaterTrail; Blood 19/19 implemented, Accuracy/Progress
99.13% (2 pre-existing open rows unchanged), overall 4632/4632, 99.361729%;
Blood `datacmp` 1 variable / 0 issues, `verexp` empty, `reccmp-vtable` 3/3
100%, `annotations_lint --strict` clean, pytest 177 passed, `git diff --check`
clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s4.json` (Blood candidate 0; total candidate
413).

### 8.66. AlphaBlender (SM-08)

The SM-08 batch audited every AlphaBlender candidate from the fresh module scan
(2 candidates: r6 1, r8 1; before summary candidate=432). All 2 candidates were
fixed; no candidate exceptions remain. Fixed categories: rule 6 1, rule 8 1.

Rule 8 fix: `AlphaBlender/AlphaBlender.h:16` adds
`ALPHABLENDER_PLANE_COEFFICIENT_COUNT 4`; `:93` uses it for
`ALPHABLENDER_RENDER_MANAGER::m_plane` (plane equation x/y/z/d coefficients
written at `b_alphablender.cpp:178-183`; layout preserved). Rule 6 fix:
`AlphaBlender/d_render.cpp:130-138` renames the local `v0` to `centroid` (the
average x/y of the three record vertices used for the sort key; same codegen).

`AlphaBlender.h` is included only by AlphaBlender sources across `sd1_source/`
(excluding BUILD/TOOLCHAIN); only AlphaBlender was rebuilt and remeasured. No
new original-engine bug was identified (existing #30/#59/#102-#104 preserved),
no source comments were added and scanner/tests were not changed. Verification:
AlphaBlender accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target AlphaBlender --skip-build` parity `.text 0x6012`
bytes on both sides; `update_html.py --include-exact` regenerated the
AlphaBlender HTML/JSON pair and `index.html`; all 210 canonical target JSON
reports retain identical rows/names/matching/recomp/diffs apart from the
pre-existing S-1 baseline drift in sea/WaterTrail; AlphaBlender 37/37
implemented, Accuracy/Progress 99.43% (3 pre-existing open rows unchanged),
overall 4632/4632, 99.361729%; AlphaBlender `datacmp` 1 variable / 0 issues,
`verexp` empty, `reccmp-vtable` 4/4 100%, `annotations_lint --strict` clean,
pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF;
final scan `%TEMP%\opencode\style-audit-after-s4.json` (AlphaBlender candidate
0; total candidate 413).

Documented AlphaBlender exception (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Partial external-interface views: `AlphaBlender/AlphaBlender.h:18-43` (`ALPHABLENDER_QUERY` with `unk_04[0x60]`/`unk_68[0x14]`, `ALPHABLENDER_GEOMETRY_VTABLE` with `unk_slots[22]`, `ALPHABLENDER_GEOMETRY`, `ALPHABLENDER_MODEL` with `unk_000[0x118]`/`m_geometry`) and `:53-62` (`ALPHABLENDER_RENDER_INFO` `unk_14`/`unk_18`) | 1/7/8 (partial layout views) | The geometry/context interface is external and only forward-declared in `COMMON_H/service.h:166` (`ENGINE_CONTEXT_SLOT`); no shared full definition exists. Layout is proven by `ref/rea/ida/AlphaBlender/asm/10001BB0.asm` (0x60-dword query zeroing, `0x7C` query size) and `10001EC0.asm` (`mov [esp+0A8h+var_7C],7Ch`; `mov edx,[edx+118h]`), used in `c_item.cpp:75-82,137-147`. The scanner treats the `unk_*`/padding fields as `likely_exempt` layout placeholders (AlphaBlender candidate=0); no layout or codegen change, `AddSegment`/`Load` rows 100.00%. |

### 8.67. WS_SLIDER (SM-08)

Decision-artifact exception (2027-01-01, DECISION-ARTIFACTS; owner rule: no
reccmp row regression): `WS_SLIDER::SetValue` (`WS_SLIDER.cpp:203-225`) keeps
the original missing-return form on the `m_notifyOwner == NULL` path as an
explicit UB/codegen exception. The reference (`10001710.asm`
`0x10001783 mov eax,[esi+108h]; 0x10001789 test eax,eax; 0x1000178b jz
loc_100017B0` -> `pop edi; pop esi; retn 4`) returns `eax=0` from the
`test`, sharing the epilogue; adding an explicit `return 0;` creates a
separate `xor eax,eax` epilogue and drops the row 100.00 -> 93.75. The
missing-return source UB is recorded in `docs/original-engine-bugs.md`
(#509) and retained to match `ref/` per the owner decision; WS_SLIDER stays
19/19, Accuracy/Progress 99.31%, `.text` parity 0x5712 on both sides,
`datacmp` 2 variables / 0 issues, `verexp` empty, 2/2 vtables 100%.

The SM-08 batch audited every WS_SLIDER candidate from the fresh module scan
(1 candidate: r8 1; before summary candidate=432). No candidates were fixed;
1 remains as an explicitly documented exception below. Fixed categories: none.

Documented WS_SLIDER exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Local scratch buffer and preserved original-engine bug: `WS_SLIDER.cpp:291` `char text[0x100];` and `:340-344` (`if (length >= 0x104) length = 0x103; memset(text, 0, 0x104); memcpy(text, cursor.PeekText(), length);`) in `ProcessMessage(SET_TEXT)` | 8 | Reference `ref/rea/ida/WS_SLIDER/asm/100019C0.asm` reserves `sub esp,114h` for the stack text buffer and `0x10001b7a cmp edx,104h`, `0x10001b82 mov edx,103h`, `0x10001b92 rep stosd`, `0x10001ba5 rep movsd` clear/copy 4 bytes past the 0x100-byte local buffer. That overrun/clamp is original-engine bug #56 (`docs/original-engine-bugs.md`; `notes/ws_slider.md:123-125,350`), preserved verbatim to match `ref/`; the 0x100-byte stack buffer extent matches the reference frame (B17-WS2-m03). |
| Preserved C++ UB/codegen shape: `WS_SLIDER.cpp:203-225` `WS_SLIDER::SetValue` falls off the end of a `dword` function when `m_notifyOwner == NULL` (no trailing `return 0;`) | 2 | Reference `ref/rea/ida/WS_SLIDER/asm/10001710.asm` `0x10001783..0x100017b2` returns `eax=0` through the shared `test` epilogue; the explicit `return 0;` trial adds a separate `xor eax,eax` epilogue and drops the row 100.00 -> 93.75. Kept as the ref-matching UB form per owner decision; recorded as original-engine bug #509 in `docs/original-engine-bugs.md` (`notes/ws_slider.md:114-122`). |

No source changes were needed for the SM-08 style batch; `WS_SLIDER.h` was
not changed and is included only by WS_SLIDER sources across `sd1_source/`
(excluding BUILD/TOOLCHAIN); only WS_SLIDER was rebuilt and remeasured. The
2027-01-01 decision-artifact exception keeps the original `WS_SLIDER.cpp`
`SetValue` missing-return form (ref-matching UB, original-engine bug #509)
and the target was rebuilt/reverified at baseline rows. No source comments
were added and scanner/tests were not changed. Verification: WS_SLIDER
accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target WS_SLIDER --skip-build` parity `.text 0x5712`
bytes on both sides; `update_html.py --include-exact` regenerated the WS_SLIDER
HTML/JSON pair and `index.html`; all 210 canonical target JSON reports retain
identical rows/names/matching/recomp/diffs apart from the pre-existing S-1
baseline drift in sea/WaterTrail; WS_SLIDER 19/19 implemented,
Accuracy/Progress 99.31% (3 pre-existing open rows unchanged), overall
4632/4632, 99.361729%; WS_SLIDER `datacmp` 2 variables / 0 issues, `verexp`
empty, `reccmp-vtable` 2/2 100%, `annotations_lint --strict` clean, pytest 177
passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s4.json` (WS_SLIDER candidate 1, documented
above; total candidate 413).

### 8.68. WS_HMENU (SM-08)

The SM-08 batch audited every WS_HMENU candidate from the fresh module scan
(1 candidate: r8 1; before summary candidate=432). The candidate was fixed; no
candidate exceptions remain. Fixed categories: rule 8 1.

Rule 8 fix: `WS_HMENU/WS_HMENU.h:14` adds
`WS_HMENU_SCREEN_SIZE_COMPONENT_COUNT 2`; `:61` uses it for `m_size` (screen
width/height pair from `GetScreenSize`; same convention as 8.49 and 8.60;
layout preserved).

Documented WS_HMENU exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Opaque offset/padding layout fields: `WS_HMENU.h:54` `char m_pad2[0x14]`, `:59` `long m_21D0`, `:64` `long m_21F4` | 6, 8 | `m_pad2` is an unreferenced 0x14-byte gap between `m_height` and `m_flags`; `m_21D0`/`m_21F4` are reference object fields at `+0x21D0`/`+0x21F4` whose only accesses are `WS_HMENU.cpp:87 m_21F4 = 1;` and `:91 m_21D0 = 0;`, matching reference `ref/rea/ida/WS_HMENU/asm/10001200.asm` `0x10001280 mov dword ptr [esi+21F4h],1` and `0x10001292 mov [esi+21D0h],ebx` (with `0x10001298 mov [esi+21D4h],ebx` for `m_ready` and `0x10001262 lea edi,[esi+21D8h]` for `m_size`). No reference reads or semantic names are proven; the offset/pad names are opaque layout placeholders (`unk_*` class) preserving the validated offsets, fixed sizes are layout KEEP (B17-WS2-m04). |

No other constants were needed; `WS_HMENU.h` is included only by WS_HMENU
sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only WS_HMENU was
rebuilt and remeasured. No new original-engine bug was identified, no source
comments were added and scanner/tests were not changed. Verification: WS_HMENU
accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target WS_HMENU
--skip-build` parity `.text 0x5522` bytes on both sides;
`update_html.py --include-exact` regenerated the WS_HMENU HTML/JSON pair and
`index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail; WS_HMENU 15/15 implemented, Accuracy/Progress 100.00% (all
rows exact), overall 4632/4632, 99.361729%; WS_HMENU `datacmp` 1 variable / 0
issues, `verexp` empty, `reccmp-vtable` 2/2 100%, `annotations_lint --strict`
clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and
docs/notes LF; final scan `%TEMP%\opencode\style-audit-after-s4.json` (WS_HMENU
candidate 0; total candidate 413).

### 8.69. WSPOPUP (SM-08)

The SM-08 batch audited every WSPOPUP candidate from the fresh module scan
(1 candidate: r8 1; before summary candidate=432). The candidate was resolved
as a documented layout placeholder exception below; no candidate exceptions
remain (the final scanner reports it as `likely_exempt`). Fixed categories:
none.

Rule 8 / layout placeholder fix: `WSPOPUP/WSPOPUP.h:55` renames the unused
`byte m_tail[0xC04]` to `byte m_unk_tail[0xC04]`; the `WSPOPUP_FONT` layout
ends with this unreferenced tail immediately before `m_count` at `+0x9FD68`
(object `0x9FD6C`, `notes/wspopup.md:121-124`: 195 entries of `0xD0C` bytes at
`+0x140`). The `unk_*` name records the layout placeholder per AGENTS rule 6;
the fixed 0xC04 extent is preserved per rule 8 layout KEEP (same class as 8.2
and `PLAYER_BLOCK::m_unk_02C` in 8.1).

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Layout placeholder tail: `WSPOPUP.h:55` `byte m_unk_tail[0xC04]` | 6, 8 | Unreferenced trailing layout bytes of `WSPOPUP_FONT` before `m_count` (`notes/wspopup.md:121-124`); `unk_*` placeholder allowed by AGENTS rule 6 and fixed extent preserved by layout KEEP; scanner now `likely_exempt` (`allowed_unk_placeholder`/`layout_placeholder_array`). |
| API screen-size pair local: `e_wspopup.cpp:84` `long screenSize[2];` in `WSPOPUP2::Init` | 8 (API format tuple) | Passed directly to `VAPI::GetScreenSize(void *)` (`COMMON_H/vapi.h:67`), whose contract is the width/height two-dword output pair; the literal two is the API output shape, not a fixed game capacity. Same class as the XWINDOWS/WS_BACKGROUND locals in §8.26/§8.27 and named component constants in §8.60/§8.68; stack-only, layout/codegen unchanged (B16-m3). |
| Reference cleanup gotos: `d_idf.cpp:62,67,77` `goto fail;`/`fail:` in `IDF::Open` | 5 | Error-exit `fail: return 0;` pattern allowed by rule 5, already `goto_cleanup` `likely_exempt` in the scanner; recorded among retained rows for B16-N2 (`notes/wspopup.md:168-173`). |

`WSPOPUP.h` is included only by WSPOPUP sources across `sd1_source/`
(excluding BUILD/TOOLCHAIN); only WSPOPUP was rebuilt and remeasured. No new
original-engine bug was identified, no source comments were added and
scanner/tests were not changed. Verification: WSPOPUP accepted+analysis rebuilt
with `pwsh 7`; `build_debug_vc6.py --target WSPOPUP --skip-build` parity
`.text 0x8960` bytes on both sides; `update_html.py --include-exact` regenerated
the WSPOPUP HTML/JSON pair and `index.html`; all 210 canonical target JSON
reports retain identical rows/names/matching/recomp/diffs apart from the
pre-existing S-1 baseline drift in sea/WaterTrail; WSPOPUP 39/39 implemented,
Accuracy/Progress 100.00% (all rows exact), overall 4632/4632, 99.361729%;
WSPOPUP `datacmp` 15 variables / 0 issues, `verexp` empty, `reccmp-vtable` 4/4
100%, `annotations_lint --strict` clean, pytest 177 passed, `git diff --check`
clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s4.json` (WSPOPUP candidate 0; total
candidate 413).

### 8.70. Tornado (SM-09)

The SM-09 batch audited every Tornado candidate from the fresh module scan
(1 candidate: r6 1; before summary candidate=432). No candidates were fixed;
1 remains as an explicitly documented exception below. Fixed categories: none.

Documented Tornado exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Conventional texture coordinate: `TORNADO.h:71` `TORNADO_RING::u` | 6 | Ring texture U coordinate in the fixed 17-ring 0x10-byte descriptor (`SMOKE.cpp:16` `m_rings[i].u = (float)i * 0.0625f`; consumed at `SMOKE.cpp:134` as `tw = m_rings[j].u + m_texScrollU`; `notes/tornado.md:106-109`); same documented class as 8.43 `SKY_FACE::u`. Layout/type preserved. |

No source changes were needed; `TORNADO.h` was not changed and is included only
by Tornado sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only
Tornado was rebuilt and remeasured. No new original-engine bug was identified,
no source comments were added and scanner/tests were not changed. Verification:
Tornado accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target
Tornado --skip-build` parity `.text 0x7002` bytes on both sides;
`update_html.py --include-exact` regenerated the Tornado HTML/JSON pair and
`index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail; Tornado 27/27 implemented, Accuracy/Progress 100.00% (all
rows exact), overall 4632/4632, 99.361729%; Tornado `datacmp` 2 variables / 0
issues, `verexp` empty, `reccmp-vtable` 4/4 100%, `annotations_lint --strict`
clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and
docs/notes LF; final scan `%TEMP%\opencode\style-audit-after-s4.json` (Tornado
candidate 1, documented above; total candidate 413).

### 8.71. Shadow (SM-09)

The SM-09 batch audited every Shadow candidate from the fresh module scan
(1 candidate: r6 1; before summary candidate=432). No candidates were fixed;
1 remains as an explicitly documented exception below. Fixed categories: none.

Documented Shadow exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Conventional texture/quad-coordinate field: `Shadow.h:15` `SHADOW_FACE::u` | 6 | Field in the fixed 0x20-byte `SHADOW_FACE` layout alongside `texU`/`texV`, set to 0.5 at `Shadow.cpp:93,102,111,120` before the ordered colour stores required for raw 100 (`notes/shadow.md:87-91,104-106`); same conventional coordinate class as 8.1 `face.h`. Layout/type preserved. |

No source changes were needed; `Shadow.h` was not changed and is included only
by Shadow sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only Shadow
was rebuilt and remeasured. No new original-engine bug was identified, no
source comments were added and scanner/tests were not changed. Verification:
Shadow accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target
Shadow --skip-build` parity `.text 0x4552` bytes on both sides;
`update_html.py --include-exact` regenerated the Shadow HTML/JSON pair and
`index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail; Shadow 10/10 implemented, Accuracy/Progress 100.00% (all rows
exact), overall 4632/4632, 99.361729%; Shadow `datacmp` 1 variable / 0 issues,
`verexp` empty, `reccmp-vtable` 2/2 100%, `annotations_lint --strict` clean,
pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF;
final scan `%TEMP%\opencode\style-audit-after-s4.json` (Shadow candidate 1,
documented above; total candidate 413).

### 8.72. SHADER (SM-09)

The SM-09 batch audited every SHADER candidate from the fresh module scan
(1 candidate: r8 1; before summary candidate=432). The candidate was fixed; no
candidate exceptions remain. Fixed categories: rule 8 1.

Rule 8 fix: `SHADER/SHADER.cpp:8` adds `SHADER_GAP_DWORD_COUNT 2`; `:11`
declares `static dword g_gap[SHADER_GAP_DWORD_COUNT] = {0, 0};`, preserving the
intentionally unreferenced 8-byte `.data` gap at `0x10007870` that orders the
module statics exactly (`notes/shader.md:163-172`); layout and initializers are
unchanged.

Documented SHADER exceptions (exact lines):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Reference interface-descriptor global: `SHADER.cpp:12` `static char g_interface[0xE4] = {0};` | 8 (layout/data object) | `g_interface` is a module `.data` object compared by `reccmp-datacmp` (3 variables: `g_face`, `g_interface`, `g_texture`); its 0xE4-byte size is the reference interface descriptor. Reference `ref/rea/ida/SHADER/asm/100011C0.asm` calls `GetGameConfig` (`0x100013b4 call dword ptr [edx+7Ch]`), sets `0x100013b7 mov ecx,39h` (57 dwords = 0xE4), `0x100013be mov edi, offset unk_10007878` and copies via `rep movsd` (`0x100013c5`); source `SHADER.cpp:77` copies `sizeof(g_interface)` bytes. A named constant would be cosmetic and would change no layout; exact reference literal preserved (B19-20). |
| Opaque layout gap: `SHADER.h:35` `char pad_180[0x0C];` | 8 (layout placeholder) | Unreferenced gap between the last scalar (`m_alphaScale`, ends at `+0x180`) and `m_api` at `+0x18C`; reference `100011C0.asm` stores `m_api` at `[ebx+18Ch]` (`0x100011cd`), confirming the 12-byte hole is not accessed. Same documented opaque-layout class as §8.61 SKIP_TIME gaps; the array size is intentionally fixed to preserve offsets (B19-20). |

No other constants were needed; `SHADER.h` was not changed and is included only
by SHADER sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only SHADER
was rebuilt and remeasured. No new original-engine bug was identified, no
source comments were added and scanner/tests were not changed. Verification:
SHADER accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target
SHADER --skip-build` parity `.text 0x4792` bytes on both sides;
`update_html.py --include-exact` regenerated the SHADER HTML/JSON pair and
`index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail; SHADER 17/17 implemented, Accuracy/Progress 100.00% (all rows
exact), overall 4632/4632, 99.361729%; SHADER `datacmp` 3 variables / 0 issues,
`verexp` empty, `reccmp-vtable` 3/3 100%, `annotations_lint --strict` clean,
pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF;
final scan `%TEMP%\opencode\style-audit-after-s4.json` (SHADER candidate 0;
total candidate 413).

### 8.73. Make_Light (SM-09)

The SM-09 batch audited every Make_Light candidate from the fresh module scan
(1 candidate: r8 1; before summary candidate=432). The candidate was fixed; no
candidate exceptions remain. Fixed categories: rule 8 1.

Rule 8 fix: `Make_Light/Make_Light.cpp:64` replaces the literal `3` in
`memcpy(frameName, group->m_name, sizeof("lm"))`; this preserves the reference's
3-byte copy including the third byte overwritten by `frameName[2] = 0`
(`notes/make_light.md:156,200`, reference `100012b0.asm`
`0x10001358..0x10001373`). The read is within the 4-byte `GeometryGroup::m_name`
and the `MAX_PATH` `frameName`, so no new original-engine bug is involved; same
constant/immediate and codegen.

No other constants were needed; `Make_Light.h` was not changed and is included
only by Make_Light sources across `sd1_source/` (excluding BUILD/TOOLCHAIN);
only Make_Light was rebuilt and remeasured. No new original-engine bug was
identified, no source comments were added and scanner/tests were not changed.
Verification: Make_Light accepted+analysis rebuilt with `pwsh 7`;
`build_debug_vc6.py --target Make_Light --skip-build` parity `.text 0x4592`
bytes on both sides; `update_html.py --include-exact` regenerated the Make_Light
HTML/JSON pair and `index.html`; all 210 canonical target JSON reports retain
identical rows/names/matching/recomp/diffs apart from the pre-existing S-1
baseline drift in sea/WaterTrail; Make_Light 15/15 implemented,
Accuracy/Progress 100.00% (all rows exact), overall 4632/4632, 99.361729%;
Make_Light `datacmp` 1 variable / 0 issues, `verexp` empty, `reccmp-vtable` 3/3
100%, `annotations_lint --strict` clean, pytest 177 passed, `git diff --check`
clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s4.json` (Make_Light candidate 0; total
candidate 413).

### 8.74. Fish (SM-09)

The SM-09 batch audited every Fish candidate from the fresh module scan
(1 candidate: r8 1; before summary candidate=432). The candidate was fixed; no
candidate exceptions remain. Fixed categories: rule 8 1.

Rule 8 fix: `Fish/FISH.h:18` adds `FISH_GROUP_UNIT_CAPACITY 1`;
`FISH.h:55` declares `FISH_UNIT *m_units[FISH_GROUP_UNIT_CAPACITY]` and
`c_fish_group.cpp:22` uses `if (m_count < FISH_GROUP_UNIT_CAPACITY)`. The
`FISH_GROUP` fixed 0x34-byte layout has one child pointer slot at `+8`
(`notes/fish.md:112-115`); this is a fixed single-child capacity, not a
flexible-tail placeholder, and the layout is preserved.

No other constants were needed; `FISH.h` is included only by Fish sources
across `sd1_source/` (excluding BUILD/TOOLCHAIN); only Fish was rebuilt and
remeasured. `c_fish_group.cpp` had pre-existing LF line endings in the
worktree; after editing it was normalized to CRLF, with the same one-line diff
(the index keeps LF via autocrlf). No new original-engine bug was identified,
no source comments were added and scanner/tests were not changed. Verification:
Fish accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target Fish
--skip-build` parity `.text 0x4da2` bytes on both sides;
`update_html.py --include-exact` regenerated the Fish HTML/JSON pair and
`index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail; Fish 27/27 implemented, Accuracy/Progress 100.00% (all rows
exact), overall 4632/4632, 99.361729%; Fish `datacmp` 1 variable / 0 issues,
`verexp` empty, `reccmp-vtable` 4/4 100%, `annotations_lint --strict` clean,
pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF;
final scan `%TEMP%\opencode\style-audit-after-s4.json` (Fish candidate 0; total
candidate 413).

### 8.75. FIRE2 (SM-10)

The SM-10 batch audited every FIRE2 candidate from the fresh module scan
(1 candidate: r6 1; before summary candidate=432). No candidates were fixed;
1 remains as an explicitly documented exception below. Fixed categories: none.
The target manifest row and canonical report are named `Fire2`; the module
source directory is `FIRE2`.

Documented FIRE2 exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Reference class/symbol name: `FIRE2.h:14` `class FIRE2 : public GAME_ENTITY` | 6 | `FIRE2` is kept as the module/domain identity name: the reference binary carries only the `Fire2`/`FIRE2` module identity and `CreateEntity` export (no class symbols, RTTI or debug names), while the project catalogue and analysis PDB use the `FIRE2` decorated method names from our annotations (`?Init@FIRE2@@UAEHPAX@Z`, `?Realize@FIRE2@@UAEJ...`, `?ProcessMessage@FIRE2@@...`, `?Execute@FIRE2@@...` in `reccmp/annotations/FIRE2.cpp:33-40`; vtables `0x100060a0`/`0x100060f0`, `class FIRE2 {}` at lines 61-66); renaming breaks catalogue/PDB/vtable matching; same class as 8.1 virtual/type identity names. |

No source changes were needed; `FIRE2.h` was not changed and is included only
by FIRE2/Fire2 sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only
FIRE2 was rebuilt and remeasured. No new original-engine bug was identified, no
source comments were added and scanner/tests were not changed. Verification:
FIRE2 accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target
Fire2 --skip-build` parity `.text 0x45f2` bytes on both sides;
`update_html.py --include-exact Fire2` regenerated the Fire2 HTML/JSON pair and
`index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail; FIRE2 16/16 implemented, Accuracy/Progress 100.00% (all rows
exact), overall 4632/4632, 99.361729%; FIRE2 `datacmp` 0 variables / 0 issues,
`verexp` empty, `reccmp-vtable` 3/3 100%, `annotations_lint --strict` clean,
pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and docs/notes LF;
final scan `%TEMP%\opencode\style-audit-after-s4.json` (FIRE2 candidate 1,
documented above; total candidate 413).

### 8.76. FIRE1 (SM-10)

The SM-10 batch audited every FIRE1 candidate from the fresh module scan
(1 candidate: r6 1; before summary candidate=432). No candidates were fixed;
1 remains as an explicitly documented exception below. Fixed categories: none.

Documented FIRE1 exception (exact line):

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Reference class/symbol name: `FIRE1.h:14` `class FIRE1 : public GAME_ENTITY` | 6 | `FIRE1` is kept as the module/domain identity name: the reference binary carries only the `FIRE1.dll` module identity and `CreateEntity` export (no class symbols, RTTI or debug names), while the project catalogue and analysis PDB use the `FIRE1` decorated method names from our annotations (`??_EFIRE1@@UAEPAXI@Z`, `?Init@FIRE1@@UAEHPAX@Z`, `?Realize@FIRE1@@UAEJ...`, `?ProcessMessage@FIRE1@@...`, `?Execute@FIRE1@@...` in `reccmp/annotations/FIRE1.cpp:32-41`; vtable `0x100060e8`, `class FIRE1 {}` at lines 62-63); renaming breaks catalogue/PDB/vtable matching; same class as 8.1 virtual/type identity names. |

No source changes were needed; `FIRE1.h` was not changed and is included only
by FIRE1 sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only FIRE1
was rebuilt and remeasured. No new original-engine bug was identified, no
source comments were added and scanner/tests were not changed. Verification:
FIRE1 accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target
FIRE1 --skip-build` parity `.text 0x49b2` bytes on both sides;
`update_html.py --include-exact FIRE1` regenerated the FIRE1 HTML/JSON pair and
`index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail; FIRE1 17/17 implemented, effective Accuracy/Progress 100.00%
(raw Accuracy 99.935002%; `FIRE1::ProcessMessage` raw 0.988950 is the two-store
`CVECTOR(1.0f, 1.0f, 1.0f)` spill-order compiler tie-break documented in
`notes/fire1.md` Residues), overall
4632/4632, 99.361729%; FIRE1 `datacmp` 0 variables / 0 issues, `verexp` empty,
`reccmp-vtable` 3/3 100%, `annotations_lint --strict` clean, pytest 177 passed,
`git diff --check` clean, EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s4.json` (FIRE1 candidate 1, documented
above; total candidate 413).

### 8.77. EXPLOSION_X (SM-10)

The SM-10 batch audited every EXPLOSION_X candidate from the fresh module scan
(1 candidate: r8 1; before summary candidate=432). The candidate was fixed; no
candidate exceptions remain. Fixed categories: rule 8 1.

Rule 8 fix: `EXPLOSION_X/EXPLOSION_X.h:14` adds
`EXPLOSION_X_SPARK_AXIS_COUNT 3`; `:63` declares
`dword out[EXPLOSION_X_SPARK_AXIS_COUNT]` in the union with the three-float
`angleX`/`angleY`/`angleZ` view; `g_spark.cpp:97` passes `out` as the camera
orientation to `UpdateCamera`; layout and type are preserved.

No other constants were needed; `EXPLOSION_X.h` is included only by EXPLOSION_X
sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only EXPLOSION_X was
rebuilt and remeasured. No new original-engine bug was identified, no source
comments were added and scanner/tests were not changed. Verification:
EXPLOSION_X accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py
--target EXPLOSION_X --skip-build` parity `.text 0x5682` bytes on both sides;
`update_html.py --include-exact` regenerated the EXPLOSION_X HTML/JSON pair and
`index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail; EXPLOSION_X 46/46 implemented, Accuracy/Progress 100.00%
(all rows exact), overall 4632/4632, 99.361729%; EXPLOSION_X `datacmp` 4
variables / 0 issues, `verexp` empty, `reccmp-vtable` 7/7 100%,
`annotations_lint --strict` clean, pytest 177 passed, `git diff --check` clean,
EOL C/C++ CRLF and docs/notes LF; final scan
`%TEMP%\opencode\style-audit-after-s4.json` (EXPLOSION_X candidate 0; total
candidate 413).

### 8.78. EXPLOSION (SM-10)

The SM-10 batch audited every EXPLOSION candidate from the fresh module scan
(1 candidate: r6 1; before summary candidate=432). The candidate was fixed; no
candidate exceptions remain. Fixed categories: rule 6 1.

Rule 6 fix: `EXPLOSION/EXPLOSION.h:16-20` renames the inline
`EXPLOSION_LENGTH` const-reference parameter `v` to `vector` (reads
`vector.z`/`vector.y`/`vector.x`); callers `EXPLOSION.cpp:121,123` stay
positional; the inlined helper and its unchanged packing/order are described in
`notes/explosion.md:98-108`; no symbol/ABI change.

No new constants were needed; `EXPLOSION.h` is included only by EXPLOSION
sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only EXPLOSION was
rebuilt and remeasured. No new original-engine bug was identified, no source
comments were added and scanner/tests were not changed. Verification: EXPLOSION
accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target EXPLOSION
--skip-build` parity `.text 0x46e2` bytes on both sides;
`update_html.py --include-exact` regenerated the EXPLOSION HTML/JSON pair and
`index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail; EXPLOSION 10/10 implemented, Accuracy/Progress 100.00% (all
rows exact), overall 4632/4632, 99.361729%; EXPLOSION `datacmp` 2 variables / 0
issues, `verexp` empty, `reccmp-vtable` 2/2 100%, `annotations_lint --strict`
clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and
docs/notes LF; final scan `%TEMP%\opencode\style-audit-after-s4.json` (EXPLOSION
candidate 0; total candidate 413).

### 8.79. BALLISTIC (SM-10)

The SM-10 batch audited every BALLISTIC candidate from the fresh module scan
(1 candidate: r8 1; before summary candidate=432). The candidate was fixed; no
candidate exceptions remain. Fixed categories: rule 8 1.

Rule 8 fix: `BALLISTIC/BALLISTIC.h:15` adds
`BALLISTIC_CLOUD_POSITION_AXIS_COUNT 3`; `:48` uses it in
`BALLISTIC_CLOUD_RECORD::pos`. `matrix[9]` at `:49` is the confirmed fixed 3x3
rotation matrix layout (`notes/BALLISTIC.md:126`; scanner likely_exempt
`geometry_format_api_array`) and is preserved unchanged; layout preserved.

No other constants were needed; `BALLISTIC.h` is included only by BALLISTIC
sources across `sd1_source/` (excluding BUILD/TOOLCHAIN); only BALLISTIC was
rebuilt and remeasured. No new original-engine bug was identified, no source
comments were added and scanner/tests were not changed. Verification: BALLISTIC
accepted+analysis rebuilt with `pwsh 7`; `build_debug_vc6.py --target BALLISTIC
--skip-build` parity `.text 0x5770` bytes on both sides;
`update_html.py --include-exact` regenerated the BALLISTIC HTML/JSON pair and
`index.html`; all 210 canonical target JSON reports retain identical
rows/names/matching/recomp/diffs apart from the pre-existing S-1 baseline drift
in sea/WaterTrail; BALLISTIC 24/24 implemented, Accuracy/Progress 100.00% (all
rows exact), overall 4632/4632, 99.361729%; BALLISTIC `datacmp` 2 variables / 0
issues, `verexp` empty, `reccmp-vtable` 4/4 100%, `annotations_lint --strict`
clean, pytest 177 passed, `git diff --check` clean, EOL C/C++ CRLF and
docs/notes LF; final scan `%TEMP%\opencode\style-audit-after-s4.json` (BALLISTIC
candidate 0; total candidate 413).

### 8.80. FIRE (B20 notes/style)

The B20 notes/style audit verified the current module scan for FIRE:
candidate=0, likely_exempt=14 (rule 6: 4, rule 8: 10), approved_exception=0.
All items are standard section 4 categories: loop counters `i`
(`FIRE.cpp:77,151,185,213`), local scratch `transformOut[3]` (`FIRE.cpp:142`),
`rand() - 0x3FFF` scaling offsets (`FIRE.cpp:180,191-201`) and the
`pad_158[0x10]` layout placeholder (`FIRE.h:31`). No source changes; per-module
triage is recorded in `notes/fire.md` ("Style-rule audit (FIRE)"). No new
original-engine bug was identified (#215 preserved).

### 8.81. Fire_Candle2 (B20 notes/style)

The B20 notes/style audit verified the current module scan for Fire_Candle2:
candidate=0, likely_exempt=7 (rule 6: 5, rule 8: 2), approved_exception=0.
Items are standard section 4 categories: coordinates `x`/`y`/`z` in
`MakeFireCandlePos` (`Fire_Candle2.cpp:7`) and layout placeholders
`pad0[0x0C]`/`pad1[0x0C]` (`Fire_Candle2.h:27,29`). No source changes;
per-module triage is recorded in `notes/fire_candle2.md` ("Style-rule audit
(Fire_Candle2)"). Existing original-engine bugs #115/#116 preserved.

### 8.82. FirePlace2 (B20 notes/style)

The B20 notes/style audit verified the current module scan for FirePlace2:
candidate=0, likely_exempt=3 (rule 8: 3), approved_exception=0. Items are
standard section 4 categories: local scratch `face[3]`
(`FIREPLACE2.cpp:150`) and layout placeholders `pad_158[4]`/`pad_182[2]`
(`FIREPLACE2.h:23,35`). No source changes; per-module triage is recorded in
`notes/fireplace2.md` ("Style-rule audit (FirePlace2)"). Existing
original-engine bugs #237/#238/#239 and the ProcessMessage unchecked `GetLight`
defect documented in `docs/original-engine-bugs.md` are preserved.

### 8.83. ADDRESS_MAKER (B14-m07 manual ledger)

The scanner reports `candidate=0` for `ADDRESS_MAKER` (`likely_exempt=9`,
`approved_exception=0`); there are no scanner candidate entries, but the
manual review B14-m07 found two unlisted source-shape forms in `Init`. They are
documented here as explicit reference-backed exceptions:

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Fixed table bound and pointer-to-integer comparison: `a_address_maker.cpp:8-9` `static char *g_addrTypes[]` (9 string pointers), `:72-79` `while ((long)typeName < (long)(g_addrTypes + 9))` | 1, 8 | Reference `ref/rea/ida/ADDRESS_MAKER/asm/10001100.asm` walks the same 9-pointer table in `.data` (`g_addrTypes` at `0x10007030`, 9 x 4 bytes = 36 bytes): `0x1000126e mov ebp, offset off_10007030` ... `0x100012ae cmp ebp, offset aVoid` (`aVoid`/end = `0x10007054 = 0x10007030 + 9*4`); `notes/address_maker.md:158` confirms the nine pointers match the reference elements and `datacmp` has `g_addrTypes` MATCH. The source preserves the reference loop bound/compare form with the table count literal `9` and integer comparison; `ADDRESS_MAKER::Init` (`0x10001100`) is 100.00%. A named `ADDRESS_MAKER_TYPE_COUNT 9`/typed bound cleanup is deferred to a future rebuild (B14-m07). |

No source changes were made; `ADDRESS_MAKER.h`/`a_address_maker.cpp` remain
as reconstructed.

### 8.84. FALL (B22-F-N1 ledger)

The scanner reports `candidate=0`, `likely_exempt=15`, `approved_exception=0`
for `FALL`; there was previously no §8 ledger entry. The local-array literal
extents noted by B22-F-N1 are recorded here:

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Local scratch arrays: `b_fall.cpp:79` `dword ids[256];` and `:196` `long targets[4];` in `FALL::Execute` | 8 (local scratch arrays) | `ids` receives the `BuildChainList` id array (`m_api->BuildChainList(m_id, &scanOut)`, copied with `scanOut.count * sizeof(dword)`) and `targets` holds the four `QueryCollision(..., 4, targets)` resource handles (`island`/`fort`/`model` + `-1` sentinel, `:199-217`), not persistent object layout/capacities. Reference `ref/rea/ida/FALL/asm/10001210.asm` `0x10001210 sub esp,558h` reserves the same frame; `notes/fall.md:120,182` records the 0x100-dword `ids[256]` array at the same offset against the reference `0x558` frame; `FALL::Execute` is 98.97% effective (pre-existing source-shape residue). Literal extents preserve the reference stack layout; naming constants is a deferred cleanup. |

No source changes were made.

### 8.85. CANCLOUDS (B18-m03 ledger)

The scanner reports `candidate=0` for `CANCLOUDS` (`likely_exempt=13`,
`approved_exception=0`); the manual review B18-m03 noted the two reverse-loop
literal bounds. Documented exception:

| Class / exact source lines | Rule(s) | Evidence/justification |
|---|---|---|
| Reverse-loop literal bound: `CANCLOUDS.cpp:61,173` `for (long i = 19; i >= 0; --i)` while `CANCLOUDS.h:14` defines `CANCLOUDS_PARTICLE_COUNT 20` | 8 | The loops cover the `m_particle[CANCLOUDS_PARTICLE_COUNT]` array; reference `ref/rea/ida/CANCLOUDS/asm/10001180.asm` (`Realize`) initializes `mov [esp+14h+var_4],14h` (`0x100011f6`) and loops with `dec/jnz` (`0x10001265-0x1000126d`), and `100013b0.asm` (`Execute`) uses `mov esi,14h` (`0x10001602`) with `sub ecx,30h; dec esi; jnz` (`0x10001790-0x10001793`), i.e. 20 reverse iterations equivalent to `19..0`. The literal `19` is the reference reverse-loop bound; replacing it with `CANCLOUDS_PARTICLE_COUNT - 1` is an equivalent constant expression deferred to a future rebuild (B18-m03). |

No source changes were made.

## 9. Audit closure

The AGENTS.md rules 1-8 audit is closed for the 748 files / 106 modules under
`sd1_source/` (excluding BUILD/TOOLCHAIN). The final scan is
`%TEMP%\opencode\style-audit-final.json`:

| state | total findings | candidate | likely_exempt | approved_exception |
|---|---:|---:|---:|---:|
| start baseline | 5950 | 2769 | 3148 | 33 |
| after stage-1 scanner noise filters | 5950 | 1624 | 4293 | 33 |
| final | 4733 | 413 | 4287 | 33 |

Stage-1 filtering reclassified 1145 candidate findings as `likely_exempt`
without source changes. The final candidate count is 413: 2356 fewer than the
2769 baseline candidates (1145 reclassified + 1211 resolved by the audit
batches). The 33 `approved_exception` rows are the unchanged rule-4 inline-asm
allowlist.

### 9.1. Final counts by rule

| Rule | Description | Start candidates | Final candidates | Final likely_exempt | Final approved | Final total |
|---:|---|---:|---:|---:|---:|---:|
| 1 | raw pointer arithmetic | 133 | 2 | 0 | 0 | 2 |
| 2 | dummy variables / artificial volatility | 21 | 3 | 0 | 0 | 3 |
| 3 | cast chains | 43 | 1 | 0 | 0 | 1 |
| 4 | inline assembly / intrinsics | 0 | 0 | 0 | 33 | 33 |
| 5 | goto / labels | 52 | 36 | 332 | 0 | 368 |
| 6 | semantic names | 1824 | 270 | 2625 | 0 | 2895 |
| 7 | array byte-walking / byte offsets | 116 | 7 | 0 | 0 | 7 |
| 8 | magic numbers / capacity constants | 580 | 94 | 1330 | 0 | 1424 |

### 9.2. Final candidates by scanner category

| Category | Candidate | Final total |
|---|---:|---:|
| `numbered_name` | 134 | 134 |
| `single_letter_name` | 96 | 96 |
| `sizeof_array_division` | 52 | 52 |
| `placeholder_name` | 38 | 38 |
| `literal_array_extent` | 36 | 36 |
| `goto_non_cleanup` | 22 | 22 |
| `label_general` | 14 | 14 |
| `literal_memory_size` | 4 | 4 |
| `indexed_numeric_stride` | 3 | 3 |
| `dummy_name` | 2 | 2 |
| `byte_pointer_arithmetic` | 2 | 2 |
| `byte_array_arithmetic` | 2 | 2 |
| `placeholder_type_name` | 2 | 2 |
| `array_byte_offset_arithmetic` | 2 | 2 |
| `define_not_upper_snake` | 1 | 1 |
| `do_while_zero` | 1 | 1 |
| `stacked_c_cast` | 1 | 1 |
| `literal_loop_bound_array_extent` | 1 | 1 |

### 9.3. Batch summary

The table records the resolved/fixed findings (not source-edit counts),
remaining documented exceptions, and new decimal named constants. The 413
candidate exceptions are distributed across 48 modules; 58 modules have zero
candidates (56 keep only `likely_exempt`/`approved_exception` findings and
`MODEL`, `Marker` have no findings). Every remaining candidate is documented
in sections 8.1-8.85 with module, rule, current file:line and evidence; the
automated ledger cross-check reports 413/413 covered and 0 undocumented.
Sections 8.80-8.82 and 8.83-8.85 record B20/B14/B22/B18 manual style-ledger
entries whose scanner status is `candidate=0`/`likely_exempt`.

| Batch | Scope | Fixed/resolved | Documented exceptions | New decimal constants |
|---|---|---:|---:|---:|
| B2.1 | COMMON_H | 64 | 62 | 6 |
| B2.2 | shared extern arrays / definitions | 236 findings (124 extern lines + 122 definitions) | 5 shared `unk_*` exceptions (likely_exempt) | 62 |
| L-ENGINE | ENGINE | 156 | 96 | 14 |
| L-MAP | MAP | 83 | 20 | 7 |
| L-STATUS | STATUS | 11 | 63 | 4 |
| L-CORE | CORE | 72 | 26 | 2 |
| L-nsea | nsea | 45 | 17 | 1 |
| L-TOOLS_TACTIC | TOOLS_TACTIC | 43 | 0 | 1 |
| L-TOWN | TOWN | 14 | 4 | 0 |
| L-NAVIGATOR | NAVIGATOR | 47 | 9 | 6 |
| L-MENU | MENU | 11 | 1 | 0 |
| M-1 | SHIP, INTRODUCTION, INTRODUCTION_NEW, land_sector | 54 | 10 | 2 |
| M-2 | VideoCamera, TOOLS_SHIPEDITOR, CHARACTER_EDITOR | 49 | 26 | 3 |
| M-3 | RANSACK, Boarding, tacticlogic | 38 | 11 | 1 |
| M-4 | TARGET, DAMAGE, SAIL, cam_twn | 50 | 18 | 10 |
| S-1 | 11 modules (SM-01, SM-02) | 89 | 15 | 11 |
| S-2 | 10 modules (SM-03, SM-04) | 81 (78 fixed + 3 reclassified cleanup) | 9 | 6 |
| S-3 | 12 modules (SM-05, SM-06) | 36 | 14 | 6 |
| S-4 | 22 modules (SM-07..SM-10) | 19 (18 fixed + 1 layout placeholder to likely_exempt) | 12 | 10 |

Totals: 1198 fixed/resolved findings (plus 13 incidental shared-use findings
removed in B2.1 = 1211 overall candidate reduction), 413 candidate exceptions
(plus the 5 shared B2.2 exceptions that remain `likely_exempt`), and 152 new
decimal named capacity/count/size/stride/layout constants. Rule-6 name fixes
account for 492 resolved findings across the batches (renames and parameter
removals; not a unique-identifier count). Source changes touch 311 C/C++ files
in 101 module directories (COMMON_H plus 100 target modules); all 105 targets
were verified in the final state, and batches that changed shared headers
rebuilt all 105 targets.

### 9.4. Verified final state

- 210 canonical reports (105 x `<T>.json` + `<T>_full.json`) compared with
  `%TEMP%\opencode\baseline-style-audit`: 0 semantic row/address/name/matching/
  recomp/effective/stub diffs; overall 4632/4632 implemented, Accuracy/Progress
  99.361729%; ENGINE 545/545.
- Only allowed non-source report differences remain: `sea.json`/`sea_full.json`
  51 instruction-label source-line annotations per file shifted by the S-1
  formatting hook (mostly +4, one +2), and `WaterTrail.json`/`WaterTrail_full.json`
  one BuildStrip token `g_indices[0].i2 (OFFSET)` -> `g_indices[0].index2
  (OFFSET)`; embedded `source` snippets differ only where audit refactors
  changed source text.
- `build_debug_vc6.py --skip-build`: 105/105 `.text` parity; `datacmp`: 104/105
  clean (0 issues) and CORE 1 pre-existing `g_eventNames` issue; `verexp`:
  105/105 empty; `annotations_lint.py --strict`: clean; pytest: 177 passed;
  `git diff --check`: clean; `reports/reccmp/index.html` lists 105 rows / 210
  links and its values match the canonical reports.
- EOL state: all 311 audit-touched C/C++ files are CRLF and the edited
  `docs/style-rules-audit.md` / `notes/nsea.md` are LF. Pre-existing LF-only
  C/C++ files were left untouched.

Per-module evidence and exception details remain in sections 8.1-8.85 and the
`notes/<module>.md` style-audit sections; report comparison artifacts are
`%TEMP%\opencode\style-audit-final.json` and
`%TEMP%\opencode\style-rules-audit-final-report.md`.

## 10. R-013 remediation ledger (`docs/decompilation-review.md` §6.4/§7)

This ledger closes the style-audit portion of R-013 (docs-only pass; no source,
report, notes or generator edits). Every item is either registered as an
explicit reference-backed exception in its module §8 section (with file:line
and `ref/` evidence), corrected as stale text, or marked as already resolved
with current evidence.

| Review item | Module(s) | Disposition in this document | Evidence/action |
|---|---|---|---|
| B01 F6 | ENGINE | documented exception §8.3 | `g01_entry.cpp:78` float-typed zero store; `417C80.asm` `0x417d74` plain dword zero; register-allocation quirk (`notes/ENGINE.md:2872-2878`). |
| B01 F7 | ENGINE | documented exception §8.3 | `g07_parse.cpp:33-41` packed-BSP byte-offset/word-cursor helpers; row regression evidence `notes/ENGINE.md:3934-3935`; `GEOMETRY::LoadGeometry` 100.00%. |
| B13-21 | ACTION_EDITOR | documented exception §8.47 | `ACTION_EDITOR.cpp:708-712` `m_buffer + 6`; ref `100032D0.asm` `0x10003408`/`0x10003415` (`this+0x63E = m_buffer+6`). |
| B13-22 | ACTION_EDITOR | resolved (not a style-rule exception) | `tools/reccmp/add_source.py` now searches module files before the owner-filename fallback; regenerated `reports/reccmp/ACTION_EDITOR.json` / `ACTION_EDITOR_full.json` sources name `sd1_source/ACTION_EDITOR/action_quest.cpp:123-147`. |
| B14-m07 | ADDRESS_MAKER | documented exception §8.83 | `a_address_maker.cpp:8-9,72-79` 9-entry table/pointer-to-long bound; ref `10001100.asm` `0x1000126e`/`0x100012ae`; row 100.00%. |
| B14-N02 | ADDRESS_MAKER / DIALOG_EDITOR | partial (ADDRESS_MAKER section added §8.83; DIALOG_EDITOR remains candidate=0 without section) | DIALOG_EDITOR has `candidate=0`; §9.4 wording covers sectionless zero-candidate modules. |
| CANNON-05 | CANNON | resolved in current notes; style-audit aligned | `notes/cannon.md:5,32-43` now reports 32 variables/0 issues, 70/145/32/207/5 catalogue counts, 81 blind CRT/library procedures and gap 3 (0 non-padding); §8.46 already verifies 70/70, 98.91%, 32/0. The stale bug-log line ref `#169` in `docs/original-engine-bugs.md:2289` now points to the current header line `CANNON.h:171` (`m_weaponTypes[CANNON_WEAPON_TYPE_COUNT]`; line 204 predated the `CANNON_ENTITY` removal). Not a style-rule item. |
| CANNON-06 | CANNON | documented exceptions §8.46 | `d_actions.cpp:441` `ammoIndex` dead-store (`10003E20.asm` `0x10003ea2`); `d_actions.cpp:60-73` local-helper labels; `c_cannon.cpp:148,263` `#pragma optimize` (`notes/cannon.md:56-62,400-403`). |
| SAIL-04 | SAIL | documented exceptions §8.23 | `a_sail.cpp:27-33` literal `6` vs `PLAYER_SLOT_CAPACITY` (ref `10001250.asm` `mov ebx,6`) and `:315,350,371,454,775,797` `bitCount = 32` (ref `10002A70.asm` `mov edi,20h`); reference-shape literals, rows 100.00%. Cosmetic constant aliases deferred to a future rebuild. |
| B05-F07 | CAMERA_FOLLOW | documented directive §8.31 | `c_move.cpp:13-15` `#pragma inline_depth(0)`; ref `100046C0.asm` `0x10004b77 call sub_10005260` and `notes/camera_follow.md:84-86`. Parameter line refs in §8.31 updated to `c_move.cpp:6,11`. |
| B05-F02 | TOWN | corrected stale lines in §8.9 | Updated `trade.cpp` line refs to current `:379,380,381-383,566-567,574,803` (also `:379,803` and `:566,574` in the explanatory paragraph); current `notes/town.md` already uses `:803`/`:379`. |
| B08-Boarding-m1 | Boarding | documented directives §8.19 | `b_actor.cpp:105,157` (`StartAction` 0x10001280 100%), `g_idf.cpp:176,191` (`FindName` 0x100059A0 residue); `notes/boarding.md:153-156` now points to §8.19 (notes synced). |
| B08-SQUAD_CONTROL-m1 | SQUAD_CONTROL | documented exception §8.34 | `a_helpers.cpp:21,32,56-57` write-only `spilledLength`/dead branch; ref `100032B0.asm` `0x100032f1`,`0x10003338`; unreachable dead path kept for reference shape (C4700 accepted). |
| B08-Boarding-N1 / B16-N2 | Boarding/XWINDOWS/WSPOPUP/WS_BUTTON | Boarding already §8.19; gotos recorded §8.26/§8.50/§8.69 | `c_list.cpp:456,538,588`, `d_manager.cpp:98,105`, `WS_BUTTON.cpp:324,353,373,377`, `d_idf.cpp:62,67,77` are single forward cleanup/shared-exit gotos, scanner `goto_cleanup` `likely_exempt`. |
| B09-m2 | NAVIGATOR | documented exception §8.10 | `h_mapui.cpp:501,505` `links_done` and `:1025,1039,1046,1063,1070,1077` `found`; ref `10008260.asm`/`100089D0.asm` shared forward exits; both rows 100.00%. |
| B15-m02 | ABORDAGE_LOADER | already documented §8.42; rule list completed | Existing `d_path.cpp:9-59` row now marked rules 2,5 (write-only `spilledLength` + reference dead branch, `10003190.asm`). |
| B23-m03 | FORT_CANNON | documented exception §8.54 | `c_path.cpp:12-62` `spilledLength`/dead branch + `goto found`/`fail`; ref `10002E50.asm` `0x10002ed4-0x10002ede`; `FindMarker` 100.00%. |
| B16-m3 | XWINDOWS, WS_BACKGROUND, WS_BUTTON, WS_EDITSTRING, WSPOPUP | documented exceptions §8.26/§8.27/§8.50/§8.60/§8.69 | `WS_EDITSTRING.cpp:136,294` `visibleText[0x200]`; `size[2]` API pair locals (`b_background.cpp:246`, `c_list.cpp:44,314`, `WS_BACKGROUND.cpp:259`, `e_wspopup.cpp:84`); opaque offset fields `WS_BUTTON.h:34,41,47,53`, `XWINDOWS.h:71,108`, `WS_EDITSTRING.h:37`. |
| B17-m03 | WS_SLIDER | documented exception §8.67 | `WS_SLIDER.cpp:291` `char text[0x100]` plus preserved bug #56 at `:340-344`; ref `100019C0.asm` `sub esp,114h`, `0x10001b7a-0x10001ba5`. |
| B17-m04 | WS_HMENU | documented exception §8.68 | `WS_HMENU.h:54,59,64` `m_pad2`/`m_21D0`/`m_21F4`; ref `10001200.asm` `0x10001280`/`0x10001292`; opaque offset/padding layout placeholders. |
| B19-20 | FANTOMS, l_flare, SHADER, SKIP_TIME | documented exceptions §8.45/§8.48/§8.72; SKIP_TIME already §8.61 | FANTOMS local buffers + `c_ship.cpp:60` `0x20` (`100036F0.asm` `cmp ebx,20h`), `d_data.cpp:108,158` `name[0x40]`; l_flare `L_FLARE.cpp:38` `textureName[256]` (`10001190.asm` `sub esp,100h`); SHADER `g_interface[0xE4]` (`100011C0.asm` `mov ecx,39h; rep movsd`) and `pad_180[0x0C]` (`m_api` at `+0x18C`); SKIP_TIME `unk_*` gaps already §8.61. |
| B18-m03 | CANCLOUDS | documented exception §8.85 | `CANCLOUDS.cpp:61,173` literal `19` reverse loops; ref `10001180.asm` `0x100011f6`/`0x10001265` and `100013b0.asm` `0x10001602`/`0x10001790` show 20-iteration reverse loops. |
| B20-m07 | FOUNTAIN | already resolved (current source + §8.56) | `FOUNTAIN.h:24-38` now defines decimal `FOUNTAIN_MATRIX_ELEMENT_COUNT`/splash/fan/center/atlas constants; `FOUNTAIN.h:145` `m_matrix[FOUNTAIN_MATRIX_ELEMENT_COUNT]`; `b_mesh.cpp` uses the named constants (`FOUNTAIN` 23/23, 100.00%); §8.56 documents the cleanup. |
| B22-F-N1 | FALL | new ledger section §8.84 | `b_fall.cpp:79` `dword ids[256]`, `:196` `long targets[4]`; ref `10001210.asm` `sub esp,558h`, `notes/fall.md:120,182`; local scratch arrays. |
| B07-F10 | RANSACK, TARGET | documented exceptions §8.18/§8.21 | `RANSACK/d_path.cpp:21,32,56` + `goto` sites and `TARGET/b_path.cpp:18,29,53` + `goto` sites; ref `1000BA60.asm`/`10001450.asm` dead tests/shared forward exits; both 100.00%. |
| `#pragma optimize` in FORT_CANNON/WSPOPUP/DEMOLOGIC/SEA/WS_* | SEA (others absent) | documented directive §8.25; absent modules verified | Current source grep finds no `#pragma optimize` in `FORT_CANNON`, `WSPOPUP`, `DEMOLOGIC`, `WS_*` or `XWINDOWS` (no `#pragma` directives in those module sources); `sea/SEA.cpp:532,964` has the two scoped pragmas, now recorded §8.25 with `100015C0.asm` EBP frame/`rdtsc` evidence. `notes/sea.md:153-158` now points to §8.25 (notes synced). |

R-013 follow-up (STYLE-REPORT-SYNC) is complete: B13-22 is resolved by the
`tools/reccmp/add_source.py` module-source priority and the regenerated
`ACTION_EDITOR` reports (`action_quest.cpp:123-147`); the notes cross-references
(`notes/boarding.md:153-156`, `notes/sea.md:153-158`) are synced; `#169` now
points to `CANNON.h:171`. The original style pass was documentation-only and
changed no source, report, notes or catalogue files; style scanner
behavior/counts are unchanged.

## 11. Develop cleanup status (2027-01-02)

This section is the current develop state; the per-module exception ledgers in
§8–§10 remain historical reconstruction evidence.

Resolved in develop:
- Rule-4 inline-assembly exceptions: all 33 `__asm` blocks (CORE action decode rotate, ENGINE timing/render/light/blend/conversion/debug-break, VideoCamera AVI and FPU reset, WaterTrail breakpoint, all seven font-module `BlendSurfaces` loops, MENU TGA conversion and four dead `rdtsc` stores) were replaced with C/C++ helpers in `COMMON_H/` (`pixel_convert.h`, `pixel_blend.h`, `font_blend.h`, `byte_ops.h`, `math_utils.h`, `float_control.h`, `timing.h`, `debug_break.h`). Behavior-preservation tests live in `test/behavior/` and `test/unit/test_r016_helpers.cpp`; no inline assembly or compiler intrinsics remain in `sd1_source/` outside `TOOLCHAIN/`.
- Bug #56 fixed with bounded `CopyMessageText`/`ClampMessageTextLength`
  (`COMMON_H/message_text.h`) in `WS_PROGRESS`, `WS_SLIDER`, `WS_HMENU`,
  `WS_VCHECK` and `WS_VRADIO` `SET_TEXT`/`SET_STRING` handlers, including
  negative-length handling; covered by `test/unit` and `test/integration`.
- Bug #509 fixed: `WS_SLIDER::SetValue` now has an explicit `return 0`.
- ENGINE reconstruction artifacts removed: `ENGINE_3D_RENDERER`/
  `ENGINE_RENDER_DEVICE` merged into `ENGINE`, `CollisionQueryWorkspace`
  folded into `CollisionQueryState` (unions removed), `ENGINE_ERROR_STRING`
  replaced by trace-buffer helpers, `GeometryObject` replaced by
  `ENGINE_ENTITY`, and API mirrors aligned with `COMMON_H`. Raw-word view
  unions in `ENGINE_ENTITY`/`ENGINE_LAYER_NODE` remain as the indexed field
  contract, guarded by compile-time size checks and
  `test/unit/test_engine_layout.cpp`.
- Mechanical cleanup: all `#pragma optimize`/`inline_depth`/`auto_inline`
  directives removed; explicit `goto reload`/`restart`/`subdivide`/`send`
  chains rewritten with equivalent control flow; deferred literals, helper
  labels, buffer capacities and opaque field names updated (SAIL, CANNON,
  ADDRESS_MAKER, FALL, CANCLOUDS, ACTION_EDITOR, FANTOMS, l_flare, SHADER,
  XWINDOWS/WS_* headers, SKIP_TIME layout constants). The intentional MAP
  `StartNewSector` `roll`/`rand()` block is kept verbatim to preserve the
  random stream.
- SKIP_TIME opaque world-data layout gaps removed: the internal-only
  `SKIP_TIME_WORLD_DATA` no longer carries the four unaccessed `unk_*` gap
  arrays; its compact layout is covered by `test/unit/test_skip_time_layout.cpp`
  and `test/behavior/test_skip_time_world.cpp`, and SKIP_TIME was rebuilt.

Remaining documented exceptions:
- virtual-slot names (`f2`, `v8`, `v9`) retained for ABI/vtable identity;
- opaque layout placeholders in a few unrelated `WS_*`/`Smoke`/`TOOLS_SHIPEDITOR`
  fields;
- `CORE/d_player.cpp` shared `goto check` and standard cleanup gotos;
- original-engine bugs in `docs/original-engine-bugs.md` remain preserved
  except #56 and #509;
- `notes/` and earlier batch reports are historical reconstruction records;
- `docs/approved-exceptions.md` lists the exceptions and retained source shapes
  the user explicitly approved during the develop cleanup.
