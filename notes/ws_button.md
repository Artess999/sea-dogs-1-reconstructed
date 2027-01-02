# WS_BUTTON — first round record

Status: **CLOSED** (first pass 2026-12-14; `Execute`, `Realize`,
`ProcessMessage(dword,dword,dword)` and `ProcessMessage(unsigned char *)`
closed 2026-12-18). 15 rows (all module functions; the CRT startup
`0x10001d06` is an explicit `LIBRARY` row excluded by `--nolib`);
Accuracy **100.00%**, Progress **100.00%**, Implemented 15/15; `datacmp` 3 variables /
0 issues, `verexp` empty, both vtables 100, audits clean. All fifteen module
rows are raw 100 (`Init` closed 2026-12-26). The target row
carries `/Ow`; it raised Accuracy 97.70 -> 97.99 before the named-row closure
passes. `Realize` (slot 4, called `f4` in earlier rounds) closed by restoring
the reference helper as a free `__fastcall SetBox(RECT_F rect, WS_BOX * box)`
(rectangle argument first, box pointer second),
`ProcessMessage(dword,dword,dword)` (slot 5, called `f5` earlier) closed by
routing the `0x200` hover state through a local
assignment before storing `m_state`, and `ProcessMessage(unsigned char *)`
closed by restoring the shared `done:` exit and the reference declaration order.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 15/15 (all rows raw 100; `0x10001d06` is a `LIBRARY` row excluded by `--nolib`) |
| toolchain | reference has **two** module objects (0x0b/8447) and **5** LNK 5.12 entries (0x13/8034) against 3 in the other WS modules; fingerprint SP3 |

## Inventory

