# INTRODUCTION - first-pass reconstruction

Status: **IN PROGRESS** (2026-12-26). All module bodies are implemented and
matched (`Implemented == function_count`, **81/81**), module data is annotated
and `datacmp` reports **32 variables / 0 issues**, `verexp` is empty, all
**5/5 vtables are 100%**, missed-method audit is clean/documented, and
`.text` accepted == analysis (`0xbfb0`). `reccmp --nolib` reports Accuracy
**99.891335%**, Progress **99.891335%**; **79 of 81** function rows are
raw-exact (100.00%), the remaining 2 raw non-exact rows are compiler
register/scheduling/FP tie-breaks (no missing statements, handlers or
bodies).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.891335%** (reported 99.89%), Progress **99.891335%** (reported 99.89%), Implemented **81/81** (79 raw-exact function rows + 5/5 vtables 100%) |
| `datacmp --all` | 32 variables, 0 issues, all MATCH |
| `verexp` | empty |
| `vtable` | **5/5** tables 100%: `INTRODUCTION`, `Entity`, `IDF`, `CControl`, `CEdit` |
| `.text` | accepted == analysis `0xbfb0` (`build_debug_vc6.py`; reference `.text` virtual size is `0xbfda`; size is not an acceptance gate) |
| toolchain | VS6 **SP3** `C2` 12.00.8447 (`0x0b/8447` module objects x14 in ref; our 10 TUs), RTM `VC98\LIB` CRT (`0x0a/8168`); `/ML`, target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; fingerprint **LIB-DIFF** (ref-only product 12 build 7291 x3, ref has 4 more module objects) |
| audit | `blindspots`: 0 blind, documented-unannotated 2 (`0x10004ba6`, `0x100022fe`), `gap-unexplained` 0 (0 with non-padding bytes), outside-IDA 3 weak / **0 strong**; `structure_audit`: no `code`/`unclassified`/strong span in the module code range `0x10001000..0x100069f3` (only the 3-byte `0x10004b4d` padding span); code/unclassified spans are all in the CRT region `>= 0x10006ca5` |

## Source layout

Ten translation units under `sd1_source/INTRODUCTION/`:

- `0_data.cpp` + `data_externs.h` - 198 reference-order strings/arrays
  (including OLD-only `aImage` at `0x1000e138`, the four unnamed `%f`
  literal arrays, slash/hash/at/dead-format literals), plus initialized and
  BSS module state (`g_surfaceDefault`, `g_unkE834`, `g_unkE838`, `g_scaleX`,
  `g_scaleY`, `g_curSurface`, `g_imageCachePrefix`,
  `g_ptr414..420`, `g_defaultStrings`, `g_conv434..474`, `g_emptyLang`,
  `g_cacheNames[1024][128]`, `g_surfaces[1024]`, `g_surfaceCount`,
  `g_api2dGlobal`, `g_cacheTag`). `g_unkE834`/`g_unkE838` are the two
  unreferenced `3000` initialized dwords in the reference `.data`; they are
  included so the raw module data matches.
- `a_intro.cpp` - `CreateEntity`, `INTRODUCTION` scalar deleting dtor,
  `Init`, `Realize`, `Execute`, `LoadConfig`, `LoadRecord`,
  `ProcessMessage(unsigned char *)`, `ProcessMessage(unsigned long, unsigned
  long, unsigned long)`, `LoadTextResource`.
- `b_idf.cpp` - `IDF` ctor/dtor/scalar deleting dtor, `Open`, `Close`,
  `LoadIndex`, `LoadRecord`, `FindRecord`, `FindField`.
- `c_loader.cpp` - `WORLD_DATA` ctor/dtor and all resource loaders.
- `d_element.cpp` - `CControl` methods.
- `e_textbox.cpp` - `CEdit` methods (including `OnNotify`).
- `f_path.cpp` - `FindMarker`, `LOCALIZED_PATH` ctor/dtor, `ResolveIni`,
  `ResolveAt`, `GetString`, `NullSub1`.
- `g_font.cpp` - wrapper/font methods and text drawing helpers.
- `h_util.cpp` - API2D/surface globals, `ClipRects`, `BlitSurface`,
  `BlitRect`, plus the three OLD-only functions
  `LoadCachedImage`, `ClipScreenRects`, `BlitImage`.
- `i_drawtext.cpp` - varargs `IntroDrawText`.

## INTRODUCTION vs INTRODUCTION_NEW (all verified against OLD ref)

- Strings/data: OLD has no `aNavigator`, `aLl`, `aLl_0`; it has OLD-only
  `aImage` at `0x1000e138` and OLD-specific `.data` layout/addresses
  (`g_surfaceDefault` `0x1000e830`, `g_scaleX` `0x1000e83c`, `g_conv434`
  `0x1000f448`, `g_surfaceCount` `0x10030490`, `g_api2dGlobal` `0x10031b9c`,
  etc.).
- Scalar deleting dtor `0x100010a0`: no `free(m_textBuffer)` call; implicit
  `WORLD_DATA::~WORLD_DATA` only.
- `Init`: initial `m_elapsed = 1500.0f` (0x44BB8000), no `m_shade = 255`, no
  `m_navId`/`m_surfaceId` (`v42`/`v46 0x7EE` absent). Tail stores
  `m_fadeA=0`, `m_fadeB=1`, `m_colB=0`, `m_colA=1`, `m_state=1`,
  `m_elapsed=1500`, `m_fade=1`, `m_baseAlpha=1.2`, then
  `srand(GetTickCount())`, `m_lastTime=GetTickCount()`,
  `m_scroll=0`, `m_scrollDelay=0`.
