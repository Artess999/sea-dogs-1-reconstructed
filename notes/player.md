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

## Canonical PLAYER layout and derived views

- `GAME_DATE` (`COMMON_H/game_date.h`, 0x5C bytes) exposes the canonical field
  names `m_divisors[6]` (+0x04), `m_resets[6]` (+0x1C), `m_milliseconds` (+0x34,
  date part 0), `m_minute`..`m_year` (+0x38..+0x48), `m_rate` (+0x4C),
  `m_watchUnit` (+0x50), `m_rolloverFlag` (+0x54) and `m_waitForSavedDate`
  (+0x58). Layout and types are unchanged from the shared date block; all
  module-local `GAME_DATE::GAME_DATE` constructors use the same names.
- `PLAYER_TIME_TAIL` (`COMMON_H/player_types.h`, 0x1C bytes at player+0x10C)
  exposes `int m_savedDateReached` and `int m_savedParts[6]` (matching MAP's
  signed comparisons and pointer walk).
- The PLAYER +0x14C union and the matching `PLAYER_SAVE` +0x02C union add
  `char m_islandName[0x20]` beside `int m_unk_14C[8]` and
  `char m_shotHealthBits[0x20]`. Reference evidence: RANSACK
  `RansackTransfer::Create` (`ref/rea/ida/RANSACK/asm/10008160.asm:563`)
  loads `lea edx,[ecx+14Ch]` and passes it to `strlen`/`FindRecord("name", ...)`;
  the canonical slot width is 0x20 bytes from the CORE/CHARACTER serialized
  8-dword block and the ISLAND/FORT_CANNON 0x20-byte health-bit range. The
  former 0x40-byte RANSACK view was unproven and crossed the +0x16C sector tail
  and +0x178 profile title; it is removed.
- `PLAYER_SAVE` (0x950 bytes) keeps the canonical `PLAYER_*` subrecords and
  unions (`+0x02C` health bits/island name, `+0x04C` tail, `profile` +0x058,
  `ship` +0x3B4). CHARACTER_EDITOR's local `CHARACTER_DATA_RECORD` mirror was
  removed; `PLAYER::SerializeData` allocates `sizeof(PLAYER_SAVE)` (same 0x950
  bytes and cursor order).
- `MAP_PLAYER_TIME` (`MAP/MAP.h`) is now a thin 0x78-byte view derived from
  canonical `GAME_DATE` with a `PLAYER_TIME_TAIL m_timeTail` member; `TimeSet`
  and `TimeUpdate` keep their symbols and use the canonical fields through a
  file-local inline `PlayerDateParts` accessor for the contiguous date-part
  array view.
- Retained non-mirror views: `SHIP_DATE_PAYLOAD` in `SHIP/c_ship.cpp` and
  `SHIP/z_process.cpp` is a local six-dword message/pointer payload (not a
  PLAYER layout copy; its pointer offset preserves reference codegen), and
  `RANSACK_TRANSFER_INT_OVERLAY` is a one-int pointer view, not a layout
  mirror. `SQUAD_CONTROL`'s `SQC_SHIP_DATA` is a 0x33C UI panel, unrelated to
  the 0xA60 PLAYER record.