123 bodies: **15 module / 108 library / 0 unknown**. Export 0x10001040.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `RECT_F::IsInside(long, long)` (62 B) | `?IsInside@RECT_F@@QAEKJJ@Z` | 100 |
| 0x10001040 | `CreateEntity` (`new 0x10F4`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001070 | `SetBox(RECT_F, WS_BOX *)` (207 B) | `?SetBox@@YIXURECT_F@@PAUWS_BOX@@@Z` | 100 |
| 0x10001140 | `Entity::Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001150 | `Entity::ProcessMessage(unsigned long)` (`ret 4`, folded) | `?f2@Entity@@UAEKK@Z` | 100 |
| 0x10001160 | `Entity::Realize` (`ret 8`, folded) | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001170 | `Entity::ProcessMessage(dword,dword,dword)` (`ret 0Ch`, folded) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001180 | `Entity` scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100011a0 | `WS_BUTTON` scalar deleting destructor (73 B) | `??_EWS_BUTTON@@UAEPAXI@Z` | 100 |
| 0x100011f0 | `Init` (318 B) | `?Init@WS_BUTTON@@UAEHPAX@Z` | 100 |
| 0x10001330 | `Execute` (191 B) | `?Execute@WS_BUTTON@@UAEJK@Z` | 100 |
| 0x100013f0 | slot 4, draw pass (503 B) | `?Realize@WS_BUTTON@@UAEJKJ@Z` | 100 |
| 0x100015f0 | `SetText` (291 B) | `?SetText@WS_BUTTON@@QAEXXZ` | 100 |
| 0x10001720 | `ProcessMessage(unsigned char *)` (503 B) | `?ProcessMessage@WS_BUTTON@@UAEJPAE@Z` | 100 |
| 0x10001940 | slot 5, mouse (383 B) | `?ProcessMessage@WS_BUTTON@@UAEJKKK@Z` | 100 |

Vtable at **0x100060a0** (Entity's at 0x100060c4): slot 0 = the deleting
destructor (0x100011a0), 1 = `Init`, 2/7 = the folded `ret 4` body
(`Entity::ProcessMessage(unsigned long)`), 3 = **`Execute`**, 4 = **`Realize`**,
5 = **`ProcessMessage(dword,dword,dword)`**, 6 = `ProcessMessage(unsigned char *)`,
8 = `ret 8` (`Entity::Realize`). The two non-Entity bodies are overrides, not
invented members: naming them `Layout`/`Draw` left slots 3 and 5 at the base
bodies and the table at 77.78%; with the current `Execute`/`ProcessMessage`
overrides it is 100.

## Object (0x10F4)

| offset | field |
|---|---|
| +0x004 | `m_id` (`v62(1, m_id, 2)` at the end of `Init`) |
| +0x00C | `m_visible` (1 in `Init`) |
| +0x084 | `m_api` |
| +0x088 | `m_service` (`v59(v50(2))`) |
| +0x08C | `char m_data[0x1000]` — zeroed by `Init` with `rep stosd` |
| +0x108C | zeroed in `Init` |
| +0x10A8 | zeroed after the `ws_background` registration |
| +0x10C0 / +0x10C4 | zeroed in `Init` |
| +0x10C8 | `long[2]` screen size (`v29`) |
| +0x10D0 | texture, `-1` in `CreateEntity`, then `v06("sline.tf")` |
| +0x10E4 | `1` |
| +0x10E8 | `-1` in `CreateEntity` |
| +0x10EC | `ws_background` handle (`v35("ws_background", 0x40, 0)`) |
| +0x10F0 | zeroed in `Init` |

`Init` also computes `*(float *)0x10007908 = (float)m_screenWidth[0] * 0.0027f` (the
caption height is a **module-level** float, not a member) and keeps
`*(void **)0x10007900 = m_api->v13(0)` (another module-level pointer).

`Delete` shows the v1 frame's derived deleting destructor: it resets the vptr to
the derived table first, unregisters the background through **vapi 0xB4**
(`(bg, 0x0C, 0, bgHandle, 0)`), then resets the vptr to the base table and frees
when bit 0 is set. Our `entity.h` model has no virtual destructor, so the two
vptr stores are missing from our body (that is most of the 0.8511).

## Addresses must be read per module, never copied

The first draft of the catalogue carried the CRT addresses of a *different*
module, which cost the startup row 8 points and hid the real `??2`/`??3`. The
addresses that belong to `WS_BUTTON` (all from `reports/inventory/WS_BUTTON.json`
and the reference's `_DllMainCRTStartup`):

| symbol | address |
|---|---|
| `??2@YAPAXI@Z` | 0x10001b30 |
| `??3@YAXPAX@Z` | 0x10001b3e |
| `__CRT_INIT@12` | 0x10001c4e |
| `_DllMain@12` | 0x10002ae4 |
| `__pRawDllMain` | 0x10007e5c |
| `g_widget` / `g_height` | 0x10007900 / 0x10007908 |

With `__pRawDllMain` and the two CRT calls marked, `__DllMainCRTStartup@12`
(0x10001d06) is **1.0000** and the module moved 62.60 -> 65.21. The reference
entry body is now explicitly marked
`// LIBRARY: WS_BUTTON 0x10001d06 SYMBOL` / `__DllMainCRTStartup@12`, so
`--nolib` excludes it and `function_count` is 15.

## Vtable: the two non-Entity bodies are overrides

The vtable check says the reference's slot 3 is **0x10001330** and slot 5 is
**0x10001940**, i.e. `WS_BUTTON` overrides `Entity`'s slots (`Execute` and
`ProcessMessage(dword,dword,dword)` in the current report/PDB; earlier rounds
called them `Realize`/`f5`). The header currently declares them as plain
`Layout()` / `Draw()`, so our slots 3 and 5 stay at the base bodies and the table
scores 77.78%. Renaming them to `Execute(dword)` and
`ProcessMessage(dword, dword, dword)` makes both the rows and the table line up.
`SetBox` (0x10001070) is a free `__fastcall` helper and
`SetText` (0x100015f0) stays a plain member.

## Semantics recovered

- **`SetBox(RECT_F, WS_BOX *)`** (0x10001070, `ret 10h`) is a free-standing 0xC0-byte
  (reported as free `SetBox`, no class prefix, in the canonical row table)
  box the draw pass builds on the stack: six faces with `color 0xFFFFFF`,
  `back 0xFF000000`, `u 0.99999`, `v 0.5`; then `x/y` from the rectangle
  (0 left/top, 1 left/bottom, 2 right/top, 3 right/top, 4 left/bottom,
  5 right/bottom) and `a/b` = the corner being painted (0/0, 0/1, 1/0, 1/0, 0/1,
  1/1).
