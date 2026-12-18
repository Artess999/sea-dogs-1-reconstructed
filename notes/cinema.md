# Cinema - cutscene / in-engine cinema controller

Status: **IN PROGRESS** (2026-12-18). First pass done: **38/38**
catalogued module bodies implemented and matched, `datacmp` **104 variables /
0 issues**, `verexp` empty, all three module vtables **100%**, `.text` parity
between accepted and analysis builds, and the PE audit clean in the module
range (`gap-unexplained 0`, `0 strong` structural starts). Twenty-three of the
38 reccmp rows and all three vtable rows are exact 100.00%; the remaining
rows are register-allocation / stack-slot / instruction-scheduling residues
(and one shared-tail / string-literal label residue), with every reference
statement, call, switch arm, field update and branch present in our source.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **92.65%**, Progress **92.65%**, Implemented **38 / 38** (`function_count` 38) |
| exact rows | **23 / 38** functions + **3 / 3** vtables at 100.00%; open rows: `ApplyEvent` 87.12, `ParseRecords` 41.20, `LoadModel` 68.09, `GetRatio` 49.74, `CINEMA_FRAME::Realize` 75.86, `Advance` 68.54, `Dispatch` 95.92, `UpdateModel` 92.45, `Next` 86.73, `OpenFile` 95.31, `CreateFrameA` 95.50, `StartEffect` 97.86, `Load` 98.57, `f5` 92.86, `??1ifstream` 75.00 |
| `reccmp-datacmp --all --verbose` | **104 variables, 0 issues** (all module `.data`/`.bss` globals and strings + `filebuf::openprot` MATCH; `g_bss_DFFC/E000/E004` all-zero MATCH) |
| `reccmp-verexp` | empty |
| `reccmp-vtable` | **3 tables, 100%** (`0x1000c0c8` CINEMA, `0x1000c0ec` Entity, `0x1000c11c` CINEMA_FRAME) |
| `.text` | ref `0xa250`; accepted/analysis **`0xa220`** (-0x30); accepted and analysis `.text` byte counts equal `0xa220` |
| `.rdata` | ref `0xd6f`; accepted **`0xd6f`** (equal), analysis `0xd8f` (+0x20 debug directory) |
| `.data` | ref `0x25cc`; accepted/analysis `0x25ec` (+0x20: literal/CRT tail; module initialized/global symbol block matches by datacmp) |
| `.reloc` | ref `0xb68`; accepted/analysis `0xb5e` (-0xa) |
| toolchain | VS6 **SP3** (`0x0b/8447` module object, 1 TU) + RTM `VC98\LIB`, `/ML`, `/GX-`; flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` |
| Rich (`toolchain_fingerprint.py --ours accepted/Cinema.dll`) | **`COMPILER-MATCH`**: all 7 reference entries match exactly; ref-only -, ours-only -, count diffs - |
| `ref_inventory --check-catalogue` | 269 bodies, **38 module**, 222 library, 9 unknown; **no missing module body**; review extras are the 222 LIBRARY CRT/iostream markers (and `0x1000165f` `_DllMain@12_1`, the CRT default DllMain body) |
| audit | `blindspots`: 268 procedures, annotated 259 at start, 0 interior-only, documented-unannotated 1 (`0x100022e8` byte table), 8 blind CRT helpers (111 B), `gap-unexplained 0`, Ghidra 232 / 231 same-start / 0 only; `structure_audit`: 3 structure-only outside-IDA starts, all weak (`0x100022b8` Dispatch jump table, `0x10003df0` ApplyEvent jump table, `0x1000aad7` CRT/library), **0 strong**; code spans only library `0x1000a3d1` (`__seh_longjmp_unwind@4`) |

## Inventory and catalogue

`ref_inventory`: 269 bodies, **38 module**, 222 library, 9 unknown; export
`0x10001000` (`?CreateEntity@@YAPAVEntity@@PAD@Z`, `__declspec(dllexport)`).
The module is one translation unit (`0x0b/8447` x1). The 38 module bodies are
the 11 `CINEMA` methods/virtuals (plus scalar deleting destructor and folded
Entity stubs), the 14 `CINEMA_FRAME` methods/virtuals (+ scalar deleting
destructor), and the two module-inline `ifstream` bodies (`??1ifstream` at
`0x10004718` and `?close@ifstream` at `0x1000472b`). The unknown
`0x100022e8` is the 40-byte switch byte table for `CINEMA::Dispatch` in
`.text` (bytes all 0..11), not a function; the remaining 8 unknown bodies are
CRT/exception helpers at `0x1000b1dc`, `0x1000b1f6`, `0x1000b200`,
`0x1000b20b`, `0x1000b218`, `0x1000b220`, `0x1000b22c`, `0x1000b246`
(not game code). `0x1000165f` is the 8-byte CRT default `_DllMain@12` body
(`mov eax,1; ret 0xc`) and is catalogued `LIBRARY`, not `FUNCTION`.

Catalogue `reccmp/annotations/Cinema.cpp` has 38 FUNCTION markers, the
inventory LIBRARY markers, 104 GLOBAL markers (`g_*` strings/globals and
`filebuf::openprot`), and 3 VTABLE markers. The string globals preserve the
module `.data` symbol layout; selected `strcat` call sites use the original
literal form (`".ani"`) to match the reference compiler's known-length
expansion.

## Function table

| ref address | size | body | reccmp % |
|---:|---:|---|---:|
| 0x10001000 | 27 | CreateEntity | 100.00 |
| 0x10001020 | 30 | CINEMA::`scalar deleting destructor' | 100.00 |
| 0x10001040 | 322 | CINEMA::Init | 100.00 |
| 0x10001190 | 225 | CINEMA::~CINEMA | 100.00 |
| 0x10001280 | 8 | Entity::Init (folded Execute) | 100.00 |
| 0x10001290 | 5 | Entity::ProcessMessage (folded LoadState) | 100.00 |
| 0x100012A0 | 5 | Entity::f4 (folded CreateState) | 100.00 |
| 0x100012B0 | 5 | Entity::f5 | 100.00 |
| 0x100012C0 | 32 | Entity::`scalar deleting destructor' | 100.00 |
| 0x100012E0 | 661 | CINEMA::Realize | 100.00 |
| 0x10001580 | 8 | CINEMA::f4 | 100.00 |
| 0x10001590 | 145 | CINEMA::ProcessMessage | 100.00 |
| 0x10001630 | 47 | CINEMA::f5 | 92.86 |
| 0x10001670 | 488 | CINEMA::StartEffect | 97.86 |
| 0x10001860 | 176 | CINEMA::Next | 86.73 |
| 0x10001910 | 472 | CINEMA::Load | 98.57 |
| 0x10001AF0 | 187 | CINEMA::Seek | 100.00 |
| 0x10001BB0 | 1797 | CINEMA::Dispatch | 95.92 |
| 0x10002310 | 403 | CINEMA::CreateFrameA | 95.50 |
| 0x100024B0 | 30 | CINEMA_FRAME::`scalar deleting destructor' | 100.00 |
| 0x100024D0 | 422 | CINEMA::CreateFrameB | 100.00 |
| 0x10002680 | 472 | CINEMA::CreateFrameC | 100.00 |
| 0x10002860 | 447 | CINEMA_FRAME::Init | 100.00 |
| 0x10002A20 | 396 | CINEMA_FRAME::~CINEMA_FRAME | 100.00 |
| 0x10002BB0 | 468 | CINEMA_FRAME::OpenFile | 95.31 |
| 0x10002D90 | 444 | CINEMA_FRAME::ParseRecords | 41.20 |
| 0x10002F50 | 266 | CINEMA_FRAME::CreateEventA | 100.00 |
| 0x10003060 | 238 | CINEMA_FRAME::Advance | 68.54 |
| 0x10003150 | 3229 | CINEMA_FRAME::ApplyEvent | 87.12 |
| 0x10003E90 | 635 | CINEMA_FRAME::LoadModel | 68.09 |
| 0x10004110 | 324 | CINEMA_FRAME::Realize | 75.86 |
| 0x10004260 | 346 | CINEMA_FRAME::UpdateModel | 92.45 |
| 0x100043C0 | 264 | CINEMA_FRAME::GetRatio | 49.74 |
| 0x100044D0 | 82 | CINEMA_FRAME::Cleanup | 100.00 |
| 0x10004530 | 19 | CINEMA_FRAME::Lerp | 100.00 |
| 0x10004550 | 57 | CINEMA_FRAME::LerpAngle | 100.00 |
| 0x10004718 | 19 | ??1ifstream@@UAE@XZ | 75.00 |
| 0x1000472B | 47 | ?close@ifstream@@QAEXXZ | 100.00 |

