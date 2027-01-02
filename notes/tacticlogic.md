# TACTICLOGIC - first pass record

Status: **IN PROGRESS** (2026-12-23). First pass done: **38/38** catalogued
module bodies implemented and matched (`Implemented == function_count`);
`datacmp` **20 variables / 0 issues**; `verexp` empty; all **5 vtables 100%**;
PE missed-method audit clean in the module code range. Thirty-seven function
rows are exact at 1.0; one effective row (`LoadShips`) remains open as a
compiler codegen tie-break (stack-home retention and copy/push scheduling),
with every reference call, branch, field offset, event and handler present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.73%**, Progress **99.73%**, Implemented **100.00% (38 / 38)** |
| exact rows | **37 / 38** function rows at 1.0 + **5 / 5** vtables at 100.00%; 1 open row (`LoadShips`) listed below |
| `reccmp-datacmp --all --verbose` | **20 variables, 0 issues** |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `Entity` `0x1000a0c0`, `IDF` `0x1000a0ec`, `GAME_DATE` `0x1000a0f4`, `PLAYER` `0x1000a0f8`, `TACTICLOGIC` `0x1000a11c` |
| `.text` | ref **`0x858c`**, accepted/analysis **`0x8572`** (analysis parity `.text 0x8572 bytes on both sides`) |
| `.rdata` | ref **`0xa04`**, accepted **`0xa04`** equal size (vtables and float constants at `0x1000a0c0..`; analysis **`0xa24`** from the debug-directory shift) |
| `.data` | ref virtual **`0x5438`**, accepted/analysis **`0x5418`**; module initialized block `0x1000b040..0x1000b69f` (**`0x660` bytes**) is byte-identical to the reference, including every string literal and pointer table; remaining size difference is CRT/library BSS closure |
| `.reloc` | ref **`0xa98`**, ours **`0x916`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x5) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`LIB-DIFF`** (ref-only `0x0c1c7b` product 12 build 7291 x1; count diffs `0xa1fe8` 75/71, `0xe1c83` 14/12; module objects `0x0b/8447` x5 match) |
| target row | `tools/recon/targets.json`: cflags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; `/Ob2` is required to reproduce the two compiler static-init bodies and the inlined scalar-deleting destructors; `/Ow` aligns register allocation on several rows |
| analysis parity | `.text 0x8572 bytes on both sides` (`build_debug_vc6.py --target tacticlogic`) |
| structure audit | module range `0x10001000..0x10003140` (first module `FUNCTION` to first `LIBRARY`): no `code`/`unclassified` span, no strong structure-only start, no unexplained span; the first unexplained span in the PE sweep is `0x10003240` (CRT `__ftol` helper, above the module range) and all other spans are CRT/library at or above `0x10003240`; `blindspots`: `gap-unexplained: 3 (0 with non-padding bytes)`, 2 outside-IDA starts (**0 strong**), Ghidra 167 procedures / 167 same-start / 32 IDA-only / 0 Ghidra-only |
| catalogue | `ref_inventory --check-catalogue`: **36 module bodies, no missing module body**; annotation has **38 FUNCTION**, **24 LIBRARY**, **20 GLOBAL**, **140 STRING**, **5 VTABLE** markers |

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
| 0x10001000 | folded Entity stub (report `Entity::LoadState`) | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x10001010 | folded Entity stub (report `Entity::CreateState`) | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001020 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001030 | folded Entity stub (report `Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001040 | Entity scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001060 | `SetResultContext` | `?SetResultContext@@YIXPAVVAPI@@K@Z` | 100 |
| 0x10001070 | `CreateButtonControl` | `?CreateButtonControl@@YIHHMMMMPBDH@Z` | 100 |
| 0x10001190 | `CreateEditControl` | `?CreateEditControl@@YIHHMMMMPBDH@Z` | 100 |
| 0x100012b0 | `CreateBackgroundControl` | `?CreateBackgroundControl@@YIHHMMMMH@Z` | 100 |
| 0x100013a0 | `IDF` ctor | `??0IDF@@QAE@XZ` | 100 |
| 0x100013f0 | `IDF` scalar deleting dtor | `??_GIDF@@UAEPAXI@Z` | 100 |
| 0x10001470 | `IDF` destructor body | `??1IDF@@UAE@XZ` | 100 |
| 0x100014e0 | `IDF::Open` | `?Open@IDF@@UAEHPBD@Z` | 100 |
| 0x100015b0 | `IDF::Close` | `?Close@IDF@@QAEXXZ` | 100 |
| 0x10001610 | `IDF::LoadIndex` | `?LoadIndex@IDF@@QAEHXZ` | 100 |
| 0x100016e0 | `IDF::LoadRecord` (32-entry cache) | `?LoadRecord@IDF@@QAEHH@Z` | 100 |
| 0x100018c0 | `IDF::FindField` | `?FindField@IDF@@QAEPBDHPBD@Z` | 100 |
| 0x10001930 | `GAME_DATE` ctor | `??0GAME_DATE@@QAE@XZ` | 100 |
| 0x100019c0 | `GAME_DATE` scalar deleting dtor | `??_GGAME_DATE@@UAEPAXI@Z` | 100 |
| 0x100019e0 | `PLAYER` ctor | `??0PLAYER@@QAE@XZ` | 100 |
| 0x10001aa0 | `PLAYER` scalar deleting dtor | `??_EPLAYER@@UAEPAXI@Z` | 100 |
| 0x10001ad0 | `PLAYER::SetTables` | `?SetTables@PLAYER@@QAEXPAX0@Z` | 100 |
| 0x10001af0 | `PLAYER::AddLink` | `?AddLink@PLAYER@@QAEHPAV1@@Z` | 100 |
| 0x10001bb0 | export `CreateEntity` | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001c20 | compiler static initializer (report `$CRT_CPP_Initializer(1)`) | `$E4` | 100 |
| 0x10001c40 | compiler atexit helper (report `$CRT_CPP_Initializer(2)`) | `$E2` | 100 |
| 0x10001c60 | `TACTICLOGIC` destructor | `??1TACTICLOGIC@@UAE@XZ` | 100 |
| 0x10001ce0 | `TACTICLOGIC` scalar deleting dtor | `??_GTACTICLOGIC@@UAEPAXI@Z` | 100 |
| 0x10001d00 | `TACTICLOGIC::Init` | `?Init@TACTICLOGIC@@UAEHPAX@Z` | 100 |
| 0x10001e00 | `TACTICLOGIC::f2` | `?f2@TACTICLOGIC@@UAEKK@Z` | 100 |
| 0x10001e10 | `TACTICLOGIC::ShowResult` | `?ShowResult@TACTICLOGIC@@QAEHH@Z` | 100 |
| 0x10002530 | `TACTICLOGIC::Execute` | `?Execute@TACTICLOGIC@@UAEJK@Z` | 100 |
| 0x10002740 | `TACTICLOGIC::ProcessMessage(unsigned long, unsigned long, unsigned long)` | `?ProcessMessage@TACTICLOGIC@@UAEJKKK@Z` | 100 |
| 0x10002790 | `TACTICLOGIC::ProcessMessage(unsigned char *)` | `?ProcessMessage@TACTICLOGIC@@UAEJPAE@Z` | 100 |
| 0x10002870 | `TACTICLOGIC::Realize` | `?Realize@TACTICLOGIC@@UAEJKJ@Z` | 100 |
| 0x10002880 | `TACTICLOGIC::StartBattle` | `?StartBattle@TACTICLOGIC@@QAEHPBDPAD@Z` | 100 |
| 0x10002c30 | `TACTICLOGIC::LoadNames` | `?LoadNames@TACTICLOGIC@@QAEHXZ` | 100 |
| 0x10002d70 | `TACTICLOGIC::LoadShips` | `?LoadShips@TACTICLOGIC@@QAEHXZ` | 89.85 |

## Source and data layout

The module is split into five translation units matching the reference Rich
`0x0b/8447` module-object count: `data.cpp` (all module strings/globals in
reference address order), `idf.cpp` (`IDF`), `ship.cpp`
(`GAME_DATE`, `PLAYER`), `tacticlogic.cpp` (the entity, widgets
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

- `IDF` (0x222c0 bytes) is the binary IDF reader: header `+4/+8/+c`,
  record count `+8`, field count `+0x10`, 32 x 132-byte fields at `+0x14`,
  cache toggle/count/next at `+0x1094/+0x1098/+0x109c`, cache ids `+0x10a0`,
  32 cached blocks at `+0x1120`, file handle `+0x221a0`, filename
  `+0x221ac`, offsets/keys `+0x222b0/+0x222b4`, last field index `+0x222bc`.
- `GAME_DATE` (0x5c bytes) holds the three 6-dword blocks at
  `+0x04/+0x1c/+0x34`, float 1.0 at `+0x4c`, `-1` at `+0x50`, zero at
  `+0x54/+0x58`.
- `PLAYER : Entity` (0xa60 bytes) holds flags `+0xac`, time `+0xb0`,
  previous-link pointer `+0x128`, link array `+0x12c`, the shared
  `PLAYER_PROFILE` body at `+0x178` (`m_nodeHandle` at `+0x1bc`,
  `m_isPlayer`/`m_nation`/`m_rankNum` at `+0x1c4/+0x1c8/+0x1cc`), shared
  `PLAYER_SHIP` state at `+0x4d4` (`m_ammoName[0x20]` at `+0x534`), shared
  `PLAYER_SHIP_EXTRAS` at `+0x7c4`, then tables `+0xa58/+0xa5c`.
- `TACTICLOGIC : Entity, ENTITY_BASE_FIELDS` embeds one `IDF` at `+0x90` (the
  shared base prefix covers `+0x004..+0x083`), five more at
  `+0x228a0`, the 0x550-byte result block at `+0x22350`, flags and counters
  through `+0xce040`; `g_result` and the global `g_allShips[16]` pointer table
  are the remaining module state.
- The shared `COMMON_H` `VAPI` interface is used for engine calls; the
  `StartBattle` config block is the shared `ENGINE_CONFIG` returned by
  `VAPI::GetGameConfig()`, and entity +0x50 link slots use the shared
  `GAME_ENTITY_VIEW::m_owner` view.
- The widget helpers use the reference declaration order
  `(id, x, y, w, h, text/style[, flags])`. `__fastcall` skips the float
  arguments when filling `ecx`/`edx`, so `id` stays in `ecx`, `text`/`style`
  stays in `edx`, and the float stack homes are unchanged: the helper bodies
  remain instruction-identical while the call-site `mov edx` / float-push
  schedule matches. Catalogue symbols use the resulting PDB names
  `?CreateButtonControl@@YIHHMMMMPBDH@Z`,
  `?CreateEditControl@@YIHHMMMMPBDH@Z` and
  `?CreateBackgroundControl@@YIHHMMMMH@Z`.
- `ShowResult` decomposes `g_battleTime` in place (`hours = g_battleTime /
  3600000; g_battleTime -= hours * 3600000; ...`), reads `seconds` from
  `g_battleTime`, initializes the stat accumulators in the reference emit
  order, and returns through the reference early-return shape.
- `StartBattle` constructs an otherwise unused local `IDF` at entry
  (`0x222c0`-byte stack frame, constructed before the `g_api` null check and
  destroyed on all three exit paths); the member test at `+0x8c` is a
  `SERVICE *` whose slot `+0x6c` call is `SetRenderState(2, 2)`.

## Residues (compiler codegen, all statements present)

All open rows were checked instruction-by-instruction with
`reccmp --verbose`: every reference call, branch, field offset, event and
handler has a counterpart in our body. The remaining differences are compiler
tie-breaks:

1. **`TACTICLOGIC::LoadShips` 89.85**: all ship loading, table setup,
    `fread`/`fclose` calls, link setup, event 2001 calls, counters and final
    event 2008 call match. The second loop uses the reference `for` shape
    (`for (; i < 8; i++)`), so its shared early-return block layout now matches;
    keeping the `cannonballs` assignment before `fclose` retains its stack home
    and matches the reference stack-slot order (`shipName`/`i`/`cannonballs`/
    `playerLoaded`). The remaining differences are compiler tie-breaks:
    the first-loop copy-address scheduling (our store of the loop-1 pointer
    lands before `repne scasb` where the reference schedules it after), the
    loop-2 `fclose` spill from evaluating the pointer before the call (the
    reference computes it after the call), and the resulting loop-2 event-call
    register roles/push schedule. The source preserves the reference semantics
    that the `slot` pointer advances only when a non-empty ship name is loaded
    (slot increment inside the non-empty branch), not on every array index.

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

## Array-offset cleanup H1 (2026-12-30)

- A05: verified the current tree already indexes `g_goods[i]` / `g_items[j]` in
  `TACTICLOGIC::LoadNames`; no pointer cursor remains.
- A04 (`TACTICLOGIC::LoadShips`): applied typed pointer-to-array
  `char (*shipName)[0x40]` in both loops (`shipName = &m_result.m_shipNamesA[0]` /
  `&m_result.m_shipNamesB[0]`, `strlen(*shipName)`, `sprintf(..., *shipName)`, `++shipName`),
  keeping `shipSlot`, `playerLoaded` and loop structure unchanged. The function bytes/relocs
  match baseline exactly (0.898451 retained); earlier indexed+packed-slot variants had
  dropped to 0.857143 / 0.631944.
- Build: tacticlogic analysis rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `idf.cpp`, `ship.cpp`, `tacticlogic.cpp`, `widgets.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (tacticlogic)

- Tree state: branch `main`, HEAD `0cb92486`; style-audit edits unstaged, index untouched.
- Scanner before (`%TEMP%\opencode\style-audit-before-m3.json`): candidate=17, likely_exempt=48, approved_exception=0 (r6 14, r8 3).
- Scanner after (`%TEMP%\opencode\style-audit-after-m3.json`): candidate=2, likely_exempt=51, approved_exception=0 (r6 2, both documented exceptions).
- Triaged: 15 fixed (r6 12, r8 3), 2 retained exceptions.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 0 | 0 | - | - |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 0 | 0 | - | - |
| 4 asm/intrinsics | 0 | 0 | - | - |
| 5 goto | 0 | 0 | - | - |
| 6 names | 14 | 14 | fixed 12: `CreateButtonControl`/`CreateEditControl`/`CreateBackgroundControl` geometry parameters `w`/`h` -> `width`/`height` (`tacticlogic.h:112-114`; `widgets.cpp:10,20,24,41,51,55,72,82,86`; `x`/`y` remain conventional coordinates); exception 2: virtual `f2` declaration/definition | `tacticlogic.h:69`; `tacticlogic.cpp:56`; TOOLS_SHIPEDITOR §8.16 precedent; `?f2@TACTICLOGIC@@UAEKK@Z`; all rows equal baseline |
| 7 byte-walking | 0 | 0 | - | - |
| 8 magic/capacity | 3 | 3 | fixed 3: layout padding globals `g_padC23C`/`g_padEE64`/`g_padEE78` -> `g_pad_C23C`/`g_pad_EE64`/`g_pad_EE78` (scanner `likely_exempt` `layout_placeholder_array`; reference BSS gaps/layout preserved) | `data.cpp:17,24,28`; `reccmp/annotations/tacticlogic.cpp` GLOBAL addresses (`0x1000c230`/`0x1000c238`/`0x1000c2c0` 0x84 gap; `0x1000ee60`->`0x1000ee6c` 8; `0x1000ee74`->`0x1000ee7c` 4) |

- Retained exception (documented in `docs/style-rules-audit.md` §8.20):
  - `tacticlogic.h:69` and `tacticlogic.cpp:56` virtual slot `f2` (`?f2@TACTICLOGIC@@UAEKK@Z`, `TACTICLOGIC` vtable `0x1000a11c` slot 2; same class as §8.1/§8.14).
- New constants: none.
- Renames: `Create*Control` geometry parameters `w`/`h` -> `width`/`height`; BSS padding globals `g_pad*` -> `g_pad_*`.
- Original-engine bug references: none new. GOG patches: none.
- Cross-module checks: no tacticlogic header is included by an external module; only tacticlogic rebuilt.
- Mandatory checks:
  - `build.ps1 -Target tacticlogic`: accepted+analysis OK (`pwsh 7`).
  - `build_debug_vc6.py --target tacticlogic --skip-build`: `.text 0x8572` on both sides.
  - reccmp --nolib: 38/38 implemented, Accuracy/Progress 99.73% (pre-existing `LoadShips` 89.85% residue unchanged), all report rows equal baseline (0 matching/diff/recomp differences).
  - datacmp: 20 variables, 0 issues; verexp: empty; reccmp-vtable: 5/5 100%; annotations lint: clean; git diff --check: clean; pytest: 177 passed; EOL: C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new; one pre-existing open row unchanged.

## Original bug fixes (2027-01-02)

- #47: Initialize `m_worldStateHandle` and `m_playerContext` to zero in the constructor and Init instead of passing uninitialized values to `SetWorldState` and `MSG_ENGINE_SET_PLAYER_CONTEXT`.
- #314: Initialize `m_overlayService = 0` in constructor and Init so StartBattle does not call through garbage.
- #315: Initialize leader's `m_children[0]` self-link when the player ship is created so subsequent NPC AddLink sets m_parent to the leader; keep post-loop self link idempotent.
- #316: Delete existing player ships and reset m_playerCount/m_enemyCount at start of LoadShips before rebuilding.
- #317: Clamp out-of-range ShowResult message index to the last message (lost battle) before indexing messages[5].
- #318: Check GetGameConfig() result for null before reading antialias flags in StartBattle.
- #421: Check `new PLAYER` for null before SetTables in both LoadShips loops; cap LoadNames goods/items record count to PLAYER_GOODS_CAPACITY and bounded-copy names.
- `IDF` closes/frees failures, bounds filename copy and updates cache record (#420).
