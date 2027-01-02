# FORT - fort entity first pass

Status: **IN PROGRESS**. First pass done: **21/21** catalogued
module bodies implemented and matched; `datacmp` **6 variables / 0 issues**;
`verexp` empty; all three vtables 100%; Rich `LIB-DIFF` (3 module TUs
`0x0b/8447` match); PE structural audit clean in the module range. Nineteen
rows are exact; two rows are open compiler tie-breaks:
`FORT::ProcessMessage` 0.9468 and `FORT::FindTarget` 0.8510. Every reference
statement, call, handler, field offset, global read, event format and switch
arm is present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.04%**, Progress **99.04%**, Implemented **100.00% (21 / 21)** |
| exact rows | 19/21 functions at 1.0 + 3 vtables at 100%; open rows: `ProcessMessage` 0.9468, `FindTarget` 0.8510 |
| `reccmp-datacmp --all --verbose` | **6 variables, 0 issues**, all MATCH: `g_funcInitName`, `g_funcProcessName`, `g_funcExecuteName`, `g_log`, `_TI1H`, `_TI2PAD`; 12 `STRING` markers cover the module literals |
| `verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `GAME_ENTITY` `0x100080a8`, `Entity` `0x100080d4`, `FORT` `0x10008150` |
| `.text` | ref `0x60ba`, accepted/analysis `0x60ca` (analysis parity equal: `0x60ca` both sides) |
| `.rdata` | ref `0xc3d`, accepted `0xc2d`, analysis `0xc5d` (debug-directory shift) |
| `.data` | ref `0xef8`, accepted/analysis `0xe40` (module string/global block exact at `0x10009030..0x100090c7`, `g_log` `0x10009960`) |
| `.reloc` | ref `0x794`, ours `0x73c` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **3** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; `CL.EXE` 12.00.8168, `C1`/`C1XX` 12.00.8472, `C2` 12.00.8447, `LINK` 6.00.8447; target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; Rich `LIB-DIFF` |
| analysis parity | `.text 0x60ca bytes on both sides` (`build_debug_vc6.py --target FORT`) |
| structure audit | module range `0x10001000..0x10002060`: **0** audit spans (no `code`/`unclassified`/`padding` span in the module range), 0 strong structure-only starts; all 37 audit spans are CRT/library at or above `0x10002127`; `blindspots`: `gap-unexplained: 2 (0 with non-padding bytes)`, 2 outside-IDA weak starts (`0x100017cc` is ProcessMessage EH metadata bytes, `0x100068e8` is CRT), 0 strong |

The `/GX` alternative was tested and rejected: it adds SEH frames to
`CreateEntity`/`FORT`'s deleting destructor and drops Accuracy to 78.10%; the
SP3 `/GX-` default still emits the reference SEH/catch funclets for the three
try/catch bodies, with the expected C4530 warning. `throw 0;` in each
`catch (int e)` matches the reference's int-0 `__TI1H` rethrow; `throw;` in
`catch (...)` matches the reference's `__CxxThrowException(0, 0)` rethrow.

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target FORT`: **181** bodies, **21
module**, **151 library**, **9 unknown**; export `0x10001150` is
`?CreateEntity@@YAPAVEntity@@PAD@Z` (takes the ignored `char *`). The module
code is the prefix `0x10001000..0x10002051`; the first library body is `??3`
at `0x10002060`.

All nine inventory `unknown` entries are EH plumbing, not separate functions:
six interior catch funclets of `Init`/`ProcessMessage`/`Realize`
(`0x100012ff`, `0x10001333`, `0x1000177c`, `0x100017b0`, `0x100018ac`,
`0x100018e0`) and three 10-byte SEH thunks (`0x10007090`, `0x100070a0`,
`0x100070b0`). They are not catalogued; the catalogue has 21 `FUNCTION`
markers, 11 `LIBRARY` markers (CRT/C++ EH helpers, including
`__CxxThrowException@8` at `0x100024ce` and `__DllMainCRTStartup@12` at
`0x1000267b`), 6 `GLOBAL` markers, 12 `STRING` markers and 3 `VTABLE` markers.
`ref_inventory --check-catalogue reccmp\annotations\FORT.cpp` reports no
missing module body; the review list is exactly the 11 library markers.
`GLOBAL 0x10008678 void * _TI1H` names the MSVC6 `__TI1H` ThrowInfo pushed by
the `try/catch` funclets, so the parser-boundary rows resolve it by name
instead of an unnamed offset. `annotations_lint.py reccmp\annotations\FORT.cpp`
is clean.

