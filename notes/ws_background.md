# WS_BACKGROUND — first round record

Status: **IN PROGRESS** (2026-12-25). 18 rows (18 module functions; the CRT
startup `0x10002400` is an explicit `LIBRARY` row excluded by `--nolib`),
all implemented, Accuracy **97.514620%**, Progress **97.514620%**;
`datacmp` 0 issues (5 globals, raw compare); both vtables 100; Rich set
identical including counts (`COMPILER-MATCH`, two module objects like
`WS_VMENU`).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **97.514620%**, Progress **97.514620%**, Implemented 18/18 |
| `datacmp --all` | 0 issues, 5 variables |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`; Rich identical including counts (39 / 1 / 45 / 3 / **2** / 9 / 3) |
| target flags | `/O2` plus `/Ow` (`tools/recon/targets.json` row `WS_BACKGROUND`) |

## Rows

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `RECT_F::Offset(dx, dy)` (41 B) | `?Offset@RECT_F@@QAEXMM@Z` | 100 |
| 0x10001030 | `RECT_F::Floor` (65 B) | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001080 | `CreateEntity` (`new 0xA18`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001100 | `Entity::ProcessMessage(unsigned long)`, `ret 4` (folded) | `?f2@Entity@@UAEKK@Z` | 100 |
| 0x10001110 | `Entity::Realize`, `ret 8` (folded) | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001120 | `Entity::Init`, `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001130 | `Entity::ProcessMessage(dword,dword,dword)`, `ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001140 | `Entity::scalar deleting destructor` (folded) | `??_GWS_BACKGROUND@@UAEPAXI@Z` | 100 |
| 0x10001160 | `Init` (656 B) | `?Init@WS_BACKGROUND@@UAEHPAX@Z` | 100 |
| 0x100013f0 | border pass (233 B) | `?DrawBorders@WS_BACKGROUND@@QAEXXZ` | 100 |
| 0x100014e0 | panel + text pass (436 B) | `?DrawFrame@WS_BACKGROUND@@QAEXXZ` | 100 |
| 0x100016a0 | slot 4, flag dispatch (65 B) | `?Realize@WS_BACKGROUND@@UAEJKJ@Z` | 100 |
| 0x100016f0 | `ProcessMessage` (547 B) | `?ProcessMessage@WS_BACKGROUND@@UAEJPAE@Z` | 100 |
| 0x10001960 | face expansion (125 B) | `?Faces@WS_BACKGROUND@@QAEXKM@Z` | 100 |
| 0x100019e0 | quad init (483 B) | `?QuadInit@WS_BACKGROUND@@QAEXXZ` | 100 |
| 0x10001bf0 | band layout (1120 B) | `?QuadBand@WS_BACKGROUND@@QAEXXZ` | 55.26 |
| 0x10002070 | quad pass (387 B) | `?DrawQuads@WS_BACKGROUND@@QAEXXZ` | 100 |
| 0x10002200 | `ProcessMessage(dword,dword,dword)` (slot 5) | `?ProcessMessage@WS_BACKGROUND@@UAEJKKK@Z` | 100 |
| 0x10002400 | `__DllMainCRTStartup@12` | (CRT, `LIBRARY`, excluded by `--nolib`) | 100 (full report) |

`0x10001944` (28 B) is **not** a function: it is the 22-byte switch index table
of `ProcessMessage` (`0 1 2 3 4 5 11 6 11 …`), followed by the jump table at
0x10001914. Same IDA trap as `WS_VMENU`'s slot 5, but here the inventory only
reports it as one `unknown` body.

## Shared declarations vs reference implementations

`WS_BACKGROUND` class layout/vtable is shared with `XWINDOWS` via
`COMMON_H/ws_background_types.h` (`TEXTURED_FACE` is the 0x20-byte quad used directly by both modules). The bodies remain per-module
because the reference binaries differ: this module handles 11 message cases
(0x385..0x39A, including 0x389/0x399/0x39A) and loads `fonts\_font12h.tf` via
v16; XWINDOWS handles only 0x385..0x398 (8 cases) and has no font load. The
WS_HMENU `WS_BOX` is a different 0xC0 six-face box with `Setup`.

## `__DllMainCRTStartup@12` and the `__pRawDllMain` marker

The startup body was at 97.26% with the only difference being
`mov eax, [<OFFSET>]` against `mov eax, [__pRawDllMain]`: the GLOBAL marker had
been copied from `WS_VCHECK`/`WS_VRADIO`, where this module-level pointer really
is at **0x10008edc**. In `WS_BACKGROUND` the reference reads **0x10008e7c**, and
in `WS_VMENU` **0x10008e5c** — each module's `.data` block sits at its own
offset, so the address has to be read from the reference per module:

| module | `__pRawDllMain` | `cmp [x], 0` operand |
|---|---|---|
| `WS_BACKGROUND` | 0x10008e7c | 0x1000893c |
| `WS_VMENU` | 0x10008e5c | 0x10008910 |
| `WS_VCHECK` / `WS_VRADIO` | 0x10008edc | 0x10008990 |

With the address right the row is 1.0000 in all four modules (`reccmp --verbose`
prints `OK!` for the startup in `WS_VMENU`, `WS_VCHECK` and `WS_VRADIO`, where a
marked LIBRARY row that is perfect is no longer listed). `WS_BACKGROUND` now
marks `0x10002400` as `// LIBRARY: WS_BACKGROUND 0x10002400 SYMBOL` /
`__DllMainCRTStartup@12`, so it is also a `LIBRARY` row excluded from
`--nolib`; `function_count` is 18.

