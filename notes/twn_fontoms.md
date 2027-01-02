# twn_fontoms - town font/chicken entity

Status: **CLOSED** (2026-12-23). reccmp closure reached: **36/36**
catalogued module bodies implemented and matched
(`Implemented == function_count`), Accuracy **100.00%**, Progress **100.00%**;
`datacmp` **12 variables / 0 issues**; `verexp` empty; all four vtables
**100%**; PE structural missed-method audit clean in the module code range.
All 36 function rows are exact raw 100%.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented **36 / 36** (`function_count` 36) |
| exact rows | **36 / 36** function rows at raw 100%; 4 / 4 vtables 100%; no residues |
| `reccmp-datacmp --all --verbose` | **12 variables, 0 issues**, all MATCH: `g_dist2`, `g_zeroF`, `g_nearDist`, `g_farDist`, `g_oneF`, `g_traceRadius`, `g_halfD`, `g_pi6F`, `g_turnStep`, `g_turnMul`, `g_slowScale`, `g_speedScale` |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **4 tables, 100%**: `GAME_ENTITY` `0x100090b8`, `Entity` `0x100090e4`, `IDF` `0x10009108`, `TWN_FONTOMS` `0x10009110` |
| `build_debug_vc6.py` | `.text 0x7646 bytes on both sides` (accepted vs analysis) |
| `.text` | ref **0x764c**, accepted/analysis **0x7646** (-0x6); module prefix ref `0x10001000..0x10002dfd` |
| `.rdata` | ref **0x984**, accepted **0x994** (+0x10), analysis **0x9b4** (debug directory +0x20); module constants `0x3c` bytes at ref `0x10009140..0x1000917b` byte-identical; module vtable block `0x100090b8..0x1000913b` same size/order with only relocated function pointers differing; +0x10 is CRT/import closure |
| `.data` | ref **0x2398**, accepted/analysis **0x2358** (-0x40); module string block **0x22c bytes byte-identical** at ref `0x1000a034` / ours `0x1000a030` (-4 CRT prefix shift); remaining size difference is CRT/library data |
| `.reloc` | ref **0x85e**, ours **0x840** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472, `CL` 12.00.8168, `LINK` 6.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; **3** module objects `0x0b/8447` matching ref x3; Rich **LIB-DIFF**: ref-only `0x0c1c7b` x1 (LNK 5.12), count diffs `0xa1fe8` 63/60 (three fewer CRT C objects), no other differences |
| target flags | `["/Od", "/Og", "/Oi", "/Ot", "/Oy", "/Ob1", "/Gs", "/Gy", "/Ow"]` added in `tools/recon/targets.json`; `/Ob2` was tested and rejected (dropped Implemented to 30/36 through ICF name changes and lowered Realize to 40.79), default `/O2` scored 92.36 with LoadActions 50.67 |
| structure audit | module range `0x10001000..0x10002e00`: **0** spans; `structure_only_strong` empty; 1 outside-IDA weak start `0x10006588` (0 strong, CRT); 32 unexplained spans (2753 B: padding 2616/22, data 62/2, code 27/1, unclassified 48/7) all start at or above `0x10005977` (CRT) |
| `blindspots` | 173 reference procedures, 48 annotated at start, 0 interior-only, 0 documented-unannotated, 125 blind (20637 B, all CRT/startup); `gap-unexplained: 1 (0 with non-padding bytes)`; Ghidra 150 procedures / 146 same-start / 27 IDA-only / 0 Ghidra-only; 675 structure starts / 169 IDA starts reached and confirmed |
| marker audit | 53 code markers, 48 on a reference start, 5 not-on-start (all IDA-merged tails split into real functions: `0x100011d0`, `0x10001270` inside `sub_100011C0`, and `0x10001680`, `0x100016a0`, `0x100016c0` inside `sub_10001660`); 0 data-side markers in the wrong section |

## Inventory, catalogue and source

`ref_inventory.py`: **177** bodies, **18 module**, **151 library**, **8
unknown**; export `0x10001660` is `?CreateEntity@@YAPAVEntity@@PAD@Z`. The
inventory's module classification misses the constructor/vtable jump from
`CreateEntity` and several helper methods; the reference disassembly shows
**36** real module functions in `0x10001000..0x10002dfd` (18 inventory
module + 8 unknown + the 10 methods/vtable entries misclassified as
library, including the IDA-merged bodies which are split at
`0x100011d0`/`0x10001270` and `0x10001680`/`0x100016a0`/`0x100016c0`).
All 36 are catalogued with `FUNCTION`/`SYMBOL` markers and implemented.
`ref_inventory --check-catalogue reccmp\annotations\twn_fontoms.cpp`
reports `module bodies: 18, marked: 53` with no missing module body; the
review list is those IDA-merged/module-by-name extras plus the 17 LIBRARY
markers. `annotations_lint.py` is clean.