| ref address | body | catalogue symbol / row name | row |
|---|---|---:|
| 0x10001000 | `GAME_ENTITY` ctor (zero matrix/104/value, `m_18=1`, `m_handle=-1`) | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | folded Entity `ProcessMessage(unsigned long)` | `?f2@Entity@@UAEKK@Z` (`Entity::ProcessMessage(unsigned long)`) | 100 |
| 0x10001060 | folded Entity `ret 8` stub | `?CreateState@Entity@@UAEKKK@Z` (`Entity::Realize`) | 100 |
| 0x10001070 | folded Entity `ProcessMessage(dword, dword, dword)` | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x10001080 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001090 | shared Entity/GAME_ENTITY scalar deleting dtor | `??_GEntity@@UAEPAXI@Z` (`Entity::\`scalar deleting destructor'`) | 100 |
| 0x100010b0 | base `Init`: `m_flags=0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | base `SetAllValues`: six dwords into `m_value` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001110 | base `SetValue`: `m_value[index]=value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001130 | folded `ret 4` base body | `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x10001140 | base `Realize`: `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | export `CreateEntity`: `new FORT` | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001180 | `FORT` scalar deleting dtor: release `m_164`/`m_168` via `m_api->v37`, derived/base vptr, delete | `??_EFORT@@UAEPAXI@Z` | 100 |
| 0x100011e0 | `FORT::Init`: log, context-2/3 services, flags/40/164, smoke handle `v35("smoke",0x21,0)`, `v40` owner, init 16 records | `?Init@FORT@@UAEHPAX@Z` | 100 |
| 0x10001370 | `FORT::ProcessMessage`: lazy damage handle, message 0x0E/0x19/0xF0AA, target update/release, fsll/ss/ll_fff/fhit events, FindTarget | `?ProcessMessage@FORT@@UAEJPAE@Z` | 94.68 |
| 0x100017e0 | `FORT::Realize`: release valid records, `m_meshService->v26(m_id)` | `?Realize@FORT@@UAEJKJ@Z` | 100 |
| 0x10001820 | `FORT::Execute`: throw `g_fortExecuteSys` if `!m_50`, release valid records | `?Execute@FORT@@UAEJK@Z` | 100 |
| 0x10001900 | `FORT::FindTarget`: slot search, matrix transform, nearest point search, key/collect/event/verify | `?FindTarget@FORT@@QAEXMMMMM@Z` | 85.10 |
| 0x10001c90 | `FORT::UpdateTarget`: key tolerance, group/point search, collect/release | `?UpdateTarget@FORT@@QAEDKH@Z` | 100 |
| 0x10001e10 | `FORT::CollectTargets`: group point release list, distance filter 0.09, 128 nearest hits | `?CollectTargets@FORT@@QAEXHMMM@Z` | 100 |
| 0x10001fa0 | `FORT::ReleaseTargets`: clear point `+0x14/+0x18` per record hit, grouped `v21` lookup | `?ReleaseTargets@FORT@@QAEXH@Z` | 100 |

## Object and interface layout

- `GAME_ENTITY : Entity` (0x158 bytes): `+0x004 id, +0x008, +0x00C flags,
  +0x010 handle, +0x014, +0x018=1, +0x028, +0x034, +0x040=8,
  +0x050 FORT_SYSTEMDATA*, +0x084 matrix[16] (4x4 floats),
  +0x104[3], +0x140 value[6]`.
- `FORT : GAME_ENTITY` (0x422C bytes): `+0x158 VAPI *m_api,
  +0x15C SERVICE *m_meshService (context 2), +0x160 SOUND_API *m_soundService (context 3),
  +0x164 long m_damageHandle (-1), +0x168 long m_smokeHandle, +0x16C FORT_RECORD[16]` (stride `0x40C`:
  `id, key, count, hits[128]{group,point}`).
- `FORT_SYSTEMDATA` (`m_50`): name at `+0x4F8`, `+0x518=20000`,
  `+0x51C=20000`, `+0x520=1.0f`, `+0x7C0=0`, `targets[16]` at `+0x7FC`.
- `FORT_POINT` stride `0x28`: `x/y/z`, 8 bytes padding, `unk_14`, `unk_18`,
  12 bytes padding. `FORT_TARGET_GROUP`: GeometryGroup header prefix
  `m_unk_00/m_unk_04` `+0x00/+0x04`, count at `+0x08`.
- Engine API slots used: `v12` `+0x30` (log), `v35` `+0x8C` (create named
  object `"smoke"` / `"damage"` / `"explosion"`), `v37` `+0x94` (release),
  `v40` `+0xA0` (handle object, owner at `+0x20`), `v42` `+0xA8` (lookup),
  `v45` `+0xB4` (event), `v46` `+0xB8` (event returning pointer),
  `v47` `+0xBC` (event returning dword), `v50` `+0xC8` (context id),
  `v59` `+0xEC` (service), `v60` `+0xF0` (event object).
  Service slots used: `v01` `+0x04` (`"fhit"`), `v20` `+0x50` (group count),
  `v21` `+0x54` (group points/count), `v26` `+0x68` (release all on `Realize`).
