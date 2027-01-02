# ISLAND - first round record

Status: **CLOSED** (2026-12-26). **40/40** catalogued module bodies
implemented and matched (`Implemented == function_count`);
`datacmp` **5 variables / 0 issues**; `verexp` empty; all **6 vtables 100%**;
PE structural audit clean in the module range. All forty function rows are
exact (100.00%).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented **100.00% (40 / 40)** |
| exact rows | **40 / 40** function rows at 1.0 + **6 / 6** vtables at 100.00% |
| `reccmp-datacmp --all --verbose` | **5 variables, 0 issues** (all module globals/strings MATCH: `g_iniKeyDelim`, `g_unusedConst64A/B/C`, `g_defaultStrings`; the `.def` literal at `0x1000a140` is a STRING marker, not a GLOBAL) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **6 tables, 100%**: `GAME_ENTITY` `0x100090c0`, `Entity` `0x100090ec`, `ISLAND` `0x10009110`, `IDF` `0x1000916c`, `GAME_DATE` `0x10009174`, `PLAYER` `0x10009178` |
| `.text` | ref **`0x75ec`**, accepted/analysis **`0x75da`** (-0x12 bytes; analysis parity equal) |
| `.rdata` | ref **`0xa7f`**, accepted **`0xa7f`** equal size (constants/vtable block at `0x100090c0..0x1000919b`; exact tables 100), analysis **`0xa8f`** (debug-directory shift) |
| `.data` | ref virtual **`0x2418`**, accepted/analysis **`0x2338`**; module initialized block `0x1000a030..0x1000a20b` is byte-identical to the reference, including forward string order and dead format data; remaining size difference is CRT/library closure |
| `.reloc` | ref **`0x90a`**, ours **`0x776`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x5) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`LIB-DIFF`** (ref-only `0x0c1c7b` product 12 build 7291 x1; count diffs `0x10000` 50/48, `0xa1fe8` 68/58, `0xe1c83` 16/14, `0x131f62` 7/5) |
| target row | `tools/recon/targets.json`: `libs` `winmm.lib` (`timeGetTime`); cflags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`. `/Ob2` is reference-required: without it the `IDF`/`PLAYER` scalar deleting destructors are calls instead of inlined bodies (IDF scalar dtor 37.50 -> 100, vtable rows drop otherwise). `/Ow` is reference-required for scheduling (`IDF::LoadIndex` 97.44 -> 100, and it also improves `ISLAND::Init`, `LoadModels`, `FortYouCanEnter`, `FortAssault` without regressing any row) |
| analysis parity | `.text 0x75da bytes on both sides` (`build_debug_vc6.py --target ISLAND --skip-build`) |
| structure audit | module range `0x10001000..0x10003070`: only span `0x10002239` size 3 **padding** (gap after walked body); no `code`/`unclassified`, no strong structure-only start; all other spans are CRT/library at or above `0x10003070`; `blindspots`: `gap-unexplained: 2 (0 with non-padding bytes)`, 3 outside-IDA starts (0 strong), Ghidra 155 procedures / 155 same-start / 30 IDA-only / 0 Ghidra-only |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target ISLAND`: **185** bodies,
**39 module**, **146 library**, **0 unknown**; export `0x100014c0` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The catalogue has **40 FUNCTION**
markers, **13 LIBRARY** markers, **5 GLOBAL** markers, **46 STRING** markers
and **6 VTABLE** markers.

- The 39 inventory module bodies are all marked.
- `0x10001210` (`nullsub_1`, 1 byte `ret`) is the empty `LOCALIZED_PATH`
  destructor; the inventory name heuristic puts it in `library`, but the
  module destructor calls it. It is catalogued `FUNCTION` with symbol
  `??1LOCALIZED_PATH@@QAE@XZ` and matches 100.
- `0x100032b5` is the CRT `_srand` body pulled by the module's `srand` call;
  IDA left it unnamed and `ref_inventory` counted it as module. It is
  catalogued `FUNCTION` with symbol `_srand` (our CRT body) and matches 100.
- The review list of non-module markers is exactly `nullsub_1` plus the 13
  CRT/library bodies marked `LIBRARY` (including `__DllMainCRTStartup@12`).

### Function map

