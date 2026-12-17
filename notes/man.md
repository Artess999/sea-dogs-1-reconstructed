# MAN - first round record

Status: **IN PROGRESS** (2026-12-17). First pass done: **32/32** catalogue
module bodies implemented and matched (`Implemented == function_count`);
`datacmp` **53 variables / 0 issues**; `verexp` empty; all **5 vtables 100%**;
PE missed-method audit carries 0 blind procedures, 0 unexplained gaps and 0
strong structure-only starts. Twenty-three rows are raw-exact plus one
effective `100.00%*` row (`LoadActions` 96.14 raw); eight rows remain open
compiler codegen tie-breaks (loop-base choice, x87/register scheduling, stack
slot colouring, tail-merge/branch layout). Every reference call, switch arm,
field offset, string, event and data byte is present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **91.99%**, Progress **91.99%**, Implemented **100.00% (32 / 32)** |
| exact rows | **23 / 32** raw 100% + `MAN::LoadActions` effective `100.00%*` (raw JSON 0.9614) + **5 / 5** vtables at 100.00%; 8 open rows listed below |
| `reccmp-datacmp --all --verbose` | **53 variables, 0 issues** (20 `.data` globals + 33 `.rdata` constants, all MATCH); 87 `STRING` markers cover the module literal block |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `MAN_BASE` `0x1000c0c0`, `Entity` `0x1000c0ec`, `MAN_IDF` `0x1000c110`, `MAN` `0x1000c118`, `MAN_CORE` `0x1000c144` |
| `.text` | ref virtual **`0xa60c`**, accepted/analysis **`0xa478`**; analysis parity `.text 0xa478` on both sides (`python tools\reccmp\build_debug_vc6.py --target MAN --skip-build`) |
| `.rdata` | ref **`0xadc`**, accepted **`0xaec`**, analysis **`0xb0c`** (debug-directory shift `0x1c` at `0x1000c0c0` plus 4-byte alignment before constants); module block `0x1000c0c0..0x1000c21c`: accepted vtables sit at the reference addresses/order (slots differ only in relocated function addresses; all 5 tables 100% by symbol), constants `0x1000c170..0x1000c21c` are byte-identical to ref, analysis constants at `0x1000c190..0x1000c23c` are byte-identical |
| `.data` | ref virtual **`0x2598`**, accepted/analysis **`0x2558`**; module initialized block **`0x1000d030..0x1000d447`** (`0x418` bytes) is byte-identical to ref, including all literal strings, dead controls/model globals, month pointer table/names and date format; remaining delta is CRT closure |
| `.reloc` | ref **`0xaec`**, accepted/analysis **`0xa6e`** |
| toolchain | VS6 **SP3** `C2` 12.00.**8447**, `CL` 12.00.8168, `C1`/`C1XX` 12.00.8472, `LINK` 6.00.8447 + RTM `VC98\LIB`, `/ML`; module objects `0x0b/8447` x5 + RTM CRT `0xa1fe8` 8168; Rich **LIB-DIFF** (ref 8 entries / ours 7; ref-only `0x0c1c7b` product 12 build 7291 x1; count diffs `0x10000` 50/48, `0xa1fe8` 77/74, `0xe1c83` 15/14; module objects 5/5 match) |
| target row | `tools/recon/targets.json`: `cflags` `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Gy","/Ow"]`; `/Ob2` is reference-required so `MAN_IDF`'s scalar deleting destructor inlines its destructor body (100% instead of a call) |
| source layout | five TUs: `a_base.cpp` (dead controls globals, `CreateEntity`, `MAN_BASE`), `b_idf.cpp` (`MAN_CONTROLS::Find`, `MAN_IDF`), `c_man.cpp` (`MAN` ctor, `Execute`, `Init`, `ProcessMessage`, `f5`), `d_logic.cpp` (`Update`, `CheckCollision`, `Realize`, `LoadActions`, `LoadSnd`), `e_data.cpp` (month/date globals and 33 constants in reference order) |
| analysis parity | `.text 0xa478 bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target MAN --skip-build`) |
| structure audit | module code range `0x10001000..0x10004b00` (first module `FUNCTION` to first `LIBRARY` `??3` at `0x10004b00`): no `code` span, `structure_only_strong` empty; two 1-byte `unclassified` spans at `0x100020d3` and `0x10002503` are documented switch-table pointer bytes (see Audit evidence); all other spans are CRT/library at `>= 0x10004b00` |
| `blindspots` | 198 procedures loaded, 194 annotated at start / 2 interior-only / 2 documented-unannotated, **0 blind**, **`gap-unexplained: 0` (0 with non-padding bytes)**, Ghidra 171 procedures / 169 same-start / 29 IDA-only / **0 Ghidra-only**; 6 outside-IDA starts, **0 strong** (4 module switch-table bases `0x100020c4`, `0x100024e8`, `0x10003dac`, `0x10003db8` + CRT tables `0x10006721`, `0x100097af`) |
| annotations lint | `annotations_lint.py reccmp\annotations\MAN.cpp --strict` clean (exit 0) |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target MAN`: **200 bodies, 18 module,
166 library, 16 unknown**; export `0x100016f0` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. `--check-catalogue` reports
`module bodies: 18, marked: 198` with no missing module body; the review list
is only the expected `unknown`/`module`/`library` rows.

The 16 IDA `unknown` rows are:

- twelve real module methods that IDA left unnamed: `0x10001130`
  `MAN_CONTROLS::Find`, `0x10001370` `MAN_IDF::Close`, `0x10001680`
  `MAN_IDF::FindField`, `0x10001710` `MAN` scalar deleting destructor,
  `0x10001750` `MAN::MAN`, `0x100017a0` `MAN::Init`, `0x10001a80`
  `MAN::ProcessMessage`, `0x10002520` `MAN::Update`, `0x100029b0`
  `MAN::CheckCollision`, `0x100031a0` `MAN::Realize`, `0x10003f00`
  `MAN::LoadActions`, `0x10004980` `MAN::LoadSnd`;
- four non-body/mis-split entries: `0x100020d8` (message byte table),
  `0x10002153` (interior of `MAN::f5`, whose real start is `0x10002150` -
  IDA split off the first 3 prologue bytes), `0x10002504` (16-byte case table
  plus padding) and `0x10003e74` (tail of `MAN::Realize`'s byte table up to
  `0x10003eef`, followed by the real `MAN::Execute` stub at `0x10003ef0`).

The catalogue has **32 FUNCTION**, **166 LIBRARY**, **53 GLOBAL**, **87
STRING** and **5 VTABLE** markers. `MAN::f5` is catalogued at its true start
`0x10002150`; the IDA row at `0x10002153` is documented in the catalogue
notes. Strings in `.data` are compiler literals referenced directly from
code and are documented with `STRING` markers; the 53 `GLOBAL` markers cover
the 20 initialized `.data` globals and 33 `.rdata` constants compared by
`datacmp`.

### Function map

| ref address | body | catalogue symbol / row name | row |
|---|---|---|---:|
| 0x10001000 | `MAN_BASE` ctor | `??0MAN_BASE@@QAE@XZ` | 100 |
| 0x10001050 | folded Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001060 | folded Entity `CreateState` (`xor eax,eax; ret 8`) | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001070 | folded Entity `ProcessMessage`/`LoadState` ret-4 zero | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001080 | folded Entity `f5` ret-0c zero | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001090 | `MAN_BASE::Init` (`m_flags=0x10; ret 1`) | `?Init@MAN_BASE@@UAEKPAX@Z` | 100 |
| 0x100010a0 | folded `MAN_BASE::ProcessMessage`/`Realize` ret-4 zero | `?ProcessMessage@MAN_BASE@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x100010b0 | `MAN_BASE::Set6` six floats into `m_value` | `?Set6@MAN_BASE@@UAEKMMMMMM@Z` | 100 |
| 0x10001100 | `MAN_BASE::SetValue` | `?SetValue@MAN_BASE@@UAEKKM@Z` | 100 |
| 0x10001120 | `MAN_BASE::f4` (`mov eax,1; ret 8`) | `?f4@MAN_BASE@@UAEKKK@Z` | 100 |
| 0x10001130 | `MAN_CONTROLS::Find`: 96-entry stride-0x14 lookup | `?Find@MAN_CONTROLS@@QAEHHH@Z` | 77.78 |
| 0x10001160 | `MAN_IDF` ctor | `??0MAN_IDF@@QAE@XZ` | 100 |
| 0x100011b0 | `MAN_IDF` scalar deleting destructor (inlined dtor body) | `??_EMAN_IDF@@UAEPAXI@Z` | 100 |
| 0x10001230 | `MAN_IDF::~MAN_IDF` | `??1MAN_IDF@@UAE@XZ` | 100 |
| 0x100012a0 | `MAN_IDF::Open` | `?Open@MAN_IDF@@UAEHPBD@Z` | 94.44 |
| 0x10001370 | `MAN_IDF::Close` | `?Close@MAN_IDF@@QAEXXZ` | 100 |
| 0x100013d0 | `MAN_IDF::LoadIndex` | `?LoadIndex@MAN_IDF@@QAEHXZ` | 100 |
| 0x100014a0 | `MAN_IDF::LoadRecord` | `?LoadRecord@MAN_IDF@@QAEHH@Z` | 100 |
| 0x10001680 | `MAN_IDF::FindField` | `?FindField@MAN_IDF@@QAEPBDHPBD@Z` | 100 |
| 0x100016f0 | export `CreateEntity` (`new MAN`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001710 | `MAN` scalar deleting destructor | `??_GMAN@@UAEPAXI@Z` | 100 |
| 0x10001750 | `MAN::MAN` ctor | `??0MAN@@QAE@XZ` | 100 |
| 0x10001780 | shared `Entity` scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100017a0 | `MAN::Init` | `?Init@MAN@@UAEKPAX@Z` | 95.01 |
| 0x10001a80 | `MAN::ProcessMessage(MESSAGE *)` | `?ProcessMessage@MAN@@UAEKPAUMESSAGE@@@Z` | 74.00 |
| 0x10002150 | `MAN::f5(DWORD,DWORD,DWORD)` | `?f5@MAN@@UAEKKKK@Z` | 50.83 |
| 0x10002520 | `MAN::Update(int)` | `?Update@MAN@@QAEXH@Z` | 60.31 |
| 0x100029b0 | `MAN::CheckCollision` | `?CheckCollision@MAN@@QAEXXZ` | 27.91 |
| 0x100031a0 | `MAN::Realize(DWORD)` | `?Realize@MAN@@UAEKK@Z` | 63.34 |
| 0x10003ef0 | `MAN::Execute` stub (`mov eax,1; ret 4`) | `?Execute@MAN@@UAEKK@Z` | 100 |
| 0x10003f00 | `MAN::LoadActions` | `?LoadActions@MAN@@QAEXPBD@Z` | 96.14 (`100.00%*`) |
| 0x10004980 | `MAN::LoadSnd` | `?LoadSnd@MAN@@QAEXPBD@Z` | 100 |

## Object and interface layout

- `MAN : MAN_CORE : MAN_BASE : Entity`, total size **`0x2333c` (144188)**
  verified against a VC6 offset probe. `MAN_BASE` adds `m_id` `+4`,
  `m_08` `+8`, `m_flags` `+0xC`, `m_handle` `+0x10`, `m_14/+18`, `m_7C`,
  `m_E4`, `unk_104[3]` and `m_value[6]` `+0x140..+0x157`; `MAN_CORE` adds
  cached `m_158/m_15C/m_160`, `unk_164`, `m_gameInfo` `+0x168`, `unk_16C`;
  `MAN` embeds `MAN_IDF m_idf` at `+0x170` (`0x222c0` bytes).
- `MAN` live fields after the IDF: `m_api` `+0x2245C`, `m_service2`
  `+0x22460`, `m_actionId` `+0x22474`, `m_actionEnd` `+0x22478`,
  `m_model` `+0x22488`, `m_sab1/m_sab2` `+0x224A4/+0x224AC`, `m_service3`
  `+0x224CC`, `m_actions[39]` at `+0x224E8` (40-byte stride: name[24],
  start/end at `+0x18/+0x1C`, speed at `+0x24`; `LoadActions` memsets only
  `0x578` = 35 records), `m_ring[17]` `+0x22BC8` with `m_currentIndex` byte
  `+0x22C0C`, `m_path_22E9C[0x34]` `+0x22E9C`, `m_buf_22DA4`/`m_buf_22DF4`
  and `m_buf_22F1C` (0x50 each), `m_sndNames[12][0x50]` `+0x22F6C`,
  `m_2332C`, `m_23330`, `m_controls` `+0x23334`, `m_extra` `+0x23338`.
- `MAN_IDF` layout: headers `+4/+8/+C`, field count `+0x10`, 32 x
  132-byte fields `+0x14`, cache control `+0x1094`, cache ids `+0x10A0`,
  32 cached blocks `+0x1120`, handle `+0x221A0`, current record `+0x221A4`,
  filename `+0x221AC`, offset/key tables `+0x222B0/+0x222B4`, last field
  index `+0x222BC`.
- `MAN_API` (79 slots through `v78`), `MAN_SERVICE` (33 slots through `v32`),
  `MAN_ENTITY_OBJ` (`m_flags` `+0xC`, `m_handle` `+0x10`, `m_110/m_11C/
  m_128/m_134`, `x/y/z` `+0x140/+0x144/+0x148`, `angle` `+0x150`),
  `MAN_SEGMENT` (`m_flags` `+0x20`, `m_name[4]` `+0x24`) and
  `MAN_CONTROL_ENTRY` (`m_00`, `m_0C`, `m_10`) are typed in `MAN.h`; no raw
  pointer arithmetic or dummy/volatile hacks are used.
- `CreateEntity` lives in `a_base.cpp`, separate from `MAN::MAN` in
  `c_man.cpp`, so `/Ob2` does not inline the `MAN` constructor into the
  factory, while `MAN_IDF`'s scalar deleting destructor still inlines its
  body as in the reference.
- Module `.data` block: dead controls strings `RESOURCE\INI\controls.ini`
  `0x1000d030`, `control%d` `d04c`, `Controls` `d058`,
  `[ControlLayout]`-style string `d064`, dead count `d074`, dead `"model"`
  `d078`; 87 code-referenced literals `d080..d395`; `g_months[12]` pointer
  table `d398`; month names `d3c8..d433`; `g_dateFormat` `d434` (17 bytes)
  ending at `d444` plus 3 alignment bytes to `d447`.
- Module `.rdata` constants `0x1000c170..0x1000c21c` (33 float/double
  globals) are declared in `e_data.cpp` in reference order; bit-exact double
  values for the truncated constants (`g_d_0091`, `g_d_0395`, `g_d_0275`,
  `g_d_0285`, `g_f_00001`) were recovered from the reference bytes.

## Residues (compiler codegen, all statements present)

A scripted Capstone call-site comparison (direct call targets by symbol and
indirect vtable slot offsets, accounting for IAT address order in the
analysis build) shows every reference call target/offset present in each
residual body. The open rows are codegen tie-breaks only:

1. **`MAN_CONTROLS::Find` 77.78**: the reference walks the array with its
   loop register based at `entry+0x0C` (`add ecx,0x110`, comparing
   `[ecx-0xC]`, `[ecx]`, `[ecx+4]`); ours bases the same pointer at
   `entry+0x10` (`add ecx,0x114`, comparing `[ecx-0x10]`, `[ecx-4]`,
   `[ecx]`). The two comparisons and match branch order are identical.
2. **`MAN_IDF::Open` 94.44**: same four calls (`CreateFileA`,
   `SetFilePointer`, `ReadFile`, `LoadIndex`) and same failure paths; only
   the shared return-0 block/`xor eax,eax` layout around the `LoadIndex`
   failure differs (the same early-return residue as the sibling IDFs).
3. **`MAN::Init` 95.01**: all 10 vtable calls match (slots `0x74`, `0x7C`,
   `0xA8`, `0xB8`, `0xC8` x2, `0xEC` x2, `0xF0`, `0xF8`) and all
   fields/events match; remaining diff is store scheduling and register
   allocation around the `toolbarB` event and `m_22C74` / `m_22478` stores.
4. **`MAN::ProcessMessage` 74.00**: all 19 call sites/slots match
   (`LoadActions`, `LoadSnd`, `_sprintf`, `__strcmpi`, vcall slots `0x18`,
   `0x20`, `0x4C`, `0x50`, `0x54`, `0x5C` x2, `0x8C` x3, `0xA0`, `0xA8`,
   `0xB8` x3); all message arms (`9100/9111/9191/9211/3026/1919/23/2025`
   plus default), payload cursor increments, string fields and switch
   tables are present. Remaining diff is frame/register scheduling and
   branch-layout arrangement of the same decision tree.
5. **`MAN::f5` 50.83**: all 6 calls (`MAN_CONTROLS::Find` x2 and vcall slots
   `0x84`, `0xA8`, `0xB8`, `0x138`) and both switch tables match; our
   compiler lays out the outer `switch(msg)` as a compare tree rather than
   the reference's `sub/dec/sub` chain and chooses different GP/x87
   registers. Every handler and field write is present.
6. **`MAN::Update` 60.31**: all 7 calls (`_rand`, `_srand`, `GetTickCount`
   via the IAT, and vcall slots `0xA0`, `0xA8`, `0xAC`, `0xB8`) match; the
   reference's x87 expression order and loop/stack-slot colouring differ
   around the position/angle integration block.
7. **`MAN::CheckCollision` 27.91**: the five `v32` calls through slot
   `0x80`, the seven oriented probe vector pairs, the `v26/v27` counter and
   all six movement/angle adjustment branches match the reference
   pseudocode. The low score is stack-slot colouring (`0x98` frame), x87
   expression order and branch layout; no statement is missing. This is the
   largest codegen residue of the module.
8. **`MAN::Realize` 63.34**: reference emits 16 call instructions, ours 15
   because the compiler tail-merges the `GetAsyncKeyState` arm's
   `m_service2->v23(m_22C70,(float)old)` with the reverse-action arm at one
   shared call site; all five dynamic `v23` paths (start==end, key branch,
   action 334, increment and decrement), `Update`, `rand`,
   `CheckCollision`, `GetAsyncKeyState`, all four `v46` (slot `0xB8`), two
   `v42` (slot `0xA8`), one `v01` (slot `0x4`) and all five dynamic `v23`
   (slot `0x5C`) paths, and all switch tables are present. Other differences
   are x87/store scheduling and branch layout.
9. **`MAN::LoadActions` 96.14 raw / `100.00%*` effective**: rewriting the
   loops as `while (1) { if (cond) break; ... }` produced the reference's
   unrotated loop layout and reduced the diff to swapped callee-saved roles:
   ref uses `ebx = this+0x170` (`m_idf`) and `ebp = record`, ours uses
   `ebp = m_idf` and `ebx = record`. All 12 calls (`Open` via slot 4,
   6 `FindField`, 4 `sscanf`, `Close`) match; only register roles differ.

All other 23 function rows are raw 100%, and every vtable table is 100%.

## Audit evidence

- `python tools\recon\blindspots.py --module MAN`: `blind: 0 procedures, 0
  bytes`, `documented-unannotated: 2` (the two non-body IDA rows documented
  in the catalogue notes: `0x100020d8` message byte table and `0x10002153`
  `f5` interior; `0x10002504` is documented in prose as well),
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
  `mov dl,[eax+0x10002504]` / `jmp [edx*4+0x100024e8]` (f5); the weak
  outside-IDA starts `0x100020c4` and `0x100024e8` cause the PE sweep to
  decode the table bytes as code alongside the table marks, leaving those
  single trailing bytes uncovered. All other unexplained spans are
  CRT/library at/above `0x10004b00` (36 spans total: 22 padding, 1 data, 1
  code, 12 unclassified). The other weak outside-IDA starts are the
  documented Realize table bases `0x10003dac`/`0x10003db8` (inside the
  module range) and CRT pointer tables `0x10006721`/`0x100097af`.
- Non-function data/mis-splits are documented in the catalogue header:
  `0x100011a3..0x100011af` alignment NOPs before the `MAN_IDF` scalar
  destructor, `0x100020c3` NOP, ProcessMessage jump table
  `0x100020c4..0x100020d7` and byte table `0x100020d8..0x10002147`,
  `0x10002148..0x1000214f` NOPs, f5 jump table `0x100024e8..0x10002503`
  and byte table `0x10002504..0x10002513`, `0x10002514..0x1000251f` NOPs,
  and Realize's switch tables `0x10003dac..0x10003eef` between
  `0x10003dab` and the `MAN::Execute` stub at `0x10003ef0`.
- Data verification: `.data` module block `0x1000d030..0x1000d447` and
  `.rdata` constants are byte-for-byte equal to the reference in both
  accepted and analysis builds; `datacmp` reports all 53 `GLOBAL` variables
  MATCH with 0 issues; `verexp` empty; `reccmp-vtable` 5 tables 100%.
- `ref_inventory.py --check-catalogue reccmp\annotations\MAN.cpp`: module
  bodies 18, marked 198, no missing module body;
  `annotations_lint.py reccmp\annotations\MAN.cpp --strict` clean.
