# twn_fontoms - town font/chicken entity first pass

Status: **IN PROGRESS** (2026-12-22). First pass complete: **36/36**
catalogued module bodies implemented and matched
(`Implemented == function_count`); `datacmp` **12 variables / 0 issues**;
`verexp` empty; all four vtables **100%**; PE structural missed-method audit
clean in the module code range. 28 function rows are exact 100%; two more
(`UpdateDirection` 96.61 raw, `LoadActions` 96.05 raw) are 100.00% effective;
the remaining raw rows are compiler code-generation residues with every
reference call, branch, field offset, string and store present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **96.91%**, Progress **96.91%**, Implemented **36 / 36** (`function_count` 36) |
| exact rows | **28 / 36** function rows at raw 100% + `UpdateDirection` 96.61 raw / effective 100% + `LoadActions` 96.05 raw / effective 100%; 4 / 4 vtables 100%; residues listed below |
| `reccmp-datacmp --all --verbose` | **12 variables, 0 issues**, all MATCH: `g_dist2`, `g_zeroF`, `g_nearDist`, `g_farDist`, `g_oneF`, `g_traceRadius`, `g_halfD`, `g_pi6F`, `g_turnStep`, `g_turnMul`, `g_slowScale`, `g_speedScale` |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **4 tables, 100%**: `TWN_FONTOMS_BASE` `0x100090b8`, `Entity` `0x100090e4`, `TWN_IDF` `0x10009108`, `TWN_FONTOMS` `0x10009110` |
| `build_debug_vc6.py` | `.text 0x7616 bytes on both sides` (accepted vs analysis) |
| `.text` | ref **0x764c**, accepted/analysis **0x7616** (-0x36); module prefix ref `0x10001000..0x10002dfd` |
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
`a_base.cpp` (shared `TWN_FONTOMS_BASE`/Entity methods and the embedded
`TWN_IDF` reader), `c_twn.cpp` (the exported factory, `TWN_FONTOMS`
entity, action parser and all `.data` strings), and `d_data.cpp` (the 12
floating constants, placed after the c_twn vtable in `.rdata`).
`TWN_FONTOMS.h` defines the complete layouts.

Folded/ICF catalogue names use our PDB survivors:
`?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` for the folded zero-ret4
Entity/base body (`0x10001050`), `?ProcessMessage@TWN_FONTOMS_BASE@@UAEKPAUMESSAGE@@@Z`
for the folded base Realize/ProcessMessage zero-ret4 body (`0x100010c0`),
`?Init@Entity@@UAEKPAX@Z` (`0x10001080`), `?f4@Entity@@UAEKKK@Z`
(`0x10001090`), `?f5@Entity@@UAEKKKK@Z` (`0x100010a0`), `??_GEntity@@UAEPAXI@Z`
(`0x10001060`), `??_GTWN_IDF@@UAEPAXI@Z` (`0x100011a0`) and
`??_GTWN_FONTOMS@@UAEPAXI@Z` (`0x100016a0`). `?CreateEntity` is the raw
C++ export name `?CreateEntity@@YAPAVEntity@@PAD@Z`.