| ref address | body | catalogue symbol | row |
|---|---|---|---:|
| 0x10001000 | `GAME_ENTITY::GAME_ENTITY` ctor | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | scalar deleting dtor (shared Entity/base body) | `??_EGAME_ENTITY@@UAEPAXI@Z` | 100 |
| 0x10001070 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001080 | folded `xor eax,eax; ret 8` (Entity Realize) | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001090 | folded `xor eax,eax; ret 4` (Entity ProcessMessage) | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x100010a0 | folded `xor eax,eax; ret 0c` | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x100010b0 | base `Init`: `m_flags=0x10` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | base folded `return 0` (ProcessMessage) | `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z` | 100 |
| 0x100010d0 | base `SetAllValues` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001120 | base `SetValue` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001140 | base `Realize` (`mov eax,1; ret 8`) | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | `FindMarker` (`#`/space scanner) | `FindMarker` | 100 |
| 0x10001210 | empty `LOCALIZED_PATH` dtor | `??1LOCALIZED_PATH@@QAE@XZ` | 100 |
| 0x10001220 | `LOCALIZED_PATH` ctor (cwd + slash + dirs + interface.ini) | `??0LOCALIZED_PATH@@QAE@PBD00@Z` | 100 |
| 0x10001300 | `LOCALIZED_PATH::ResolveIni` (`#key#` -> INI lookup) | `?ResolveIni@LOCALIZED_PATH@@QAEXPAD@Z` | 100 |
| 0x10001480 | `LOCALIZED_PATH::GetKey` (`#%s#` + resolve) | `?GetKey@LOCALIZED_PATH@@QAEPADPBD@Z` | 100 |
| 0x100014c0 | export `CreateEntity` (`new ISLAND`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001520 | `ISLAND::Init` (services, seed, event 3013, path info) | `?Init@ISLAND@@UAEHPAX@Z` | 100 |
| 0x10001670 | `ISLAND` scalar deleting dtor (free models, fort data, path) | `??_EISLAND@@UAEPAXI@Z` | 100 |
| 0x100016e0 | `ISLAND::Execute` (clip flag update from fort indices) | `?Execute@ISLAND@@UAEJK@Z` | 100 |
| 0x10001740 | `ISLAND::ProcessMessage(dword,dword,dword)` stub | `?ProcessMessage@ISLAND@@UAEJKKK@Z` | 100 |
| 0x10001750 | `ISLAND::ProcessMessage(unsigned char *)` (25/14/512/513/0x2000, cursor walk) | `?ProcessMessage@ISLAND@@UAEJPAE@Z` | 100 |
| 0x100019e0 | `ISLAND::LoadModels` (.def load, model/ship entities, forts, flags) | `?LoadModels@ISLAND@@QAEHXZ` | 100 |
| 0x10002270 | `ISLAND::LoadContext` (event 3023, state compare, script list) | `?LoadContext@ISLAND@@QAEXPAD@Z` | 100 |
| 0x10002500 | `ISLAND::FortYouCanEnter` (message, white flags, state sync) | `?FortYouCanEnter@ISLAND@@QAEXXZ` | 100 |
| 0x100026c0 | `ISLAND::FortAssault` (message, flag entities, state sync, strength) | `?FortAssault@ISLAND@@QAEXXZ` | 100 |
| 0x100028e0 | `IDF` ctor | `??0IDF@@QAE@XZ` | 100 |
| 0x10002930 | `IDF` scalar deleting dtor | `??_GIDF@@UAEPAXI@Z` | 100 |
| 0x100029b0 | `IDF` destructor body | `??1IDF@@UAE@XZ` | 100 |
| 0x10002a20 | `IDF::Open` | `?Open@IDF@@UAEHPBD@Z` | 100 |
| 0x10002af0 | `IDF::Close` | `?Close@IDF@@QAEXXZ` | 100 |
| 0x10002b50 | `IDF::LoadIndex` | `?LoadIndex@IDF@@QAEHXZ` | 100 |
| 0x10002c20 | `IDF::LoadRecord` (32-entry cache) | `?LoadRecord@IDF@@QAEHH@Z` | 100 |
| 0x10002e00 | `IDF::FindField` | `?FindField@IDF@@QAEPBDHPBD@Z` | 100 |
| 0x10002e70 | `GAME_DATE` ctor | `??0GAME_DATE@@QAE@XZ` | 100 |
| 0x10002f00 | `GAME_DATE` scalar deleting dtor | `??_GGAME_DATE@@UAEPAXI@Z` | 100 |
| 0x10002f20 | `PLAYER` ctor (regions/values/links) | `??0PLAYER@@QAE@XZ` | 100 |
| 0x10002fe0 | `PLAYER` scalar deleting dtor | `??_EPLAYER@@UAEPAXI@Z` | 100 |
| 0x10003010 | `PLAYER::GetSkill` | `?GetSkill@PLAYER@@QAEHH@Z` | 100 |
| 0x100032b5 | CRT `_srand` body called from `ISLAND::Init` | `_srand` | 100 |

## Object and data layout

- `GAME_ENTITY : Entity` (0x158 bytes) has the standard v1 entity layout:
  `+0x04 m_id, +0x0c m_flags, +0x10 m_handle, +0x18=1, +0x28, +0x40,
  +0x50 PLAYER*, +0x84 matrix[16], +0x104[3], +0x11c/120/124,
  +0x140 value[6]`.
- `ISLAND : GAME_ENTITY` (0x3a0 bytes): `+0x158 VAPI*, +0x15c SERVICE*
  (render/context 2), +0x160 SERVICE* (context 3), +0x168 island id,
  +0x16c LOCALIZED_PATH*, +0x170 models dir[0x100], +0x270 models id[MAX_PATH],
  +0x374 ISLAND_MODEL*, +0x378 count, +0x37c main model id, +0x380=1000,
  +0x384..38c range block, +0x390 special, +0x394 event-3013 context,
  +0x398 owned PLAYER*, +0x39c fort index`.
- `LOCALIZED_PATH` (0x700 bytes): `+0 m_dir[0x100], +0x100 m_key[0x400],
  +0x500 m_ini[0x100], +0x600 m_language[0x100]`.
- `IDF` (0x222c0 bytes) is the binary IDF reader: header +4/+8/+c,
  field count +0x10, 32 x 132-byte fields +0x14, cache control +0x1094,
  cache ids +0x10a0, 32 cached blocks +0x1120, handle +0x221a0, filename
  +0x221ac, offset/key tables +0x222b0/+0x222b4, last field index +0x222bc.
- `GAME_DATE` (0x5c bytes) holds the three 6-dword blocks at
  `+0x04/+0x1c/+0x34`, float 1.0 at +0x4c, -1 at +0x50.
- `PLAYER : Entity` (0xa60 bytes) holds `m_time` at +0xb0,
  region1 +0x178 (incl. name +0x198, index +0x1c8/+0x1cc, 18-dword block
  +0x468), state +0x4d4 (name +0x4f8, value +0x520, strength +0x524/+0x52c,
  zero arrays +0x780/+0x7fc), values +0x83c (9 dwords + base +0x860, 6
  links +0xa40), `m_rigFlags` at +0x7ec, tail +0xa58/+0xa5c. `GetSkill` returns
  signed `int` (`?GetSkill@PLAYER@@QAEHH@Z`); reference
  `FortAssault` converts its result with signed `fild dword`.
- Engine API slots used: v06 `+0x18` (load texture), v31 `+0x7c` (game
  info/language name), v35 `+0x8c` (create named entity), v40 `+0xa0`
  (entity pointer), v42 `+0xa8` (find entity id), v46 `+0xb8` (event
  returning pointer/dword), v47 `+0xbc` (event returning dword), v50/v59
  `+0xc8/+0xec` (service context), v60 `+0xf0` (event/world object),
  v81 `+0x144` (parent link); service v01 `+0x04` (`islandhit`),
  v06 `+0x18` (texture), v19 `+0x4c` (geometry/placement query). Events use
  `"s"` (size,ptr), `"ss"` (two 12-byte blocks), `"lss"` (long, two
  blocks), `"fsll"` (float, int, 12-byte block, int, int), `"bw"`, `"b"`,
  `"bf"` (double 4.5).
- Module `.data` markers are 5 `GLOBAL` entries (`g_iniKeyDelim[2]` at
  `0x1000a05c`, the three dead `g_unusedConst64A/B/C` dwords at
  `0x1000a07c/0x1000a080/0x1000a084`, and the zero-filled
  `g_defaultStrings[28]` at `0x1000ae40`) and 46 `STRING` entries covering the
  path/INI format tables, island strings/types `0x1000a0c8..0x1000a208`, and
  the `.def` literal at `0x1000a140` used by `LoadModels`. All 5 variables
  MATCH in `datacmp`; the module initialized `.data` block is byte-identical
  to ref.

## Residues

None: all 40 function rows are at 100.00% and all 6 vtables at 100.00%.

Closed: **`LOCALIZED_PATH::ResolveIni`** (91.76 -> 100) — restored the shared
MAP `ResolveTemplate` source shape: the file-local `__inline ExtractIniToken`
helper (`if (!source || !out || !delim) return 0;` plus the `remaining--`
loop and `remaining > 0 ? source + 1 : source` result), `cursor = source`
initialized after the clear and before `FindMarker`, and `const char *next`
holding the helper result before `cursor = next`. That yields the reference
`0xc04` frame with `this` spilled to `[esp+4]`, the `source`/marker loads
after `rep stosd`, direct `call dword ptr [GetPrivateProfileStringA]`, and
EBX for the inline `strcat` length. Canonical symbol
`?ResolveIni@LOCALIZED_PATH@@QAEXPAD@Z` confirms `void ResolveIni(char *source)`;
no reference string mentions the method or helper, so the semantic names are
kept.

Closed: **`ISLAND::ProcessMessage`** (95.56 -> 100) - the two trailing
payload words are kept in the local `dword extraValues[2]` array instead of
separate scalar locals. VC6 forward propagation otherwise moves single-use
scalar locals into the variadic `Send_Message` arguments in right-to-left
order, which defeats register reuse and the reference block-copy schedule;
the two-element array preserves the source order (`extraValues[0]`, then
`extraValues[1]`), so the allocator colours them to `esi` and `edx`, the
block copy to `esi`/`eax`, and the call vtable to `edi`, matching the whole
652-byte reference body. All statements, branches, events and offsets are
unchanged.

Closed: **`ISLAND::LoadModels`** (98.62 -> 100) - moving the `posA[3]` and
`posB[3]` local declarations to function scope restores the reference
scheduler ordering of the six `rec->pos*` load/store pairs (each load stays
adjacent to its stack store) without changing any instruction, register or
stack offset; the original VC6 source declared these shared loop temporaries
at function scope.

Closed: **`ISLAND::LoadContext`** (51.83 -> 100) — accessing `m_worldFort`
directly (no local cached across calls) removes the `this` stack spill and
matches the event 3023 block; the script search is an indexed `while`
(`scriptIndex < scriptList->count`) that strength-reduces to the `edi`
record pointer without loop rotation; the strength branch is ordered
`< 5` first; and the flag guard uses the reference's precedence form
`if (!fortContext->m_extraState.m_flags & 1)`, which compiles to
`cmp edx,edi; sete cl; test cl,1` (see `docs/original-engine-bugs.md` #9).

Closed: **`FindMarker`** (52.76 -> 100) — copied the accepted
`DIALOG_TERMINAL` / `ABORDAGE_LOADER` / `FORT_CANNON` `goto fail`/`goto found`
source idiom (including the dead-path `spilledLength` local), producing the
exact 177-byte reference body and retaining the `#`/space scanner semantics.

Closed: **`ISLAND::Init`** (56.59 -> 100) — the three consecutive zero stores
at `+0x11C..+0x124` are an inline `memset(&unk_11C, 0, 12)` (`lea ecx` +
three `mov [ecx+...], eax`), which keeps the zero constant in `eax` and frees
`edi` for the vtable/`gameInfo`, eliminating the extra `ebx` save and
restoring the reference callee-saved roles, branch layout and `new LOCALIZED_PATH`
allocation block.

Closed: **`GAME_DATE::GAME_DATE`** (79.01 -> 100) — the
reference assignment order is `unk_04[0]=60000`, `unk_4C=1.0f`, the four
remaining time-unit constants, `unk_1C` in field order (0,1,0,1,1,0),
`unk_04[5]=-1`/`unk_50=-1`, then `unk_54=0`/`unk_58=0`; this keeps the zero
constant in `eax` and reuses `ecx` for `1`/`-1`, matching the 40-instruction
reference exactly (same form as `FANTOMS`' `FantomTime`).

## Audit

`blindspots --module ISLAND`: 185 reference procedures, 53 annotated at
start, 0 interior-only, 0 documented-unannotated; `gap-unexplained: 2` with
**0 non-padding bytes**; Ghidra 155 procedures / 155 same-start / 30
IDA-only / 0 Ghidra-only; outside-IDA 3 starts, **0 strong**. The two
gap-unexplained entries are CRT/library padding/data (`0x10002239` is the
3-byte padding gap inside the module range; the other is CRT).

`structure_audit --module ISLAND`: in the module range
`0x10001000..0x10003070` the only span is `0x10002239` size 3 classified
**padding**; there are no `code`, `unclassified` or `padding` code spans
outside that and no `structure_only_strong` starts. All other unexplained
spans are CRT/library at `>= 0x10003070`.

## Source files

`sd1_source/ISLAND/ISLAND.h`, `a_base.cpp` (base class + folded Entity
stubs), `b_path.cpp` (path/INI helper + `FindMarker`), `c_island.cpp`
(ISLAND entity, loader, fort helpers), `d_idf.cpp` (binary IDF reader),
`e_fort.cpp` (`GAME_DATE`/`PLAYER`). `tools/recon/targets.json`
ISLAND row adds `winmm.lib` and the SP3 release-equivalent cflags above.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__allmul` (`llmul.obj`), `__allshl` (`llshl.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0x75ea` accepted/analysis vs ref
`0x75ec`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: ISLAND: acc 100.00->99.96 (d=-0.04) rows=46->46 fc=40->40 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10001750 match ISLAND::ProcessMessage(unsigned char *):1.0000->ISLAND::ProcessMessage(unsigned char *):0.9822

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **100.00%**, Progress **100.00%**, Implemented **40/40**; rows vs `baseline-batchG`: no score regression.
- `ISLAND::ProcessMessage` restored by the typed cursor pointer forms; row matches baseline.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_path.cpp`, `c_island.cpp`, `d_idf.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Format naming

- DEF record type 201 remains `ISLAND_DEF_TYPE_MODEL_ALT = 201`: in the 97-`.def`/3121-record sample set, type 201 occurs only in 4 ship `.def` files (`Mf_Bark.def`, `Shnyava.def`, `Vasa.def`, `sloop_No_Cannon.def`; 31 records, names `*_Rey_*.clf`) and in no island `.def` file (0 records), so a ship-only `REY` name is not justified for ISLAND. Type 206 is `ISLAND_DEF_TYPE_MODEL_PATCH = 206`: `*_Patch*` records occur in both ship and island `.def` files (e.g. `FreeIsland.def`, `NetIsland.def`, `Si.def`, `Toir.def`, `CostaSi.def`, `city_test.def`, `costa.def`, `sinistra.def`). In `ISLAND::LoadModels`, the first switch maps 200/201/206 to `typeName = "model"`, but the second setup switch handles only `ISLAND_DEF_TYPE_MODEL` (200); 201 and 206 fall into its `default` branch. Enum values and layout are unchanged; the `ISLAND_DEF_RECORD` fields `subtype`/`parent` are untouched.

## Style-rule audit (ISLAND)

- Tree state: branch `main`, HEAD `fa18cd7f`; unstaged batch S-2 edits (SM-04).
- Scanner: `python tools\recon\style_rules_scan.py --module ISLAND --include-exempt --json %TEMP%\opencode\style-audit-after-s2.json`
- Summary: before candidate=4 (r1 2, r7 1, r8 1) -> after candidate=1 (r8 1); fixed 3, retained documented exception 1. Final global scan candidate 468; ISLAND candidate 1.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 2 | 2 | fixed 2 | `b_path.cpp:100` `const_cast<char *>(&source[1])`/`const_cast<char *>(source)`; `c_island.cpp:41` outer `reinterpret_cast<PLAYER *>` around `Send_Message` result (false-positive `-1` argument) |
| 2-6 | 0 | 0 | - | - |
| 7 byte-walking | 1 | 1 | fixed 1 | `b_path.cpp:100` `&source[1]` typed char indexing |
| 8 magic/capacity | 1 | 1 | exception 1 (`records[1]`) | `ISLAND.h:74` flexible-tail `ISLAND_SCRIPT_RECORD records[1]` after count header (8.1/8.3/8.24/8.44) |

- Retained exceptions (documented in 8.44):
  - `ISLAND.h:74` `ISLAND_SCRIPT_LIST::records[1]` classic flexible-tail layout placeholder.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `ISLAND.h` unchanged and included only by ISLAND sources; only ISLAND rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x75da` bytes on both sides.
  - reccmp --nolib: 40/40 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 6/6 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none (100.00%).

## Original bug fixes in touched functions (2027-01-02)

- #9: `ISLAND::LoadContext` tests `!(m_rig.m_rigFlags & PLAYER_RIG_FLAG_DAMAGE_INITIALIZED)` so bit 0 controls the reset; covered by `test/behavior/test_island_context.cpp`. `ISLAND` rebuilt clean.

## Original bug fixes (2027-01-02)

- #100: Validate parent indices against m_modelCount, resolve terminated roots, and break no-progress cycles; guard linking parent index range.
- #101: Check header/record ReadFile results, reset m_modelCount on failed header, and close handles/free partial allocations on all early failure paths.
- #244: `GAME_VECTOR_COMPONENT_COUNT` (3) and `GAME_ENTITY_VALUE_COUNT` (6) constants added; all `GAME_ENTITY::SetValue` implementations reject out-of-range indices returning 0; `ENGINE_API_OBJECT::SetValue` bounds camera params.
- #414: Clean up handle/allocations on IDF Open/LoadIndex failures, bound filename copy, validate header/records, reject negative records, update m_currentRecord on cache hits.
- `MSG_ENGINE_SET_DATA` clamps model ID copy length and `LoadModels` builds `m_modelsDir` with `_snprintf` (#87).
