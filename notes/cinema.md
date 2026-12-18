# Cinema - cutscene / in-engine cinema controller

Status: **IN PROGRESS** (2026-12-18). Third pass: **38/38** catalogued
module bodies implemented and matched, `datacmp` **104 variables / 0 issues**,
`verexp` empty, all three module vtables **100%**, `.text` parity between
accepted and analysis builds, and the PE audit clean in the module range
(`gap-unexplained 0`, `0 strong` structural starts). Twenty-six of the 38
reccmp rows and all three vtable rows are exact 100.00%; Accuracy is
**97.58%** (up from 95.89% at the second pass and 92.65% at the first pass).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **97.58%**, Progress **97.58%**, Implemented **38 / 38** (`function_count` 38) |
| exact rows | **26 / 38** functions + **3 / 3** vtables at 100.00%; open rows: `ApplyEvent` 88.60, `LoadModel` 94.43, `ParseRecords` 92.86, `GetRatio` 82.72, `OpenFile` 95.31, `CreateFrameA` 95.50, `Dispatch` 99.02, `Realize` 95.40, `StartEffect` 97.86, `Load` 98.57, `f5` 92.86, `??1ifstream` 75.00 |
| `reccmp-datacmp --all --verbose` | **104 variables, 0 issues** (all module `.data`/`.bss` globals and strings + `filebuf::openprot` MATCH; `g_bss_DFFC` zero and `g_bss_E000/E004` uninitialized MATCH) |
| `reccmp-verexp` | empty |
| `reccmp-vtable` | **3 tables, 100%** (`0x1000c0c8` CINEMA, `0x1000c0ec` Entity, `0x1000c11c` CINEMA_FRAME) |
| `.text` | ref `0xa250`; accepted/analysis **`0xa260`** (+0x10, identical on both sides); `build_debug_vc6.py` reports `.text 0xa260 bytes on both sides` |
| `.rdata` | ref `0xd6f`; accepted **`0xd6f`** (equal), analysis `0xd8f` (+0x20 debug directory) |
| `.data` | ref `0x25cc`; accepted/analysis `0x25ec` (+0x20: literal/CRT tail; module initialized/global symbol block matches by datacmp) |
| `.reloc` | ref `0xb68`; accepted/analysis `0xb60` (-0x8) |
| toolchain | VS6 **SP3** (`0x0b/8447` module object, 1 TU) + RTM `VC98\LIB`, `/ML`, `/GX-`; flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` |
| Rich (`toolchain_fingerprint.py --ours accepted/Cinema.dll`) | **`COMPILER-MATCH`**: all 7 reference entries match exactly; ref-only -, ours-only -, count diffs - |
| `ref_inventory --check-catalogue` | 269 bodies, **38 module**, 222 library, 9 unknown; module bodies marked 260; no missing module body |
| audit | `blindspots`: 268 procedures, annotated 259 at start, 0 interior-only, documented-unannotated 1 (`0x100022e8` byte table), 8 blind CRT helpers (111 B), `gap-unexplained 0`, Ghidra 232 / 231 same-start / 37 IDA-only / 0 Ghidra-only; `structure_audit`: 3 structure-only outside-IDA starts, all weak (`0x100022b8` Dispatch jump table, `0x10003df0` ApplyEvent jump table, `0x1000aad7` CRT/library), **0 strong**; code spans only library `0x1000a3d1` (`__seh_longjmp_unwind@4`) |

## `.text` size investigation

The first pass linked `.text` at `0xa220` against reference `0xa250`
(-0x30). The difference was **not** a missing CRT/library pull or a different
library set: the Rich fingerprint matched all seven entries, imports matched,
and the data symbols/relocations were the same set. `.text` is the aligned
sum of the module's own code plus the pulled CRT members. Several first-pass
module bodies were shorter than the reference because of source-shape
differences (notably the missing `rec.size == 4` guard in `ApplyEvent` case 4
and different local/register/source forms in the low rows). The second pass
restored the missing guard and aligned the source shapes, bringing `.text`
to `0xa250`. In the third pass, the `ParseRecords` and `LoadModel` source
shape corrections changed the module code byte count enough to cross one
16-byte section-alignment boundary; `.text` is now `0xa260` (+0x10) in both
accepted and analysis builds, with identical sizes on both sides. The +0x10
is an alignment/instruction-length residual, not a missing CRT pull or body;
Rich, imports and data remain unchanged, and `build_debug_vc6.py` confirms
the accepted/analysis parity.

## Second/third-pass source cleanup

- Third pass: `ParseRecords` now copies output record fields with `*nr =
  *rec`, advances the destination by the record header before copying the
  payload, splits the event-record advance into header plus event-id dword,
  and uses the reference `if (rec->size == 0)` branch layout. `LoadModel`
  clears the three-dword block with `memset(&model->m_128, 0,
  sizeof(model->m_128))` (typed `CINE_DWORD3`, named fields) and keeps a
  local `CINEMA_SERVICE *service` alias for the reference register schedule.
- Removed all raw pointer arithmetic and `*(type *)((char *)x + off)` casts
  from `sd1_source/Cinema/CINEMA.cpp`. Record-stream traversal is now done
  through typed `CINEMA_RECORD` accessors (`AfterHeader`, `Next`,
  `AfterPayload`, `Advance`, `Payload`, `Bytes`) in `CINEMA.h`; `m_cursor`,
  `m_records`, `m_data`, `src` and `dst` are `CINEMA_RECORD *`. Type casts in
  `CINEMA.cpp` remain only at API boundaries (`ifstream::read`, `operator new`,
  virtual API `void *` returns, character-pointer vararg parameters, and
  typed payload layout access).
- Replaced unnamed arrays with typed/named fields: `CINEMA_TRACK_FRAME`
  (`x/y/z/rotX/rotY/rotZ/unk_18`), `CINEMA_MODEL_RECORD`
  (`x/y/z/rotX/rotY/rotZ`), `CINEMA_MODEL_OBJ::m_110/m_11C` (`CINE_VEC3`),
  and named/offset-commented `unk_XX` fields and padding arrays.
- Added typed timeline/event payload structures: `CINEMA_HEADER`,
  `CINEMA_INT_PAYLOAD`, `CINEMA_FLOAT_PAYLOAD`, `CINEMA_ID_PAYLOAD`,
  `CINEMA_SPEED_PAYLOAD`, `CINEMA_PAYLOAD_36`, `CINEMA_EVENT6_PAYLOAD`,
  `CINEMA_EVENT20_PAYLOAD`, `CINEMA_EVENT27_PAYLOAD`, and
  `CINEMA_EVENT_RECORD`.
- `CINEMA::StartEffect` goto audit: the two `goto finish` statements are
  forward exits to the single terminal view-restore cleanup block (initial
  state-1 call and the low-ratio path). There are no backward jumps, loops or
  bypassed destructors; this is the standard forward cleanup/error-exit pattern
  and is retained to preserve the reference CFG and branch layout.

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
| 0x10001860 | 176 | CINEMA::Next | 100.00 |
| 0x10001910 | 472 | CINEMA::Load | 98.57 |
| 0x10001AF0 | 187 | CINEMA::Seek | 100.00 |
| 0x10001BB0 | 1797 | CINEMA::Dispatch | 99.02 |
| 0x10002310 | 403 | CINEMA::CreateFrameA | 95.50 |
| 0x100024B0 | 30 | CINEMA_FRAME::`scalar deleting destructor' | 100.00 |
| 0x100024D0 | 422 | CINEMA::CreateFrameB | 100.00 |
| 0x10002680 | 472 | CINEMA::CreateFrameC | 100.00 |
| 0x10002860 | 447 | CINEMA_FRAME::Init | 100.00 |
| 0x10002A20 | 396 | CINEMA_FRAME::~CINEMA_FRAME | 100.00 |
| 0x10002BB0 | 468 | CINEMA_FRAME::OpenFile | 95.31 |
| 0x10002D90 | 444 | CINEMA_FRAME::ParseRecords | 92.86 |
| 0x10002F50 | 266 | CINEMA_FRAME::CreateEventA | 100.00 |
| 0x10003060 | 238 | CINEMA_FRAME::Advance | 100.00 |
| 0x10003150 | 3229 | CINEMA_FRAME::ApplyEvent | 88.60 |
| 0x10003E90 | 635 | CINEMA_FRAME::LoadModel | 94.43 |
| 0x10004110 | 324 | CINEMA_FRAME::Realize | 95.40 |
| 0x10004260 | 346 | CINEMA_FRAME::UpdateModel | 100.00 |
| 0x100043C0 | 264 | CINEMA_FRAME::GetRatio | 82.72 |
| 0x100044D0 | 82 | CINEMA_FRAME::Cleanup | 100.00 |
| 0x10004530 | 19 | CINEMA_FRAME::Lerp | 100.00 |
| 0x10004550 | 57 | CINEMA_FRAME::LerpAngle | 100.00 |
| 0x10004718 | 19 | ??1ifstream@@UAE@XZ | 75.00 |
| 0x1000472B | 47 | ?close@ifstream@@QAEXXZ | 100.00 |

