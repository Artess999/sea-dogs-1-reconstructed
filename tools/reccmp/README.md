# reccmp integration

reccmp (<https://github.com/isledecomp/reccmp>) is the working surface of the
reconstruction: it disassembles a function from the original DLL and from our
build, diffs them instruction by instruction and reports an accuracy percentage,
with a searchable HTML report.

The workflow is three things: **annotations**, **a debug build**, **reccmp**.
Nothing else is in the loop. The IDA/Ghidra dumps and the old function gate are
not used here; reccmp reads the binaries directly.

> **Status: ACTIVE MANUAL (2026-12-06).** Current behaviour only. Per-round
> journals and dated A/B measurements are in git history; the current ledger
> and residues are in [`docs/INDEX.md`](../../docs/INDEX.md) and
> [`plan.md`](../../plan.md).

## What reccmp needs

Per its own instructions (`README.md`, `docs/annotations.md`), reccmp takes an
original binary, a recompiled binary, the recompiled PDB and source annotations.
It has no use for external analysis dumps: the optional Ghidra tooling imports
names *into* Ghidra, in the other direction.

| Piece | Where it comes from |
| --- | --- |
| original DLL | `ref/Modules` (`reccmp-user.yml`, local) |
| rebuilt DLL + **PDB** | `tools/reccmp/build_debug.py` → `k3_source/BUILD/reccmp/<Module>/` |
| original-side names | committed `reccmp/annotations/<Module>.cpp` |
| project config | committed `reccmp-project.yml`; local `reccmp-build.yml` |

reccmp cannot invent original-side names. The original DLLs carry almost no
symbols, and reccmp only compares what an annotation or its own heuristics name.
That is why the catalogue, not the runner, is the artifact to maintain.

## Setup

```powershell
.\tools\reccmp\setup.ps1                 # default -ReccmpRoot D:\reccmp
```

The script creates `.venv-reccmp` (git-ignored) and installs the local checkout
editable, so `reccmp-reccmp.exe` and `reccmp-cvdump.exe` live in
`.venv-reccmp\Scripts\`. It also installs `cydifflib` when a wheel is available:
reccmp's `difflib.py` imports its `SequenceMatcher` automatically, which speeds
up the instruction diffs (the numbers are identical either way; without the
package the builtin `difflib` is used).

## The analysis build

```powershell
python tools\reccmp\build_debug.py --module touch
python tools\reccmp\build_debug.py --module touch --module GEOMETRY
```

It replays the cached `<Project>\Release\link.rsp` with `/DEBUG`; it does not
recompile and does not touch the accepted DLL. `/DEBUG` makes VC7.1's linker turn
`/OPT:REF` and `/OPT:ICF` off, so both are passed back explicitly (`touch`:
65536 B either way; without them 94208 B). The debug directory is placed inside
`.rdata`, which moves its tail by 0x20: the result is instruction-identical, not
byte-identical.

Data annotations keep the **original's** addresses: `.rdata` blocks before the
debug directory are unshifted, those after it are `+0x20` in our PDB (e.g.
`__newctype` `0x10008c20` on both sides; `__rtc_*` `0x100094f8..0x10009504`
against `0x10009518..0x10009524`). `datacmp` matches by name, so both spellings
are valid; the shift is block-dependent, not section-wide.

Build the module normally first; the script needs the `.obj` files and
`link.rsp` from that build.

> **WARNING - `net`: sync the E: mirror objects before the analysis relink.**
> `net` is built from the E: source mirror by
> `tools/recon/build_net_e.ps1` (`e:\drive_v2`, because the reference records
> `e:\drive_v2\...` source paths). The wrapper deliberately copies back only
> the DLL/map/PDB, so `build_debug.py --module net` would relink the **stale**
> objects in `d:\work\k3\drive_v2\NET\Release` and reccmp would report the
> previous image - a real source change can show **0 diffs**. Refresh the
> objects first (or relink on E:):
>
> ```powershell
> Copy-Item e:\drive_v2\net\Release\*.obj    d:\work\k3\drive_v2\NET\Release\ -Force
> Copy-Item e:\drive_v2\net\Release\link.rsp d:\work\k3\drive_v2\NET\Release\ -Force
> python tools\reccmp\build_debug.py --module net
> ```

**A full-tree build needs the header variants.**
`k3_source\tools\build_all.ps1 -All` without `-HeaderVariantDir
tools/recon/header_variants -HeaderVariantMap
tools/recon/header_variants/variants.json` fails on `DIALOG` (`C2084`:
`attributes.h` already defines `SetValue`/`SetAttribute`, which `dialog.cpp`
defines again) and `SEA_CAMERAS` (the same for `entity.h` and
`DeckCamera.cpp`). With the switches both build.

Two modules need a variant **even on their own**, not only in a full-tree build:
`battle_interface` maps `attributes.h` to `attributes_exact_layout.h` (without
it `ATTRIBUTES::SetValue`/`CreateNewAttribute` regress on assert line numbers),
and `ENGINE` maps it to `attributes_engine.h` (the DMC header: `dword
GetLen(dword dwLen, dword dwAlign = 8)` declared inline and defined out of line
in `Core.cpp`, and `DATA::Add` as the string append). The mapping for every
module is in `tools/recon/header_variants/variants.json`.

**Debug-only modules.** `build_debug.py` hard-codes `Release|Win32`, picks the
Release intermediate directory, redirects `/PDB` and appends `/OPT:REF` /
`/OPT:ICF`; a module that exists only as a Debug build cannot use it.
`SEA_OPERATOR` is the current case: build it with `k3_source\tools\build_all.ps1
-Project SEA_OPERATOR -Configuration 'Debug|Win32' -Map -PdbPathMap
tools/recon/ref_pdb_paths.json` plus the header-variant switches, then replay
`Debug\link.rsp` redirecting only `/OUT`, `/MAP` and `/IMPLIB` and leaving
`/PDB` at the canonical path. The result is instruction-identical: `.text`
151552 B, equal to ref and to the accepted DLL. The same technique applies to
any future Debug-only target; adding a `--configuration` mode to
`build_debug.py` would remove the manual step.

**Data sources (`data-sources`).** A target in `reccmp-project.yml` may carry a
`data-sources:` list of CSV files (`address,name,symbol`) that name entities in
the **original** image without an annotation marker. Use it for a symbol that is
a public entry *inside* a larger `LIBRARY` parent: marking such an entry cuts the
parent's size and makes it compare worse. `SEA_OPERATOR` is the current user
(`reccmp/data/SEA_OPERATOR.csv`: `_cos`/`_sin`/`_sqrt` inside
`_CIcos`/`_CIsin`/`_CIsqrt`). The entry is **manual**: `reccmp-project.yml` is
committed and edited by hand (the old bootstrap generator is gone), so keep the
`data-sources` list when the target's section is changed.

**Modules whose accepted `link.rsp` already carries `/DEBUG`.** `WorldMap` is
one: an unconditional `/OPT:REF` / `/OPT:ICF` append would strip ~50 KB of
COMDATs and most gate addresses would stop matching. `build_debug.py` appends
those switches **only when it had to add `/DEBUG` itself** (the release-link
case, where the linker had them on by default); when the accepted response file
already has `/DEBUG`, the original ran with the no-ref/no-icf defaults and
nothing is appended. If a module slips through anyway, replay the accepted
`link.rsp` with only `/OUT`, `/PDB`, `/IMPLIB` and `/MAP` redirected. Verify
identity the same way: accepted and analysis DLLs must have equal
`.text`/`.data`/`.reloc` sizes, with only `.rdata` differing by the `+0x20`
debug directory.

## The 2019 fan-patch images

The four 2019 targets (`SOUNDSERVICE`, `LOCATION`, `XINTERFACE`, `ENGINE`) are
compared against the fan-patch images first (decision 8), and those images have
a legal but degenerate import table: every `IMAGE_IMPORT_DESCRIPTOR` has
`OriginalFirstThunk` = 0, so the IAT doubles as the lookup table. reccmp's PE
reader follows the zero ILT into the image base and raises
`InvalidVirtualAddressError`, so **`--target` cannot run on the unmodified
files** (SOUNDSERVICE 2/2 descriptors, LOCATION 2/2, XINTERFACE 4/4,
ENGINE 7/7). `reccmp-user.yml`/`reccmp-project.yml` stay untouched.

Repair a copy deterministically, never the file under `ref/`:

```powershell
python tools\reccmp\repair_fanpatch.py ref\Modules\SOUNDSERVICE.DLL `
    k3_source\BUILD\reccmp\SOUNDSERVICE\ref\SOUNDSERVICE.DLL --zero-exports
```

It writes ILT := FirstThunk for every descriptor and, with `--zero-exports`,
zeroes the export data-directory entry (SOUNDSERVICE needs that too: its export
table is laid out functions-then-ordinals, which the export reader mis-walks;
every function is annotated, so export auto-matching is not used). Nothing else
changes - `.text`/`.data`/`.reloc` stay byte-identical and `.rdata` differs only
in the ILT dwords (9 bytes for SOUNDSERVICE, sha256
`fe88db33...d039cb2b`; 11 bytes for XINTERFACE together with the retained
`FirstThunk` dwords of its 4/4 descriptors, sha256
`3475b28fb926c36a369dfc1875f296927f33abcb546a37f5942875f9187ceb87`). The
repaired file must keep the module's own name,
because `--paths` derives the target id from the stem. Then:

```powershell
.\venv-reccmp\Scripts\reccmp-reccmp.exe --paths `
    k3_source\BUILD\reccmp\SOUNDSERVICE\ref\SOUNDSERVICE.DLL `
    k3_source\BUILD\reccmp\SOUNDSERVICE\SoundService.dll `
    k3_source\BUILD\reccmp\SOUNDSERVICE\SoundService.pdb reccmp\annotations --nolib
```

and the same four paths for `reccmp-datacmp`. The repaired image lives under the
git-ignored `BUILD/` tree, so the script (plus the recorded hash) is what makes
the result reproducible from a clean checkout.

## The catalogue

`reccmp/annotations/<Module>.cpp` is **not compiled** and is in no `.vcproj`, so
`__LINE__`/`_FL` are untouched. Markers are nameref: the name follows the marker
in a comment. This is reccmp's annotation format, kept outside the compiled
sources.

```cpp
// FUNCTION: touch 0x10001000 SYMBOL
// _DMAInterface

// FUNCTION: touch 0x100071f0
// _abstract_cw                     // static function: matched by name

// LIBRARY: touch 0x10001030 SYMBOL
// ??3@YAXPAXPADK@Z                 // compiler runtime: excluded by --nolib

// STUB: touch 0x1000398a SYMBOL
// sub_1000398A                     // no symbol in our build; not compared

// GLOBAL: GEOMETRY 0x10091640
// poly

// VTABLE: GEOMETRY 0x1000b170
class GEOMETRY {};
```

Rules:

* `FUNCTION`/`LIBRARY`/`STUB` are matched by symbol when `SYMBOL` is given, and
  by source-level name otherwise. Statics are normal here: reccmp's PDB reader
  creates entities from `S_LPROC32`/`S_GPROC32`, not only from `PUBLICS`.
* `GLOBAL` is matched by name against the PDB (module globals and function-scope
  statics). A typed offset such as `poly[0].v+4` then renders identically on both
  sides because the recompiled entity supplies the type.
* `STRING`/`VTABLE` are matched by text/class name.
* **A name recovered from a ref `call` operand must also pass the class-identity
  check** before it is trusted: a destructor stores its class's vtable
  (`mov [object], <vtable>`) and that vtable's slot 0 points back at the
  destructor. The call-operand method alone propagates errors when the *caller*
  pairs are crossed. For any `??1`/`??_G`, resolve the class from the vtable
  store and the slot-0 back-reference, not from the caller.
* **Identical tiny bodies are never paired by order.** One- to three-byte
  stubs (`33 C0 C3`, `32 C0 C3`, `C3`, `8B 01 FF 60 04`) recur dozens of times
  per module; matching them by first-fit/reverse order permutes whole clusters.
  The vtable slot is the only identity. When a class's own vtable reveals an
  unexpected slot (CINODE has an extra vcall thunk at index 2, shifting 36
  derived tables), record it as a source-layout gap rather than papering over
  the names.
* `--nolib` excludes `LIBRARY`; `STUB` is excluded from the comparison.
* **Every real reference function gets a marker, whether or not our build has a
  counterpart.** An unmatched `FUNCTION` marker is **debt** to reconstruct, not
  a reason to omit the marker: it shows as an unimplemented row and lowers
  Implemented/Progress, which is the honest reading. Data slots, import thunks
  and ICF aliases are still not marked - the slot is not a distinct function.

Markers are added by hand as functions and data are implemented.

## Source annotations (from reccmp's recommendations)

reccmp's `docs/recommendations.md` suggests marking class size, member offsets
and vtable slots in the source. Where that information lives matters here:

* **The catalogue is the natural place for the documentation.**
  `reccmp/annotations/<Module>.cpp` is not compiled and is in no `.vcproj`, so
  adding `// SIZE 0xNN`, member-offset comments or a `// vtable+0x18` slot list
  there shifts nothing. Put the size next to the `VTABLE` marker (or in the
  header block) and the slot list beside it.
* **In compiled headers/sources only trailing comments are safe.** This
  project's `_FL`/`Assert` strings depend on physical line numbers, so a
  standalone comment line inserted above code is forbidden; `class X { // SIZE`
  and `member; // 0x08` on existing lines are fine.
* **A `static_assert` needs a separate, non-shipped TU.** A `sizecheck.cpp`
  compiled by the toolchain but never linked into a target catches header drift
  without touching a binary; the annotation file itself cannot be used for it
  because it is not compiled.
* **Measure before changing types.** The `undefined`/`undefined2`/`undefined4`
  alias practice changes types; adopt it only where reccmp shows the match
  improves.
* VTABLE annotations and slot verification are already covered by the
  catalogue and the R6 `reccmp-vtable` sweep.

## Catalogue review (mandatory)

Work on a module is done by an **executor subagent**; the orchestrator (the main
session) writes the brief, dispatches the reviewer, commits and journals. After
the catalogue for a module is written or changed and the module reports 100.00%,
the orchestrator dispatches a **fresh reviewer subagent** to audit it before the
commit. The author does not review their own markers. The reviewer is read-only
and returns a severity-ranked report (blocker/major/minor/nit); a module is not
closed while a blocker/major is open. The executor fixes the findings and the
review is repeated. Re-run the review after any later marker change.

The reviewer checks:

1. every original non-library function is covered, and every unmatched entity is
   `LIBRARY` or a documented interior label of a library function;
2. names match the PDB (`SYMBOL` = decorated name, name markers =
   `S_LPROC32`/`S_GPROC32` source name), with no invented `sub_`/`$$$` names;
3. type is right: third-party `LIBRARY`, ours `FUNCTION`, unimplemented `STUB`;
4. no marker on an interior label/tail (the parent must still compare at 100%
   with `--nolib` off);
5. data markers exist where the diff needs them, typed offsets resolve on both
   sides, no duplicate addresses;
6. `Accuracy`/`Progress` 100.00% with `--nolib`, `datacmp` clean, and the numbers
   match the README/commit;
7. the catalogue is not compiled (no `__LINE__`/`_FL` shift) and
   `reccmp-project.yml` points at the right original (recovered originals for the
   2019 four).

## Current state

**Ledger convention.** `Progress = Σ effective accuracy / function_count` is the
ledger number; `Accuracy = Σ effective / compared rows`. The two are equal when
`rows == function_count`. Two targets declare more functions than they have
rows: `LOCATION` (1,109 / 1,105) and `net` (2,011 / 2,010), because five
reference functions are marked without a recompiled counterpart (the two
marked-unmatched debt rows plus three inline `LOCATION` accessors). There,
`Progress` sits below `Accuracy`.

As of 2026-12-06, from the 46 canonical `--nolib` reports in
`reports/reccmp/` (`python tools\recon\project_totals.py`):

| measure | value |
|---|---:|
| `function_count` / report rows | **12,106 / 12,101** |
| implemented | **12,101 (99.958698 %)** |
| raw sum / effective sum | 12,091.987118 / 12,092.100933 |
| Progress | **99.885189 %** |
| Accuracy | **99.926460 %** |
| deficit (rows - effective) | **8.899067** |
| rows below 1.0 (raw / effective) | **84 / 72** |

**26 targets are at `Accuracy`/`Progress 100.000000`; 20 are open.** The
per-row residue list and the current work order are in
[`docs/INDEX.md`](../../docs/INDEX.md) and [`plan.md`](../../plan.md); `datacmp`
is `0 issues` on all 46 targets. The report JSON is always newer than any prose
table: regenerate it rather than quoting an old number.

## Local reccmp patch

`D:\reccmp` is used editable and carries fifteen uncommitted changes on
`master` (34 files): 1-4, 5a and 6-15. (Number 5 is reserved for the multi-rule
operand-render proposal labelled 5a-5e.) The patches make the comparison judge
the code the reference actually executes; none of them invents a match. The
canonical `reports/reccmp/` pairs stay **strict**: `--normalize` and
`--full-extent` are extra measurements.

1. `reccmp/compare/analyze.py`, `reccmp/compare/core.py`,
   `tests/test_compare_analyze.py`: `create_analysis_floats` keeps a zero-filled
   `STRING`/`WIDECHAR` entity as `FLOAT` when an FP instruction references that
   exact address. It never touches a `verified` annotation, a matched entity
   (shared by both images), or an entity of a different width, and the retyped
   entity drops the stale widechar symbol. Without it, a byte-identical function
   renders `0.0 (FLOAT)` against `L"\x00" (WIDECHAR)`.
2. `reccmp/compare/variables.py` + `tests/test_variable_comparator.py`: the
   analysis relink moves the debug directory and with it the `.rdata` block, so
   pointers reached from compared data can be off by that shift while the data is
   identical. `pointer_targets_equal` compares the pointed-to bytes, accepting
   only words that differ by exactly the observed shift and are valid virtual
   addresses in their own image. With no observed shift the fallback is a strict
   no-op.
3. `reccmp/compare/core.py` + `tests/test_compare_vtable.py`: `_compare_vtable`
   counts a slot that is zero in both images as equal table data (rendered
   `(null)` on both sides). The `type_info` tables are `{dtor, 0}`; address zero
   has no entity, so stock reccmp read them 50%. A zero on one side only remains
   a difference.
4. `reccmp/compare/match_msvc.py`, `reccmp/compare/core.py` and
   `tests/test_match_msvc.py`: a **duplicate global name** is paired by
   section-relative offset instead of first-by-address FIFO. A PDB name is not
   unique (compiler statics such as `$S9`/`$S15`, anonymous constants), and the
   analysis relink can move a whole section. The rule applies **only when the
   name is duplicated**; a unique name pairs exactly as before. This lets
   `LOCATION`'s function-static guards pair with the reference BSS guards
   instead of our PDB's same-named statics inside the `__xc_a..__xc_z` init
   table.
5a. `reccmp/compare/analyze.py` (`create_analysis_strings`): the order-dependent
   `last_range` rule is replaced by containment-aware creation. MSVC pools
   identical string-literal suffixes, so a referenced address can point *inside*
   an existing `STRING` entity (`"\models\"`, `"feint"`, `"eak"`); the old rule
   named such a suffix only if no string had been created immediately before it,
   which differed between the reference and our image. Now a referenced address
   inside a `STRING` gets its own `STRING` entity; an address inside any other
   entity (data table, code) is skipped, and empty terminators stay catalogue
   `STRING` markers.
6. `reccmp/formats/pe.py` (`get_imports`): the StarForce-wrapped
   `ref/ENGINE.EXE` has every import descriptor's `OriginalFirstThunk` zeroed
   while `FirstThunk` (the IAT) is intact, so stock reccmp aborts before it can
   range-map `0x400000`. The fallback uses `FirstThunk` when `OriginalFirstThunk`
   is zero or the image base. It is parse-only: it does not retype, pair or score
   a row. Without it the `ENGINE` measurement cannot start at all.
7. `reccmp/assets/state.js` (initial filter and sort state): the generated HTML
   opens with **"Hide 100% match" enabled**, sorted by `matching`, largest
   first; upstream starts unfiltered at `address` ascending. Both are viewer
   defaults only - they touch neither the compared data nor any score, and the
   checkbox and the column headers still toggle at runtime. The flag is baked
   into the page at generation time; `tools/reccmp/hide_perfect.py` converts
   existing reports (`--all`, `--off`, or single files).
8. `reccmp/compare/variables.py` (`compare_variable`): a primitive type can
   expand to more unpacked values than it has members - `T_REAL80` is one 10-byte
   member with `fmt` `"10B"`, so `struct.unpack` returns ten values and the
   `zip(..., strict=True)` against the single member raised `ValueError`,
   aborting the whole `reccmp-datacmp` run with no summary. When the counts
   differ the comparator builds a per-byte raw layout and compares the bytes; a
   raw-only difference reads `WARN`, like a shifted RTTI struct.
9. **Normalized pass (`--normalize`), patch 9.** Two comparison artefacts are
   scored equal **only** when the flag is given; without it everything is the
   strict byte/operand comparison.
   * **N1 - folded switch data table.** A switch indexed from a non-zero lower
     bound compiles to `lea ecx,[esi-8]` + `movzx edx, byte ptr [esi+TABLE-8]`,
     so the data-table anchor is `real_table_start - k` and lands *inside* the
     preceding `ADDR_TAB`. With `--normalize`, `instgen.py` re-anchors the table
     at `anchor + k` and extends it while every dword is a valid code address
     inside the function; entries are compared as `start + offset`.
   * **N2 - NAME-ALIAS.** A `call`/`jmp` whose two targets are the same stub
     body under different names is scored equal only when (a) the target bytes
     are identical, (b) the extents are identical, and (c) the call site is at
     the same offset from the function start. The normalized run records a
     structured `NAME-ALIAS` finding; the strict pass still reports the name
     difference.
10. **Full-extent second metric (`--full-extent`), patch 10.** The strict
    comparator stops each side at the first `int3` - usually the
    `__Storm_Assert__` failure path - so part of a function body can go
    uncompared while the row reads 1.0. With the flag, every row additionally
    compares the **whole extent**, and the strict path stays byte-for-byte
    unchanged (the flag-off JSON is identical).
    * **Extent.** Ours = PDB `recomp_size`; reference (no PDB) =
      `min(section_end, orig_addr + recomp_size, next FUNCTION/VTORDISP marker
      - orig_addr)`. Both sides are disassembled through `int3`, then trailing
      padding is dropped: `CC`, `90`, `66 90`, every `0F 1F ...` multi-byte NOP,
      and the self-LEA/self-MOV alignment forms. Zero padding, `CD 03`, `0F 0B`
      and self-LEAs outside that table are **not** padding. `ADDR_TAB`/`DATA_TAB`
      lines are compared as tables, never as instructions.
    * **Metric.** `matching = 1 - ref_mismatches / ref_instructions`, counting
      **reference-side** instructions in non-equal LCS opcodes; an insertion on
      our side is not a reference mismatch. The strict window is measured with
      the same formula, so the extent effect is not mixed with a formula change.
    * **Use.** The result is informational and never replaces the canonical
      strict reports. It exposes code hidden behind an early `int3` and repairs a
      few wrong FUNCTION-marker extents; see the per-row `full_extent` fields.
11. `reccmp/compare/asm/replacement.py` + `tests/test_name_replacement.py`: a
    narrow STRING entity's null terminator is the empty literal. MSVC pools `""`
    by pointing at another literal's terminator, so the same operand has
    different addresses in the two images. The name lookup returned `None` for
    any address inside a STRING, rendering `<OFFSET>`; the terminator offset
    (`offset == size - 1`) now renders the canonical `"" (STRING)`.
    STRING-only; `WIDECHAR`, `DATA` and non-terminator offsets are unchanged.
12. `reccmp/compare/asm/replacement.py` + `reccmp/compare/functions.py` +
    `tests/test_name_replacement.py`: follow an MSVC vptr-store stub in a direct
    call. The stub is 11 bytes, `mov dword ptr [ecx], <Class::vftable>;
    jmp Class::~Class`; the reference image calls it where our build calls the
    destructor directly, so the reference operand rendered `<OFFSET10>` against
    our `Class::~Class (FUNCTION)`. If the lookup address has no entity and the
    bytes are that pattern, the `jmp` target's name is returned. No entities are
    created (a `FUNCTION` marker there is silently dropped as a duplicate name,
    and a unique one only inflates `function_count` without a row); an entity at
    the stub address always wins.
13. `reccmp/compare/asm/parse.py` + `tests/test_stack_adjust.py`: render the
    `/O2` stack-adjust encoding as one spelling. The reference allocates frame
    space with `add esp, -N`; VC7.1 emits `sub esp, N` (same stack-pointer
    effect; the flags are dead at a frame adjustment). `_render_instruction`
    rewrites only `add` + `esp` + an exactly negative immediate to
    `sub esp, <magnitude>`; a positive add, a sub, another register and a
    different frame size are untouched, so a real frame difference still
    differs.
14. `reccmp/assets/components/listingTable.js`, `assets/template.html`,
    `assets/types.ts` (+ `webui/e2e/clipboard.spec.js`, `markRow.spec.js`,
    `columnHeader.spec.js` and the `source` test row in
    `webui/generate_testdata.py`): two viewer columns for working a report.
    * **mark** - a checkbox per row, kept per report in `localStorage` under
      `reccmp-marked:<file>`, so a work list survives a reload; a marked row
      draws a gold bar on its left edge. Unavailable or stale storage degrades
      to an empty set, never to a broken table.
    * **copy** - `Name` copies the function name; `Copy` copies
      `<address>\t<name>`, then the diff display as `---`/`+++` sections (the
      same lines, with the `\t` source reference folded to one space), then our
      C++ when the report carries `source` (`report/internal.py`,
      `report/version1.py`). The clipboard goes through
      `navigator.clipboard.writeText` with a `document.execCommand('copy')`
      fallback, because a report opened from disk is not a secure context.
    Neither column sorts (`data-no-sort`); the sort triangle moved to the
    `matching` column, and the expanded diff row's `colspan` follows the table
    from 4/5 to 6/7.
15. `reccmp/assets/components/accuracyPercent.js`, `assets/main.js`,
    `assets/template.html`, `utils.py`: the report header prints
    `Accuracy: <x>% Progress: <y>%`. `accuracy-percent` mirrors
    `progress-percent` over the `global_reccmp_progress.accuracy` counter that
    the packed `globals.js` already computes (mean over the implemented
    functions, where `progress` divides by `function_count`); it changes no
    comparison and no saved score. The element is registered in the asset pack
    list in `utils.py`, so it appears only in pages generated after the patch:
    regenerate a stale HTML report to see it.

Reinstalling reccmp from unpatched master lowers the affected rows again and
re-disables the viewer default; keep the patches with the checkout.

`tools/reccmp/patches/reccmp-local-full.patch` is the snapshot of the checkout's
uncommitted changes - the 34 files above, tracked modifications **and** the
untracked new modules, tests and assets. `tools\reccmp\snapshot_local_patch.ps1`
rewrites it, and `-Check` re-applies the snapshot to upstream `HEAD` in a
throwaway worktree and compares every file's hash. Rewrite it in the same commit
as any patch edit or upstream sync.

**A report older than the installed comparator patch understates the module.**
The saved report is a measurement from one reccmp build, not a live view: after
installing or extending a patch, regenerate every affected report (`--json` and
`--html`) even when no source or catalogue changed. `update_html.py` writes the
paired JSON as well as the HTML; for a run older than that change, write the
JSON with the same `reccmp --json` command rather than assuming the wrapper
refreshed it.

On a cp1251 console `reccmp-reccmp --verbose` crashes when printing the 100%
message (a `\u2728` character). Set `PYTHONIOENCODING=utf-8` for that command.

## Commands

```powershell
# analysis build (PDB)
python tools\reccmp\build_debug.py --module touch

# reccmp, no wrapper
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target touch
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target touch --nolib --verbose 0x10002860
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target touch --html reports\reccmp\touch.html
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target touch --json reports\reccmp\touch.json

# diff against a saved baseline
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target touch --diff reports\reccmp\touch.json

# regenerate every HTML report in reports/reccmp (all targets, nolib + full)
python tools\reccmp\update_html.py
python tools\reccmp\update_html.py LOCATION battle_interface
python tools\reccmp\update_html.py --dry-run      # measure, write nothing
```

### HTML reports

`reports/reccmp/*.html` are regenerated by `tools/reccmp/update_html.py`,
which uses one canonical naming scheme for every target:
`<Target>.html` is the `--nolib` run and `<Target>_full.html` the full one.
It reads the 46 targets from `reccmp-build.yml`, runs each twice through
reccmp from the analysis builds in `k3_source/BUILD/reccmp/`, writes the
HTML pair and the matching JSON, and removes the legacy variants it supersedes
(`X_full.html`, `X-full.html`, `X_all.html`, `X.full.html`, `X-nolib.html`, ...).
Four 2019 targets (`LOCATION`, `SOUNDSERVICE`, `XINTERFACE`, `ENGINE`) cannot be
opened through `--target` because their fan-patch reference images have a
degenerate import table; the script detects the failure and retries through
`--paths` with the repaired copy under `k3_source/BUILD/reccmp/<Target>/ref`.
A report is only written when its diff is actually non-empty: every compared
entity must match exactly and every hunk must be free of `orig`/`recomp`
entries. A module that merely rounds to 100% but keeps a micro-diff still
produces a report, and the per-row check avoids trusting the rounded display.
Exact reports are skipped by default (stale canonical files for them are
removed); pass `--include-exact` to generate them anyway. `--dry-run`
measures without writing, `--reports` points at another output directory, and
`--keep-temp` keeps the generated files. The script exits non-zero if any
target fails, so it is safe to run it after a batch of builds.

`update_html.py` also writes `reports/reccmp/index.html`: a table of every
configured module, linking the name to `<Target>.html`, with the no-lib and
full-run accuracy percentages side by side (effective sum / function rows, the
same accounting as `tools/recon/module_percent_csv.py` and the `docs/INDEX.md`
table; reccmp's `Progress` divides by `function_count` and is lower for
`LOCATION` and `net`).

The report's Copy button also pastes the current C++ source. `add_source.py`
reads the source references from the diff (or, for inlined code without line
data, finds the definition by function name under `k3_source`, including
MSVC-decorated names and a header owned by another module), extracts the
function body, and rewrites the JSON and HTML with a `source` field. Run it
on a report pair whose JSON and HTML came from the same reccmp run (the JSON is
the input, so a newer HTML would be replaced):

```powershell
python tools\reccmp\add_source.py
python tools\reccmp\add_source.py DIALOG LOCATION
python tools\reccmp\add_source.py --dry-run
```

Rows with a diff and a resolvable definition get the source; exact matches and
data rows do not. The header above the snippet names the file and line range,
e.g. `// k3_source/Common_h/attributes.h:493-519`.

## Pre-round health check

`tools/recon/doctor.py` is a read-only preflight: run it before a measurement
round (and when a build fails for no obvious reason). It builds nothing, fixes
nothing and writes nothing; it only reads paths, the YAML configs, the PDB path
map, the header-variant table, and `git ls-files` / `git status --no-optional-locks`.

```powershell
python tools/recon/doctor.py            # grouped human report, ends with "what to do next"
python tools/recon/doctor.py --json     # {"checks": [...], "counts": {...}, "next": [...]}
python tools/recon/doctor.py --quick    # skip the source scan and analysis-build checks
python tools/recon/doctor.py --strict   # exit 1 on WARN as well as FAIL
```

Each check is independently reportable as `OK`/`WARN`/`FAIL` with a short
evidence path. The one that pays for the tool is `build-root.junction`:
`d:\work\k3\drive_v2` must resolve to this checkout's `k3_source`. Concurrent
farms re-point that junction at their own worktree mid-round, after which builds
and comparisons silently measure someone else's sources; the report prints the
actual target and the command to restore it (and detects a dangling junction,
where the target was deleted and only `rmdir` + `mklink` helps). The expected
side is resolved too, so `k3_source` itself being a junction/symlink is fine.

The remaining checks cover the pinned VC7/PSDK/DX8 tree, the per-module header
variants, the generated `ref_pdb_paths.json`, the reccmp venv and console
scripts, target agreement across the three YAMLs (which are maintained by hand,
with no generator today), analysis DLL/PDB presence (with `ENGINE.EXE` named
correctly and repaired `ref/` dirs listed), cp1251 source encoding, dirty
measured paths, stale `reports/reccmp/<T>.json` and stray `_tmp_*.json`, free
space and over-long paths. On encoding: the check certifies that every tracked
source decodes as cp1251, which catches the byte ranges cp1251 leaves
undefined, but valid UTF-8 Cyrillic bytes also decode as cp1251, so an ordinary
UTF-8 save can pass; the `.githooks/pre-commit` byte guard remains the real
check. Exit status is 0 when nothing FAILed, 1 when anything did.

## Row-ledger gate

`tools/recon/regress.py` makes the "N rows up, 0 down, 0 lost" claim one
command. It measures a module exactly as `update_html.py` does (a `--nolib` run
and a full run) and compares every row against a compact schema-2 baseline in
`tools/recon/regress/<Target>.nolib.json` / `<Target>.full.json`. The gate uses
reccmp's own Progress: function rows are `FUNCTION` and `VTORDISP`, an
`effective` row counts as 1.0, and the sum is divided by
`max(function_count, function_rows)`. A lost row, a changed name (mispair), a
function/vtable retype, a lost `recomp`, a lost effective match, a lower
effective accuracy, or a score drop with no row-level cause fails; new rows and
rises are reported, never hidden. Baselines store
`[name, matching, recomp_present, effective, type]` per address - no diff
hunks - plus the analysis binary sha256/size/mtime, the reference image hash
when reachable, and the reccmp version.

```powershell
python tools\recon\regress.py --module WorldMap
python tools\recon\regress.py --module WorldMap --set-baseline
python tools\recon\regress.py --module WorldMap --build
python tools\recon\regress.py --module A --module B --nolib
python tools\recon\regress.py --all
python tools\recon\regress.py --check-json BASE.json CUR.json [--scope nolib|full]
python tools\recon\regress.py --module WorldMap --json
```

`--set-baseline` refuses to replace a better baseline (or one whose gate would
fail) without `--force`, so a regression cannot be baselined silently.
Baselines must come from the canonical analysis build: the analysis relink is
not byte-stable (the documented drift is up to ~0.008 on one row), so a gate
against a different relink prints a `WARN`; `--allow-relink` downgrades it to
`INFO` but never widens the epsilon.

Quote a report value from the same `reccmp --target <M>` run that writes the
report, and do not re-link after measuring; if a re-link happens, regenerate the
report and update the docs rather than quoting the older number.

`--check-json` is an offline comparison
that writes nothing; its scope is `nolib` unless `--scope full` is given.
`--build` requires `d:\work\k3\drive_v2` to resolve to this repository's
`k3_source`, and more than one module needs `--jobs 1` because builds are
serialized. Measurements land in `k3_source/BUILD/reccmp/regress/<Target>/`;
the tool never writes into `reports/reccmp/`. Exit codes: 0 pass, 1 gate
failure, 2 usage/config error.

## Annotation lint and vtable coverage

Annotation files are **UTF-8** (reccmp rejects cp1251 with "Failed to decode
... as utf-8" and collapses to one row); the engine sources under `k3_source`
stay cp1251.  Edit annotations with a UTF-8 writer, not `edit1251.py`.

**The generic text-edit tool corrupts cp1251 bytes.**  A non-binary-safe edit
under `k3_source/**` can rewrite Cyrillic comment bytes to U+FFFD even when the
edit is far away. Use `tools/recon/edit1251.py` (or another binary-safe cp1251
writer) and scan the file for U+FFFD / `EF BF BD` after every edit; restore with
`git checkout -- <file>` if any appears.

`tools/reccmp/annotations_lint.py` catches the annotation mistakes that reccmp
otherwise reports only as a label difference in a row:

* a VTABLE marker whose class is written as `class A::B {};` (an error - the
  parser drops the `A::B` qualifier, so `class MODEL::RenderTuner {};` registers
  as `RenderTuner` and can never match `MODEL::RenderTuner::`vftable'`; the fix
  is a namespace block around the marker and class);
* two markers of different types on one address (e.g. LIBRARY and VTABLE) - the
  loser silently disappears;
* a dated note between a FUNCTION/LIBRARY/... marker and its symbol-name line
  (an error - reccmp reads the name from the next line, so the marker becomes
  nameless and its row vanishes; put the note after the name).  The check keys
  on the `(YYYY-MM-DD)` date, so an **undated** note in that position still
  passes the lint and still breaks reccmp the same way;
* a FUNCTION/LIBRARY marker outside an executable section, or a VTABLE marker
  inside one (the recovered inventory contains such entries).

When adding a reference-side GLOBAL/STRING marker to fix a label diff, run
`reccmp-datacmp --all` before keeping it: if the reference bytes at that
address hold a different value or pointer target, the marker only relabels
a different object and datacmp reports a real data difference.

It runs from the pre-commit hook on staged annotation files (`--staged`), and
`--strict` turns warnings into failures.  The section checks read the reference
modules under `ref/Modules` and are skipped if that directory is absent.

`tools/reccmp/vtable_coverage.py` reports the other side of the vtable ledger:
one row per target with `matched`, `orig-unm` and `recomp-unm` counts.

`orig-unm` counts reference VTABLE annotations that failed to match a
recompiled PDB table; a nonzero value is the signal of a marker gap.
`recomp-unm` counts our own tables with no reference match and is informational
(the linker or COMDAT folding can remove them). The current baseline over all 46
targets has no `orig-unm` except `LOCATION`'s `CharacterSelectorvmacd`
(0x10056478, a vmacd class table our build does not emit); `--fail-on-unmatched`
makes any new one exit nonzero, and `--json` writes the detailed lists.

**A vtable number must name its reference image.** The 2007 recovered image and
the 2019 fan-patch reference are different layouts, so they give different
readings for the same catalogue. `ENGINE` is measured against both; the real
differences are `COMPILER` slot `0x04` and `VSTRING_CODEC` slots `0x14`/`0x18`,
not annotation gaps. The 2007 reading is taken through a metadata-only copy
(the recovered image has the same degenerate import/export directories as the
fan patch). Never read one image's number as the other's.

## Deviations

The tree carries two `RECON-DEVIATION from K3/CoAS` markers (plan Appendix B):
`k3_source/ENGINE/Sources/entity_state_R.cpp:6` (`engine_rdata_align`, the
8-byte `.rdata` shim that holds the following block at the reference offset) and
`k3_source/NET/Entities/Ship/ship.cpp:864` (`NetShip::InitCurves`). The marker
is placed only on layout/order hacks that exist to match `ref`; a deviation must
be earned by a reference comparison and goes away when a natural form is found.
Rows are measured, not exempted: a residue is a row below 1.0, never a waiver.

## Scope and limitations

* Data annotations are drafted by hand only where a function needs them; there is
  no generator.
* The debug DLL is an analysis artifact, never the accepted build.
* reccmp has no decompiler; the diff and percentage are the whole output.
* Build only the module you are looking at.
