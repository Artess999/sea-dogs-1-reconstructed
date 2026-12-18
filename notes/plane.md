# PLANE - naval projectile/ammo entity

Status: **IN PROGRESS** (2026-12-17). First pass done: **43/43**
catalogued module bodies implemented and matched, `datacmp` 26 variables / 0
issues, `verexp` empty, all four vtables 100%, PE audit clean in the module
range. Twenty-eight rows are raw-exact plus `HandleCommand2000` effective
100.00* (raw 90.38, only temporary-register names differ in the switch case
bodies); fourteen rows remain compiler stack/scheduling/register tie-breaks,
with every reference call, field store, constant and branch present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **93.08%**, Progress **93.08%**, Implemented 43/43 (raw sum 92.8576%; 14 rows effective below 100) |
| `datacmp --all` | 26 variables, 0 issues (real module data and dead reference data all MATCH) |
| `verexp` | empty (exit 0, 0 lines) |
| `vtable` | 4 tables, 100%: `0x1000a0b0` `PLANE_BASE`, `0x1000a0dc` `Entity`, `0x1000a100` `PLANE_IDF`, `0x1000a108` `PLANE` |
| `.text` | ref `0x82bc`, accepted/analysis `0x8194` (accepted == analysis; `build_debug_vc6.py`: `.text 0x8194 bytes on both sides`) |
| `.rdata` | ref `0x9ce`, accepted `0x95e`, analysis `0x96e` (debug-directory shift); module string/constant block matches bytes/order |
| `.data` | ref `0x24b8`, accepted/analysis `0x2478`; module block `0x1000b030..0x1000b378` byte-identical |
| `.reloc` | ref `0x8b8`, accepted/analysis `0x7d8` |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, four module objects `0x0b/8447`) + RTM `VC98\LIB`, `/ML`, `/GX-`, target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; fingerprint `LIB-DIFF` (module TUs match 4/4; remaining Rich differences are CRT/startup objects: product 12/7291 x1 ref-only and CRT counts x68/x15/x5 vs x60/x12/x3) |
| audit | `blindspots`: `gap-unexplained` 1 (0 with non-padding bytes), 0 strong outside-IDA starts; `structure_audit`: module range `0x10001000..0x10003950` has only padding/data (details below) |

## Inventory and layout

`ref_inventory --target PLANE`: 187 bodies, **43 module**, 144 library, **0
unknown**; export `0x10001740` = `?CreateEntity@@YAPAVEntity@@PAD@Z` (takes
`char *` and ignores it). `--check-catalogue` reports no missing module body.
The catalogue has 43 FUNCTION markers, 19 LIBRARY markers, 26 STRING, 26 GLOBAL
(dead/shared module data) and 4 VTABLE markers.

Four translation units match the reference's four module objects
(`0x0b/8447`):

- `a_base.cpp` - `PLANE_BASE` constructor/vtable methods.
- `b_data_early.cpp` - `g_taskNames`, `PLANE_IDF` methods, `PLANE_SHIP::GetSlot`
  (kept in a separate TU so `/Ob2` does not inline it away).
- `c_plane.cpp` - `PLANE` methods, `CreateEntity`, live string literals.
- `d_data_late.cpp` - trailing dead UI/date strings and month pointer table.

`Entity` has 9 vtable slots; the shared folded Entity stubs are named by the
PDB survivors our build keeps (`??_GEntity@@UAEPAXI@Z` at `0x10001050`,
`?f4@Entity@@UAEKKK@Z` at `0x10001080`, `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z`
at `0x10001090`, `?f5@Entity@@UAEKKKK@Z` at `0x100010a0`).
`PLANE_IDF` destructor is out-of-line in `b_data_early.cpp` so `PLANE::Init`
emits the call to `??1PLANE_IDF` rather than inlining the cleanup.
`PLANE_COMMAND_BLOCK::m_mode` is signed `int` (switch includes `-1`).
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

## Residual rows (first-pass tie-breaks)

Every reference body/call/field/branch is present in these rows; differences are
compiler allocation/order/scheduling. Exact per-row evidence from reccmp diffs:

| address | row | function | observed difference (same behavior) |
|---|---:|---|---|
| 0x10001290 | 94.44 | `PLANE_IDF::Open` | null-handle/bypass path uses a separate `pop edi/pop ebx/ret` without `xor eax` and inverted short branch; reference shares `xor eax,eax` return block with `ReadFile` failure. |
| 0x10001770 | 95.84 | `PLANE::Init` | FP sin/cos chain evaluated in a different stack order (`fstp st(2)` vs store/pop) and outer sort-loop bottom guard (`cmp edx,4` vs `cmp edx,3`); one stack temp slot for the ammo name pointer (`[esp+10]` vs `[esp+1c]`). |
| 0x10001eb0 | 84.12 | `PLANE::EvaluateOrders` | record pointer biased at `+0x3CC` (`m_order`) instead of `+0x3D0` (`m_orderArg`); second order-search keeps an extra `cmp ecx,eax; jl` after match; FP `fstp` order (`fstp st(2)` vs store first). |
| 0x10002200 | 77.03 | `PLANE::GetGroupRatio` | early `if (m_count<=0)` and `for` guard emit two `test/jle` tests (reference one); compiler swaps record-base/value stack slots (`+0x18`/`+0x1c`); compiler rotates target `while (*target>0)` to bottom-tested loop; sum temp `eax` vs `ecx`. |
| 0x100022e0 | 80.87 | `PLANE::BuildTargeters` | first search loop keeps an extra rotated `cmp/jge` and compares memory operand direction (`cmp [eax],edx` vs `cmp edx,[eax]`); second loop reloads `value`/pointer temporaries in different order (`add esi,100` placement). |
| 0x100023d0 | 81.67 | `PLANE::ChooseShipOrder` | same code with `ebp`/`ebx` roles swapped (ref `ebx=0` zero, `ebp=&m_currentId`; ours `ebp=0`, `ebx=&m_currentId`), shifting every offset/register in the body and direct-call epilogues. |
| 0x10002650 | 45.88 | `PLANE::AdvanceGroupOrder` | record-base temp and `value` stack slots swapped (`+0x18`/`+0x1c`); compiler reorders outer/inner loop tests and keeps extra found/branch checks; all `IsHostile/GetGroupRatio/SetShipOrder` calls and target-list logic present. |
| 0x100028c0 | 94.74 | `PLANE::ProcessEngagements` | early `m_count<=0` exit emits a separate `mov eax,[m_count]; pop esi; pop ebx; pop ecx; ret` block; reference jumps into shared epilogue suffix with `eax` already holding `m_count`. |
| 0x10002970 | 72.94 | `PLANE::UpdateFleetOrders` | register/stack allocation differs (ref `ebx=index`, `best` on stack; ours `ebx=best`, index spilled); consequently count/max/sum stack offsets are shifted by one 4-byte slot and loop pointer/count registers differ; condition and ratio operand order match. |
| 0x10002b30 | 96.30 | `PLANE::UpdateShipEffects` | same early-exit epilogue duplication as `ProcessEngagements` (extra `mov eax,[m_count]; pop edi; pop ebx; ret` at end). |
| 0x10002d10 | 90.38 raw / 100* eff | `PLANE::HandleCommand2000` | only temp register choice in `switch` case bodies (`mov ecx,[ecx]` vs `mov edx,[ecx]`); effective 100*. |
| 0x10002db0 | 52.77 | `PLANE::SetShipOrder` | callee-saved allocation swap: ref `esi=this`, `edi=record base`, `ebp=id/orderArg`, `ebx=cmd`; ours `edi=this`, `esi=record base/id`, `ebp=orderArg`, `ebx=cmd`; all branches/calls/case order match. |
| 0x10003150 | 92.93 | `PLANE::UpdateTactics` | early `!m_16C_ship` return emits inline `xor eax/eax; pop esi; add esp,8; ret` instead of `jz` to shared tail; reloads `this` into `ecx` before `GetFleetRatio`; else-branch loads `side` after `m_mode!=1` test instead of before; all switch/body code present. |
| 0x100034a0 | 82.56 | `PLANE::ProcessMessage` | case 2300 has `m_count` tested twice (early guard plus loop guard) and a separate early epilogue; case 2004 hoists `mov eax,1` before store/epilogue; argument register ordering for `HandleCommand2000`/`SetShipOrder` (`lea ecx` before `mov eax` vs ref load/add order); `AddShip` arg temp `edx` vs `eax`. |
| 0x10003860 | 50.41 | `PLANE::IsHostile` | callee-saved allocation swap for `this`/`shipA` (`esi`/`edi` roles swapped); branch/return-value structure now matches (single shared return-1/return-0 paths), all calls/field tests same. |

Rows at 100 include constructors/destructors and Entity stubs, every
`PLANE_IDF` method except `Open`, `PLANE::TickRecords`, `UpdateAmmoSelection`,
`Realize`, `GetFleetRatio`, `AddShip`, `IsOwnShip`, `PLANE_SHIP::GetSlot`, all
four vtables and `CreateEntity`.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__aulldiv` (`ulldiv.obj`), `__aullrem` (`ullrem.obj`), `__ftol` (`ftol.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0x82a4` accepted/analysis vs ref
`0x82bc`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.