- `ProcessMessage` message layouts: header `MESSAGE_HEAD` at `+0x00`;
  type `0x19` payload dwords at `+0x10..+0x40` (long, 3 floats,
  long, unused, unused, 3 dwords, switch selector, arg, scale factor;
  events `fsll`, `ss`, `ll_fff`, service `fhit`); type `0xF0AA` five
  floats at `+0x10..+0x20` into `FindTarget`.
- Exception/log strings in `.rdata`: `FORT::Init(void * _API)`,
  `FORT::ProcessMessage(LPBYTE pData)`, `FORT::Execute(DWORD Time)`;
  module `.data` blocks in reference order: `smoke`, `damage`,
  `fort_cannon` x2, `fort`, `fsll`, `ll_fff`, `fhit`,
  `FORT::Execute(SystemData[LOGIC_POINTER] == 0)`, `ss`, `explosion`,
  `l_l_fff_ff`, `g_log` at `0x10009960`.

## Residues

1. **`FORT::ProcessMessage` 94.68 (1113-byte reference body).** The source
   uses the reference's `FORT_MESSAGE_CURSOR` payload cursor walk, including the
   repeated zero-length/skip float reads, the jump-table switch
   (`2.5/0.7/0.3`), the explicit local layout and the inlined
   `FORT::SendFortEvent` event helper; all source variables occupy the
   reference stack slots. `SendFortEvent` takes its `CVECTOR` and
   `FORT_RAW_VEC3` arguments by value, matching the reference's argument
   temporaries and the frame-home order that
   `c2/common/assign_temp_homes_in_reference_order.c` assigns from the payload
   operand walk (`dir` at `-0x9c`, `position` at `-0x90`, `eventId` at `-0x84`,
   `throw 0` temp at `-0x80`). The remaining instruction differences are only
   the `0xF0AA` branch register allocation: reference keeps the loaded values
   in `ecx/edx/edi/ebx/ebx` (reloading only the fourth at the `FindTarget`
   push), while ours demotes the five single-block low-use live ranges and
   reloads all of them (the compiler paths are
   `c2/regalloc/prune_low_use_live_ranges.c`,
   `handle_unprofitable_live_range.c` and `global_color_registers.c`), making
   our body 4 bytes longer and shifting the two switch jump-table entry sets.
   The `g_log` `catch` block operands reference `0x10009960` while ours emits
   `0x100098c8` because the reference link closure carries 0x98 more bytes of
   CRT `.data` (normalized by the `GLOBAL` marker in reccmp). Every reference
   statement, call, handler, field offset, global read, event format and switch
   arm is present.
2. **`FORT::FindTarget` 85.10 (912-byte reference body).** All logic is
   present: 16-slot scan (pointer walk over `m_records`), matrix
   translation/transform `tx/ty/tz`, group point loop, squared-distance `<=`
   best, key derivation and final key verify. The source reuses the `x/y/z`
   working parameters for the transformed delta and target coordinates while
   saving the shell originals for the smoke event, matching the reference
   argument/home-slot layout, the forward transform loads and the `ez/ey/ex`
   point-loop order; the point loop is `while (left > 0)`, the first key branch
   is laid out as `if (!m_systemData) ... else ...`, and the success path
   returns with a shared zero-target tail. Those forms match the reference
   point-loop preheader and final block layout. The reference spills `slot` to
   `[esp+0x10]` and keeps `best`/`gi` in `ebx`/`ebp`; our build also spills
   `slot` to `[esp+0x10]`, but the remaining integer coloring swaps
   `best`/`gi` (`best` in `ebp`, `gi` in `ebx`) and reloads `slot` into `edi`
   rather than `ebp`, with the resulting post-loop register roles. The
   `slot > 15` exit test emits `cmp ecx,0xf; jg` instead of the reference
   `cmp ecx,0x10; jge`. Source probes around the loop/conditions, casts,
   header-signature variants, inline key helpers and per-function options
   either keep the coloring or change instruction forms; no call, event
   operand, key step, transform or store is absent.
3. **Diagnostics outside acceptance.** `.text` is 0x10 longer (`0x60ca` vs
   `0x60ba`), `.rdata` accepted `0xc2d` vs `0xc3d` (analysis `0xc5d`),
   `.data` `0xe40` vs `0xef8`, `.reloc` `0x73c` vs `0x794`. Rich is
   `LIB-DIFF`: the three module TUs `0x0b/8447 x3` match the reference; the
   reference-only entry is product 12 build 7291 x1 (`0x0c1c7b`) and the
   library closure counts differ as on the other SP3 targets
   (`0x10000` 45/44, `0x0e1c83` 13/11, `0x131f62` 5/3).

