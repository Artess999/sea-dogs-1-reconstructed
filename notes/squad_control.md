# SQUAD_CONTROL

Status: **IN PROGRESS** (first pass complete at functional identity; reccmp closure
not reached).

## Numbers

| item | result |
|---|---|
| module bodies | 84 (`ref_inventory --check-catalogue`: 84 module bodies, 85 markers incl. `DllEntryPoint` library review row; no missing module body) |
| reccmp (`--nolib`) | **Accuracy 77.89%**, **Progress 77.89%**, **Implemented 100.00% (84 / 84)** |
| exact rows | 33 / 84 at 100.00% |
| `datacmp --all --verbose` | **137 variables, 0 issues** |
| `verexp` | empty |
| vtables | **3 / 3, 100%** (`SQC_IDF`, `Entity`, `SQUAD_CONTROL`) |
| `.text` parity | accepted == analysis **0xc0fa bytes** (`build_debug_vc6.py`) |
| toolchain | VS6 SP3 `C2` 12.00.8447 (`0x0b/8447` module objects 11/11); CRT RTM `0x0a/8168`; `/ML`; fingerprint **LIB-DIFF** (benign CRT closure, ref-only product 12 build 7291) |
| target flags | `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Gy","/Ow","/GX"]` in `tools/recon/targets.json` |

## Source layout

16 TUs under `sd1_source/SQUAD_CONTROL/` plus `SQUAD_CONTROL.h` and
`reccmp/annotations/SQUAD_CONTROL.cpp` (84 FUNCTION, 1 LIBRARY, 137 GLOBAL,
3 VTABLE markers, plus audit notes). Small functions are split into separate
TUs (`b_quad`/`b2_quad_draw`, `g_path`/`g2_path2`, `h_idf`/`h0_idf_header`,
`i_system`/`i2_system_names`, `k2_helpers`/`k4_helpers`) both to match the
reference's 11 module objects and to stop `/Ob2` from folding/removing the small
reference bodies. `k2_helpers` holds `FindPlayerIndex`/`CountInactive`/
`SetSquadActive`; `k4_helpers` holds the selection/cycle helpers so
`CycleCommandNext`/`UpdateCommandState` call `CountInactive` externally as in
the reference.

## Audit evidence

- `blindspots.py --module SQUAD_CONTROL`: 282 reference procedures; 85 annotated
  at start, 0 interior-only; `documented-unannotated: 3`; **`gap-unexplained: 0
  (0 with non-padding bytes)`**; 194 blind procedures (all CRT/library/startup);
  Ghidra 274 procedures / 247 same-start / 35 IDA-only / 0 Ghidra-only;
  structure 961 starts, 276 IDA starts reached, 262 confirmed, 9 outside-IDA
  starts **0 strong**.
- `structure_audit.py --module SQUAD_CONTROL`: whole-image unexplained spans
  `padding=3114B/27s, data=62B/2s, code=27B/1s, unclassified=131B/14s`; in the
  module code range `0x10001000..0x100033d0` the only span is the 1-byte
  `unclassified` tail `0x100027ab` of the `SQC_SHIP_INFO::Draw` switch byte
  table (documented in the catalogue; not code). The 27-byte `code` span
  `0x1000b4b5` is CRT, outside the module range; all other unclassified spans
  are CRT `>= 0x10007029` or the 13 `SEH_*` scope descriptors at
  `0x1000d370..0x1000d430`.
- Gap documentation (in `reccmp/annotations/SQUAD_CONTROL.cpp` comments):
  `0x10002797` alignment + `SQC_SHIP_INFO::Draw` switch tables; `0x10003693`
  alignment before the `SQC_IDF` scalar deleting destructor; `0x10004f87`
  alignment + `f5` key-handler switch tables (IDA `coverage.before` does not
  split `ProcessMessage` at `0x10005020`); `0x1000d36c` padding + `__ehhandler`
  tail thunks before `0x1000d370` in the CRT/library region.
- 13 EH functions carry 13 pairs of catch funclets (25/52/61-byte IDA-unknown
  rows) and 13 `SEH_*` descriptors; these are compiler-generated EH parts, not
  separate module bodies.
- Weak structure-only starts in the module range (`0x10002798`, `0x10004f88`,
  `0x10004fa8`, `0x10005004`, `0x10005de8`, `0x10006920`, `0x10006a9c`) are
  switch/jump-table data; `0x10008061`/`0x1000bad1` are CRT tables.

