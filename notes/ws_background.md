# WS_BACKGROUND — first round record

Status: **IN PROGRESS** (2026-12-23). 19 rows (18 module functions + the CRT
startup), all implemented, Accuracy **93.42%**, Progress **93.42%**; `datacmp`
0 issues (5 globals, raw compare); both vtables 100; Rich set identical
including counts (`COMPILER-MATCH`, two module objects like `WS_VMENU`).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **93.42%**, Progress **93.42%**, Implemented 19/19 |
| `datacmp --all` | 0 issues, 5 variables |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`; Rich identical including counts (39 / 1 / 45 / 3 / **2** / 9 / 3) |
| target flags | `/O2` plus `/Ow` (`tools/recon/targets.json` row `WS_BACKGROUND`) |

## Rows

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `RECT_F::Offset(dx, dy)` (41 B) | `?Offset@RECT_F@@QAEXMM@Z` | 100 |
| 0x10001030 | `RECT_F::Floor` (65 B) | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001080 | `CreateEntity` (`new 0xA18`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001100 | `ret 4` (folded) | `?LoadState@Entity@@UAEKK@Z` | 100 |
| 0x10001110 | `ret 8` (folded) | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001120 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001130 | `ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001140 | deleting `Delete` | `?Delete@Entity@@UAEKK@Z` | 100 |
| 0x10001160 | `Init` (656 B) | `?Init@WS_BACKGROUND@@UAEKPAX@Z` | 100 |
| 0x100013f0 | border pass (233 B) | `?DrawBorders@WS_BACKGROUND@@QAEXXZ` | 100 |
| 0x100014e0 | panel + text pass (436 B) | `?DrawFrame@WS_BACKGROUND@@QAEXXZ` | 100 |
| 0x100016a0 | slot 4, flag dispatch (65 B) | `?f4@WS_BACKGROUND@@UAEKKK@Z` | 100 |
| 0x100016f0 | `ProcessMessage` (547 B) | `?ProcessMessage@WS_BACKGROUND@@UAEKPAE@Z` | 100 |
| 0x10001960 | face expansion (125 B) | `?Faces@WS_BACKGROUND@@QAEXKM@Z` | 100 |
| 0x100019e0 | quad init (483 B) | `?QuadInit@WS_BACKGROUND@@QAEXXZ` | 39.13 |
| 0x10001bf0 | band layout (1120 B) | `?QuadBand@WS_BACKGROUND@@QAEXXZ` | 35.92 |
| 0x10002070 | quad pass (387 B) | `?DrawQuads@WS_BACKGROUND@@QAEXXZ` | 100 |
| 0x10002200 | `ret 0Ch` (slot 5) | `?f5@WS_BACKGROUND@@UAEKKKK@Z` | 100 |
| 0x10002400 | `__DllMainCRTStartup@12` | (CRT, auto-matched) | 100 |

`0x10001944` (28 B) is **not** a function: it is the 22-byte switch index table
of `ProcessMessage` (`0 1 2 3 4 5 11 6 11 …`), followed by the jump table at
0x10001914. Same IDA trap as `WS_VMENU`'s slot 5, but here the inventory only
reports it as one `unknown` body.

## Shared declarations vs reference implementations

`WS_BACKGROUND` class layout/vtable is shared with `XWINDOWS` via
`COMMON_H/ws_background_types.h` (`WS_BACKGROUND_QUAD` is the 0x20-byte quad used directly by both modules). The bodies remain per-module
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
marked LIBRARY row that is perfect is no longer listed). The `--nolib` total only
moves in `WS_BACKGROUND`, because its startup is auto-matched (no marker) and
therefore counts: 90.25 -> 90.39 (and 90.58 after the band pass).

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
| +0x3FC | `WS_BACKGROUND_QUAD m_quad[48]` (0x600) |
| +0x9FC | `float m_k` (0.0027) |
| +0xA00 | `m_textOn` |
| +0xA04 | `m_flags` |
| +0xA08 | `m_altTexture` |
| +0xA0C | `m_current` (-1 in `CreateEntity`) |
| +0xA10 | `m_enabled` (1 in `CreateEntity`) |
| +0xA14 | `m_widget` (`v13(0)`) |

`WS_FACE` is `{x, y, u, v, color, back, a, b}`: the colour loop writes u at
+0x08 and v at +0x0C, `QuadBand` writes x/y at +0x00/+0x04, `Faces` writes a/b at
+0x18/+0x1C. `WS_BACKGROUND_QUAD` has the same first six fields and two more corner floats
at +0x18/+0x1C.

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
- **`f4` dispatches on three flag bits**: 1 -> border pass, 4 -> panel pass,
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

