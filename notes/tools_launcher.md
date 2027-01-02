# TOOLS_LAUNCHER — tools menu record

Status: **IN PROGRESS** (2027-01-01). First pass done: 13/13 module bodies
implemented and matched, `datacmp` 0 issues, `verexp` empty, both vtables 100,
PE audit clean. Two rows are open, both in the two out-of-line helpers:
`BuildMenu` **95.675676%** and `Load` **91.764706%** (scheduler/register
choices only, no missing statement). The target row carries `/Ow`; the current
final report reads **99.033876%**. Original-engine bug recorded: #330
(behavior preserved).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.033876%**, Progress **99.033876%**, Implemented 13/13 |
| `datacmp --all` | 1 variable, 0 issues (`g_items`, pointer array matches element by element) |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | ref `0x4772`, ours `0x4772` (accepted == analysis) |
| `.rdata` | `0x897` on both sides |
| `.data` | ref `0xec0`, ours `0xea0` (-0x20; see residues) |
| `.reloc` | ref `0x59c`, ours `0x594` |
| toolchain | VS6 **SP3** (`0x0b/8447` module object) + RTM `VC98\LIB`, `/ML`; Rich identical including counts, `COMPILER-MATCH`, no ref-only/ours-only |

## Inventory

`python tools/recon/ref_inventory.py --target TOOLS_LAUNCHER`: 122 bodies,
**13 module**, 109 library, 0 unknown; export `0x10001000`. The module's own
code is the prefix `0x10001000..0x10001700`; `0x10001700` is `??2`
(`operator new`), the first CRT body.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity` | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001020 | folded `ret 4`, returns 0 (Execute/Realize/ProcessMessage/LoadState) | `?ProcessMessage@Entity@@UAEJPAE@Z` (ICF survivor) | 100 |
| 0x10001030 | folded `ret 8`, returns 0 (f4/CreateState) | `?CreateState@Entity@@UAEKKK@Z` (survivor) | 100 |
| 0x10001040 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001050 | `ret 0C`, returns 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001060 | scalar deleting destructor (`mov [esi],off; test al,1; call ??3`) | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001080 | `Init(api)` | `?Init@TOOLS_LAUNCHER@@UAEHPAX@Z` | 100 |
| 0x10001150 | `Execute(delta)` | `?Execute@TOOLS_LAUNCHER@@UAEJK@Z` | 100 |
| 0x10001240 | `ProcessMessage(dword, dword, dword)` | `?ProcessMessage@TOOLS_LAUNCHER@@UAEJKKK@Z` | 100 |
| 0x10001250 | `ProcessMessage(unsigned char *)` | `?ProcessMessage@TOOLS_LAUNCHER@@UAEJPAE@Z` | 100 |
| 0x10001380 | `Realize(delta, viewport)` | `?Realize@TOOLS_LAUNCHER@@UAEJKJ@Z` | 100 |
| 0x10001390 | `BuildMenu()` (0x263 bytes) | `?BuildMenu@TOOLS_LAUNCHER@@QAEKXZ` | 95.68 |
| 0x10001600 | `Load(name)` (0x100 bytes) | `?Load@TOOLS_LAUNCHER@@QAEPAXPAD@Z` | 91.76 |

The derived `Realize`/`ProcessMessage(dword,dword,dword)` at 0x10001380/
0x10001240 are out-of-line definitions (regular sections), so ICF does not
fold them; the base bodies stay COMDAT and fold among themselves.

## Object and tables

Two 9-slot tables, `0x100060a0` (TOOLS_LAUNCHER) and `0x100060c4` (Entity).
The class declares no destructor, so both slot 0s point at Entity's
`??_G` (`0x10001060`), which writes the *Entity* table `0x100060c4` — the same
shared-`??_G` pattern `TOUCH` records.

```
+0x004 .. +0x00B  ENTITY_BASE_FIELDS m_id/m_serviceId (unused)
+0x00C            ENTITY_BASE_FIELDS m_flags, set to 1 by Init
+0x084            api
+0x088 / +0x08C   screen[0]: engine context index, view object
+0x090 / +0x094   screen[1] (both index fields set to -2 by Init, never used)
+0x098            dword, set to -1 by Init and never read
+0x09C            selected row (signed; 0xFF = rebuild, -1 = idle)
+0x0A0            ws_vmenu control handle
+0x0A4 .. +0x0BB  m_handles[6] (rows use 0,1,2,3,4)
size 0xBC
```

## vapi slots this module proves

| offset | slot | use |
|---|---|---|
| 0x40 | v16 | `v16("fonts\\_font12h.tf", "fonts\\_font12.tff")`, then `.tf` — two font pairs |
| 0x74 | v29 | `v29(long * size)` — screen size out |
| 0x78 | v30 | `v30(2)` in Init, `v30(4)` on the view |
| 0x7C | v31 | returns the current interface descriptor (0xE4 bytes) |
| 0x80 | v32 | `v32(desc, flag)` — Init pushes a fresh one with 0 |
| 0x8C | v35 | `v35(name, 0x200, 0)` — creates the child control, returns the handle |
| 0xB8 | v46 | printf-style event, reached through the table (`VAPI_SEND_MESSAGE_OF`) |
| 0xCC | v51 | `v51(0)` — acquire a view context, returns its index (or -1) |
| 0xD0 | v52 | `v52(index)` — release the previous context |
| 0xF0 | v60 | `v60(index)` — the view object (a second interface) |
| 0x104 | v65 | `v65(handle)` — hands the new control to the view |
| 0x110 | v68 | `v68(view box)` — the canonical `ENGINE_CAMERA_RECORD` MODULE_LOADER uses |
| 0x134 | v77 | `v77(4, size)` / `v77(1, size)` — both with the halved screen size |

The `Init`/`ProcessMessage` descriptor is the canonical `ENGINE_CONFIG`
(0xE4 bytes) with `moduleName` at +0x2C, `changeFlags` at +0x6C and
`clearScreen` at +0xA0: `Init` fills a fresh one with `changeFlags = 0x10`,
`clearScreen = 1` and pushes it with 0; the "Game" row takes the current
descriptor (slot 0x7C), copies all 0xE4 bytes, writes `"core"` over
`moduleName` and pushes it back with flag 1.

Events 0x385/0x387/0x388/0x38A/0x38B go through the **view** object in
`BuildMenu` (its vtable and address), while the "Exit" event `0x0B` in
`ProcessMessage` goes through `m_api`. The 0x38A payload is `(3, m_api)`, so
the menu reports selections back to the engine interface.

## Behaviour

- `Init`: remembers the api, `v30(2)`, marks the object live, sets the two
  context indices to the -2 sentinel, pushes the interface descriptor, loads
  the two 12pt font pairs, clears the selection and builds the menu.
- `BuildMenu`: releases the old view context, acquires a new one, asks it for
  the screen size and a view with a full-screen box (mode 1, rect
  `0,0,size.x,size.y`), then creates `ws_vmenu` with flags `0x87`, a clip rect
  of `left 0.4, right 0.6, top 0.35, bottom 0.65` of the screen, the title
  "Tools Launcher", target `3`, and the nine rows. The pointer is parked at
  `(0.6·width, 0.35·height)` — the box's top right corner — and the halved
  screen size is pushed to slots 4 and 1.
- `Realize`: one row per frame; `Load` clears the selection, so each pick runs
  once. Row 0xFF runs `BuildMenu` again.
- `Load`: returns the explicit pointer failure sentinel `(void *)-1` when core
  creation fails or the view is null; the cast stays explicit rather than
  becoming `NULL` or a bare `-1` (see `docs/value-conventions.md`).
- `ProcessMessage`: message type `0x38D` carries the picked row in `reserved`
  (0..6 select, 7 = "Game" → rename the descriptor to `core`, 8 = "Exit" →
  event 0x0B with `(2, 0, 0)`); type `0x391` marks the menu for a rebuild.

Row → module map (jump table at `0x10001218`): 0 `character_editor`,
1 `dialog_editor`, 2 `quest_editor`, 3 none, 4 `tools_shipeditor`,
5 `action_editor`, 6 `tools_tactic`.

## Residues

1. **`BuildMenu` 95.68.** Frame `0x8C`, the stack-slot layout and the zero
   prologue match the reference: `long screenSize[2]`, a `RECT zeroRect`
   cleared with `memset` (its unread right/bottom fields retain the reference's
   two zero stores at `+0x08`/`+0x0C`; its left/top fields supply the view-box
   origin) and `RECT_F controlRect` cleared with `memset` (the four reference
   zero stores). The remaining 8-instruction difference is a VC6 register
   rotation/schedule in the view-box setup after `GetScreenSize`: the
   reference loads `screenSize[0]` in `eax` and `screenSize[1]` in `ecx`,
   delays `lea eax,[viewBox]` until after the five field stores and calls
   `AddCamera` through `edx`; our build loads them in `ecx`/`edx`, hoists
   `lea ecx` before the stores and calls through `eax`. All 120 view-box
   field-assignment orders, declaration/zero-source permutations and `memset`
   orderings produce the same allocation; every call and store is present.
   `CreateEntityDefault` now pushes `ebp` and the 0x38A schedule matches. The
   ninth mismatch is the row-loop `g_items + 9` literal symbolization recorded
   in residue 4.
2. **`Load` 91.76.** Frame `0x7C` now matches: `long screenSize[6]` covers
   the screen-buffer tail stores at +0x10/+0x14 (the same six-long screen
   buffer idiom as `DEMOLOGIC`/`SEA_SECTOR`) and the zero-initialized
   `RECT zeroRect = {0}` supplies the zero values for the screen tail and the
   clip origin, yielding the reference zero registers `eax` (dead stores),
   `ebx` (rect left) and `ebp` (rect top / initArg) and the exact tail from
   `AddCamera` onward. Remaining differences are scheduler/register tie-breaks
   only: the dead second store uses `ebx` instead of `eax`; the
   `GetScreenSize` setup uses `lea ecx`/`mov eax,[esi]` where the reference
   has `lea eax`/`mov edx,[esi]`; and the `screenSize[1]` load/store uses
   `edx` instead of `ecx`. Every call, store, branch, frame offset and operand
   is present. Direct VC6 probes over `/O2 /Ow` component flags and
   per-function `#pragma optimize`, zero-source types (`RECT`, `RECT_F`,
   `POINT`, `SIZE`, long arrays), all zero-field assignments, 24 zero-struct
   field orders and all viewBox assignment orders cap at the same 91.76%
   (78/85 instructions): the reference zero-constant split/register choice is
   the same VC6 backend tie-break recorded for `SEA_SECTOR::Init` and
   `DEMOLOGIC::Init`, not a missing statement.