- `Realize`: state `-1` uses `m_dispatch->Send_Command(0xBBE,5,0,0)` (not `Send_Message`/0xBC3)
  and has no `Send_Message(2030,...)`; state `1` has no `g_api2dGlobal->v05` clearing
  calls and no `Send_Message(34,0,1,0)`, calls `m_api->v77(2,0)` then uses
  `m_api2d->v13(m_surfaceB)` / `m_api2d->v12(m_surfaceB,hdc)` directly;
  scroll end sets `m_state=-1`, `m_elapsed=1500.0f`, `m_api->v77(2,0)` (no
  `Send_Message(34,0,2,0)`); pending stop uses `m_dispatch->Send_Message(3002,5,0,0)`.
- `LoadRecord`: after music lookup looks up `aImage`, calls
  `LoadCachedImage(field, g_imageCachePrefix)` and blits the image into
  `m_surfaceA` and `m_surfaceB` via `BlitImage(..., &m_clientRect, 0,0,0)`
  before the text block. The local `int image;` is loaded uninitialized on
  the no-image path in the reference (`mov ebx,[esp+10h]`); the source keeps
  this exact reference shape (original UB/bug) to reproduce the body.
- `ProcessMessage(unsigned long, unsigned long, unsigned long)`: `0x100` accepts `13`, `27`, `32` (CR/LF, ESC, space); `0x100`/`0x202`
  set `m_elapsed=1500.0f` and call only `m_api->v77(2,0)` (no
  `v46(0x22,0,2,0)`); `0x20A` scroll formula unchanged.
- New OLD-only bodies:
  - `LoadCachedImage` `0x10006300` (`int __fastcall(const char*,const char*)`):
    copies 2-byte `g_cacheTag`, zeroes 253 bytes, `strcat` prefix then name;
    empty key returns `-1`; scans `g_cacheNames[0..g_surfaceCount)` with
    `FindMarker(g_cacheNames[i], key)`; cache miss calls API2D `v03(key)`,
    returns `-1234` if `<0`, otherwise appends handle to `g_surfaces`,
    copies key to `g_cacheNames[index]`, increments `g_surfaceCount`.
  - `ClipScreenRects` `0x10006510`: fixed screen bounds from `g_scaleX*800+0.3`
    / `g_scaleY*600+0.3`, scales/clamps destination rect and adjusts source
    rect by left/top/right/bottom edge cases.
  - `BlitImage` `0x10006870`: if `surface >= -2 && image >= 0`, reads source
    rect with API2D `v07(image,&src)`, offsets destination rect, calls
    `ClipScreenRects(&src,rect)`, then API2D `v05(0,surface,image,rect,&src,flag)`.