## Object (0xA18)

| offset | field |
|---|---|
| +0x004 | `m_id` |
| +0x00C | `m_visible` (1 in `Init`) |
| +0x01C | `m_level` (message 0x38A; -1 in `Init`) |
| +0x084 | `m_api` |
| +0x088 | `m_service` (`v59(v50(2))`) |
| +0x08C | `long m_width`, +0x090 `long m_height` (`v29`) |
| +0x094/+0x098/+0x09C | textures `sle\tan105.tf`, `cloud843.tf`, `gold429.tf` |
| +0x0A0 | `RECT_F m_area` |
| +0x0B0/+0x170/+0x230 | three `WS_FACE[6]` boxes (0xC0 each) |
| +0x2F0 | `m_font` (`fonts\_font12h.tf` + `fonts\_font12.tff`) |
| +0x2F4 | `char m_text[0x104]` |
| +0x3F8 | `m_border` (`sle\border.tf`) |
| +0x3FC | `TEXTURED_FACE m_quad[48]` (0x600) |
| +0x9FC | `float m_k` (0.0027) |
| +0xA00 | `m_textOn` |
| +0xA04 | `m_flags` |
| +0xA08 | `m_altTexture` |
| +0xA0C | `m_current` (-1 in `CreateEntity`) |
| +0xA10 | `m_enabled` (1 in `CreateEntity`) |
| +0xA14 | `m_widget` (`v13(0)`) |

`TEXTURED_FACE` is `{x, y, u, v, color, back, a, b}`: the colour loop writes u at
+0x08 and v at +0x0C, `QuadBand` writes x/y at +0x00/+0x04, `Faces` writes a/b at
+0x18/+0x1C, and the band quads use the same canonical type with `.a`/`.b` for
+0x18/+0x1C (formerly `x2`/`y2`).

## What the module adds over the V-family

- **Two zero passes.** `CreateEntity` zeroes `m_area` (4 dwords), `m_face`,
  `m_face2` and `m_text`; `Init` zeroes `m_area`, `m_face` *and* `m_face2`
  again. Dropping the second pair cost 19 points of `Init` (0.6027 -> 0.7960).
- **One loop fills all three boxes**: per iteration `face[i]`, `face2[i]`,
  `face3[i]` each get `{color, back, v, u}` in that emission order.
- **The texture choice in `DrawFrame` is an if/else**, not a ternary into a
  local: the reference branches once and issues both `v12` calls per side, and a
  `dword tex` local grows the frame from 0x18 to 0x1C and costs 14 points
  (0.7154 -> 0.8583).