## Audit

`blindspots --module FORT`: 174 reference procedures, 32 annotated at start,
0 interior-only, 0 documented-unannotated, 142 blind (all CRT/library at or
after `0x10002060`), `gap-unexplained: 2` (**0 with non-padding bytes**),
outside-IDA 2 (0 strong): `0x100017cc` (inside ProcessMessage EH metadata
bytes, misdecoded) and `0x100068e8` (CRT); Ghidra 156 procedures / 149
same-start / 25 IDA-only / 0 Ghidra-only. `structure_audit --module FORT`:
module range `0x10001000..0x10002060` contains **0** unexplained spans (no
`code`/`unclassified`/`padding` span); all 37 audit spans are CRT/library at
or above `0x10002127` (`padding=4012B/23s`, `data=97B/3s`, `code=30B/2s`,
`unclassified=218B/9s`), 0 strong and 2 weak structure-only starts
(`0x100017cc`, `0x100068e8`, both outside 0x10001000..0x10002060 or EH
metadata). The six interior catch funclets and three SEH thunks listed above
are accounted for as EH plumbing. `FORT.dll`'s module range is structurally
clean.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__stricmp` (`stricmp.obj`), `__ftol` (`ftol.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0x603a` accepted/analysis vs ref
`0x60ba`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.
ICF folded survivor names shifted with the new library members; the catalogue now uses 0x10001050 `?f2@Entity@@UAEKK@Z`, 0x10001090 `??_GEntity@@UAEPAXI@Z`, 0x10001130 `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z`; reccmp row counts/accuracy and vtable match are restored.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **3** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 3

Changed rows: `0x100011e0` FORT::Init, `0x10001370` FORT::ProcessMessage, `0x10001820` FORT::Execute.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Current string-global state

- The 3 function-name strings at `0x100080f8..0x10008134` are restored as
  `static const char[]` `GLOBAL` arrays (reference `.rdata` placement).
  `datacmp` 6 variables / 0 issues; rows and `.text 0x60ca` parity unchanged.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: FORT: acc 99.04->98.74 (d=-0.30) rows=24->24 fc=21->21 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10001370 match FORT::ProcessMessage:0.9468->FORT::ProcessMessage:0.8842

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **99.04%**, Progress **99.04%**, Implemented **21/21**; rows vs `baseline-batchG`: no score regression.
- `FORT::ProcessMessage` restored by reference-returning `PeekWord` plus typed cursor pointer forms; row matches baseline.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_fort.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `b_fort.cpp`, `c_target.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (FORT)

- Tree state: branch `main`, HEAD `c5999e20`; unstaged batch S-3 edits (SM-06).
- Scanner: `python tools\recon\style_rules_scan.py --module FORT --include-exempt --json %TEMP%\opencode\style-audit-after-s3.json`
- Summary: before candidate=3 (r1 3) -> after candidate=0; fixed 3, retained documented exceptions 0. Final global scan candidate 432; FORT candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 3 | 3 | fixed 3 | `c_target.cpp:83-84,106-107,136-137` outer C-style `(PLAYER *)` -> `reinterpret_cast<PLAYER *>` around `Send_Message(..., -1, 0)` (scanner minus-sign false positive; same as 8.44 ISLAND) |
| 2-8 | 0 | 0 | - | - |

- Retained exceptions: none.
- Original-engine bug references: #322/#323 preserved; GOG patches: none.
- Cross-module checks: `FORT.h` unchanged and included only by FORT sources; only FORT rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x60ca` bytes on both sides.
  - reccmp --nolib: 21/21 implemented, Accuracy/Progress 99.04% (baseline `FORT::ProcessMessage` 94.68 and `FORT::FindTarget` 85.10 residues unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- #322: `FORT::Init` now checks `_API` before calling `GetLog()`; `group1_fort` 2 tests / 12 checks pass; the failed-Init constructor/destructor lifecycle is covered under #524.
- #323: `FindTarget` and `UpdateTarget` check the core interface and `MSG_CORE_GET_PLAYER` result before dereferencing the player/date.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
- #524: `FORT` constructor initializes API/services to 0, damage/smoke handles to -1 and record ids to -1; `~FORT` returns early when `m_api` is null, preventing null dereference or deletion of foreign entities after failed `Init`; covered by `test_group1_fort.cpp` `fort_init_rejects_null_api` (deletes after `Init(0)`/failed service Init without manual field setup); `FORT` built clean.
