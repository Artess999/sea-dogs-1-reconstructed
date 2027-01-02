# PLANE - naval projectile/ammo entity

Status: **CLOSED** (2026-12-26). **43/43** catalogued module bodies
implemented and matched; `reccmp --nolib` reads Accuracy **100.00%**, Progress
**100.00%**, Implemented **43/43**. `datacmp` 2 variables / 0 issues, `verexp`
empty, all four vtables 100%, PE audit clean in the module range.
`HandleCommand2000` is the only raw tie-break (raw 96.08, effective 100.00*,
only the case-5 argument-pointer register differs); every other module row is
raw-exact. `ProcessMessage` is raw-exact after
binding the converted command/ship-id payload words to const references in
their case blocks, which keeps the temporary definitions ahead of the
call-argument copies (see the ProcessMessage note below). `AdvanceGroupOrder`
is raw-exact after putting `targetId` first in the lookup comparison and
using top-tested `while (1)` target-list scans; this reproduces the reference
frame slots, loop layout and second-loop register swap. `IsHostile` is now
raw-exact; writing `neutral = (sideA == 1 || shipB->m_side == 1)` before the
`!neutral && shipB->m_side == sideA` return check reproduces the reference's
`esi`/`edi` allocation and shared return-0 block layout. `SetShipOrder` is
raw-exact using `memcpy(m_records[index].m_payload, &commandArg[1], 12)` for the
12-byte payload copy, which makes VC6 inline three dword moves and reproduces
the reference `esi`/`edi`/`ebp`/`ebx` allocation. `GetGroupRatio` is
now raw-exact using the reference's un-inverted target loop (`while (1)` with a
top `break`) and shared `goto zero` error exits; `UpdateFleetOrders` is
raw-exact with the locals in reference frame order and the index initialized
before the `if (0 >= m_count)` guard, which makes VC6 assign `ebx` to the index
and `eax` to the shared zero temporary. `BuildTargeters` is raw-exact: keeping
separate base/scan pointers (`PLANE_RECORD *record`, `*scan = record`) and
routing the zero-count guard and `matchIndex < 0` check through the shared
`goto zero` error exit while the loop-exhaustion `return 0` stays a separate
block produces the reference `ecx` count / `eax` scan registers, the
`lea esi,[edi+0x3a4]; mov eax,esi` preheader after `test ecx; jle`, and the
two return-0 blocks.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 43/43 (all rows 100%; `HandleCommand2000` raw 96.08, effective 100.00*) |
| `datacmp --all` | 2 variables, 0 issues (real module data and dead reference data all MATCH) |
| `verexp` | empty (exit 0, 0 lines) |
| `vtable` | 4 tables, 100%: `0x1000a0b0` `GAME_ENTITY`, `0x1000a0dc` `Entity`, `0x1000a100` `IDF`, `0x1000a108` `PLANE` |
| `.text` | ref `0x82bc`, accepted/analysis `0x8294` (accepted == analysis; `build_debug_vc6.py`: `.text 0x8294 bytes on both sides`) |
| `.rdata` | ref `0x9ce`, accepted `0x95e`, analysis `0x96e` (debug-directory shift); module string/constant block matches bytes/order |
| `.data` | ref `0x24b8`, accepted/analysis `0x2498`; module block `0x1000b030..0x1000b378` byte-identical |
| `.reloc` | ref `0x8b8`, accepted/analysis `0x7da` |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, four module objects `0x0b/8447`) + RTM `VC98\LIB`, `/ML`, `/GX-`, target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; fingerprint `LIB-DIFF` (module TUs match 4/4; remaining Rich differences are CRT/startup objects: product 12/7291 x1 ref-only and CRT counts x68/x15/x5 vs x60/x12/x3) |
| audit | `blindspots`: `gap-unexplained` 1 (0 with non-padding bytes), 0 strong outside-IDA starts; `structure_audit`: module range `0x10001000..0x10003950` has only padding/data (details below) |

## Inventory and layout

`ref_inventory --target PLANE`: 187 bodies, **43 module**, 144 library, **0
unknown**; export `0x10001740` = `?CreateEntity@@YAPAVEntity@@PAD@Z` (takes
`char *` and ignores it). `--check-catalogue` reports no missing module body.
The catalogue has 43 FUNCTION, 19 LIBRARY, 50 STRING, 2 GLOBAL (dead/shared
module data) and 4 VTABLE markers (118 markers total).

Four translation units match the reference's four module objects
(`0x0b/8447`):

- `a_base.cpp` - `GAME_ENTITY` constructor/vtable methods.
- `b_data_early.cpp` - `g_taskNames`, `IDF` methods, `PLAYER::GetSlot`
  (kept in a separate TU so `/Ob2` does not inline it away).
- `c_plane.cpp` - `PLANE` methods, `CreateEntity`, live string literals.
- `d_data_late.cpp` - trailing dead UI/date strings and month pointer table.