- `0x10004ba0` `CEdit::OnNotify` real body (IDA split its tail as
  `sub_10004BA6`) is marked at `0x10004ba0`. The folded
  `CControl::Update`/`OnNotify`/`NullSub1` 1-byte `ret` body is
  catalogued at `0x10004250` with the PDB's current source-level name
  `CControl::OnNotify` (matching `reccmp-vtable`'s resolved slot name);
  see review note below.

## Residues (compiler tie-breaks, not unfinished bodies)

All 81 module bodies are implemented and matched. Two raw non-exact rows
remain (`INTRODUCTION::LoadConfig` and `LOCALIZED_PATH::ResolveAt`); the entries
below record the exact closures and the remaining ResolveAt tie-break:

- `Layout` `0x100044a0` is exact (100%): REA confirmed the reference walks
  `m_lines` through a running `TEXT_LINE *outLine` pointer (width field
  centered) rather than indexing by `lineIndex`; the word-break pass uses
  `while (1)` with an explicit `if (breakCount <= 0) break;` after the
  decrement so early breaks share the post-loop `if (breakCount > 0)` check
  while the normal exit goes straight to the fallback trim; the trim
  `while (charCount && lineWidth > maxWidth)` sits outside the
  `if (charCount > 0)` guard so the `test edi/je` remains; `lineIndex` is
  initialized after `line[0] = 0`, `breakScan` is declared before
  `breakCount`, and `++lineIndex` precedes `++outLine`. This reproduces the
  reference frame slots, control flow and register assignment without gotos.
- `FONT::BlendSurfaces` `0x100054d0` is exact (100.00%): functional
  identity checked against REA IDA/Ghidra disassembly (659 bytes): `LockSprite`
  source/destination, `GetSpriteRect` byte pitches, flipped-screen 565 vs 555
  shift/mask and `m_avgR/G/B` fill-color selection, then the two-row 16-bit
  lane blend loop (`(p0 | p1) != 0`, fill zero 16-bit lanes, low/high/green
  channel averages, two source rows per destination row) and both
  `UnlockSprite` calls. The reference loop is the same hand-written pixel-loop
  `__asm` block as the sibling `BlendSurfaces` bodies (`TWN_FONT`,
  `MenuFont`, and the verified copies in `INTRODUCTION_NEW`/`MAP`/`STATUS`/
  `RANSACK`), with the reference's 16-bit `neg cx` lane masks, per-row
  `push/pop` row-base saves and global scratch state; the C setup uses the
  inverted `if (!m_hasAvg)` branch form to match the reference branch layout,
  and `g_blendRow = 0` is emitted at the start of the `__asm` block. The
  inline-assembly exception is **user-approved 2026-12-25** (see `AGENTS.md`
  rule 4; same approval as `TWN_FONT::BlendSurfaces`, `MenuFont::BlendSurfaces`
  and `SaveSurfaceAsTga`). Re-measured Accuracy/Progress **99.52% / 99.52%**,
  Implemented **81/81**, 77 raw-exact function rows, 5/5 vtables 100%,
  `datacmp` 32 variables / 0 issues,
  `verexp` empty, `.text` parity `0xbfd0`; `method_queue.py refresh` drops the
  row from the queue. Naming recheck: no reference INTRODUCTION DLL string
  mentions `BlendSurfaces` or its local names; the decorated symbol
  `?BlendSurfaces@FONT@@QAEXHH@Z` and semantic parameter names
  `(destSurface, srcSurface)` are retained.
- `IntroDrawText` `0x10005c80` is exact (100.00%): the reference body is the
  same text-draw shape as `MAP` `MapDrawText` (`sd1_source/MAP/4_font.cpp`).
  After `CreateSprite(&textRect)`, both rects copy from `textRect`
  (`drawRect = textRect; positionRect = textRect;`), then `drawRect` is
  converted in place (`drawRect.right -= drawRect.left; drawRect.left = 0;
  drawRect.bottom -= drawRect.top; drawRect.top = 0; drawRect.right +=
  drawRect.right; drawRect.bottom += drawRect.bottom;`) and the two guards
  test `drawRect.right` / `drawRect.bottom`. The earlier `2 * (...)` result
  local forced `shl` and four extra copy instructions; dropping the local
  return value and using the in-place `+=` shape reproduces the reference
  `add eax,eax` / `add edx,edx` schedule and all 318 instructions with an
  empty diff. Naming rechecked: no reference INTRODUCTION DLL string names
  `IntroDrawText` or its locals; the decorated symbol
  `?IntroDrawText@@YAJPAVFONT@@PADHHHHHHK1ZZ` and semantic parameter
  names are retained.
- `ClipScreenRects` `0x10006510` is exact (100%): its REA IDA body is
  instruction-identical to `MapClipScreenRects` (same frame `0x28`, register
  roles and x87 sequence). The source uses the same shape (single-precision
  `float` `scaleX`/`scaleY`, no double casts, `width = dst->right - dst->left`
  and `height = dst->bottom - dst->top`, scale base expressions
  `g_scaleX * 800.0f + 0.3f` / `g_scaleY * 600.0f + 0.3f`) and reproduces the
  reference 104-instruction body with an empty diff. Naming rechecked: no
  reference string names `ClipScreenRects` or its parameters;
  `src`/`dst` match the reference argument roles.
- `ClipRects` `0x10006660` is exact (100%): load all four `clipRect` edges,
  then the dst/src fields, and compute `srcScaleX` between the src right/left
  loads and the src bottom/top loads with single-precision expressions and no
  double casts; width/height and the scale denominators use the cached locals
  (`dstWidth = dstRect->right - dstLeft`, etc.) and no `origDstLeft` variable is
  needed. The split `src` load order reproduces the reference frame slot order
  and register allocation. Naming rechecked: no reference string names
  `ClipRects` or its parameters; `srcRect`/`dstRect`/`clipRect` match the
  reference argument roles.
- `ResolveIni` `0x10004e80` is exact (100.00%): the shared sibling source
  shape uses the file-local `static __inline char *ExtractIniToken(const
  char *, char *, const char *)` helper (inline expansion, no standalone
  symbol), initializes `cursor = source` after the `destination` clear and
  before `FindMarker(source, g_iniHashMarker)`, stores `const char *next =
  ExtractIniToken(marker, keyName, g_iniKeyDelim)` before `cursor = next`,
  keeps the canonical `void` signature and inlined `strcpy` tail (leaving
  `strlen(destination)+1` in EAX). This reproduces the reference `0xc04`
  frame with `this` spilled to `[esp+4]`, direct `call dword ptr [IAT]`, and
  EBX for the inline `strcat` length. Re-measured Accuracy/Progress
  **99.70% / 99.70%**, 79 raw-exact function rows; `method_queue.py refresh`
  drops the row from the queue.
- `LOCALIZED_PATH::ResolveAt` **97.285068%** (`0x10005000`): the reference
  `ResolveAt` is a `void` member
  (`?ResolveAt@LOCALIZED_PATH@@QAEXPBDPAD@Z`); its EAX leftover is the inlined
  `strcpy` length and callers ignore it. It resolves against `m_dir` (`this+0`),
  not `m_ini`. The current source (`f_path.cpp:127-190`) keeps the reference's
  **unconditional** `strcpy(source, Destination);` at the tail (no
  `if (source)` guard); this preserves original-engine bug #389 (a null
  `source` writes to address 0). The current report diff is 6 orig/6 recomp
  (reorder/branch/register tie in the `if (marker)`/do-while loop-block shape,
  including the `segmentResume`/`EDI` reload order and delimiter step), with
  all calls, branches, string loops, token parsing and data references
  present. Historical 96.63% / guarded-tail notes are superseded.