- **`SetText()`** (0x100015f0, no arguments) recomputes `m_rect.bottom`
  (flags 0x80/2/4: font height, `m_screenHeight * 0.0054 + 8`, `fontHeight*2 + 4`), then
  with flag 0x100 `m_rect.right = m_rect.left + (m_screenWidth * 0.0054 + 4 or 0) +
  (v17(0, text) + 12)`, and finally divides both into `m_textRect` by `m_screenWidth`
  and `m_screenHeight` before handing it out as the 0x387 `"s"` payload.
- **`Realize`** (0x100013f0, slot 4; called `f4` in earlier rounds) is the visible pass: `v23(rect, 0)`, the 0x2/0x4 top
  adjustments (`m_screenHeight * 0.0027 + 4`, `fontHeight*2`), then for state 1/2 a
  border box inset by 3 and 1 pixels drawn as two `v12` calls of three faces, and
  the centred text through `v17`/`v21` (font 0 when `m_state == 1`, else 1).
- **`ProcessMessage(dword,dword,dword)`** (0x10001940, slot 5, called `f5` in earlier rounds) is a six-case mouse state machine on `msg - 0x200`:
  0x200 hover (`m_state = inside [+1 when a repeat is armed]`), 0x201/0x204 press
  (`m_repeatDelay = -300`, `m_repeatStep = 10` on the right button, state 2), 0x202/0x205
  release (0x38D event with the repeat counter, state 0/1), 0x203 is the default.
- **`ProcessMessage`** answers 0x385 (flags + event), 0x387 (rect, scaled by
  `m_screenWidth`/`m_screenHeight`, then `SetText`, `m_ready = 1`), 0x388 (text + event, sets
  flag 4), 0x38A (`m_target`/`m_handle`, the owner), 0x38B (`strncpy` into
  `m_data`); 0x386 and 0x389 are the default, and the default returns 0
  without calling `SetText`. Only 0x38B, 0x385 and 0x388 share the `SetText`
  tail; 0x387 calls `SetText` itself before setting `m_ready = 1`.

## `Realize` acceleration condition (closed)

`Realize` was 0.9839 with one differing instruction: our source had
`(m_holdTime <= 3000) ? 10 : 1`, so VC6 emitted `setg` where the reference has
`setle`. The reference sequence `setle bl; dec ebx; and ebx,9; inc ebx`
selects `step = 1` while `m_holdTime <= 3000` and `step = 10` after 3000 ms.
Writing `long step = (m_holdTime > 3000) ? 10 : 1;` matches the reference shape
and emits the exact sequence; the row is raw 100.00. (The equivalent
`<= ? 1 : 10` spelling compiles to `setg`/`and 0xfffffff7`/`add 10` and
scores only 0.8710.)

## Two shapes that mattered

- **`IsInside` is one short-circuit condition**, not four early returns:
  `if (x < left || x > right || y < top || y > bottom) return 0;` gives the
  reference's single `return 0` block, entered through an `fstp st` only from the
  first test (the one that still has `x` in `st(0)` after `fcom`). Four separate
  `if (...) return 0;` score 0.6038; the single condition is 1.0000.
- **`f5`'s press case is two statements**, not a ternary: `m_repeatStep = 1;` then
  `if (msg == 0x204) m_repeatStep = 10;`. The ternary makes VC6 compute the value
  arithmetically (`sub/neg/sbb/and 0xfffffff7/add 0xa`) and the row sat at
  0.8407; the branch form raised it to 0.8929. `f5` is now raw 100: the `0x200`
  hover arm writes the normalized value through the existing `inside` local
  (`inside = (inside ? 1 : 0) + 1; ... else inside = inside ? 1 : 0;`) and
  then stores `m_state = inside;`, which makes VC6 emit the reference's extra
  `mov eax,edx` / `mov eax,ecx` before each store. The 383-byte body,
  pop placement and 6-entry jump table are exact.
- Tried and **reverted** in `f4`: hoisting `long fontH = *(long *)(g_widget +
  0x1314)` to the top of the function. It was meant to fill the one dword by
  which our frame (0xE4) is smaller than the reference's (0xE8), but it drops the
  row from 0.7031 to 0.5455 because the reference loads the widget only on the
  flag-4 path.

