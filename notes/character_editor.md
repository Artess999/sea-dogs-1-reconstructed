# CHARACTER_EDITOR - first pass record

Status: **IN PROGRESS** (2026-12-22). First pass done: **44/44** module
bodies implemented and matched (`Implemented == function_count`); `datacmp`
**8 variables / 0 issues**; `verexp` empty; all **5 vtables 100%**; PE
missed-method audit clean in the module code range. Forty-three function rows
are exact; one row is an open compiler codegen tie-break residue
(`CHARACTER_DATA::CalcExperience` 91.89), with every reference call, branch,
field offset, event and handler present. `CHARACTER_EDITOR::BuildFields`
closed to 100.00% on 2026-12-22 (REA functional-identity and naming recheck
below).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.82%**, Progress **99.82%**, Implemented **100.00% (44 / 44)** |
| exact rows | **43 / 44** function rows at 1.0; **5 / 5** vtables at 100.00%; 1 open row listed below |
| `reccmp-datacmp --all --verbose` | **8 variables, 0 issues** |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `Entity` `0x100090c0`, `CHARACTER_TIME` `0x100090e4`, `CHARACTER_EDITOR` `0x100090e8`, `CHARACTER_IDF` `0x10009134`, `CHARACTER_DATA` `0x1000913c` |
| `.text` | ref **`0x771c`**, accepted/analysis **`0x7716`**; analysis parity `.text 0x7716 bytes on both sides` (`build_debug_vc6.py --target CHARACTER_EDITOR`) |
| `.rdata` | ref **`0xa69`**, accepted **`0x9a9`** (analysis **`0x9c9`** from the debug-directory shift) |
| `.data` | ref virtual **`0x20d8`**, ours **`0x1f98`**; 8 remaining `GLOBAL` variables (pointer tables, `g_strDelete`, `g_fieldFlags`, `g_textBuffer`, `g_characterData`) and 177 `STRING` markers match (`datacmp` 0 issues); remaining size is CRT/library data closure |
| `.reloc` | ref **`0x8ee`**, ours **`0x82c`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x5) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`LIB-DIFF`** (ref 8 entries / ours 7, ref-only `0x0c1c7b` product 12 build 7291 x1; count diffs `0x10000` 49/48, `0xa1fe8` 51/43; `0x0b/8447` x5 match on both) |
| target row | `tools/recon/targets.json`: minimal one-line cflags change from `[]` to `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; `/Ob2` reproduces the compiler static-init bodies and folded scalar-deleting destructors |
| structure audit | module range `0x10001000..0x10004060` (first module `FUNCTION` to first `LIBRARY`): no `code`/`unclassified` span in the range and no strong structure-only start; the first unexplained span is `0x10005800` (CRT, above the module range); the only outside-IDA structure start is one weak start at `0x100075ef` inside CRT `___strgtold12` (**0 strong**); `structure_only_strong: 0` |
| `blindspots` | 162 procedures, 64 annotated at start / 0 interior-only; `gap-unexplained: 1 (0 with non-padding bytes)`, blind 98 procedures / 15625 bytes (all CRT/library/startup); Ghidra 134 procedures / 134 same-start / 28 IDA-only / 0 Ghidra-only; span classes padding 2384B/21s, data 112B/4s, code 27B/1s, unclassified 91B/8s (all outside module range) |
| catalogue | `ref_inventory --check-catalogue`: exit 0, **no missing module body**; annotation has **44 FUNCTION**, **20 LIBRARY**, **8 GLOBAL**, **177 STRING**, **5 VTABLE** markers |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target CHARACTER_EDITOR` reports **162**
bodies: **1 module**, **122 library**, **39 unknown**; export at `0x100010c0`
is `?CreateEntity@@YAPAVEntity@@PAD@Z`. All 44 module-prefix bodies
(`0x10001000..0x10004059`) are catalogued as `FUNCTION`; the first `LIBRARY`
marker is at `0x10004060`, which ends the module code range. The unknown
classification covers the module bodies whose entry is not the export root;
the catalogue check accepts them as marked and exit is 0.

### Function map