3. **`.data` 0xEC0 vs 0xEA0 (-0x20).** The reference keeps two string literals that no
   code references — `"character_editor"` at `0x100071cc` and
   `"tools_shipeditor"` at `0x100071e0` (the first copies of both sit earlier,
   at `0x1000711c`/`0x10007150`, and are the ones `Realize` pushes). They are
   leftovers of a discarded function in the original translation unit; 36
   bytes plus alignment account for the 0x40 delta. `.reloc` is 8 bytes short
   for the same reason.
4. **Literal order inside `.data`.** Every function's literals land in `.data`
   in the reverse of their source order in our build, forward in the
   reference (`MODULE_LOADER` shows the same reversal, which is invisible there
   because reccmp resolves a string operand by its text). The one place it
   shows is the row loop: `p < g_items + 9` compiles to `cmp ebp, <g_items+36>`
   in both, but the reference's `g_items` happens to be followed by the
   `"Character editor"` literal (`0x10007054`), so reccmp renders the operand
   as that string; ours is followed by `"Exit"` and renders as `"Exit"`. The
   instruction and the address it computes are the same; only the symbol the
   disassembler attaches to the constant differs. `datacmp` confirms the array
   itself matches element by element.

## Missed-method audit

`blindspots --module TOOLS_LAUNCHER`: 122 procedures, `gap-unexplained: 0`,
0 strong structure-only starts, 4 outside-IDA starts — `0x10001218` (the
`Realize` jump table, 7 dwords), `0x10001364` (the `ProcessMessage` jump
table, 3 dwords), `0x10001370` (its 9-byte index table) and `0x10005008`
(inside `__setmbcp`, CRT). `structure_audit` classes the module's own range
`0x10001000..0x10001700` as padding/data except one 1-byte `unclassified`
span at `0x1000136b`, which is the tail of the `ProcessMessage` jump table
(`0x10001364 + 7`) — a switch table, not a body.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `TOOLS_LAUNCHER.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (TOOLS_LAUNCHER)

- Tree state: branch `main`, HEAD `c5999e20`; unstaged batch S-3 edits (SM-05).
- Scanner: `python tools\recon\style_rules_scan.py --module TOOLS_LAUNCHER --include-exempt --json %TEMP%\opencode\style-audit-after-s3.json`
- Summary: before candidate=4 (r1 2, r7 2 on two lines) -> after candidate=0; fixed 4, retained documented exceptions 0. Final global scan candidate 432; TOOLS_LAUNCHER candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 2 | 2 | fixed 2 | `TOOLS_LAUNCHER.cpp:208,214` `(void *)-1` -> `reinterpret_cast<void *>(-1)` (explicit pointer sentinel; scanner minus-sign false positive removed) |
| 2-5 | 0 | 0 | - | - |
| 6 | 0 | 0 | - | - |
| 7 byte-walking | 2 | 2 | fixed 2 | Same `reinterpret_cast<void *>(-1)` lines; no pointer arithmetic |
| 8 | 0 | 0 | - | - |

- Retained exceptions: none.
- Original-engine bug references: existing #330 preserved; no new original-engine bug identified; GOG patches: none.
- Cross-module checks: `TOOLS_LAUNCHER.h` unchanged and included only by TOOLS_LAUNCHER sources; only TOOLS_LAUNCHER rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x4772` bytes on both sides.
  - reccmp --nolib: 13/13 implemented, Accuracy/Progress 99.033876% (baseline `BuildMenu` 95.68 and `Load` 91.76 residues unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- #330: m_handles capacity raised to 7; Execute stores each editor handle at its menu row index (0,1,2,4,5,6), case 3 is an explicit no-op, and Load no longer overwrites slot 0.
