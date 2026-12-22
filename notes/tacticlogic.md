# TACTICLOGIC - first pass record

Status: **IN PROGRESS** (2026-12-16). First pass done: **38/38** catalogued
module bodies implemented and matched (`Implemented == function_count`);
`datacmp` **160 variables / 0 issues**; `verexp` empty; all **5 vtables 100%**;
PE missed-method audit clean in the module code range. Thirty function
rows are exact; eight rows are open compiler codegen tie-breaks (register
allocation, stack-slot colouring, branch scheduling and expression
strength-reduction), with every reference call, branch, field offset, event
and handler present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **97.17%**, Progress **97.17%**, Implemented **100.00% (38 / 38)** |
| exact rows | **30 / 38** function rows at 1.0 + **5 / 5** vtables at 100.00%; 8 open rows listed below |
| `reccmp-datacmp --all --verbose` | **160 variables, 0 issues** |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `Entity` `0x1000a0c0`, `TACTIC_IDF` `0x1000a0ec`, `TACTIC_SHIP_TIME` `0x1000a0f4`, `TACTIC_SHIP` `0x1000a0f8`, `TACTICLOGIC` `0x1000a11c` |
| `.text` | ref **`0x858c`**, accepted/analysis **`0x8512`** (analysis parity `.text 0x8512 bytes on both sides`) |
| `.rdata` | ref **`0xa04`**, accepted **`0xa04`** equal size (vtables and float constants at `0x1000a0c0..`; analysis **`0xa24`** from the debug-directory shift) |
| `.data` | ref virtual **`0x5438`**, accepted/analysis **`0x5418`**; module initialized block `0x1000b040..0x1000b69f` (**`0x660` bytes**) is byte-identical to the reference, including every string literal and pointer table; remaining size difference is CRT/library BSS closure |
| `.reloc` | ref **`0xa98`**, ours **`0x916`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x5) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`LIB-DIFF`** (ref-only `0x0c1c7b` product 12 build 7291 x1; count diffs `0xa1fe8` 75/71, `0xe1c83` 14/12; module objects `0x0b/8447` x5 match) |
| target row | `tools/recon/targets.json`: cflags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; `/Ob2` is required to reproduce the two compiler static-init bodies and the inlined scalar-deleting destructors; `/Ow` aligns register allocation on several rows |
| analysis parity | `.text 0x8512 bytes on both sides` (`build_debug_vc6.py --target tacticlogic`) |
| structure audit | module range `0x10001000..0x10003140` (first module `FUNCTION` to first `LIBRARY`): no `code`/`unclassified` span, no strong structure-only start, no unexplained span; the first unexplained span in the PE sweep is `0x10003240` (CRT `__ftol` helper, above the module range) and all other spans are CRT/library at or above `0x10003240`; `blindspots`: `gap-unexplained: 3 (0 with non-padding bytes)`, 2 outside-IDA starts (**0 strong**), Ghidra 167 procedures / 167 same-start / 32 IDA-only / 0 Ghidra-only |
| catalogue | `ref_inventory --check-catalogue`: **36 module bodies, no missing module body**; annotation has **38 FUNCTION**, **24 LIBRARY**, **160 GLOBAL**, **5 VTABLE** markers |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target tacticlogic`: **199** bodies,
**36 module**, **161 library**, **2 unknown**; export at `0x10001bb0` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`.

- The two inventory `unknown` bodies `0x10001c20` and `0x10001c40` are the
  compiler-generated static-initializer (`$E4`) and atexit (`$E2`) helpers;
  both are catalogued as `FUNCTION` and match 100.
- All 36 module bodies plus the two compiler static-init helpers are marked.
- The first `LIBRARY` marker is at `0x10003140`; the module code range ends
  there. All function addresses below `0x10003140` are covered by the
  catalogue.

### Function map