## Remaining residues (functional identity reached)

Every reference module body has an implementation, including both catch
handlers on all 13 EH functions. All 84 module rows are matched; the 51
non-exact rows are compiler register-allocation / scheduling / FPU / local
stack-slot / RECT-call-shape tie-breaks, not missing statements or handlers.
The lowest rows are `f4` 20.33%, `f5` 23.98%, `CreateEntity` 26.55%,
`SQC_SHIP_DATA::Init` 30.99%, `ICON_HP::Flash` 32.86%, `SQUAD_CONTROL::Init`
34.17%, `ICON_HP::Update` 35.99%, `SQUAD_CONTROL::Realize` 36.42%,
`ICON_HP::SetState` 37.61%, `ProcessMessage` 40.30%, `SQC_SHIP_INFO::Init`
40.23%, scalar deleting destructor 41.03%, `SQC_ACTION_ICON::Setup` 41.79%,
`AddShip` 43.70%, `SQC_SkipToChar` 46.46%, `DelAllShips` 47.62%,
`SQC_FindChar` 49.38%, `SQC_QUAD::SetupEx` 49.43%, `CycleCommandNext` 50.00%,
`SQC_SHIP_INFO::Draw` 53.08%, `SQC_COMMAND::Setup` 53.88%,
`ICON_HP::SetupEx` 54.29%, `ICON_HP::ICON_HP` 57.14%,
`SQC_SHIP_DATA::Draw` 60.78%, `SelectNextShip` 61.04%, `DelShip` 66.27%,
`ICON_HP::Setup` 67.13%, `SQC_QUAD::Setup` 68.93%, `ICON_HP::Realize` 70.42%,
`SelectOtherPrev` 70.87%, `AddAllShips` 74.07%, `ICON_HP::SetRect` 74.73%,
`SQC_QUAD::SetRect` 76.32%, `CycleCommandPrev` 76.81%, `SQC_PATH::GetString`
77.27%, `SQC_COMMAND::Draw` 78.53%, etc.

Notable structural causes:

- `SQC_SHIP_DATA::Init`: reference has no EH cleanup frame for the local
  `SQC_IDF` object; our module-wide `/GX` emits the frame/state slot. The body
  logic (IDF lookup, texture fallback, flag quad) matches. Reference local
  RECT setup also differs in stack-slot placement.
- `CreateEntity` / `SQUAD_CONTROL::scalar deleting destructor`: the
  compiler-generated implicit constructor uses `??_L` array-ctor helpers and a
  separate `??1SQUAD_CONTROL`; the reference inlined the member construction /
  destruction loops into `CreateEntity` / the scalar destructor. Catalogued
  row addresses and vtable entries are 100% correct.
- `SQC_SHIP_DATA::Init` and other RECT-call sites (`SQC_ACTION_ICON::Setup`,
  `SQC_COMMAND::Setup`, `SQC_SHIP_INFO::Init`, `SQC_QUAD::SetupEx`) differ in
  whether VC6 keeps local `RECT` copies on the stack or forwards constants into
  the by-value argument area, and in x87 spill order. No ABI/logic difference.
- `ICON_HP::SetState` / `ICON_HP::Flash` / `SQUAD_CONTROL::DelAllShips`: VC6
  removes a try/catch whose body has no throwing call under global
  optimization. These three functions wrap their body with
  `#pragma optimize("g", off)` so the reference SEH frame and catch funclets
  are emitted; the consequence is less optimized loop codegen (37.61 / 32.86 /
  47.62%) while the handlers and logic are present and correct.
- `SQUAD_CONTROL::Init` / `ProcessMessage` / `Realize` / `f4` / `f5` / helper
  loops: register choices, local spill slots, and switch layout; all reference
  branches, calls, event format globals (`aLb_*`, `aLl_*`, `aS_*`, `aSs`,
  `aGototown_*`, `aAbordageLoader_*`, `aMap*`, `aGotomap*`, `aShip*`) and
  string/table data are present and `datacmp` is clean.
- `SQC_FindChar` / `SQC_SkipToChar` / `GetString`: reference branch / epilogue
  layout; semantically identical.

Catalogue review note: `ref_inventory --check-catalogue` reports one extra
marker on a library body, `0x100076d7` (`DllEntryPoint` / our
`__DllMainCRTStartup@12`), matching the CRT startup marker convention used by
other modules; `--nolib` excludes it, so `function_count` is the reference 84.