## Residues (compiler tie-breaks only)

- **CINEMA::f5 (92.86)** - The reference 47-byte row shares its trailing
  `mov eax,1; ret 0xc` with the CRT `_DllMain@12` body at `0x1000165f`; our
  equivalent tail is inside the 55-byte function, so those two tail
  instructions have no separate rival in our row. The branch sequence and
  shared returns match.
- **CINEMA::StartEffect (97.86)** - Only the `api = cur ? frame->m_api : m_api`
  selection has opposite branch polarity (`je`/fallthrough layout vs reference
  `jne`); all other instructions match.
- **CINEMA::Next (86.73)** - Reference updates `m_cursor` before copying the
  record fields into temporaries; VC6 schedules our identical source copy
  before the store and uses swapped type/pointer registers, so only the
  load/store ordering and register names differ. Normal path is exact 100
  (Seek).
- **CINEMA::Load (98.57)** - Only the compiler-expanded `strcat(Str, ".ani")`
  loads: reference address `0x1000d080` is annotated as `g_ani_080` DATA in our
  catalogue, while our compiled literal is labelled `".ani"` STRING. All other
  instructions match.
- **CINEMA::Dispatch (95.92)** - Four `strcat` sites (cases 0, 8, 19) have the
  same literal-vs-DATA operand label difference as `Load`; case 18 also uses
  immediate zero pushes where reference reuses the `idx` zero register
  (`push edi`). All switch arms, case-9 frame handling, case-17/18/22/23
  frame moves/deletes, and case-39 flag update match in operation.