| ref address | size | body | catalogue symbol / row name | row |
|---|---:|---|---|---:|
| 0x10001000 | 69 | `TWN_FONTOMS_BASE` ctor (vptr, zero matrix/104/value, +18=1, +10=-1) | `??0TWN_FONTOMS_BASE@@QAE@XZ` | 100 |
| 0x10001050 | 5 | folded zero `ret 4` Entity Execute/Realize/LoadState body | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001060 | 32 | shared Entity scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001080 | 8 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001090 | 5 | folded zero `ret 8` f4/CreateState | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x100010a0 | 5 | folded zero `ret 0C` f5 | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100010b0 | 15 | base `Init`: `m_flags=0x10; return 1` | `?Init@TWN_FONTOMS_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | 5 | folded base Realize/ProcessMessage zero `ret 4` | `?ProcessMessage@TWN_FONTOMS_BASE@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x100010d0 | 68 | base `Set6`: six dwords into +0x140 | `?Set6@TWN_FONTOMS_BASE@@UAEKMMMMMM@Z` | 100 |
| 0x10001120 | 23 | base `SetValue`: `m_value[index]=value` | `?SetValue@TWN_FONTOMS_BASE@@UAEKKM@Z` | 100 |
| 0x10001140 | 8 | base `f4`: `mov eax,1; ret 8` | `?f4@TWN_FONTOMS_BASE@@UAEKKK@Z` | 100 |
| 0x10001150 | 67 | `TWN_IDF` ctor | `??0TWN_IDF@@QAE@XZ` | 100 |
| 0x100011a0 | 30 | `TWN_IDF` scalar deleting destructor | `??_GTWN_IDF@@UAEPAXI@Z` | 100 |
| 0x100011c0 | 11 | `TWN_IDF` destructor (vptr then tail-jump Close) | `??1TWN_IDF@@UAE@XZ` | 100 |
| 0x100011d0 | 158 | `TWN_IDF::Open` (CreateFile, ReadHeader, LoadIndex, filename copy) | `?Open@TWN_IDF@@UAEHPBD@Z` | 100 |
| 0x10001270 | 94 | `TWN_IDF::Close` | `?Close@TWN_IDF@@QAEXXZ` | 100 |
| 0x100012d0 | 208 | `TWN_IDF::LoadIndex` (offset/size arrays + record scan) | `?LoadIndex@TWN_IDF@@QAEHXZ` | 100 |
| 0x100013a0 | 59 | `TWN_IDF::ReadHeader` (12-byte header) | `?ReadHeader@TWN_IDF@@QAEHXZ` | 100 |
| 0x100013e0 | 466 | `TWN_IDF::LoadRecord` (32-entry cache + record read) | `?LoadRecord@TWN_IDF@@QAEHH@Z` | 100 |
| 0x100015c0 | 104 | `TWN_IDF::FindField` (`_strcmpi` field scan) | `?FindField@TWN_IDF@@QAEPBDHPBD@Z` | 100 |
| 0x10001630 | 35 | `TwnDist` __stdcall 2D distance | `?TwnDist@@YGMMMMM@Z` | 100 |
| 0x10001660 | 27 | `CreateEntity` (`new TWN_FONTOMS`, 0x22AA8) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001680 | 28 | `TWN_FONTOMS::~TWN_FONTOMS` (destroy member +158, base vptr) | `??1TWN_FONTOMS@@UAE@XZ` | 100 |
| 0x100016a0 | 30 | `TWN_FONTOMS` scalar deleting destructor | `??_GTWN_FONTOMS@@UAEPAXI@Z` | 100 |
| 0x100016c0 | 29 | `TWN_FONTOMS` ctor (base, IDF member +158, final vptr) | `??0TWN_FONTOMS@@QAE@XZ` | 100 |
| 0x100016e0 | 429 | `TWN_FONTOMS::Init` (services 2/3, LoadActions, model target, anim, timer, queue) | `?Init@TWN_FONTOMS@@UAEKPAX@Z` | 99.13 |
| 0x10001890 | 141 | `TWN_FONTOMS::ProcessMessage` (type 0x7E9 payload: context id + x/y/z) | `?ProcessMessage@TWN_FONTOMS@@UAEKPAUMESSAGE@@@Z` | 80.00 |
| 0x10001920 | 8 | `TWN_FONTOMS::f5` (`mov eax,1; ret 0C`) | `?f5@TWN_FONTOMS@@UAEKKKK@Z` | 100 |
| 0x10001930 | 404 | `TWN_FONTOMS::CheckZombi` (zombi scan, distance/side/front bitmask) | `?CheckZombi@TWN_FONTOMS@@QAEHXZ` | 77.31 |
| 0x10001ad0 | 404 | `TWN_FONTOMS::CheckMan` (same for `"man"`) | `?CheckMan@TWN_FONTOMS@@QAEHXZ` | 77.31 |
| 0x10001c70 | 489 | `TWN_FONTOMS::CheckTrace` (3-point v32 traces, bitmask) | `?CheckTrace@TWN_FONTOMS@@QAEHXZ` | 80.45 |
| 0x10001e60 | 217 | `TWN_FONTOMS::UpdateDirection` (combine masks, angle step/speed) | `?UpdateDirection@TWN_FONTOMS@@QAEXK@Z` | 96.61 raw / 100 eff |
| 0x10001f40 | 996 | `TWN_FONTOMS::Execute` (33 ms loop, action queue, speed, event, v23, movement) | `?Execute@TWN_FONTOMS@@UAEKK@Z` | 74.65 |
| 0x10002330 | 137 | `TWN_FONTOMS::SetQueue` (write up to 4 future queue slots) | `?SetQueue@TWN_FONTOMS@@QAEXHHHH@Z` | 100 |
| 0x100023c0 | 8 | `TWN_FONTOMS::Execute` (`mov eax,1; ret 4`) | `?Execute@TWN_FONTOMS@@UAEKK@Z` | 100 |
| 0x100023d0 | 2605 | `TWN_FONTOMS::LoadActions` (35x35 name table + IDF fields -> actions) | `?LoadActions@TWN_FONTOMS@@QAEXPBD@Z` | 96.05 raw / 100 eff |