| ref address | body | catalogue symbol | row |
|---|---|---|---:|
| 0x10001000 | folded Entity `ret 8` stub | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x10001010 | folded Entity `Init` stub | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001020 | folded Entity `LoadState` stub | `?LoadState@Entity@@UAEKK@Z` | 100 |
| 0x10001030 | folded Entity `f5` stub | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001040 | collapsed scalar deleting destructor | `??_GCHARACTER_EDITOR@@UAEPAXI@Z` | 100 |
| 0x10001060 | compiler static initializer | `$E4` | 100 |
| 0x10001080 | compiler atexit helper | `$E2` | 100 |
| 0x100010a0 | `CHARACTER_TIME` scalar deleting destructor | `??_ECHARACTER_TIME@@UAEPAXI@Z` | 100 |
| 0x100010c0 | export `CreateEntity` | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x100010e0 | `CHARACTER_EDITOR::Init` | `?Init@CHARACTER_EDITOR@@UAEKPAX@Z` | 100 |
| 0x100012f0 | `CHARACTER_EDITOR::Realize` | `?Realize@CHARACTER_EDITOR@@UAEKK@Z` | 100 |
| 0x100013b0 | `CHARACTER_EDITOR::f5` | `?f5@CHARACTER_EDITOR@@UAEKKKK@Z` | 100 |
| 0x100013f0 | `CHARACTER_EDITOR::ProcessMessage` | `?ProcessMessage@CHARACTER_EDITOR@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x100016e0 | `CHARACTER_EDITOR::f4` | `?f4@CHARACTER_EDITOR@@UAEKKK@Z` | 100 |
| 0x100016f0 | `CHARACTER_EDITOR::BuildMenu` | `?BuildMenu@CHARACTER_EDITOR@@QAEHXZ` | 100 |
| 0x10001870 | `CHARACTER_EDITOR::BuildCharacterList` | `?BuildCharacterList@CHARACTER_EDITOR@@QAEHXZ` | 100 |
| 0x10001b00 | `CHARACTER_EDITOR::BuildFields` | `?BuildFields@CHARACTER_EDITOR@@QAEHH@Z` | 100 |
| 0x10002160 | `CHARACTER_EDITOR::DestroyControls` | `?DestroyControls@CHARACTER_EDITOR@@QAEKXZ` | 100 |
| 0x10002210 | `CHARACTER_EDITOR::BuildResourceList` | `?BuildResourceList@CHARACTER_EDITOR@@QAEHPBD0@Z` | 100 |
| 0x10002420 | `CHARACTER_EDITOR::BuildDialogList` | `?BuildDialogList@CHARACTER_EDITOR@@QAEHPBD0@Z` | 100 |
| 0x10002670 | `CHARACTER_EDITOR::ShowNations` | `?ShowNations@CHARACTER_EDITOR@@QAEHXZ` | 100 |
| 0x10002830 | `CHARACTER_EDITOR::ShowRelations` | `?ShowRelations@CHARACTER_EDITOR@@QAEHXZ` | 100 |
| 0x100029e0 | `CHARACTER_EDITOR::SaveCharacter` | `?SaveCharacter@CHARACTER_EDITOR@@QAEKXZ` | 100 |
| 0x10002de0 | `CHARACTER_EDITOR::LoadCharacter` | `?LoadCharacter@CHARACTER_EDITOR@@QAEKPBD@Z` | 100 |
| 0x100031f0 | `CHARACTER_EDITOR::ShowTypes` | `?ShowTypes@CHARACTER_EDITOR@@QAEHXZ` | 100 |
| 0x10003400 | `CHARACTER_EDITOR::ShowRanks` | `?ShowRanks@CHARACTER_EDITOR@@QAEHXZ` | 100 |
| 0x10003580 | `RECT_F::Offset` | `?Offset@RECT_F@@QAEXMM@Z` | 100 |
| 0x100035b0 | `CHARACTER_IDF` ctor | `??0CHARACTER_IDF@@QAE@XZ` | 100 |
| 0x10003600 | `CHARACTER_IDF` scalar deleting dtor | `??_GCHARACTER_IDF@@UAEPAXI@Z` | 100 |
| 0x10003680 | `CHARACTER_IDF` destructor body | `??1CHARACTER_IDF@@UAE@XZ` | 100 |
| 0x100036f0 | `CHARACTER_IDF::Open` | `?Open@CHARACTER_IDF@@UAEHPBD@Z` | 100 |
| 0x100037c0 | `CHARACTER_IDF::Close` | `?Close@CHARACTER_IDF@@QAEXXZ` | 100 |
| 0x10003820 | `CHARACTER_IDF::LoadIndex` | `?LoadIndex@CHARACTER_IDF@@QAEHXZ` | 100 |
| 0x100038f0 | `CHARACTER_IDF::LoadRecord` (32-entry cache) | `?LoadRecord@CHARACTER_IDF@@QAEHH@Z` | 100 |
| 0x10003ad0 | `CHARACTER_IDF::FindRecord` | `?FindRecord@CHARACTER_IDF@@QAEHPBD0@Z` | 100 |
| 0x10003b50 | `CHARACTER_IDF::GetField` | `?GetField@CHARACTER_IDF@@QAEPBDHPBD@Z` | 100 |
| 0x10003bc0 | `CHARACTER_TIME` ctor | `??0CHARACTER_TIME@@QAE@XZ` | 100 |
| 0x10003c50 | `CHARACTER_DATA` ctor | `??0CHARACTER_DATA@@QAE@XZ` | 100 |
| 0x10003d10 | `CHARACTER_DATA` scalar deleting dtor | `??_GCHARACTER_DATA@@UAEPAXI@Z` | 100 |
| 0x10003d40 | `CHARACTER_DATA::Serialize` wrapper | `?Serialize@CHARACTER_DATA@@QAEPAXPAH@Z` | 100 |
| 0x10003d50 | `CHARACTER_DATA::Deserialize` wrapper | `?Deserialize@CHARACTER_DATA@@QAEHPAX@Z` | 100 |
| 0x10003d60 | `CHARACTER_DATA::CalcExperience` | `?CalcExperience@CHARACTER_DATA@@QAEHH@Z` | 91.89 |
| 0x10003dc0 | `CHARACTER_DATA::SerializeData` | `?SerializeData@CHARACTER_DATA@@QAEPAXPAH@Z` | 100 |
| 0x10003ef0 | `CHARACTER_DATA::DeserializeData` | `?DeserializeData@CHARACTER_DATA@@QAEHPAX@Z` | 100 |

### Catalogue quirks

- Folded/cloned bodies must use our PDB's surviving public name:
  `0x10001000` is `?f4@Entity@@UAEKKK@Z`, `0x10001020` is
  `?LoadState@Entity@@UAEKK@Z`, `0x10001030` is `?f5@Entity@@UAEKKKK@Z`;
  the scalar deleting destructor at `0x10001040` is
  `??_GCHARACTER_EDITOR@@UAEPAXI@Z` (ICF survivor over the Entity/derived
  scalar-deleting destructors), while the `CHARACTER_TIME` scalar deleting
  destructor at `0x100010a0` is `??_ECHARACTER_TIME@@UAEPAXI@Z` (the PDB
  publishes `??_E` as survivor there, not `??_G`).
- `0x10001060` and `0x10001080` are the inline compiler helpers `$E4` and
  `$E2`; they are part of the 44 implemented bodies and match 100.
- `0x10004180` is marked `__chkstk` (our PDB survivor for the CRT stack-probe
  helper; IDA calls it `__alloca_probe`).
- `0x10003d60` is the reference `__thiscall` helper whose call site is
  `mov ecx, offset g_characterData; push eax; call`; reconstructed as
  `CHARACTER_DATA::CalcExperience(int)` so the `ret 4` convention matches.

## Source and data layout

The module is split into five translation units matching the reference Rich
`0x0b/8447` module-object count: `CHARACTER_EDITOR.cpp` (export, editor entity
methods, Save/Load/Show), `entity_data.cpp` (`CHARACTER_TIME`, `CHARACTER_DATA`
ctors/destructors, serialization and experience), `idf.cpp` (`CHARACTER_IDF`),
`rect.cpp` (`RECT_F::Offset`), and `data.cpp` (all module static data in
reference address order). Headers are `CHARACTER_EDITOR.h` and the generated
`CHARACTER_EDITOR_data.h`.

- Module strings/months/rank/field/format tables are inline literals with
  `STRING` markers (177 markers) and the 8 remaining `GLOBAL` variables
  (`g_menuStrings`, `g_fieldLabels`, `g_fieldFlags`, `g_ranks`, `g_strDelete`,
  `g_months`, `g_textBuffer`, `g_characterData`) match `datacmp` (8 variables /
  0 issues). `g_strDelete` stays a `char[]` global because it is the `g_ranks`
  table-end address: converting it regresses `SaveCharacter` 1.0 -> 0.996805
  and `ShowRanks` 1.0 -> 0.991597 (the table-end compare resolves to `g_months`
  in our literal-pool layout instead of `" Delete "`). The two NPC comparison
  strings at `0x1000a540`/`0x1000a544` remain `STRING` markers used directly in
  `SaveCharacter`.
- Key layouts in `CHARACTER_EDITOR.h`:
  - `CHARACTER_EDITOR : Entity` (0x1880 bytes): VAPI at `+0x084`, extra
    handle at `+0x088`, world service at `+0x08C`, `m_name[MAX_PATH]` at
    `+0x090`, menu/list/model handles at `+0x194..+0x19C`, 21-entry handle
    arrays at `+0x1A0/+0x1F4/+0x248`, `m_values[21][0x104]` at `+0x29C`,
    right-list/widget handles and `m_values` page state through `+0x1838`.
  - `CHARACTER_IDF` (0x222C0 bytes): header `+0x004/+0x008/+0x00C`, field
    count `+0x010`, 32 x 132-byte fields at `+0x014`, cache control at
    `+0x1094/+0x1098/+0x109C`, cache ids `+0x10A0`, 32 cached blocks at
    `+0x1120`, file handle `+0x221A0`, filename `+0x221AC`, offsets/keys at
    `+0x222B0/+0x222B4`, last field index `+0x222BC`.
  - `CHARACTER_DATA : Entity` (0xA60 bytes): `m_84` at `+0x084`, `m_AC` at
    `+0x0AC`, embedded `CHARACTER_TIME` at `+0x0B0`, field blocks at
    `+0x12C/+0x14C/+0x16C`, body `+0x178`, `m_4B0` at `+0x4B0`, state
    `+0x4D4`, block `+0x7EC`, skills `+0x83C`, tail `+0xA3C`,
    `m_A58/m_A5C` at the end. The 0x950-byte
    on-disk layout in `SerializeData`/`DeserializeData` is the shared `PLAYER_SAVE`; the cursor walks the
    fields sequentially with a typed `dword *` pointer, matching the
    reference `rep movsd`/`add eax` sequence in the same order.
  - `CHARACTER_TIME` (0x5C bytes): three 6-dword blocks at `+0x04/+0x1C/
    +0x34`, float 1.0 at `+0x4C`, `-1` at `+0x50`, zero at `+0x54/+0x58`.
  - the engine model view is canonical `GAME_ENTITY` (0x158 bytes),
    `CHARACTER_ISLAND_INFO` (0x48 bytes), `CHARACTER_DATA_*` sub-blocks,
    `IDF_FIELD`/`CACHE`, and the
    `CHARACTER_MESSAGE_CURSOR` union used for the 0x38D message payload.
- `CHARACTER_IDF::Open` uses a standard error-exit `goto fail` so the null
  handle and failed `ReadFile` share the reference's tail-merged return block.
  `FindRecord`/`GetField` use the reference's loop shape (`for` over
  `m_fieldCount` with `m_fields[i]` indexing) and match 100; `ProcessMessage`
  specialises the `m_page == 5` branch to `m_values[5]`, matching 100.

## CHARACTER_EDITOR::BuildFields closure and naming recheck (2026-12-22)

REA IDA (`0x10001B00`, asm + pseudocode) confirms the full body: the 5000
timer and zero angle, optional background delete and `ws_background` creation
with the `l`/`s` messages, the `m_values[5]` model block (`ws_editstring` /
`model`, `LoadResourceByName(1, modelPath)`, `flags |= 0x212`, animation, position,
rotation, `GetBounds` radius and `unk_128` zeroing), then the 21-row loop
deleting/creating `ws_editstring` label and value controls, the `i == 9`
`"A:%d on island: %s"` address text, and the `ws_button` `"Set"` control when
`g_fieldFlags[i] == 1`; every call, branch, field offset, event and handler
is present and returns 1.

The last 96.16 -> 100.00 gap was the model `GetBounds` call expression:
after `SERVICE::GetBounds` was aligned to its canonical reference signature
`float GetBounds(dword handle, float *outA, float *outB)`, passing the
animation handle and the two model bound arrays directly
(`GetBounds(anim, model->m_boundsB.v, model->m_boundsA.v)`) replaces the old
`reinterpret_cast<const float &>` / `PointerBitsToFloat` ABI-cast form.
That removes the register-allocation tie-break (`edi` zero constant / `ecx`
flags temp) and matches the reference instruction sequence at every
address. The function is now 100.00% (`0x10001b00`).

Naming recheck: the canonical decorated symbol
`?BuildFields@CHARACTER_EDITOR@@QAEHH@Z` confirms
`int __thiscall CHARACTER_EDITOR::BuildFields(int)`. No reference DLL string
anchors `BuildFields` or its parameter (the only module-name literal is
`CHARACTER_EDITOR.dll`); the reference body never reads the stack parameter
and all four call sites pass 0, so the existing semantic name `update` and
the signature are kept. No other identifier used by the body was renamed.

## Residues (compiler tie-breaks / source shape)

`CHARACTER_EDITOR::Init` closed to 100 (2026-12-17): the three 21-entry
handle arrays are initialized with explicit `for` loops (`m_labelHandles[i] =
-1`, etc.), which VC6 idiom-recognizes and lowers to `rep stosd` with `lea
edi` scheduled before `mov ecx,0x15`/`mov eax,esi`; `memset(m_values, 0, ...)`
remains the zero-fill form and keeps the reference `mov ecx; xor eax; lea edi`
order.

`CHARACTER_EDITOR::SaveCharacter` closed to 100 (2026-12-17): the NPC/Undead
classification uses the reference source form, a flat `strcmp` chain against
the literals `"NPC"` and `"Undead NPC"`. VC6 inlines each literal comparison
to a fixed-length `repe cmpsb` with direct `jne` branches and reuses `edx` for
the constants; the two literals are the reference `STRING` entities at
`0x1000a540`/`0x1000a544`.

`CHARACTER_DATA::DeserializeData` closed to 100 (2026-12-17): the trailing
experience loop now writes the bound directly as
`for (int i = 0; i < m_body.m_class + 1; ++i)`, and `m_body.m_class` is signed
`int`; this reproduces the reference `mov eax,[ebx+0x1cc]; lea edi,[eax+1];
xor esi,esi` setup, `esi`/`edi` loop-role assignment and signed `jl`/`jle`
comparisons.

`CHARACTER_TIME::CHARACTER_TIME` closed to 100 (2026-12-17): writing the six
`m_1C` assignments in ascending index order (`0,1,0,1,1,0`) and placing
`m_4C` before the `m_04[1..5]` day constants keeps the memset zero live in
`eax` while `1`/`-1` use `ecx`, matching the reference store schedule, pop
placement and 40-instruction body.

`CHARACTER_DATA::SerializeData` closed to 100 (2026-12-17): moving
`*size = 0x950` after the record copy blocks keeps `size` live across the
copies, so VC6 allocates it to `ebp` (pushed with `ebx`) and pushes
`esi`/`edi` only before the copy sequence, matching the reference's 93
instructions.

The remaining row has every reference statement, call, branch, field offset
and handler; the differences are instruction selection/register/scheduling
only.

1. **`CHARACTER_DATA::CalcExperience` 0.9189** - the reference reloads `level`
   from the stack argument for `int result = level` (`mov edi,[esp+0x14]`) and
   for the non-positive return (`mov eax,[esp+0x10]`); our build keeps `level`
   in `ebx` (`mov edi,ebx` / `mov eax,ebx`). Only those two instructions and
   the branch displacements differ; the `1.92f` loop and `__ftol` sequence are
   identical.
   - The reference instruction is reproduced exactly (37/37) by marking only
     those two reads volatile (`*(volatile int *)&level`), which bypasses C2's
     `pass_mark_register_candidates` / `compute_block_local_sets` candidate
     conversion and leaves the operand on the stack home. That qualifier is
     artificial and forbidden by the repository style rules, so it is not
     applied.
   - Compiler-source check (`MSVC6-decomp/c2`): the pseudo copy used by both
     `result = level` and `return level` (`op 0x15b`, lowered to `mov` by
     `lower_int_tuple`) is converted to `g_register_candidate_home` by
     `mark_operand_register_candidate`. `compute_block_local_sets` leaves a
     source operand on its memory home only when `operand->flags & 0x40`
     (set by `reader_load_value` for volatile loads), for a float/machine-op
     tuple, or for `op 0x5a/0x5b`; none applies to a plain non-volatile int
     copy. A local bound copy (`limit = level`) is folded before the candidate
     pass by CSE copy propagation (`number_assignment`,
     `find_available_copy_source`, `assign_expression_owners`) and any
     surviving copy live ranges are merged by `coalesce_copy_live_ranges`.
   - The reference prologue (`push ebx; mov ebx,[esp+0xc]; push esi`)
     confirms `ebx` is a non-volatile candidate reload: the scheduler can move
     it across the callee-save push, whereas a volatile load cannot be hoisted
     above the stack-writing push (hence the volatile-parameter variant stays
     36/37).
   - Clean variants that all compile to the same 35/37 body include: local
     bound/original copies (`int limit = level`, `const`/`long`/`unsigned`/
     `enum`/pointer locals), different declaration orders and scopes, result
     declaration vs assignment, inline/out-of-line definitions, callback-free
     pointer/reference aliases, zero-cost casts and identities, `for`/`while`/
     `do`/`while (true)`/`break` loop shapes, branch-order/ternary/nested
     `if` forms, and all tested optimizer/CPU flag variants (`/O1`/`/O2`/`/Ox`/
     `/Os`/`/Oz`, `/Oa`, `/Ob0/1`, `/Ol`, `/Op`, `/G3`-`/G6`). A helper or
     pointer-induced alias that emits no code is optimized away before the
     candidate pass.
   - A volatile parameter combined with a non-volatile local bound (`limit =
     level`) reproduces both direct stack loads but schedules `push esi`
     before `mov ebx,[esp+0xc]` (36/37), and still relies on artificial
     volatility.
   - Rechecked on 2026-12-22 with the target's exact flags (`/Od /Og /Oi /Ot
     /Oy /Ob2 /Gs /Gy /Ow`): pointer/reference aliases, cast addresses, struct
     member and union punning, inline reference/pointer helpers, ternary and
     neutral-expression initializers, and `while`/`for`/`switch` loop shapes
     all still fold to the same 35/37 body (`mov edi,ebx` / `mov eax,ebx`).
     C2 only leaves an integer copy source on its memory home when the operand
     carries the front-end volatile bit `0x40` or is not converted to a
     register candidate; clean C/C++ forms are folded or merged before
     `pass_mark_register_candidates`. No compliant source form reproducing
     the two stack reloads was found; the clean source stays at 91.89%.
   - The identical body also appears in `Boarding.dll` at `0x10006740`
     (`CBoarding` call site at `0x10006693`), confirming the generated shape is
     determined by the function's source/qualifiers rather than TU context.
   - The row is therefore recorded as a compiler-irreducible residue unless a
     compliant source form for the two non-candidate operands is found; every
     call, branch, field access and arithmetic operation already matches.
   - Compiler-source trace (2026-12-26): the only non-candidate memory
     operands are per-occurrence `flags & 0x40` (set by `reader_load_value`
     from IL `volatile` qualifiers) and symbols whose storage has
     `storage->flags5 & 0x40` (set by `compute_alias_points_to` when any
     volatile-classified operand of that storage exists). `pass_mark_register_candidates`
     then skips every operand of that storage. A volatile parameter plus a
     non-volatile local bound reproduces the stack loads but schedules
     `push esi` before `mov ebx,[level]` (36/37); the reference prologue
     order needs a non-volatile parameter load. Clean variants rechecked with
     the exact target flags (local qualifiers/const/register, cast and address
     identities, aggregate/memcpy copies, inline helper and wrapper forms, and
     a calling-convention/CPU flag sweep) all fold to the 35/37 register body.
     No compliant source form reaches the two memory reloads; only artificial
     `volatile` (on the two reads or the parameter) does.

## Audit notes

- Module code range `0x10001000..0x10004060`: no `code` or `unclassified`
  span, no strong structure-only start, no unexplained bytes; all in-range
  bytes are covered by the 44 reference bodies (or padding).
- The single weak outside-IDA structure start `0x100075ef` lies inside the CRT
  helper `___strgtold12` (0x1000714e) above the module range and is **0
  strong**; `blindspots` reports its one `gap-unexplained` with 0 non-padding
  bytes and all blind bytes are CRT/library/startup helpers.
- `ref_inventory --check-catalogue` exit 0 with no missing module body; the
  review list contains only the expected non-module/library bodies outside the
  module prefix (or library-classified stubs).

## Array-offset cleanup H1 (2026-12-30)

- `CHARACTER_EDITOR::SaveCharacter` (A15): removed `valuePtr`/`handlePtr` cursors;
  loop indexes `m_valueHandles[i]`/`m_values[i]` with
  `sizeof(m_valueHandles) / sizeof(m_valueHandles[0])`.
- Build: CHARACTER_EDITOR analysis rebuilt; reccmp --nolib all rows unchanged
  vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `CHARACTER_EDITOR.cpp`, `entity_data.cpp`, `idf.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Batch H6 boundary-helper residues (O3)