- **CINEMA::CreateFrameA (95.50)**, **OpenFile (95.31)** - CreateFrameA differs
  only in register choice/interleaving for the view rect arithmetic; OpenFile
  differs in the reference's `new[]` trivial-constructor null-check/`dec`
  artifact: our source uses `operator new` because adding a `CINEMA_TRACK_FRAME`
  constructor with `new[]` pulls `??_H` and changes ICF survivor names/folded
  Entity stubs; allocation size/memset/track loop remain identical.
- **CINEMA_FRAME::ParseRecords (41.20)** - Register allocation is cyclic
  (`esi=this, ebp=total, edi=record, ebx=cursor` in reference vs
  `ebp=this, edi=total, esi=record, ebx=cursor` in ours), which makes nearly
  every instruction fail textual comparison even though both loops, size
  arithmetic, payload branches, `ApplyEvent` and `CreateEvent` calls, and
  record output layout are identical.
- **CINEMA_FRAME::CreateEventA (100)** - Source declares `CreateEvent`, which
  Windows' `CreateEvent` macro expands to `CreateEventA`, matching the
  reference PDB symbol `?CreateEventA@CINEMA_FRAME@@...`.
- **CINEMA_FRAME::Advance (68.54)** - Cursor-store vs record-field-load
  scheduling and result/`*time` register assignment differ; statement order,
  `ApplyEvent` construction and next-time update match.
- **CINEMA_FRAME::ApplyEvent (87.12)** - All 39 switch arms are implemented
  (jump table order matches reference); residuals are the 8-byte frame stack
  slot difference (`sub esp,0x1c` ref vs `0x14` ours), register allocation in
  case 3's boolean/cin-id idiom, case 6/12/11/27 argument scheduling, case 25's
  x87-vs-GPR float copies and case 32's float-helper stack slot. No missing
  handler, statement or branch.
- **CINEMA_FRAME::LoadModel (68.09)** - Reference copies three model vector
  floats through x87 `fld/fstp` stack slots before `v19`; VC6 emits GPR moves
  for our identical local assignments and schedules the `m_128` zeroing
  differently. Calls to `v06`, `v19`, `v21`, `v23`, `v42`, `v46`, alpha event
  `a00`/`a07`, and suffix/path logic are all present.
- **CINEMA_FRAME::Realize (75.86)** - Reference interleaves the x87 angle
  multiply/store with the `m_rect` copy and uses opposite register choices for
  `delta`/`t` and the `v23`/`v40` wrapper; branch polarity (`> ft` service vs
  `<= ft` done) is logically identical.
