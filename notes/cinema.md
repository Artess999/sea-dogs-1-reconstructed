# Cinema - cutscene / in-engine cinema controller

Status: **CLOSED** (2026-12-26). **39/39** implemented,
`datacmp` **6 variables / 0 issues**, `verexp` empty, all **4** catalogued
vtables **100%**, `.text` parity between accepted and analysis builds, and the
PE audit clean in the module range (`gap-unexplained 0`, `0 strong` structural
starts). All **39** function rows and all four vtable rows are exact 100.00%.
Accuracy is **100.00%**, Progress **100.00%**.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented **39 / 39** (`function_count` 39) |
| exact rows | **39 / 39** functions + **4 / 4** vtables at raw 100.00% |
| `reccmp-datacmp --all --verbose` | **6 variables, 0 issues** (`filebuf::openprot`, `g_previousFrameIndex`, `g_transitionTimer`, `g_emptyFormatEndCinema`, `g_emptyFormatCinemaSun`, `g_emptyFormatBloodSpawn` all MATCH) |
| `reccmp-verexp` | empty |
| `reccmp-vtable` | **4 tables, 100%** (`0x1000c0c8` CINEMA, `0x1000c0ec` Entity, `0x1000c11c` CINEMA_FRAME, `0x1000c188` ifstream) |
| `.text` | ref `0xa250`; accepted/analysis **`0xa260`** (+0x10 on both sides); `build_debug_vc6.py` reports `.text 0xa260 bytes on both sides` |
| `.rdata` | ref `0xd6f`; accepted **`0xd6f`** (equal), analysis `0xd8f` (+0x20 debug directory) |
| `.data` | ref `0x25cc`; accepted/analysis **`0x25cc`** (equal); `datacmp` **6 variables / 0 issues** |
| file size | ref and accepted **61440 bytes**, same four-section raw layout (`.text`, `.rdata`, `.data`, `.reloc`) |
| `.reloc` | ref `0xb68`; accepted/analysis `0xb60` (-0x8) |
| toolchain | VS6 **SP3** (`0x0b/8447` module object, 1 TU) + RTM `VC98\LIB`, `/ML`, `/GX-`; flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` |
| Rich (`toolchain_fingerprint.py --ours accepted/Cinema.dll`) | **`COMPILER-MATCH`**: all 7 reference entries match exactly; ref-only -, ours-only -, count diffs - |
| `ref_inventory --check-catalogue` | 268 bodies, **38 module**, 222 library, 8 unknown; module bodies marked 259; no missing module body; report has 39 FUNCTION rows including `0x10004636 ??_Eifstream@@UAEPAXI@Z` (inventory class library) |
| audit | `blindspots`: 268 procedures, annotated 258 at start, 0 interior-only, documented-unannotated 1 (`0x100022e8` byte table), 9 blind procedures / 119 bytes (`0x1000165f` `_DllMain@12_1` plus 8 CRT helpers), `gap-unexplained 0`, Ghidra 232 / 231 same-start / 37 IDA-only / 0 Ghidra-only; `structure_audit`: 3 structure-only outside-IDA starts, all weak (`0x100022b8` Dispatch jump table, `0x10003df0` ApplyEvent jump table, `0x1000aad7` CRT/library), **0 strong**; code spans only library `0x1000a3d1` (`__seh_longjmp_unwind@4`) |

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
to `0xa250`. The `ParseRecords` and `LoadModel` source-shape corrections
later crossed a 16-byte section-alignment boundary (`0xa260`). The current
build is at `0xa260` on both sides (+0x10 over the reference `0xa250`): the
`LoadModel` `GetBounds` call uses the shared pointer signature directly,
`Execute` matches the reference view-FOV schedule, and the `Init`
`SetSoundParams` call now passes two `CVECTOR` values by value. Rich, imports
and data remain unchanged, and `build_debug_vc6.py` confirms the
accepted/analysis parity.

## Second/third-pass source cleanup

- Third pass: `ParseRecords` now copies output record fields with `*nr =
  *rec`, advances the destination by the record header before copying the
  payload, splits the event-record advance into header plus event-id dword,
  and uses the reference `if (rec->size == 0)` branch layout. `LoadModel`
  clears the shared three-float tail with `memset(&model->unk_128, 0,
  sizeof(model->unk_128))` (`GAME_ENTITY::unk_128`, `CVECTOR`) and keeps a
  local `SERVICE *service` alias for the reference register schedule.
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
  (`path`, `pos`/`rot` `GAME_VECTOR`), shared `GAME_ENTITY` model fields
  (`m_pos`, `m_dir`, `m_active`, `m_boundsA/B`, `m_radius`, `unk_E4`), and
  named/offset-commented `unk_XX` fields and padding arrays.
- Added typed timeline/event payload structures: `CINEMA_HEADER`,
  `CINEMA_INT_PAYLOAD`, `CINEMA_FLOAT_PAYLOAD`, `CINEMA_ID_PAYLOAD`,
  `CINEMA_SPEED_PAYLOAD`, `CINEMA_SPAWN_EFFECT_PAYLOAD`,
  `CINEMA_AUDIO_PAYLOAD`, `CINEMA_CREATE_FLAG_PAYLOAD`,
  `CINEMA_CREATE_CLOUDS_PAYLOAD`, `CINEMA_CREATE_FIRE_CUSTOM_PAYLOAD`, and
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
| 0x10001290 | 5 | Entity::ProcessMessage(unsigned char *) (folded stub) | 100.00 |
| 0x100012A0 | 5 | Entity::Realize (folded stub) | 100.00 |
| 0x100012B0 | 5 | Entity::ProcessMessage(unsigned long, unsigned long, unsigned long) (folded stub) | 100.00 |
| 0x100012C0 | 32 | Entity::`scalar deleting destructor' | 100.00 |
| 0x100012E0 | 661 | CINEMA::Execute | 100.00 |
| 0x10001580 | 8 | CINEMA::Realize | 100.00 |
| 0x10001590 | 145 | CINEMA::ProcessMessage(unsigned char *) | 100.00 |
| 0x10001630 | 47 | CINEMA::ProcessMessage(unsigned long, unsigned long, unsigned long) | 100.00 |
| 0x10001670 | 488 | CINEMA::StartEffect | 100.00 |
| 0x10001860 | 176 | CINEMA::Next | 100.00 |
| 0x10001910 | 472 | CINEMA::Load | 100.00 |
| 0x10001AF0 | 187 | CINEMA::Seek | 100.00 |
| 0x10001BB0 | 1797 | CINEMA::Dispatch | 100.00 |
| 0x10002310 | 403 | CINEMA::CreateFrameA | 100.00 |
| 0x100024B0 | 30 | CINEMA_FRAME::`scalar deleting destructor' | 100.00 |
| 0x100024D0 | 422 | CINEMA::CreateFrameB | 100.00 |
| 0x10002680 | 472 | CINEMA::CreateFrameC | 100.00 |
| 0x10002860 | 447 | CINEMA_FRAME::Init | 100.00 |
| 0x10002A20 | 396 | CINEMA_FRAME::~CINEMA_FRAME | 100.00 |
| 0x10002BB0 | 468 | CINEMA_FRAME::OpenFile | 100.00 |
| 0x10002D90 | 444 | CINEMA_FRAME::ParseRecords | 100.00 |
| 0x10002F50 | 266 | CINEMA_FRAME::CreateEventA | 100.00 |
| 0x10003060 | 238 | CINEMA_FRAME::Advance | 100.00 |
| 0x10003150 | 3229 | CINEMA_FRAME::ApplyEvent | 100.00 |
| 0x10003E90 | 635 | CINEMA_FRAME::LoadModel | 100.00 |
| 0x10004110 | 324 | CINEMA_FRAME::Execute | 100.00 |
| 0x10004260 | 346 | CINEMA_FRAME::UpdateModel | 100.00 |
| 0x100043C0 | 264 | CINEMA_FRAME::GetRatio | 100.00 |
| 0x100044D0 | 82 | CINEMA_FRAME::Cleanup | 100.00 |
| 0x10004530 | 19 | CINEMA_FRAME::Lerp | 100.00 |
| 0x10004550 | 57 | CINEMA_FRAME::LerpAngle | 100.00 |
| 0x10004636 | 43 | ??_Eifstream@@UAEPAXI@Z (39th function row) | 100.00 |
| 0x10004718 | 19 | ??1ifstream@@UAE@XZ | 100.00 |
| 0x1000472B | 47 | ?close@ifstream@@QAEXXZ | 100.00 |

## Fixes and remaining residues

Current cleanup and layout fixes:

- **`CINEMA_FRAME::Init` 76.77 -> 100.** `SOUND_API::SetSoundParams` (slot
  0x14) takes two `CVECTOR` values by value, not six dword arguments: the
  reference callers build 12-byte structs and copy them into two outgoing stack
  slots. Corrected the shared `COMMON_H/sound_api.h` declaration and the four
  module call sites (`Cinema`, `CAMERA_FOLLOW`, `cam_twn`, `VideoCamera`). `Init`
  now builds the two `CVECTOR` locals and matches all 447 reference bytes.
- **`CINEMA::ProcessMessage(unsigned long, unsigned long, unsigned long)` 92.86 -> 100.** Removed the bogus `LIBRARY` marker at
  `0x1000165f` (`_DllMain@12_1`): those 8 bytes are this function's shared `mov eax,1;
  ret 0xc` return block, not a separate CRT body.
- **`CINEMA::Load` 98.57 -> 100 and `CINEMA::Dispatch` 99.02 -> 100.**
  Converted the four `GLOBAL` `.ani` markers (`0x1000d080/098/0b0/0c8`) to
  `STRING` markers; the source's `strcat(..., ".ani")` literals match on both
  sides. `datacmp` is 6 variables / 0 issues.
- **`CINEMA::StartEffect` 97.86 -> 100.** Flipped the ternary operand order to
  `api = (cur == 0) ? m_api : m_frames[cur]->m_api;`.
- **`CINEMA::CreateFrameA` 95.50 -> 100.** Assigned `view.m_rect.left` from
  `view.m_rect.top` and `view.m_rect.right` from `view.m_rect.bottom` so the
  reference `dec ecx`/register order is restored.
- **`CINEMA_FRAME::OpenFile` 95.31 -> 100.** Added the empty
  `CINEMA_TRACK_FRAME()` constructor and restored
  `new CINEMA_TRACK_FRAME[m_trackCount]`; this reproduces the reference
  trivial-constructor `dec edi` new[] null-check artifact. The extra COMDAT
  changed the ICF survivor names of the folded Entity/CINEMA stubs, so the
  catalogue markers at `0x10001280`/`0x100012a0`/`0x100012b0` use our PDB's
  current survivors `?Init@Entity@@UAEHPAX@Z`, `?Realize@Entity@@UAEJKJ@Z` and
  `?ProcessMessage@Entity@@UAEJKKK@Z`; vtables remain 100%.
- **`CINEMA_FRAME::GetRatio` 82.72 -> 100.** Moved `*out = 0.0f;` before
  `int now = m_time / 66;`, and declared `speed`/`duration` inside each of the
  type-4 and type-29 branches. This prevents the compiler from sharing the
  `fidiv` across branches and restores the reference stack-slot layout.
- **`CINEMA_FRAME::Execute` 95.40 -> 100.** Split the FOV conversion into
  `view.m_fov = m_fovDegrees; view.m_fov *= 0.017452778f;` so VC6 schedules the
  `fmul` after the `m_rect` copy and the `fstp` after the first argument push
  exactly as the reference; all 324 bytes and 83 instructions match.
- **`CINEMA_FRAME::ApplyEvent` 95.28 -> 100.** Rewrote the case 32 control
  flow as an outer `if`/`else if` with a single trailing `return 0`, so VC6
  places the x87 `fstp st(0)` cleanup block after the else branch and keeps the
  two earlier null checks short. Passing `flagPayload->unk_10.floatValue`
  directly to `coord->SetFloat` instead of the `DwordBitsToFloat` union helper
  aligns the live-range preferences for case 6's flag-coordinate copies and
  vtable temporaries. All 1084 instructions and branch schedules match.
- **`CINEMA_FRAME::ParseRecords` 92.86 -> 97.09 -> 100.00.** After `destRecord`
  advances past the record header, the event id is written through
  `((CINEMA_ID_PAYLOAD *)destRecord)->id` before `destRecord->Advance(sizeof(dword))`.
  This restores the reference separate `add ebp,0xc`/`add ebp,4` and
  `mov [ebp-4],eax` event-record stores. The final slot order comes from the
  parameter type and iterator form: `ParseRecords` takes `CINEMA_RECORD *recordCursor`
  (`reccmp/annotations/Cinema.cpp` symbol
  `?ParseRecords@CINEMA_FRAME@@QAEXPAUCINEMA_RECORD@@H@Z`) and advances that
  parameter directly as the record-stream cursor in each loop, saving the
  original start in the `startRecord` local (`startRecord = recordCursor;` then
  `recordCursor = startRecord;` before the second pass). This makes the parameter's
  incoming slot dead after the prologue, so `pack_stack_slots` colours the
  first loop counter into the dead `recordCursor` argument slot (`[esp+0x1c]`), while
  the saved start pointer occupies the local slot (`[esp+0x10]`). All 444 bytes
  and every instruction now match the reference.
- **`CINEMA_FRAME::LoadModel` 92.59 -> 100.00.** Updated the `GetBounds` call
  to the shared `SERVICE` pointer signature and inlined it into the `m_radius`
  expression (no `meshRadius` local), which restores the reference scheduler
  placement of `test ebp` before the first `faddp`. Direct `model->m_flags`
  updates reproduce the reference flag block and texture-call schedule exactly.
  Bounds are snapshotted through scoped float temporaries
  (`sourceZ/sourceY/sourceX` from `m_boundsA.z/y/x`) into `boundsZ/boundsY/boundsX`,
  yielding the reference interleaved `fld`/`fstp` sequence with the service/lea/
  vtable/push schedule. Casting the `sqrt` result to `float` restores the
  reference `fst [esp+0x10]` spill, and `GetTrack` outputs use `trackKeyBase`/
  `trackKeyBase2` locals that reuse the dead bounds slots (frame remains
  `0x264`). All 635 bytes match.
- **`ENGINE_CAMERA_RECORD` layout**: `m_fov` is at `+0x10` (camera FOV in
  radians), followed by `m_unk_14` and canonical `GAME_VECTOR`
  `m_vecA`/`m_vecB` up to `m_rect` at
  `+0x30`. The reference `fstp [esp+0x1c]` in `Realize` happens after
  `push &view`, so its effective address is `view+0x10`; writing it at `+0x14`
  left the camera FOV unset and reduced the cutscene to a background gradient.

Remaining open residue in the current report: none. The last `ParseRecords`
slot swap was resolved by making the record cursor the typed `recordCursor` parameter
itself and saving the initial pointer in `startRecord`; every function and
vtable row is 100.00%.

## Audit evidence (module range and outside)

- `blindspots --module Cinema`: 268 procedures; 258 annotated at start, 0
  interior-only; documented-unannotated 1 (`0x100022e8`, the Dispatch switch
  byte table, intentionally not marked FUNCTION); blind 9 procedures / 119
  bytes = `0x1000165f` `_DllMain@12_1` plus the 8 CRT/library helpers at
  `0x1000b1dc`, `0x1000b1f6`, `0x1000b200`, `0x1000b20b`, `0x1000b218`,
  `0x1000b220`, `0x1000b22c`, `0x1000b246`;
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
- `ref_inventory --check-catalogue`: 268 bodies, 38 module, 222 library,
  8 unknown; module bodies 38, marked 259; no missing module body. All 8
  unknown bodies are CRT/library helpers in the library region (`0x1000b1dc`,
  `0x1000b1f6`, `0x1000b200`, `0x1000b20b`, `0x1000b218`, `0x1000b220`,
  `0x1000b22c`, `0x1000b246`); `0x100022e8` is the documented-unannotated
  40-byte Dispatch switch byte table in `.text` (not an inventory body), and
  `0x1000165f` is the 8-byte CRT default `_DllMain@12_1` body, catalogued
  `LIBRARY`.

## Gotchas / decisions for review

- `Dispatch` is `void`, not `dword`; case 23's `eax=1` is reused to store the
  three state fields. Our catalogue symbol is `?Dispatch@CINEMA@@QAEXKPBX@Z`.
- `ApplyEvent` jump table has 39 entries (`0..38`); case 7 has no `m_F0`
  guard in the reference (only cases 11/12/27 do). Case 4 has a `rec.size == 4`
  guard. Case 6 processes flag `bw`/`b`, then coordinator, then `bf`, then the
  payload `unk_14` branch.
- `CreateFrameC` and `CreateFrameB` are exact 100%; `CreateFrameA` uses
  `m_rect.top/left/bottom/right` ordering matching reference scheduling.
- Engine model objects use the shared `GAME_ENTITY` fields; `unk_128` is
  `CVECTOR` so the reference three-dword `memset` is expressed cleanly without
  an unnamed array, and `CINEMA_MODEL_OBJ`/`CINE_DWORD3` are removed.
- `CINEMA_DISPATCH_LOCALS` groups the Dispatch locals (`size[2]`,
  `ENGINE_CAMERA_RECORD` view, 3-byte tail padding preserving the reference
  0x64-byte descriptor slot, Str) so VC6 lays them at the reference offsets
  `esp+0x10/0x18/0x7c`.
- `CINEMA_TRACK_FRAME` stays a trivial struct without a user constructor (see
  OpenFile residue).
- Toolchain fingerprint is exact `COMPILER-MATCH`; `/Ow` and `/Ob1` are
  required for the reference code shape (removing `/Ow` drops CreateFrame
  matches; `/Ob2` inlines UpdateModel's Lerp calls and changes the target).
- The string globals (`g_*`) remain in `.data` for `datacmp`; code uses
  `".ani"` literals at the selected `strcat` sites because that matches the
  reference compiler's known-length inline expansion. The four duplicate
  `static char g_strAniExt*[]` arrays were removed: the literals provide the
  four `.ani` entries, bringing `.data` to the reference `0x25cc` virtual size
  and the DLL to the reference **61440 bytes** while reccmp stays at 100.00%.

- The Cinema position/bounds fields and parse locals use the original common
  `CVECTOR` (`COMMON_H/cvector.h`).

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **3** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 3

Changed rows: `0x100080fb` ___FrameUnwindToState, `0x10009d31` ___crtLCMapStringA, `0x10009f80` ___crtGetStringTypeA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `CINEMA.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Batch I review fixes (2026-12-31)