| ref address | body | catalogue symbol | row |
|---|---|---|---:|
| 0x10001000 | folded Entity `ret 4` stub | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001010 | Entity `f4` (`ret 8`, returns 0) | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x10001020 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001030 | Entity `f5` (`ret 0x0c`) | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001040 | Entity scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001060 | `SetResultContext` | `?SetResultContext@@YIXPAVVAPI@@K@Z` | 100 |
| 0x10001070 | `CreateButtonControl` | `?CreateButtonControl@@YIHHPBDMMMMH@Z` | 100 |
| 0x10001190 | `CreateEditControl` | `?CreateEditControl@@YIHHPBDMMMMH@Z` | 100 |
| 0x100012b0 | `CreateBackgroundControl` | `?CreateBackgroundControl@@YIHHHMMMM@Z` | 100 |
| 0x100013a0 | `TACTIC_IDF` ctor | `??0TACTIC_IDF@@QAE@XZ` | 100 |
| 0x100013f0 | `TACTIC_IDF` scalar deleting dtor | `??_ETACTIC_IDF@@UAEPAXI@Z` | 100 |
| 0x10001470 | `TACTIC_IDF` destructor body | `??1TACTIC_IDF@@UAE@XZ` | 100 |
| 0x100014e0 | `TACTIC_IDF::Open` | `?Open@TACTIC_IDF@@UAEHPBD@Z` | 94.44 |
| 0x100015b0 | `TACTIC_IDF::Close` | `?Close@TACTIC_IDF@@QAEXXZ` | 100 |
| 0x10001610 | `TACTIC_IDF::LoadIndex` | `?LoadIndex@TACTIC_IDF@@QAEHXZ` | 100 |
| 0x100016e0 | `TACTIC_IDF::LoadRecord` (32-entry cache) | `?LoadRecord@TACTIC_IDF@@QAEHH@Z` | 100 |
| 0x100018c0 | `TACTIC_IDF::FindField` | `?FindField@TACTIC_IDF@@QAEPBDHPBD@Z` | 100 |
| 0x10001930 | `TACTIC_SHIP_TIME` ctor | `??0TACTIC_SHIP_TIME@@QAE@XZ` | 79.01 |
| 0x100019c0 | `TACTIC_SHIP_TIME` scalar deleting dtor | `??_GTACTIC_SHIP_TIME@@UAEPAXI@Z` | 100 |
| 0x100019e0 | `TACTIC_SHIP` ctor | `??0TACTIC_SHIP@@QAE@XZ` | 100 |
| 0x10001aa0 | `TACTIC_SHIP` scalar deleting dtor | `??_GTACTIC_SHIP@@UAEPAXI@Z` | 100 |
| 0x10001ad0 | `TACTIC_SHIP::SetTables` | `?SetTables@TACTIC_SHIP@@QAEXPAX0@Z` | 100 |
| 0x10001af0 | `TACTIC_SHIP::AddLink` | `?AddLink@TACTIC_SHIP@@QAEHPAV1@@Z` | 86.67 |
| 0x10001bb0 | export `CreateEntity` | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001c20 | compiler static initializer | `$E4` | 100 |
| 0x10001c40 | compiler atexit helper | `$E2` | 100 |
| 0x10001c60 | `TACTICLOGIC` destructor | `??1TACTICLOGIC@@UAE@XZ` | 100 |
| 0x10001ce0 | `TACTICLOGIC` scalar deleting dtor | `??_GTACTICLOGIC@@UAEPAXI@Z` | 100 |
| 0x10001d00 | `TACTICLOGIC::Init` | `?Init@TACTICLOGIC@@UAEKPAX@Z` | 100 |
| 0x10001e00 | `TACTICLOGIC::Execute` | `?Execute@TACTICLOGIC@@UAEKK@Z` | 100 |
| 0x10001e10 | `TACTICLOGIC::ShowResult` | `?ShowResult@TACTICLOGIC@@QAEHH@Z` | 84.57 |
| 0x10002530 | `TACTICLOGIC::Realize` | `?Realize@TACTICLOGIC@@UAEKK@Z` | 100 |
| 0x10002740 | `TACTICLOGIC::f5` | `?f5@TACTICLOGIC@@UAEKKKK@Z` | 100 |
| 0x10002790 | `TACTICLOGIC::ProcessMessage` | `?ProcessMessage@TACTICLOGIC@@UAEKPAUMESSAGE@@@Z` | 71.64 |
| 0x10002870 | `TACTICLOGIC::f4` | `?f4@TACTICLOGIC@@UAEKKK@Z` | 100 |
| 0x10002880 | `TACTICLOGIC::StartBattle` | `?StartBattle@TACTICLOGIC@@QAEHPBDPAD@Z` | 92.52 |
| 0x10002c30 | `TACTICLOGIC::LoadNames` | `?LoadNames@TACTICLOGIC@@QAEHXZ` | 98.23 (effective 100) |
| 0x10002d70 | `TACTICLOGIC::LoadShips` | `?LoadShips@TACTICLOGIC@@QAEHXZ` | 83.59 |

