# WSPOPUP - popup entity (first pass)

Status: **CLOSED** (2026-12-23). **39/39** catalogued module bodies
implemented and matched (`Implemented == function_count`); `datacmp`
**15 variables / 0 issues** (15 `GLOBAL` markers; 30 `STRING` markers,
including the `"\\"` string datum at `0x1000b030`);
`verexp` empty; all four vtables **100%**; PE structural audit clean in the
module range. All function rows are exact 100.00%.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented **39 / 39** (`function_count` 39) |
| exact rows | **39 / 39** function rows + **4 / 4** vtables at 100.00%; no open rows |
| `reccmp-datacmp --all --verbose` | **15 variables, 0 issues**, all 15 module GLOBAL markers MATCH; 30 STRING markers (including `0x1000b030`) |
| `reccmp-verexp` | empty |
| `reccmp-vtable` | **4 tables, 100%** (`0x1000a0d8` `IDF`, `0x1000a0e0` `WSPOPUP2`, `0x1000a104` `Entity`, `0x1000a128` `WSPOPUP`) |
| `build_debug_vc6.py` | `.text 0x8960 bytes on both sides` (accepted vs analysis) |
| `.text` | ref **0x898c**, accepted/analysis **0x8960** (-0x2c) |
| `.rdata` | ref **0xb50**, accepted **0xb60** (+0x10), analysis **0xb70** (+0x20 debug directory) |
| `.data` | ref virtual size **0x24c18**, accepted/analysis **0x34d8**; module initialized block **0x1c8 bytes byte-identical** at ref/accepted `0x1000b030..0x1000b1f7`; size difference is BSS/CRT-library closure |
| `.reloc` | ref **0xbda**, accepted/analysis **0x84e** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472, `CL` 12.00.8168, `LINK` 6.00.8447) + RTM `VC98\LIB`, `/ML`; **7** module TUs (`0x0b/8447` x7, matching ref x7); 8 Rich entries ref / 7 ours; **LIB-DIFF** (ref-only `0x0c1c7b` x2; count diffs `0x10000` 61/51, `0xa1fe8` 85/70, `0xe1c83` 16/15) |
| target flags | `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Gy","/Ow"]` in `tools/recon/targets.json` |
| structure audit | module range `0x10001000..0x10002be0` (first module FUNCTION through before first LIBRARY body `_floor` 0x10002be0): **no span_classes entries** (first whole-image span is CRT at `0x10002d10`); `structure_only_strong` empty, 0 strong; 3 outside-IDA starts (`0x100028b4` ProcessMessage jump table data, `0x100046f0`, `0x10008607`, all CRT data/code or data); `code_span_starts` only CRT `0x1000962d` |
| `blindspots` | `gap-unexplained: 1 (0 with non-padding bytes)`; 3 outside-IDA starts **0 strong**; Ghidra 189 procedures, 189 same-start, 23 IDA-only, 0 Ghidra-only; 207 IDA starts reached / 205 confirmed |
| marker audit | **57** code markers, 57 on proc start, 0 not-start; 57 / 212 proc starts marked; data-side markers in wrong section 0 |

## Inventory and catalogue

`ref_inventory.py`: **212** bodies, **3 module**, **175 library**, **34
unknown**; export `0x10001ab0` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). The
name heuristic misclassifies the module bodies as unknown/library; all **39**
real module bodies are catalogued with `FUNCTION`/`SYMBOL` markers and
implemented. `ref_inventory.py --check-catalogue
reccmp/annotations/WSPOPUP.cpp` reports `module bodies: 3, marked: 57` and no
missing module body.

The catalogue has **39 FUNCTION**, **18 LIBRARY** (including
`__DllMainCRTStartup@12`, `_DllMain@12`, CRT `floor/sprintf/sscanf/ftol/
__chkstk/malloc/free/operator new/delete/strlen/memcpy/strcpy/strcat/memset/__strcmpi`),
**15 GLOBAL**, **30 STRING**, and **4 VTABLE** markers (57 code markers).

