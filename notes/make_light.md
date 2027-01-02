# Make_Light - light spawner entity

Status: **CLOSED** (2026-12-14). `reccmp --nolib` is **100.00% / 100.00%**,
Implemented **15/15** (raw sum 15.000000, effective sum 15.000000), every
module row and all three vtables exact. `datacmp --all` is 1 variable / 0
issues, `verexp` is empty, Rich is `COMPILER-MATCH`, and the PE structural
audit is clean in the module range. The only remaining differences are
link-order/section-layout diagnostics outside acceptance (folded Entity stub
order in `.text`, a 0x20 zero tail in `.data`, `.reloc` size).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 15/15 (raw sum 15.000000, effective sum 15.000000) |
| `datacmp --all` | 1 variable, 0 issues (`g_eventData`, MATCH) |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x4592` on both sides (accepted and analysis) |
| `.rdata` | ref `0x890`, accepted `0x890` equal size; analysis `0x8b0` (debug directory) |
| `.data` | ref `0xd40`, ours `0xd20`; all bytes up to the shorter size are identical (the reference has a 0x20 zero tail) |
| `.reloc` | ref `0x56c`, ours `0x566` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **two** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`; Rich identical including counts, `COMPILER-MATCH` |
| analysis parity | `.text` `0x4592` on both accepted and analysis builds |
| structure audit | `gap-unexplained` 0, 0 strong structure-only starts; no span in the module range `0x10001000..0x1000154f` |

## Inventory

`ref_inventory`: 123 bodies, **15 module**, 108 library, **0 unknown**; export
`0x10001150` (`?CreateEntity@@YAPAVEntity@@XZ`, the no-argument factory). The
module's own code is the prefix `0x10001000..0x1000154d`; `0x10001550` is
`??3` (operator delete). The module links two translation units (`0x0b/8447` x2):
`BASE.cpp` first (base class and export) and `Make_Light.cpp` second (derived
class).