- **`ProcessMessage` answers ten types** in the range 0x385..0x39A: 0x385
  (flags), 0x386 (area + band layout), 0x387 (area scaled by the screen + band
  layout), 0x388 (text, sets `m_textOn`), 0x389 (texture path from the argument
  string), 0x38A (`m_level`), 0x38C (`m_font` = `arg[1]`), 0x397
  (`m_altTexture` = `*arg != 0`), 0x398 (`m_enabled`), 0x399 (`m_k`), 0x39A
  (border path). Emission order is 0x398, 0x397, 0x385, 0x386, 0x399, 0x387,
  0x388, 0x389, 0x39A, 0x38A, 0x38C.
- **`Realize` dispatches on three flag bits**: 1 -> border pass, 4 -> panel pass,
  2 -> quad pass, all only when `m_enabled`.


   The band values are now exact. With `M = (float)m_width * m_k`,
   `fw = floor(right-left)` and `fh = floor(bottom-top)` the eight bands are the
   four edge combinations of `{left, right-M} x {top, bottom-M}`:

   | band | rect `{left, right, bottom, top}` | `Offset` |
   |---|---|---|
   | 0 | `{0, M, fh, 0}` | `(left, top)` |
   | 1 | `{0, M, fh, 0}` | `(floor(right-M), top)` |
   | 2 | `{0, fw, M, 0}` | `(left, top)` |
   | 3 | `{0, fw, M, 0}` | `(left, floor(bottom-M))` |
   | 4 | `{0, M, M, 0}` | `(left, top)` |
   | 5 | `{0, M, M, 0}` | `(floor(right-M), top)` |
   | 6 | `{0, M, M, 0}` | `(floor(right-M), floor(bottom-M))` |
   | 7 | `{0, M, M, 0}` | `(left, floor(bottom-M))` |

   The case order in the source is 2, 3, 0, 1, 4, 7, 5, 6 - the same order as
   `QuadInit`'s switch. What remains in `QuadBand` is the instruction schedule:
   the reference interleaves the three boxes' stores with the `fild`/`fadd` and
   keeps a 0x48 frame for the `floor()` doubles, ours emits the stores statement
   by statement in a 0x18 frame.

## Residues

1. **`QuadBand` 0.5526** — functional body and all band values are present;
   remaining diff is VC6 register allocation / stack-slot scheduling. Best
   source shape (2026-12-27): `float band_w = (float)m_width * m_k;` declared
   before `Faces(0, 0)`; `long h2 = 0; if (m_widget) h2 = ...;` placed after
   the `m_face` corner stores; `float band_fw = floor(right-left);` and
   `float band_fh = floor(bottom-top);` stay after the `m_face3` stores;
   cases 0-3 use `band_w`, cases 4-7 use inline `(float)m_width * m_k` for the
   `bandRect.right`/`bandRect.bottom` corner fields (the reference recomputes width*k after
   the `floor(bottom-top)` call, W1 vs W2), and the quad stores are grouped like
   `QuadInit` (`a`/`b` three x, three y, three x, three y). Tried and
   rejected by score: single `band_w` everywhere (47.37), all-inline width
   (44.36), separate four `band_w`/`band_h`/`band_w2`/`band_h2` locals
   (46.55, matches the two-slot W stores but loses the loop register coloring),
   unchained vs chained corner assignment (54.14 vs 53.83), ungrouped tail
   (53.20), emission-order tail (53.93), explicit `double` floor-argument
   locals (49.26; emits a qword frame store the reference does not). The
   reference additionally emits dead
   zero stores to its W/fw/fh stack slots and keeps `band` in `ebx`,
   `band_fw` in `ebp` and the zero constant in `edi`; all tries still allocate
   the loop index to `edi` in a 0x20 frame instead of the reference 0x48 frame.
   This is the remaining register-coloring/scheduling residue, not missing
   logic.