Three translation units reproduce the Rich object count and data order:
`a_base.cpp` (shared `GAME_ENTITY`/Entity methods and the embedded
`IDF` reader), `c_twn.cpp` (the exported factory, `TWN_FONTOMS`
entity, action parser and all `.data` strings), and `d_data.cpp` (the 12
floating constants, placed after the c_twn vtable in `.rdata`).
`TWN_FONTOMS.h` defines the complete layouts.

Folded/ICF catalogue names use our PDB survivors:
`?LoadState@Entity@@UAEKK@Z` for the folded zero-ret4
Entity body (`0x10001050`), `?Execute@GAME_ENTITY@@UAEJK@Z`
for the folded base ProcessMessage zero-ret4 body (`0x100010c0`),
`?Init@Entity@@UAEHPAX@Z` (`0x10001080`), `?Realize@Entity@@UAEJKJ@Z`
(`0x10001090`), `?ProcessMessage@Entity@@UAEJKKK@Z` (`0x100010a0`),
`??_EGAME_ENTITY@@UAEPAXI@Z` (`0x10001060`), `??_GIDF@@UAEPAXI@Z`
(`0x100011a0`) and `??_GTWN_FONTOMS@@UAEPAXI@Z` (`0x100016a0`). `?CreateEntity`
is the raw C++ export name `?CreateEntity@@YAPAVEntity@@PAD@Z`.