1. **`QuadBand` 0.3592** — the face pass and the band values are ported (schedule left, the band loop
   is still a guess. Recovered from the reference's FP stack:
   `H = (float)(m_widget ? *(long *)(m_widget + 0x1314) * 2 : 0)` (one `fild`,
   kept in st through the second box), `W = (float)m_width * m_k` (one `fild` +
   `fmul`, kept in st through the third box). The three boxes are
   box1 = the area corners, box2 = the area with `y = H + top` on faces 1/4/5,
   box3 = inset by `W/2` with `y` alternating `(H + top) - W` and `H + top`
   (faces 2/3 share the low edge, 1/4 the high one). The loop per band builds a
   `RECT_F` out of `0`, `(float)m_width * m_k`, `floor(right-left)` and
   `floor(bottom-top)`, offsets it by a mix of constants (0, 0.25, 0.75) and
   area coordinates, then writes the six quads' corner pairs; the reference
   stores one of them from the FP stack, so the same value is written twice.
   The remaining gap is the exact per-case values and the scheduling.
2. **`QuadInit` 0.3913** — the structure is right (zero 0x600, 48 quads with
   `color/back/v/u`, then 8 bands with a switch on the offset and six corner
   pairs) but the rect/switch scheduling still differs; reference wastes no
   space between the band switch and the shared `Offset` call. Tried and
   **rejected twice**: initialising the four rectangle fields inside every case
   (which is where the reference's stores sit) scores *worse*, 0.3125, with the
   `RECT_F` declared inside the loop and also with it declared outside (the
   initialiser-before-switch form keeps 0.3966), because
   the initialiser then stops being loop-invariant for the scheduler. The
   per-case stores in the reference are tail-merged copies of one initialiser,
   not eight source assignments.

## Init closure (2026-12-23)

`WS_BACKGROUND::Init` (0x10001160, 656 B) is raw 100.00. The source now uses
`memset(&m_area, 0, sizeof(m_area))` (which VC6 inlines as the reference's
`lea ecx,[esi+0xA0]; xor eax,eax; mov [ecx]...` four-dword clear),
`m_widget = (WIDGET_OBJECT *)m_api->GetFont(m_font)` (the reference pushes the
`LoadFont` result `eax` into `[edx+0x34]`, not 0; the pseudocode also passes
`v22`/m_font), and the module row carries `/Ow` (`tools/recon/targets.json`).
`/Ow` removes the store/load alias edge that kept the texture-call setup after
the face stores; the reference hoists `m_service`, the `SERVICE` vtable and the
first texture path ahead of them. With `/Ow` every other 100% row in the module
stays 100%; `QuadInit` stays 39.13, `QuadBand` moves 36.67 -> 35.92.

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

The canonical signature is `?ProcessMessage@WS_BACKGROUND@@UAEKPAE@Z`
(`unsigned char *`, queued as `WS_BACKGROUND::ProcessMessage(unsigned char *)`);
the reference has no signature string for this module. `datacmp` remains 0
issues, and the method left the queue after refresh (`reccmp --nolib`:
Implemented 19/19, Accuracy 93.42%, Progress 93.42%).

## Audit round (2026-12-13): residues are shape, not missing work

Compared the instruction multiset of every row (normalised `reccmp --dump`
output) and the member-store sets:

| row | ref / ours instructions | unmatched | verdict |
|---|---|---|---|
| `DrawFrame` | 127 / 127 | 0 / 0 | pure ordering |
| `QuadBand` | 274 / 249 | all 22 `[esi+off]` member stores present, same offsets and counts | scheduling/register |
| `QuadInit` | 135 / 95 | 52 / 12 (the per-case rect rebuild, `0x3966`) | shape, reachable but not matched |
| `Init` | 150 / 150 | 0 / 0 | exact (closed 2026-12-23) |
| `ProcessMessage` | 227 / 228 | 6 / 7 (head-copy base register) | register/order |
| `Faces` | 24 / 22 | 3 / 1 (reference keeps `h` in an `[esp+8]` temp and reloads it for the second store) | scheduling |

`QuadBand` also carries one **extra** `_floor` call (7 vs 6) and more FP
traffic (`fild` 11/8, `fld` 13/8, `fsub` 10/4): the reference hoists
`floor(right-left)` and `floor(bottom-top)` out of the band switch, ours repeats
them in cases 2/3 and 0/1.

Shapes tried this round and **rejected by the score** (all reverted):
- `QuadInit`, rect initialiser inside every case, with and without the
  pre-switch initialiser: 0.3154 / 0.3154 (the compiler emits immediates where
  the reference stores the two `0.25` values from `ebx`/`edi`).
- `QuadInit`, `RECT_F rect = base;` template copy per band: 0.3125.
- `QuadBand`, `w`/`h` floor results hoisted before the band switch: 0.3158.
The reference's per-case rect stores are tail-merged copies of one initialiser
with the `quarter` constant living in a stack slot and two registers; that shape
was not reached from C++ this round.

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