## `entity.h` now models slot 0 as a virtual destructor

The v1 frame's slot 0 is a **scalar deleting destructor**, and VC6 gives it
exactly **one** vtable slot when the destructor is virtual (the vector form
`??_E` folds into `??_G`). Verified with the probe in `sd1_source/PROBE/dtor.cpp`
(a class with `virtual ~Base()` and one method has a two-entry table: the
deleting destructor and the method).

`entity.h` therefore declares `virtual ~Entity() {}` instead of
`virtual dword Delete(dword)`. Effects, measured on all six built modules:

| target | before | after | note |
|---|---|---|---|
| `TOUCH` | 99.27 | 99.27 | unchanged |
| `WS_VCHECK` | 98.75 | 98.75 | unchanged |
| `WS_VRADIO` | 98.48 | 98.48 | unchanged |
| `WS_VMENU` | 98.39 | 98.39 | unchanged |
| `WS_BACKGROUND` | 90.75 | 90.75 | unchanged |
| `WS_BUTTON` | 93.61 | **95.17** | the three folded base rows now resolve |

`WS_BUTTON` is the only class with a destructor body (the background
unregister), so it gets its own `??_GWS_BUTTON` and both vptr stores for free -
`WS_BUTTON::Delete` disappears as a separate row and the deleting destructor is
1.0000.

The cost is one slot in the *derived* tables of the five modules without a
destructor: the reference shares the base `??_GEntity` entry in them, our build
emits a derived copy. `reccmp-vtable` reports it as one mismatched slot per
module, yet the `--nolib` totals are unchanged there (the row still scores the
same), and `reccmp` keeps the derived table at 88.89% for `WS_BUTTON` only.

The folded `ret 4` / `ret 8` stubs also changed survivor names (`Execute` vs
`ProcessMessage`, `CreateState` vs `f4`), because ICF keeps one public per body
and the object order moved; the six catalogues were re-pointed at the names our
own PDBs now carry.

## `Delete` and the two vptr stores (superseded)

The reference's slot 0 is a scalar deleting destructor: it resets the vptr to the
**derived** table (`0x100060a0`), unregisters the background, resets the vptr to
the **base** table (`0x100060c4`) and only then frees. Our `entity.h` frame
models slot 0 as `Delete(dword)` with a non-virtual destructor, so a plain
`Delete` body produces only the base reset — hence 0.8936.

Giving `WS_BUTTON` a destructor and calling it from `Delete` does produce both
stores, and it also brings the previously unemitted `Entity::Delete`
(0x10001180) row in at 1.0000 — but both vtables fall to 66.67% and 33.33%,
because the extra `Entity` bodies change how the folded `ret 4`/`ret 8` stubs
resolve in the table. Net: 93.61 -> 91.26 (out-of-line destructor) or 91.26
(inline destructor in the header, spliced into `Delete`). Reverted; the one
missing store costs 10.6 points of this row and nothing elsewhere.

Doing it properly needs `entity.h` to model slot 0 as a virtual destructor for
every module at once, which is a cross-module change, not a `WS_BUTTON` one.

## `f4`'s missing frame dword (closed)

The row sat at 0.7031 with a uniform 4-byte frame shift: ours was `sub esp,0xE4`
against the reference's `0xE8`, so every `esp+...` operand differed. The PDB
(`reccmp-cvdump -s`) showed our locals as `buttonRect` at -0xE0, `box` at -0xD0, `faces`
at -0xC0, and `width` sharing -0xE4 with `old` - one dword short.

The fix is a **declaration scope**, not a new statement: `dword old;` moved from
the `if (m_state == 1 || m_state == 2)` block to the top of `f4`. Now `old` has its
own slot and the frame is exactly 0xE8: 0.7031 -> 0.8464.

Then the font argument of `v21` had to be a **branch**, not a ternary:
`dword font = 1; if (m_state == 1) font = 0;` compiles to `mov eax,1; cmp; jnz;
xor eax,eax`, where `(m_state == 1) ? 0 : 1` gives `xor eax,eax; cmp; setne al`.
0.8464 -> 0.9252. What is left in `f4` is one scheduling cluster: the box
rectangle is copied into the `v12` call arguments in a different order.