Folded/ICF names used in the catalogue are the PDB survivors:
`??_GWSPOPUP2@@UAEPAXI@Z` for ref `0x10001b70` (report row `WSPOPUP`
scalar deleting destructor; both `WSPOPUP` and `WSPOPUP2` destructors fold
there); `??_GIDF@@UAEPAXI@Z` at `0x10001510`; and the shared `Entity` folded
bodies at `0x10001b10` `?ProcessMessage@Entity@@UAEJKKK@Z`, `0x10001b20`
`?f2@Entity@@UAEKK@Z`, `0x10001b30` `?Init@Entity@@UAEHPAX@Z`, `0x10001b40`
`?CreateState@Entity@@UAEKKK@Z`, `0x10001b50` `??_GEntity@@UAEPAXI@Z` (report
row names `Entity::ProcessMessage(...)`, `Entity::Init`, `Entity::Realize`,
`Entity::scalar deleting destructor`).

| ref address | size | body | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 65 | `RECT_F::Floor` | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001050 | 67 | `PANEL` ctor (zero owner/handle/rectA) | `??0PANEL@@QAE@XZ` | 100 |
| 0x10001080 | 334 | `PANEL::Setup` (6-face panel vertices/UVs/color) | `?Setup@PANEL@@QAEKJUtagRECT@@PAVSERVICE@@@Z` | 100 |
| 0x100011d0 | 334 | `PANEL::SetupTextured` (Setup + B/C rects + UVs) | `?SetupTextured@PANEL@@QAEKJUtagRECT@@PAVSERVICE@@00@Z` | 100 |
| 0x10001320 | 173 | `PANEL::SetRect` (update A rect, vertices, owner draw) | `?SetRect@PANEL@@QAEXPAUtagRECT@@@Z` | 100 |
| 0x100013d0 | 1 | empty `LOCALIZED_PATH` dtor | `??1LOCALIZED_PATH@@QAE@XZ` | 100 |
| 0x100013e0 | 213 | `LOCALIZED_PATH` ctor (cwd + dir + file, interface.ini, language) | `??0LOCALIZED_PATH@@QAE@PBD00@Z` | 100 |
| 0x100014c0 | 67 | `IDF` ctor | `??0IDF@@QAE@XZ` | 100 |
| 0x10001510 | 121 | `IDF` scalar deleting destructor | `??_GIDF@@UAEPAXI@Z` | 100 |
| 0x10001590 | 100 | `IDF::~IDF` | `??1IDF@@UAE@XZ` | 100 |
| 0x10001600 | 198 | `IDF::Open` | `?Open@IDF@@UAEHPBD@Z` | 100 |
| 0x100016d0 | 94 | `IDF::Close` | `?Close@IDF@@QAEXXZ` | 100 |
| 0x10001730 | 208 | `IDF::LoadIndex` | `?LoadIndex@IDF@@QAEHXZ` | 100 |
| 0x10001800 | 466 | `IDF::LoadRecord` (32-entry cache + record read) | `?LoadRecord@IDF@@QAEHH@Z` | 100 |
| 0x100019e0 | 81 | `IDF::FindRecord` (signed-char hash lookup) | `?FindRecord@IDF@@QAEHPBD@Z` | 100 |
| 0x10001a40 | 104 | `IDF::FindField` (`_strcmpi` field scan) | `?FindField@IDF@@QAEPBDHPBD@Z` | 100 |
| 0x10001ab0 | 101 | `CreateEntity` (`new WSPOPUP` + inlined ctor) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001b10 | 5 | `Entity::ProcessMessage(dword,dword,dword)`, folded ret 0C zero stub | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001b20 | 5 | `Entity::ProcessMessage(unsigned long)`, folded ret 4 zero stub | `?f2@Entity@@UAEKK@Z` | 100 |
| 0x10001b30 | 8 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001b40 | 5 | `Entity::Realize`, folded ret 8 zero stub | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001b50 | 32 | Entity scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001b70 | 101 | folded `WSPOPUP`/`WSPOPUP2` scalar deleting destructor | `??_GWSPOPUP2@@UAEPAXI@Z` | 100 |
| 0x10001be0 | 188 | `WSPOPUP` ctor (vptrs, zero rect/items, arial name, defaults) | `??0WSPOPUP@@QAE@XZ` | 100 |
| 0x10001ca0 | 337 | `WSPOPUP::InitResources` (screen size, font object, font APIs) | `?InitResources@WSPOPUP@@QAEKXZ` | 100 |
| 0x10001e00 | 511 | `WSPOPUP::Init` (contexts 2/1, panel texture/setup, class list) | `?Init@WSPOPUP@@UAEHPAX@Z` | 100 |
| 0x10002000 | 555 | `WSPOPUP::Draw` (panel set/rect, centered shadow+text list) | `?Draw@WSPOPUP@@QAEXXZ` | 100 |
| 0x10002230 | 157 | `WSPOPUP::CheckScroll` | `?CheckScroll@WSPOPUP@@QAEHXZ` | 100 |
| 0x100022d0 | 335 | `WSPOPUP::UpdateScroll` | `?UpdateScroll@WSPOPUP@@QAEXK@Z` | 100 |
| 0x10002420 | 15 | `WSPOPUP::Execute` | `?Execute@WSPOPUP@@UAEJK@Z` | 100 |
| 0x10002430 | 159 | `WSPOPUP::Realize` (timer scroll/notify + draw) | `?Realize@WSPOPUP@@UAEJKJ@Z` | 100 |
| 0x100024d0 | 140 | `WSPOPUP::SetScroll` | `?SetScroll@WSPOPUP@@QAEXH@Z` | 100 |
| 0x10002560 | 851 | `WSPOPUP::ProcessMessage` (types 12, 13, 14, 19, 28, 36, 0x392, 0x399) | `?ProcessMessage@WSPOPUP@@UAEJPAE@Z` | 100 |
| 0x100028e0 | 236 | `WSPOPUP2::Init` (same Init + second class register) | `?Init@WSPOPUP2@@UAEHPAX@Z` | 100 |
| 0x100029d0 | 230 | `WSPOPUP_FONT` ctor | `??0WSPOPUP_FONT@@QAE@PAVVAPI@@PAX@Z` | 100 |
| 0x10002ac0 | 116 | `WSPOPUP_FONT::~WSPOPUP_FONT` | `??1WSPOPUP_FONT@@QAE@XZ` | 100 |
| 0x10002b40 | 26 | `WSPopupFontInit` | `?WSPopupFontInit@@YIHPAX@Z` | 100 |
| 0x10002b60 | 7 | `WSPopupFontSetMode` | `?WSPopupFontSetMode@@YIXH@Z` | 100 |
| 0x10002b70 | 22 | `WSPopupFontSetScale` | `?WSPopupFontSetScale@@YGXMM@Z` | 100 |
| 0x1000a0d8 | - | vtable `IDF` | VTABLE | 100 |
| 0x1000a0e0 | - | vtable `WSPOPUP2` | VTABLE | 100 |
| 0x1000a104 | - | vtable `Entity` | VTABLE | 100 |
| 0x1000a128 | - | vtable `WSPOPUP` | VTABLE | 100 |

