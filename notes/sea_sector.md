# sea_sector — world session / sea sector entity

Status: **IN PROGRESS** (2026-12-17; synced 2027-01-01). First pass done: 14/14 module bodies
implemented and matched, `datacmp` 0 variables / 0 issues, `verexp` empty, both
vtables 100, PE audit clean in the module range. Current report has 13/14
function rows raw exact and one open compiler tie-break (`SEA_SECTOR::Init`
96.03, reported 96.031746%); `SEA_SECTOR::~SEA_SECTOR` and both
`ProcessMessage` overloads are raw 1.0 in the current report. No statement, call
or handler is missing. The target row carries `/Ow`, which raised `Init`
92.46 -> 94.84; statement-order alignment (below) raised it to 96.03 and
Accuracy 99.63 -> 99.72.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.72%** (99.716553%), Progress **99.72%**, Implemented 14/14 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | ref `0x67dc`, ours `0x67b4` (0x28 short) |
| `.rdata` | ref `0x993`, analysis `0x9a3` (debug directory), accepted `0x983` |
| `.data` | ref `0x2378`, ours `0x2220` (0x158 short) |
| `.reloc` | ref `0x790`, ours `0x722` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **three** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; `LIB-DIFF` (see Residues) |

## Inventory

`ref_inventory`: 167 bodies, **1 module**, 157 library, 9 unknown;
`--check-catalogue` reports `module bodies: 1, marked: 23`; export
`0x10001060` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). IDA/ghidra do not recognize
most of the body because the class has no own constructor and the Entity
folded stubs are bare `ret 4`/`ret 8`/`ret 0C` bodies. The module's own code is
the prefix `0x10001000..0x100019c6`; `0x100019d0` is `??3` (`operator delete`).
Four module bodies were classified `library` by the inventory's name
heuristic and are marked `FUNCTION` in the catalogue: `0x10001040` (`Entity`
scalar deleting destructor, IDA misnames it `??_Gfacet@locale@std`),
`0x100015a0` (`SEA_SECTOR::ProcessMessage(unsigned long, unsigned long,
unsigned long)`, IDA `_DllMain@12_0`), `0x100015b0`
(`SEA_SECTOR::ProcessMessage(unsigned char *)`) and `0x100019c0`
(`SEA_SECTOR::Realize`). Folded/unknown bodies `0x10001000`/`1010`/`1020`/
`1030`/`1510`/`1530` are marked `FUNCTION` in the catalogue.