| ref address | size | body | catalogue symbol / row name | row |
|---|---:|---|---|---:|
| 0x10001000 | 69 | `GAME_ENTITY::GAME_ENTITY` ctor (vptr, zero matrix/104/value, +18=1, +10=-1) | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | 5 | folded zero `ret 4` Entity ProcessMessage body | `?LoadState@Entity@@UAEKK@Z` | 100 |
| 0x10001060 | 32 | shared Entity scalar deleting destructor | `??_EGAME_ENTITY@@UAEPAXI@Z` | 100 |
| 0x10001080 | 8 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001090 | 5 | folded zero `ret 8` Entity Realize | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x100010a0 | 5 | folded zero `ret 0C` Entity ProcessMessage | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x100010b0 | 15 | base `Init`: `m_flags=0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | 5 | folded base ProcessMessage zero `ret 4` | `?Execute@GAME_ENTITY@@UAEJK@Z` | 100 |
| 0x100010d0 | 68 | base `SetAllValues`: six dwords into +0x140 | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001120 | 23 | base `SetValue`: `m_value[index]=value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001140 | 8 | base `Realize`: `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | 67 | `IDF` ctor | `??0IDF@@QAE@XZ` | 100 |
| 0x100011a0 | 30 | `IDF` scalar deleting destructor | `??_GIDF@@UAEPAXI@Z` | 100 |
| 0x100011c0 | 11 | `IDF` destructor (vptr then tail-jump Close) | `??1IDF@@UAE@XZ` | 100 |
| 0x100011d0 | 158 | `IDF::Open` (CreateFile, ReadHeader, LoadIndex, filename copy) | `?Open@IDF@@UAEHPBD@Z` | 100 |
| 0x10001270 | 94 | `IDF::Close` | `?Close@IDF@@QAEXXZ` | 100 |
| 0x100012d0 | 208 | `IDF::LoadIndex` (offset/size arrays + record scan) | `?LoadIndex@IDF@@QAEHXZ` | 100 |
| 0x100013a0 | 59 | `IDF::ReadHeader` (12-byte header) | `?ReadHeader@IDF@@QAEHXZ` | 100 |
| 0x100013e0 | 466 | `IDF::LoadRecord` (32-entry cache + record read) | `?LoadRecord@IDF@@QAEHH@Z` | 100 |
| 0x100015c0 | 104 | `IDF::FindField` (`_strcmpi` field scan) | `?FindField@IDF@@QAEPBDHPBD@Z` | 100 |
| 0x10001630 | 35 | `TwnDist` __stdcall 2D distance | `?TwnDist@@YGMMMMM@Z` | 100 |
| 0x10001660 | 27 | `CreateEntity` (`new TWN_FONTOMS`, 0x22AA8) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001680 | 28 | `TWN_FONTOMS::~TWN_FONTOMS` (destroy member +158, base vptr) | `??1TWN_FONTOMS@@UAE@XZ` | 100 |
| 0x100016a0 | 30 | `TWN_FONTOMS` scalar deleting destructor | `??_GTWN_FONTOMS@@UAEPAXI@Z` | 100 |
| 0x100016c0 | 29 | `TWN_FONTOMS` ctor (base, IDF member +158, final vptr) | `??0TWN_FONTOMS@@QAE@XZ` | 100 |
| 0x100016e0 | 429 | `TWN_FONTOMS::Init` (services 2/3, LoadActions, model target, anim, timer, queue) | `?Init@TWN_FONTOMS@@UAEHPAX@Z` | 100 |
| 0x10001890 | 141 | `TWN_FONTOMS::ProcessMessage` (type 0x7E9 payload: context id + x/y/z) | `?ProcessMessage@TWN_FONTOMS@@UAEJPAE@Z` | 100 |
| 0x10001920 | 8 | `TWN_FONTOMS::ProcessMessage(dword,dword,dword)` (`mov eax,1; ret 0C`) | `?ProcessMessage@TWN_FONTOMS@@UAEJKKK@Z` | 100 |
| 0x10001930 | 404 | `TWN_FONTOMS::CheckZombi` (zombi scan, distance/side/front bitmask) | `?CheckZombi@TWN_FONTOMS@@QAEHXZ` | 100 |
| 0x10001ad0 | 404 | `TWN_FONTOMS::CheckMan` (same for `"man"`) | `?CheckMan@TWN_FONTOMS@@QAEHXZ` | 100 |
| 0x10001c70 | 489 | `TWN_FONTOMS::CheckTrace` (3-point v32 traces, bitmask) | `?CheckTrace@TWN_FONTOMS@@QAEHXZ` | 100 |
| 0x10001e60 | 217 | `TWN_FONTOMS::UpdateDirection` (combine masks, angle step/speed) | `?UpdateDirection@TWN_FONTOMS@@QAEXK@Z` | 100 |
| 0x10001f40 | 996 | `TWN_FONTOMS::Execute` (33 ms loop, action queue, speed, event, v23, movement) | `?Execute@TWN_FONTOMS@@UAEJK@Z` | 100 |
| 0x10002330 | 137 | `TWN_FONTOMS::SetQueue` (write up to 4 future queue slots) | `?SetQueue@TWN_FONTOMS@@QAEXHHHH@Z` | 100 |
| 0x100023c0 | 8 | `TWN_FONTOMS::f2` (`mov eax,1; ret 4`) | `?f2@TWN_FONTOMS@@UAEKK@Z` | 100 |
| 0x100023d0 | 2605 | `TWN_FONTOMS::LoadActions` (35x35 name table + IDF fields -> actions) | `?LoadActions@TWN_FONTOMS@@QAEXPBD@Z` | 100 |

Four vtables (all 100%): `GAME_ENTITY` at `0x100090b8` (11 slots:
dtor, Init, Execute, Realize, f4, f5, ProcessMessage, LoadState,
CreateState, SetValue, SetAllValues), `Entity` at `0x100090e4` (9 slots),
`IDF` at `0x10009108` (deleting dtor, Open), `TWN_FONTOMS` at
`0x10009110` (11 slots matching base plus TWN overrides).

## Object and data facts

- `GAME_ENTITY : Entity`, 0x158 bytes: `+0x004 m_04, +0x00C flags,
  +0x010 handle, +0x018=1, +0x084 matrix[16], +0x104 dword[3],
  +0x140 value[6]` (x/y/z at +140/+144/+148, angle at +150).
- `TWN_FONTOMS` 0x22AA8 bytes: embedded `IDF m_file` at `+0x158`
  (0x222C0 bytes; 12-byte header, 32x132 field buffer, 32-entry cache,
  `m_hFile` +0x221A0, filename MAX_PATH +0x221AC, offsets/sizes
  +0x222B0/+0x222B4), `m_api` +0x22418, `m_meshService` +0x2241C, `m_target`
  +0x22420 (`GAME_ENTITY`), `m_soundService` +0x22424, 35 `TWN_ACTION` rows
  (40 bytes each: name[24], start +0x18, end +0x1C, unk +0x20, speed
  +0x24) at +0x22428, accumulator +0x229A0, anim handle +0x229A4,
  frame/end +0x229A8/+0x229AC, 17-dword queue region +0x229B0 (indices
  0..14 used; the low byte of dword 16 at +0x229F0 is the signed slot byte),
  context id +0x229F8, trace vectors +0x22A00, target id +0x22A84,
  flag +0x22A88, active +0x22A94, active anim +0x22A98, speed +0x22A9C,
  direction +0x22AA0, timer +0x22AA4. All unused gaps are explicit typed
  padding with offset comments.
- `TWN_FONTOMS::ProcessMessage` type `0x7E9` payload is a typed dword
  cursor over `&message->reserved`: context dword, then x/y/z copied to
  `m_target->m_pos.x/y/z` with `m_flag=1`, `m_active=1`. It now matches
  all 81 instructions / 141 bytes exactly: a single shared `TWN_WORD_FLOAT`
  union temporary drives the three word-to-float coordinate stores (which
  produces the reference stack spill/reload pattern), and `m_active=1` is
  written after the three coordinate stores in source.
- Data: all 51 module strings are annotated with `STRING` markers in
  reference address order (including `cyrcle_walk`, `stand_atack`, the
  35-row LoadActions name table, duplicate `name`/`0` literals and the
  `%s`/`%d`/field-name literals); `.data` module block is byte-identical
  to reference (shifted -4 by the CRT prefix). The 12 module floating
  constants are named globals in `d_data.cpp`, annotated `GLOBAL`, and
  their `.rdata` block is byte-identical to reference: 0.25 double,
  0.0f, 0.7f, 1.5f, 1.0f, 0.4900000002235174 double, 0.5 double,
  pi/6f, duplicate 0.057119869f pair, 0.0005f, 0.001f.
- The base and reader use the canonical `COMMON_H` `GAME_ENTITY`, `IDF` and
  `CVECTOR` types; `TWN_ACTION` remains the module-local action record name.
  Reference-visible strings are byte-identical.

## Residues

None. `TWN_FONTOMS::LoadActions` is raw 100%: both loops use `while (1)`
with a top `break` so VC6 leaves them unrotated, the inner result is carried
by a `bool matched` flag (compiled away to a direct branch), and
`m_actions[row]` is indexed directly. All 34 name-table strings,
`Open`/`memset`/`FindField`/`strlen`/`strcmp`/`sscanf`
(name/start_action/end_action/speed) and `Close` calls, the six field
lookups, the `"0"` sentinel jump to the record increment, stack locals and
branch layout match instruction for instruction. Writing the unmatched path
as `if (!matched) { ++record; continue; }` keeps the same 2605-byte
instruction stream while assigning the IDF member pointer to `ebx` (saved at
entry) and the record index to `ebp` (saved after `Open`), matching the
reference callee-saved roles.

## Audit

`blindspots --module twn_fontoms`: 173 reference procedures, 48 annotated
at start, 0 interior-only, 0 documented-unannotated, 125 blind (20637 B,
all CRT/library), `gap-unexplained: 1 (0 with non-padding bytes)`, Ghidra
150 procedures / 146 same-start / 27 IDA-only / 0 Ghidra-only, 675
structure starts / 169 IDA starts reached and confirmed / 1 outside-IDA
`0x10006588` (0 strong, CRT), 2753 unexplained bytes in 32 spans (all
start >= `0x10005977`).

`structure_audit --module twn_fontoms`: module range
`0x10001000..0x10002e00` has **0** spans (no code/unclassified/padding
span in the module range); `structure_only_strong` empty; the only
outside-IDA candidate `0x10006588` is CRT; whole-image span classes are
padding 2616 B/22, data 62 B/2, code 27 B/1, unclassified 48 B/7 (all
CRT library range).

## Review notes

- The shared base/IDF TU was merged into `a_base.cpp` and the constants
  placed in `d_data.cpp` so the link has exactly **3** module objects
  (`0x0b/8447` x3 matching reference) and `.rdata` order is base/Entity/
  IDF/TWN vtables followed by the constants in reference order.
- All 12 GLOBAL data variables use external `const` definitions in
  `d_data.cpp`; `datacmp` compares them as scalar floats/doubles and all
  match the reference bytes. All 51 string literals are annotated with
  `STRING` markers at reference addresses (including duplicate strings
  and all LoadActions name-table/field literals).
- `.text` is -0x36 vs reference; accepted/analysis `.text` parity is exact
  (`0x7646`), and every module body is matched. The `GetBounds` call in
  `Init` uses the shared typed interface (`m_handle`, `m_boundsB.v`,
  `m_boundsA.v`), which matches the reference pointer-argument call setup.
- Rich `LIB-DIFF` is the CRT/linker closure only: three module objects
  match `0x0b/8447`, the reference-only `0x0c1c7b` LNK entry and 3
  missing CRT product-10 objects account for the count diffs.

- Vector fields and trace-point locals use the original common `CVECTOR`
  (`COMMON_H/cvector.h`); `m_tracePoints[6]` is `CVECTOR[6]` and the
  trace-service arguments pass `&m_tracePoints[n]`.

## Array-offset cleanup H1 (2026-12-30)

- `TWN_FONTOMS::LoadActions` (A14): removed `current` +35 cursor; compares
  `names[row]` directly.
- Build: twn_fontoms analysis rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_base.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `c_twn.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (twn_fontoms)