Four vtables (all 100%): `TWN_FONTOMS_BASE` at `0x100090b8` (11 slots:
dtor, Init, Execute, Realize, f4, f5, ProcessMessage, LoadState,
CreateState, SetValue, Set6), `Entity` at `0x100090e4` (9 slots),
`TWN_IDF` at `0x10009108` (deleting dtor, Open), `TWN_FONTOMS` at
`0x10009110` (11 slots matching base plus TWN overrides).

## Object and data facts

- `TWN_FONTOMS_BASE : Entity`, 0x158 bytes: `+0x004 m_04, +0x00C flags,
  +0x010 handle, +0x018=1, +0x084 matrix[16], +0x104 dword[3],
  +0x140 value[6]` (x/y/z at +140/+144/+148, angle at +150).
- `TWN_FONTOMS` 0x22AA8 bytes: embedded `TWN_IDF m_file` at `+0x158`
  (0x222C0 bytes; 12-byte header, 32x132 field buffer, 32-entry cache,
  `m_hFile` +0x221A0, filename MAX_PATH +0x221AC, offsets/sizes
  +0x222B0/+0x222B4), `m_api` +0x22418, `m_meshService` +0x2241C, `m_target`
  +0x22420 (`GAME_TARGET`), `m_soundService` +0x22424, 35 `TWN_ACTION` rows
  (40 bytes each: name[24], start +0x18, end +0x1C, unk +0x20, speed
  +0x24) at +0x22428, accumulator +0x229A0, anim handle +0x229A4,
  frame/end +0x229A8/+0x229AC, queue[15] +0x229B0, slot byte +0x229F0,
  context id +0x229F8, trace vectors +0x22A00, target id +0x22A84,
  flag +0x22A88, active +0x22A94, active anim +0x22A98, speed +0x22A9C,
  direction +0x22AA0, timer +0x22AA4. All unused gaps are explicit typed
  padding with offset comments.
- `TWN_FONTOMS::ProcessMessage` type `0x7E9` payload is a typed dword
  cursor over `&message->reserved`: context dword, then x/y/z copied to
  `m_target->m_140/144/148` with `m_flag=1`, `m_active=1`.
- Data: all 51 module strings are annotated with `STRING` markers in
  reference address order (including `cyrcle_walk`, `stand_atack`, the
  35-row LoadActions name table, duplicate `name`/`0` literals and the
  `%s`/`%d`/field-name literals); `.data` module block is byte-identical
  to reference (shifted -4 by the CRT prefix). The 12 module floating
  constants are named globals in `d_data.cpp`, annotated `GLOBAL`, and
  their `.rdata` block is byte-identical to reference: 0.25 double,
  0.0f, 0.7f, 1.5f, 1.0f, 0.4900000002235174 double, 0.5 double,
  pi/6f, duplicate 0.057119869f pair, 0.0005f, 0.001f.
- `TWN_FONTOMS_BASE` is the reconstruction-side base name; `TWN_IDF`,
  `TWN_ACTION` and `TWN_VECTOR` are reconstruction-side layout names; the
  interface fields use the shared `COMMON_H` `SERVICE`, `SOUND_API` and
  `GAME_TARGET` types. Reference-visible
  strings are byte-identical.

## Residues (functional identity, compiler codegen differences)

Every open row has the same reference call/branch/field-offset/store set;
none is missing a body, handler, annotation or call.

1. **`TWN_FONTOMS::Init` 99.13 (current report).** Only one instruction differs:
   `mov ecx,0x11` before `rep stosd` in reference vs `mov ecx,0xf` in
   ours. Reference fills 17 dwords (15 queue entries plus two adjacent
   unused/padding dwords, then rewrites the slot byte to 0); ours fills
   the 15 real queue entries and sets the slot byte. The extra dwords are
   overwritten/unused, so behaviour is identical; we did not write past
   the `m_queue[15]` array. All calls, null checks, target initialization,
   `GetBounds` pointer arguments, srand/rand arithmetic and slot init otherwise
   match instruction for instruction (including the single shared failure
   epilogue).
2. **`TWN_FONTOMS::ProcessMessage` 80.00.** Reference increments the
   payload pointer twice and spills/reloads each of the 3 float payload
   words through the argument slot; ours uses the same typed `dword *`
   increments/loads but keeps the y/z copies in registers (3 fewer
   temp-store/reload pairs; 35 vs 41 instructions). Type check, null
   return through the message value, all payload fields, destination
   offsets and flag stores are present; register/temp spill schedule only.