Seven translation units reproduce the reference's seven module objects and
their data/literal order: `a_rect_f.cpp` (`RECT_F::Floor`), `b_panel.cpp`
(panel), `c_path.cpp` (path helper), `d_idf.cpp` (IDF parser plus the
unreferenced shared-parser constants), `e_wspopup.cpp` (`WSPOPUP` and
`CreateEntity`/message/data), `f_wspopup2.cpp` (`WSPOPUP2::Init` and its
strings), `g_font.cpp` (font manager + path/language data and globals).
Header `WSPOPUP.h` defines the complete 0x4434 object layout and 0x222C0 IDF
member layout.

## Object layout and data facts

- `WSPOPUP : public Entity, public ENTITY_BASE_FIELDS` is `0x4434` bytes; the
  shared prefix covers +0x004..+0x083 (`m_id`/`m_serviceId`/`m_flags`), `m_api`
  at +0x84, `m_service`
  +0x88, `m_api2d` +0x8C, `m_rect` RECT_F at +0xA8, `m_fontObj` +0x42E8,
  scroll state +0x4304..+0x4324, `PANEL m_panel` at +0x432C (0xF8),
  `m_panelRect` at +0x4424. `WSPOPUP2 : public WSPOPUP` overrides only `Init`.
- `PANEL` (`0xF8`) is `{ SERVICE *owner; TEXTURED_FACE face[6];
  long handle; RECT rectA, rectB, rectC; }`; six faces are two triangles at
  +0x04..+0x64; same layout/shape as `MESSAGE_TERMINAL`'s `MT_PANEL`.
- `IDF` (`0x222C0`) is the binary IDF reader: 12-byte header, field
  array 32 x 132 bytes, 32-entry record cache, `m_hFile` +0x221A0,
  `m_filename[MAX_PATH]` +0x221AC, `m_offsets` +0x222B0, `m_keys` +0x222B4.
  `FindRecord` hash is signed-char `hash += name[i]; hash += hash << i;`.