- `ProcessMessage(unsigned char *)` `0x10002170` is exact (100%): remove the
  redundant inner `return 1;` from the type-23 arm so VC6 shrink-wraps the
  `push esi`/`push edi` saves after the null-check return and shares the
  default/type-14 epilogue; write the dispatch as
  `if (head.type != 14) { if (head.type == 23) ... } else ...` so the
  reference emits `cmp 14; je type14` with the type-23 arm as fall-through,
  the type-14 block out of line, and `mov edx, ecx` for its saved length.
  Naming rechecked: the reference symbol is
  `?ProcessMessage@INTRODUCTION@@UAEKPAE@Z`; no reference string names
  `ProcessMessage` or `pData`.
- `CControl::CControl` `0x100041c0` is exact (100%): the source order
  matches the sibling `CControl` constructors (`MAP`/`STATUS`/`TOWN`): zeros
  for `m_dragAccum`, `m_flags`, `m_state`, then `m_id = -1`, `m_userData = 0`,
  `m_type = -1`, then `m_enabled`/`m_inputActive`, `m_stepSize`, `m_color`,
  and `memset(m_title, 0, sizeof(m_title))` last. This lets `/Og` keep `ecx`
  for the `-1` stores, defer the `rep stosd` setup and place the vtable store
  between `lea edi` and the final two stores.
- `LoadConfig` 93.91% (216/230): the rectA fractional math is float and the
  direct compound rect assignments order (`m_rectB = m_rectA; m_rectC =
  m_rectA; m_rectB.right -= m_rectB.left; m_rectB.left = 0; m_rectB.bottom -=
  m_rectB.top;` then `fontColor`, `m_rectC.right += 10`, `RECT rect =
  m_rectA`, `m_rectB.top = 0`) is the closest clean source ordering (baseline
  `left/top` at end was 93.48%). REA IDA/Ghidra 823-byte body matches all 230
  instruction forms, calls, branches, field offsets and data references; the
  remaining 15-instruction diff is a C2 regalloc/list-scheduler tie-break
  (reference allocates the rect temp copy through EDX and holds the bottom
  height in ECX while the rebuilt C2 splits the temp-copy scratch across
  ECX/EDX/EAX and stores the bottom edge earlier). Exhaustive statement-order
  permutations (B/C/R fixed, plus F-position variants) and local
  `width`/`height` forms did not produce the reference schedule; MSVC6 C2
  `sched_compute_priorities`/`sched_ready_insert` confirm the tie is resolved by
  node index/register pressure rather than a missing statement.
- `Realize` `0x10001a00` is exact (100%): the shade write is computed inside
  the 5-face loop as `m_shade | (m_shade << 8) | (m_shade << 16)`, the
  per-line `dx` uses a `(float)` cast (VC6 folds the `(double)` round-trip),
  the final blend goes through `m_api2d->DrawSpriteBlend(0, (dword)-2,
  m_surfaceA, &m_clientRect, &m_clientRect, 0)`, and the state/scroll arms are
  an explicit `if`/`else` with a shared trailing `return 1;` so VC6
  shrink-wraps `push edi` after the camera-slot early return. Naming rechecked:
  no reference string mentions `Realize` or its parameters; `delta` is unused
  and `viewIndex` is the camera slot lookup argument.
- `ClipBlit` `0x10005770` is exact (100%): cache only `destLeft`/`destTop`,
  derive widths directly from `destRect`, scale by direct `srcRect` spans, and
  keep clipping arithmetic in single-precision `int * float` without `double`
  casts; the right/bottom inline expressions (`scaleX * (destWidth -
  bounds.right + destLeft)` and `(destHeight - bounds.bottom + destTop) *
  scaleY`) reproduce the reference register/FPU schedule exactly.
- `FONT::FONT` `0x100058b0` is exact (100%): route the API2D
  service lookup through `m_api` after storing it
  (`m_api->GetService(m_api->GetLayerId(), 1)`) so VC6 reloads `m_api` between
  the two calls and drops the extra callee-saved register; all calls, branches,
  field offsets and data references match the reference.
- `GetFont` `0x10005a20` is exact (100%): declare `sizeMultiplier` before
  `scale` and `russianCharset` before `cWeight` so the local stack slots and
  startup store order match; keep the float product `size * scale *
  sizeMultiplier` without a `(double)` cast so VC6 emits `fild`/`fmul`/`fmul`
  in that order; index `m_fonts[fontIndex]` directly in the lookup loop and
  allocation path so the base stays `this + fontIndex * 0xd0c`; nest
  `_strcmpi(_strlwr(faceName), g_strBoldFontName)` and use the unsigned
  `glyph->cx <= 0` zero-width guard so VC6 emits the `ja` skip. Naming
  rechecked: no reference string names `GetFont` or `faceName`; `faceName` and
  `size` match the input-name and point-size roles.
- `Execute` `0x10001530` is exact (100%): `GetGameConfig()` is called only at
  the two aliasing checks (no early `gi` local), the fade uses the duplicated
  conditional expression (`1.0f - ...` / `...`) so VC6 emits `fsubr` and a
  single `fstp m_fade`, `shadeDelta` is folded into the expressions,
  `alphaTime` preserves the `fmul 0.2f` / `fimul [m_state]` schedule, the
  `Send_Command` length is `strlen(g_strNone_2) + 1`, sums are initialized
  before `GetSpriteDC`, loop coordinates add the offsets inside the
  `GetPixel` arguments, `COLORREF color` uses the mask expressions
  `color & 0xFF`, `(color >> 8) & 0xFF`, `(color >> 16) & 0xFF` (which also fixes the
  reference stack spill/frame size), the scroll branch tests `<= 0.0f` with
  a float limit compare, and `m_pendingStop` is cleared before `Send_Message`.
  Naming rechecked: `Execute`/`delta` are the canonical symbol names; no
  reference string mentions them, and the `delta` argument is unused (the
  method computes `m_delta` from `GetTickCount`).
