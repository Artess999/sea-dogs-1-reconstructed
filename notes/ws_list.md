# WS_LIST — first pass record

Reference class size/fields are module-local: standalone `new` is 0x28434 (0x800 rows, `m_bg` +0x28250); XWINDOWS `WS_LIST` is 0x5430 (0x100 rows, `m_bgChild` +0x542C), so the class declaration is not shared.

Status: **CLOSED** (2026-12-18). 18 module functions implemented and matched
(`Implemented 18/18`), Accuracy **100.00%**, Progress **100.00%**.
`datacmp --all` 0 issues, 0 variables (the 15 literals are catalogued as
`STRING` markers; no `GLOBAL` variables); `verexp` empty; both vtables
100%; Rich set identical including counts (`COMPILER-MATCH`); module PE-range
audit clean. All 18 function rows and 2 vtables are raw exact (`Init` closed raw
100% on 2026-12-26; `ProcessMessage` on 2026-12-25).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented **18/18**, raw sum 18 / 18 |
| `datacmp --all --verbose` | **0 variables, 0 issues** (15 `STRING` markers at `0x10009030..0x10009098`, 0 `GLOBAL`) |
| `verexp` | empty |
| `vtable` | 2 tables, **100%**: `WS_LIST` `0x100080a8`, `Entity` `0x100080cc` |
| analysis vs accepted `.text` | `0x62f2`, equal to reference |
| sections | accepted `.rdata` `0x990` (ref `0x990`; analysis `0x9b0` debug dir), `.data` `0xea0` (equal to ref; module string block `0x10009030..0x1000909b`), `.reloc` `0x628` (ref `0x630`) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts (41/1/45/**2**/3/10/5), `COMPILER-MATCH`; 2 module TUs (`RECT_F.cpp`, `WS_LIST.cpp`) |
| target flags | `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (stored in `tools/recon/targets.json`; `/Ow` closed the Init scheduling cluster and raised Accuracy 96.02 -> 97.93) |
| PE audit | `blindspots`: `gap-unexplained: 2 (0 with non-padding bytes)`, `0 strong`, 2 outside-IDA weak starts; `structure_audit`: module prefix `0x10001000..0x10002910` has only one span `0x10001d8a` (2 B, class `padding`), no `code`/`unclassified`/strong structure-only span; the only `code` span is CRT `0x10007001` |

## Inventory and catalogue

`python tools/recon/ref_inventory.py --target WS_LIST`: 145 bodies, **8
module / 128 library / 9 unknown**; export `0x10001080`
(`?CreateEntity@@YAPAVEntity@@PAD@Z`). The reachability walk loses most module
bodies because IDA's second vtable starts at `0x100080c0` (the real boundary is
`0x100080a8` derived + `0x100080cc` base, 9 slots each) and because of one IDA
trap:

- **`0x10001db0` is not a function.** It is the 20-byte byte-index switch table
  of `ProcessMessage` (`types 0x385..0x398`), preceded by the 9-dword jump table
  at `0x10001d8c` and followed by NOP fill to `0x10001dd0`. IDA's procedure
  record starts at the table and spans 1911 bytes; Ghidra correctly starts the
  real slot-5 body at **`0x10001dd0`** (1879 B). The catalogue marks `f5` at
  `0x10001dd0`, so `marker_audit.py` reports one expected interior marker
  ("inside sub_10001DB0") and `ref_inventory --check-catalogue` reports no
  missing module body. The tables are documented in the catalogue comment.
- The other `unknown` rows (`0x10001000`, `0x10001030`, `0x10001120`,
  `0x10001130`, `0x10001140`, `0x100018a0`, `0x10001dd0`, `0x10002530`,
  `0x100026f0`) are real module bodies; the switch-table regions account for
  the two `gap-unexplained` spans (0 non-padding bytes).

| ref address | size | body | our symbol | raw row |
|---|---:|---|---|---:|
| 0x10001000 | 41 | `RECT_F::Offset` | `?Offset@RECT_F@@QAEXMM@Z` | 100 |
| 0x10001030 | 65 | `RECT_F::Floor` | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001080 | 61 | export `CreateEntity` (`new 0x28434`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x100010c0 | 5 | `Entity::ProcessMessage(unsigned char *)`, folded `xor eax,eax; ret 4` | `?ProcessMessage@Entity@@UAEJPAE@Z` (ICF survivor) | 100 |
| 0x100010d0 | 73 | `WS_LIST` scalar deleting dtor (releases `m_bg` via vapi 0xB4) | `??_GWS_LIST@@UAEPAXI@Z` | 100 |
| 0x10001120 | 8 | `Entity::Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001130 | 5 | `Entity::Realize`, folded `xor eax,eax; ret 8` | `?CreateState@Entity@@UAEKKK@Z` (folded with Entity::f4) | 100 |
| 0x10001140 | 5 | `Entity::ProcessMessage(dword,dword,dword)`, folded `xor eax,eax; ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001150 | 32 | `Entity` scalar deleting dtor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001170 | 848 | `Init` | `?Init@WS_LIST@@UAEHPAX@Z` | 100 |
| 0x100014c0 | 600 | `Draw` | `?Draw@WS_LIST@@QAEXXZ` | 100 |
| 0x10001720 | 369 | `Realize` (scroll repeat + draw + arrows) | `?Realize@WS_LIST@@UAEJKJ@Z` | 100 |
| 0x100018a0 | 1258 | `ProcessMessage(unsigned char *)` | `?ProcessMessage@WS_LIST@@UAEJPAE@Z` | 100 |
| 0x10001dd0 | 1879 | `ProcessMessage(dword,dword,dword)` (key/mouse wheel/select) | `?ProcessMessage@WS_LIST@@UAEJKKK@Z` | 100 |
| 0x10002530 | 215 | update hover face (box A, `+0x94`) | `?UpdateHoverFace@WS_LIST@@QAEXJ@Z` | 100 |
| 0x10002610 | 215 | update selected face (box B, `+0x154`) | `?UpdateSelectedFace@WS_LIST@@QAEXJ@Z` | 100 |
| 0x100026f0 | 333 | arrow rect offset + face copy | `?LayoutArrows@WS_LIST@@QAEXXZ` | 100 |
| 0x10002840 | 200 | draw arrow faces | `?DrawArrows@WS_LIST@@QAEXXZ` | 100 |

Vtables at **0x100080a8** (`WS_LIST`, 9 slots) and **0x100080cc** (`Entity`, 9
slots). Derived overrides: slot 0 deleting dtor, 1 `Init`, 4 `Realize`,
5 `ProcessMessage(dword,dword,dword)`, 6 `ProcessMessage(unsigned char *)`;
slots 2/3/7/8 are the folded Entity stubs. Both vtables 100%.

## Data

The reference module's literal block lives in `.data` at
`0x10009030..0x1000909b`, with duplicate literals kept separate (`"l"` x4,
`"lls"` x3, `"s"` x2). The source uses string literals; the catalogue marks
the 15 reference entries as `STRING` at their addresses (0 `GLOBAL`):
`"ws_background"` 0x9030, `"ll"` 0x9040, `"sline.tf"` 0x9044,
`"sline_gray.tf"` 0x9050, `"arrow_up.tf"` 0x9060, `"arrow_dn.tf"` 0x906c,
`"l"` 0x9078, `"l"` 0x907c, `"lls"` 0x9080, `"s"` 0x9084, `"s"` 0x9088,
`"lls"` 0x908c, `"l"` 0x9090, `"lls"` 0x9094, `"l"` 0x9098. `datacmp --all`
therefore reports **0 variables, 0 issues**; `STRING` markers are not
byte-compared by datacmp. There are no mutable module globals (all per-instance
state is in the `0x28434`-byte object).

## Contract facts

- Object **0x28434** bytes: `+0x004 m_id`, `+0x00C m_visible`, `+0x084 m_api`,
  `+0x088 m_service`, `+0x08C m_texGray` (`sline_gray.tf`), `+0x090 m_selected`,
  `+0x094 m_faceNormal[6]`, `+0x154 m_faceSelected[6]`, `+0x214 m_font`,
  `+0x218 m_fontDim`, `+0x21C m_count`, `+0x220 m_hover`, `+0x224 m_visibleRows`,
  `+0x228 m_first`, `+0x22C m_items[0x800][0x40]`, `+0x2022C m_rowRects[0x800]`,
  `+0x2822C m_rect`, `+0x2823C m_normRect`, `+0x2824C m_rowHeight`,
  `+0x28250 m_bg`, `+0x28254 m_flags`, `+0x28258 m_texNormal`, `+0x28260
  m_notifyId`, `+0x28264 m_owner`, `+0x28268 m_dragY`, `+0x2826C m_dragScroll`,
  `+0x28270/+0x28274` arrow textures, `+0x28278/+0x28288` up/down arrow rects,
  `+0x28298/+0x28358` arrow face arrays, `+0x28418/+0x2841C` scroll pressed,
  `+0x28420/+0x28424` repeat/delay counters, `+0x28428 m_inside`, `+0x2842C
  m_enabled`, `+0x28430 m_widget`. `m_rowHeight = size[0] * 0.0027` (screen
  size first dword from vapi 0x74).
- `CreateEntity` sets `m_count=0`, `m_owner=0`, `m_bg=-1`, `m_enabled=1` and the
  derived vptr.
- `Init`: v50(2)->v59 service; v13(0) widget; v29 screen size; v62(1,id,0);
  v35("ws_background",0x40,0) then event 0x38C("ll",0,0); zeroes `m_faceNormal`,
  fills all four 6-face boxes (u=0.99999f, v=0.5f, color 0xFFFFFF, back
  0xFF000000, same UV `a`/`b` pattern as WS_BACKGROUND), loads `sline.tf`,
  `sline_gray.tf`, `arrow_up.tf`, `arrow_dn.tf`.
- `ProcessMessage` (types 0x385/0x387/0x388/0x38A/0x38B/0x38D/0x392/0x398,
  index/jump tables at 0x10001db0/0x10001d8c): 0x398 sets `m_enabled` + event
  0x398; 0x38A sets `m_notifyId`/`m_owner`; 0x385 sets `m_flags` + event 0x385;
  0x38D sets `m_selected` and notifies owner with `"lls"` if `m_hover>=0` and
  owner; 0x392 clears count/first/selected; 0x387 copies payload rect to
  `m_normRect`, sends event 0x387 `"s",0x10`, scales/floors `m_rect`, zeroes
  both arrow rects via `memset` and fills right/bottom from `2*fontHeight`,
  calls `LayoutArrows`, computes `m_visibleRows` (flags&4 subtracts
  2*fontHeight, divisor fontHeight+4) and fills `m_rowRects` (top
  `i*(fh+4)+m_rect.top+4`, bottom `+fh+4`, flags&4 shifts both by 2*fh); 0x388
  clamps length to 0x103 into a 0x104 buffer; 0x38B appends item clamps 0x3F
  into a zeroed 0x40 slot up to 0x800 items and calls `UpdateHoverFace(m_hover)`.
- `ProcessMessage(dword,dword,dword)` (slot 5): 0x100 key `'.'` sends 0x396 with selected string; 0x201/0x202/0x204
  parse x=low16/y=high16 of lparam, update `m_inside` and send 0x397; 0x201
  scroll arrow press sets `m_scrollUp/DnPressed`, delay 500; 0x202 clears scroll
  flags, ignores arrow hits, finds hover row (`m_hover = m_first + i`), updates
  hover/owner 0x38D and selects; 0x204 inside sends owner 0x394 with selected;
  0x208 sets `m_dragY=HIWORD(lparam)` and toggles `m_dragScroll`; 0x20A wheel
  uses `(short)(wparam>>16) * -0.0083333338f`, shift x10, updates `m_first`
  and falls into the same hover-row scan; 0x200 only scans hover rows; default
  returns 0. Row hit tests are `x > left && x < right && y > top && y <= bottom`.
- `Realize`: drag-scroll advances by `(cursor.y - m_dragY)/50` (positive/negative
  loops), scroll buttons use delay 500 / repeat 25, then `Draw()` and
  `DrawArrows()` when `m_count >= m_visibleRows`.
- `LayoutArrows`: `m_upRect.Offset(m_rect.left+rowHeight, m_rect.top+rowHeight)`;
  `m_downRect.Offset(m_rect.right-m_downRect.right-rowHeight, m_rect.top+rowHeight)`;
  copies the rects into the two arrow face arrays (top/bottom minus nothing; y
  values direct).

## Residues (compiler tie-breaks, no missing statements)

No open residues: all 18 function rows are raw 100%.

1. **`WS_LIST::Init` closed raw 100 (2026-12-26).** One scheduler tie-break in
   196 instructions had placed `fmul qword ptr [0.0027]` after
   `mov edx,[ecx]` / `push edi`; changing the assignment from
   `m_rowHeight = (float)(size[0] * 0.0027);` to the implicit conversion
   `m_rowHeight = size[0] * 0.0027;` (same double multiply, same float store,
   matching the sibling `WS_VRADIO`/`WS_VMENU`/`WS_VCHECK` form) reproduces the
   reference schedule with the `fmul` before `mov edx`/`push edi`. `/Ow` closed
   the earlier scheduling differences.
2. **`WS_LIST::ProcessMessage` closed raw 100 (2026-12-25).** The last
   scheduler tie-break (`mov [ebp+0x224], ebx` after `call LayoutArrows`) closed
   by writing the pre-call arrow bottom expressions as `m_rowHeight * 2.0f`
   rather than `(m_rowHeight + m_rowHeight)`, matching the sibling
   `XWINDOWS/c_list.cpp` shape; the emitted instructions before and after the
   call are unchanged, but the scheduling window now emits the
   `m_visibleRows = 0` store immediately after the call. Jump-table indices
   (9 entries at 0x10001d8c), index table bytes (0x10001db0), all strings and
   all 370+ instructions match raw.
3. **`WS_LIST::f5` closed (raw 100, 2026-12-18).** Control flow, switch dispatch (0x202 split),
   calls, comparisons, events and field offsets match; remaining diff is
   register/stack-slot coloring:
   - reference stores mouse `y` into `[esp+0x14]` (the dead `msg` home slot)
     for cases 0x201/0x202/0x204 and the shared hover scan, ours uses
     `[esp+0x18]` (the `wparam` home slot) in those cases; case 0x20A matches
     at `[esp+0x14]`;
   - the row-scan loop index/pointer registers are swapped (`ecx`/`edx` vs
     `edx`/`ecx`), and the 0x202 owner-event argument setup uses `ecx` vs
     `eax` roles;
   - one extra cold epilogue copy and small compare/scheduling differences.
   Closed raw 100 (see the `f5` closure record below).
4. **`WS_LIST::LayoutArrows` closed raw 100 (2026-12-18).** Same two
   `RECT_F::Offset` calls and all 24 face-coordinate stores; 78 instructions /
   332 bytes, exact. The reference keeps `m_downRect.top`/`bottom` in x87
   through local floats (`fld`/`fst`, with a 4-byte `push ecx`/`pop ecx` spill
   slot) and schedules down-box y stores early; using the existing sibling
   `XWINDOWS/c_list.cpp` shape (`float downTop = m_downRect.top;` before face 0
   and `float downBottom = m_downRect.bottom;` before face 1) reproduces it
   exactly. `m_upRect` remains in GPR.

## Missed-method audit (2026-12-16)

- `python tools\recon\blindspots.py --module WS_LIST`: `gap-unexplained: 2`
  (0 with non-padding bytes), `0 strong` under outside-IDA starts (2 weak:
  `0x10001d8c` switch jump table, `0x10006b88` CRT).
- `python tools\recon\structure_audit.py --module WS_LIST`: module prefix
  `0x10001000..0x10002910` has one audit span, `0x10001d8a` (2 B, `padding`,
  `8b ff` alignment before the jump table); no `code`, `unclassified` or
  `structure_only_strong` start in the module range. The first `code` span is
  `0x10007001` (CRT `__seh_longjmp_unwind@4` jump table).
- `python tools\recon\marker_audit.py --module WS_LIST --verbose`: one code
  marker not on an IDA procedure start — `0x10001dd0` (`f5`), inside IDA's
  mis-started `0x10001db0` table record; expected and documented. Data markers
  in wrong section: 0.
- `python tools\recon\ref_inventory.py --target WS_LIST --check-catalogue
  reccmp\annotations\WS_LIST.cpp`: no missing module body.

## Next

Target is **closed**: `reccmp --nolib` Accuracy 100.00% / Progress 100.00%,
Implemented 18/18, and all 18 function rows are raw 100%.

## `f5` closed and target closure record (2026-12-18)

`WS_LIST::f5` is raw 100: 1879 bytes / 557 instructions, identical control flow,
registers, stack slots, calls and field offsets. Three clean source changes
closed it:

- `long x, y;` and `long count, i;` at function scope make VC6 use the dead
  `msg` home slot `[esp+0x14]` for `y` everywhere and the `lparam` home slot
  `[esp+0x1c]` for `x` in every case and the shared hover scan.
- The final `return 0;` of case 0x201 and the `return 0;` of case 0x204 use
  `goto done;` with a shared `done: return 0;` after the hover scan, restoring
  the reference x87-cleanup block before the common epilogue (and the 0x204
  inline epilogue) instead of the extra cold epilogue copy.
- In case 0x20A, `const long & visibleRows = m_visibleRows;` keeps the lvalue
  alias for the clamp condition (`m_first + visibleRows >= m_count`) and
  `m_count - visibleRows`, preventing C2 from canonicalizing the commutative
  add into the one-instruction `add`; this yields the reference
  `mov ecx,[esi+0x224]; mov ebx,[esi+0x228]; mov eax,[esi+0x21c];
  mov edx,ecx; add edx,ebx; cmp edx,eax; jl ...` schedule.

Verified after the changes: `reccmp --nolib` 18/18 Implemented, Accuracy
**98.41%** / Progress **98.41%**, `WS_LIST::f5` 100.00%, `datacmp` 0
variables / 0 issues (historical round; current report 100.00%, 18/18), `verexp` empty, 2 vtables 100%, `.text` `0x6302` both
sides, `blindspots` `gap-unexplained: 2 (0 with non-padding bytes)`, 0 strong
outside-IDA starts.


## `LayoutArrows` closure and target closure record (2026-12-18)

`WS_LIST::LayoutArrows` closed raw 100: 332 bytes (0x14d) / 78 instructions,
exact. Introducing the two local floats `downTop` / `downBottom` around the
down-face assignments (the same source shape already used by
`sd1_source/XWINDOWS/c_list.cpp`) makes VC6 keep `m_downRect.top`/`bottom` on
the x87 stack across the down-face stores (`fld`/`fst`/`fstp`) and allocate the
reference 4-byte `push ecx`/`pop ecx` spill slot for `downBottom`.

Verified after the change: `reccmp --nolib` 18/18 Implemented, Accuracy
**100.00%** / Progress **100.00%**, all 18 rows effective 100 (`Init` and
`ProcessMessage` each have one raw scheduler instruction), `datacmp` 0
variables / 0 issues (15 STRING markers), `verexp` empty, 2 vtables 100%, `.text` `0x62f2` equal
on both sides, `blindspots` `gap-unexplained: 2 (0 with non-padding bytes)`,
0 strong outside-IDA starts.

## `ProcessMessage` raw closure record (2026-12-25)

`WS_LIST::ProcessMessage` is now raw 100: 1258 bytes, 0 diff lines. The single
remaining scheduling difference put `mov [ebp+0x224], ebx` (`m_visibleRows=0`)
after the first four instructions following `call LayoutArrows`; changing the
two pre-call bottom calculations in case 0x387 from
`height2 - (m_rowHeight + m_rowHeight)` to `height2 - m_rowHeight * 2.0f`
(keeping the same `fadd st,st` encoding) reproduces the reference order while
leaving all other instructions unchanged. Verified after the change:
`reccmp --nolib` 18/18 Implemented, Accuracy **100.00%** / Progress
**100.00%**, `ProcessMessage` raw 100.00%, `Init` raw 100.00% (current report),
`datacmp --all` 0 variables / 0 issues (15 STRING markers), accepted vs analysis `.text` `0x62f2`
equal.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: WS_LIST: acc 100.00->99.97 (d=-0.03) rows=20->20 fc=18->18 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x100018a0 match WS_LIST::ProcessMessage(unsigned char *):1.0000->WS_LIST::ProcessMessage(unsigned char *):0.9950


## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **100.00%**, Progress **100.00%**, Implemented **18/18**; rows vs `baseline-batchG`: no score regression.
- `WS_LIST::ProcessMessage` restored by typed cursor pointer forms; row matches baseline.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `WS_LIST.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.


## P5 named constants

- Touched files: `WS_LIST.cpp`, `WS_LIST.h`.
- `WS_LIST_ROW_CAPACITY` and `WS_LIST_ITEM_TEXT_CAPACITY = 0x40` name both dimensions of `m_items` and `m_rowRects`; text lengths use `sizeof(m_items[0])`; J2 face loops use `sizeof`.

## Original bug fixes (2027-01-02)

- #110: added constructors and Init resets initializing m_current/m_flags/m_lastWidth for VMENU/VCHECK/VRADIO/LIST before any message.
- #111: negative signed payload lengths are clamped to zero before all memcpy/strncpy paths; HMENU/VCHECK/VRADIO existing CopyMessageText/clamp paths verified with negative tests.
- #319: mouse row scanning clamps count to min(m_count, m_visibleRows, row capacity) and validates computed hover top index.
- #320: SET_STRING calls UpdateHoverFace with relative visible-row index; face updaters bound against visibleRows.
- #321: NOTIFY_ACTION requires m_selected in [0, m_count) before indexing m_items and sending notification.
- #511: constructors and Init zero-initialize rects/clip/area/m_visibleRows/m_hover/row rects before SET_RECT or first mouse/string messages.
