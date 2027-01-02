# PLAYER - first round record

Status: **CLOSED** (2026-12-13, decision 11 - empty targets are closed
structurally). `PLAYER.dll` is the one shipped module with **no export directory
and no module code**: the reference `.text` is 100% static VC6 CRT (`LIBC`,
`/ML`). `ref_inventory` reports **108 bodies, 0 module, 108 library, 0
unknown**, so `reccmp --nolib` reads `0 / 0`; the target is closed on the
structural criterion instead (evidence below).

## Why the module has no code

The reference links two module objects (`0x0b/8447` x2 in the Rich table), but
they leave no body behind. VC6's C++ compiler puts every function in a COMDAT
(".text, selection 1 (pick no duplicates)") even without `/Gy`, and the
original link ran `/OPT:REF`: the module's functions were referenced by nothing
(no `.def`, no export, no `DllMain`), so the linker dropped all of them, while
**the undefined symbols they carried still pulled their CRT members**. Proof on
this toolchain, with an empty DLL:

- a probe TU `int f(){...}` shows `?f@@YAHXZ` in a `selection 1` COMDAT
  (`dumpbin /symbols`) and the linked DLL has no `f`;
- the same probe built **without** `/Gy` still drops `f` (so this is COMDAT +
  `/OPT:REF`, not function-level linking);
- each CRT function the dropped `f` calls still appears in the image, so the
  reference `.text` is the closure of the module's discarded undefined symbols.

Consequences: the module's own functions, their names, their sizes and their
meaning are unobservable. Only the CRT closure is evidence, and the *order* of
the closure is the resolution order of the original undefined symbols.

## What the reference contains