- **CINEMA_FRAME::UpdateModel (92.45)** - One float-result stack slot is
  ordered differently (`v1` at `esp+0x1c` vs `esp+0x10`) because the final
  store order `x,z,m_14C,m_150,y` differs in the allocator from the reference's
  declaration slot order; all 5 `Lerp`/`LerpAngle` calls and field stores match.
- **CINEMA_FRAME::GetRatio (49.74)** - Reference duplicates the type-4/type-29
  duration and ratio blocks (we mirror the source duplication); residual is
  stack-slot/register allocation (`ebp` out pointer, `esi` record pointer,
  `ecx` time vs ours) and the `ratio` x87 copy (`fst` vs `fld/fstp`), plus
  pointer-advance slot ordering; logic is identical.
- **??1ifstream@@UAE@XZ (75.00)** - Reference target `offset ??_7ifstream@@6B@`
  resolves as an unmarked `<OFFSET1>` because the CRT ifstream vtable is a
  library object not in the module catalogue; our inline dtor resolves to our
  PDB `ifstream::vftable`. Marking the reference vtable as VTABLE makes this
  row 100% but adds a fourth, non-module vtable row whose first slot differs in
  symbol resolution (library CRT), so the three module vtables are kept 3/3
  100% and this row is left as a residual.

## Audit evidence (module range and outside)

- `blindspots --module Cinema`: 268 procedures; 259 annotated at start, 0
  interior-only; documented-unannotated 1 (`0x100022e8`, the Dispatch switch
  byte table, intentionally not marked FUNCTION); blind 8 = the CRT/library
  helpers listed above; `gap-unexplained 0`; Ghidra 232 / 231 same-start / 0
  Ghidra-only. `structure_only_outside-IDA` 3 weak starts (`0x100022b8`
  Dispatch jump table, `0x10003df0` ApplyEvent jump table, `0x1000aad7`
  CRT/library), 0 strong.
- `structure_audit --module Cinema`: span classes padding=3600B/25, data=116B/4,
  code=27B/1, unclassified=53B/12. In the module range the only non-code spans
  before the library region are:
  `0x100022b5` padding (3B), `0x100022e7` (last byte of the 12th Dispatch jump
  table entry / alignment to byte table), `0x10003ded` padding (3B),
  `0x10003e85` (ApplyEvent jump-table tail/padding bytes before `LoadModel`),
  and `0x10003e99` (first 6 bytes of the 7-byte prologue instruction
  `mov esi,[esp+0x274]` in `LoadModel`; the structural span splitter cuts the
  instruction, IDA and capstone both decode it at `0x10003e99`). No code span
  exists in the module range; `0x1000a3d1` (`__seh_longjmp_unwind@4`) is in the
  CRT library region.

## Gotchas / decisions for review

- `Dispatch` is `void`, not `dword`: reference builds on the switch return path
  have no `eax` setup; only case 23's `mov eax,1` is reused to store the three
  state fields. Our catalogue symbol is `?Dispatch@CINEMA@@QAEXKPBX@Z`.
- `ApplyEvent` jump table has 39 entries (`0..38`); case 7 has no `m_F0`
  guard in the reference (only cases 11/12/27 do). Case 6 processes flag
  `bw`/`b`, then coordinator, then `bf`, then the `d14` branch; case 3 uses
  the reference's `cinId = (v42 < 0)` boolean-then-create idiom.
- `CreateFrameC` and `CreateFrameB` are exact 100%; `CreateFrameA` uses
  `m_rect.top/left/bottom/right` ordering matching reference scheduling.
- `CINEMA_DISPATCH_LOCALS` groups the Dispatch locals (`size[2]`, view, Str)
  so VC6 lays them at the reference offsets `esp+0x10/0x18/0x7c`.
- `CINEMA_TRACK_FRAME` stays a trivial struct without a user constructor (see
  OpenFile residue).
- Toolchain fingerprint is exact `COMPILER-MATCH`; `/Ow` and `/Ob1` are
  required for the reference code shape (removing `/Ow` drops CreateFrame
  matches; `/Ob2` inlines UpdateModel's Lerp calls and changes the target).