- Tree state: branch `main`, HEAD `d16d90a1`; unstaged batch S-1 edits (SM-01).
- Scanner: `python tools\recon\style_rules_scan.py --module twn_fontoms --include-exempt --json %TEMP%\opencode\style-audit-after-s1.json`
- Summary: before candidate=11 (r6 10, r8 1) -> after candidate=2 (r6 2); fixed 9, retained documented exceptions 2. Final global scan candidate 549; twn_fontoms candidate 2.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5, 7 | 0 | 0 | - | - |
| 6 names | 10 | 10 | fixed 8, exception 2 (`f2` declaration/definition window slot) | `TWN_FONTOMS.h:101`/`c_twn.cpp:23` `TwnDist` params `x1/y1/x2/y2` -> `startX/startY/endX/endY`; `TWN_FONTOMS.h:50`/`c_twn.cpp:393` `f2` virtual slot (§8.1/§8.28); `TwnDist` stays 100.00% |
| 8 magic/capacity | 1 | 1 | fixed 1 | `TWN_FONTOMS.h:21` `TWN_FONTOMS_TRACE_OUT_COUNT 3`; `:90` `m_traceOut[TWN_FONTOMS_TRACE_OUT_COUNT]` |

- Retained exceptions (documented in §8.28):
  - `TWN_FONTOMS.h:50`/`c_twn.cpp:393` `f2` virtual-slot PDB/catalogue identity `?f2@TWN_FONTOMS@@UAEKK@Z` (§8.1/§8.28).
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `TWN_FONTOMS.h` included only by twn_fontoms sources; only twn_fontoms rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x7646` bytes on both sides.
  - reccmp --nolib: 36/36 implemented, Accuracy/Progress 100.00% (before/after equal); canonical JSON matches baseline semantically.
  - datacmp: 12 variables / 0 issues; verexp: empty; reccmp-vtable: 4/4 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none (closed 100.00%).

## Original bug fixes in touched functions (2027-01-02)

- #64: `TWN_FONTOMS::LoadActions` checks the `speed` field for NULL before `sscanf`; covered by `test/behavior/test_twn_actions.cpp`. `twn_fontoms` rebuilt clean.

## Original bug fixes (2027-01-02)

- #196: Check `FindField("name")`, start_action and end_action for null; break on missing record/name and skip missing optional fields instead of dereferencing NULL; covered by `twn_load_actions_missing_name_and_sentinel`.
- #197: Zero `m_actions` in the constructor and at the start of LoadActions before opening the IDF so a failed open cannot leave garbage actions.
- #198: Guard `MSG_CHARACTER_CONFIGURE` against a null `m_target` before writing its position.
- #199: Check `GetEntity` results in CheckZombi and CheckMan before reading target position/direction fields.
- #200: `IDF::Open` closes previous handle and calls Close on ReadHeader/LoadIndex failure, normalizes `INVALID_HANDLE_VALUE` to 0, bounds filename copy, rejects negative record indices, updates `m_currentRecord` on cache hits and validates FindField load; `LoadIndex` checks `LoadRecord(record)` result and `m_fieldCount != 0`, freeing partial `m_offsets`/`m_keys` on failure; covered by `twn_idf_open_failure_releases_handle` (truncated/empty-record cases).
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
- #528: `LoadActions` replaces unbounded `sscanf("%s", m_actions[row].name)` with `_snprintf` bounded to `sizeof(m_actions[row].name)` plus explicit NUL; with current `names[]` literals (max 18 chars vs 24-byte buffer) an overlong matched name is unreachable, so this is theoretical hardening and `twn_load_actions_ignores_long_unmatched_name` covers only the long unmatched path; `twn_fontoms` built clean.