`Entity` has 9 vtable slots; the shared folded Entity stubs are named by the
PDB survivors our build keeps (`??_GEntity@@UAEPAXI@Z` at `0x10001050`,
`?Init@Entity@@UAEHPAX@Z` at `0x10001070`,
`?CreateState@Entity@@UAEKKK@Z` at `0x10001080`,
`?LoadState@Entity@@UAEKK@Z` at `0x10001090`,
`?ProcessMessage@Entity@@UAEJKKK@Z` at `0x100010a0`).
`IDF` destructor is out-of-line in `b_data_early.cpp` so `PLANE::Init`
emits the call to `??1IDF` rather than inlining the cleanup.
`NAV_SKY_EVENT::m_state` is signed `int` (switch includes `-1`).
`PLANE::ProcessMessage` includes case **2004** (`m_active3498 = 1; return 1;`).

Module data blocks: `0x1000b030..0x1000b378` verified byte-identical (live and
dead strings, `g_taskNames`, month table, `g_dateFormat`, etc.) and annotated so
`datacmp` checks them.

## Audit evidence

- `python tools/recon/blindspots.py --module PLANE`: 187 procedures, 43
  module, 144 library, 0 unknown; annotated 62 at start, 0 interior-only;
  `gap-unexplained: 1 (0 with non-padding bytes)`, 0 strong outside-IDA starts.
  The 125 blind procedures are CRT/library bodies.
- `python tools/recon/structure_audit.py --module PLANE`: 755 starts, 179 IDA
  starts reached, 178 confirmed, 5 outside-IDA (0 strong). In the module code
  range `0x10001000..0x10003950`:
  - `0x10002d91` 3 B `padding` (`8d 49 00`) after `HandleCommand2000`.
  - `0x10003493` 1 B `unclassified`: the high byte of the third relocated
    entry in the `UpdateTactics` switch jump table at `0x10003488..0x10003493`
    (entries `0x10003199`, `0x10003210`, `0x100032f7`); it is followed by the
    10-byte switch map at `0x10003494..0x1000349d` and two `0x90` pad bytes.
  - No `code` span in the module range (the two code spans are in CRT:
    `0x10003a5c`, `0x100088d9`); no strong structure-only starts.
  - `structure_only_outside`: `0x10002d94`, `0x10003060`, `0x10003488`,
    `0x10003494` are the module's jump-table/map data (the first two are the
    relocated jump-table/data positions after `HandleCommand2000`/`UpdateFleetOrders`
    switch tables); `0x10007138` is in CRT. All are weak; none strong.

## Residual row (effective 100%)

Every reference body/call/field/branch is present in this row; the difference
is compiler register allocation. Exact evidence from the reccmp diff:

| address | row | function | observed difference (same behavior) |
|---|---:|---|---|
| 0x10002d10 | 96.08 raw / 100* eff | `PLANE::HandleCommand2000` | case 5 loads the argument pointer into `edx` (`mov edx,[esp+0x14]`) instead of the reference `ecx` (`mov ecx,[esp+0x14]`); the following load/store and grouped case block match, leaving only those two instructions. |

`HandleCommand2000` rechecked against REA on 2026-12-26: IDA and Ghidra
bodies match the source logic and every reference instruction, constant and
branch is present. The grouped `case 1/2/6/7` block is now exact
(`mov edx,[esp+0x14]; mov ecx,[edx]; mov [eax+0x3bc],ecx`). The remaining
difference is two instructions in case 5: our C2 output uses
`mov edx,[esp+0x14]; ... mov ecx,[edx]`, while the reference reuses the base
register (`mov ecx,[esp+0x14]; ... mov ecx,[ecx]`). The C2 local register
allocator (`c2/regalloc/local_color_registers.c`,
`select_local_register.c`) and `split_memory_operands_g5` choose the
temporary pair from rotation state; the record-reference/field-switch source
shape changes that state enough to fix the grouped block, but the case-5
argument-pointer temporary remains `edx`. Recompiling with all installed
front-end/back-end combinations (C1XX 8168/8472, C2 8168/8447) and with
equivalent source shapes (temporaries, pointer/reference/field aliases,
type/expression variants, switch/default/return/CFG forms, header include
and template changes) leaves the same pair. The source shape also keeps
`HandleCommand2000` out of line: the final form avoids inlining into
`ProcessMessage` (using the record reference for the flags access as well
would let `/Ob2` inline the body and change `ProcessMessage`), so
`ProcessMessage(unsigned char *)` stays raw-exact. Effective score is 100%
(raw 96.08%, 49/51 instructions).