| ref address | body | catalogue symbol / our symbol | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY::GAME_ENTITY` (69 B): vptr, `0x40` at +0x84, `0x0C` at +0x104, `0x18` at +0x140, `+0x18 = 1`, `+0x10 = -1` | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | `xor eax,eax; ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001060 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001070 | folded `xor eax,eax; ret 4` (Entity ProcessMessage) | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x10001080 | folded `xor eax,eax; ret 8` (Entity Realize) | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001090 | Entity scalar deleting destructor (IDA misnames facet) | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100010b0 | base `Init`: `m_flags = 0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | six dword stores to `+0x140` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | `m_value[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001130 | folded `xor eax,eax; ret 4` (base Execute/ProcessMessage) | `?Execute@GAME_ENTITY@@UAEJK@Z` (row displays `GAME_ENTITY::ProcessMessage`) | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | `CreateEntity`: `new 0x380` | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001180 | scalar deleting destructor (115 B), inline dtor cleanup | `??_EMAKE_LIGHT@@UAEPAXI@Z` | 100 |
| 0x10001200 | derived `Init(api)` (162 B) | `?Init@MAKE_LIGHT@@UAEHPAX@Z` | 100 |
| 0x100012b0 | derived `ProcessMessage` (669 B) | `?ProcessMessage@MAKE_LIGHT@@UAEJPAE@Z` | 100 |

Report display rows are `GAME_ENTITY::GAME_ENTITY` (0x10001000),
`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`
(0x10001050), `Entity::Init` (0x10001060), `Entity::ProcessMessage(unsigned
char *)` (0x10001070), `Entity::Realize` (0x10001080), `Entity::`scalar
deleting destructor'` (0x10001090), `GAME_ENTITY::Init`/`SetAllValues`/
`SetValue`/`ProcessMessage`/`Realize` (0x100010b0..0x10001140), `CreateEntity`
(0x10001150), `MAKE_LIGHT::`scalar deleting destructor'` (0x10001180),
`MAKE_LIGHT::Init` (0x10001200) and `MAKE_LIGHT::ProcessMessage` (0x100012b0).

Three tables, contiguous at `0x10006098`, `0x100060c4`, `0x100060e8`:
**GAME_ENTITY** (11 slots: Entity's 9 plus `SetValue`/`SetAllValues`), **Entity**
(9 slots) and **MAKE_LIGHT** (11 slots: derived destructor/Init/ProcessMessage,
inherited base Realize and the stubs). All three tables are 100%.

## Object layout (0x380)

`GAME_ENTITY` (0x158 bytes) has the same shape as the FAKEL/EXP_PIECE
bases:

```
+0x004  m_id / +0x008 m_8 / +0x00C m_flags (0x10 base Init)
+0x010  long m_handle (ctor -1)
+0x014  m_14 / +0x018 m_18 (ctor 1) / +0x034 m_34
+0x084  m_84[0x40] (zeroed by the base ctor)
+0x104  m_104[3] (zeroed)
+0x140  m_pos (3 floats) and +0x14C m_dir (3 floats), zeroed by the ctor
```

`MAKE_LIGHT` fields after the base:

```
+0x158  pad 8
+0x160  long m_active        active flag (set to 1 by the 0x0E message)
+0x164  long m_entryIndex    next free entry / spawned count
+0x168  pad 0x0C
+0x174  MAKE_LIGHT_ENTRY m_entries[64]  { long effect; long light; } (0x200)
+0x374  VAPI *m_api
+0x378  SERVICE *m_renderService   context 2 (v59(v50(2)))
+0x37C  SERVICE *m_secondaryService  context 3 (v59(v50(3)))
```

## Interface slots

| offset | slot | use |
|---|---|---|
| API 0x8C | v35 | `v35(name, 0x27, 0)` creates an effect entity handle (`"fakel"` / `"fly"`) |
| API 0xB8 | event (cdecl) | `(api, 0x0E, handle, 0, "fff", double x, double y, double z)` |
| API 0xB8 | event (cdecl) | destructor release: `(api, 0x0C, 0, effect, &g_eventData)` |
| SERVICE 0x50 | v20 | frame count for a target handle |
| SERVICE 0x54 | v21 | frame record `v21(&a, &b, target, i)`: pos at +0x14, flags at +0x20, name at +0x24 |
| SERVICE 0x98 | v38 | create a light handle for the current slot |
| SERVICE 0x9C | v39 | release a light handle (destructor) |
| SERVICE 0xA0 | v40 | resolve a light handle to a node (pos +0x0C, colour +0x24, +0x30/+0x34) |
| API 0xC8/0xEC | v50/v59 | context 2 and 3 services |

## Behaviour

- **CreateEntity** (`0x10001150`): `operator new(0x380)`, calls the
  `GAME_ENTITY` constructor, stores the derived vtable.
- **Base methods**: ctor zeroes `+0x84` (0x40), `+0x104` (0x0C), `+0x140`
  (0x18), sets `m_18 = 1` and `m_handle = -1`; `Init` sets `m_flags = 0x10`;
  `SetAllValues`/`SetValue` write the six-float block; `GAME_ENTITY::Execute`/
  `ProcessMessage` return 0; `GAME_ENTITY::Realize` returns 1; the folded
  Entity base stubs all return 0.
- **Destructor** (`0x10001180`, inline in the class): stores the derived vtable,
  then for each of the 64 entries releases `light` through `m_renderService->v39`
  when `>= 0` and sends the `0x0C` event for `effect` through
  `m_api`/`&g_eventData` when `>= 0`; then restores the Entity vtable and
  deletes `this` when bit 0 is set.
- **`Init`** (`0x10001200`): stores `m_api`, rejects null; gets
  `m_renderService = v59(v50(2))`, rejects null; gets `m_secondaryService = v59(v50(3))`,
  rejects null; sets `m_active = 0`, `m_entryIndex = 0` and fills all 64 entries with
  `light = effect = -1`; returns 1.
- **`ProcessMessage`** (`0x100012b0`): returns -1 on a null message; copies the
  0x10-byte message head; only type `0x0E` acts (otherwise returns 1):
  `target = message->reserved`; `m_active = 1`; `count = v20(target)`; for
  `i = 0..count-1` gets `frame = v21(&a, &b, target, i)`, skips frames whose
  flag byte `+0x20` has bit `0x40`, copies 3 bytes of `frame->name` into a
  local `char name[MAX_PATH]`, sets `name[2] = 0` and compares it with `"lm"`
  via `strcmp`. On a match it creates `"fakel"` through `api->v35("fakel", 39, 0)`,
  stores the handle in `m_entries[m_entryIndex].effect`, and emits the `0x0E` `"fff"`
  event at `frame->pos`. When `frame->name[2] == 'l'` it creates
  `m_entries[m_entryIndex].light = m_renderService->v38()` and, if `>= 0`, resolves it with
  `m_renderService->v40` and writes `node->pos = frame->pos`, `node->m_34 = 1.8f`,
  `node->m_30 = 0.3f` and `node->colour = (0.9f, 0.36f, 0.1f)`. When
  `frame->name[3] == 'x'` it increments `m_entryIndex` (returns 0 at `>= 64`), creates
  `"fly"` through `v35`, stores its handle in the same entry layout and emits
  the same `"fff"` event. It then increments `m_entryIndex` again and returns 0 at
  `>= 64`. Returns 1.

## Data and toolchain flags

The only module global is `dword g_eventData` (zero; `GLOBAL` marker at
reference `0x100077D4`; `datacmp` reports MATCH). The module `.data` blocks are
byte-identical to the reference: `"lm"` at 0x10007030, `"fakel"` at 0x10007034,
`"fff"` at 0x1000703c, `"fly"` at 0x10007040 and a second separate `"fff"` at
0x10007044; the five string blocks are catalogued as `STRING` markers. The two `"fff"` blocks require string pooling to stay off, so the
target flags replace `/O2` with `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy` (same form
as SPYGLASS/ITEM/exp_piece). `/Ow` is required too: without it `ProcessMessage`
scores 75.77 (a 4-byte frame base shift and extra spills); with `/Ow` it scores
100.00 and the frame offsets match the reference exactly.

## Gotcha: the 260-byte local name buffer

The reference `ProcessMessage` frame is `0x12C` and its locals sit at
`[esp+0x0C]` upward (frame pointer at `+0x0C`, `i` at `+0x10`, head at
`+0x14..+0x23`, count at `+0x24`, target at `+0x28`, two v21 outputs at
`+0x2C/+0x30`, and the name copy at `+0x34`). A `char name[256]` gives a
0x128-byte local block and VC6 aligns it to 8, leaving 4 bytes of padding at
the bottom and shifting every local by +4 (87.11% despite identical
instructions). The original buffer is `char name[MAX_PATH]` (260 bytes), which
fills the 0x12C frame exactly and reproduces every offset and all 15 rows at
100.00%. `memcpy(name, frame->name, 3); name[2] = 0;` compiles to the
reference's `word + byte` copy followed by the dead-store-style zero at byte 2
and the inlined `strcmp` (`repe cmpsb` with length 3).

## Residues

None functional: `reccmp` reports all 15 module bodies and all three vtables
at 100.00%, `datacmp` 0 issues, `verexp` empty, Rich `COMPILER-MATCH`, audit
clean.

Diagnostics outside acceptance:

1. **Folded Entity stub order.** Reference places the Entity
   `ProcessMessage` stub body (`xor eax,eax; ret 4`) at `0x10001070` and the
   Entity `Realize` stub (`xor eax,eax; ret 8`) at `0x10001080`. Reccmp matches
   by symbol name and all rows/vtables are 100; `.text` size is `0x4592` on
   both sides.
2. **Section tail / relocations.** All `.data` bytes up to `0xd20` match the
   reference; the reference `.data` has a 0x20 zero tail (`0xd40` vs `0xd20`)
   and its `g_eventData` sits 4 bytes later at `0x100077D4` (ours at
   `0x100077D0`); `datacmp` pairs by name and reports MATCH. `.reloc` is
   `0x566` against the reference `0x56c`. `.rdata` accepted size matches
   (`0x890`); the analysis image has the usual +0x20 debug directory.

## Missed-method audit

`blindspots --module Make_Light`: 123 procedures from the reference dump,
annotated 21 at start, 0 interior-only; `gap-unexplained: 0` (**0 with
non-padding bytes**); 0 strong structure-only starts; 1 outside-IDA start
(0 strong); Ghidra 103 same-start. `structure_audit --module Make_Light`:
no span in the module range `0x10001000..0x1000154f` (all module bodies are
walked instructions, no unexplained code/data span); the single global `code`
span is the CRT jump-table-sized body at `0x100052a1` (`0x10004e28` is the
one outside-IDA start, 0 strong). All 15 module bodies carry markers on their
real starts; the six `LIBRARY` markers map the CRT bodies the diff calls.

- All vectors use the original common `CVECTOR` (`COMMON_H/cvector.h`);
  `SetAllValues` takes float parameters with direct `x/y/z` stores and
  `SetValue` indexes `v[3]`.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `BASE.cpp`, `Make_Light.cpp`, `Make_Light.h`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-06: `MAKE_LIGHT::ProcessMessage` (`0x100012b0`, `0x10001358..0x10001373`) copies 3 bytes from `group->m_name` then stores 0 to `frameName[2]`; verified reference dead third-byte copy (still compares `"lm"` and reads `group->m_name[2]` separately); preserved as reference-boundary artifact (no UB; 4-byte `m_name` is readable).

## Style-rule audit (Make_Light)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-09).
- Scanner: `python tools\recon\style_rules_scan.py --module Make_Light --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=1 (r8 1) -> after candidate=0; fixed 1, retained documented exceptions 0. Final global scan candidate 413; Make_Light candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-7 | 0 | 0 | - | - |
| 8 magic/capacity | 1 | 1 | fixed 1 | `Make_Light.cpp:64` `memcpy(frameName, group->m_name, sizeof("lm"))` preserves the reference 3-byte copy and dead third byte (`notes/make_light.md:156,200`); no new bug (within 4-byte `m_name`) |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `Make_Light.h` unchanged and included only by Make_Light sources; only Make_Light rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x4592` bytes on both sides.
  - reccmp --nolib: 15/15 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.

## Original bug fixes (2027-01-02)

- #331: Constructor initializes services and all entries to -1 before any Init failure; destructor guards service/api pointers.
- #332: ProcessMessage skips null GetTrack results before dereferencing GeometryGroup.
- #333: ProcessMessage checks GetLight(RENDER_NODE*) before writing node fields.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