- `Cinema/CINEMA.cpp`: the three 3-byte fire tags use `sizeof("lml") - 1`, `sizeof("fkl") - 1` and `sizeof(eventPayload->m_tag) - 1`; the reference pushes literal `3` at `0x10003751`, `0x10003864`, `0x10003938`, and `Fakels_Group` consumes exactly 3 non-NUL tag bytes.

## Format naming

- ANI stream counters count events, not objects: `CINEMA_HEADER::eventCount`, `CINEMA_FRAME::m_eventCount` and `CINEMA::m_eventCount` count `CINEMA_RECORD` entries whose `type` is a `CINEMA_EVENT_*` event (`ParseRecords`/`OpenFile`/`Load`/`Seek`/`Next`/`Advance`/`GetRatio`/`Cleanup`). The fan ANI `ObjectCount` names the same header dword, but each record is an event with its own payload; layout is unchanged.

## Style-rule audit (Cinema)

- Tree state: branch `main`, HEAD `fa18cd7f`; unstaged batch S-2 edits (SM-03).
- Scanner: `python tools\recon\style_rules_scan.py --module Cinema --include-exempt --json %TEMP%\opencode\style-audit-after-s2.json`
- Summary: before candidate=13 (r1 5, r5 3, r6 1, r7 1, r8 3) -> after candidate=1 (r6 1); fixed 12, retained documented exception 1. Final global scan candidate 468; Cinema candidate 1.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 5 | 5 | fixed 5 | `CINEMA.h:113,118,123,128,133,138` `CINEMA_RECORD` accessors use single `reinterpret_cast` record-stream views (non-const accessors returning mutable views); all rows 100.00% |
| 2-4 | 0 | 0 | - | - |
| 5 goto/labels | 3 | 3 | fixed 3 | `CINEMA.cpp:311` explicit `return;` at end of `finish:` cleanup block makes both forward `goto finish` exits (`:262,281`) and label (`:304`) explicit standard cleanup/error-exit (`goto_cleanup`/`label_cleanup`); `StartEffect` stays 100.00% |
| 6 names | 1 | 1 | exception 1 (`f2`) | `CINEMA.h:319` virtual slot 2 override of `Entity::f2` (8.1/8.39) |
| 7 byte-walking | 1 | 1 | fixed 1 | `CINEMA.h:118` `Payload()` typed view instead of byte-pointer cast offset |
| 8 magic/capacity | 3 | 3 | fixed 3 | `CINEMA.h:25-27` `CINEMA_MESSAGE_PATH_CAPACITY 128`, `CINEMA_PATH_CAPACITY 256`, `CINEMA_SCREEN_SIZE_COMPONENT_COUNT 2`; `CINEMA.cpp:118,120,134,376,379,562,604,643,1228-1229` |