Three shapes that did **not** move the frame, for the record: hoisting
`long fontH = *(long *)(g_widget + 0x1314)` (0.5455), a function-scope
`long width;` (no change), and a block-local `long h2` for the doubled height
(no change).

## `f4` box ordering and argument-copy residue

`f4` was 0.9252 because `box.bottom` was assigned before `box.top` from
`(buttonRect.top - 1.0f)`. VC6 kept the top value in x87 `st(1)`, emitted `fadd st(1)`
instead of the reference's memory add, and spilled it after the call setup.
Assigning `box.top = buttonRect.top - 1.0f;` before
`box.bottom = (float)g_widget->fontHeight + box.top + 1.0f;` matches the
reference's pre-call sequence (`fstp [box.top]` before `fild fontHeight`; then
`fadd [box.top]`) and raises the row 0.9252 -> 0.9524.

The remaining 7-instruction register-allocation difference had the reference
copy the by-value `RECT_F` argument into the call slot as `mov edx,[box.left];
sub esp, 0x10; mov eax,esp; lea ecx,[esp+0x44]` and then all four dwords
sequentially through `edx`, while the member call `faces.Set(box)` hoisted the
first two loads above `sub esp`, alternated `ecx`/`edx`, and put `lea ecx` after
the stores. Restoring the helper as a free `__fastcall SetBox(RECT_F r,
WS_BOX * box)` called as `SetBox(box, &faces)` reverses the C1 argument
emission order: the rectangle block-copy precedes the explicit box-pointer
argument, the box pointer reserves `ecx`, and all four copy temporaries use
`edx`. The 147/147 instructions of `f4` and all 58/58 instructions of the
helper body now match exactly; only the helper's decorated symbol changed
(`?SetBox@@YIXURECT_F@@PAUWS_BOX@@@Z`).

## CRT calls need their own LIBRARY markers

`ProcessMessage`'s 0x38B case sat at 0.8508 partly because the reference
`call _strncpy` was unannotated and compared as a raw offset. The module calls
six CRT functions and each needs a marker at its own reference address (from
`reports/inventory/WS_BUTTON.json`): `_strncpy` 0x10001b50, `_memset`
0x100035c0, `_memcpy` 0x10003620, `_strlen` 0x10003960, plus `??2` 0x10001b30 and
`??3` 0x10001b3e. With them the row is 0.8571. The rest of its diff is the
prologue again: our build saves `esi`/`edi` before the NULL check, the reference
after it.

## `SetText` raw 100 (2026-12-26)

The final 3 diff lines were the x87 store of `m_rect.right` scheduled before
`mov eax,[ecx]; push edx; push 0` instead of after `push 0`. The reference source
assigns the double expression straight to the float field:

```c
m_rect.right = m_rect.left + height;
```

A separate `double right` local or an explicit `(float)` cast changes VC6's
scheduler and restores the earlier store, keeping the row at 0.9865. The direct
form matches the reference exactly (291 bytes, raw 1.0000); it keeps the C4244
double-to-float warning at `/W3`, which is expected because the binary has no
alternative cast shape with this schedule.

## `SetText` 0.8456 -> 0.9730: one hoist

The row's diff was the widget pointer being read twice - once for the flag-0x80
height and again inside the flag-4 branch - where the reference loads
`g_widget` into `ecx` once at the top of the block and reuses it:

```c
    if (flags & 0x80)
    {
        void * widget = g_widget;

        if (widget) ...
        if (flags & 4) { long height = *(long *)((char *)widget + 0x1314) * 2 + 4; ... }
```
Three diff lines are left in the row.

## Probe: VC6 never inlines a non-empty destructor into `??_G`

`sd1_source/PROBE/dtor3.cpp` (built with the module toolchain, `/O2 /GX`, same
link flags) has two derived classes over an empty virtual destructor: `A` with
the destructor body in the class, `B` with it out of line. Both bodies call one
function. The PDB sizes:

| body | in-class dtor (`A`) | out-of-line dtor (`B`) |
|---|---|---|
| `~X` | 27 B | 27 B |
| `??_GX` | **30 B** | **30 B** |

