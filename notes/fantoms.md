# FANTOMS - world/cargo entity first pass

Status: **IN PROGRESS** (2026-12-18). First pass complete: **42/42**
catalogued module bodies implemented and matched
(`Implemented == function_count`); `datacmp` **4 variables / 0 issues**;
`verexp` empty; all five vtables **100%**; PE structural missed-method audit
clean in the module code range. 25 function rows are exact 100%; the
remaining 17 rows are compiler code-generation/layout residues with every
reference call, branch, field offset, string and store present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **90.59%**, Progress **90.59%**, Implemented **42 / 42** (`function_count` 42) |
| exact rows | **25 / 42** function rows at 100%; 5 / 5 vtables 100%; 17 open rows listed below |
| `reccmp-datacmp --all --verbose` | **4 variables, 0 issues**, all MATCH: `g_fantoms_005` (`0.05f`), `g_fantoms_9` (`9.0f`), `g_fantoms_12` (`12.0f`), `g_fantoms_1p5` (`1.5f`) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `Entity`, `FANTOMS`, `IDF`, `FantomCargo`, `FantomShip` |
| `build_debug_vc6.py` | `.text 0xab80 bytes on both sides` (accepted vs analysis) |
| `.text` | ref **0xabcc**, accepted **0xab80** (-0x4c); module code range ref `0x10001000..0x10005070`; difference is ProcessMessage inlining/layout (see residues) |
| `.rdata` | ref **0xa30**, accepted **0xa30** (exact size), analysis **0xa50** (debug directory +0x20); module constants/vtable/data block match (unknown data block byte-identical) |
| `.data` | ref **0x29b8**, accepted/analysis **0x29b8**; module data block `0x1000d030..0x1000d86f` is byte-identical; first data diff is CRT at `0x1000d870` |
| `.reloc` | ref **0xaac**, ours **0xa52** (-0x5a) |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472, `CL` 12.00.8168, `LINK` 6.00.8447) + RTM `VC98\LIB`, `/ML`; **5** module objects `0x0b/8447` matching ref x5; Rich **LIB-DIFF**: ref-only `0x0c1c7b` x2 (LNK 5.12), count diffs `0x10000` 50/49, `0xa1fe8` 78/74, no other differences |
| target flags | `["/Od", "/Og", "/Oi", "/Ot", "/Oy", "/Ob2", "/Gs", "/Gy", "/Ow"]` in `tools/recon/targets.json`; `/Gf` string pooling not used; `/Ob1` tested and rejected (accuracy 79.84) |
| structure audit | module range `0x10001000..0x10005070`: **0** unexplained spans; `structure_only_strong` empty; 2 outside-IDA weak starts `0x10006688`, `0x1000a4d7` (0 strong, CRT); 38 unexplained spans (1305 B: padding 1198/23, data 31/1, code 27/1, unclassified 49/13) all start at or above `0x10008b57` (CRT) |
| `blindspots` | 207 reference procedures, 56 annotated at start, 0 interior-only, 0 documented-unannotated, 151 blind (26558 B, all CRT/startup); `gap-unexplained: 2 (0 with non-padding bytes)`; Ghidra 184 procedures / 183 same-start / 24 IDA-only / 0 Ghidra-only; 920 structure starts, 204 IDA starts reached, 203 confirmed, 2 outside-IDA (0 strong) |
| marker audit | `ref_inventory --check-catalogue` reports `module bodies: 44, marked: 56`, no missing module body; `annotations_lint.py` clean; review list is 12 LIBRARY markers |

## Inventory, catalogue and source

`ref_inventory.py`: **208** bodies, **44 module**, **163 library**, **1
unknown** (`0x100014e3`, Ghidra-only interior procedure inside
`0x100014D0` `FANTOMS::CalcWeight`, not a separate function). The 44 module
bodies include the three CRT functions classified as module by inventory
(`_srand`, `__fsopen`, `_fopen`); all 42 real module functions are
implemented across five translation units matching the reference Rich
module-object count `0x0b/8447 x5`:

- `FANTOMS.h` - complete `FANTOMS`, `FantomsData` (contains `IDF m_idf` at
  offset 0, no `FantomsData` vtable), `IDF`, `FantomShip`, `FantomCargo`
  and record layouts.
- `a_fantoms.cpp` - `FANTOMS` methods (`Init`, `Realize`, `ProcessMessage`,
  `LoadShipNames`, `GetShipName`, `LoadGoods`, `CalcWeight`, inline
  `AddCargo`, destructor), dead shells/crew helpers and module strings.
- `b_idf.cpp` - `IDF` implementation, dead month pointer table/strings,
  `FormatFantomsDate`, float constant definitions.
- `c_ship.cpp` - `FantomCargo`, `FantomShip`, `FantomsData` ctor/dtor and
  goods/special/name methods.
- `d_data.cpp` - `CheckShips`, `CheckCannons`, `CheckNations`,
  `CheckOfficers` and dead data helpers.
- `e_data2.cpp` - `g_zero`, `CheckItems`, `CheckSkills`, `CheckIslands`,
  `LoadAll`.

The reference vtable block order is `Entity` (0x1000c0c8) then `FANTOMS`
(0x1000c0ec), while ours emits `FANTOMS` at 0x1000c0c8 and `Entity` at
0x1000c0fc; contents of all five tables match 100% by name/slot mapping
and the .data module block is byte-identical. Module `.rdata` size `0xa30`
matches the reference exactly. Dead month, shell, crew and format strings
in `.data` are retained (the dead functions are removed by the linker, but
their literals remain in source order, preserving the byte-identical
module data block).