- Retained exceptions (documented in 8.39):
  - `CINEMA.h:319` `f2` virtual-slot PDB/vtable identity of slot 2 overriding `Entity::f2` (8.1/8.39).
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `CINEMA.h` included only by `Cinema/CINEMA.cpp`; `coordinator.h` unchanged; only Cinema rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0xa260` bytes on both sides.
  - reccmp --nolib: 39/39 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 4/4 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none (100.00%).

## Review R-017 static closure (2027-01-01)

- `B10-n1.3` (`CINEMA_FRAME::OpenFile`) is unreachable as a repeated call: `OpenFile` has only the three call sites in `CreateFrameA/B/C` (`CINEMA.cpp:559,601,640`), each immediately after `new CINEMA_FRAME`; the module exports only `CreateEntity`.
- `B10-n1.7` (`CINEMA::Load`/frame reuse) is unreachable in the shipped flow: `Load` is only reached from `ProcessMessage(LPBYTE)` on `MSG_ENGINE_SET_DATA`; every CORE transition into menu `cinema` sets `m_forceInterfaceReload=1` so `LCORE::LoadInterface` recreates the core/entity (the reuse branch is not taken), and the finish path sends `MSG_ENGINE_DELETE_ENTITY`. All 70 shipped `RESOURCE\DESC\*.ani` were parsed: 11 cutscene scripts have at most one `LOAD_MODEL` and one `CREATE_FRAME_B`; frame C uses increasing `m_frameCount`, and `CLEANUP_FRAMES` deletes/resets frames. Duplicate events exist only in custom/malformed data or external repeated messages. See `reviews/R017-suspicions.md` §6.

## Original bug fixes (2027-01-02)

- #171: INIT_SEA keeps the existing cinemasun entity id instead of collapsing it to a boolean; creates only when absent.
- #172: CINEMA_FRAME::Init initializes m_modelIdA to -1 and flicker Execute guards the GetEntity(m_modelIdA) result.
- #173: `OpenFile` validates trackCount/dataEnd and retains the `m_trackCount > 0`/`m_tracks` non-null guard before reading `m_tracks[0]`; `cinema_frame_open_file_handles_malformed_and_empty_records` asserts `m_tracks == 0` and untouched model position/rotation for `trackCount == 0`.
- #174: CINEMA::ProcessMessage checks pData, zero-fills the stack path and NUL-terminates it after copying count bytes.
- #175: CLEANUP_FRAMES selects existing frame 0, SET_FRAME_1 requires frame 1, NEXT/PREV/ADVANCE bounds-check frame indices and Execute/StartEffect guard frame lookups.
- #176: `LoadModel` requires `nameLength >= 2` before checking the `_a` suffix; `cinema_frame_load_model_handles_short_basename_and_null_alpha` uses a valid model handle/entity and checks the non-variant path (`m_modelIdA == -1`, `m_modelTexB`, flags `0x402`) and the `_a` variant path.
- #177: LoadModel checks the ALPHABLENDER_CREATE_ITEM result before calling Load/SetMatrix in both variant branches.
- #178: OpenFile validates file size, header offsets/dataEnd, track allocation bounds and event count; ParseRecords validates each record header/payload against dataSize and clamps counts.
- #512: ParseRecords handles eventCount == 0/empty data by leaving m_records null, m_nextTime = -1 and m_startTime = 0 without dereferencing an empty allocation.
- #513: OpenFile checks the new[] result before memset and sets m_trackCount = 0 on allocation failure.
- `Init` removes actual camera slot IDs via `GetCameraSlotByIndex` until empty (#514).