So `??_G` is a *wrapper* that calls `??1X` in both cases; VC6 does not splice the
destructor into it. `Base` (empty destructor) is the only case with the body
inline (32 B), which is why `Entity::`scalar deleting destructor'` matches the
reference's 32-byte body exactly.

This contradicts the reference's `WS_BUTTON` slot 0: 0x100011a0 is **73 bytes
with the unregister inlined** (derived vptr, `vapi 0xB4`, base vptr, free). With
the virtual-destructor model our build cannot produce it - that is the 30 B + 100
B pair. Two candidate explanations are left:

1. the reference class has **no virtual destructor**: slot 0 is a regular virtual
   `Delete(dword)` whose body calls `this->~WS_BUTTON()` explicitly, and VC6
   *does* inline that direct destructor call (the probe shows only the
   compiler-generated wrapper is refused, not an explicit call); its `Entity`
   would then be the same shape, and the 32-byte base body matches either model;
2. the reference was compiled with a different inline-expansion setting, which
   the rest of the module contradicts.

Explanation 1 was our original `entity.h` model (`virtual dword Delete(dword)`,
non-virtual destructor), under which `WS_BUTTON::Delete` scored 0.8936 - exactly
one missing instruction pair, the derived vptr store, because that body called
`this->~Entity()` and not a derived `~WS_BUTTON()`. Adding a non-virtual
`~WS_BUTTON()` (body = the unregister) and calling it from `Delete` is the shape
that was never tried under the old model: it should inline both destructors and
land on the reference's 73 bytes.

Hypothesis 1 was then tested in the module, under the `Delete` frame:

| shape | `WS_BUTTON::Delete` | `~WS_BUTTON` | result |
|---|---|---|---|
| `Delete` calls an **out-of-line** non-virtual `~WS_BUTTON()` | 30 B | 100 B | not inlined |
| `Delete` calls an **in-class** (inline) non-virtual `~WS_BUTTON()` | 30 B | 100 B | not inlined |

So VC6 refuses to inline a non-empty destructor into an explicit call as well,
not just into `??_G`. Both shapes were reverted; the module is back on the
virtual-destructor frame at 0.9755.

What is left as an explanation is that the reference's 73-byte body contains **no
destructor call at all** - the unregister and both vptr resets are one function.
The only C++ shape that produces that is a destructor whose body the compiler
decided to inline, and every probe says this compiler does not do that. Before
spending more on it, the question belongs to the frame design, not to the
module.

## The derived table's slot 0: two bodies instead of one

The reference's slot 0 is **one** 73-byte body: derived vptr, the `vapi 0xB4`
unregister, base vptr, the optional free. Our build has **two**: `??_G` at
.text+0x70 is a 30-byte wrapper (`Cb: 1E`) that calls `??1WS_BUTTON` at +0x90
(`Cb: 64`), which holds the body. VC6 does not inline the destructor into the
scalar deleting destructor when the destructor has a body of its own, so
`reccmp --verbose 0x100011a0` reports "Failed to find a match": the reference
address maps to a name that our PDB also carries, but the body there is not the
one the reference compares.

Tried: defining the destructor inline in the class (same two bodies, same
numbers), and naming the reference address `??_E` instead of `??_G` (both names
sit on .text+0x70 after ICF): with `??_E` the **derived table becomes 1.0000**
but the body row stays unmatched, and the module drops to 94.58 because the
vtable's gain is smaller than the row it hides. `??_G` keeps 97.55.

So this is genuinely open: the source shape that makes VC6 emit a single 73-byte
deleting destructor is not the inline destructor. The plausible candidate left is
a class whose destructor is trivial *and* whose unregister lives in a virtual
method the compiler can merge into `??_G` - not reachable while `entity.h` models
slot 0 as a virtual destructor.

## The derived table's slot 0: one address, two names

WS_BUTTON\s own deleting destructor is the only body in the module that VC6
folds ??_G and ??_E onto (0x10001070 in our build, 0x100011a0 in the
reference). The catalogue marker for that reference address has to pick a name,
and the two rows react differently:

| marker name | body row (0x100011a0) | WS_BUTTON::\ftable\' | module |
|---|---|---|---|
| ??_GWS_BUTTON@@UAEPAXI@Z | 100.00 | 88.89 | **97.55** |
| ??_EWS_BUTTON@@UAEPAXI@Z | lost | 100.00 | 94.58 |