- `entity_data.cpp`: same attempted `PlayerSaveWrite`/`PlayerSaveRead` cursor helper in `PLAYER::SerializeData`/`DeserializeData` as `CORE/d_player.cpp`; it dropped `SerializeData` 1.0 -> 0.903226 and `DeserializeData` 1.0 -> 0.783784, so reverted. All CHARACTER_EDITOR rows unchanged vs `baseline-batchH6`.


## P5 named constants

- Touched files: `CHARACTER_EDITOR.cpp`, `CHARACTER_EDITOR.h`.
- `m_name` uses `MAX_PATH`; `m_values[21][0x104]` stays an edit-field capacity. J2 loops over `g_characterData.m_block.m_stats`, `g_ranks` and stats use `sizeof`.

## Style-rule audit (CHARACTER_EDITOR)

- Tree state: branch `main`, HEAD `ff3f1c47`; style-audit edits unstaged, index untouched.
- Scanner before (`%TEMP%\opencode\style-audit-before-m2.json`): candidate=24, likely_exempt=30, approved_exception=0 (r6 2, r8 22).
- Scanner after (`%TEMP%\opencode\style-audit-after-m2.json`): candidate=22, likely_exempt=30, approved_exception=0 (r8 22, all documented exceptions).
- Triaged: 2 fixed (r6 2), 22 retained exceptions.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 0 | 0 | - | - |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 0 | 0 | - | - |
| 4 asm/intrinsics | 0 | 0 | - | - |
| 5 goto | 0 | 0 | - | - |
| 6 names | 2 | 2 | fixed 2: virtual `Realize` parameters `a`/`b` -> `delta`/`viewportCode` in declaration and definition; vtable/ABI and body unchanged | `CHARACTER_EDITOR.h:26`; `CHARACTER_EDITOR.cpp:220`; `CHARACTER_EDITOR::Realize` 100.00% |
| 7 byte-walking | 0 | 0 | - | - |
| 8 magic/capacity | 22 | 22 | exception 22: structural dword cursor steps `cursor += sizeof(member) / sizeof(dword)` in `PLAYER::SerializeData`/`DeserializeData`; typed field blocks copied against fixed `PLAYER_SAVE` layout, not capacity constants | `entity_data.cpp:102,104,106,108,110,112,114,116,118,120,122,140,142,144,146,148,150,152,154,156,158,160`; same class as CORE §8.6; helper rewrite regressed rows in Batch H6 (`notes/character_editor.md`) |