- `WSPOPUP_FONT` (`0x9FD6C`) holds `m_api`, `m_api2d`, GDI handles at +0x08/
  +0x0C, glyph scale +0x14, path +0x34, 195 entries of `0xD0C` bytes at
  +0x140, and `m_count` at +0x9FD68. `WSPopupFontInit` fills the 0x400-entry
  table with `-1234`; destructor deletes entries then releases handles/path.
- `LOCALIZED_PATH` (`0x700`) builds cwd + `\` + dir + file, copies `lang` into
  `m_language` and formats `RESOURCE\TEXTS\%s\INI\interface.ini` into
  `m_interface`; the font ctor passes the zero-initialized `g_language[0x100]`
  (ref `0x1000bf44`), not the unreferenced `"seadogs"` constant at
  `0x1000b1d8`.
- `WSPOPUP::ProcessMessage` handles message types `19` (scroll + state),
  `14` (rect + optional `resource\worlds\wspopup.idf` font/color/antialias
  fields when id > 0x14), `13` (append string to 16x0x400 item list),
  `12` (scroll close/notify), `28`, `36` (scroll mode/timings), `0x392`
  (clear items), `0x399`. It uses typed `WSPOPUP_MESSAGE_CURSOR` over
  `message->reserved` and returns -1 for null message.
- Module `.data` globals reproduce the reference initialized block byte for
  byte, including the otherwise unreferenced IDF parser constants
  (`0x1000b058..0x1000b0c0`) and font/global constants
  (`0x1000b1e0..0x1000b1f4`), plus BSS `g_language[0x100]`,
  `g_fontTable[0x400]`, `g_fontApi2d`. All 15 GLOBAL markers match
  in `datacmp`; the `0x1000b030` `"\\"` datum is catalogued as a STRING
  marker. Addresses of BSS/CRT objects differ because the linked CRT library
  closure differs (`LIB-DIFF`).

## Closed rows

1. **`WSPOPUP::Init` closed to 100.00%** (511 B, frame 0x28). The reference
   builds the three panel rects from one zeroed source template:
   `RECT panelRectC; memset(&panelRectC, 0, sizeof(panelRectC));`
   `panelRectC.right = 256; panelRectC.bottom = 52;`, then
   `RECT panelRectB = panelRectC; panelRectB.bottom = 64;`, then
   `RECT panelRectA = panelRectC; panelRectA.bottom = 50;`,
   `m_panelRect = panelRectA;`. The copies leave the two full `{0,0,256,52}`
   RECT stack homes seen in the reference, and `memset` (inlined by VC6)
   supplies the duplicate zero stores and register allocation; declaring
   `panelRectB` before `panelRectA` matches the reference store schedule.
   Command line signature offsets, calls, branches and all live stores match
   byte-for-byte.

Closed by literal `strcat` (2026-12-17): `LOCALIZED_PATH::LOCALIZED_PATH` reaches
100% (213 B, 88/88 instructions). Replacing the manual `strlen` plus two byte
stores with `strcat(m_path, "\\")` makes VC6 emit the reference `repne scasb`
followed by the single word store `mov ax, word ptr ["\\"]; mov [edi-1], ax`.
The separate `static char g_slash[2]` definition is removed; the datum at
`0x1000b030` is the `"\\"` string literal and its catalogue marker is a
`STRING` entry (15 GLOBAL variables remain, all matching in `datacmp`; 30 STRING markers).

Closed by standard error-exit `goto fail` (2026-12-17): `IDF::Open`
reaches 100% (198 B, 70/70 code instructions). Routing the null-handle check
and failed `ReadFile` through a shared `fail: return 0;` block (the same
idiom accepted for `CHARACTER_IDF::Open`) produces the reference `test; je`
branch to a single tail-merged `xor eax, eax; pop; pop; ret 4` epilogue;
`LoadIndex` failure keeps its direct `return 0` branch.

Closed by early-return case and `__chkstk` catalogue marker (2026-12-17):
`WSPOPUP::ProcessMessage` reaches 100% (851 B, all 245 instructions and both
jump-table shapes exact). Changing only the type-14 arm's `break;` to
`return 0;` (semantically identical: all exits share the destructor epilogue)
prevents VC6 from shrink-wrapping `push esi`/`push edi` past the null check, so
the reference prologue pushes `ebx/ebp/esi/edi` together before the inlined
`IDF` ctor; every other case keeps `break;` and the shared final
`return 0;`. The remaining call diff was the reference CRT helper at
`0x10002e40`, now catalogued as `LIBRARY ... SYMBOL // __chkstk`.