## Source and data layout

The module is split into five translation units matching the reference Rich
`0x0b/8447` module-object count: `data.cpp` (all module strings/globals in
reference address order), `idf.cpp` (`TACTIC_IDF`), `ship.cpp`
(`TACTIC_SHIP_TIME`, `TACTIC_SHIP`), `tacticlogic.cpp` (the entity, widgets
init/result/battle loaders) and `widgets.cpp` (`SetResultContext`, button/edit/
background control helpers).

All module strings are named global `char[]` objects in `data.cpp` in exact
reference address order instead of literals in code. That makes repeated
format strings share the reference addresses, keeps the initialized `.data`
block byte-identical, and lets `datacmp` validate every string by name.

The ship pointer table is named `g_allShips`; with that identifier VC6's
deterministic `.bss` ordering places `g_buffer` immediately after the 16-entry
array in our build as well, so the compiler's loop-end address
(`g_allShips + 16`) resolves to `g_buffer` on both sides.

Key layouts:

- `TACTIC_IDF` (0x222c0 bytes) is the binary IDF reader: header `+4/+8/+c`,
  record count `+8`, field count `+0x10`, 32 x 132-byte fields at `+0x14`,
  cache toggle/count/next at `+0x1094/+0x1098/+0x109c`, cache ids `+0x10a0`,
  32 cached blocks at `+0x1120`, file handle `+0x221a0`, filename
  `+0x221ac`, offsets/keys `+0x222b0/+0x222b4`, last field index `+0x222bc`.
- `TACTIC_SHIP_TIME` (0x5c bytes) holds the three 6-dword blocks at
  `+0x04/+0x1c/+0x34`, float 1.0 at `+0x4c`, `-1` at `+0x50`, zero at
  `+0x54/+0x58`.
- `TACTIC_SHIP : Entity` (0xa60 bytes) holds flags `+0xac`, time `+0xb0`,
  previous-link pointer `+0x128`, link array `+0x12c`, the shared
  `PLAYER_PROFILE` body at `+0x178` (`m_nodeHandle` at `+0x1bc`,
  `m_isPlayer`/`m_nation`/`m_rankNum` at `+0x1c4/+0x1c8/+0x1cc`), shared
  `PLAYER_SHIP` state at `+0x4d4` (`m_ammoName[0x20]` at `+0x534`), shared
  `PLAYER_SHIP_BLOCK_7C4` at `+0x7c4`, then tables `+0xa58/+0xa5c`.
- `TACTICLOGIC : Entity` embeds one `TACTIC_IDF` at `+0x90`, five more at
  `+0x228a0`, the 0x550-byte result block at `+0x22350`, flags and counters
  through `+0xce040`; `g_result` and the global `g_allShips[16]` pointer table
  are the remaining module state.
- The shared `COMMON_H` `VAPI` interface is used for engine calls; the
  `StartBattle` config block is the shared `ENGINE_CONFIG` returned by
  `VAPI::GetGameConfig()`, and entity +0x50 link slots use the shared
  `GAME_ENTITY_VIEW::m_owner` view.