| ref address | body | catalogue symbol / report name | row |
|---|---|---|---|
| 0x10001000 | folded `CreateState` stub (slots 4, 8; report `Entity::Realize`) | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001010 | folded `Init` (`mov eax,1; ret 4`; report `Entity::Init`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001020 | folded `f2` stub (slots 2,3,6,7; report `Entity::ProcessMessage(unsigned long)`) | `?f2@Entity@@UAEKK@Z` | 100 |
| 0x10001030 | folded `ProcessMessage` stub (slot 5; report `Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001040 | Entity scalar deleting destructor (0x20) | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001060 | `CreateEntity` — `new SEA_SECTOR` (0xC4) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001080 | `SEA_SECTOR::~SEA_SECTOR` (0xD1) | `??1SEA_SECTOR@@UAE@XZ` | 100 |
| 0x10001160 | SEA_SECTOR scalar deleting destructor (0x1E) | `??_GSEA_SECTOR@@UAEPAXI@Z` | 100 |
| 0x10001180 | `SEA_SECTOR::Init(api)` (0x386) | `?Init@SEA_SECTOR@@UAEHPAX@Z` | 96.03 |
| 0x10001510 | `SEA_SECTOR::f2(delta)` (0x1C) | `?f2@SEA_SECTOR@@UAEKK@Z` | 100 |
| 0x10001530 | `SEA_SECTOR::Execute(delta)` (0x63) | `?Execute@SEA_SECTOR@@UAEJK@Z` | 100 |
| 0x100015a0 | `SEA_SECTOR::ProcessMessage(msg, wparam, lparam)` — `mov eax,1; ret 0C` | `?ProcessMessage@SEA_SECTOR@@UAEJKKK@Z` | 100 |
| 0x100015b0 | `SEA_SECTOR::ProcessMessage(pData)` (0x406) | `?ProcessMessage@SEA_SECTOR@@UAEJPAE@Z` | 100 |
| 0x100019c0 | `SEA_SECTOR::Realize(delta, viewIndex)` — `mov eax,1; ret 8` | `?Realize@SEA_SECTOR@@UAEJKJ@Z` | 100 |

The link has three module objects (`0x0b/8447` x3). Only the main TU
(`SEA_SECTOR.cpp`) has live code; `SEA_SECTOR_TU2.cpp` and `SEA_SECTOR_TU3.cpp`
are empty objects that keep the module-object count at three.

Vtables: reference `Entity` at `0x100080B8` (9 slots) and `SEA_SECTOR` at
`0x100080DC` (9 slots). Our link puts `SEA_SECTOR` first at `0x100080DC` and
`Entity` second at `0x10008100`; the VTABLE markers map by class name, both rows
are 100. Derived slots: 0 scalar destructor, 1 `Init`, 2 `f2`, 3 `Execute`,
4 `Realize`, 5 `ProcessMessage(unsigned long, unsigned long, unsigned long)`,
6 `ProcessMessage(unsigned char *)`, 7 folded `Entity::ProcessMessage(unsigned
long)` (`0x10001020`), 8 folded `Entity::Realize` (`0x10001000`). `f2`
(`0x10001510`) is the odd small body: it stores its argument in `m_api`
(`+0x84`), fails on zero, and otherwise sets `m_flags` (`m_0C = 1`) and returns
1.

## Object layout (0xC4)

```
+0x000  vptr
+0x004  m_04             entity id used by events
+0x008  m_08
+0x00C  m_0C             set to 1 by Init and f2
+0x010  m_pad10[0x40]    +0x010 .. +0x04F
+0x050  m_50             copied into child +0x50 (navigator, sun, ship)
+0x054  m_pad54[0x30]    +0x054 .. +0x083
+0x084  VAPI * m_api
+0x088  void * m_extra   api->v60(-1)
+0x08C  m_pad8C[4]
+0x090  SERVICE * m_renderService  api->v59(api->v50(2)), renderer
+0x094  SOUND_API * m_secondaryService  api->v59(api->v50(3))
+0x098  m_pad98[4]
+0x09C  dword m_9C       "sea" release pending
+0x0A0  dword m_A0       timer active
+0x0A4  m_padA4[4]
+0x0A8  long  m_A8       timer accumulator (signed compare)
+0x0AC  dword m_AC       "shelf" handle
+0x0B0  dword m_B0       v68 view descriptor result
+0x0B4  dword m_B4       "navigator" handle
+0x0B8  dword m_B8       "camera_follow" handle
+0x0BC  dword m_BC       unused
+0x0C0  dword m_C0       "plane" handle
```

The view descriptor passed to `v68` (slot `0x110`) is the canonical 0x61-byte
`ENGINE_CAMERA_RECORD`: `m_flags` at `+0x00` (0x0D), `m_entityA` at `+0x08`
(camera_follow), `m_entityB` at `+0x0C` (-1), `m_fov` at `+0x10` (1.2f), and
`RECT m_rect` at `+0x30..+0x3F` (`left=top=0`, `right=size[0]`, `bottom=size[1]`).
The reference frame is `0x7C`: `size[3]` at `+0x0C` (only
two dwords written by `v29`), 12 zeroed bytes at `+0x18..+0x23` (a separate
pre-view local), and the view at `+0x24`. The source models the 24-byte
local as `long data[6]`, writes `data[3..5] = 0`, and reads `data[0..1]` as the
screen size.

## Interface slots this module proves

| offset | slot | use |
|---|---|---|
| VAPI 0x04 | v01 | `v01(name, 0)` — ballistic / canclouds / explosion cleanup on Init |
| VAPI 0x0C | v03 | `v03(name, 0)` — same three names in the destructor |
| VAPI 0x74 | v29 | screen size out (`long size[2]` into `data`) |
| VAPI 0x8C | v35 | create child entity `(name, flags, 0)` |
| VAPI 0x94 | v37 | release entity handle |
| VAPI 0xA0 | v40 | resolve handle to entity pointer |
| VAPI 0xA8 | v42 | lookup entity handle by `(name, 0)` |
| VAPI 0xB8 | event | `cdecl(iface, cmd, target, id, fmt, ...)` |
| VAPI 0xC8 | v50 | context kind (`1`, `2` renderer, `3` second service) |
| VAPI 0xD8 | v54 | `v54(v50(1))` at the end of Init |
| VAPI 0xEC | v59 | context object → `SERVICE *` |
| VAPI 0xF0 | v60 | `v60(-1)` event interface |
| VAPI 0xF8 | v62 | `v62(1, m_04, 0)` in Init |
| VAPI 0x110 | v68 | fill the `ENGINE_CAMERA_RECORD` view descriptor; returns `m_B0` |
| SERVICE 0x04 | v01 | `v01("sea", 0, 1)` in Execute |
| SERVICE 0x3C | v15 | `v15(0.05f)` in Init and message 0x17 |
| CRT | `fopen`/`fprintf`/`fclose` | append `"sea_id < 0\n"` to `errors.err` |

## Behaviour

- **CreateEntity** (`0x10001060`): `operator new(0xC4)`, null check, store
  `SEA_SECTOR` vtable only (the constructor is inlined and empty).
- **Destructor** (`0x10001080`): sets the SEA_SECTOR vtable; releases
  `alphablender`, `explosion_x`, `fountain`, `fish` by looking each up with
  `v42(name, 0)` and releasing the handle with `v37`; calls
  `v03(name, 0)` for `ballistic`, `canclouds`, `explosion`; compiler restores
  the Entity vtable. The scalar deleting destructor (`0x10001160`) runs the
  body and calls `operator delete` when bit 0 of the flag is set.
- **Init** (`0x10001180`): stores `m_api`, returns 0 on null; takes
  `m_extra = v60(-1)`, returns 0 on null; `m_renderService = v59(v50(2))`, returns
  0 on null, calls `m_renderService->v15(0.05f)`; `m_secondaryService = v59(v50(3))`,
  returns 0 on null; `v62(1, m_04, 0)`; `m_0C = 1`; `v29(size)`; creates
  `alphablender` (0x2D); if `v42("explosion_x", 0) == -1` creates
  `explosion_x` (0x2D); stores `m_B8 = v35("camera_follow", 0x200, 0)`;
  zero-fills the 12-byte pre-view local; fills the view descriptor and stores
  `m_B0 = v68(&view)`; creates `sea` (0x20) and if the signed result is <= 0
  appends `"sea_id < 0\n"` to `errors.err`; `m_AC = v35("shelf", 2, 0)`;
  `v35("touch", 5, 0)`; `m_C0 = v35("plane", 5, 0)`;
  `v40(v35("coordinator", 0, 0))`; `v35("sky", 4, 0)`;
  `v40(v35("sun", 5, 0))`; `m_B4 = v35("navigator", 0x100, 0)`;
  resolves it with `v40` and if non-null writes `m_50` to child `+0x50`;
  creates `squad_control` (0x1FE), `fountain` (0x32), `fish` (3);
  calls `v01(name, 0)` for `ballistic`, `canclouds`, `explosion`; sets
  `m_9C = 1`, `m_A0 = 1`, `m_A8 = 0`; calls `v54(v50(1))`; returns 1.
- **f2** (`0x10001510`): stores the dword argument into `m_api`, returns 0 if
  it is null, otherwise sets `m_flags` (`m_0C = 1`) and returns 1.
- **Execute** (`0x10001530`): if `m_9C` is set, calls
  `m_secondaryService->PlaySoundByName("sea", 0, 1)` and clears `m_9C`; adds the
  delta to the signed `m_A8`; if `m_A0` is set and `m_A8 >= 5000` clears
  `m_A0`; returns 1.
- **ProcessMessage(dword, dword, dword)** (`0x100015a0`): returns 1 (ignores
  all three arguments).
- **ProcessMessage(LPBYTE)** (`0x100015b0`): null → 0; copies the four-dword
  `MESSAGE_HEAD` and switches on the signed message type:
  - `0x17` (23): `m_renderService->v15(0.05f)`; if `message->reserved == 1`, sends
    event `0x17` with format `"l"` and argument 1 to `m_B8` and to `m_B4` (id
    `m_04`); sets `m_9C = 1`; resolves `sun` with `v40(v42("sun", 0))` and if
    found writes `m_50` to child `+0x50`; returns 0.
  - `0x13` (19): returns the address of the `"ship"` string literal.
  - `0x204` (516): sends event `0x204` to `m_B4`, format `"s"`, length
    `message->reserved`, data `&message->argument` (`message + 0x14`); returns 0.
  - `0x7D1` (2001): `v9 = message->reserved`; returns `(dword)-1` when `v9` is
    null or `strlen(v9 + 0x4F8) == 0`; creates `ship` with flag 4 and resolves
    it with `v40`; if found writes `v9` to entity `+0x50`, the ship handle to
    `v9 + 0x1BC`, copies `"Cannonballs"` to `v9 + 0x534` when that string is
    empty, and when `*(dword *)(v9 + 0x1C4) == 1` sends event `0x7EA` to
    `m_B4` (`"l"`, ship), to `m_B8` (`"ll"`, 0, ship) and to `m_C0` (`"l"`,
    ship); returns the ship handle.
  - `0x7D4` (2004): copies 12 bytes from `message + 0x14`, sends event `0x7D4`
    to `m_B4` (`"s"`, 12, copy), then event `0x7D4` to `m_C0` with no format;
    returns 0.
  - `0x7D8` (2008): copies 0x550 bytes from `message + 0x14`, sends event
    `0x7D8` to `m_B4` (`"s"`, 0x550, copy), then event `0x7D4` to `m_C0` with
    no format; returns 0.
  - `0x7D9` (2009): sends event `0x7D9` to `m_B4` (`"s"`, length
    `message->reserved`, data `&message->argument`); returns 0.
  - `0xBB8` (3000): sends event `0x0E` to `m_B4` (`"s"`, length
    `message->reserved`, data `&message->argument`), then event `0x13` to
    `m_B4` (`"l"`, `m_B0`); returns 0.
  - Anything else returns 0 (including the folded Entity ret-4 base slots).
- **Realize** (`0x100019c0`): returns 1 (separate `ret 8` body).

## Residues

1. **`Init` 96.03.** Every call, value and store is present; the row is a
   compiler scheduling/instruction-selection tie-break. ALIGNED BY CLEAN
   SOURCE ORDER (2026-12-17): moving `m_0C = 1;` before the `v29(data)` call
   reproduces the reference store slot between the `push edx` and the vtable
   load (`0x10001255`); ordering the `z_view` field assignments as
   `left, right, mode, top, bottom, scale, handle, flag` reproduces the
   reference store order (the earlier `mode, flag, scale, left, top, right,
   bottom, handle` schedule scored 0.9484). What remains is the reference's
   fresh `xor edx,edx` / `mov ecx,edx` zero materialisation and early
   `mov edi,[esp+0x10]` load plus the relative placement of the data zeros,
   `m_B8`, and right/bottom stores around `0x100012bf..0x10001307`; our typed
   source reuses the persistent `ebx` zero for all zero stores. All values,
   addresses, calls and the remaining 30 calls/field writes are identical.
   Re-verified 2026-12-22 against the reference and the VC6 backend: the
   reference has the same zero constant split into the global `ebx` piece
   (`view.top`, later pushes/passes) and a local `edx`/`ecx` piece covering
   `screenData[3..5]` plus `view.left` (the same split appears in
   `DEMOLOGIC::Init`, where it uses `edi`). Clean source-order, type,
   prototype, zeroing-form, and target-flag permutations were tried; all
   either canonicalise to this code or drop `ebx` entirely (`memset`/loop
   block fill), so no clean source form reproduces the split.
   Re-checked 2026-12-27 against the VC6 backend (`c2/regalloc/
   promote_immediates_to_candidates.c`, `make_constant_candidate_operand.c`,
   `memory_operand_saving.c`, `build_colour_queue.c`, `prune_low_use_live_
   ranges.c`): immediate 0 becomes a register candidate only when its
   weighted savings cross the colouring threshold. Direct VC6 probes show
   the threshold is 4 eligible literal-zero memory stores (4 `mov [mem],0`
   uses); a `memset` fill temp is a register def excluded by
   `tuple_allows_constant_candidate` case 1 and adds no weight, and
   pushes/compares (test/cmp lowering) add none. The reference nevertheless
   promotes `ebx` while using only two visible literal-zero memory stores
   (`view.top`, `m_timerElapsed`) and a separate `edx`/`ecx` temp for
   `screenData[3..5]` + `view.left`. Tested clean substitutes for the temp
   (`memset` 12/8/4-byte variants, loop block fill, local RECT/P3
   zero-initialisation or memset, explicit zero fields, local zero
   variables, `view.top` before `memset`, DEMOLOGIC statement order):
   all either keep `ebx` for the four stores (96.03, baseline) or demote
   `ebx` completely (Init 70.30..78.63, Accuracy 97.88..98.47). No clean
   source form reaches the reference zero-candidate/temp topology; the row
   stays an open VC6 backend tie-break at 96.03 (project Accuracy/Progress
   99.72%).
2. **Historical effective-only residues closed.** The earlier
   `SEA_SECTOR::~SEA_SECTOR` raw 98.18/effective 100 and `ProcessMessage` raw
   99.69/effective 100 rows are raw 1.0 in the current report; 13/14 function
   rows are raw exact and only `Init` 96.03 remains below 100. The former
   `~SEA_SECTOR` diff was the derived vptr store scheduled one instruction
   earlier (`push "alphablender"` before vs after the store); the former
   `ProcessMessage` diff was the `m_9C = 1` store placed one slot earlier; all
   releases, Entity vptr restore and switch/event calls matched in both cases
   (historical evidence retained).
3. **String pooling and literal layout.** The reference keeps separate copies
   of each literal occurrence (duplicates: `alphablender`, `explosion_x`,
   `fountain`, `fish`, `ballistic`, `canclouds`, `explosion`, `sea`, `sun`
   and the short format strings) whereas the single main TU's string pool
   deduplicates them; `.data` is `0x2220` against `0x2378` (0x158 short). The
   reference also carries dead data at `0x10009030..0x100090df` from an
   unreferenced date helper: a 12-pointer table of month names (`January` ..
   `December`) and the format `"%s %d, %d, %d.%d"`; no module code references
   it, and it is not reproduced.
4. **Dead CRT closure / Rich header.** The reference's third module object
   pulls extra library objects this reconstruction does not need: Rich is
   `LIB-DIFF` with ref-only `0x0c/7291` x1 and counts `0x0e/7299` 13 vs 11,
   `0x13/8034` 5 vs 3, `0x0a/8168` 47 vs 46; `.text` is `0x67b4` against
   `0x67dc` and `.reloc` `0x722` against `0x790`. All 14 module bodies are
   present, and from `Init` (`0x10001180`) onward the code addresses line up
   with the reference. The two empty TUs keep the module-object Rich count at
   three.
5. **Folded base-stub names.** The catalogue uses our current PDB ICF survivor
   names: `?CreateState@Entity@@UAEKKK@Z` for the folded ret-8 return-0 body at
   `0x10001000` (report `Entity::Realize`), `?Init@Entity@@UAEHPAX@Z` for the
   ret-4 `mov eax,1` body, `?f2@Entity@@UAEKK@Z` for the folded ret-4 return-0
   body at `0x10001020` (report `Entity::ProcessMessage(unsigned long)`),
   `?ProcessMessage@Entity@@UAEJKKK@Z` for the `ret 0C` body at `0x10001030`
   and `??_GEntity@@UAEPAXI@Z` for the Entity scalar deleting destructor. If
   link order changes, re-check the survivor names before trusting the rows.
6. **Vtable link order.** Reference places `Entity` at `0x100080B8` and
   `SEA_SECTOR` at `0x100080DC`; our link has `SEA_SECTOR` first at
   `0x100080DC` and `Entity` at `0x10008100`. Both VTABLE rows are 100 by
   class name.

## Missed-method audit

`blindspots --module sea_sector`: 167 reference procedures, annotated 23 at
start, 0 interior-only, documented-unannotated 0, blind 144,
`gap-unexplained: 1` (**0 with non-padding bytes**), ghidra 144 same_start,
23 IDA-only, 0 Ghidra-only; `structure_audit`: 693 starts, 162 IDA starts
reached, 160 confirmed, 2 outside-IDA starts (**0 strong**), 2564 unexplained
bytes / 35 spans. Every span in the module range `0x10001000..0x100019cf` is
padding or data and no span has class `code`/`unclassified`; the unexplained
spans all lie in the CRT range at `0x10001a2c` and above. All 14 module bodies
carry `FUNCTION` markers on their real starts.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__stricmp` (`stricmp.obj`), `__ftol` (`ftol.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0x67b4` accepted/analysis vs ref
`0x67dc`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.
ICF folded survivor names shifted with the new library members; catalogue markers 0x10001000 `?f4` -> `?CreateState`, 0x10001020 `?Realize` -> `?Execute`; reccmp row counts/accuracy and vtable match are restored.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `SEA_SECTOR.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (sea_sector)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-07).
- Scanner: `python tools\recon\style_rules_scan.py --module sea_sector --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=2 (r6 2) -> after candidate=2 (r6 2); fixed 0, retained documented exceptions 2. Final global scan candidate 413; sea_sector candidate 2.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 2 | 2 | exception 2 | `SEA_SECTOR.h:18` / `SEA_SECTOR.cpp:121` virtual slot 2 `?f2@SEA_SECTOR@@UAEKK@Z` (`reccmp/annotations/sea_sector.cpp:27-28`, vtable `0x100080dc`) |
| 7-8 | 0 | 0 | - | - |

- Retained exceptions (documented in 8.58): `SEA_SECTOR.h:18`, `SEA_SECTOR.cpp:121` `f2` virtual slot placeholder.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `SEA_SECTOR.h` unchanged and included only by sea_sector sources; only sea_sector rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x67b4` bytes on both sides.
  - reccmp --nolib: 14/14 implemented, Accuracy/Progress 99.72% (baseline `SEA_SECTOR::Init` 96.03 residue unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- constructor initializes fields and destructor guards null API (#435).