2. **`QuadInit` closed** (2026-12-25) — 0.3913 -> 1.0000. The WS_BACKGROUND
   reference body is byte-identical to the XWINDOWS copy, so the XWINDOWS
   source shape closes it too: `RECT_F base` zeroed through
   `memset(&base, 0, sizeof(base))`, `base.right`/`base.bottom` set to `0.25f`,
   per-case `rect = base` copies, and the 12 tail stores grouped as three `a`,
   three `b`, three `a`, three `b` fields (0x18/0x1C corners).

## Init closure (2026-12-23)

`WS_BACKGROUND::Init` (0x10001160, 656 B) is raw 100.00. The source now uses
`memset(&m_area, 0, sizeof(m_area))` (which VC6 inlines as the reference's
`lea ecx,[esi+0xA0]; xor eax,eax; mov [ecx]...` four-dword clear),
`m_widget = (ENGINE_FONT_DATA *)m_api->GetFont(m_font)` (the reference pushes the
`LoadFont` result `eax` into `[edx+0x34]`, not 0; the pseudocode also passes
`v22`/m_font), and the module row carries `/Ow` (`tools/recon/targets.json`).
`/Ow` removes the store/load alias edge that kept the texture-call setup after
the face stores; the reference hoists `m_service`, the `SERVICE` vtable and the
first texture path ahead of them. With `/Ow` every other 100% row in the module
stays 100%; `QuadBand` moves 36.67 -> 35.92.

## Faces closure (2026-12-22)

`WS_BACKGROUND::Faces` (0x10001960, 125 B) is raw 100.00%. The reference
signature takes the height in the second stack slot as a `float` parameter
(`?Faces@WS_BACKGROUND@@QAEXKM@Z`, `void Faces(dword a, float b)`): assigning
the scaled `m_area` height to `b` makes VC6 place the temporary at the incoming
`arg_4` slot (`fst [esp+8]`, integer reload for `m_face[5].b`) without a frame,
exactly like the reference. The value stores are written in face order (1b, 2a,
3a, 4b, 5a, 5b); VC6 schedules them into the reference's interleaved order.
The shared `COMMON_H/ws_background_types.h` declaration is updated to match.
`DrawFrame` is 100% after assigning `rect.top` before `rect.right`/`rect.bottom`
(the XWINDOWS shape).

## ProcessMessage closure (2026-12-22)

`WS_BACKGROUND::ProcessMessage(unsigned char *)` (0x100016f0, 547 B) is raw
100.00% (exact instructions and jump table). Two source-shape fixes closed the
last diff:

- Making every switch arm `break;` into the single final `return 0;` is what
  lets VC6 shrink-wrap the `push esi`/`push edi` saves past the NULL check
  (same mechanism as `notes/ws_hmenu.md` and `notes/ws_progress.md`). Case-level
  `return 0;` kept the saves in the prologue and left pops on the early return.
- Declaring `MESSAGE_HEAD msg = ((MESSAGE_CURSOR *)pData)->head;` before the
  cursor pointer restores the reference head-copy order and `mov edx,eax` base
  copy; the texture/border length tests stay signed `(long)*cursor.words > 0`.

The canonical signature is `?ProcessMessage@WS_BACKGROUND@@UAEJPAE@Z`
(`unsigned char *`, queued as `WS_BACKGROUND::ProcessMessage(unsigned char *)`);
the reference has no signature string for this module. `datacmp` remains 0
issues, and the method left the queue after refresh (historical pre-marker
value at that round: Implemented 19/19, Accuracy 96.63%, Progress 96.63%;
current report: 18/18, 97.514620%).

## Audit round (2026-12-13): residues are shape, not missing work

Compared the instruction multiset of every row (normalised `reccmp --dump`
output) and the member-store sets:

| row | ref / ours instructions | unmatched | verdict |
|---|---|---|---|
| `DrawFrame` | 127 / 127 | 0 / 0 | pure ordering |
| `QuadBand` | 274 / 250 | all 22 `[esi+off]` member stores present, same offsets and counts | scheduling/register |
| `QuadInit` | 135 / 135 | 0 / 0 | exact (closed 2026-12-25) |
| `Init` | 150 / 150 | 0 / 0 | exact (closed 2026-12-23) |
| `ProcessMessage` | 227 / 228 | 6 / 7 (head-copy base register) | register/order |
| `Faces` | 24 / 22 | 3 / 1 (reference keeps `h` in an `[esp+8]` temp and reloads it for the second store) | scheduling |