`PLANE::ProcessMessage` is raw-exact: the reference loads the payload word
(`mov ecx,[eax+0x10]`) before forming the payload address
(`add eax,0x14`), and case 21/1 overwrites the payload base in place
(`mov eax,[eax+0x14]`). VC6's `globopt/forward_propagate_definitions.c` only
propagates single-def/single-use, non-address-taken front-end temps, so a
plain scalar local is folded back into the call-argument tree and re-emitted in
reverse source order (`lea ecx,[eax+0x14]; mov eax,[eax+0x10]`, with case 21/1
using `edx`). Binding the `dword`-to-`int` converted payload value to a const
reference (`const int &commandArg = (int)cursor->payload.word.word0;` in cases
2007/2000, `const int &shipId = (int)cursor->payload.word.word1;` in case 21/1)
keeps the temporary definition ahead of the call-argument copies; VC6 removes
the temporary object but preserves the definition order, yielding the reference
`mov ecx,[eax+0x10]; add eax,0x14` and `mov eax,[eax+0x14]` register
allocation. The conversion is semantically the same `int` command/id argument
passed to the callee. Recompiled analysis and full `reccmp` rows are 100.00%
for `PLANE::ProcessMessage(unsigned char *)`.

Rows at 100 include constructors/destructors and Entity stubs, every
`IDF` method, `PLANE::Init`, `PLANE::TickRecords`, `PLANE::GetGroupRatio`,
`UpdateFleetOrders`, `SetShipOrder`, `EvaluateOrders` (raw-exact with the
`valid` flag, inner `targetId` scope, local `shipId`, and `sqrtf`),
`ChooseShipOrder` (raw-exact with the indexed friendly-record scan),
`AdvanceGroupOrder`, `UpdateAmmoSelection`, `ProcessEngagements`,
`UpdateShipEffects`, `Realize`, `ProcessMessage`,
`GetFleetRatio`, `UpdateTactics`, `AddShip`, `IsOwnShip`, `IsHostile`,
`PLAYER::GetSlot`, all four vtables and `CreateEntity`.

Open form note (B09-N1): `PLANE::UpdateTactics` (`sd1_source/PLANE/c_plane.cpp:812`)
computes `int result = (int)m_currentShip;` and tests it as a boolean; this
matches the reference 100.00% row (`ref/rea/ida/PLANE/asm/10003150.asm` loads
`[esi+16Ch]` and tests `eax`). A cleaner `if (!m_currentShip) return 0; ...
return ProcessEngagements();` form has not been rebuilt/re-measured in this
notes-only pass.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__aulldiv` (`ulldiv.obj`), `__aullrem` (`ullrem.obj`), `__ftol` (`ftol.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` was `0x8294` at that stage (current sizes are in
the table above); the missing-member scan reports no reference code member
absent from ours; imports are unchanged.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_data_early.cpp`, `c_plane.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `c_plane.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (PLANE)

- Tree state: branch `main`, HEAD `d16d90a1`; unstaged batch S-1 edits (SM-01).
- Scanner: `python tools\recon\style_rules_scan.py --module PLANE --include-exempt --json %TEMP%\opencode\style-audit-after-s1.json`
- Summary: before candidate=11 (r5 9, r8 2) -> after candidate=0; fixed 11, retained 0. Final global scan candidate 549; PLANE candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 5 goto/labels | 9 | 9 | fixed 9 | `PLANE/b_data_early.cpp:56,60,68` `readFailed` -> `fail`; `PLANE/c_plane.cpp:289,293,313,328,339,354` `zero` -> `fail` (standard forward error-exit; codegen unchanged; `ref/rea/ida/PLANE/asm/10001290.asm`, `10002200.asm`, `100022E0.asm`); §8.29 |
| 8 magic/capacity | 2 | 2 | fixed 2 | `PLANE.h:22-23` `PLANE_ORDER_PAYLOAD_COUNT 3`, `PLANE_ORDER_DATA_WORD_COUNT 4`; `PLANE.h:79` `m_payload[...]`; `c_plane.cpp:12` `dwords[...]` |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `PLANE.h` included only by PLANE sources; `NAVIGATOR.h` untouched; only PLANE rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x8294` bytes on both sides.
  - reccmp --nolib: 43/43 implemented, Accuracy/Progress 100.00% (effective 100.00%; pre-existing `PLANE::HandleCommand2000` raw 96.08% unchanged); canonical JSON matches baseline semantically.
  - datacmp: 2 variables / 0 issues; verexp: empty; reccmp-vtable: 4/4 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing HandleCommand2000 raw tie-break unchanged; no open questions.

## Original bug fixes (2027-01-02)

- #63: Changed the cannon IDF lookup from reload_time to the actual reloadtime column, initializing reloadTime from IDF data.
- #132: Zero-initialized and named all m_cannons/m_ammo entries before opening Cannons.idf/goods.idf so missing files or records leave deterministic defaults.
- #133: ChooseShipOrder now rejects index >= m_count instead of allowing index == m_count.
- #134: UpdateShipEffects passes the current ship id pointer (&m_currentId) for SHIP_ORDER_REGROUP instead of the float navTarget.x bit pattern.
- #135: IsHostile checks m_currentShip before reading m_currentShip->m_profile.m_nation and preserves null-current-ship hostility behavior.
- #433: Init zeroes m_command and sets m_state = PLANE_COMMAND_STATE_NONE.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