- `ProcessMessage(dword,dword,dword)` `0x10002230` is exact (100%): keep
  separate 0x100 and 0x202 action bodies (no source fallthrough) so VC6 emits
  the reference block layout (`0x20A`, `0x202`, `0x100`) with `edx`/`eax`
  vtable registers; remove the bogus `LIBRARY` marker at `0x100022fe`
  (`_DllMain@12_1`), which is this function's own shared `mov eax,1; ret 0Ch`
  epilogue and not a separate CRT body. Naming rechecked: no reference string
  mentions `ProcessMessage` or its parameters; `msg`/`wParam`/`lParam` match
  the window-message roles (`0x100`, `0x202`, `0x20A`).
- `LoadRecord` `0x10001ee0` is exact (100%): the `m_rectB` left/right casts
  live in `float left`/`float right` locals before the loop, while
  `centerX = (left + right) * 0.5f` stays inside the loop body; VC6 hoists the
  loop-invariant `fadd`/`fmul`/`fstp`/`__ftol` into the preheader after the
  loop guard while keeping the two `fild` conversions before it (producing the
  non-popping `fadd st(1)` with `fstp st(0)` cleanup on both paths), direct
  `m_textBox->m_lines[i]` accesses keep the reload after `strncpy`, and the
  loop condition reads `m_textBox->m_lineCount` directly. Naming rechecked: no
  reference string names `LoadRecord` or its `name` parameter; `left`/`right`/
  `centerX` match the rect-midpoint roles. The catalogue library symbol at
  `0x10006a70` is named `__chkstk` (our PDB symbol) instead of
  `__alloca_probe` so the prologue call matches the reference.
- `InputChar` `0x10004880` is exact (100%): use the sibling source shape with
  split mode-2 digit checks (`if (ch < 0x30) goto done; if (ch > 0x39) goto
  done;`), the branchy `if (ch > 0x1F && ch < 0x7F) result = 1;` predicate,
  function-scope `int length;` assigned after the clear-flag block, and the
  `do { ... --j; } while (j > m_cursor);` shift loop. This reproduces the
  reference callee-saved register allocation (`ebx`=ch, `esi`=m_mode,
  `edi`=strlen/loop), the mode-2 `ja`/`jmp` block layout, and the branchy
  printable-range predicate. Naming rechecked: `InputChar` is the reference
  symbol; no reference string names it or `ch`, and `ch` is the input
  character.
- `Init` `0x10001110` is exact (100%): the four face inits use the file-static
  `__inline InitFace` helper (same assignment order `x,y,u,a,b,v,color,back`
  as `TARGET::SetupFace`), `memcpy` copies face 0 to face 4, and the client
  rect is zeroed with `memset` before setting `right`/`bottom`; the remaining
  source shape (second `GetScreenSize` into stack `clientSize`, unconditional
  `font->m_scale = m_scaleY`, wrapper/text-box setup and tail stores) matches
  REA line for line.