`QuadBand` also carries one **extra** `_floor` call (7 vs 6) and more FP
traffic (`fild` 11/8, `fld` 13/8, `fsub` 10/4): the reference hoists
`floor(right-left)` and `floor(bottom-top)` out of the band switch, ours repeats
them in cases 2/3 and 0/1.

Shapes tried this round and **rejected by the score** (all reverted):
- `QuadBand`, `w`/`h` floor results hoisted before the band switch: 0.3158.
`QuadInit` closes with the exact XWINDOWS source shape (see Residues).

## Missed-method audit (2026-12-13)

`python tools\recon\blindspots.py --module WS_BACKGROUND`: `gap-unexplained: 0`,
`documented-unannotated: 1` (`0x10001944`, the 22-byte index table), `0 strong`
in the outside-IDA count. The coverage gap IDA leaves in the module
(`0x10001913..0x10001944`) is documented by address in
`reccmp/annotations/WS_BACKGROUND.cpp`.

`python tools\recon\structure_audit.py --module WS_BACKGROUND` in the module
range `0x10001000..0x10002210`: one `unclassified` span (`0x1000193b`, 1 B).
It is the high byte of the 10th pointer of the `ProcessMessage` jump table: the
table starts at `0x10001914`, the 12 dwords run to `0x10001944`, and the byte
belongs to the entry `0x100017ca` (`ca 17 00 10` at `0x10001938..0x1000193b`).
`structure_only_strong` in range: none; the `exact` starts are the table's
labels and mid-function branch targets. Not a missed method.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `WS_BACKGROUND.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.


## P5 named constants

- Touched files: `WS_BACKGROUND.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (WS_BACKGROUND)

- Tree state: branch `main`, HEAD `d16d90a1`; unstaged batch S-1 edits (SM-01).
- Scanner: `python tools\recon\style_rules_scan.py --module WS_BACKGROUND --include-exempt --json %TEMP%\opencode\style-audit-after-s1.json`
- Summary: before candidate=10 (r6 10) -> after candidate=0; fixed 10, retained 0. Final global scan candidate 549; WS_BACKGROUND candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5, 7-8 | 0 | 0 | - | - |
| 6 names | 10 | 10 | fixed 10 | `WS_BACKGROUND/WS_BACKGROUND.cpp:311-325` `w` -> `areaWidth`; `:422-451` `h2` -> `fontSpan`; `:540-578` DrawQuads locals -> same semantic render-state names as §8.26 (`zFuncStatus/zFuncValue`, `alphaResult/alphaSavedValue`, `textureAddressStatus/textureAddressSaved`, `minFilterResult/minFilterState`, `textureMagStateResult/magOldValue`; C1XX buckets preserved); §8.27 |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `WS_BACKGROUND.h`/`ws_background_types.h` unchanged; `WS_BACKGROUND.h` included only by WS_BACKGROUND sources; only WS_BACKGROUND rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x5bd2` bytes on both sides.
  - reccmp --nolib: 18/18 implemented, Accuracy/Progress 97.514620% (`0x10002400` is an explicit `LIBRARY` row excluded; `WS_BACKGROUND::QuadBand` 55.26% residue unchanged); canonical JSON regenerated.
  - datacmp: 5 variables / 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing QuadBand residue unchanged; no open questions.


## Develop cleanup (2027-01-02)

- Screen-size pair uses `WS_BACKGROUND_SCREEN_SIZE_COMPONENT_COUNT`; `WS_BACKGROUND` rebuilds clean.

## Original bug fixes (2027-01-02)

- #111: negative signed payload lengths are clamped to zero before all memcpy/strncpy paths; HMENU/VCHECK/VRADIO existing CopyMessageText/clamp paths verified with negative tests.
- #479: added standalone constructor (via existing header guard) and Init reset initializing m_flags and all widget fields.