So reccmp aligns the derived table's slot 0 by *name*: with ??_G the 73-byte
body compares perfectly but the table slot cannot be named, with ??_E the
table is perfect and the body row disappears. ??_G is worth more, so the
catalogue keeps it and the table stays at 0.8889 - 0.11 of one row.

## The build had `/GX`; the reference does not

`build.ps1` passed `/GX`, so every module linked the C++ exception runtime -
`?terminate@@YAXXZ`, `?_CallSETranslator`, `?_CallCatchBlock2`,
`?__CxxUnhandledExceptionFilter`, `__CallSettingFrame@12`, the `?_Validate*`
helpers and friends - about **1 KB** the reference does not contain. That is the
`0xF00` by which our `.text` exceeded it (`0x5a32` against `0x4b32`).

Built with `/GX-` instead, `WS_BUTTON`'s `.text` is **0x4b42** against the
reference's `0x4b32` (16 bytes), the EH objects are gone and the module keeps its
0.9755. The same rebuild was done for the other five:

| target | before | after | vtables |
|---|---|---|---|
| `TOUCH` | 99.27 | 99.27 | 100 |
| `WS_VCHECK` | 98.75 | 98.75 | 100 |
| `WS_VRADIO` | 98.48 | 98.48 | 100 |
| `WS_VMENU` | 98.39 | 98.39 | 100 |
| `WS_BUTTON` | 97.55 | 97.55 | one slot (see above) |
| `WS_BACKGROUND` | 90.75 | 90.23 | slot 0 of both tables |

The markers had to be re-pointed again afterwards: `/GX-` changes the object
order, so ICF kept different names on the folded `ret 4` / `ret 8` stubs
(`Execute`/`ProcessMessage`, `f4`/`CreateState`). `WS_BACKGROUND` still shows one
unresolved slot-0 row because its `??_GEntity` public is no longer emitted under
`/GX-`; that is a catalogue item, not code.

## Next (historic; all five rows below are now closed)

1. Tighten the five remaining rows: `f4` 70.31 (uniform 4-byte frame shift),
   `f5` 89.29, `SetText` 84.56, `Delete` 89.36, `ProcessMessage` 85.08.
2. The three base-stub rows need `entity.h` to emit `Entity::Init`,
   `Entity::f5` and `Entity::Delete` in this module (or the catalogue to accept
   their absence as debt).
3. Toolchain: `COUNT-DIFF` `0x10000 40/39`, `0xa1fe8 45/39` — our link pulls one
   fewer unmarked CRT object and six fewer `0xa1fe8` objects than the reference,
   which is the same signal `WS_BACKGROUND` showed before its bodies were
   complete; re-check at the end.

## Slot 0 closed: in-class destructor + no `/GX`

The 73-byte body was reachable after all. The blocking factor was `/GX`: with the
exception state in place VC6 keeps a destructor call, without it the body is
spliced into the deleting destructor. The working source is the destructor body
**in the class** (`virtual ~WS_BUTTON() { if (m_bg > 0) ... }`) with the build on
`/GX-`, which produces one 73-byte `WS_BUTTON::\`scalar deleting destructor'`
and no separate `~WS_BUTTON`.

Measured after the change:

| item | value |
|---|---|
| `WS_BUTTON::\`scalar deleting destructor'` (0x100011a0) | **100.00** |
| `WS_BUTTON::\`vftable'` / `Entity::\`vftable'` | 100.00 / 100.00 |
| Implemented | **16 / 16** (historical, before `0x10001d06` became a `LIBRARY` row; current report 15/15) |
| Accuracy | **97.99** (historical) |
| `.text` | `0x4b32`, the same bytes-length as the reference |

The catalogue marker on that address is `??_EWS_BUTTON@@UAEPAXI@Z`: our PDB
carries both folded names on the one body and reccmp aligns the table slot by
name, so the `??_E` spelling lines up the row **and** the table now that the body
is the right size. Every earlier `??_G` / `??_E` observation in this file was
taken while the body was still a 30-byte wrapper.

## `ProcessMessage` closed and target closure (2026-12-18)