- Retained exceptions (all documented in `docs/style-rules-audit.md` §8.17):
  - `entity_data.cpp:102-122,140-160` structural serialization dword cursor steps (22 `sizeof_array_division` rows) — fixed `PLAYER_SAVE` layout contract, instruction-identical sibling CORE `PLAYER::SaveRecord`/`LoadRecord`, helper/typed-cursor rewrite regressed 1.0 -> 0.903226/0.783784.
- New constants: none.
- Renames: `CHARACTER_EDITOR::Realize` parameters `a`/`b` -> `delta`/`viewportCode`.
- Original-engine bug references: none new. GOG patches: none.
- Cross-module checks: `CHARACTER_EDITOR.h`/`CHARACTER_EDITOR_data.h` are included only by CHARACTER_EDITOR sources; only CHARACTER_EDITOR rebuilt.
- Mandatory checks:
  - `build.ps1 -Target CHARACTER_EDITOR`: accepted+analysis OK (`pwsh 7`).
  - `build_debug_vc6.py --target CHARACTER_EDITOR --skip-build`: `.text 0x7716` on both sides.
  - reccmp --nolib: 44/44 implemented, Accuracy/Progress 99.82% (pre-existing `PLAYER::CalcExperience` 91.89% residue unchanged), all report rows equal baseline (0 matching/diff/recomp differences).
  - datacmp: 7 variables, 0 issues; verexp: empty; reccmp-vtable: 5/5 100%; annotations lint: clean; git diff --check: clean; pytest: 177 passed; EOL: C/C++ CRLF, notes LF.
- Open questions/residues: none new; one pre-existing open row unchanged.