## Residues (compiler tie-breaks / instruction selection only)

- **CINEMA::f5 (92.86)** - The reference 47-byte row shares its trailing
  `mov eax,1; ret 0xc` with the CRT `_DllMain@12` body at `0x1000165f`; our
  equivalent tail is inside the 55-byte function, so those two tail
  instructions have no separate rival in our row. Branch sequence/returns
  match.
- **CINEMA::StartEffect (97.86)** - Only `api = cur ? frame->m_api : m_api`
  has opposite branch polarity (`je`/fallthrough layout vs reference `jne`);
  the two forward cleanup gotos and all other instructions match.
- **CINEMA::Load (98.57)** - Only the compiler-expanded `strcat(Str, ".ani")`
  loads differ: reference address `0x1000d080` is annotated `g_ani_080` DATA
  while our compiled literal is labelled `".ani"` STRING. Using the global
  array disables the known-length `strcat` inline expansion and reduces the
  score, so the literal form is kept.
- **CINEMA::Dispatch (99.02)** - Only the three `strcat(..., ".ani")`
  literal-vs-DATA label pairs in cases 0/8/19 differ (`g_ani_098`,
  `g_ani_0b0`, `g_ani_0c8` vs STRING labels). Case 18 is now exact: the
  unified `if (idx == 0) ... else ...; m_currentFrame = idx;` source keeps
  `idx` in `edi` as the zero value.
