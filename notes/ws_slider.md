# WS_SLIDER - first round record

Status: **IN PROGRESS** (2026-12-22). 19 module functions, all implemented,
Accuracy **99.310484%**, Progress **99.310484%**, Implemented 19/19.
`datacmp --all` 2
variables (both MATCH), 0 issues; `verexp` empty; both vtables 100; `.text`
`0x5712` on both sides and in the reference; Rich set identical including
counts (`COMPILER-MATCH`); `.rdata` `0x992` and `.data` `0xe60` equal the
reference, `.reloc` `0x5fe` against `0x604`. Module-range PE audit clean:
`gap-unexplained` 0, 0 strong structure-only starts, no span in the module
prefix (`0x10001000..0x10001d80`) outside a walked body. The target row carries
`/Ow`; the only open effective-deficit rows are compiler tie-breaks in `Draw`
and `Execute` (`ProcessMessage(unsigned char *)` is an effective match at raw
98.98%, a single register-selection tie documented below). `SetValue` keeps
the ref-matching missing-return form (documented UB exception; original-engine
bug #509).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.310484%**, Progress **99.310484%**, Implemented 19/19 |
| `datacmp --all` | 0 issues, 2 variables (`g_widget` 0x100088f0, `g_height` 0x100088f8, both MATCH) |
| `verexp` | empty |
| `vtable` | 2 tables, 100% (`0x100070a0`, `0x100070c4`) |
| analysis vs accepted `.text` | `0x5712` both, equal to the reference `.text` |
| sections | `.rdata` 0x992 / 0xe60 / `.reloc` 0x5fe against reference 0x992 / 0xe60 / 0x604 |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich set identical including counts (40 / 1 / 45 / 3 / 2 / 10 / 5), `COMPILER-MATCH` |
| PE audit | `blindspots`: `gap-unexplained: 0 (0 with non-padding bytes)`, `0 strong`; `structure_audit`: module prefix has no unexplained spans, the only whole-image spans/candidate starts are CRT/startup regions |

## Inventory

`python tools/recon/ref_inventory.py --target WS_SLIDER`: 146 bodies, **19
module**, 127 library, **0 unknown**; export `0x10001090`. IDA 146 / Ghidra
127, crosscheck (127 same start, 19 IDA-only).

| ref address | size | body | our symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 62 | inside test for `RECT_F` | `?IsInside@RECT_F@@QAEKJJ@Z` | 100 |
| 0x10001040 | 65 | floor of a `RECT_F` (4 floats) | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001090 | 42 | export: `new 0x10C`, texture/FC `-1` | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x100010c0 | 8 | `Entity::Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x100010d0 | 5 | `Entity::Realize` (`ret 8`, returns 0) | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x100010e0 | 5 | `Entity::ProcessMessage(unsigned char *)` (`ret 4`, returns 0) | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x100010f0 | 5 | `Entity::ProcessMessage(dword,dword,dword)` (`ret 0Ch`) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001100 | 32 | `Entity` scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001120 | 73 | `WS_SLIDER` scalar deleting destructor | `??_EWS_SLIDER@@UAEPAXI@Z` | 100 |
| 0x10001170 | 374 | `Init` | `?Init@WS_SLIDER@@UAEHPAX@Z` | 100 |
| 0x100012f0 | 253 | six-face box builder (two `RECT_F`, box out) | `?BuildBox@WS_SLIDER@@QAEXURECT_F@@0PAUWS_BOX@@@Z` | 100 |
| 0x100013f0 | 549 | visible pass (track bar + knob) | `?Draw@WS_SLIDER@@QAEXXZ` | 98.33 |
| 0x10001620 | 208 | repeat/snap logic (slot 3 `Execute`) | `?Execute@WS_SLIDER@@UAEJK@Z` | 88.57 |
| 0x100016f0 | 20 | slot 4: `if (m_ready) Draw(); return 0` | `?Realize@WS_SLIDER@@UAEJKJ@Z` | 100 |
| 0x10001710 | 165 | clamp value, recompute knob x, notify | `?SetValue@WS_SLIDER@@QAEKJ@Z` | 100 |
| 0x100017c0 | 307 | cursor track mapping | `?TrackPoint@WS_SLIDER@@QAEXPAUtagPOINT@@@Z` | 100 |
| 0x10001900 | 181 | recompute fill rect and send `0x387 "s"` | `?SetText@WS_SLIDER@@QAEXXZ` | 100 |
| 0x100019c0 | 635 | slot 6: `ProcessMessage(unsigned char *)` | `?ProcessMessage@WS_SLIDER@@UAEJPAE@Z` | 98.98* |
| 0x10001c40 | 228 | slot 5: `ProcessMessage(dword,dword,dword)` hit/drag | `?ProcessMessage@WS_SLIDER@@UAEJKKK@Z` | 100 |

Vtables at **0x100070a0** (`WS_SLIDER`, 9 slots: 0 derived deleting
destructor, 1 `Init`, 2/7 folded `Entity` stub `0x100010e0`
(`Entity::ProcessMessage(unsigned char *)`), 3 `Execute`, 4 `Realize`,
5-6 both `ProcessMessage` overloads, 8 `Entity::CreateState` `0x100010d0`) and
**0x100070c4** (`Entity`); both 100. The class overrides slot 0, `Init`,
`Execute`, `Realize` and both `ProcessMessage` overloads; the remaining slots
come from `Entity` (report names `Entity::Init`, `Entity::Realize`,
`Entity::ProcessMessage(unsigned char *)`,
`Entity::ProcessMessage(dword,dword,dword)`).
Two module translation units (`0x0b/8447` x2): `RECT_F.cpp` (IsInside/Floor)
and `WS_SLIDER.cpp`.

## Contract facts

- **Object layout is 0x10C bytes**: `+0x84` VAPI, `+0x88` service, `+0x8C`
  margin, `+0x90` handle width, `+0x9C` drag state (`-1` idle, 0/1/2 zones),
  `+0xA0` value, `+0xA4`/`+0xA8` min/max, `+0xB0` knob x, `+0xB4` drag offset,
  `+0xBC` ready, `+0xC0` flags, `+0xC4`/`+0xC8` screen width/height, `+0xCC`
  texture, `+0xD0` normalised rect, `+0xE0` fill rect, `+0xFC` FC, `+0x104`
  child, `+0x108` `m_notifyOwner` callback. The `+0x10..+0x83` prefix uses the
  canonical entity base fields (`m_handle`..`pad_080`, with `m_owner` at
  `+0x50`); `m_visible` stays at `+0x0C` and the local `m_flags` at `+0xC0`.
- **`RECT_F` field order is `{left, right, bottom, top}`** (confirmed against
  `d_types.h` and every field offset in `Draw`/`SetText`/`ProcessMessage`).
- **`Init`** stores `api->0xEC(api->0xC8(2))` into `+0x88`, sets `m_visible=1`,
  calls `v29(&m_width)`, `g_height = m_width * 0.00125f`, clears `+0xB8/+0xBC/
  +0x108`, stores `-1` texture, reads `g_widget = v13(0)`, loads
  `"gold.tf"`, computes `m_handleW = (long)(g_height * 8.0f)` and
  `m_margin = (long)((float)m_handleW * 0.5f * g_height)`, sets
  `m_value/m_min/m_max=0`, `m_drag=-1`, creates `"ws_background"` child with
  `v35(name, 0x40, 0)`, sets `m_flags=0`, sends `0x385 "l" 2` to the child and
  calls `v62(1, m_id, 2)`.
- **`BuildBox(RECT_F r, RECT_F uv, WS_BOX* out)`** zeroes `0xC0` bytes, fills
  six faces with `color=0x00FFFFFF`, `back=0xFF000000`, `v=0.5f`, `u=0.99999f`,
  then sets each face `(x,y,a,b)` from the rect and UV: faces 0/1/4 use left,
  faces 2/3/5 use right; face 0/2/3 use top, faces 1/4/5 use bottom; `a` from
  `uv.left`/`uv.right`, `b` from `uv.top`/`uv.bottom`. The signature is
  `?BuildBox@WS_SLIDER@@QAEXURECT_F@@0PAUWS_BOX@@@Z` (`ret 0x24`).
- **`Draw`** copies `m_rect` to `r`; flag 2 adjusts `top += off - 2` and
  `bottom -= off + 4` with `off = m_height * 0.0027` (double); flag 4 adds
  `2 * widget[0x1314]` to `top`; `barTop = (bottom - top) * 0.5f + top -
  g_height * 2.0f`, `barBottom = g_height * 4.0f + barTop`; builds bar box and
  two `v12` face draws, then knob box (`left=(float)m_knobX`,
  `right=(float)m_handleW + left`, bottom/top from `r`) and two more `v12`
  draws. Passing a **temporary `RECT_F` `{0,1,1,0}`** (through the inline
  `SliderUV()` helper) is what reproduces the reference temporary stack slot
  and the exact build-argument shape; a named `RECT_F uv` local cost Draw
  70.75 -> 91.95/96.64 in the experiments.
- **`TrackPoint`** clamps `x` to `[margin + left, right - margin]` with
  `margin = (float)m_margin`; `range = m_max - m_min`, `track = right - left -
  (float)m_handleW`, `half = track / (float)range * 0.5f`, `step = range ?
  range / 10 : 1`, `if (step <= 0) step = 1`; drag zone 0 subtracts `step`, 2
  adds `step`, 1 computes
  `SetValue((long)(floor((range * dx - half) / track + 0.5f) + m_min))`.
- **`Execute`** calls `GetCursorPos`, returns 0 unless the cursor is inside
  `m_rect`; accumulates `m_dragOffset += delta`, computes zone 0/1/2 by
  comparing `x` to `m_knobX` and `m_knobX + m_handleW`, and when
  `(!m_drag || m_drag == 2) && m_drag == zone` steps by `offset / 80`, with the
  reference's special case `offset == -300 -> step = 1`, rejects
  `step <= 0`, updates `m_dragOffset = offset - 80 * step` and calls
  `TrackPoint(&point)` `step` times.
- **`SetValue`** clamps `m_value` into `[m_min, m_max]` using the original
  argument comparisons, then stores
  `m_knobX = (long)((rect.right - rect.left - (float)m_handleW + g_height) /
  (float)(m_max - m_min) * (float)(v - m_min) + rect.left)` and notifies
  `m_108` through vapi slot `0xB8` with `0x38D`/`m_FC`/`m_id`/`"ll"`/`v`.
  The reference shares its epilogue on the null-owner path with `eax` already
  zero from `test eax,eax`; omitting the trailing `return 0` reproduces it
  (C4715 warning only) while an explicit `return 0` creates a separate
  `xor eax,eax` epilogue and drops the row to 93.75%. The missing-return UB
  form is preserved as an explicit ref-matching exception
  (`docs/style-rules-audit.md` §8.67) and recorded as original-engine bug
  #509 in `docs/original-engine-bugs.md`.
- **`ProcessMessage`** uses `char text[0x100]` but zeroes `0x104` bytes
  (`memset(text, 0, 0x104)`, `rep stosd ecx=0x41`) and clamps the `0x388`
  length at `0x103`; a `char[0x104]` buffer makes the frame 4 bytes too high.
  Cases: `0x0D` value + optional min/max when `msg.id - 16 > 4`, `0x385` flags
  re-send + `SetText`, `0x387` copies rect twice, scales left/right by
  `m_width` and top/bottom by `m_height` with `0.00875` insets, `SetText`,
  `Floor`, `m_ready=1`, `0x388` local text buffer with `strlen`/`0x388 "s"` and
  `m_flags |= 4`, `0x38A` FC/owner, `0x38E` returns `m_value`.
- **`ProcessMessage(dword, dword, dword)`** calls `GetCursorPos` before the
  `m_ready` check, then `switch (a)`:
  `0x200` tracks if dragging, `0x201` hit-tests, sets `m_dragOffset = -300`,
  classifies `m_drag` 0/1/2 and tracks/returns 1, `0x202` clears drag to -1.
- **`SetText`** recomputes `m_rect.bottom` only when flag `0x80` and
  `g_widget` are set (`fontHeight + m_rect.top`, flag 2 `m_height*0.0054+8`,
  flag 4 `2*fontHeight+4`; reference `10001900.asm` `0x1000191f fild fontHeight`
  / `0x10001925 fadd [ecx+0DCh]`), stores
  `m_fillRect.bottom = m_rect.bottom / (float)m_height`, and sends
  `0x387 "s"` with `0x10` bytes of `m_fillRect`.
- **Target flag `/Ow`** is kept: without it `Init` is 86.54, `SetText` 98.00
  and `ProcessMessage` 97.45; with `/Ow` those rows are 100. All neighbouring
  `WS_*` widget targets also carry `/Ow`.

## Residues

1. **`Draw` 98.33 (549-byte body).** Every setup, `BuildBox` call, face draw
   and `SliderUV()` temporary matches. Computing both bar temporaries first and
   storing `trackRect.top` before `trackRect.bottom`:

   ```cpp
   float barTop = ...;
   float barBottom = g_height * 4.0f + barTop;
   RECT_F trackRect = rect;
   trackRect.top = barTop;
   trackRect.bottom = barBottom;
   ```

   keeps the reference stack layout and leaves only FPU scheduling around the
   trackRect bottom: ours emits `fst [trackRect.top]`, `fadd st(1)` and an extra
   `fstp st(0)` where the reference pops to `[trackRect.top]` (`fstp`), later reloads
   it with `fadd [trackRect.top]`, and has no extra x87 pop.

   The exact reference sequence is obtained by assigning
   `trackRect.top = ...` directly and then `float barBottom = g_height * 4.0f +
   trackRect.top; trackRect.bottom = barBottom;` (reading `trackRect.top` from memory). However,
   that extra shared trackRect/knob stack-object reference makes VC6's
   `pack_stack_slots` density sort swap the 16-byte `rect` and `trackRect`/`knob`
   slots (`rect`/`trackRect` symbols `-212`/`-228` instead of `-228`/`-212`), costing
   far more instructions. Writing a knob `kx` temp removes one shared knob
   reference and restores the slots, but changes the knob x87 live range to
   `fst`/`fadd st(1)` plus an extra `fstp st(0)`. Redundant copies/aliases,
   inline helpers, `memcpy`, explicit field copies and extra rect
   temporaries were either optimized out before stack layout or emitted extra
   instructions; no clean source shape adds the one rect reference (or removes
   one trackRect/knob reference) with an unchanged instruction stream.
   The function is behaviourally complete; remaining work is a VC6 stack-slot
   density + FPU live-range tie-break, not missing source.
   A 2026-12-27 compiler-source pass confirmed the reference count tie directly:
   the reference body has 13 stack-memory operands on the `rect` slot and 14 on
   the shared `trackRect`/`knob` slot, while every source form that emits the
   reference `trackRect.top` read reproduces the same 149 instructions modulo the
   0x10 slot swap. Scalar temporaries (`barTop`/`barBottom`, field locals,
   casts), inline getters/identity helpers returning `RECT_F`, explicit field
   copies, `memcpy` copies, union aliases, reference/pointer aliases, bare/void
   expressions, dead constant branches and duplicate stores are all folded or
   canonicalized before `stack_frame_layout_pass`; no clean source construct
   left one extra counted `rect` operand while preserving the reference
   instruction stream. Late-pass candidates (`final_lowering_peepholes`,
   `late_register_value_cse`, `late_stack_temp_forwarding`) only remove
   duplicate stores through pointer-based memory (which do not count as stack
   objects) or x87 register copies, so they cannot supply the missing `rect`
   operand without changing the emitted body.
2. **`Execute` 88.57 (was 79.14).** Logic and all call/branch targets match.
   Reordering the preamble to
   `offset; x; zone = delta; pos; m_dragOffset = offset;` (instead of
   `offset; pos; x; store; zone`) moved the allocator from
   `offset=ecx / x=edi / zone=edx` to the reference's
   `x=edx / zone=edi / pos=eax / delta=eax` roles; the remaining seven
   instruction mismatches are only the `offset`/branch tie-break:
   - reference computes `offset` in `ebx` (pushing ebx before it), copies it
     to `ecx` before the first compare, and reloads `delta` from `[esp+0x18]`
     in the `x >= pos` arm (`xor edi,edi; jmp; mov edi,[arg]`);
   - ours computes `offset` directly in `ecx`, emits `mov edi,eax` before
     the compare and `jge` over `xor edi,edi`, then pushes ebx only for
     `m_handleW`.
   Probes covered all 60 permutations of the four preamble statements and the
   store, separate/grouped declarations, `m_dragOffset += delta`/increment
   forms, `zone` init/if/else/ternary/empty-else forms, member-direct vs local
   `pos`/`x`/`right`/`handleW` forms, type/const/cast variants, and tail
   condition/loop forms; every form that restores the reference `x=edx /
   zone=edi` roles still chooses `offset=ecx` and no `mov ecx,ebx`/reload
   branch pair. The remaining difference is a register-coloring fixed point,
   not missing logic.
   A 2026-12-27 clean-source recheck against `try_if_convert_diamond` and
   `operand_is_unsafe_for_if_convert` confirmed that the reference diamond is
   the un-converted `if (cursorX < knobX) dragZone = 0; else dragZone = delta;`
   shape. Every clean arm spelling (`long`/`int`/`unsigned`/`dword`/enum
   `dragZone`, `0`/`0L`/`0UL`, casts, local copies, non-volatile pointer/
   reference/deref aliases, inline identity, compound `m_dragOffset += delta`
   preamble, direct-member conditions, and the `cursorX - knobX < 0` form)
   either if-converts to the branchless `setl`/`dec`/`and` select (73.76%) or,
   for the arithmetic-difference condition, lowers to a `sub`/`sets` select;
   none reaches the branchy diamond. The decompiled blocker is the operand
   `flags & 0x40` check (volatile); the plain parameter arm is a safe operand,
   so the exact 71/71 form still requires the artificial volatile alias the
   style rules forbid. The current clean body remains the best clean source
   shape at 88.57%.
3. **`ProcessMessage(unsigned char *)` raw 98.98 (effective match,
   `100.00%*`).** The 0x0D arm is instruction-for-instruction identical except
   for the `m_max` load/store register in the payload-range update:
   reference `mov esi, [esi+4]; mov [ebx+0xa8], esi` versus ours
   `mov edx, [esi+4]; mov [ebx+0xa8], edx` (the adjacent `m_min` load/store and
   all other 619 bytes match). reccmp classes it as an effective match because
   instruction count/opcodes and control flow are identical and only the
   register name differs, so it contributes full effective accuracy and leaves
   the effective queue on refresh. Clean source shapes that kept the surrounding
   stream unchanged and still selected `edx` for `m_max`: the current cursor
   `words[0]`/`words[1]` casts, dropping the `(long)` casts, splitting
   `cursor.words++` from the value load, pointer-ahead `*(words+1)`, named
   `minValue`/`maxValue` locals, a local `id = msg.id`, and a local
   `MESSAGE *` view of `pData`. A local `dword *words = cursor.words` inside
   the case changed the prologue/head copy and scored worse (96.16). The
   remaining difference is a VC6 register-allocation tie on the dead cursor
   pointer (`esi` reused as the load destination in the reference, `edx` in
   ours), not missing logic. A raw-matching follow-up checked the old
   `dword *arg` / `MESSAGE *` forms, pointer-parameter and local
   declaration/name variants, literal/cast spellings, `break`/two-`if`/ternary
   shapes, equivalent `0x385`/`0x387` rewrites, and per-function flags (`/Oa`,
   `/Ob0`/`/Ob2`, `/O1`, `/Os`, `/Ot`, `/Ox`, `/Oy-`, `/G3`-`/G6`, `/Oi-`,
   `/Og-`); every instruction-identical form still chose `edx`, and no flag
   selected `esi`.
   A 2026-12-26 compiler-source follow-up (`c2/regalloc/score_live_ranges.c`,
   `coalesce_copy_live_ranges.c`, `choose_register_for_live_range.c`,
   `build_colour_queue.c`) confirmed the remaining choice is the colour-queue
   tie on the dead cursor pointer. Local aggregate/copy-chain forms expose the
   three attractor states: direct loads give `(value,min,max) = (eax,ecx,edx)`
   with only the two target-register instructions differing; a one-sided
   `long hi[2]` chain on `m_max` makes the 0x0D arm exact (`eax,ecx,esi`) but
   adds one net live range, shifting the colour-queue hash order for the
   later `0x388`/`0x38A` arms (23 changed ops, 195 insn); symmetric
   `limits[2]`/`lo[2]`+`hi[2]` chains restore the later arms but swap
   `value`/`min` to `(ecx,eax,esi)` (4 diffs). A grid over local array,
   struct, union, pointer-typed and after-store copy-chain shapes, inline
   helpers, case/declaration/name-hash order and equivalent other-arm forms
   produced only those three states; no clean source shape selects `esi`
   while preserving the other arms' reference register allocation. A
   2026-12-27 `/Bk` IL-dump check confirmed the split: the one-sided `hi[2]`
   chain adds a surviving live range that shifts the later-arm colour order,
   while the symmetric chain returns the later arms to the reference stream
   with the value/min swap. Direct `dword`/`int`/`long`/`unsigned long`
   pointer cursor forms, value/min member types and declaration placements
   reproduce only those same states, so the clean source is left unchanged.

## Next

1. Residue-only: no missing bodies, handlers or data. A future pass would need
   a source shape that reproduces the reference `Execute` register fixed point
   (`ebx` offset / `edx` x / `edi` zone) and the `Draw` bar-bottom spill point.
   Both are compiler tie-breaks; functional identity is complete.

## Compiler-source hints (MSVC6-decomp, 2026-12-17)

The remaining `Execute` and `Draw` differences are compiler mechanics, and
`D:\msvc6-research\MSVC6-decomp` explains why statement spelling matters:

- `c2/regalloc/build_live_ranges.c` sets `web->tie = tuple_ordinal` while
  walking blocks/tuples backwards; `insert_live_range_by_priority.c` queues
  ranges by `priority` then `tie`. Statement/expression order changes those
  ties and therefore register roles (the `Execute` preamble reorder).
- `choose_register_for_live_range.c` picks the cheapest register in
  `g_class_register_order` after adding neighbor preferences
  (`add_register_preference.c`, `score_live_ranges.c`,
  `propagate_colour_to_neighbours.c`). `coalesce_copy_live_ranges.c` merges
  copies only under its refcount/intervening-def/type-size conditions.
  `expand_div_by_constant.c` inserts temporary copies and register candidates
  for `offset / 80`; the reference's `mov ecx,ebx` is a surviving copy/edge
  range from that preference network, while our range gets colored `ecx`
  directly. This points to a source shape/IR copy structure, not merely
  relocating the assignment lines, as the remaining blocker.
- `c2/lower/pass_if_convert.c` + `try_if_convert_diamond.c` +
  `common/select_is_profitable.c` explain the branchless `setl`/mask forms
  produced by `if`/`else` `zone` variants versus the reference's branchy
  `jge / xor / jmp / mov`. The reference diamond was not if-converted.
  `try_if_convert_diamond` rejects a diamond only when its shape differs or an
  arm operand is unsafe (`operand_is_unsafe_for_if_convert` tests the 0x40
  volatile flag); `select_cost_within_threshold` finds the simple 32-bit select
  profitable. Clean `if`/`else` forms (casts, local copies, pointer/reference
  aliases, redundant initializers, ternaries, condition spellings) all convert
  (73.76%); `init` + single `if` stays branchy but hoists delta into `edi`
  (88.57%). Flag probes (`/G3`-`/G6`, `/Ob0`/`/Ob2`, `/Ox`, `/Os`, `/O1`,
  `/Oi-`) do not keep the diamond (`/Os` and `/O1` change the whole body).
  Only the documented volatile alias makes an operand unsafe and reproduces
  the full reference stream (71/71).
- For `Draw`, `c2/frame/pack_frame_locals.c` + `pack_stack_slots.c` sort
  stack slots by density (`refs * 1000 / size`, `sort_stack_slots_by_density.c`)
  once local bytes exceed `0x80`; `count_stack_object_references.c` and
  `order_stack_object.c` set those counts. Changing `trackRect.top` to a read changes
  the struct field reference counts, which permutes the 16-byte `r`/`trackRect`/
  `knob` slots exactly as observed.

## Exact-source experiments (2026-12-17, after compiler-source hints)

- **`Execute` can be made instruction-exact (71/71)** by combining the
  `m_dragOffset += delta; long offset = m_dragOffset;` form with a branchy
  `if/else` zone assignment whose else arm reads the parameter through a
  `volatile` lvalue alias (`volatile dword &vdelta = delta; ... zone = vdelta;`).
  That blocks C2's `reader_operand_tree_unsafe`/`select_is_profitable`
  if-conversion and produces the reference split `mov ecx,ebx` and the
  branch reload of `delta` from `[esp+0x18]`; the resulting row is 100.00 and
  target accuracy would be 99.82. The `volatile` qualifier is artificial and
  violates the repository style rule, so the change was reverted rather than
  committed; plain `zone = delta` compiles to the branchless `setl`/mask form.
  A `_rotl(delta, 0)` arm also blocks conversion but leaves a `rol reg,0` and
  uses different register roles.
- **`Draw` stack-slot conflict isolated.** `trackRect.top = barTop; trackRect.bottom =
  g_height * 4.0f + bar.top;` reproduces the reference FPU spill/reload
  sequence exactly, but the extra `trackRect` field reference swaps the 16-byte
  `r` and shared `trackRect`/`knob` stack slots. Conversely `float kx =
  (float)m_knobX; knob.left = kx; knob.right = ... + kx;` removes one shared
  knob reference and restores the reference stack offsets, but makes VC6 keep
  the knob x position in x87 (`fst`/`fadd st(1)` plus an extra `fstp st(0)`).
  Keeping `knob.right` reading `knob.left` restores the reference knob FPU
  sequence but brings the slot swap back. The reference therefore needs one
  extra stack-object reference to `r` (or one fewer to `trackRect`/`knob`) with no
  machine-instruction change; no clean source-level operation found yet.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `WS_SLIDER.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-03/UM-WIDGET-CAP: `ProcessMessage(SET_TEXT)` (`0x100019c0`, `0x10001b75..`) keeps `char text[0x100]` with `memset(text,0,0x104)` and `0x103` cap; reference verified; preserved and recorded as original stack overflow bug #56 in `docs/original-engine-bugs.md`. PROBE/pm.cpp is absent from the tree/105 targets.

## Style-rule audit (WS_SLIDER)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-08).
- Scanner: `python tools\recon\style_rules_scan.py --module WS_SLIDER --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=1 (r8 1) -> after candidate=1 (r8 1); fixed 0, retained documented exception 1. Final global scan candidate 413; WS_SLIDER candidate 1.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-7 | 0 | 0 | - | - |
| 8 magic/capacity | 1 | 1 | exception 1 | `WS_SLIDER.cpp:343` `memset(text, 0, 0x104)` original-engine bug #56 (`docs/original-engine-bugs.md`; `100019C0.asm` `0x10001b75..`; `notes/ws_slider.md:123-125,350`) |

- Retained exceptions (documented in 8.67): `WS_SLIDER.cpp:343` preserved original-engine bug #56.
- Original-engine bug references: #56 preserved verbatim; GOG patches: none.
- Cross-module checks: `WS_SLIDER.h` unchanged and included only by WS_SLIDER sources; only WS_SLIDER rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x5712` bytes on both sides.
  - reccmp --nolib: 19/19 implemented, Accuracy/Progress 99.31% (`Draw` 98.33, `Execute` 88.57, `ProcessMessage` raw 98.98 effective match residues unchanged; `SetValue` ref-matching UB exception documented, bug #509).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.


## Develop cleanup (2027-01-02)

- Bug #56 fixed: `ProcessMessage(SET_TEXT)` uses bounded `CopyMessageText` (`COMMON_H/message_text.h`); legacy overflow constants were removed. Bug #509 fixed: `SetValue` has an explicit `return 0`. Covered by `test/unit` and `test/integration` (real staged DLL).

## Original bug fixes (2027-01-02)

- #233: Initialize rect/fillRect/knob/drag/dragOffset/ready state in the constructor and Init, initialize knob at rect left on SET_RECT, and skip Execute until m_ready.
- #234: Guard SetValue and TrackPoint against zero range and zero track width, placing the knob at rect left and avoiding float division by zero.
- #490: Initialize m_api/m_child (and related state) in constructor and guard destructor command send on both m_child and m_api.
