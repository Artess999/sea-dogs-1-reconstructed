# WS_EDITSTRING — first round record

Status: **IN PROGRESS** (2026-12-26). 16 module functions (including the five
folded Entity stubs) plus the two `RECT_F` helpers, all implemented, Accuracy
**99.907407%**, Progress **99.907407%**;
`datacmp` 0 issues (2 variables, matched); both vtables 100; `verexp` empty;
Rich set identical including counts (`COMPILER-MATCH`). The target row carries
`/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`, which clears `/O2`'s `/Gf` string
pooling so repeated literals stay separate as in the reference; `/Ow` closed
`Layout` (85.91 -> 100), storing `m_visible` before `GetScreenSize` closed
`Init`, and the separate literals closed `ProcessMessage` (99.39 -> 100).
Residue: `Realize` 0.9833.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.907407%**, Progress **99.907407%**, Implemented 18/18 |
| `datacmp --all` | 0 issues, 2 variables (`g_widget`, `g_rowHeight`, matched) |
| `verexp` | empty |
| `vtable` | 2 tables, both 100 |
| analysis `.text` | `0x59d2` (reference `0x59d2`; `Realize` is padded back to its original aligned end) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`; Rich identical including counts (41 / 1 / 45 / 3 / **2** / 9 / 7) |

The module imports `WINMM!timeGetTime` (the caret blink) — the first target
that needs `winmm.lib`, now in its `targets.json` row.

## Inventory and the IDA traps

`ref_inventory.py` reports 144 bodies, **8 module / 127 library / 9 unknown**;
export `0x10001090`. The classifier loses most of the module: the nine
`unknown` rows are real module bodies reachable through the vtables (including
IDA's 3-byte-late slot-5 start `0x10001f33`; the real start is `0x10001f30`).
The two **switch tables** (`0x10001ab8`/`0x10001ad0` and
`0x10001edc`/`0x10001f00`) are non-function data documented below. The real
function set is:

| ref address | body (report row) | catalogue symbol | row |
|---|---|---|---|
| 0x10001000 | `RECT_F::IsInside` | `?IsInside@RECT_F@@QAEKJJ@Z` | 100 |
| 0x10001040 | `RECT_F::Floor` | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001090 | `CreateEntity` (`new 0x1100`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x100010c0 | `Entity::Realize` (`xor eax,eax; ret 8`) | `?Realize@Entity@@UAEJKJ@Z` (ICF) | 100 |
| 0x100010d0 | `Entity::Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x100010e0 | `Entity::ProcessMessage(unsigned long)` (`xor eax,eax; ret 4`) | `?LoadState@Entity@@UAEKK@Z` | 100 |
| 0x100010f0 | `Entity::ProcessMessage(dword,dword,dword)` (`xor eax,eax; ret 0Ch`) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001100 | `Entity` scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001120 | `WS_EDITSTRING` scalar deleting destructor, releases `m_bg` | `??_GWS_EDITSTRING@@UAEPAXI@Z` | 100 |
| 0x10001170 | `Init` (344 B) | `?Init@WS_EDITSTRING@@UAEHPAX@Z` | 100 |
| 0x100012d0 | `Execute` (22 B, cursor) | `?Execute@WS_EDITSTRING@@UAEJK@Z` | 100 |
| 0x100012f0 | `Realize` (draw, 677 B) | `?Realize@WS_EDITSTRING@@UAEJKJ@Z` | 98.33 |
| 0x100015a0 | layout / clip (291 B) | `?Layout@WS_EDITSTRING@@QAEXXZ` | 100 |
| 0x100016d0 | `ProcessMessage(unsigned char *)` (997 B) | `?ProcessMessage@WS_EDITSTRING@@UAEJPAE@Z` | 100 |
| 0x10001ae0 | scroll clamp (213 B) | `?AdjustScroll@WS_EDITSTRING@@QAEXXZ` | 100 |
| 0x10001bc0 | insert one character (242 B) | `?InsertChar@WS_EDITSTRING@@QAEXK@Z` | 100 |
| 0x10001cc0 | keyboard handler (537 B) | `?KeyPress@WS_EDITSTRING@@QAEXK@Z` | 100 |
| 0x10001f30 | slot 5 mouse/keyboard `ProcessMessage(dword,dword,dword)` (207 B) | `?ProcessMessage@WS_EDITSTRING@@UAEJKKK@Z` | 100 |