Closed by combined short-circuit conditions and case braces (2026-12-17):
`WSPOPUP::CheckScroll` reaches 100% (157 B, 46/46 instructions and all relative
targets exact). Merging each case's two tests into one
`if ((state > 0 && ...) || (state < 0 && ...)) return 1;` produces the
reference single shared `mov eax, 1; add esp, 8; ret` tail block instead of
our earlier duplicate inline return for case 2. Wrapping the case bodies in
`{ ... }` keeps the function out of `/Ob2` inlining into `UpdateScroll`, so
the standalone symbol and reference `sub esp, 8` frame remain. `.text` shrinks
from `0x8820` to `0x8810`.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `_strncat` (`strncat.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0x8940` accepted/analysis vs ref
`0x898c`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: WSPOPUP: acc 100.00->99.82 (d=-0.18) rows=43->43 fc=39->39 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10002560 match WSPOPUP::ProcessMessage:1.0000->WSPOPUP::ProcessMessage:0.9289


## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **100.00%**, Progress **100.00%**, Implemented **39/39**; rows vs `baseline-batchG`: no score regression.
- `WSPOPUP::ProcessMessage` restored by typed cursor pointer forms; row matches baseline.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `c_path.cpp`, `d_idf.cpp`, `e_wspopup.cpp`, `g_font.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Batch I review fixes (2026-12-31)

- `WSPOPUP/e_wspopup.cpp`: `MSG_ENGINE_SET_PARAMETER` text length cap uses `(long)sizeof(m_items[m_count])` and `- 1` (1024/1023) instead of `0x400`/`0x3FF`; reference `0x100027c1` compares `400h` and clamps to `3FFh`, rows unchanged.


## P5 named constants

- Touched files: `b_panel.cpp`, `g_font.cpp`.
- `g_font.cpp` adds `WSPOPUP_FONT_CAPACITY = 0x400` for `g_fontTable`; J2 panel face loop uses `sizeof`.

## Style-rule audit (WSPOPUP)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-08).
- Scanner: `python tools\recon\style_rules_scan.py --module WSPOPUP --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=1 (r8 1) -> after candidate=0 (documented layout placeholder exception); fixed 0, documented layout exception 1. Final global scan candidate 413; WSPOPUP candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-7 | 0 | 0 | - | - |
| 8 magic/capacity | 1 | 1 | exception 1 (layout placeholder) | `WSPOPUP.h:55` `byte m_tail[0xC04]` -> `byte m_unk_tail[0xC04]`; unreferenced tail before `m_count` (`notes/wspopup.md:121-124`); scanner now `likely_exempt` (`allowed_unk_placeholder`/`layout_placeholder_array`) |

- Retained exceptions (documented in 8.69): `WSPOPUP.h:55` `m_unk_tail[0xC04]` layout placeholder.
- Original-engine bug references: none new (existing #111 preserved); GOG patches: none.
- Cross-module checks: `WSPOPUP.h` changed, included only by WSPOPUP sources; only WSPOPUP rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x8960` bytes on both sides.
  - reccmp --nolib: 39/39 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 4/4 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.


## Develop cleanup (2027-01-02)

- Screen-size pair uses `WSPOPUP_SCREEN_SIZE_COMPONENT_COUNT`; `WSPOPUP` rebuilds clean.

## Original bug fixes (2027-01-02)

- #111: negative signed payload lengths are clamped to zero before all memcpy/strncpy paths; HMENU/VCHECK/VRADIO existing CopyMessageText/clamp paths verified with negative tests.
- #262: WSPOPUP constructor initializes m_fontObj and other fields; destructor guards null m_api.
- #263: the reference unconditionally overwrote `m_fontName` with "times new roman" after parsing; this fix deliberately preserves the parsed IDF font name (`logbook_italic` in `wspopup.idf`, field is not read for rendering), with bounded `%s` scan and NUL termination; covered by `group3_wspopup_font_field_is_preserved_from_idf`.
- #264: WSPOPUP_FONT initializes all fields before API guard, checks m_api before GetService, and destructor guards m_api2d.
- #483: Close/destructor ignore null/INVALID_HANDLE_VALUE, Open closes on ReadFile/LoadIndex failure and resets handle, LoadIndex clears dangling arrays on failure.
- #484: LoadRecord rejects negative indices and updates m_currentRecord on cache hits.
- #485: Draw returns early when GetCamera(0) returns null.
- #486: WSPOPUP2::Init returns 0 when InitResources fails.