3. **`TWN_FONTOMS::CheckZombi` / `CheckMan` 77.31 (identical bodies
   except the `"zombi"`/`"man"` literal).** Reference evaluates `fwd`
   first (stores it to a float stack slot) then `side` (kept in x87
   across the branches); our VC6 scheduling evaluates `side` first and
   keeps `fwd` in x87, and the three flag locals occupy permuted stack
   slots (`+0x14/+0x18/+0x1c` vs `+0x18/+0x1c/+0x20`). Both `TwnDist`
   calls, both trig products, `fabs`/0.25 test, sign flags, target id
   store and bitmask arithmetic match; pure x87/stack-slot/register
   coloring tie-break (source permutations of fwd/side order, float vs
   double locals and declaration order were tried; inline/duplicate forms
   were worse and reverted).
4. **`TWN_FONTOMS::CheckTrace` 80.45.** Reference has a 0x1c frame
   (includes a separate stack slot for the +22A3C pointer and zero
   fallback temporaries), ours 0x18; reference loads the target angle
   before the pi/6 constant in the `+` expression while ours loads the
   named constant first, and the flag/argument stack colours differ.
   All three `v32` calls with the same 8 arguments, all four vector
   constructions (0.5/0.49 radii, pi/6 offsets), the `m_traceOut`/context
   buffers and the packed return bitmask are present. Pure stack-frame/
   operand-order tie-break.
5. **`TWN_FONTOMS::UpdateDirection` 96.61 raw / 100.00 effective.** Two
   instructions differ only in x87 operand order for the two angle-step
   updates: reference `fld [eax+150]; fadd g_turnStep` vs ours
   `fld g_turnStep; fadd [eax+150]` (same subtraction order pair);
   reccmp's effective match treats this as equal. All three
   `CheckZombi/Man/Trace` calls, mask tests, angle step/direction/speed
   stores are exact.
6. **`TWN_FONTOMS::Execute` 74.65 (current report).** Reference keeps zero in `edi` and
   the 33 ms loop counter in `ebx`; ours has `ebx` as zero and the loop
   counter in a stack slot (frame 0x34 vs 0x30), so snapshot/event stack
   offsets are shifted by 0x0c and several helper calls have swapped
   register roles. The reference also writes the event position through
   `fld/fstp` while ours copies dwords, and the queue-range branch is
   encoded as signed `jl/jg` vs reference `cmp 1/jz/jbe/cmp 3/ja`; the
   slot increment wraps after `inc cl` vs `inc eax`, and the three v23
   calls are scheduled with slightly different argument/temp order. All
   action cases (10/11/0 speed scales), UpdateDirection, both SetQueue
   choice blocks, 15-slot wrap/frame advance, `timer>6000`/`rand`/
   `m_soundService` `"chicken"` event, all three v23 frame branches, target
   movement and base copy are present and exact in values/offsets.
7. **`TWN_FONTOMS::LoadActions` 96.05 raw / 100.00% effective.** Both loops
   use `while (1)` with a top `break` so VC6 leaves them unrotated, the
   inner result is carried by a `bool matched` flag (compiled away to a
   direct branch), and `m_actions[row]` is indexed directly so the action
   base stays `this + row*40` with `+0x22428/+0x22440/+0x22444/+0x2244c`
   member offsets. All 34 name-table strings, `Open`/`memset`/`FindField`/
   `strlen`/`strcmp`/`sscanf` (name/start_action/end_action/speed) and
   `Close` calls, the six field lookups, the `"0"` sentinel jump to the
   record increment, stack locals and branch layout match instruction for
   instruction. Only the callee-saved roles remain swapped: reference keeps
   the IDF member pointer in `ebx` (saved at entry) and the record index in
   `ebp` (saved after `Open`), while ours assigns those roles to `ebp`/`ebx`.
   `reccmp` reports the row as effective 100% because the instruction stream
   is identical modulo that register-role swap; source permutations of loop
   form, declaration order, scopes, local names/types and intermediate locals
   all compile to the same `ebp`/`ebx` choice.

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
  (`0x7616`), and every module body is matched. The `GetBounds` call in
  `Init` now uses the shared typed interface (`m_animHandle`, `m_boundsB`,
  `m_boundsA`), which matches the reference pointer-argument call setup.
- Rich `LIB-DIFF` is the CRT/linker closure only: three module objects
  match `0x0b/8447`, the reference-only `0x0c1c7b` LNK entry and 3
  missing CRT product-10 objects account for the count diffs.