Traps:

- **`0x10001ad0` is not a function**: it is the 15-byte byte-index table of
  `ProcessMessage`'s switch over types `0x38c..0x39a`, with its six-dword jump
  table at `0x10001ab8` (the 1-byte `unclassified` span at `0x10001acf` is that
  table's last byte).
- **`0x10001f00` is not a function** either: the 39-byte index table of
  `KeyPress`'s switch over keys `0x08..0x2e`, with its nine-dword jump table at
  `0x10001edc` (3 bytes of padding before it at `0x10001ed9`, and 3 before the
  ProcessMessage table at `0x10001ab5`).
- IDA starts slot 5 (`ProcessMessage(dword,dword,dword)`) at `0x10001f33`, three bytes late: the real entry is
  `0x10001f30` (`sub esp,8`; `lea eax,[esp]` is the second instruction).
- The derived vtable is at `0x100070a8` (nine slots) and the Entity base table
  at `0x100070cc` (`+0x24`). IDA splits them into a 5-entry and a 12-entry
  table by finding the first `0x100010e0` run; the raw .rdata shows the real
  boundary. The constants behind it are `0.00125`, `2.0`, `0.5`, `4.0`, `0.0`,
  `8.0` at `0x100070f0..0x10007104` — not vtable entries.

## The control

A single-line edit box, object **0x1100**, two translation units
(`RECT_F.cpp` carries `IsInside` and `Floor`; both are members the vertical
controls keep in `d_types.h` but this module defines out of line).

- The `+0x10..+0x27` and `+0x2C..+0x83` spans use the canonical entity base
  fields (`m_handle`..`unk_24`, then `m_type` at `+0x28`, then `pad_02C`..
  `pad_080` with `m_owner` at `+0x50`); `m_visible` occupies `+0x0C`. The
  later edit-focus flag and owner-message handle are `m_editActive` (+0x10A4)
  and `m_notifyHandle` (+0x10FC); the local `m_flags` stays at `+0x10B0`.
- `char m_text[0x1000]` at `+0x8c`; `m_scroll` (+0x108c) and `m_cursor`
  (+0x1090) index into it, `m_limit` (+0x109c) defaults to 0x1000 and is set by
  message `0x0D`. `AdjustScroll` slides `m_scroll` right until the text from
  the scroll position to the cursor measures narrower than the frame.
- `m_font` (+0x1094) defaults to **1**; `m_scale` (+0x10c4) is the font scale,
  0.0027 from `Init`, replaced by message `0x399`; `m_clip` (+0x10b4) and
  `m_rect` (+0x10e0) are the two rectangles, and `m_size[2]` (+0x10d4) the
  screen size from `vapi 0x74`.
- `Layout` recomputes `m_rect.bottom` from the font height and the flags
  (`0x80`, `2`, `4`) and `m_rect.right` from `vapi 0x44` (font measure, `v17`);
  then it publishes the normalised clip with a `0x387` command. Only
  `m_clip.bottom` and `m_clip.right` are written here — `layout/top` come from
  the engine's `0x387` payload.
- `Realize` draws the frame (`vapi 0x5c`, `v23`), the caption from `m_scroll`
  (`vapi 0x54`, `v21`), the frame again with `drawRect.right += 2.0f`, and
  then the caret as the string `"|"` measured from a copy of
  `m_text[m_scroll..m_cursor)`. A local `blink` is initialized from
  `m_caretOn`, updated with `(timeGetTime() % 500) > 250` under `if
  (m_editActive)`, copied back to `m_caretOn`, and guards the caret draw with
  `blink && m_editActive && m_inside`.
- `ProcessMessage` answers `0x0D`, `0x385`, `0x387`, `0x388`, `0x389`, `0x38A`,
  `0x38B`, `0x38C`, `0x390` (returns the buffer address), `0x398`, `0x399`
  (float scale, event `"f"`) and `0x39A`. `0x385` also stores
  `m_editActive = (flags >> 11) & 1`.
- slot 5 (`ProcessMessage(dword,dword,dword)`) takes the key/character from **wparam** (`KeyPress(wparam)`,
  `InsertChar(wparam)`), not lparam, and `0x201` stores
  `m_inside = m_rect.IsInside(pt.x, pt.y)`. `m_10c8` gates the mouse/keyboard
  path; `m_ready` gates everything.
- `KeyPress` switch: the emitted body order is delete, left, right, up/down,
  enter, home, end, backspace — declaring the cases in that order was needed
  to match (the index table stays sorted by key). Enter sends `0x393` with the
  text and length+1 to `m_notifyHandle`; the arrows strip the select-all flag and
  call `AdjustScroll`.
- `InsertChar` accepts `0x20..0x7E` and `0xC0..0xFF`, or only digits in input
  mode 2, and shifts the tail with an explicit byte loop when the caret is not
  at the end.

## Residues

1. **`Realize` 0.9833.** Frame (`0x218`), slots, statements and every
   instruction except four match the reference. The reference blink block is
   the un-nested pair `if (m_editActive) m_caretOn = ...;` followed by
   `if (m_caretOn && m_editActive && m_inside) ...`; with a plain member store that
   source compiles at 86.11 (the `cvt.i32(cmp.gt)` result is coloured `ecx`
   instead of `eax` and the caret block swaps `ecx`/`edx`/`eax`). Keeping the
   blink state in a named local (`long blink = m_caretOn;`, updated under
   `if (m_editActive)`, then `m_caretOn = blink;`, condition `blink && ...`)
   recovers the reference `eax` colouring for the blink and the whole caret
   block, raising it to 98.33. Only four rows differ: the compiler loads
   `blink` from `m_caretOn` before the branch and keeps it in `eax` across the
   join (`mov ecx,[m_editActive]; mov eax,[m_caretOn]; test ecx,ecx`) instead of
   reloading `m_caretOn` after the join (`mov eax,[m_editActive]; test eax,eax;
   je ...; ... mov eax,[m_caretOn]; test ...`). Compiler evidence:
   `c2/lower/lower_select_sbb.c` materialises the unsigned `> 250` comparison
   through `sbb`/`neg` and ties the result temp; giving that temp a second use
   changes the allocator's colouring enough to recover the reference colours.
   An idempotent duplicate store (`m_caretOn = blink; m_caretOn = blink;`)
   reaches 100.00% (the redundant store is removed after register allocation),
   but that is an artificial register-shaping statement, so the clean
   single-store local form is kept. Loading the local after the branch (or
   keeping a timestamp local) keeps the plain 86.11 colouring, and an explicit
   `else` branch for the local scores 98.06; neither recovers the reference
   reload and `eax` colouring together.

## Missed-method audit (2026-12-13)

`python tools\recon\blindspots.py --module WS_EDITSTRING`: `gap-unexplained: 0`,
`0 strong` in the outside-IDA count (3 weak: `0x10001ab8`, `0x10001edc`, a CRT
helper). The two former non-padding rows are documented non-function table gaps
(AUDIT-GAPS-P0) in the catalogue comment:

- `0x10001ab5..0x10001bc0`: 3 bytes `8d 49 00` padding at
  `0x10001ab5..0x10001ab8`; 6-dword jump table `jpt_100019B7`
  `0x10001ab8..0x10001ad0` (targets `0x100019fd`, `0x10001a14`,
  `0x100019be`, `0x10001a27`, `0x10001a78`, `0x10001aa6`; dispatch
  `0x100019b1`/`0x100019b7`); 15-byte byte-index table `sub_10001AD0`
  `0x10001ad0..0x10001adf`; one `0x90` at `0x10001adf`; annotated
  `AdjustScroll` body `0x10001ae0..0x10001bb5` (row 100%) and 11 bytes `0x90`
  padding to `0x10001bc0`.
- `0x10001ed9..0x10002010`: 3 bytes `8d 49 00` padding at
  `0x10001ed9..0x10001edc`; 9-dword jump table `jpt_10001CDD`
  `0x10001edc..0x10001f00` (targets `0x10001e55`, `0x10001dc1`,
  `0x10001e28`, `0x10001e07`, `0x10001d4b`, `0x10001db1`, `0x10001d75`,
  `0x10001ce4`, `0x10001ed3`; dispatch `0x10001cd7`/`0x10001cdd`); 39-byte
  byte-index table `sub_10001F00` `0x10001f00..0x10001f27`; 9 bytes `0x90`
  padding to `0x10001f30`; annotated `ProcessMessage(dword,dword,dword)` body
  `0x10001f30..0x10002002` (row 100%) and 14 bytes `0x90` padding to
  `0x10002010`.

`structure_audit.py` in the module range `0x10001000..0x10002010` finds only
the three table spans above (`0x10001ab5` padding 3, `0x10001acf` unclassified
1, `0x10001ed9` padding 3) and no strong structure-only start; no missing body.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: WS_EDITSTRING: acc 99.91->99.75 (d=-0.16) rows=20->20 fc=18->18 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x100016d0 match WS_EDITSTRING::ProcessMessage(unsigned char *):1.0000->WS_EDITSTRING::ProcessMessage(unsigned char *):0.9710


## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **99.91%**, Progress **99.91%**, Implemented **18/18**; rows vs `baseline-batchG`: no score regression.
- `WS_EDITSTRING::ProcessMessage` restored by keeping the `memcpy(&m_scale, cursor.PeekBytes(), sizeof(m_scale))` bit copy; row matches baseline.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `WS_EDITSTRING.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (WS_EDITSTRING)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-07).
- Scanner: `python tools\recon\style_rules_scan.py --module WS_EDITSTRING --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=2 (r8 2) -> after candidate=0; fixed 2, retained documented exceptions 0. Final global scan candidate 413; WS_EDITSTRING candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-7 | 0 | 0 | - | - |
| 8 magic/capacity | 2 | 2 | fixed 2 | `WS_EDITSTRING.h:11-12` `WS_EDITSTRING_SCREEN_SIZE_COMPONENT_COUNT 2`/`WS_EDITSTRING_TEXT_WIDTH_PADDING 18`; `:73` `m_size[...]`; `WS_EDITSTRING.cpp:170` uses padding (`100015A0.asm` `0x10001655 add eax, 12h`) |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `WS_EDITSTRING.h` changed, included only by WS_EDITSTRING.cpp; only WS_EDITSTRING rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x59d2` bytes on both sides.
  - reccmp --nolib: 18/18 implemented, Accuracy/Progress 99.907407% (baseline `WS_EDITSTRING::Realize` 98.33 residue unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.


## Develop cleanup (2027-01-02)

- Visible-text buffer uses `WS_EDITSTRING_VISIBLE_TEXT_CAPACITY` (512); `m_unused08` became `unk_08`; `WS_EDITSTRING` rebuilds clean.

## Original bug fixes (2027-01-02)

- #111: negative signed payload lengths are clamped to zero before all memcpy/strncpy paths; HMENU/VCHECK/VRADIO existing CopyMessageText/clamp paths verified with negative tests.
- #201: clamped visibleText copy length to [0, WS_EDITSTRING_VISIBLE_TEXT_CAPACITY-1] in Realize and AdjustScroll.
- #202: clamped SET_STRING length to m_text capacity (and negative to zero) before strncpy/terminator; SPIN now clamps negative forwarded length.
- #203: clamped m_limit above WS_EDITSTRING_TEXT_CAPACITY in SET_PARAMETER and enforced effective capacity in InsertChar.
- #204: verified Layout only reads g_widget under null checks, including flags bit 4; test initializes with GetFont(0)==NULL and lays out flags 0x84.
- #481: constructor initializes API/bg/widget fields, Init sets m_bg sentinel early, destructor guards m_api.
- #482: constructor and Init zero-initialize m_rect, m_clip and m_caretOn before Layout can publish them.
