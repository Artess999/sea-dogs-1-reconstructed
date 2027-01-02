# WS_SPIN - first round record

Status: **CLOSED** (2026-12-17). 13 module functions, all implemented,
Accuracy **100.00%**, Progress **100.00%**, Implemented 13/13 (all 13 rows raw
exact). `datacmp --all` 1 variable (MATCH), 0 issues; `verexp` empty; both
vtables 100. Module-range PE audit clean: `gap-unexplained` 0, 0 strong
structure-only starts, no span in the module prefix outside a walked body
(every non-padding structure span is in the CRT range). The target flags are
the explicit `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` set (reference keeps every
duplicate literal separate; see the toolchain section). Rich counts differ only
in the CRT closure (`COUNT-DIFF`; both module objects and the 7 product/build
groups match).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 13/13 (all 13 rows raw exact) |
| `datacmp --all` | 0 issues, 1 variable (`g_height` 0x10007958, MATCH) |
| `verexp` | empty |
| `vtable` | 2 tables, 100% (`0x100060a0`, `0x100060c4`) |
| analysis vs accepted | `.text` `0x49a2` on both sides (recompiled parity) |
| sections | `.text` `0x49a2` against reference `0x4992`; `.rdata` `0x8a0` against `0x950`; `.data` `0xd80` against `0xec0`; `.reloc` `0x57e` against `0x5fa` |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`; module objects `0x0b/8447` x2 match; reference Rich `40/1/45/3/2/9/5` against ours `39/1/39/3/2/9/5` (6 fewer C CRT objects, 1 fewer unmarked) |
| PE audit | `blindspots`: `gap-unexplained: 0 (0 with non-padding bytes)`, `0 strong`, 0 outside-IDA strong; `structure_audit`: `structure_only_strong: []`; all code/unclassified spans are in the CRT range (`>= 0x10003000`), module range has only padding/data |

## Inventory

`python tools/recon/ref_inventory.py --target WS_SPIN`: 121 bodies, **13
module**, 108 library, **0 unknown**; export `0x10001000`. IDA 121 / Ghidra 104,
crosscheck same start 103, 18 IDA-only, 0 Ghidra-only.

| ref address | size | body | our symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 42 | export: `new 0x104`, vptr, e0/f8 `-1` | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001030 | 8 | `Entity::Realize`, folded `ret 8` base body | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001040 | 8 | `Entity::Init`, `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001050 | 5 | `Entity::ProcessMessage(unsigned long)`, folded `ret 4`, returns 0 | `?f2@Entity@@UAEKK@Z` | 100 |
| 0x10001060 | 5 | `Entity::ProcessMessage(dword,dword,dword)`, folded `ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001070 | 32 | `Entity` scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001090 | 143 | `WS_SPIN` scalar deleting destructor | `??_EWS_SPIN@@UAEPAXI@Z` | 100 |
| 0x10001120 | 368 | `Init` | `?Init@WS_SPIN@@UAEHPAX@Z` | 100 |
| 0x10001290 | 22 | `Execute`: `GetCursorPos`, return 0 | `?Execute@WS_SPIN@@UAEJK@Z` | 100 |
| 0x100012b0 | 5 | `Realize`: `xor eax,eax; ret 8` | `?Realize@WS_SPIN@@UAEJKJ@Z` | 100 |
| 0x100012c0 | 726 | `Layout` (button/edit rects + sends) | `?Layout@WS_SPIN@@QAEXXZ` | 100 |
| 0x100015a0 | 915 | `ProcessMessage(unsigned char *)` | `?ProcessMessage@WS_SPIN@@UAEJPAE@Z` | 100 |
| 0x10001940 | 5 | `ProcessMessage(dword,dword,dword)`: `xor eax,eax; ret 0Ch` | `?ProcessMessage@WS_SPIN@@UAEJKKK@Z` | 100 |

Vtables at **0x100060a0** (`WS_SPIN`, 9 slots) and **0x100060c4**
(`Entity`, 9 slots); both 100. Slot 0 of the derived table is the derived
deleting destructor. The class overrides `Init`, `Execute`, `Realize` and both
`ProcessMessage` overloads; `Entity` supplies slot 1 (`mov eax,1`), the folded
ret4/ret8 stubs and the base destructor. Two module translation units (`0x0b/8447` x2):
`WS_SPIN.cpp` and the empty `WS_SPIN_TU2.cpp` (same pattern as `FIRE1`).

## Toolchain, target flags and literal order

- `/Ow` alone inherits `/O2`'s `/Gf` string pooling: all ten `"s"`, four `"l"`,
  four `"ll"` and two `"ws_button"` literals collapse to one block each, which
  gives `.data` `0xd40`, `.text` `0x49c2` and `ProcessMessage` 92.90 (a different
  tail-merge result caused by the pooled symbols).
- The reference keeps every duplicate literal separate: ten `"s"` blocks at
  `0x7054`, `0x705c`, `0x7060`, `0x7068`, `0x706c`, `0x7074`, `0x7078`,
  `0x7080`, `0x7084`, `0x708c`, four `"l"` blocks, four `"ll"` blocks and two
  `"ws_button"` blocks. Replacing `/O2` with `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy
  /Ow` stops pooling and reproduces the module literal block exactly at
  `0x10007030..0x100070ac`; `ProcessMessage` measures 90.30 under this correct
  layout. `/Ob2` produces identical code for this module; without `/Ow` Init
  drops to 89.72 and ProcessMessage to 87.69; `/Oa`, `/G5` and `/Ox` leave
  ProcessMessage unchanged; `/G6` breaks all three bodies; `/GF` moves the
  literals out of `.data`.
- Switch-case order controls literal emission order in `.data`. The reference
  ProcessMessage literal layout is `"ll"` (`0x0D`) at `0x10007088`, `"s"`
  (`0x38B`) at `0x1000708c`, `"l"`, `"l"`, `"ws_editstring"`, `"l"` (`0x385`)
  at `0x10007090..0x100070a8`, then `"ll"` (`0x38D`) at `0x100070ac`; the
  source uses the case order `0x0D, 0x38B, 0x385, 0x387, 0x38A, 0x38D, 0x38E`.
- **Folded symbol names** in the current report/PDB are
  `Entity::ProcessMessage(unsigned long)` (`?f2@Entity@@UAEKK@Z`) at
   `0x10001050`, `Entity::ProcessMessage(dword,dword,dword)`
  (`?ProcessMessage@Entity@@UAEJKKK@Z`) at `0x10001060`, `Entity::Realize`
  (`?Realize@Entity@@UAEJKJ@Z`) at `0x10001030`, and `Entity::Init`
  (`?Init@Entity@@UAEHPAX@Z`) at `0x10001040`; the catalogue uses those
  names (the reference has the same folded bodies).

## Contract facts

- **Object layout is 0x104 bytes**: `+0x04` id, `+0x0C` visible, `+0x84`
  VAPI, `+0x88` service, `+0x8C` value, `+0x90` min, `+0x94` max, `+0x98`
  left button, `+0x9C` right button, `+0xA0` edit-string child, `+0xB8` flags,
  `+0xBC` normalised `RECT_F`, `+0xCC` scratch dword, `+0xD4` ready, `+0xD8`/
  `+0xDC` screen width/height from `v29`, `+0xE0` texture (`-1`), `+0xE4`
  screen-space `RECT_F`, `+0xF8` owner id (`-1`), `+0xFC` `m_FC2`
  (**never assigned** by the module; original-engine bug #487),
  `+0x100` `m_notifyOwner` VAPI pointer.
  The `+0x10..+0x83` prefix uses the canonical entity base fields
  (`m_handle`..`pad_080`, with `m_owner` at `+0x50`); `m_visible` occupies
  `+0x0C` and the local `m_flags` stays at `+0xB8`.
- **CreateEntity** stores the derived vptr and `m_texture = m_FC = -1`.
  **Init** mirrors the reference scheduling: `m_visible=1`, `v29(&m_screenW)`,
  `g_height = (float)m_screenW * 0.00125f`, clears ready/edit/owner/value/min/
  max, creates two `"ws_button"` children via `v35(...,0x80,0)`, sends each
  `0x38A "ll"` with `(m_id, m_api)`, sends `0x385 "l" 0` to `m_FC2` (id
  `-1`), sets flags 0, then `v62(1,m_id,2)`.
- **Layout** computes the button rects from the normalised `m_rect`:
  flags `0x200` makes two vertical strips of width `(bottom-top)` on the left
  and right (gap `0.00125f`); flags `0x400` makes two horizontal strips of
  height `(right-left)` on the top and bottom. Source shape matters: copying
  `tmp = m_rect` and reading `m_rect.bottom - m_rect.top` (resp. `right-left`)
  in the derived coordinate reproduced the reference exactly (Layout 100%).
  The `0x400` branch's second `0x38B "s" 2 "&"` send targets `m_btnLeft` in the
  reference (not `m_btnRight`). The edit-string child, if `> 0`, receives
  `0x387 "s" 0x10 &r` with id `-1`.
- **ProcessMessage** uses the typed `WS_SPIN_MESSAGE_CURSOR` union
  (`dword *words; MESSAGE_PAYLOAD_STRING *string; MESSAGE_PAYLOAD_RECT *rect;
  char *bytes`) initialized from `&message->reserved`, and hoists
  `id = msg.id - 16` before the switch; cases:
  - `0x0D`: value, optional min if `id > 4`, optional max if `id > 8`, clamp,
    notify `0x38D "ll"` with `(m_value, m_notifyOwner)` through `m_api`.
  - `0x387`: `m_CC=0`, copies the argument rect to normalised `m_rect` and to
    `m_screenRect`, scales the latter by screen width/height, calls `Layout`,
    sets ready.
  - `0x385`: `m_flags = (*arg & ~4) | 0x8000`, forwards to both buttons; when
    bit `0x1000` and owner and no edit child, creates `"ws_editstring"` via
    the owner VAPI `v35(...,0x80,0)`; forwards to edit if present, then Layout.
  - `0x38A`: stores owner id (`+0xF8`) and owner VAPI pointer (`+0x100`).
  - `0x38B`: if edit child and owner present, forwards `0x38B "s" len text`
    with id `-1` through the owner interface, then Layout.
  - `0x38D`: compares `msg.command` with `m_btnLeft`/`m_btnRight` to
    decrement/increment `m_value`, wraps when `m_flags & 0x4000` else clamps,
    then sends the same `0x38D "ll"` notification as `0x0D`.
  - `0x38E`: returns `m_value`; everything else returns 0.

## Residues

1. **`ProcessMessage` 100 (2026-12-17).** The typed
   `WS_SPIN_MESSAGE_CURSOR` union restores the payload walk; `break;` in the
   `0x0D` and `0x38D` notification cases makes the compiler keep the shared
   tail in the later `0x38D` block as in the reference; and evaluating the
   `0x38B` length before the `m_edit`/`m_notifyOwner` tests via
   `if ((len = (long)cursor.string->length, (long)m_edit > 0 && m_notifyOwner))`
   gives the reference `edi` length / `ebx` owner vtable / `eax` text-pointer
   roles. The whole row is raw 100.00.
2. **Rich/section residue.** The module objects match (`0x0b/8447` x2 and
   `0x0b/8168` x3), but the reference pulls 6 more C CRT objects
   (`0x0a/8168` 45 vs 39) and 1 more unmarked object, giving `.rdata`/`.data`/
   `.reloc` larger by `0xb0`/`0x140`/`0x7c`; `.text` is `0x49a2` against
   `0x4992` (`0x10` from the CRT code set; the module prefix `0x10001000..
   0x10001950` matches the reference size). The reference `.rdata` carries the
   CRT math-error string table (`_cabs`, `_hypot`, `frexp`, `fmod`, `ldexp`,
   `modf`, `fabs`, `floor`, `ceil`, `tan`, `cos`, `sin`, `sqrt`, `atan2`,
   `atan`, `acos`, `asin`, `tanh`, `cosh`, `sinh`, `log10`, `log`, `pow`,
   `exp`) that
   our CRT closure lacks, consistent with the six missing C CRT objects. Flag
   changes do not change the Rich counts; the module's inline/COMDAT emission
   order differs from the reference (derived destructor at `0x10001040`
   instead of `0x10001090`, and the empty second TU may be missing references
   the reference's second module object carried). Functional code, data
   values (`g_height` MATCH), literal layout and vtables are unaffected.

## Next

1. No open function rows. Only the Rich/section residue remains (CRT closure
   and dead/inline COMDAT emission order); reccmp closure is complete at
   100.00 / 100.00 with all 13 rows raw exact.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: WS_SPIN: acc 100.00->99.80 (d=-0.20) rows=15->15 fc=13->13 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x100015a0 match WS_SPIN::ProcessMessage(unsigned char *):1.0000->WS_SPIN::ProcessMessage(unsigned char *):0.9739


## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **100.00%**, Progress **100.00%**, Implemented **13/13**; rows vs `baseline-batchG`: no score regression.
- `WS_SPIN::ProcessMessage` restored to 1.0 without the comma operator: `long textLength = (long)cursor.PeekWord(); bool shouldSend = (long)m_edit > 0 && m_notifyOwner; if (shouldSend) ...` keeps the reference load/test/call schedule with natural typed cursor reads.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `WS_SPIN.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Original bug fixes (2027-01-02)

- #111: negative signed payload lengths are clamped to zero before all memcpy/strncpy paths; HMENU/VCHECK/VRADIO existing CopyMessageText/clamp paths verified with negative tests.
- #202: clamped SET_STRING length to m_text capacity (and negative to zero) before strncpy/terminator; SPIN now clamps negative forwarded length.
- #212: Layout now sends the "&" label to m_btnRight instead of m_btnLeft.
- #213: 0x400 Layout computes editRect.bottom as buttonRect.top - gap.
- #214: Init checks both CreateEntityDefault button handles, deletes any created sibling and returns 0 on failure.
- #487: constructor/Init initialize m_unusedChild, buttons, API and widget state; destructor guards m_api; SET_FLAGS to unused child only when non-zero.