- `FONT::~FONT` `0x100059a0` is exact (100%): the reference loop is
  the plain `for (i = 0; i < m_fontCount; ++i)` without the redundant outer
  `m_fontCount > 0` guard, and `delete m_path;` emits the reference's explicit
  null check plus destructor/operator-delete calls. The empty virtual
  `CControl::Update`/`OnNotify` live inline in the class declaration,
  keeping their folded 1-byte `ret` stub separate from the non-virtual
  `LOCALIZED_PATH::~LOCALIZED_PATH`/`IgnoreTextNotify` fold group at `0x10002440`
  (catalogue name matches our PDB's folded survivor `IgnoreTextNotify`).
- `HandleKey` `0x10004980` is exact (100%): the reference switch layout is
  reproduced by listing cases in order `46, 37, 39, 13, 35/36/38/40, 8,
  default`, with case 8 falling through into `default` (`m_redraw = 1`) and
  `--m_cursor` before `m_redraw = 1`. The case-8 delete branch uses
  `if (m_cursor != length) memcpy(...) else m_text[length - 1] = 0;`; the inverted
  predicate places the `je` delete block after the `memcpy` block as in the
  reference. Naming rechecked: no reference string mentions `HandleKey` or its
  `key` parameter; no missing bodies/handlers.
- `LOCALIZED_PATH::GetString` `0x10005270` is exact (100%): REA IDA/Ghidra
  disassembly (275 bytes) matches line for line. The outer `m_key` guard and
  explicit `expanded[out] = 0` in both branches make VC6 spill the loop index
  as in the reference, and scanning through the local `const char *text = m_key`
  alias emits the reference `[edx+ebx]` SIB operand order instead of
  `[ebx+edx]` (the same shape that closes the sibling `INTRODUCTION_NEW`
  `GetString`). Naming rechecked: the reference symbol is
  `?GetString@LOCALIZED_PATH@@QAEPADPBD0@Z`; no reference string names `GetString`
  or its parameters (the only binary substring match is the CRT import
  `GetStringTypeA/W`), and `app`/`key` match the
  `GetPrivateProfileStringA` roles.
- `LoadTextResource` `0x10002310` is exact (100%): the loop reuses the
  `DWORD size` local as its remaining-byte counter instead of introducing a
  second live range; the separate `remaining` local changed the register
  allocator's byte-constant decision (immediate `0Dh` vs `bl`) and produced
  `0x204` instead of `0x208`. With `size` reused, the branch/compare shape
  (`(*src == 10 && src[1] == 13) || (*src == 13 && src[1] == 10)`), the
  shared CR path, and the `mov bl,0Dh` / `out` spill match instruction for
  instruction. Naming rechecked: `LoadTextResource` is the reference symbol;
  `name` is the resource-relative path used in the `sprintf` format, and
  `gi->m_language` supplies the language directory.
- `LoadCachedImage` `0x10006300` is exact (100%): indexing `g_surfaces` and
  `g_cacheNames` directly with `g_surfaceCount` and incrementing the global
  reproduces the reference cache-miss path (`LoadSprite`, `-1234` on negative
  handle, one cached slot); the cache-hit loop, key construction and
  `FindMarker` call match REA. Naming rechecked: no reference string names
  `LoadCachedImage` or its parameters; `name`/`prefix` match the two `strcat`
  argument roles.
- `CreateText` `0x10005430` is exact (100%): parameter order rechecked against
  the reference body and caller - `arg2` is `FONT *font` stored directly
  into `CEdit::m_font` (`+0x74`) and `arg3` is `const char *fontName`
  passed to `Setup`; the earlier reversed declaration/callers were corrected
  to `CreateText(controlId, rect, font, fontName, fontSize, surface, callback,
  user)`. No reference string names `CreateText` or its parameters.
- `BlitSurface` `0x100067e0` is exact (100%): the accepted branch returns
  `DrawSpriteBlend` directly and the rejected-handle path has no explicit
  return value (C4715 expected; the reference leaves EAX untouched rather
  than zeroing a result local). Naming rechecked: no reference string
  mentions `BlitSurface` or its parameters; `destSurface`/`srcImage`/
  `clipRect`/`dx`/`dy`/`flags` match the reference argument roles.
- `BlitImage` `0x10006870` is exact (100%): the accepted branch returns
  `DrawSpriteBlend` directly and the rejected-handle path leaves EAX
  untouched like the reference (C4715 expected) instead of zero-initializing
  a result local. Naming recheck: no reference string mentions `BlitImage`
  or its parameters; the semantic `surface`/`image`/`rect`/`dx`/`dy`/`flag`
  names match the reference argument roles (`dx`/`dy` are consumed by
  `OffsetRect`, `image` is passed to `GetSpriteRect`, `flag` to
  `DrawSpriteBlend`). The full REA body matches (`GetSpriteRect`,
  `OffsetRect(rect, dx, dy)`, `ClipScreenRects(&src, rect)`,
  `DrawSpriteBlend(0, surface, image, rect, &src, flag)`).
- `BlitRect` `0x100068e0` is exact (100%): the accepted branch returns
  `DrawSpriteBlend` directly and the rejected-handle path has no explicit
  return value (C4715 expected; the reference leaves EAX untouched rather
  than zeroing a result local). The fourth/fifth `dword` parameters are
  unused (no `OffsetRect`); the earlier `dx`/`dy` names were a naming-audit
  error and are now unnamed in the definition and
  `COMMON_H/introduction_types.h`.
- No missing statements/handlers/bodies were found in `reccmp --verbose`.
  The target remains **IN PROGRESS** until reccmp closure.

## Missed-method / structure audit evidence

- `blindspots.py --module INTRODUCTION`: `annotated 243 at start, 1 interior
  only`, `documented-unannotated: 2` (`0x10004ba6` IDA split tail of
  `OnNotify`, and `0x100022fe`, both documented in catalogue), `blind: 0`,
  `gap-unexplained: 0`,
  Ghidra 210 procedures / 209 same start / 37 IDA-only / 0 Ghidra-only;
  structural outside-IDA 3 weak (`0x10004b50` switch/jump table,
  `0x100091f6`/`0x1000bcbf` CRT-library region), **0 strong**.
- `structure_audit.py --module INTRODUCTION`: module code range
  `0x10001000..0x100069f3` contains only `0x10004b4d` (3-byte alignment NOP
  after `HandleKey`), no `code`, `unclassified` or strong start. The
  remaining spans (`0x10006ca5` onward) are in the CRT/library region.
  `0x10004b50..0x10004b6b` is the `HandleKey` jump table;
  `0x10004b6c..0x10004b92` is its switch byte table; `0x10004ba0` is
  `CEdit::OnNotify`; `0x10004ba6` is its IDA split tail.
- `0x100022fe` (`_DllMain@12_1`) is the shared epilogue (`mov eax,1;
  ret 0Ch`) of `INTRODUCTION::ProcessMessage(unsigned long, unsigned long,
  unsigned long)` (source `f5`), inside that function; its LIBRARY marker is
  removed and the address is documented in the catalogue audit note, not a
  separate function.
- ICF / folded names in the catalogue: `0x10001050`
  `?LoadState@Entity@@UAEKK@Z` (report `Entity::LoadState`), `0x10001060`
  `?ProcessMessage@Entity@@UAEJKKK@Z` (report `Entity::ProcessMessage`),
  `0x10001070` `?CreateState@Entity@@UAEKKK@Z` (report
  `Entity::CreateState`), `0x10001080` `??_GEntity@@UAEPAXI@Z`,
  `0x100010a0` `??_EINTRODUCTION@@UAEPAXI@Z`, `0x10002440`
  `IgnoreTextNotify` (folded
  non-virtual empty stub shared with `LOCALIZED_PATH::~LOCALIZED_PATH`; the reference
  vtable/function name for the other 1-byte stub `0x10004250` is
  `CControl::OnNotify`, kept as a source-level marker name).
- Catalogue lint: `tools/reccmp/annotations_lint.py --strict --refs
  ref/MODULES reccmp/annotations/INTRODUCTION.cpp` passes;
  `ref_inventory --check-catalogue` reports `module bodies: 81, marked: 244`
  with no missing module body.

## Toolchain

VS6 SP3 command-line toolchain (C2 12.00.8447 module objects, RTM `VC98\LIB`
CRT objects), `/ML`, flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (set in
`tools/recon/targets.json` only for `INTRODUCTION`). `toolchain_fingerprint.py
--target INTRODUCTION` reports **LIB-DIFF**: all required `0x0b/8447` entries
are present (10 module objects for our 10 TUs vs 14 in ref) and the only
ref-only Rich entry is product 12 build 7291 x3; CRT object multiplicity
differs because the reference has 14 module TUs. No byte patches or toolchain
workarounds were used.

## LIBC `_srand` closure restored (2026-12-20)

`0x100069e9` is the reference's `LIBC.LIB` `_srand` body (10 B), not a module `SetTimeValue`: it and `_rand` at `0x100069f3` share the CRT `_holdrand` seed at `0x1000e890`. The source now calls CRT `srand(GetTickCount())`; the local `SetTimeValue` helper and module `g_timeValue` duplicate are removed and the marker is `LIBRARY _srand`. Folded 0x10001050 marker remapped to PDB survivor `?LoadState@Entity`; missing-member scan clean, imports unchanged. Verified: `reccmp` 81/81 Implemented, Accuracy/Progress 89.43%, 5/5 vtables 100%, `datacmp` 227/0, `verexp` empty, `.text` parity `0xc010`. Remaining Rich diff is `0xc1c7b`/closure counts (`0x10000 65/61`, `0xa1fe8 81/67`, `0xb20ff 14/10`).

## Init queue recheck (2026-12-24)

REA IDA `0x10001110` (`sub_10001110`, 1041 bytes) confirms the earlier
functional identity and naming recheck: the body initializes the VAPI, core
interface, renderer/API2D, sound, screen size, faces, managed surfaces and
scale, data, font, cursor, main message, wrapper, config and tail state as
documented above. The canonical decorated symbol remains
`?Init@INTRODUCTION@@UAEKPAX@Z`; no reference INTRODUCTION DLL string
contains `Init` or `api`.

A fresh VS6 SP3 build reports `INTRODUCTION::Init (0x10001110) is 100.00%
similar to the original`, Accuracy **95.10%**, Progress **95.10%**,
Implemented **81 / 81**, datacmp 32 variables / 0 issues, vtables 5/5 100%,
`verexp` empty; `method_queue.py refresh` drops the row from the queue.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **2** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 2

Changed rows: `0x1000b6d5` ___crtGetStringTypeA, `0x1000c2cd` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_intro.cpp`, `b_idf.cpp`, `e_textbox.cpp`, `f_path.cpp`, `h_util.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `0_data.cpp`, `data_externs.h`.
- `g_surfaces` definition uses `UI_SURFACE_CAPACITY` from `ui_globals.h`.
- `g_cacheNames` declaration/definition in `data_externs.h`/`0_data.cpp` use `[UI_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY]` (0x400 x 128, matching STATUS surface cache); `data_externs.h` includes `ui_globals.h`. `LoadCachedImage` in `h_util.cpp` builds `char key[255]` then `strcpy`s into a 128-byte cache row with no clamp; reference behavior preserved and the boundary is noted like `g_surfacePathCache`.

## Style-rule audit (INTRODUCTION)

- Tree state: branch `main`, HEAD `a46e64c0`; style-audit edits unstaged, index untouched.
- Scanner before (`%TEMP%\opencode\style-audit-before-m1.json`): candidate=10, likely_exempt=66, approved_exception=1 (r1 1, r6 7, r7 2).
- Scanner after (`%TEMP%\opencode\style-audit-after-m1.json`): candidate=0, likely_exempt=66, approved_exception=1.
- Triaged: 10 fixed, 0 exceptions.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 1 | 1 | fixed: `ExtractIniToken` returns `const char *` with plain `source + 1`/`source` | `f_path.cpp:85,98,114`; `ResolveIni` unchanged |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 0 | 0 | - | - |
| 4 asm/intrinsics | 0 | 0 | - | - |
| 5 goto | 0 | 0 | - | - |
| 6 names | 7 | 7 | fixed: `InitFace` params `u/v/a/b` -> `texU/texV/quadX/quadY`; RGB locals `r/g/b` -> `red/green/blue` | `a_intro.cpp:14-25,291-293`; assignment order/layout unchanged |
| 7 byte-walking | 2 | 2 | fixed: same `ExtractIniToken`; `src +=`/`size -=` use new `INTRODUCTION_LINEBREAK_PAIR_LENGTH 2` | `f_path.cpp:85,98`; `INTRODUCTION.h:7`; `a_intro.cpp:454-455` (reference `add`/`sub 2`) |
| 8 magic/capacity | 0 | 0 | - | - |

- Retained exceptions: none.
- New constants: `INTRODUCTION_LINEBREAK_PAIR_LENGTH 2` (`INTRODUCTION.h:7`), decimal UPPER_SNAKE; same immediate as the reference two-character LF/CR step.
- Original-engine bug references: none new.
- GOG patches: none.
- Cross-module checks: `INTRODUCTION.h` and module sources included only by INTRODUCTION; `data_externs.h` unchanged; INTRODUCTION_NEW rebuilt independently (sibling pair).
- Mandatory checks:
  - `build.ps1 -Target INTRODUCTION`: accepted+analysis OK (`pwsh 7`).
  - `build_debug_vc6.py --target INTRODUCTION --skip-build`: `.text 0xbfb0` on both sides.
  - reccmp --nolib: 81/81 implemented, Accuracy/Progress 99.891335% (reported 99.89%), all report rows equal baseline (0 row/matching/diff/recomp differences).
  - datacmp: 32 variables, 0 issues; verexp: empty; annotations lint: clean; git diff --check: clean; pytest: 177 passed; EOL: C/C++ CRLF, notes LF.
- Open questions/residues: none new; open `LoadConfig`/`ResolveAt` rows unchanged.

## R-016 develop cleanup (2027-01-02)

- `FONT::BlendSurfaces` pixel loop uses `BlendFontPixel2x2`. Covered by `test/behavior/test_font_blend.cpp` (INTRODUCTION). `INTRODUCTION` rebuilt clean.

## Original bug fixes in touched functions (2027-01-02)

- #389: `LOCALIZED_PATH::ResolveAt` returns early when `source` is NULL; covered by `test/behavior/test_intro_path.cpp`. `INTRODUCTION` rebuilt clean.
- #61: `LoadCachedImage` stores `g_cacheNames` rows through `CopySurfacePath` (bounded to `UI_SURFACE_PATH_CAPACITY - 1` with NUL terminator); shared clamp behavior covered by `test/behavior/test_image_cache_path.cpp`. `INTRODUCTION` rebuilt clean.

## Original bug fixes (2027-01-02)

- #4: the missing-image record path no longer reads an uninitialized handle; `BlitImage` receives -1 and its `image >= 0` guard skips the blit; `group8_intro_load_record_bounds_line_copy_and_missing_image` uses `IntroCountingApi2D` and asserts zero `LoadSprite`/`GetSpriteRect`/`DrawSpriteBlend` calls on that path.
- #62: removed the read of the nonexistent `filename` column and explicitly clear `m_filename` after zeroing the record.
- #313: all Load*/Check* loops bounded by `WORLD_*_CAPACITY`; records zeroed per entry; `FANTOMS::LoadGoods` bounded by `FANTOMS_GOODS_LIMIT`; officer loaders bounded before indexing.
- #345: `GAME_CANNON::m_firerange` changed int->float (same size/layout); every `WORLD_DATA` loader parses `firerange` with `%f`, parses full three-component `map_cell`, zeroes records (so skill filenames/unknown island fields/params are initialized) and clears nation filenames.
- #436: `GetFont` fills all 256 glyph metrics (0..255) through layout-safe spill accessors in `COMMON_H/font.h` (251..255 stored in the next entry's `wrap[]` slots / `FONT_TAIL`), preserving CP1251 0xFB..0xFF widths without layout/ABI change; `MeasureFont`/`CEdit::Layout` read via `GetGlyphWidth`; covered by `group9_intro_font_glyphs_and_capacity_are_bounded` and `group9_intro_layout_uses_spill_glyph_width`.
- #438: `GetFont` caps index/count at `FONT_CAPACITY`, uses bounded face-name copies/width-limited `sscanf`; `MeasureText`/`MeasureFont` reject negative/out-of-range font IDs and set outputs to 0.
- #515: `INTRODUCTION::LoadRecord` clamps the line copy count to `sizeof(lineText) - 1` before `strncpy` and NUL-terminates; the sibling `INTRODUCTION_NEW::LoadRecord` received the same clamp (#515); covered by `group8_intro_load_record_bounds_line_copy_and_missing_image` (old) and `group9_intro_load_record_clamps_line_text` (new).
- `CEdit::Layout` removes the off-by-one glyph width, `IntroDrawText` returns 0 on failure and bounds `vsnprintf`, `LoadTextResource` allocates worst-case tab expansion and checks I/O, `Init`/`LoadConfig`/`ProcessMessage`/destructor guard services and clamp names, `Blit*` return 0 on rejected handles, and the surface/name cache is bounded (#15/#32/#87/#88/#89/#252/#253/#254/#437/#516).
- #255: `LOCALIZED_PATH` constructor, `ResolveIni`, `ResolveAt`, `GetString` and `$` expansion are bounded to fixed buffers with NUL termination in the `INTRODUCTION/f_path.cpp` copy; reference INI selection restored (`ResolveAt`/`GetString` use `m_dir`, `ResolveIni` uses `m_ini`); covered by `test/behavior/test_intro_path.cpp` (`intro_old_path_long_strings_are_bounded`) and `group6` `intro_path_long_strings_are_bounded`; `INTRODUCTION` built clean.