| item | value |
|---|---|
| exports | none (no export directory at all) |
| entry | `0x100011a3` `__DllMainCRTStartup@12` (CRT `dllcrt0.obj`) |
| `.text` | `0x40ec` (16620 B), 108 bodies, every one a `LIBC.LIB` member |
| `.rdata` / `.data` / `.reloc` | `0x7ae` / `0xdd8` / `0x590` |
| Rich | `1/0` x39, `10/8168` x39, `11/8168` x2, `11/8447` x2, `12/7291` x1, `14/7299` x11, `19/8034` x5 |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML` (`0x0b/8447` module objects) |

The CRT member set, mapped through `LIBC.LIB`'s COFF symbol tables, is the
float cluster (`fpinit`, `ftol`, `cvt`, `fp8`, `testfdiv`, `cfout`, `x10fout`,
`_fptostr`, `intrncvt`, `mantold`, `strgtold`, `tenpow`, `ieee87`), the heap
(`malloc`, `free`, `sbheap`, `heapinit`, `handler`), the string/ctype helpers
(`strcat`, `strlen`, `strncpy`, `memset`, `memcpy` x2, `isctype`, `tolower`,
`stricmp`, `a_cmp`, `a_str`, `a_map`, `a_env`, `mbctype`), the startup
(`dllcrt0`, `dllmain`, `crt0dat`, `crt0msg`, `crtmbox`, `ioinit`, `stdenvp`,
`stdargv`) and SEH (`exsup`, `exsup3`, `chkstk`). That is the closure of code
that used floating point (a float touch pulls `fpinit`, a float-to-int
conversion pulls `ftol`), `malloc`/`free`, string copy/compare/lower-case and
float text conversion (`_ecvt`/`atof` pull `cvt`/`fptostr`/`strgtold`).

## What our build is

`sd1_source/PLAYER/PLAYER.cpp` reproduces that closure: one global function
whose body uses exactly those CRT entry points; it is itself a discarded COMDAT
and leaves **no code in the image** (verified: `.text` of the accepted build
starts at the CRT, like the reference's). `PLAYER_TU2.cpp` is the empty second
object (Rich `0x0b/8447` x2, the same convention as MODEL/Linker/FIRE).

| item | ours | reference |
|---|---|---|
| `.text` | `0x40dc` (16604 B) | `0x40ec` (16620 B) |
| `.rdata` | `0x79a` | `0x7ae` |
| `.data` | `0xe80` | `0xdd8` |
| `.reloc` | `0x556` | `0x590` |
| file size | `36864` | `36864` |
| entry | `0x1000138f` | `0x100011a3` |
| module bodies | 0 | 0 |
| paired reference bodies | 100 of 108 by symbol name | - |

The 16-byte `.text` deficit and the different entry are **order/padding**, not
content: the closure set is the same member set (100 of the 108 reference
bodies pair by name; the 8 that do not are asm label fragments IDA split out of
`__ld12cvt`/`__setmbcp`, the second `memcpy` copy, and `DllEntryPoint`, which is
`__DllMainCRTStartup@12`). Reproducing the exact resolution order would make
`.text` byte-identical; that is a search over unobservable source, not
reconstruction, and byte identity is not a goal.

`toolchain_fingerprint --ours`: `LIB-DIFF`, ref-only `0x0c/7291` x1 (one old
`tcmap` string object), module objects identical at `0x0b/8447` x2.

## Measurements

| run | value |
|---|---|
| `ref_inventory --target PLAYER` | 108 bodies, **0 module**, 108 library, 0 unknown; export `0x0` |
| `reccmp --nolib` (catalogue: 108 `LIBRARY`) | Accuracy **0.00%**, Progress **0.00%**, Implemented 0/0 |
| `reccmp --nolib` (same rows marked `FUNCTION`, one-off) | Accuracy **93.84%**, Progress **74.55%**, Implemented 85/107 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty (neither side has exports) |
| `vtable` | 0 tables, 100% |
| `blindspots --module PLAYER` | 108 annotated, 0 blind, `gap-unexplained` 0, 1 outside-IDA start 0 strong |
| `structure_audit --module PLAYER` | no module range (0 module bodies); the 4350 unexplained bytes / 36 spans are jump/state tables inside CRT asm (`__ld12cvt`, `___strgtold12`, `__setmbcp`), not module code |

The `FUNCTION` row set is recorded only to bound the answer: even forced into
the metric the CRT rows do not reach 100% (relocation normalisation inside a
differently ordered image), so `FUNCTION` classification is not a way to close
this target honestly.

## Byte-identical `.text`: attempted, not reachable

Decision of 2026-12-13: try to make our `.text` byte-identical to `0x40ec`
before settling the acceptance wording. Result: **not reachable from the
evidence**, for a structural reason.

The layout is the order the linker pulls `LIBC` members, and that order is set
by the original object's reference sequence. Three measurements on this
toolchain:

1. **One function, calls in source order.** The pull order does not follow the
   source: a single `f()` whose calls are `atof, _ecvt, strncpy, tolower,
   _stricmp, isalpha` (relocations in that order) pulls `stricmp, tolower,
   strncpy, fpinit, ftol, dllcrt0, ...`. The order is a compiler-emission
   artefact of the object.
2. **One function per reference.** With `touch_float()`, `cast_float()`,
   `alloc_it()`, `release_it()`, `cmp_it()` defined in that order, the pulls
   follow the **source function order**: `fpinit, ftol, malloc, free, tolower,
   stricmp`. So the layout is controllable - but only by a reference sequence
   the reference image does not record.
3. `/ORDER:@list` with the reference's body order reaches `.text 0x40e5` but
   LINK 6.00 reports `LNK4065` for the five assembler bodies
   (`__NLG_Notify`, `__except_handler3`, `__seh_longjmp_unwind@4`,
   `__alloca_probe`, `__strcmpi`) and the layout still shifts; the option can
   order COMDAT functions only.

The reference order (`fpinit, ftol, malloc, dllcrt0, free, fp8, testfdiv, cvt,
handler, heapinit, sbheap, crt0dat, ioinit, stdenvp, stdargv, a_env, dllmain,
crt0msg, ieee87, isctype, tolower, ...`) is therefore the fingerprint of a
reference sequence that was **discarded with the module's own code**. Recovering
it would be a search over unobservable source, and a match would not be
evidence - it would be a coincidence of one guessed sequence. The 16-byte
deficit is order and padding only; the bodies themselves are the same `LIBC`
members.

## How it is closed

Decision 11 (2026-12-13): a target with no module body is closed when
`ref_inventory` reports **0 module and 0 unknown** bodies, `datacmp` is 0,
`verexp` is empty, `vtable` is 100%, and the structural audit shows no missed
module body. For `PLAYER`: 108 bodies / 0 module / 0 unknown, `datacmp` 0
variables 0 issues, `verexp` empty on both sides (no export directory), `vtable`
0 tables 100%, `blindspots` `gap-unexplained` 0 with 0 blind and 1 outside-IDA
start (0 strong), and the structural spans are jump/state tables inside CRT asm
- nothing unaccounted for as module code. The `0 / 0` canonical reccmp report is
recorded as such.

The closure source stays in place, so the binary is as close to the reference as
the evidence allows; the byte-identity limit is documented above.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **2** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 2

Changed rows: `0x10003f0e` ___crtGetStringTypeA, `0x10004057` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Canonical PLAYER layout and derived views (updated after Batch G; supersedes 0x5C date-block notes)

- `GAME_DATE` (`COMMON_H/game_date.h`, now 0x78 bytes) exposes the canonical
  layout `m_divisors[6]` (+0x04), `m_resets[6]` (+0x1C), `GAME_DATE_TIME m_time`
  (+0x34: `m_milliseconds` +0x00, `m_minute`..`m_year` +0x04..+0x14, with inline
  `GetMinute()`, `GetHour()`, `GetDay()`, `GetMonth()`, `GetYear()`, `SerialValue()`), `m_rate` (+0x4C), `m_watchUnit` (+0x50), `m_rolloverFlag`
  (+0x54), `m_waitForSavedDate` (+0x58) and `PLAYER_TIME_TAIL m_timeTail` (+0x5C).
  All module-local `GAME_DATE::GAME_DATE` constructors use the same names.
- `PLAYER_TIME_TAIL` (`COMMON_H/game_date.h`, 0x1C bytes at player+0x10C) is
  owned by `GAME_DATE::m_timeTail` and exposes `int m_savedDateReached` and
  `int m_savedParts[6]` (matching MAP's signed comparisons and pointer walk).
  `PLAYER::m_date` is at +0xB0, so `PLAYER::m_date.m_timeTail` is +0x10C;
  `MAP_PLAYER_TIME` is removed, and `TimeSet`/`TimeUpdate` are thiscall methods
  on `GAME_DATE` (annotations symbols `?TimeSet@GAME_DATE@@QAEHM@Z` and
  `?TimeUpdate@GAME_DATE@@QAEXH@Z`).
- The PLAYER +0x14C union and the matching `PLAYER_RECORD` +0x02C union add
  `char m_islandName[0x20]` beside `int m_unk_14C[8]` and
  `char m_shotHealthBits[0x20]`. Reference evidence: RANSACK
  `RansackTransfer::Create` (`ref/rea/ida/RANSACK/asm/10008160.asm:563`)
  loads `lea edx,[ecx+14Ch]` and passes it to `strlen`/`FindRecord("name", ...)`;
  the canonical slot width is 0x20 bytes from the CORE/CHARACTER serialized
  8-dword block and the ISLAND/FORT_CANNON 0x20-byte health-bit range. The
  former 0x40-byte RANSACK view was unproven and crossed the +0x16C sector tail
  and +0x178 profile title; it is removed.
- `PLAYER_RECORD` (0x950 bytes) keeps the canonical `PLAYER_*` subrecords and
  unions (`+0x02C` health bits/island name, `+0x04C` tail, `profile` +0x058,
  `ship` +0x3B4). CHARACTER_EDITOR's local `CHARACTER_DATA_RECORD` mirror was
  removed; `PLAYER::SerializeData` allocates `sizeof(PLAYER_RECORD)` (same 0x950
  bytes and cursor order).
- `MAP_PLAYER_TIME` was removed in Batch G review: `GAME_DATE` now owns
  `PLAYER_TIME_TAIL m_timeTail` and declares `TimeSet`/`TimeUpdate` thiscall
  methods, so `PLAYER::m_date` keeps the identical 0x78 layout/GAME_DATE vtable
  without a derived member or cast (see `notes/map.md`). `SHIP_DATE_PAYLOAD` was
  replaced by a single typed `MESSAGE_DATE_PAYLOAD` in `SHIP/SHIP.h`; `SHIP::
  Execute` uses `GAME_DATE` fields of `m_mainPlayer->m_date` (see `notes/ship.md`), and
  `RANSACK_TRANSFER_INT_OVERLAY` is a one-int pointer view, not a layout
  mirror. `SQUAD_CONTROL`'s `SQC_SHIP_DATA` is a 0x33C UI panel, unrelated to
  the 0xA60 PLAYER record.

## Batch E union cleanup (2026-12-30)

`COMMON_H/player_types.h`: Batch E removed 24 ARTIFACT unions/aliases and kept the proved ORIGINAL unions
`+0x14C` (`m_unk_14C`/`m_shotHealthBits`/`m_islandName`) and `ammoName`/`cannonType`; the packed
`PLAYER_SHIP_SKILLS::m_viewState` bitfield view was later restored as legitimate (final section below).

- `PLAYER_PROFILE`: `m_dialogFile[0x20]` and `m_speech[0x20]` are separate fields, not a variant.
  CHARACTER_EDITOR writes/reads both at profile +0x2B0/+0x2D0; CORE `OpenDialogTerminal` (0x10008C00)
  and `CORE_ACTION_ARG_DIALOG` use only +0x2B0; no game module reads +0x2D0.
- `PLAYER_SLOT_BLOCK`: `m_prizeShip` was `m_slots[0]`; RANSACK 0x10007BC0 reads +0xA40 for the prize ship
  and writes `m_slotBlock.m_slot = 0` at +0xA3C. The `PLAYER` anonymous slot copy was removed.
- `PLAYER_BORT m_borts[5]` is the canonical +0x7C4 block (also `PLAYER_RECORD::borts[5]`); `PLAYER_SHIP_EXTRAS`,
  `m_shipExtras`, `m_fortCannonCount` and `m_lastShotIndex` were aliases of the same block. RANSACK 0x10007800
  swaps the 0x28 bytes at +0x7C4; FORT_CANNON 0x10001A60 writes +0x7C4; TARGET reads +0x7C4.
  Fort sites use `m_borts[0].m_count`.
- `PLAYER_RIG_DATA::m_rigDamage[16]` is the single +0x7FC array; fort target slots share it.
- `PLAYER_RIG_DATA::m_rigFlags` (+0x7EC) is the rig state word; bit 0 is `PLAYER_RIG_FLAG_DAMAGE_INITIALIZED` (`0x1`) and records that `m_rigDamage`, `m_hullDamage` and `m_unk_14C` were cleared/initialized for the current fort context (cleared when the context date gap exceeds 0.3).
- `PLAYER_POINTERS` is the single canonical pointer block: `m_flagship`, `m_pMarqueStates` (the nation-state
  pointer; team flags/fort types/abordage results were synonyms), `m_stateFlags`, `m_targetShip`, `m_pWorldTable`
  (fort script list was a synonym). `m_state` is canonical; byte tests use `(byte)m_state`; `m_flagship` sentinel
  remains -1. `m_tail`/`m_timeTail` are typed members; `m_goodsNames`/`m_itemNames` are
  `char (*)[32]` pointer-to-array fields (see the name-table model section below).
- Layout probe against the previous header: all `sizeof`/offsets unchanged (PLAYER 0xA60).

Reccmp (`--nolib`) after rebuilding all 34 dependent targets: all identical to baseline except three
compiler-tie rows:
- `SQUAD_CONTROL::Init` 1.000000 -> 0.978236 (0x10003ED0): mask/shift of `m_viewState` replaces the byte-view
  union; reference `xor edx,edx; mov dl,[edi+4B9h]` vs `mov edx,[edi+4B8h]; shr edx,8; and edx,0xFF`.
  SQUAD_CONTROL Accuracy/Progress 99.89 -> 99.87.
- `TACTICLOGIC::LoadNames` 1.000000 -> 0.982301 (0x10002C30): two reload instructions swapped inside the inline
  strcpy loop; source unchanged (header type-info side effect). Reccmp keeps tacticlogic Accuracy/Progress
  99.73/99.73; TACTICLOGIC::LoadNames raw 1.0 -> 0.982301 is effective=true (CLI 100.00%*), exact function
  rows 37/38 -> 36/38.
- `MENU::ParseTextFormat` 1.000000 -> 0.988669 (0x10006E10): operand-load order swap; source unchanged
  (header type-info side effect). MENU Accuracy 99.89 unchanged, perfect rows 238/241 -> 237/241.

## Goods/item name-table model (2026-12-30)

`COMMON_H/player_types.h` has no table-entry typedef or table-size macros: goods/item name tables are explicit
`char` arrays and pointers with literal `[128][32]` / `[32]` dimensions. An earlier helper typedef/macro form and
a separate header/enum were dropped; extra header/type declarations shifted compiler type-info and regressed
`STATUS_CreateLabel` (1.0 -> 0.9886685), while the explicit literal form keeps all 34 dependent targets
byte-for-byte at the pre-task reccmp baseline.

- `PLAYER::m_goodsNames` / `m_itemNames` are `char (*)[32]`; CORE `SetNameTables` takes `char (*)[32]`
  parameters and FANTOMS `SetTables` takes/returns the same pointer-to-array type. The TOOLS_SHIPEDITOR/tacticlogic
  `void SetTables(void *, void *)` boundary stays API-compatible; its two call sites pass `(void *)` table arrays.
- `g_goodsNames`/`g_itemNames` in CORE and `g_goods`/`g_items` in TOOLS_SHIPEDITOR/tacticlogic are `char [128][32]`
  arrays. Table fills use `strcpy(table[i], name)` and lookups use indexed `m_goodsNames[i]` / `m_itemNames[i]`
  (no byte-offset loops).
- Updated decorated symbols in `reccmp/annotations/CORE.cpp` (`SetNameTables`) and `FANTOMS.cpp` (`SetTables`).
- Rebuilt all 34 dependent targets with reccmp `--nolib`: zero changed function rows/metrics. The three
  compiler-tie residues (`MENU::ParseTextFormat`, `SQUAD_CONTROL::Init`, `TACTICLOGIC::LoadNames`) recorded at
  that point were subsequently closed by the final section below.

## Batch E tie-break closure (2026-12-30)

- `PLAYER_SHIP_SKILLS::m_viewState` is a legitimate packed bitfield view: `dword m_viewState` overlays the
  byte lanes `m_mapMode:8` (+0x4B8), `m_viewMode:8` (+0x4B9) and `m_viewStateHigh:16` (+0x4BA). Reference
  evidence: `SQUAD_CONTROL::Init` 0x1000437F-0x10004387 reads byte `[edi+4B9h]`; `NAVIGATOR` 0x10004922 reads
  dword `[eax+4B8h]` and masks `0xFF`; `CORE` 0x10006D68 writes dword `5`; `SQUAD_CONTROL::ProcessMessage`
  0x10004570 reads the dword and masks byte 1; `NAVIGATOR` 0x10007611 preserves the high bytes. Layout/sizeof is
  unchanged (PLAYER 0xA60, PLAYER_SHIP_SKILLS 0x24). `SQUAD_CONTROL::Init` reads `m_viewMode`; row
  0.978236 -> 1.000000, module Accuracy/Progress 99.87 -> 99.89.
- `TACTICLOGIC::LoadNames` keeps readable direct indexing (`strcpy(g_goods[i], name)` /
  `strcpy(g_items[j], name)`); with the final literal table and `m_viewState` bitfield header it compiles to
  the reference pointer-increment loop and row 0.982301 -> 1.000000.
- `MENU::ParseTextFormat` returns to 1.000000 with source unchanged; the compiler type-info tie was closed by
  header include hygiene.
- Header/include changes keeping compiler type-info below the VC6 growth threshold: `STATUS/STATUS.h` drops the
  unused `<math.h>` include, restoring `STATUS::Execute` baseline 0.989160 and `STATUS_CreateLabel` 1.000000;
  `RANSACK/RANSACK.h` includes `player_types.h` after its other declarations, restoring
  `RansackTransfer::Create` 1.000000.
- Full sequential rebuild of all 34 dependent targets with reccmp `--nolib`: only `MENU::ParseTextFormat`,
  `SQUAD_CONTROL::Init` and `TACTICLOGIC::LoadNames` changed, all to 1.000000; zero other row/metric changes
  and no regressions.

## Batch G review: PLAYER date model (2026-12-30)

`PLAYER` keeps `GAME_DATE m_date` at +0xB0, now 0x78 bytes with
`PLAYER_TIME_TAIL m_timeTail` inside `GAME_DATE` at +0x10C; `PLAYER_RECORD`
layout is unchanged. ISLAND copies use `m_date.m_timeTail`. CORE 98.88%
unchanged.

## Original bug fixes (2027-01-02)

- #282: `LCORE::SaveGame` writes an empty player record for ownerless/missing sea entities instead of dereferencing a NULL player.