`ProcessMessage` is raw 100: 503 bytes, 149 instructions and the 7-entry
relative jump table exact. The reference's default arm (0x386, 0x389 and
out-of-range types) skips `SetText` and returns 0, while 0x38B/0x385/0x388
share the `SetText` tail and 0x387 calls `SetText` itself before `m_ready = 1`.
Routing the skip arms through a shared `done:` exit (`default: goto done;`
plus `goto done` in 0x38A/0x387) while keeping `break` in the three shared-tail
cases restores VC6's shrink-wrapped `push esi`/`push edi` after the null check
and the exact jump-table targets (default epilogue +0x1e9; cases
+0x94/+0xd3/+0x169/+0x52/+0x71). Declaring `MESSAGE_HEAD msg` before
`WS_BUTTON_MESSAGE_CURSOR cursor` and `char text[0x104]` last also reproduces
the reference head-copy order and register roles. The `goto done` is the
shared cleanup/return exit pattern allowed by the style guide.

Closure checks:

| item | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 15/15 (all rows raw 100; `0x10001d06` is a `LIBRARY` row excluded by `--nolib`) |
| `datacmp --all` | 3 variables / 0 issues |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | `0x4b32` on both sides |
| Rich | SP3 module objects (`0x0b/8447` x2), `LIB-DIFF` |
| audits | `blindspots`: `gap-unexplained: 0` (0 non-padding), 0 strong structure-only; `structure_audit`: no strong structure-only start; weak outside-IDA starts are the `0x10001918` switch table and CRT helper `0x100053c8` |

## `Init` raw 100 (2026-12-26)

`Init` sat at raw 0.9681 (effective 100) with three scheduled instructions out
of place: the `m_visible = 1` store after the `GetScreenSize` call, the
`g_height` multiply, and the `GetFont(0)` push. Assignment order was the cause:
issuing `m_visible = 1` before `m_api->GetScreenSize(&m_screenWidth)` restores
the reference block (`mov [esi+0x0c],1` before the indirect call) and the
remaining two instructions follow into place. The 318-byte body is now exact
(raw 1.0000), and with every row exact `update_html.py` drops the canonical
nolib report as designed.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `WS_BUTTON.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (WS_BUTTON)

- Tree state: branch `main`, HEAD `c5999e20`; unstaged batch S-3 edits (SM-05).
- Scanner: `python tools\recon\style_rules_scan.py --module WS_BUTTON --include-exempt --json %TEMP%\opencode\style-audit-after-s3.json`
- Summary: before candidate=5 (r6 4, r8 1) -> after candidate=0; fixed 5, retained documented exceptions 0. Final global scan candidate 432; WS_BUTTON candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 4 | 4 | fixed 4 | `WS_BUTTON.h:30` `void Update(RECT_F, long, long, dword);` removes unused parameter names from the never-defined declaration (same symbol/ABI) |
| 7 | 0 | 0 | - | - |
| 8 magic/capacity | 1 | 1 | fixed 1 | `WS_BUTTON.h:11` `WS_BUTTON_TEXT_CAPACITY 4096`; `:39` `m_data[WS_BUTTON_TEXT_CAPACITY]` |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `WS_BUTTON.h` changed, included only by WS_BUTTON sources; only WS_BUTTON rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x4b32` bytes on both sides.
  - reccmp --nolib: 15/15 implemented, Accuracy/Progress 100.00% (all rows exact; `0x10001d06` `LIBRARY` excluded by `--nolib`).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.


## Develop cleanup (2027-01-02)

- Opaque fields were renamed `unk_08`/`unk_Pad2`/`unk_10C0`/`unk_10E4` and the state gap uses `WS_BUTTON_STATE_GAP_BYTES`; `WS_BUTTON` rebuilds clean.

## Original bug fixes (2027-01-02)

- #111: negative signed payload lengths are clamped to zero before all memcpy/strncpy paths; HMENU/VCHECK/VRADIO existing CopyMessageText/clamp paths verified with negative tests.
- #235: SET_STRING clamps negative/oversized lengths to m_data capacity; SET_TEXT negative length clamped to zero.
- #236: constructor and Init initialize m_rect/m_repeatStep; Execute returns early until m_ready is set.
- #480: constructor initializes m_api/m_bg and widget state; destructor checks m_api before sending delete.
