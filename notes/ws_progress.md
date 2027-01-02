# WS_PROGRESS — first round record

Status: **closed** (2026-12-17). 16 module functions, all implemented,
Accuracy **100.00%**, Progress **100.00%** (effective sum 16.0000; raw sum
16.0000), Implemented 16/16. `datacmp` 3 variables (all MATCH), 0 issues;
`verexp` empty; both vtables 100; `.text` `0x5302` on both sides (the
reference's `.text` is `0x5302`); Rich set identical including counts
(`COMPILER-MATCH`). The target row carries `/Ow`, which closed `SetText`
(97.73 -> 100); `ProcessMessage` and `Init` are now raw 100.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 16/16 (effective sum 16.0000; raw sum 16.0000) |
| `datacmp --all` | 0 issues, 3 variables (`g_widget`, `g_height`, `__pRawDllMain`, all MATCH) |
| analysis vs accepted `.text` | `0x5302` both, equal to the reference's `.text` (`0x52e2` in the first round) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts (39 / 1 / 45 / 3 / **2** / 9 / 3) |

## Inventory

`python tools/recon/ref_inventory.py --target WS_PROGRESS`: 142 bodies, **16
module**, 126 library, **0 unknown**; export `0x10001050`. IDA 142 / Ghidra 124,
crosscheck ok.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | floor of a `RECT_F` (4 floats) | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001050 | `CreateEntity` (`new 0x1F4`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001080 | `Entity::Realize`, `ret 8`, returns 0 (folded) | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001090 | fill box, 6 faces (215 B) | `?BuildBox@WS_PROGRESS@@QAEXURECT_F@@PAUWS_BOX@@@Z` | 100 |
| 0x10001170 | `Entity::Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001180 | `Entity::ProcessMessage(unsigned long)` (`ret 4`, returns 0) | `?f2@Entity@@UAEKK@Z` | 100 |
| 0x10001190 | `Entity::ProcessMessage(dword,dword,dword)` (`ret 0Ch`) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x100011a0 | `Entity` scalar deleting destructor (32 B) | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100011c0 | `WS_PROGRESS` scalar deleting destructor (73 B) | `??_GWS_PROGRESS@@UAEPAXI@Z` | 100 |
| 0x10001210 | `Init` (316 B) | `?Init@WS_PROGRESS@@UAEHPAX@Z` | 100 |
| 0x10001350 | `Execute` (slot 3, 5-byte body) | `?Execute@WS_PROGRESS@@UAEJK@Z` | 100 |
| 0x10001360 | visible pass (613 B) | `?Draw@WS_PROGRESS@@QAEXXZ` | 100 |
| 0x100015d0 | slot 4 `Realize`: `if (m_ready) Draw(); return 0` | `?Realize@WS_PROGRESS@@UAEJKJ@Z` | 100 |
| 0x100015f0 | `SetText` (169 B) | `?SetText@WS_PROGRESS@@QAEXXZ` | 100 |
| 0x100016a0 | `ProcessMessage(unsigned char *)` (661 B) | `?ProcessMessage@WS_PROGRESS@@UAEJPAE@Z` | 100 |
| 0x10001940 | slot 5 `ProcessMessage(dword,dword,dword)` (`ret 0Ch`, returns 0) | `?ProcessMessage@WS_PROGRESS@@UAEJKKK@Z` | 100 |

Vtables at **0x10007098** (`WS_PROGRESS`, 9 slots) and **0x100070bc**
(`Entity`); both 100. Slot 0 of the derived table is the derived deleting
destructor, so the class overrides slots 1 (`Init`), 3 (`Execute`, a **separate
5-byte body**: it is an out-of-line definition, so `/OPT:ICF` does not fold it
into the shared `Entity` ret-4 body), 4 (`Realize`), 5
(`ProcessMessage(dword,dword,dword)`) and 6
(`ProcessMessage(unsigned char *)`). `Entity` supplies slot 1 (`mov eax,1`), 2, 3, 7 and 8.

## Contract facts

- **Two translation units.** Two module objects (`0x0b/8447` x2), and
  `RECT_F::Floor` is the first body in `.text` on its own, so the shared
  rectangle helper is built from `RECT_F.cpp`.
- **Object 0x1F4.** `+0x04` id, `+0x0C` visible, `+0x84` `VAPI*`, `+0x88`
  service (`api->0xEC(api->0xC8(2))`), `+0x8C` `-1`, `+0x90` `char[0x100]`
  caption, `+0x190` child `ws_editstring` handle, `+0x194` fill colour (`0xFF`
  default), `+0x198` direction (`-1`; `< 0` fills from the left edge), `+0x19C`
  progress fraction (`1.0f`), `+0x1A0`, `+0x1A4` ready flag, `+0x1A8` flags,
  `+0x1AC`/`+0x1B0` screen width/height (`api->0x74(&m_width)` writes both),
  `+0x1B4` texture, `+0x1B8` pixel rect, `+0x1C8` normalised fill rect,
  `+0x1D8` (`1`), `+0x1DC`/`+0x1E0` untouched, `+0x1E4` `m_notifyOwner` (`-1`),
  `+0x1E8`/`+0x1EC` untouched, `+0x1F0` user data. The `+0x10..+0x83` prefix
  uses the canonical entity base fields (`m_handle`..`pad_080`, with `m_owner`
  at `+0x50`); `m_visible` occupies `+0x0C` and the local `m_flags` stays at
  `+0x1A8`.
- `Init` reads `"toolbar\\white-zapolnenie.tf"` through service slot 0x18
  (`v06`) and creates `"ws_editstring"` through `api 0x8C` (`v35(name,0x40,0)`),
  then sends `0x385` with `"l"` and `0x2002` to the child.
- `BuildBox(RECT_F, WS_BOX*)` is a **member of the widget**, not of the box:
  the reference keeps `this` for the colour (`m_color | 0xFF000000`) and passes
  the faces by pointer (`ret 14h`). Face colour is `0`, back is the colour.
- `Draw` insets `m_rect` by 2.0f on all four sides, then moves the fill edge by
  `(1 - m_value) * width` (right edge when `m_direction >= 0`, left edge
  otherwise). Service slot 0x6C (`v27`) is set four times: `(0x0F,0)`,
  `(0x17,8)`, `(0x1B,0)`, then `0x1B,0` again after both `v12` face draws, and
  `(0x17,7)` at the end.
- The caption rectangle is `m_rect` with `left += width * 0.0027 + 4`,
  `top += height * 0.0027 + 4` when flag 2, `right -= 4`; its centre is
  `left += ((right - left) - textWidth) * 0.5`, and `v23`/`v17`/`v21` take
  `(rect, 0)`, `(0, text)`, `(0, &rect, text, 0)`.
- The caption buffer in `ProcessMessage` is **0x100 bytes but the code zeroes
  0x104** (`rep stosd` with `0x41`), exactly as the reference does; the frame
  stays 0x110 because the buffer is 0x100. Reading it as `char[0x104]` makes
  the frame 0x114 and costs the row.
- `ProcessMessage` switches on a **signed** value (`jg`, `-0x377` delta, not
  `ja`/`-0x378`): the expression is `switch ((long)msg.type)` and the flag case
  is **`0x385`** (the low cases are `0x0D`/`0x0E`/`0x385`, then `0x387`).
  Case bodies are emitted in this order: `0x385`, `0x0E`, `0x0D`, `0x387`,
  `0x38A`, `0x389`, `0x388`. `0x0D` reads the fraction (`m_value`) before
  copying the caption (`strcpy`); `0x0E` sets colour + direction; `0x385` sets
  flags and re-sends `0x385`; `0x387` stores the payload rect twice (normalised
  + scaled by width/height, top and bottom by the height), calls `SetText`, then
  floors the pixel rect and sets the ready flag. `0x389` forwards `(len, ptr)`
  directly; `0x388` uses the local buffer, `strlen`, and ORs flag 4. All cases
  `break` into the single final `return 0;` so VC6 shrink-wraps `push esi` /
  `push edi` after the null check; the `0x0D` statement order also makes the
  payload pointer take `esi` (`notes/ws_progress.md`).
- `SetText` only recomputes the fill rect when bit 0x80 is set: bottom =
  top + 12, plus `height * 0.0054 + 8` when bit 2, plus
  `2 * widget[0x1314] + 4` when bit 4 and the widget pointer is non-NULL. The
  bottom is divided by the screen height into the **fill rect's** bottom
  (`+0x1D0`) and the whole fill rect is sent as the `0x387` `"s"` payload.
- `g_widget` (`0x10008910`) is **read only** in this module (no `v13` call in
  `Init`), so the flag-4 branch can never run; `g_height` (`0x10008918`) is
  written once and never read. Both are `static` and need `GLOBAL` markers.
- `__pRawDllMain` is `0x10008e7c` (from `_DllMainCRTStartup`), not the value of
  a sibling module.

## Residues

None. `Init` is raw 100: the source order `unk_1D8 = 1;` → `g_height = ...;` →
the four zero/`-1` stores → `memset` → the texture call, with `unk_8C = -1`
assigned before the `CreateEntityDefault` call, reproduces the reference's
instruction sequence and scheduling exactly (the store lands between
`push "ws_editstring"` and the call).

## Next

Target closed at 100.00 / 100.00 on both effective and raw metrics.

ProcessMessage closed (2026-12-17): replacing the seven case-level `return 0;`
arms with `break;` plus the single final `return 0;` restores the reference's
shrink-wrapped `push esi` / `push edi` after the null check. Swapping the two
statements in the `0x0D` arm (read `m_value` before `strcpy`) flips the cursor
pointer allocation to `esi`, and the flag-dispatch case is `0x385` (the
reference byte is `sub eax,0x377`). All 211 instructions now match exactly.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: WS_PROGRESS: acc 100.00->99.94 (d=-0.06) rows=18->18 fc=16->16 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x100016a0 match WS_PROGRESS::ProcessMessage(unsigned char *):1.0000->WS_PROGRESS::ProcessMessage(unsigned char *):0.9905


## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **100.00%**, Progress **100.00%**, Implemented **16/16**; rows vs `baseline-batchG`: no score regression.
- `WS_PROGRESS::ProcessMessage` restored by typed cursor pointer forms; row matches baseline.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `WS_PROGRESS.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-03/UM-WIDGET-CAP: `ProcessMessage(SET_TEXT)` (`0x100016a0`, `0x100018b1..`) keeps `char text[0x100]` with `memset(text,0,0x104)` and `0x103` cap; reference verified; preserved and recorded as original stack overflow bug #56 in `docs/original-engine-bugs.md`. PROBE/pm.cpp is absent from the tree/105 targets.

## Style-rule audit (WS_PROGRESS)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-07).
- Scanner: `python tools\recon\style_rules_scan.py --module WS_PROGRESS --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=2 (r8 2) -> after candidate=1 (r8 1); fixed 1, retained documented exception 1. Final global scan candidate 413; WS_PROGRESS candidate 1.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-7 | 0 | 0 | - | - |
| 8 magic/capacity | 2 | 2 | fixed 1, exception 1 | `WS_PROGRESS.h:11` `WS_PROGRESS_TEXT_CAPACITY 256`; `:56` `m_text[...]` and `WS_PROGRESS.cpp:149,211` local buffers use it; `WS_PROGRESS.cpp:270` `memset(text,0,0x104)` preserved original bug #56 (`100016A0.asm` `0x100018b1..`) |

- Retained exceptions (documented in 8.59): `WS_PROGRESS.cpp:270` `memset(text, 0, 0x104)` original-engine bug #56 (`docs/original-engine-bugs.md`).
- Original-engine bug references: #56 preserved verbatim; GOG patches: none.
- Cross-module checks: `WS_PROGRESS.h` changed, included only by WS_PROGRESS.cpp; only WS_PROGRESS rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x5302` bytes on both sides.
  - reccmp --nolib: 16/16 implemented, Accuracy/Progress 100.00% (16/16 rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.


## Develop cleanup (2027-01-02)

- Bug #56 fixed: `ProcessMessage(SET_TEXT)` now uses bounded `CopyMessageText` from `COMMON_H/message_text.h`; positive lengths are clamped to `sizeof(text) - 1`, negative lengths become `0`, and the stack overrun is gone. Covered by `test/unit` and `test/integration` (real staged DLL).

## Original bug fixes (2027-01-02)

- #275: MSG_ENGINE_SET_PARAMETER text copy and Draw stack copy now use bounded copies with NUL termination into m_text[256]/text[256].
- #489: Added WS_PROGRESS constructor initializing m_api/m_service/m_child/m_texture/m_notifyOwner/m_text; destructor requires non-null m_api before deleting child.