- **CINEMA::CreateFrameA (95.50)** - Only register choice/interleaving for the
  `view.rect` arithmetic (`size[1]-3`/`size[1]-1`) differs; field stores and
  call sequence match.
- **CINEMA_FRAME::OpenFile (95.31)** - Reference has the `new[]`
  trivial-constructor null-check/`dec` artifact around the track allocation.
  Our source uses `operator new` because adding a `CINEMA_TRACK_FRAME`
  constructor with `new[]` pulls `??_H` and changes ICF survivor names/folded
  Entity stubs; allocation size/memset/record parsing/track loop match.
- **CINEMA_FRAME::ParseRecords (92.86)** - Field-copy ordering (`*nr = *rec`
  before advancing `dst`), inverted size-branch layout and split event-record
  advance now match the reference loops. Residual: the compiler places the
  first-loop count copy in the `[esp+0x10]` local slot (reference spills `data`
  there and puts the loop counter in the dead data-arg slot `[esp+0x1c]`), and
  merges the event-record `AfterHeader` + `Advance(4)` into `add 0x10` with
  the `eventId` store scheduled differently. Both loops, size arithmetic,
  payload branches, `ApplyEvent`/`CreateEvent` calls, and output layout match.
- **CINEMA_FRAME::CreateEventA (100)** - Source declares `CreateEvent`, which
  Windows' `CreateEvent` macro expands to `CreateEventA`, matching the
  reference PDB symbol `?CreateEventA@CINEMA_FRAME@@...`.
- **CINEMA_FRAME::Advance (100)** - Fixed by copying `CINEMA_RECORD rec` by
  value before advancing `m_cursor`; matches reference exactly.
- **CINEMA_FRAME::ApplyEvent (88.60)** - All 39 switch arms are implemented.
  Second pass added the missing case-4 `rec.size != 4` guard, fixed case 3's
  signed `v42(...) < 0` comparison (previously compiled as unsigned and
  folded the `v35` call away), removed the case-6 `d14` spill, matched the
  `0x1c` frame layout with the typed position locals, and nested case 32.
  Residuals are case 5's `m_time += 66`/return idiom (`add [mem]` vs
  load/add/store+mov), case 25's x87-vs-GPR temp/struct copies, case 32's
  constant-zero register (`ebx`) scheduling, and vararg spill scheduling in
  cases 12/11/27. No missing handler, statement, call or branch.
- **CINEMA_FRAME::LoadModel (94.43)** - The `memset` on typed `CINE_DWORD3
  m_128` matches the reference zeroing block (`lea ecx,[esi+0x128]; xor
  eax,eax` and three stores) and fixed downstream register/scheduling
  allocation; the local `service` alias matches the reference service2 load
  timing. Residual: the three vector-component copies still use GPR moves
  instead of the reference x87 `fld/fstp` stack slots, `v06`'s two pointer
  registers are swapped/scheduled one instruction earlier, and the sqrt
  temporary `fst [esp+0x10]` is absent. Investigation confirmed that inline
  float-returning getters plus an address-taken local vector reproduce the
  x87 `fld/fstp` stack moves, but their call-setup scheduling differs from
  the reference and gave a lower row score (93.37), so the clean direct
  scalar form was retained. Calls to `v06`, `v19`, `v21`, `v23`, `v42`,
  `v46`, alpha event `a00`/`a07`, and suffix/path logic are all present.
