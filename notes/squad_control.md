# SQUAD_CONTROL

Status: **IN PROGRESS** (functional identity + second review pass complete at
reccmp closure not reached).

## Numbers (second review pass)

| item | result |
|---|---|
| module bodies | 84 (`ref_inventory --check-catalogue`: 84 module bodies, 85 markers incl. `DllEntryPoint` library review row; no missing module body) |
| reccmp (`--nolib`) | **Accuracy 83.21%**, **Progress 83.21%**, **Implemented 100.00% (84 / 84)** |
| exact rows | 33 / 84 at 100.00% |
| `datacmp --all --verbose` | **137 variables, 0 issues** |
| `verexp` | empty |
| vtables | **3 / 3, 100%** (`SQC_IDF`, `Entity`, `SQUAD_CONTROL`) |
| `.text` parity | accepted == analysis **0xbf9a bytes** (`build_debug_vc6.py`) |
| toolchain | VS6 SP3 `C2` 12.00.8447 (`0x0b/8447` module objects 11/11); CRT RTM `0x0a/8168`; `/ML`; fingerprint **LIB-DIFF** (benign CRT closure, ref-only product 12 build 7291) |
| target flags | `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Gy","/Ow"]` in `tools/recon/targets.json` |

Second pass changes: removed the erroneous module-wide `/GX` (the reference was
built with the default `/GX-`; VC6 still emits SEH frames and catch funclets for
try/catch, with the expected C4530 warning, and the local `SQC_IDF` in
`SQC_SHIP_DATA::Init` no longer gets an unwind frame). Removed the temporary
`#pragma optimize("g", off)` wrappers from `ICON_HP::SetState`/`Flash` and
`SQUAD_CONTROL::DelAllShips`. Reworked `SQC_QUAD`/`ICON_HP` RECT state into
real `RECT` fields with whole-RECT copies and `u0 + du`-style face stores,
which matches the reference's struct-copy/x87 spill shape. Aligned
`SQC_FindChar` with the reference's two `strlen(text)` calls and loop shape.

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
  module code range `0x10001000..0x10007029` the only non-padding span is the
  1-byte `unclassified` tail `0x100027ab` of the `SQC_SHIP_INFO::Draw` switch
  byte table (documented in the catalogue; not code). Other in-range spans at
  `0x10004ff5`, `0x1000691e`, `0x10006a0d`, `0x10006a9a` are padding after
  walked bodies/NOP fill; the 27-byte `code` span `0x1000b4b5` and all other
  unclassified spans are CRT `>= 0x10007029` or the 13 `SEH_*` scope
  descriptors at `0x1000d370..0x1000d430`.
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

## Second-pass improvements

- Removed `/GX` and the two `#pragma optimize("g", off)` blocks; clean VC6
  source only. `Accuracy/Progress` moved **77.89 -> 83.21**.
- `ICON_HP::SetState` 37.61 -> 96.15, `ICON_HP::Flash` 32.86 -> 96.88,
  `DelAllShips` 47.62 -> 97.44, `CreateEntity` 26.55 -> 98.08.
- `SQC_QUAD::SetupEx` 49.43 -> 91.80, `ICON_HP::SetupEx` 54.29 -> 73.39,
  `SQC_FindChar` 49.38 -> 61.08, `SQC_PATH::SQC_PATH` 98.86.
- `SQUAD_CONTROL::Init` 34.17 -> 70.46, `Realize` 36.42 -> 44.71,
  `ProcessMessage` 40.30 -> 46.72, `AddShip` 43.70 -> 57.38,
  `DelShip` 66.27 -> 74.29, `SelectOtherPrev` 70.87 -> 82.03,
  `AddAllShips` 94.64, scalar deleting destructor 41.03 -> 61.82.

## Remaining residues (functional identity reached)

Every reference module body has an implementation, including both catch
handlers on all 13 EH functions. All 84 module rows are matched; the 51
non-exact rows are compiler register-allocation / scheduling / FPU / local
stack-slot / RECT-call-shape tie-breaks, not missing statements or handlers.
The lowest rows are `f4` 3.33%, `f5` 34.20%, `SQC_SHIP_DATA::Init` 33.78%,
`ICON_HP::Update` 35.99%, `SQC_SHIP_INFO::Init` 40.23%,
`SQC_ACTION_ICON::Setup` 41.79%, `SQUAD_CONTROL::Realize` 44.71%,
`ProcessMessage` 46.72%, `SQC_SkipToChar` 47.42%,
`CycleCommandNext` 50.00%, `SQC_SHIP_INFO::Draw` 53.08%,
`SQC_COMMAND::Setup` 53.88%, `ICON_HP::ICON_HP` 57.14%,
`AddShip` 57.38%, `SQC_SHIP_DATA::Draw` 60.78%, `SelectNextShip` 61.04%,
`SQC_FindChar` 61.08%, scalar deleting destructor 61.82%,
`ICON_HP::Setup` 67.13%, `SQC_QUAD::Setup` 68.93%, `Init` 70.46%,
`ICON_HP::SetupEx` 73.39%, `DelShip` 74.29%, `ICON_HP::SetRect` 74.73%,
`SQC_QUAD::SetRect` 76.32%, `CycleCommandPrev` 76.81%,
`SQC_PATH::GetString` 77.27%, `ICON_HP::Realize` 78.38%,
`SQC_COMMAND::Draw` 78.53%, `SelectOtherPrev` 82.03%, etc.

Notable structural causes:

- `f4` / `f5`: reference has a LIFO local stack layout with one `int i` reused
  by all loops, function-scope RECT/flag locals, and (in `f5`) a single
  `int eventBuf[18]` whose frame is 0x78 bytes. Our source is semantically
  equivalent (exception handlers present, same calls/strings/switch tables),
  but VC6 allocates different stack slots/register lifetimes; the earlier
  committed block-scoped form was kept because the rewritten one regressed
  `f4` and introduced an uninitialized read warning.
- `SQC_SHIP_DATA::Init` / `SQC_SHIP_INFO::Init` / `SQC_ACTION_ICON::Setup` /
  `SQC_COMMAND::Setup`: reference keeps one more local RECT copy on the stack
  than our compiler's rematerialized constants (same by-value call arguments,
  no ABI/logic difference). `SQC_IDF` local now has the reference's frame
  shape after `/GX-`; remaining rows are stack-slot/RECT tie-breaks.
- `ICON_HP::Update` / `ICON_HP::Setup` / `SQC_QUAD::Setup` / `SetRect`:
  x87 spill order and FP expression scheduling; the `SQC_QUAD::SetupEx` /
  `ICON_HP::SetupEx` struct-RECT fix removed the semantic field-store mismatch,
  leaving only register/x87 tie-breaks.
- `SQUAD_CONTROL::Init` / `ProcessMessage` / `Realize` / `f4` / `f5` / helper
  loops: register choices, local spill slots, and switch layout; all reference
  branches, calls, event format globals (`aLb_*`, `aLl_*`, `aS_*`, `aS_*`,
  `aGototown_*`, `aAbordageLoader_*`, `aMap*`, `aGotomap*`, `aShip*`) and
  string/table data are present and `datacmp` is clean.
- `SQC_FindChar` / `SQC_SkipToChar` / `GetString`: branch/register tie-breaks
  and the original fall-through/missing-return epilogue shape; semantically
  identical for normal callers.

Catalogue review note: `ref_inventory --check-catalogue` reports one extra
marker on a library body, `0x100076d7` (`DllEntryPoint` / our
`__DllMainCRTStartup@12`), matching the CRT startup marker convention used by
other modules; `--nolib` excludes it, so `function_count` is the reference 84.