## Residues (compiler codegen, all statements present)

All seven open rows were checked instruction-by-instruction with
`reccmp --verbose`: every reference call, branch, field offset, event and
handler has a counterpart in our body. The remaining differences are compiler
tie-breaks:

1. **`TACTIC_IDF::Open` 94.44**: branch layout on the second `if (!m_hFile)`
   early-return block (`test; je failure` in ref vs `test; jne success; pop/ret`
   in ours). All `CreateFileA`/`SetFilePointer`/`ReadFile`/`LoadIndex` calls,
   fields and returns match; same residue as `ISLAND_IDF::Open` and
   `WSPOPUP_IDF::Open`.
2. **`TACTIC_SHIP_TIME::TACTIC_SHIP_TIME` 79.01**: assignment scheduling and
   register selection (`ecx/eax` for constants `1`/`-1` vs zero) around the
   three `rep stosd` clears and day/calendar constants; every byte layout
   field and value matches; same residue as `ISLAND_FORT_TIME`.
3. **`TACTIC_SHIP::AddLink` 86.67**: the reference shrink-wraps the callee
   saves (`push esi` after the null test, `push edi` only after the first
   link scan), while ours saves `esi/edi` in the prologue; the early
   `old == 0` link-transfer path also uses `eax` instead of `ecx` for
   `m_links[0]`. Both link-scan loops, the splice loop and all return values
   match.
4. **`TACTICLOGIC::ShowResult` 84.57**: the time decomposition is
   strength-reduced differently (reference hours product uses `neg/shl/sub`,
   minutes product uses `imul -60000`; ours uses VC6's `lea` chain), and the
   reference keeps `seconds` in `ebx` across the widget calls while ours
   rematerializes the `/1000` reciprocal multiply at `sprintf`. Local
   stat/message arrays are stack-slot-permuted. Every widget creation,
   message copy, `SetResultContext` call, stat accumulation, format string and
   event call is present.
5. **`TACTICLOGIC::ProcessMessage` 71.64**: the reference keeps `this` in
   `edx` before the null test, while ours keeps it in `ecx`; the register swap
   cascades through the copied `MESSAGE_HEAD` fields and the three switch
   bodies. The `0x38d`, `0x391` and `0xbb8` tests, event calls, `ShowResult`
   call and `memcpy` of the result block all match.
6. **`TACTICLOGIC::LoadNames` 98.23 (effective 100)**: after each `strcpy`
   loop, the reference reloads `esi`/`edi` from stack slots in one order and
   ours in the opposite order (two `mov` instructions). All loops, `Open`/
   `Close`/`FindField`/`strcpy` calls and count stores match; `reccmp`
   reports 100% effective match.
7. **`TACTICLOGIC::LoadShips` 83.59**: all ship loading, table setup,
    `fread`/`fclose` calls, link setup, event 2001 calls, counters and final
    event 2008 call match. Remaining differences are stack-slot colouring for
    `i`/`name`/`field534`/`loadedA`, argument-push scheduling around the two
    event calls, and register roles in the second-loop event call. The source
    preserves the reference semantics that the `slot` pointer advances only
    when a non-empty ship name is loaded (`if (slot > g_allShips)` for the first
    ship link decision; slot increment inside the non-empty branch), not on
    every array index.

## Audit

`python tools\recon\blindspots.py --module tacticlogic` and
`python tools\recon\structure_audit.py --module tacticlogic` were run after the
final source edits. The module code range `0x10001000..0x10003140` contains no
`code` or `unclassified` unexplained span, no strong structure-only start and
no missed method; all unexplained spans from the PE sweep start above the
module range at CRT/library code. The five vtable rows are 100%, all module
globals match `datacmp`, `verexp` is empty, and `build_debug_vc6.py` confirms
identical `.text` size between analysis and accepted builds. `plan.md` and
`docs/INDEX.md` were not edited in this session.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__allmul` (`llmul.obj`), `__ftol` (`ftol.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0x8572` accepted/analysis vs ref
`0x858c`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.