- **CINEMA_FRAME::Realize (95.40)** - Fixed `m_time += delta;` source form;
  residual is only scheduling/register choice for `view.angle` around the
  `m_rect` copy and the `v23`/`v40` wrapper calls.
- **CINEMA_FRAME::UpdateModel (100)** - Fixed by restoring reference field
  store order `x, y, z, m_14C, m_150`; matches exactly.
- **CINEMA_FRAME::GetRatio (82.72)** - Pointer initialization before the
  null/subsequent checks fixed the main register allocation (`out=ebp`,
  `now=edi`, `rec=esi`, `speed=ebx`). Residual is stack-slot assignment for
  the loop index/count/duration (`[esp+0x10/0x14/0x1c]` permuted) and the
  resulting `fidiv`/branch-offset differences; logic is identical.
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
  helpers at `0x1000b1dc`, `0x1000b1f6`, `0x1000b200`, `0x1000b20b`,
  `0x1000b218`, `0x1000b220`, `0x1000b22c`, `0x1000b246` (111 B total);
  `gap-unexplained 0`; Ghidra 232 / 231 same-start / 37 IDA-only / 0
  Ghidra-only. `structure_only_outside-IDA` 3 weak starts (`0x100022b8`
  Dispatch jump table, `0x10003df0` ApplyEvent jump table, `0x1000aad7`
  CRT/library), 0 strong.
- `structure_audit --module Cinema`: span classes padding=3600B/25,
  data=116B/4, code=27B/1, unclassified=53B/12. In the module range the
  non-code spans are `0x100022b5` padding (3B), `0x100022e7` (1B
  unclassified, last byte of a Dispatch jump-table entry/table edge),
  `0x10003ded` padding (3B), `0x10003e85` (3B unclassified, ApplyEvent
  jump-table tail/padding before LoadModel), and `0x10003e99` (6B
  unclassified, structural split of the 7-byte LoadModel prologue instruction
  `mov esi,[esp+0x274]`). No code span exists in the module range; the only
  code span is library `0x1000a3d1` (`__seh_longjmp_unwind@4`).
- `ref_inventory --check-catalogue`: 269 bodies, 38 module, 222 library,
  9 unknown; module bodies 38, marked 260; no missing module body. The
  unknown `0x100022e8` is the 40-byte switch byte table in `.text`; the other
  8 unknowns are CRT/exception helpers in the library region. `0x1000165f` is
  the 8-byte CRT default `_DllMain@12` body, catalogued `LIBRARY`.

## Gotchas / decisions for review

- `Dispatch` is `void`, not `dword`; case 23's `eax=1` is reused to store the
  three state fields. Our catalogue symbol is `?Dispatch@CINEMA@@QAEXKPBX@Z`.
- `ApplyEvent` jump table has 39 entries (`0..38`); case 7 has no `m_F0`
  guard in the reference (only cases 11/12/27 do). Case 4 has a `rec.size == 4`
  guard. Case 6 processes flag `bw`/`b`, then coordinator, then `bf`, then the
  payload `unk_14` branch.
- `CreateFrameC` and `CreateFrameB` are exact 100%; `CreateFrameA` uses
  `m_rect.top/left/bottom/right` ordering matching reference scheduling.
- `CINEMA_MODEL_OBJ::m_128` is typed as `CINE_DWORD3` (three named `unk_XX`
  fields) so the reference three-dword `memset` is expressed cleanly without
  an unnamed array.
- `CINEMA_DISPATCH_LOCALS` groups the Dispatch locals (`size[2]`, view, Str)
  so VC6 lays them at the reference offsets `esp+0x10/0x18/0x7c`.
- `CINEMA_TRACK_FRAME` stays a trivial struct without a user constructor (see
  OpenFile residue).
- Toolchain fingerprint is exact `COMPILER-MATCH`; `/Ow` and `/Ob1` are
  required for the reference code shape (removing `/Ow` drops CreateFrame
  matches; `/Ob2` inlines UpdateModel's Lerp calls and changes the target).
- The string globals (`g_*`) remain in `.data` for `datacmp`; code uses
  `".ani"` literals at the selected `strcat` sites because that matches the
  reference compiler's known-length inline expansion, leaving only operand
  label differences in `Load`/`Dispatch`.