Folded/ICF catalogue names use our PDB survivors: `??_E...` for
`FANTOMS`/`FantomCargo`/`FantomShip` deleting destructors and `??_G...`
for `Entity`/`IDF`; ref `0x10001000` uses `?CreateState@Entity@@UAEKKK@Z`;
`GetShipName` uses `?GetShipName@FANTOMS@@QAEKHPAD@Z` (dword return);
`__chkstk` is catalogued for `__alloca_probe`; all called CRT functions
are `LIBRARY` markers.

## Row table

| ref address | row name | score | note |
|---|---|---:|---|
| 0x10001000 | `Entity::CreateState` | 100 | |
| 0x10001010 | `Entity::Init` | 100 | |
| 0x10001020 | `Entity::LoadState` | 100 | |
| 0x10001030 | `Entity::f5` | 100 | |
| 0x10001040 | `Entity::\`scalar deleting destructor'` | 100 | |
| 0x10001060 | `CreateEntity` | 97.44 | single `lea edi` schedule difference in inlined ctor memset setup |
| 0x100010f0 | `FANTOMS::Init` | 100 | |
| 0x10001120 | `FANTOMS::\`scalar deleting destructor'` | 100 | |
| 0x10001160 | `FANTOMS::Realize` | 100 | |
| 0x10001170 | `FANTOMS::LoadShipNames` | 49.03 | loop/pointer/register layout; all calls, fields, strings and file logic present |
| 0x100012f0 | `FANTOMS::GetShipName` | 55.37 | result pointer in callee-saved register vs ref eax reloads; ref dead bounds branch sequence; same calls/fields |
| 0x100013e0 | `FANTOMS::LoadGoods` | 100 | |
| 0x100014d0 | `FANTOMS::CalcWeight` | 100 | |
| 0x10001530 | `FANTOMS::ProcessMessage` | 67.52 | ref 21 inlined CalcWeight + 23 calls; ours 19 inlined + 25 calls (same 44 AddCargo sites), layout/schedule differences; ref 0x1a70 vs ours 0x1990 bytes |
| 0x10002fa0 | `IDF::IDF` | 100 | |
| 0x10002ff0 | `IDF::\`scalar deleting destructor'` | 100 | |
| 0x10003070 | `IDF::~IDF` | 100 | |
| 0x100030e0 | `IDF::Open` | 94.44 | `!m_hFile` branch duplicates epilogue instead of jumping to shared return block; all calls/fields present |
| 0x100031b0 | `IDF::Close` | 100 | |
| 0x10003210 | `IDF::LoadIndex` | 100 | |
| 0x100032e0 | `IDF::LoadRecord` | 100 | |
| 0x100034c0 | `IDF::FindField` | 100 | |
| 0x10003530 | `FantomCargo::FantomCargo` | 79.01 | constant materialization/register choice (`eax` vs `ecx` for 1/-1) and store schedule; memsets/values match |
| 0x100035c0 | `FantomCargo::\`scalar deleting destructor'` | 100 | |
| 0x100035e0 | `FantomShip::FantomShip` | 100 | |
| 0x100036a0 | `FantomShip::\`scalar deleting destructor'` | 100 | |
| 0x100036d0 | `FantomShip::SetTables` | 100 | |
| 0x100036f0 | `FantomShip::SetName` | 100 | |
| 0x10003750 | `FantomShip::AddGood` | 72.92 | loop/early-return/offset layout; calls/fields match |
| 0x100037e0 | `FantomShip::RemoveGood` | 81.13 | same loop layout/schedule residue |
| 0x10003870 | `FantomShip::AddSpecial` | 93.48 | same minor layout residue |
| 0x100038f0 | `FantomsData::FantomsData` | 100 | |
| 0x10003930 | `FantomsData::~FantomsData` | 100 | |
| 0x10003940 | `FantomsData::CheckShips` | 74.92 | record/loop register layout; calls/fields/strings match |
| 0x100040a0 | `FantomsData::CheckCannons` | 60.59 | local/pointer register layout; calls/fields/strings match |
| 0x10004400 | `FantomsData::CheckNations` | 59.57 | local/pointer register layout; calls/fields/strings match |
| 0x10004580 | `FantomsData::CheckOfficers` | 62.15 | local/pointer register layout; calls/fields/strings match |
| 0x10004900 | `FantomsData::CheckItems` | 98.51 | constant-reference `g_zero` vs inline `"0"` naming/schedule |
| 0x10004a70 | `FantomsData::CheckSkills` | 97.62 | constant-reference `g_zero` vs inline `"0"` naming/schedule |
| 0x10004cb0 | `FantomsData::CheckIslands` | 66.89 | pointer base/loop layout; calls/fields/strings match |
| 0x10004fe0 | `FantomsData::LoadAll` | 100 | |
| 0x10005422 | `__DllMainCRTStartup@12` | 91.78 | CRT startup/Rich library closure difference (ref-only `0x0c1c7b` LNK object) |

All non-exact rows keep the complete reference logic: every reference
handler, branch, string, field offset and called function is represented;
the deltas are VC6 inlining-budget decisions, scheduling/register
allocation and branch-layout tie-breaks. No missing module body or
statement is known.
