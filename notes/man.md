# MAN - reconstruction record

Status: **IN PROGRESS** (2026-12-26). `reccmp --nolib` reads Accuracy/Progress
**99.00%** with **32/32** module bodies implemented (`Implemented ==
function_count`), `datacmp` **2 variables / 0 issues**, `verexp` empty, all
**5 vtables 100%**, and a clean PE missed-method audit (0 blind, 0 unexplained
gaps, 0 strong structure-only starts). Thirty-one rows are raw 100%; one row
remains open as a compiler codegen tie-break (x87/register scheduling,
stack-slot colouring). Every reference call, switch arm, field offset, string,
event and data byte is present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.00%**, Progress **99.00%**, Implemented **100.00% (32 / 32)** |
| exact rows | **31 / 32** raw 100% + **5 / 5** vtables at 100.00%; 1 open row listed below |
| `reccmp-datacmp --all --verbose` | **2 variables, 0 issues** (`g_deadControlCount`, `g_months[12]` MATCH); 105 `STRING` markers cover the module literal block; the `.rdata` constants are compiler literal-pool entries emitted from numeric literals, not named globals |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `GAME_ENTITY` `0x1000c0c0`, `Entity` `0x1000c0ec`, `IDF` `0x1000c110`, `MAN` `0x1000c118`, `MAN_CORE` `0x1000c144` |
| `.text` | ref virtual **`0xa60c`**, accepted/analysis **`0xa598`**; analysis parity `.text 0xa598` on both sides |
| `.rdata` | ref **`0xadc`**, accepted **`0xaec`**, analysis **`0xb0c`** (debug-directory shift `0x1c` at `0x1000c0c0` plus 4-byte alignment before constants); module block `0x1000c0c0..0x1000c21c`: accepted vtables sit at the reference addresses/order (slots differ only in relocated function addresses; all 5 tables 100% by symbol), constants `0x1000c170..0x1000c21c` are byte-identical to ref, analysis constants at `0x1000c190..0x1000c23c` are byte-identical |
| `.data` | ref virtual **`0x2598`**, accepted/analysis **`0x24f8`**; module initialized block **`0x1000d030..0x1000d447`** (`0x418` bytes) preserves the reference literal strings, dead controls/model globals, month pointer table/names and date format; remaining delta is CRT closure |
| `.reloc` | ref **`0xaec`**, accepted/analysis **`0xa72`** |
| toolchain | VS6 **SP3** `C2` 12.00.**8447**, `CL` 12.00.8168, `C1`/`C1XX` 12.00.8472, `LINK` 6.00.8447 + RTM `VC98\LIB`, `/ML`; module objects `0x0b/8447` x5 + RTM CRT `0xa1fe8` 8168; Rich **LIB-DIFF** (ref 8 entries / ours 7; ref-only `0x0c1c7b` product 12 build 7291 x1; count diffs `0x10000` 50/48, `0xa1fe8` 77/74, `0xe1c83` 15/14; module objects 5/5 match) |
| target row | `tools/recon/targets.json`: `cflags` `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Gy","/Ow"]`; `/Ob2` is reference-required so `IDF`'s scalar deleting destructor inlines its destructor body (100% instead of a call) |
| source layout | five TUs: `a_base.cpp` (dead controls globals, `CreateEntity`, `GAME_ENTITY`), `b_idf.cpp` (`KEY_TABLE::Find`, `IDF`), `c_man.cpp` (`MAN` ctor, `f2` stub, `Init`, `ProcessMessage` overloads), `d_logic.cpp` (`Update`, `CheckCollision`, `Execute`, `LoadActions`, `LoadSnd`), `e_data.cpp` (month/date `.data` globals only; numeric literals emit the `.rdata` constant pool) |
| analysis parity | `.text 0xa598 bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target MAN --skip-build`) |
| structure audit | module code range `0x10001000..0x10004b00` (first module `FUNCTION` to first `LIBRARY` `??3` at `0x10004b00`): no `code` span, `structure_only_strong` empty; two 1-byte `unclassified` spans at `0x100020d3` and `0x10002503` are documented switch-table pointer bytes (see Audit evidence); all other spans are CRT/library at `>= 0x10004b00` |
| `blindspots` | 198 procedures loaded, 194 annotated at start / 2 interior-only / 2 documented-unannotated, **0 blind**, **`gap-unexplained: 0` (0 with non-padding bytes)**, Ghidra 171 procedures / 169 same-start / 29 IDA-only / **0 Ghidra-only**; 6 outside-IDA starts, **0 strong** (4 module switch-table bases `0x100020c4`, `0x100024e8`, `0x10003dac`, `0x10003db8` + CRT tables `0x10006721`, `0x100097af`) |
| annotations lint | `annotations_lint.py reccmp\annotations\MAN.cpp --strict` clean (exit 0) |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target MAN`: **198 bodies, 18 module,
166 library, 14 unknown**; export `0x100016f0` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. `--check-catalogue` reports
`module bodies: 18, marked: 198` with no missing module body; the review list
is only the expected `unknown`/`module`/`library` rows.

The 14 inventory `unknown` rows are:

- twelve real module methods that IDA left unnamed: `0x10001130`
  `KEY_TABLE::Find`, `0x10001370` `IDF::Close`, `0x10001680`
  `IDF::FindField`, `0x10001710` `MAN` scalar deleting destructor,
  `0x10001750` `MAN::MAN`, `0x100017a0` `MAN::Init`, `0x10001a80`
  `MAN::ProcessMessage`, `0x10002520` `MAN::Update`, `0x100029b0`
  `MAN::CheckCollision`, `0x100031a0` `MAN::Execute`, `0x10003f00`
  `MAN::LoadActions`, `0x10004980` `MAN::LoadSnd`;
- two non-body/mis-split entries: `0x10002153` (interior of
  `MAN::ProcessMessage(unsigned long, unsigned long, unsigned long)`, whose
  real start is `0x10002150` - IDA split off the first 3 prologue bytes) and
  `0x10002504` (16-byte case table plus padding).

Other non-body IDA rows documented in the catalogue header (`0x100020d8`
message byte table, `0x10003e74` tail of `MAN::Execute`'s byte table) are not
in the live inventory `unknown` list.

The catalogue has **32 FUNCTION**, **166 LIBRARY**, **2 GLOBAL**, **105
STRING** and **5 VTABLE** markers. `MAN::ProcessMessage(unsigned long,
unsigned long, unsigned long)` is catalogued at its true start `0x10002150`;
the IDA row at `0x10002153` is documented in the catalogue
notes. Strings in `.data` are compiler literals referenced directly from
code and are documented with `STRING` markers; the two `GLOBAL` markers
(`g_deadControlCount`, `g_months[12]`) cover the initialized `.data` globals
compared by `datacmp`. The `.rdata`
constant-pool entries are compiler-emitted from numeric literals, so they
are not catalogued as named globals; reccmp resolves the literal operand by
value directly.

### Function map

| ref address | body | catalogue symbol / row name | row |
|---|---|---:|
| 0x10001000 | `GAME_ENTITY` ctor | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001060 | folded Entity `ret 8` | `?CreateState@Entity@@UAEKKK@Z` (`Entity::Realize`) | 100 |
| 0x10001070 | folded Entity `ProcessMessage(LPBYTE)` | `?ProcessMessage@Entity@@UAEJPAE@Z` (`Entity::ProcessMessage(unsigned char *)`) | 100 |
| 0x10001080 | folded Entity `ret 0c` zero | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x10001090 | `GAME_ENTITY::Init` (`m_flags=0x10; ret 1`) | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010a0 | folded `GAME_ENTITY::ProcessMessage` ret-4 zero | `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x100010b0 | `GAME_ENTITY::SetAllValues` six floats into `m_value` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001100 | `GAME_ENTITY::SetValue` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001120 | `GAME_ENTITY::Realize` (`mov eax,1; ret 8`) | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001130 | `KEY_TABLE::Find`: 96-entry stride-0x14 lookup | `?Find@KEY_TABLE@@QAEKKK@Z` (`KEY_TABLE::Find`) | 100 |
| 0x10001160 | `IDF` ctor | `??0IDF@@QAE@XZ` | 100 |
| 0x100011b0 | `IDF` scalar deleting destructor (inlined dtor body) | `??_GIDF@@UAEPAXI@Z` | 100 |
| 0x10001230 | `IDF::~IDF` | `??1IDF@@UAE@XZ` | 100 |
| 0x100012a0 | `IDF::Open` | `?Open@IDF@@UAEHPBD@Z` | 100 |
| 0x10001370 | `IDF::Close` | `?Close@IDF@@QAEXXZ` | 100 |
| 0x100013d0 | `IDF::LoadIndex` | `?LoadIndex@IDF@@QAEHXZ` | 100 |
| 0x100014a0 | `IDF::LoadRecord` | `?LoadRecord@IDF@@QAEHH@Z` | 100 |
| 0x10001680 | `IDF::FindField` | `?FindField@IDF@@QAEPBDHPBD@Z` | 100 |
| 0x100016f0 | export `CreateEntity` (`new MAN`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001710 | `MAN` scalar deleting destructor | `??_GMAN@@UAEPAXI@Z` | 100 |
| 0x10001750 | `MAN::MAN` ctor | `??0MAN@@QAE@XZ` | 100 |
| 0x10001780 | shared `Entity` scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100017a0 | `MAN::Init` | `?Init@MAN@@UAEHPAX@Z` | 100 |
| 0x10001a80 | `MAN::ProcessMessage(unsigned char *)` | `?ProcessMessage@MAN@@UAEJPAE@Z` | 100 |
| 0x10002150 | `MAN::ProcessMessage(dword, dword, dword)` | `?ProcessMessage@MAN@@UAEJKKK@Z` | 100 |
| 0x10002520 | `MAN::Update(int)` | `?Update@MAN@@QAEXH@Z` | 100 |
| 0x100029b0 | `MAN::CheckCollision` | `?CheckCollision@MAN@@QAEXXZ` | 67.90 |
| 0x100031a0 | `MAN::Execute(dword)` | `?Execute@MAN@@UAEJK@Z` | 100 |
| 0x10003ef0 | `MAN::f2` stub (`mov eax,1; ret 4`) | `?f2@MAN@@UAEKK@Z` | 100 |
| 0x10003f00 | `MAN::LoadActions` | `?LoadActions@MAN@@QAEXPBD@Z` | 100 |
| 0x10004980 | `MAN::LoadSnd` | `?LoadSnd@MAN@@QAEXPBD@Z` | 100 |

## Object and interface layout

- `MAN : MAN_CORE : GAME_ENTITY : Entity`, total size **`0x2333c` (144188)**
  verified against a VC6 offset probe. `GAME_ENTITY` adds `m_id` `+4`,
  `m_08` `+8`, `m_flags` `+0xC`, `m_handle` `+0x10`, `m_14/+18`, `m_7C`,
  `m_E4`, `unk_104[3]` and `m_value[6]` `+0x140..+0x157`; `MAN_CORE` adds
  cached `m_158/m_15C/m_160`, `unk_164`, `m_gameInfo` `+0x168`, `unk_16C`;
  `MAN` embeds `IDF m_idf` at `+0x170` (`0x222c0` bytes).
- `MAN` live fields after the IDF: `m_api` `+0x2245C`, `m_meshService`
  `+0x22460`, `m_actionId` `+0x22474`, `m_actionEnd` `+0x22478`,
  `m_model` `+0x22488`, `m_sab1/m_sab2` `+0x224A4/+0x224AC`, `m_soundService`
  `+0x224CC`, `m_actions[39]` at `+0x224E8` (40-byte stride: name[24],
  start/end at `+0x18/+0x1C`, speed at `+0x24`; `LoadActions` memsets only
  `0x578` = 35 records), `m_ring[17]` `+0x22BC8` with `m_currentIndex` byte
  `+0x22C0C`, `m_path_22E9C[0x34]` `+0x22E9C`, `m_buf_22DA4`/`m_buf_22DF4`
  and `m_buf_22F1C` (0x50 each), `m_sndNames[12][0x50]` `+0x22F6C`,
  `m_2332C`, `m_23330`, `m_controls` `+0x23334`, `m_extra` `+0x23338`.
- `IDF` layout: headers `+4/+8/+C`, field count `+0x10`, 32 x
  132-byte fields `+0x14`, cache control `+0x1094`, cache ids `+0x10A0`,
  32 cached blocks `+0x1120`, handle `+0x221A0`, current record `+0x221A4`,
  filename `+0x221AC`, offset/key tables `+0x222B0/+0x222B4`, last field
  index `+0x222BC`.
- Shared `COMMON_H` `VAPI` (79 slots through `v78`) and `SERVICE` (33 slots
  through `v32`) interfaces; `MAN::m_model` is the shared `GAME_ENTITY *` view
  (`m_flags` `+0xC`, `m_handle` `+0x10`, `m_boundsA/B` `+0x110/+0x11C`,
  `unk_128` `+0x128`, `m_radius` `+0x134`, `m_pos` `+0x140`, `m_dir.y` `+0x150`).
  `MAN_SEGMENT` (GeometryGroup prefix `+0x00..+0x1F`: `m_count`, `m_unk_04`,
  `m_frameBase`, `m_keyOffset`, `m_radius`, `m_centerX/Y/Z`; `m_flags` `+0x20`,
  `m_name[4]` `+0x24`) and
  `MAN_CONTROL_ENTRY` (`m_00`, `m_0C`, `m_10`) are typed in `MAN.h`; no raw
  pointer arithmetic or dummy/volatile hacks are used.
- `CreateEntity` lives in `a_base.cpp`, separate from `MAN::MAN` in
  `c_man.cpp`, so `/Ob2` does not inline the `MAN` constructor into the
  factory, while `IDF`'s scalar deleting destructor still inlines its
  body as in the reference.
- Module `.data` block: dead controls strings `RESOURCE\INI\controls.ini`
  `0x1000d030`, `control%d` `d04c`, `Controls` `d058`,
  `[ControlLayout]`-style string `d064`, dead count `d074`, dead `"model"`
  `d078`; 105 `STRING`-annotated literals `d080..d395`; `g_months[12]` pointer
  table `d398`; month names `d3c8..d433`; `g_dateFormat` `d434` (17 bytes)
  ending at `d444` plus 3 alignment bytes to `d447`.
- Module `.rdata` constants `0x1000c170..0x1000c21c` (33 float/double
  literal-pool entries) are compiler-emitted from numeric literals in
  first-use order; `e_data.cpp` holds only the month/date `.data` globals.
  Bit-exact double/float values in the source reproduce the reference bytes;
  accepted `.rdata` constants are byte-identical to the reference.

## Residues (compiler codegen, all statements present)

Every reference call target/offset, field write, branch and switch arm is
present in the residual body. The single open row is a compiler codegen
tie-break:

1. **`MAN::CheckCollision` 67.90**: the five `v32` calls through slot
   `0x80`, all seven oriented probe vector pairs, and the movement/angle
   branches match the reference pseudocode. Removing the non-reference
   `leftBlockedFlag` local (the reference uses `leftHit <= 1.0f` directly in
   the blocked-side sum) and making the slide-block locals `float` raised
   62.92 -> 67.90 and restored the reference z-first `sqrt` operand order.
   Remaining residue is compiler stack colouring/x87 scheduling: the
   reference frame is `0x98` and keeps `xComponent`, `slideX`, and
   `secondHitX` memory-resident in dedicated slots (with three 8-byte gaps
   after them), storing/reloading them around each division and computing
   right/front trig terms separately with a final `FSUBRP`; our frame is
   `0x74`, colours those three into dead hit slots, forwards the division
   results in x87 without the store/reload, and hoists both angles before the
   trig pairs. C1XX IL capture (`/Bk`) confirms the source expressions lower
   to the reference's `cvt.f32`/`cvt.f64` trees and `op59` parentheses;
   moving all slide temporaries to function scope as distinct ZOMBI-style
   locals, adding explicit `(float)` casts, compound assignments, `zSlide`
   locals, algebraically equivalent `zDelta` groupings, and float/double
   permutations of all 18 temporaries leave the 506-instruction body
   unchanged or only move `fxch`/`fdiv` counts; none reaches the reference's
   522-instruction schedule or `FSUBRP`. Flag sweeps over `/Od /Og /Oi /Ot /Oy
   /Ob2 /Gs /Gy /Ow` toggles, ordering, `/Os`, `/Ox`, `/Oa`, `/Ow-`, `/Op-`,
   `/G4`-`/G6`, and language flags also do not produce the reference layout.
   Compiler-source check (`c2/frame/pack_frame_locals.c`,
   `sort_stack_slots_by_density.c`, `c2/x87/x87_score_live_ranges.c`,
   `x87_prune_unprofitable_ranges.c`): the reference frame exceeds 0x80 (so a
   pack path would invoke the density sort) yet its slots interleave sizes in
   declaration order and retain dedicated x87-pruned homes; forcing memory
   residency with volatile changes the schedule but still stays at 0x74 and
   is not acceptable source. This is the largest codegen residue.
## `MAN::Update` closure

`MAN::Update` is raw 100.00% (`0x10002520`; all 7 call paths, branches, field
writes and stack operands match). The reference zombie-distance sequence keeps
`m_value[2]` in a stack temporary (`mov eax,[m_value+8]; mov [slot],eax` then
`fsubr [slot]`), evaluates `d = m_value[2] - zombie->z` through double-reference
temporaries for the zombie coordinates, and squares `dz`/`dx` inline. The
position-17 sum loads `m_value[2]` through `baseZ` before adding
`originOffsetZ`, and the `probeAZ`/`probeBZ` sums are parenthesized after the
product to keep the reference x87 add order. The two disjoint scratch offsets
`forwardOffset` and `originOffsetZ` share an `OffsetStorage` union so the
frame allocator gives them the reference slot `[esp+0x14]`/`[esp+0x10]` and
the probe locals the reference order `originOffsetZ`, `probeY`,
`originOffsetX`; `memcpy(&valueZ, &m_value[2], sizeof(float))` produces the
reference stack copy without a volatile qualifier. No raw pointer arithmetic,
explicit cast chain, dummy local or `volatile` is used.

## `MAN::Execute` closure

`MAN::Execute` closed at raw 100.00% (`0x100031a0`; all 16/15 call paths,
switch tables, field writes and branch arms match the reference):
`m_model->m_flags` is updated with the direct `if (m_visible) ... |= ...;
else ... &= ...;` branch (no local flags temporary), which restores the setup
register allocation and defers `push ebp/edi` to the loop; `stepPeriod` is
computed before `m_updateTime += delta;` and `m_accumulatedTime =
m_stepRemainder + delta;`; the loop guard uses `> 0` for the reference `jbe`;
the two speed expressions stage `(float)speed * 0.0001f` in `scaledSpeed`
before multiplying by the action count; the forward/reverse animation advance
uses `float` frame locals with direct `(float)m_actionId` casts and
`m_actionId = m_actionId + 1` / `- 1` (no copied id locals), restoring the
reference memory-temporary call sequences and removing the shared call tail;
the angle tests read `m_actionRing[currentRingIndex] == 6` / `== 7` directly,
preventing the shared `fstp`; and the `!m_walkForward` switch has no explicit
`default:`, so the case 2/3 block precedes the shared store-4 block. No
volatile qualifier or dummy local is used.

## `MAN::LoadActions` closure

`MAN::LoadActions` is raw 100%: loops use `while (1) { if (cond) break; ... }`
to match the reference unrotated layout; all 12 calls (`Open` via slot 4,
6 `FindField`, 4 `sscanf`, `Close`) match, and the guarded
`if (!matched) { ++recordIndex; continue; }` early-continue form restores
the reference callee-saved roles (`ebx = this+0x170`, `ebp = record`).

`MAN::ProcessMessage(DWORD,DWORD,DWORD)` at `0x10002150` is raw 100%: all
seven dispatch handlers use `break` to a single final `return 1;` (no inner
`default:`), so the compiler shrink-wraps `push ebx` after the `fade == 0`
early return; WM_KEYDOWN switches on `Find(MAN_CONTROL_GROUP_MAN, ...)` with
named slots (`MAN_CONTROL_SLOT_ACTION`/`RUN`/`TURN_LEFT`/`TURN_RIGHT`/
`FORWARD`/`BACK`, raw indices 27/26/38/39/24/25), and WM_KEYUP switches on the
raw `Find(...)` result with slots 24/25/26 (`FORWARD`/`BACK`/`RUN`); the enum
constants compile to the same switch tables.

## `MAN::Init` closure

`MAN::Init` closed at raw 100.00% (the first residual row removed). Two source
facts restore the reference schedule and the duplicate `m_visible = 0` store:

- The two `m_visible` stores are plain assignments (`m_visible = 0;`) at lines
  48 and 69. Under `/Ow` a literal duplicate is dead-store-eliminated; the
  `memset` workaround had introduced a memory-effect barrier that displaced the
  `toolbarB` call setup. With the action loads below read through a mutable
  local index, the direct symbol liveness no longer lets C2 remove the earlier
  store.
- The two `m_actions[0]` loads use a mutable local `int actionIndex = 0;`
  (`m_actions[actionIndex].start_action` / `.end_action`). The local index keeps
  the IL address as an indirect memory operand with conservative alias
  behaviour even though it constant-folds to `[esi+0x22500]` /
  `[esi+0x22504]`; that orders the loads after the preceding reset stores,
  keeps them interleaved with the two stores, and keeps the first `m_visible`
  store live. No volatile qualifier or dummy is used.

All remaining 30 function rows are raw 100% (including
`MAN_CONTROLS::Find`, fixed by iterating `m_entries[i]` directly instead of an
`entry *` local so the induction pointer bases at `m_0C` with
`add ecx,0x110`), and every vtable table is 100%.

## Audit evidence

- `python tools\recon\blindspots.py --module MAN`: `blind: 0 procedures, 0
  bytes`, `documented-unannotated: 2` (the two non-body IDA rows documented
  in the catalogue notes: `0x100020d8` message byte table and `0x10002153`
  ProcessMessage(DWORD,DWORD,DWORD) interior; `0x10002504` is documented in
  prose as well),
  `gap-unexplained: 0 (0 with non-padding bytes)`, Ghidra 171 procedures /
  169 same-start / 29 IDA-only / 0 Ghidra-only, 6 outside-IDA starts with
  **0 strong**.
- `python tools\recon\structure_audit.py --module MAN`: module code range
  `0x10001000..0x10004b00`; `structure_only_strong: []`; no `code` span in
  the module range; `code_span_starts` is only CRT
  `0x1000b0c1` (`__seh_longjmp_unwind@4`, library range). The only spans in
  the module range are two 1-byte `unclassified` entries `0x100020d3` and
  `0x10002503`, which are the last byte of the switch-table pointer dwords
  at `0x100020d0`/`0x10002500`. They are not bodies: the tables are read by
  `mov cl,[edi+0x100020d8]` / `jmp [ecx*4+0x100020c4]` (ProcessMessage) and
  `mov dl,[eax+0x10002504]` / `jmp [edx*4+0x100024e8]` (ProcessMessage); the
  weak
  outside-IDA starts `0x100020c4` and `0x100024e8` cause the PE sweep to
  decode the table bytes as code alongside the table marks, leaving those
  single trailing bytes uncovered. All other unexplained spans are
  CRT/library at/above `0x10004b00` (36 spans total: 22 padding, 1 data, 1
  code, 12 unclassified). The other weak outside-IDA starts are the
  documented Execute table bases `0x10003dac`/`0x10003db8` (inside the
  module range) and CRT pointer tables `0x10006721`/`0x100097af`.
- Non-function data/mis-splits are documented in the catalogue header:
  `0x100011a3..0x100011af` alignment NOPs before the `IDF` scalar
  destructor, `0x100020c3` NOP, ProcessMessage jump table
  `0x100020c4..0x100020d7` and byte table `0x100020d8..0x10002147`,
  `0x10002148..0x1000214f` NOPs, ProcessMessage jump table
  `0x100024e8..0x10002503`
  and byte table `0x10002504..0x10002513`, `0x10002514..0x1000251f` NOPs,
  and Execute's switch tables `0x10003dac..0x10003eef` between
  `0x10003dab` and the `MAN::f2` stub at `0x10003ef0`.
- Data verification: `.data` module block `0x1000d030..0x1000d447` and
  `.rdata` constants `0x1000c170..0x1000c21c` are byte-for-byte equal to the
  reference in the accepted build; `datacmp` reports both `GLOBAL`
  variables (`g_deadControlCount`, `g_months`) MATCH with 0 issues; `verexp` empty; `reccmp-vtable` 5 tables
  100%.
- `ref_inventory.py --check-catalogue reccmp\annotations\MAN.cpp`: module
  bodies 18, marked 198, no missing module body;
  `annotations_lint.py reccmp\annotations\MAN.cpp --strict` clean.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__ftol` (`ftol.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0xa598` accepted/analysis vs ref
`0xa60c`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **3** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- DATA_TAB padding trimmed: 1
- EH funclets: 2

Changed rows: `0x100031a0` MAN::Execute, `0x100091c5` ___crtGetStringTypeA, `0x1000a5be` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: MAN: acc 99.00->98.75 (d=-0.25) rows=37->37 fc=32->32 changed=2
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10001a80 match MAN::ProcessMessage(unsigned char *):1.0000->MAN::ProcessMessage(unsigned char *):0.9734
- 0x10002520 match MAN::Update:1.0000->MAN::Update:0.9476
`OffsetStorage` union replaced by two semantic float locals (`forwardOffset`, `originOffsetZ`); ProcessMessage uses typed cursor reads with Peek+Skip.

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **99.00%**, Progress **99.00%**, Implemented **32/32**; rows vs `baseline-batchG`: no score regression.
- `MAN::Update` uses one semantic `float projectedOffset` for the two disjoint projection phases (no union) and `MAN::ProcessMessage` uses typed cursor reads; both rows match baseline.

## Array-offset cleanup H1 (2026-12-30)

- `MAN::LoadActions` (A11): removed `candidateName` +40 cursor; compares
  `actionNames[actionIndex]` directly.
- Build: MAN analysis rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_idf.cpp`, `c_man.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-02: `MAN::LoadActions` (`0x10003f00`, `0x1000481f`) clears `0x15E` dwords = 0x578 = 35 of 39 `MAN_ACTION` records; verified reference partial clear, preserved and recorded as original bug #55 in `docs/original-engine-bugs.md` (last four action records uninitialized/partially initialized).

## Style-rule audit (MAN)

- Tree state: branch `main`, HEAD `d16d90a1`; unstaged batch S-1 edits (SM-02).
- Scanner: `python tools\recon\style_rules_scan.py --module MAN --include-exempt --json %TEMP%\opencode\style-audit-after-s1.json`
- Summary: before candidate=9 (r6 4, r7 2, r8 3) -> after candidate=5 (r6 2, r7 2, r8 1); fixed 4, retained documented exceptions 5. Final global scan candidate 549; MAN candidate 5.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 4 | 4 | fixed 2, exceptions 2 (`f2` declaration/definition) | `MAN.h:74-75` `MAN_VALUE::w/f` -> `dwordValue/floatValue` (`c_man.cpp:205-219` updated); `MAN.h:88`/`c_man.cpp:13` `f2` virtual slot exceptions §8.1/§8.35 |
| 7 byte-walking | 2 | 2 | exceptions 2 (scalar float arithmetic false positives) | `d_logic.cpp:106,114` `probeRadius + projectedOffset` are float scalars, not array offsets; `MAN::CheckCollision` residue schedule preserved; §8.35 |
| 8 magic/capacity | 3 | 3 | fixed 2, exception 1 (bug #55 `0x578`) | `MAN.h:33-34` `MAN_ACTION_COUNT 39`, `MAN_HIT_OUT_COMPONENT_COUNT 3`; `MAN.h:130` `m_actions[...]`; `:182` `m_hitOut[...]`; `d_logic.cpp:755` `memset(m_actions,0,0x578)` preserved original bug #55 (`docs/original-engine-bugs.md`, `ref/rea/ida/MAN/asm/10003F00.asm`) |

- Retained exceptions (documented in §8.35):
  - `MAN.h:88`/`c_man.cpp:13` `f2` virtual-slot PDB/catalogue identity `?f2@MAN@@UAEKK@Z` (§8.1/§8.35).
  - `d_logic.cpp:106,114` rule-7 scalar float arithmetic false positives (same class as §8.12); reference `MAN::CheckCollision` arithmetic/residue preserved.
  - `d_logic.cpp:755` `memset(m_actions, 0, 0x578)` preserved original-engine bug #55.
- Original-engine bug references: #55 (`MAN::LoadActions` clears only 35 of 39 records),
  #502 (IDF leaks/cache/negative index) and #503 (`MAN::LoadActions` uninit/limits)
  preserved; GOG patches: none.
- Cross-module checks: `MAN.h` included only by MAN sources; only MAN rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0xa598` bytes on both sides.
  - reccmp --nolib: 32/32 implemented, Accuracy/Progress 99.00% (equal baseline; pre-existing `MAN::CheckCollision` 67.90% residue unchanged); canonical JSON matches baseline semantically.
  - datacmp: 2 variables / 0 issues; verexp: empty; reccmp-vtable: 5/5 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing CheckCollision 67.90% residue unchanged; no open questions.

## Original bug fixes in touched functions (2027-01-02)

- #55/#64: `MAN::LoadActions` clears `sizeof(m_actions)` and checks the `speed` field for NULL before `sscanf`; covered by `test/behavior/test_man_actions.cpp`. `MAN` rebuilt clean.

## Original bug fixes (2027-01-02)

- #48: Initialize m_actionNotifyTargetId and m_actionEventParam (and related action-notify state) in MAN constructor so action notifications are disabled instead of using garbage targets/payloads.
- #87: MAN `MSG_CHARACTER_CONFIGURE` clamps `m_modelFileName`/`m_soundName` to destination capacity minus one and NUL-terminates, builds `m_actionsPath`/`m_soundFileName` with bounded copies and guards the `_fk.cff` suffix check with `strlen >= 7`; tracked with #503 (module tests: `test/behavior/group4_test_man.cpp`).
- #90: Build sound paths with bounded _snprintf, check fopen for NULL, and read tokens with width-limited fscanf formats derived from the sound-name capacity.
- #256: Zero-initialize m_actions in MAN constructor and before the initial m_actions[0] read in Init.
- #257: Reject NULL m_controls in Init and guard m_controls/m_model/m_gameInfo dereferences in messages, Update, CheckCollision, and Execute.
- #502: Fix MAN IDF failure cleanup, Close invalid handle, bounded filename, header/record validation, negative record rejection, and cache-hit m_currentRecord update.
- #503: Clear m_actions before Open attempt, bound action record loop, NULL-check IDF fields, bound sscanf name, and cap sab arrays.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
