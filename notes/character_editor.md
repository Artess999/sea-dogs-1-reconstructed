# CHARACTER_EDITOR - first pass record

Status: **IN PROGRESS** (2026-12-17). First pass done: **44/44** module
bodies implemented and matched (`Implemented == function_count`); `datacmp`
**185 variables / 0 issues**; `verexp` empty; all **5 vtables 100%**; PE
missed-method audit clean in the module code range. Thirty-eight function rows
are exact; six rows are open compiler codegen tie-breaks/source-shape residues
(register allocation, constant register choice, stack reload, inlined
memcmp/strcmp expansion and branch scheduling), with every reference call,
branch, field offset, event and handler present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.80%**, Progress **98.80%**, Implemented **100.00% (44 / 44)** |
| exact rows | **38 / 44** function rows at 1.0; **5 / 5** vtables at 100.00%; 6 open rows listed below |
| `reccmp-datacmp --all --verbose` | **185 variables, 0 issues** |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `Entity` `0x100090c0`, `CHARACTER_TIME` `0x100090e4`, `CHARACTER_EDITOR` `0x100090e8`, `CHARACTER_IDF` `0x10009134`, `CHARACTER_DATA` `0x1000913c` |
| `.text` | ref **`0x771c`**, accepted/analysis **`0x7726`**; analysis parity `.text 0x7726 bytes on both sides` (`build_debug_vc6.py --target CHARACTER_EDITOR`) |
| `.rdata` | ref **`0xa69`**, accepted **`0x9a9`** (analysis **`0x9c9`** from the debug-directory shift) |
| `.data` | ref virtual **`0x20d8`**, ours **`0x1f98`**; all **185** annotated module globals (strings, pointer tables, months, rank/field tables, `g_textBuffer`, `g_characterData`) match at their reference addresses; remaining size is CRT/library data closure |
| `.reloc` | ref **`0x8ee`**, ours **`0x82e`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x5) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`LIB-DIFF`** (ref 8 entries / ours 7, ref-only `0x0c1c7b` product 12 build 7291 x1; count diffs `0x10000` 49/48, `0xa1fe8` 51/43; `0x0b/8447` x5 match on both) |
| target row | `tools/recon/targets.json`: minimal one-line cflags change from `[]` to `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; `/Ob2` reproduces the compiler static-init bodies and folded scalar-deleting destructors |
| structure audit | module range `0x10001000..0x10004060` (first module `FUNCTION` to first `LIBRARY`): no `code`/`unclassified` span in the range and no strong structure-only start; the first unexplained span is `0x10005800` (CRT, above the module range); the only outside-IDA structure start is one weak start at `0x100075ef` inside CRT `___strgtold12` (**0 strong**); `structure_only_strong: 0` |
| `blindspots` | 162 procedures, 64 annotated at start / 0 interior-only; `gap-unexplained: 1 (0 with non-padding bytes)`, blind 98 procedures / 15625 bytes (all CRT/library/startup); Ghidra 134 procedures / 134 same-start / 28 IDA-only / 0 Ghidra-only; span classes padding 2384B/21s, data 112B/4s, code 27B/1s, unclassified 91B/8s (all outside module range) |
| catalogue | `ref_inventory --check-catalogue`: exit 0, **no missing module body**; annotation has **44 FUNCTION**, **20 LIBRARY**, **185 GLOBAL**, **5 VTABLE** markers |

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
| 0x100010e0 | `CHARACTER_EDITOR::Init` | `?Init@CHARACTER_EDITOR@@UAEKPAX@Z` | 98.03 |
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
| 0x100029e0 | `CHARACTER_EDITOR::SaveCharacter` | `?SaveCharacter@CHARACTER_EDITOR@@QAEKXZ` | 93.08 |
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
| 0x10003bc0 | `CHARACTER_TIME` ctor | `??0CHARACTER_TIME@@QAE@XZ` | 79.01 |
| 0x10003c50 | `CHARACTER_DATA` ctor | `??0CHARACTER_DATA@@QAE@XZ` | 100 |
| 0x10003d10 | `CHARACTER_DATA` scalar deleting dtor | `??_GCHARACTER_DATA@@UAEPAXI@Z` | 100 |
| 0x10003d40 | `CHARACTER_DATA::Serialize` wrapper | `?Serialize@CHARACTER_DATA@@QAEPAXPAH@Z` | 100 |
| 0x10003d50 | `CHARACTER_DATA::Deserialize` wrapper | `?Deserialize@CHARACTER_DATA@@QAEHPAX@Z` | 100 |
| 0x10003d60 | `CHARACTER_DATA::CalcExperience` | `?CalcExperience@CHARACTER_DATA@@QAEHH@Z` | 91.89 |
| 0x10003dc0 | `CHARACTER_DATA::SerializeData` | `?SerializeData@CHARACTER_DATA@@QAEPAXPAH@Z` | 92.39 |
| 0x10003ef0 | `CHARACTER_DATA::DeserializeData` | `?DeserializeData@CHARACTER_DATA@@QAEHPAX@Z` | 92.79 |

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

- All module strings/months/rank/field/format tables are named global `char[]`
  objects in `data.cpp` in exact reference address order; `g_characterData`
  and `g_textBuffer` are likewise placed at their reference addresses. This
  keeps `datacmp` at 185 variables / 0 issues and validates every string by
  name. The two NPC comparison strings at `0x1000a540`/`0x1000a544` are the
  reference pooled string literals represented as `g_strNpcSave`/
  `g_strUndeadNpcSave`.
- Key layouts in `CHARACTER_EDITOR.h`:
  - `CHARACTER_EDITOR : Entity` (0x1880 bytes): VAPI at `+0x084`, extra
    handle at `+0x088`, world service at `+0x08C`, `m_name[0x104]` at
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
    `m_A58/m_A5C` at the end. `CHARACTER_DATA_RECORD` is the 0x950-byte
    on-disk layout in `SerializeData`/`DeserializeData`; the cursor walks the
    fields sequentially with a typed `dword *` pointer, matching the
    reference `rep movsd`/`add eax` sequence in the same order.
  - `CHARACTER_TIME` (0x5C bytes): three 6-dword blocks at `+0x04/+0x1C/
    +0x34`, float 1.0 at `+0x4C`, `-1` at `+0x50`, zero at `+0x54/+0x58`.
  - `CHARACTER_MODEL` (0x158 bytes), `CHARACTER_ISLAND_INFO` (0x48 bytes),
    `CHARACTER_DATA_*` sub-blocks, `CHARACTER_IDF_FIELD`/`CACHE`, and the
    `CHARACTER_MESSAGE_CURSOR` union used for the 0x38D message payload.
- `CHARACTER_IDF::Open` uses a standard error-exit `goto fail` so the null
  handle and failed `ReadFile` share the reference's tail-merged return block.
  `FindRecord`/`GetField` use the reference's loop shape (`for` over
  `m_fieldCount` with `m_fields[i]` indexing) and match 100; `ProcessMessage`
  specialises the `m_page == 5` branch to `m_values[5]`, matching 100.

## Residues (compiler tie-breaks / source shape)

All six rows have every reference statement, call, branch, field offset and
handler; the differences are instruction selection/register/scheduling only.

1. **`CHARACTER_EDITOR::Init` 0.9803** - the three `memset(..., -1, 0x54)`
   expansions are instruction-identical except scheduling of `lea edi,[ebx+1a0]`
   vs `mov ecx,0x15`: the reference emits `lea edi` first, VC6 in our build
   emits `mov ecx` first (same for the following `+0x1F4` / `+0x248` blocks).
   Tried explicit loops and different memset value/size forms; loops become
   real loops and the memset order remains a scheduler tie-break. `mov eax,esi`
   and the scalar stores are identical.
2. **`CHARACTER_EDITOR::SaveCharacter` 0.9308** - only the NPC/Undead string
   classification block differs. The reference source used the pooled string
   literals `"NPC"` / `"Undead NPC"`, so VC6 turns `strcmp` into `repe cmpsb`
   with direct `jne` branches and reuses `edx` for the constants. In this
   reconstruction the same bytes live in `data.cpp` as named arrays
   (`g_strNpcSave`/`g_strUndeadNpcSave`), so the `memcmp` inline produces an
   `sbb` materialisation and different constant/temporary registers. The value
   copy loop (with `++handle` before `value +=`), rank search, serialization,
   `wsprintf`, file open/write/free and return paths match.
3. **`CHARACTER_TIME::CHARACTER_TIME` 0.7901** - the same residue recorded for
   the accepted `TACTICLOGIC` module: the reference holds the constant `1`
   (and then `-1`) in `ecx` while keeping zero in `eax`; our build uses `eax`
   for `1`/`-1` and re-materialises zero with `xor eax,eax`, with the matching
   store order and pop placement shifted by one instruction. All three
   `rep stosd` zero fills and every field store are present.
4. **`CHARACTER_DATA::CalcExperience` 0.9189** - the reference reloads `level`
   from the stack argument for `int result = level` (`mov edi,[esp+0x14]`) and
   for the non-positive return (`mov eax,[esp+0x10]`); our build keeps `level`
   in `ebx` (`mov edi,ebx` / `mov eax,ebx`). Only those two instructions and
   the branch displacements differ; the `1.92f` loop and `__ftol` sequence are
   identical.
5. **`CHARACTER_DATA::SerializeData` 0.9239** - the `size` argument is
   allocated to `esi` by our build (pushed at entry) instead of the reference's
   `ebp` (pushed with `ebx`; the reference pushes `esi`/`edi` only before the
   copy sequence). This shifts the two stack pushes and the `*size = 0x950`
   store relative to `push edi`; all sequential header stores, `rep movsd`
   blocks, offsets, sizes and return value match. Tried local result/record
   aliases and declaration orders; VC6 keeps choosing `esi` for the parameter.
6. **`CHARACTER_DATA::DeserializeData` 0.9279** - the entry tag check and every
   sequential copy now match 100. Only the trailing inlined experience loop
   swaps register roles: reference keeps `i` in `esi` and `cycles` in `edi`
   (`mov eax,[ebx+0x1cc]; lea edi,[eax+1]; xor esi,esi`), our build uses
   `mov esi,[ebx+0x1cc]; xor edi,edi; inc esi` with `i` in `edi`/`cycles` in
   `esi`. The signed `jl` loop, `0xbb8`/`1.92f`/`__ftol` sequence and final
   `m_84 = value` store are identical. Tried declaration order, `for`/`while`/
   `do-while` and signed/unsigned variants; register assignment is a tie-break.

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
