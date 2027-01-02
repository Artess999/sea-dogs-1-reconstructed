# STATUS - reconstruction record

Status: **IN PROGRESS** (2026-12-27; reccmp closure not reached yet). All
**228/228** reccmp function rows are implemented/matched at row level
(`Implemented 100.00%`); reccmp `--nolib` Accuracy/Progress is **99.995246%**
(printed 100.00%);
`datacmp` **121 variables / 0 issues** (958 module string globals converted to
direct literals and `STRING` markers);
empty `verexp`; all **12 vtables 100%**; annotations lint clean and the PE
missed-method audit clean (`gap-unexplained: 0`, `0 strong` outside-IDA).
The target remains IN PROGRESS until reccmp closure. Rows below 100% are
source-shape/scheduling/register-allocation residues, not missing branches or
handlers: every module body has its calls, fields, events, SEH catch blocks and
branches reconstructed (no placeholder comments, no simplified paths; the
CLogBook catch/log/rethrow handlers and all reference SEH cleanup wrappers are
present).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.995246%** (printed 100.00%), Progress **99.995246%** (printed 100.00%), Implemented **100.00% (228 / 228)** |
| rows | 240 rows = 228 function rows + 12 vtables (CRT startup `0x1001471d` is `LIBRARY` and excluded by `--nolib`); 239 rows raw 100%, 1 row below 100% (`STATUS::Execute` 98.92%; `LOCALIZED_PATH::ResolveIni` 100.00%) |
| `reccmp-datacmp --all --verbose` | **207 variables, 0 issues** (86 restored `.rdata` const string globals plus the 3 kept string arrays, mutable globals, read-only constants and tables; 872 module strings are direct literals catalogued as `STRING` markers; `_holdrand` from `rand.obj` is not a PDB public) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **12 tables, 100%**: `Entity` `0x1001d120`, `STATUS_IDF` `0x1001d144`, `CLogBook` `0x1001d2f8`, `STATUS` `0x1001d45c`, `CSChest` `0x1001d798`, `CSGoods` `0x1001da3c`, `CSShip` `0x1001dc34`, `CSStuff` `0x1001dec0`, `CControl` `0x1001dee8`, `CButton` `0x1001df08`, `CEdit` `0x1001df28`, `CScroll` `0x1001df48` |
| `.text` | accepted/analysis parity `.text 0x1b19a bytes on both sides` (`build_debug_vc6.py --target STATUS --skip-build`) |
| toolchain | VS6 **SP3** `C2` 12.00.**8447**, `CL` 12.00.8168, `C1`/`C1XX` 12.00.8472, `LINK` 6.00.8447 + RTM `VC98\LIB`, `/ML`; ref Rich 8 entries (module objects `0x0b/8447` x20), ours 7 entries (`0x0b/8447` x17), ref-only `0xc1c7b`, count diffs `0x10000 73/70`, `0xa1fe8 86/81`, `0xb20ff 20/17`, verdict **LIB-DIFF** (AliasObj/closure residue; no missing code/import/resource) |
| target row | `tools/recon/targets.json` STATUS `cflags` = `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Ow","/GX"]`, per-file `/Gy` on `s_chest.cpp`, `u_control.cpp`, `u_path.cpp`, `u_ui.cpp` (folds the empty ret stubs like the reference), `ldflags` = `[]`; `libs` unchanged (empty) |
| source layout | `sd1_source/STATUS/`: `STATUS.h` (types/interfaces/layouts), `STATUS_data.h` + `0_data.cpp` (kept string globals `g_playerTitle`, `g_iniKeyDelim`, `g_atKeyDelim`; 86 `.rdata` const string globals restored; the other 872 module strings are direct literals at use sites), `0_globals.cpp` (module mutable globals), `a_idf.cpp` (STATUS_IDF methods, STATUS_DATA loaders/checks), `c_logbook.cpp` (CLogBook), `i_create.cpp` (token/rect/UI creation helpers), `p_player.cpp` (player advance/fire), `s_status.cpp` (STATUS + CreateEntity/switch/draw), `s_chest.*`, `s_goods.*`, `s_ship.*`, `s_stuff.*` (four panels + helpers), `u_control.cpp`, `u_font.cpp`, `u_misc.cpp`, `u_path.cpp`, `u_ui.cpp` (UI/control/font/path framework), `z_late.cpp` (out-of-line base methods, skill helpers, moved IDF ctor/find, CutToken, STATUS_DATA dtor) |
| catalogue | `reccmp/annotations/STATUS.cpp`: 228 FUNCTION, 218 LIBRARY, 213 GLOBAL, 869 STRING, 12 VTABLE markers; `ref_inventory --check-catalogue`: 190 module bodies, all marked (446 markers total including non-module implemented bodies); lint clean (`annotations_lint.py --strict`) |
| `blindspots` | 533 IDA procedures; 441 annotated at start / 2 interior-only / 6 documented-unannotated, **84 blind** (CRT/library/SEH residue), **`gap-unexplained: 0` (0 with non-padding bytes)**; Ghidra 540 procedures / 412 same-start / 121 IDA-only / 0 Ghidra-only; structure 1696 starts / 531 IDA reached / 507 confirmed / 6 outside-IDA (**0 strong**) |
| structure audit | module range `0x10001000..0x1000e11c` (first module FUNCTION to first LIBRARY marker `0x1000e11c`): only span `0x1000e11b` (1 B, last byte of the switch pointer table `0x1000e10c..0x1000e11c`, documented); no `code` or `unclassified` game body span in range; `structure_only_strong` empty |
| `update_html.py STATUS` | wrote `reports/reccmp/STATUS.html`, `STATUS_full.html`, refreshed `reports/reccmp/index.html` |

## Inventory, catalogue and audit notes

`python tools\recon\ref_inventory.py --target STATUS`: **661 bodies, 191
module, 220 library, 250 unknown**; export `0x10004360` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The 191 module bodies are marked 1:1;
the 39 extra FUNCTION markers cover non-module reference bodies that are
real game code / folded helpers (missing from `ref_inventory`'s `module`
class because IDA split or misnamed them).

Catalogue/name decisions checked against the reference PE and PDB:

- **0x100043d0 is `STATUS::~STATUS`**, not a C++ locale library body (the
  inventory name is wrong): it writes the STATUS vtable `0x1001d45c`, destroys
  the global panels with their real deletes and restores the Entity vtable
  `0x1001d120`. Marked FUNCTION, not LIBRARY, and gives the real module code
  boundary `0x1000e11c`.
- **0x10006f20 is `CSChest::~CSChest`** (EH-wrapped destructor; calls
  ReleaseWidgets plus the log/rethrow catch `CSChest::~CSChest()`); 0x100043a0
  is the `$E1` global initializer thunk for `g_ui`, 0x100043c0 the matching
  `_atexit` destructor thunk. Both are startup glue and are documented as
  UNCOVERED, not game bodies.
- **Switches in `.text`:** `0x100093dc` jump pointer table + `0x100093f8` byte
  table for `CSGoods::ButtonCallback` (real body starts `0x10009420`);
  `0x1000e10c` jump table + `0x1000e11c` byte table for
  `CSStuff::ProcessMessage` (last byte of the pointer table is the 1-byte
  unclassified span `0x1000e11b` in the audit range); `0x1000f1e0`/`0x1000f1f4`
  CEdit switch tables; `0x1000fc9d`/`0x1000fcbc` for CEdit::HandleKey. All are
  documented UNCOVERED in the catalogue header, with padding addresses
  `0x100010a3`, `0x100093db`, `0x1000e10b`, `0x1000ed0c`, `0x1000fcb5`,
  `0x1000f1e7`, `0x100142a1`, `0x1001bd7a`.
- **IDA overlaps/splits:** `0x1000e170` is `CSStuff::DrawCrew` (0x1000e173 is
  an IDA entry 3 bytes into the prologue); `0x1000fcf0` is
  `CEdit::OnNotify` (0x1000fcf6 is the second half after the `test/jz`);
  `0x10004c21` is an interior IDA fragment inside `STATUS::Realize`
  (`0x10004ae0`); the remaining unmarked unknown rows are 52/25-byte EH
  funclets or CRT SEH helpers (`0x1001bd80+`). `ref_inventory` may report
  these as non-module unknown rows; no game body is missing.
- **Folded-name notes (current build after per-file `/Gy` stub folding):**
  `Entity` ret4/ret8 folded stubs are `0x10001000` `?LoadState@Entity@@UAEKK@Z`
  and `0x10001010` `?CreateState@Entity@@UAEKKK@Z`;
  `0x10001020`/`0x10001030` are `Entity::Init`/`f5`, `0x10001040` is
  `??_GEntity`; `UI_PANEL::Stop`/`Ready`/`ProcessMessage(LPBYTE)` are
  out-of-line at `0x10001640`/`0x10001650`/`0x10002360`, `UI_PANEL::v8` at
  `0x10001660`; `0x10001670` is the folded empty `ret` stub
  `?Update@CControl@@UAEXXZ`; `0x1000a8f0` is the folded `{ return 1; }` stub
  `?Stop@CSShip@@UAEKXZ`; `CControl::SetEnabled`/`PointInRect` etc. resolve
  by actual PDB public name. `0x100128e0`/`0x10013500` are the folded
  `ret 4`/`ret` helpers (`CScroll::SetEnabled`/`STATUS_DrawFrame`,
  `?Scroll_Tovar@CSChest@@SIXPAVCScroll@@PAD@Z`); the `/Gy` copies fold
  `CScroll::Update`, `STATUS_PATH::~STATUS_PATH`,
  `STATUS_UI_MANAGER::~STATUS_UI_MANAGER` and `CSChest::Scroll_Tovar` into
  the reference `0x10013500` ret stub.
- **Shared headers:** `CControl`/`CButton`/`CEdit` come from `COMMON_H/ui_controls.h`
  (shared with `MAP`; `UI_FONT_TYPE` selects `STATUS_FONT`); `STATUS_FONT`
  remains module-local.
- **Layout:** `PLAYER` (`COMMON_H/player_types.h`) exact 0xA60 offsets
  (date/profile/ship/goods/block/slots),
  `STATUS_TAVERN_INFO` + `STATUS_TAVERN_LIST` (`m_pWorldTable` at
  `+0x9C`), `STATUS_IDF` (`0x222C0` bytes), per-panel objects
  (`CLogBook` `0x19EB0`, `CSChest`, `CSGoods`, `CSShip` `0x1AB44`,
  `CSStuff`), control classes (`CControl`/`CButton`/`CEdit`/
  `CScroll`), `STATUS_UI_WRAPPER` (`0x838`), `STATUS_UI_MANAGER`
  (`0x50`), engine API slot tables. `g_field24088`/`g_field2563C`/
  `g_field25644` are typed `int *` pointers into the player record;
  `g_field25F28..4C` are 4-byte string buffers.
- **Signatures and handlers:** panel `Init()`/`Start()` are `void` (matching
  the canonical reference strings and their epilogues); `STATUS_DrawFrame`
  and `CScroll::SetEnabled` are inline empty COMDAT helpers so the linker
  folds them as in the reference, while `UI_PANEL::v8` is out-of-line
  (non-COMDAT) and `v9` stays inline (folds with `CControl::OnNotify`).
  Every `catch (int errorCode)` passes the caught value as
  `AppendTrace((void *)errorCode)` and rethrows `throw 0;` (the reference
  `__TI1H` int-0 throw); `catch (...)` keeps `throw;` (`(0, 0)` rethrow).
  Folded PDB survivor names in the catalogue follow the current build:
  `0x10001000` `?LoadState@Entity`, `0x10001010` `?CreateState@Entity`,
  `0x10001670` `?Update@CControl`, `0x10013500`
  `?Scroll_Tovar@CSChest`.
- **Source-shape refinements in this pass:** `STATUS_IDF` ctor initializes
  only the reference-initialized fields; `STATUS_DATA::~STATUS_DATA` is a
  tail jump to `STATUS_IDF::~STATUS_IDF` (moved to `z_late.cpp`);
  `STATUS_IDF::FindField`, `STATUS_IDF::STATUS_IDF`, `STATUS_CutToken` are
  out-of-line in a different TU so callers emit the reference calls instead of
  inlining; the panel methods have the reference `try`/`catch (int e)`
  (`g_log->v01((void *)e)` + string) / `catch (...)` rethrow handlers.
  `CScroll::UpdateThumb` calls the virtual `SetEnabled` normally (no raw
  vtable cast); all raw pointer-in-int/cast hacks were removed (`(void)`
  casts, `*(int *)` global hacks, `const_cast` only for CutToken's const
  source return).
- **`CSGoods::Init` closure and naming recheck (2026-12-22):** `CSGoods::Init`
  is at **100%** (`0x10008130`). The three residual hunks were source-shape/name
  issues: the int-times-float coordinate scaling uses plain float products
  (`m_xTovarName * g_scaleXBase`, no redundant `(double)` casts; VC6's front end
  keeps `fild`/`fmul` for the float form while `(double)int * float` emits
  `fld`/`fimul`, per compiler-source/probe checks), the `RECT` field stores and
  trailing `unk_149B8/BC/C0` zero stores follow the reference order, and the
  `0x10014140` CRT stack-probe annotation is `__chkstk` (the `__alloca_probe`
  spelling from IDA is the same `chkstk.obj` alias, while our PDB survivor is
  `__chkstk`). Naming audit fixes: `g_scratchBuffer` (0x10024528) was not a
  scratch buffer but the `[Common] PATH` prefix used by
  `LoadTextureName`/`LoadCachedImage`, now `g_texturePath`; the
  `STATUS_GetIniRect` locals are renamed `left/right/top/bottom` to match
  their `RECT` roles and scaling axes. `datacmp` remains 1078 variables /
  0 issues, `verexp` empty, 12 vtables 100%.
- **LoadCachedImage (0x10012d40) and LoadTextureName (0x10012c90) exact and
  naming/REA recheck (2026-12-22):** both rows are now `100%`. REA IDA/Ghidra
  bodies confirm the 2-byte prefix copy, 253-byte zero fill, `strcat`
  prefix/name, cache-name scan, `LoadSprite` handle/error path and cache append.
  The prefix globals are `word` values at `0x100486C8`/`0x100486CC`; the
  functions copy them with `memcpy(..., 2)` and clear `0xFD` bytes, matching the
  shared TOWN/MENU form. Appending through `g_surfaces[g_surfaceCount]`,
  `g_cacheNames[g_surfaceCount]` and `g_surfaceCount++` gives the reference
  handle-in-EDX/index-in-EBX allocation and store/increment order. No reference
  string names either helper or its parameters (`name`/`prefix` follow their
  `strcat` and cache-key roles). `datacmp` remains 1078 variables / 0 issues,
  `verexp` empty, 12 vtables 100%.
- **`CLogBook::Init` (0x100016c0) exact and naming/REA recheck (2026-12-22):**
  the four nation labels are created on `m_canvasSurface` (`+0x8`, the first
  surface) rather than `m_backgroundSurface` (`+0x4`, the copied background);
  the reference loads `[ebx+8]` at `0x10001a54`, and every other field, call,
  branch and SEH handler matches. The canonical `CLogBook::Init()` string
  anchors the name; row is now `100%`.
- **`CSStuff::Init` (0x1000bcb0) closure and naming/REA recheck (2026-12-22):**
  row is now `100%`. REA fixes: the officer sprite/resource names read
  `GAME_OFFICER::m_filename` (`+0xD4`), not `m_name`; `STATUS_PATH::GetPairScaled`
  has the reference five stack arguments (`?GetPairScaled@STATUS_PATH@@QAEXPBD0PAHMM@Z`,
  `retn 14h`) and preserves the reference behavior of scaling both axes by `sx`;
  call sites pass `g_scaleXBase, g_scaleYBase`. Source-shape closure: the
  function-scope `int buttonFlags = 15` with `buttonFlags | 0x10` reproduces the
  reference `mov edi, 0xf` / `or edi, 0x10` constant allocation, the unsigned
  officer index matches the reference `[ebx+edx+0x2ac0c]` LEA operand order, and
  direct `g_player->m_children[childIndex]` accesses match the reference
  cur-then-ratio store order. REA body recheck confirms every branch, call, field
  and SEH handler; the canonical `"CSStuff::Init()"` string anchors the name.
  The `catch (int)` `throw 0` ThrowInfo pointer at `0x1001e4c8` is catalogued as
  `_TI1H` (`void *`), so the remaining exception-type reference resolves on both
  sides and the row is exact (`100.00%`).
- **`CSStuff::DrawOfficers` (0x1000d180) exact and naming/REA recheck (2026-12-22):**
  row is now `100%`. REA IDA/Ghidra bodies confirm every branch, call, field
  and offset. Source-shape closure: `rowHeight` is left uninitialized for
  `sscanf`, the scale uses plain `int * float` (`fild`/`fmul`), `totalHeight`
  is initialized before the first `SetState`, the outer loop is a
  `while (start < 6)`, the skill loop increments `skillIndex`/`statPtr` then
  advances `skillName`, the selected-image test compares
  `m_selectedOfficer != start`, and the final button state is a short-circuit
  boolean expression. `STATUS_DrawText`'s flags parameters were corrected
  from `char` to `int` to match the reference dword loads at every call site.
  No reference string names `DrawOfficers` or `STATUS_DrawText` parameters;
  the method name and field names (`m_flags`, etc.) are kept as semantic
  names. `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12
  vtables 100%.
- **STATUS_PATH::ResolveHashString (0x10010210) closure and REA recheck
  (2026-12-23):** row is now `100%`. REA IDA body confirms the 48-byte function:
  both null guards (`test esi,esi; jz loc_1001023B` and `test eax,eax; jz
  loc_1001023B`) jump to the shared epilogue without writing EAX, then
  `sprintf(buffer, "#%s#", text)` and `ResolveIni(buffer)` run. Replacing the
  two early `return` paths with `if (buffer && text) { ... return
  ResolveIni(buffer); }` reproduces the reference guards and epilogue exactly
  (VC6 C4715 expected, matching the other EAX-preserving guard functions).
  The canonical PDB symbol `?ResolveHashString@STATUS_PATH@@QAEPBDPADPBD@Z`
  anchors the signature; no reference string names the method or parameters,
  and `buffer`/`text` match the sprintf destination/format-source roles.
  `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%,
  `.text` parity `0x1b30a`.
- **LOCALIZED_PATH::ResolveIni (0x10010090) closure (2027-01-01):** row is
  now **100.00%** (was 93.19%). The reference body is instruction-identical
  (139/139 normalized instructions) to ISLAND `LOCALIZED_PATH::ResolveIni`
  `0x10001300`, which was already at 100.00% with the file-local
  `static __inline char *ExtractIniToken(const char *source, char *out, const
  char *delim)` form and the separate `strncat`/`next` sequence. Porting that
  clean form into `sd1_source/STATUS/u_path.cpp` (keeping STATUS's
  `extern char g_iniKeyDelim[]` and `g_defaultStrings`) reproduces the
  reference prologue/register allocation and the direct
  `GetPrivateProfileStringA` IAT call; the former `STATUS_PATH` prologue hoist
  and `call ebx` residue are gone. The previous note's claim of an
  unavoidable VC6 scheduling/register tie was wrong. Canonical PDB symbol:
  `?ResolveIni@LOCALIZED_PATH@@QAEXPAD@Z` (`void`, `char *source`). After
  rebuild: STATUS Accuracy/Progress **99.995246%** (`reccmp` prints
  100.00%; single remaining below-100 row is `STATUS::Execute` at 98.92%),
  Implemented **228 / 228**, `.text` parity **`0x1b18a`** on both sides,
  `datacmp` **212 variables / 0 issues**, `verexp` empty, 12 vtables 100%.
  The 384-byte body still zeroes `destination[1024]`, finds `#` with
  `FindMarker`, extracts each key token, calls
  `GetPrivateProfileStringA("main", keyName, g_defaultStrings, returned,
  sizeof(returned), m_ini)`, appends `returned`, repeats on the next marker
  and copies `destination` back into `source`.
- **STATUS_PATH::ResolveAt (0x10010240) functional identity and REA recheck
  (2026-12-25):** row is now **87.19%** (up from 57.46; STATUS
  Accuracy/Progress 93.16, Implemented 229 / 229, `.text` parity `0x1b2fa`,
  `datacmp` 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%). REA
  IDA/Ghidra asm confirms the full 624-byte body: zero `destination[1024]`;
  `segmentStart = source`; `marker = FindMarker(source, g_atMarker)` with the
  no-marker early exit; `strncat(destination, segmentStart, marker -
  segmentStart - 1)`; inlined token extraction from `marker` into `keyName`
  (`keyCursor`/2-byte delimiter scan, `remaining`/`length` split, guarded
  `++keyCursor`, `afterKey`/`segmentResume`); `GetPrivateProfileStringA(app,
  keyName, g_defaultStrings + 4, returned, 0x400, m_dir)` (the reference
  passes `this + 0`, i.e. `m_dir`, not `m_ini`); `ResolveIni(returned)`;
  recursive `ResolveAt(app, returned)`; `$` expansion into `expanded` with the
  reference `expandedLength = 0`/`expanded[0] = 0` order, `if (returned)` guard
  and `for (charIndex = 0; charIndex < strlen(returned) + 1; ++charIndex)`
  loop (including `m_language` substitution); `strcpy(returned, expanded)`;
  `strcat(destination, returned)`; `marker = FindMarker(afterKey,
  g_atNextMarker)` with loop continuation; trailing `if (segmentResume)
  strcat(destination, segmentResume)`; inline `strcpy(source, destination)`
  tail whose leftover EAX is `strlen(destination) + 1` (no explicit success
  return, C4715 expected). The reference array layout (`returned -0x1000`,
  `expanded -0xc00`, `destination -0x800`, `keyName -0x400`), two scalar
  slots (`afterKey -0x1008`, `segmentResume -0x1004`), `this` in EBX, `marker`
  in EDI, `keyCursor` in EBP/spilled, and prologue `push ebx; push esi; mov
  ebx,ecx; push edi` are reproduced. Remaining diff is the documented C2
  slot/register tie (same as DIALOG_TERMINAL/INTRODUCTION/INTRODUCTION_NEW
  ResolveAt): the reference keeps the early-return epilogue at the shared
  exit, reloads `segmentResume` at the loop-top jump target, tests
  `keyCursor` before the `keyName` pointer, and uses EDX for the `length` guard
  copy where ours keeps EBX-only reload, hoists `lea keyName` above `add
  esp`, and copies the guard through EAX; all statements, branches, calls,
  fields and data match.
- **STATUS_PATH::GetPairScaled (0x10010fb0) closure and REA recheck (2026-12-22):**
  row is now `100%`. The reference body wraps the expansion loop and the final
  `strcpy(localizedKey, expanded)` in `if (localizedKey != NULL)`, and stores the terminator
  `expanded[outPos] = 0` inside both the `$` and the ordinary-character
  branches. That source shape reproduces the reference `test ebx,ebx` guard,
  `xor esi,esi`/`expanded[0]=0` initialization order, the `edx` destination
  register and `i` spill in `[esp+10h]`, and the duplicated terminator stores.
  REA IDA/Ghidra bodies confirm the loop/strcpy/sscanf/scaling behavior;
  the canonical signature string and `retn 14h` confirm the five stack
  arguments. `datacmp` remains 1078 variables / 0 issues, `verexp` empty,
  12 vtables 100%.
- **STATUS_PATH::GetPair (0x10010e90) closure and REA recheck (2026-12-22):**
  row is now `100%`. REA IDA/Ghidra bodies confirm the same `$` language
  expansion and `sscanf(localizedKey, "%d,%d", out, out + 1)` behavior as
  `GetPairScaled`: the reference guards the loop and `strcpy(localizedKey, expanded)`
  with `if (localizedKey != NULL)` and stores `expanded[outPos] = 0` inside both the
  `$` and ordinary-character branches. Mirroring that source shape reproduces
  the reference `test ebx,ebx` guard, initialization order, destination
  registers and spill slots. No reference string names the method or its
  parameters; `app`/`key`/`out` match their `GetPrivateProfileStringA` and
  `sscanf` roles.
- **STATUS_PATH::GetRectScaled (0x100108d0) closure and REA recheck (2026-12-22):**
  row is now `100%`. Like `GetPairScaled`, the reference guards the `$` language
  expansion and `strcpy(localizedKey, expanded)` with `if (localizedKey != NULL)` and stores
  `expanded[outPos] = 0` inside both the `$` and ordinary-character branches.
  The four coordinate scalings use plain `int * float` products (no redundant
  `(double)` casts), which yields the reference `fild`/`fmul` form for all four
  axes. REA IDA/Ghidra bodies confirm the `GetPrivateProfileStringA` +
  `ResolveIni`/`ResolveAt` string load, expansion loop, `sscanf` of four ints
  and `x`/`y` scaling; parameter names (`app`, `key`, `out`, `sx`, `sy`) match
  their reference roles and no reference string names the method or parameters.
  `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%.
- **STATUS_PATH::GetRect (0x10010a40) closure and REA recheck (2026-12-23):**
  row is now `100%`. Like `GetRectScaled`, the reference guards the `$` language
  expansion and `strcpy(localizedKey, expanded)` with `if (localizedKey != NULL)` and stores
  `expanded[outPos] = 0` inside both the `$` and ordinary-character branches.
  Mirroring that source shape reproduces the reference `test ebx,ebx` guard,
  delayed `push edi`, spill slots and `sscanf` of four ints; the four output
  coordinates remain `left`, `top`, `width + left`, `height + top`. REA
  IDA/Ghidra bodies confirm every branch, call and field; no reference string
  names the method or its parameters. `datacmp` remains 1078 variables / 0
  issues, `verexp` empty, 12 vtables 100%.
- **STATUS_PATH::GetRectWithText (0x10010d30) closure and REA recheck
  (2026-12-23):** row is now `100%`. Like `GetRect`, the reference guards the
  `$` language expansion and `strcpy(localizedKey, expanded)` with `if (localizedKey != NULL)`
  and stores `expanded[outPos] = 0` inside both the `$` and ordinary-character
  branches, matching the delayed `push edi`/`pop edi` placement and spill
  slots. REA IDA pseudocode confirms the expansion, `sscanf` of four ints plus
  the trailing `%s` into `extra`, and the `left`/`top`/`width + left`/
  `height + top` outputs. The canonical symbol signature
  `?GetRectWithText@STATUS_PATH@@QAEXPBD0PAHPAD@Z` anchors the four parameters;
  no reference string names the method or its parameters. `datacmp` remains
  1078 variables / 0 issues, `verexp` empty, 12 vtables 100%.
- **STATUS_PATH::GetRectEx (0x10010b90) closure and REA recheck (2026-12-23):**
  row is now `100%`. Like the neighboring `GetRect*` helpers, the reference
  guards the `$` language expansion and `strcpy(localizedKey, expanded)` with
  `if (localizedKey != NULL)` and stores `expanded[outPos] = 0` inside both the `$` and
  ordinary-character branches. REA IDA/Ghidra bodies confirm the
  `GetPrivateProfileStringA` + `ResolveIni`/`ResolveAt` load, expansion loop,
  `sscanf` of four ints, and the four scaled outputs (`left*sx`, `top*sy`,
  `(width + left)*sx`, `(height + top)*sy`) with the reference `fild`/`fmul`
  form. The canonical signature string
  `?GetRectEx@STATUS_PATH@@QAEXPBD0PAHMM@Z` anchors `app`/`key`/`out`/`sx`/`sy`;
  no reference string names the method or its parameters. `datacmp` remains
  1078 variables / 0 issues, `verexp` empty, 12 vtables 100%, `.text` parity
  `0x1b31a`.
- **STATUS_PATH::ExpandText (0x10010840) closure and REA recheck (2026-12-23):**
  row is now `100%` raw. REA IDA/Ghidra bodies confirm the full expansion body:
  null-source return, `ResolveIni(source)`, `strcpy(m_key, source)`,
  `source[0] = 0`, the `\`+`n` to newline loop over `m_key` (using
  `m_key[sourceIndex + 1] == 'n'`), and the trailing terminator store. The loop
  is a `do { ... } while (sourceIndex < strlen(localizedKey));` (the reference has no
  initial length pre-check), reads the current character into a local `char
  ch = m_key[sourceIndex]` before testing it (reference `mov al, [ebx+edx]` /
  `cmp al, 0x5c`, `[ebx+edx]` SIB order), and the else branch stores `ch` then
  increments `sourceIndex` separately. The canonical PDB symbol has no
  reference string naming the method or parameters; `source` matches the
  in-place expansion role (header declaration aligned to `source`). `datacmp`
  remains 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%, `.text`
  parity `0x1b31a`.
- **STATUS_CreateLabel (0x10005C40) exact and REA/naming recheck
  (2026-12-23):** row is now `100%`. REA IDA/Ghidra bodies confirm the marker
  parsing, font measurement, marker flags, RGB/RGBFONT parsing, coordinate
  scaling, drawX/drawY adjustments, `OffsetRect` and `STATUS_DrawText` call;
  every reference call, branch, field and instruction is present. Source
  shape: `red`/`green`/`blue` inside the RGB block reproduce the reference
  frame packing (drawX shares red slot, drawY green slot), `xMarker`/`yMarker`
  initializers precede `alreadyScaled`, `m_rect.top` is cleared before
  `m_rect.left`, the scaling expressions use the reference float-ternary/int
  form (`fld`/`fild`/`fmul`), denominator scale is held in a local `scale` for
  the `fld g_scaleXBase`/`fadd g_fontScaleBias` order, `desc->m_x/m_y` are
  assigned from scaled expressions and `drawX/drawY` from the stored fields,
  and the draw call reloads `desc->m_flags`. The last x-scaling register
  tie-break (reference loads `markerX` into `edx` then `baseX` into `eax`,
  `add eax,edx`) was caused by TU header state: `STATUS.h` pulled
  `sound_api.h` and its `cvector.h` into every STATUS translation unit. Replacing
  that with a `class SOUND_API;` forward declaration in `STATUS.h` and
  including `sound_api.h` only in `u_control.cpp` (the other callers already
  included it explicitly) reproduces the reference instruction/register order
  and leaves every other STATUS row unchanged. Naming/type recheck: no
  reference string names the helper or parameters; `xMarker`/`yMarker` hold
  the `FindMarker` substring pointers (`const char *`), and semantic names
  match marker/measure/draw roles. `datacmp` 1078 variables / 0 issues,
  `verexp` empty, 12 vtables 100%, `.text` parity `0x1b29a`.
- **STATUS_UI_WRAPPER::STATUS_UI_WRAPPER (0x100110F0) exact (2026-12-25):**
  row is now `100%` (raw 57.83% -> 100%). REA confirms the constructor caches
  the API in `m_api` after writing `g_uiApi`, then routes both `GetService`
  chains and `GetCoreInterface` through `m_api` (`mov ecx,[esi]` before each
  call and vtable reloads between service pairs), rather than keeping the
  parameter pointer in `edi`/vtable in `ebx`. Switching the three calls to
  `m_api->...` reproduces the reference exactly. `datacmp` remains 1078
  variables / 0 issues, `verexp` empty, 12 vtables 100%, `.text` parity
  `0x1b30a`.
- **STATUS_UI_WRAPPER::ProcessMessage (0x10011670) exact closure and REA
  recheck (2026-12-26):** row is now raw `100.00%` (was effective 100% / raw
  99.70%; the only residual was the shared epilogue schedule `pop ebx` before
  the two draw-position stores instead of between them). REA IDA/Ghidra bodies
  confirm the widget/modal guards, point translation, `m_closeFlag`
  callback/reset loop, 0x200 move dispatch, 0x202 active/inactive branches,
  0x201 click activation, 0x100 wParam==9 wrapped search and default
  active-widget dispatch. Like the sibling MAP/TOWN/MENU `ProcessEvent` rows,
  the draw position at `+0x0C..+0x13` is modeled as `POINT m_drawPos` assigned
  `m_drawPos = localPoint;`, and the local becomes `POINT localPoint` with `localPoint.x`/`localPoint.y` (widget
  calls pass `(int *)&localPoint`), which reproduces the reference struct-copy store
  schedule (`pop ebp; mov [esi+0Ch],ecx; pop ebx; mov [esi+10h],edx`) exactly.
  `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%.
- **CSChest::ButtonCallback (0x10007B60) closure and REA recheck (2026-12-23):**
  row is now `100%`. REA IDA body confirms the full body: button state save/reset
  (`m_dragStep`/`m_result`), `BlitImageAuto` of the current button surface, the
  `clicked || dragStep` guard, the `m_id` switch (exit/panel switches, 6/7
  `ProcessMessage(256, 38/40, 0)` loops, 8/9 edit top-line scroll and update)
  and the `m_redraw = 1` store, plus both EH catch handlers. The only residual
  was switch-block layout: VC6 emits case blocks in source order, and the
  reference block order is `6,7,0,2,1,3,5,8,9`; reordering the case labels to
  that order reproduces the jump table and all branch offsets exactly. The
  canonical `"void CSChest::ButtonCallback(CButton *b, char *Temp)"` string
  anchors the method and parameter names (`b`/`Temp`), and no semantic names
  conflict with reference strings. `datacmp` remains 1078 variables / 0 issues,
  `verexp` empty, `.text` parity `0x1b30a`; reccmp `--nolib` Accuracy/Progress
  **87.86%**.
- **CSChest::ProcessMessage (0x100079B0) closure and REA recheck (2026-12-23):**
  row is now `100%`. REA IDA/Ghidra bodies confirm the combined
  `iMsg == 256 || iMsg == 522` guard, the 0x20A wheel loop (`short delta =
  (short)(wParam >> 16)`, plain `delta * g_wheelDeltaScale` as `fild`/`fmul`,
  `abs(steps)` in the loop condition, `steps > 0 ? 38 : 40`), the wParam switch
  (27/38/40), and the wrapper dispatch with the original `iMsg`. Source-shape
  closure: keep the wheel branch nested inside the combined guard, use `short
  delta` (matching the reference `movsx eax, ax` / dword store), and pass `iMsg`
  directly instead of a mutable message local. `datacmp` remains 1078
  variables / 0 issues, `verexp` empty, 12 vtables 100%.
- **CSChest::Init (0x10006FD0) raw closure and REA recheck (2026-12-26):**
  row is now raw 100.00% (was effective 100% / raw 99.70%; the only residual
  was the compiler scheduling tie-break that placed `mov ebx, 0xf` one
  instruction earlier than the reference). Declaring `int buttonFlags = 15;`
  at the start of the `try` block instead of before it makes VC6 emit the
  reference order (`push 0x838`; `mov [ebp-4], edi`; `mov ebx, 0xf`; call
  `operator new`) exactly. REA IDA/Ghidra bodies confirm the new wrapper,
  background texture/working-surface setup, title loop, all 10 button
  creations, edit/scroll controls, inventory fields and `GetRectEx` call.
  Source-shape closure: `#pragma inline_depth(0)` around `Init` keeps
  `STATUS_CreateScroll` out-of-line as in the reference (its inlining had
  enlarged the frame to `0x12c` and inserted the GetString/sscanf/
  CreateCustomControl body), and the shared `int buttonFlags = 15` with
  `buttonFlags | 0x10` reproduces the reference `mov ebx, 0xf` /
  `mov edi, ebx` / `or edi, 0x10` constant allocation. The canonical
  `"void CSChest::Init()"` string anchors the method name; it has no
  parameters. `datacmp` remains 1078 variables / 0 issues, `verexp` empty,
  12 vtables 100%, `.text` parity `0x1b1ca`.
- **STATUS::Init (0x10004500) closure and REA recheck (2026-12-22):**
  row is now `100%`. The reference runs `g_log = api->GetLog()` and
  `DeleteFileA(g_strStatusErrFileName)` before the `try` block (the MSVC EH
  state store `[ebp-4] = 0` follows those calls), then stores `g_api = api`
  and calls `GetCoreInterface`, `GetLayerId`/`GetService`, `SetWatcher`,
  `GetScreenSize`, `GetGameConfig` and `SetupCursor` through the `g_api`
  global, reloading it each time. The screen rectangle is cleared with
  `memset(&g_screenRect, 0, sizeof(g_screenRect))` before assigning `right`
  and `bottom` (the VC6 intrinsic expands to the four zero stores interleaved
  with the two assignments), and the earlier `api->` local form / field-wise
  zeroing caused the register and branch-shape diffs. REA IDA/Ghidra bodies
  and the canonical `"BOOL STATUS::Init(void * __api)"` log string confirm every
  branch, call, field and SEH handler. `datacmp` remains 1078 variables /
  0 issues, `verexp` empty, 12 vtables 100%, `.text` parity `0x1b52a`.
- **`STATUS_PLAYER::FireSlot` (0x10002ad0) closure and naming/REA recheck
  (2026-12-22):** row is now `100%`. REA IDA/Ghidra bodies confirm the early
  `3` return for a null officer, the six-slot scan, and the slot clear/zero
  return; the reference keeps the scan index in `eax` with the
  `slot = i; break;` found path followed by the `slot < 0` guard, which emits
  the reference `test eax, eax` / `jge` block. No reference string mentions the
  method or its parameter; `FireSlot`/`officer` match the call site role
  (`CSStuff::FireCurrentOfficer` removes the fired officer from `m_slots`).
  `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%,
  `.text` parity `0x1b2ea`.
- **CSGoods::ProcessMessage(iMsg, wParam, lParam) (0x100091D0) exact and REA/naming recheck
  (2026-12-23):** row is now `100%`. REA IDA/Ghidra bodies confirm the combined
  `iMsg == 0x100 || iMsg == 0x20A` guard with the nested wheel branch
  (`short delta = (short)(wParam >> 16)`, plain float `delta * g_wheelDeltaScale`
  as `fild`/`fmul`, `steps > 0 ? 38 : 40`), the switch over `wParam` (27, 13,
  37, 39, 38, 40), and the `m_wrapper->ProcessMessage(&point, iMsg, wParam,
  lParam)` dispatch with both SEH catch handlers. Source-shape closure: nest the
  wheel branch inside the combined guard so VC6 splits the `0x100`/`0x20A`
  blocks without duplicate compares; order the switch arms to the reference
  emitted block order; use the CSChest-style `oldSelection`/`next` locals for
  cases 38/40; and access the button as
  `((CButton *)m_buttons[...].m_control)->m_dragStep = 1` followed by
  `->Update()` so the vtable load stays after the store. The canonical
  `"BOOL CSGoods::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)"` string
  anchors the method and parameter names; no reference string names the local
  variables. `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12
  vtables 100%, `.text` parity `0x1b31a`.
- **CSGoods::ProcessMessage(LPBYTE) (0x10009190) exact and REA recheck
  (2026-12-23):** row is now `100%`. REA IDA body/pseudocode confirm the
  `pMData` null guard, the copied 16-byte `MESSAGE_HEAD`, `head.type == 0x17`
  setting `m_rebuild = 1` and the `1` return. The reference null path returns
  the null `pMData` in EAX with no explicit `xor eax,eax`, so the source uses
  the early `if (!pMData) return 0;` form followed by the straight-line body;
  that reproduces the reference `jne` over the early epilogue and the `nz`
  branch around the `[ecx+0x3C]` store. No reference string names the method
  parameters; the canonical `"BOOL CSGoods::ProcessMessage(LPBYTE pMData)"`
  anchor names `pMData`. `datacmp` remains 1078 variables / 0 issues,
  `verexp` empty, 12 vtables 100%, `.text` parity `0x1b32a`.
- **CSGoods::CalculateVirtualWeight (0x10008d30) exact and REA recheck
  (2026-12-22):** row is now `100%`. REA IDA/Ghidra bodies confirm the loop,
  `m_type == 1` float weight branch (`fild`/`fimul`/`fmul`/`fiadd`/`__ftol`),
  integer weight branch, and accumulated return value. The only source-shape
  diff was branch direction: the reference tests `m_type == 1` and takes the
  float path on equality (`je`), so the source uses `if (m_type != 1)` for the
  integer path and `else` for the float path. No reference string names the
  method or its locals; the canonical `g_strLogCSGoodsCalculateVirtualWeight`
  string anchors the method name. `datacmp` remains 1078 variables / 0 issues,
  `verexp` empty, 12 vtables 100%.
- **STATUS_FONT::~STATUS_FONT (0x10011FA0) exact and REA recheck
  (2026-12-22):** row is now `100%`. REA IDA/Ghidra bodies confirm the
  single loop test (`i < m_fontCount`, no outer `if`), `DeleteObject` on
  `m_fonts[i].font`, `ReleaseSpriteDC`/`ReleaseSprite`, `delete m_path`
  and the final `m_fontCount = 0`. Source shape: the loop is written
  directly without an outer `if`, and the pointer delete goes through a
  local `STATUS_PATH *path = m_path; if (path) delete path;` (the local
  preserves the reference `mov eax,[count]; test eax,eax` test and
  post-loop `xor ebx,ebx` placement). Per-file `/Gy` on `s_chest.cpp`,
  `u_control.cpp`, `u_path.cpp`, `u_ui.cpp` reproduces the reference
  COMDAT folding of the empty `ret` stubs at `0x10013500`; the catalogue
  survivor names were updated to the current PDB publics (`0x10001010`
  `?CreateState@Entity`, `0x10001670` `?Update@CControl`, `0x10013500`
  `?Scroll_Tovar@CSChest`). `datacmp` remains 1078 variables / 0 issues,
  `verexp` empty, 12 vtables 100%, `.text` parity `0x1b31a`.
- **REA functional-identity recheck (2026-12-22):**
  `STATUS_UI_WRAPPER::ProcessMessage` now dispatches unmatched messages to the
  hovered widget (the reference `default` path) and uses the reference switch
  decision tree; `STATUS_DrawText` first `DrawSpriteBlend` now uses the
  second (2x canvas) sprite `tempSurface`, not `textSurface`;
  `STATUS_UI_WRAPPER::RemoveWidget` scans all widgets and returns the matched
  index when `m_hover` already equals it; `STATUS_UI_WRAPPER::UpdateAll` is
  `void` (all call sites ignore EAX and the reference epilogue has no return
  load), with the catalogue symbol updated to `QAEXXZ`; `CScroll::~CScroll` resets
  `m_enabled = 1`, `m_pageSize = 0`, `m_orientation = 0`; panel destructors
  cache `m_wrapper` in a local pointer before releasing/deleting it. Float
  expressions now load the reference read-only globals (`g_zeroFloat`,
  `g_editHelpExtraWidth`, `g_rankThresholdScale`, `g_fontScaleBias`,
  `g_oneFloat`, `g_half`, `g_typeIconScale`, `g_scrollThumbPadding`,
  `g_screenBaseHeight`, `g_screenRoundingBias`, `g_screenBaseWidth`) instead
  of duplicated literals; `g_zeroFloat` is `extern const float` in `.rdata`
  (datacmp clean; `g_rankThresholdScale` and `while(1)` loop shape in
  `UpdateExperience`). `g_unk_25D68[0x154]` stays unnamed: the only reference
  use is the `rep stosd` zeroing at the end of `STATUS::Init`, with no readers.
- **`CLogBook` layout closure:** `m_lines` is 16385 entries
  (`+0x9E9C..+0x19E9F`), placing `m_lineCount` at `+0x19EA0`, `m_firstLine`
  `+0x19EA4`, `m_currentQuest` `+0x19EA8` and `m_wrapper` at `+0x19EAC`
  (class size `0x19EB0`) as in the reference; this closed
  `CLogBook::ProcessMessage`/`Execute`/`Start`/`SetCurrentQuest`/ctor/dtor at
  100%. The canonical `CLogBook::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD
  lParam)` signature string matches the source parameter names, and the REA
  body confirms the same branches, calls and SEH handlers.
- **Canonical naming audit:** reference signature strings kept as anchors
  (`CLogBook::SetCurrentQuest`/`EditHelpCallback`/`NewPage`/`ButtonCallback`
  and `CSChest::Scroll_Tovar` now use the canonical `void` returns and
  `CScroll *s, char *Temp` names, with the catalogue symbols updated;
  `BlitRect` keeps its two unnamed trailing `dword` parameters).
  UI manager `Execute`/`Dispatch`, `Remove`, and `RemoveWidget` loop shapes
  now follow the reference pseudo-code; remaining low rows are register /
  frame / branch-layout residues.
- **Low-row residue evidence:** top low rows are `STATUS::Execute` 85.7%,
  `STATUS_PATH::ResolveAt` 87.2%, `CSStuff::CalculateVirtualMoney` 89.3% and
  `CLogBook::ListPages` 91.1%.
  These retain the full branch/call/field set; their differences are
  register allocation, branch layout and frame-slot ordering.
- **BlitImageRect (0x10013330) exact and REA recheck:** like the neighboring
  blit helpers, the rejected-handle path in the reference leaves EAX untouched
  (no `xor eax, eax`; C4715 expected) instead of returning zero. Removing
  `return 0;` makes the row `100%`. REA IDA body confirms the
  `surface >= -2 && image >= 0` guard, `GetSpriteRect(image, &src)`,
  `ClipScreenRects(&src, dst)` and
  `DrawSpriteBlend(0, surface, image, dst, &src, flag)` with `ret 8` and all
  calls/arguments in order. No reference string mentions the name or
  parameters; `surface`/`image`/`dst`/`flag` match their reference roles.
- **BlitImage (0x10013390) exact and naming recheck:** the accepted branch
  returns `DrawSpriteBlend` directly; the rejected-handle path leaves EAX
  untouched in the reference (C4715 expected) instead of zero-initializing a
  result local. No reference string mentions `BlitImage` or its parameters;
  the semantic `surface`/`image`/`rect`/`dx`/`dy`/`flag` names match the
  reference roles (`dx`/`dy` are used by `OffsetRect`, `image` by
  `GetSpriteRect`, `flag` by `DrawSpriteBlend`). REA body recheck matches:
  `GetSpriteRect(image, &src)`, `OffsetRect(rect, dx, dy)`,
  `ClipScreenRects(&src, rect)`, `DrawSpriteBlend(0, surface, image, rect,
  &src, flag)`.
- **CSStuff::Realize (0x1000d7b0) exact and naming/REA recheck:** REA IDA/Ghidra
  bodies confirm every branch, call, field and SEH handler; the canonical
  `CSStuff::Realize()` log string anchors the method name/signature. The
  remaining diffs were source shape: `if (repScore < 0) ... else ...` (reference
  branch direction), and adding 3 to `repIndex` before `STATUS_CreateLabel`
  followed by `m_reputationText[repIndex]` (reference `add edi,3` before the
  call and `shl edi,7`/base `+0xeaac` after it, instead of folding `+3*0x80`
  into the displacement). All used identifiers rechecked as semantic; no
  `ref` string names were renamed. Local names are kept because `/Od` local
  frame ordering is name-hash sensitive; row is now `100%`.
- **BlitRect (0x10013400) exact and naming recheck:** the accepted branch
  returns `DrawSpriteBlend` directly; the rejected-handle path has no explicit
  return value in the reference (C4715 expected, EAX left untouched) rather
  than a zero-initialized result. The fourth/fifth `dword` parameters are
  unused (the body never calls `OffsetRect`); the earlier `dx`/`dy` header
  names were naming-audit errors and are now unnamed.
- **DrawImageRaw (0x100134a0) exact and naming/REA recheck:** the reference
  signature order is `(surface, image, RECT *dst, RECT *src, int flag)`; the
  earlier `src`/`dst` parameter names were swapped. REA body confirms
  `ClipScreenRects(src, dst)` receives ecx = 4th argument (`src`), edx = 3rd
  argument (`dst`), and `DrawSpriteBlend(0, surface, image, dst, src, flag)`
  pushes the 3rd argument as `dst` and the 4th as `src`. The call site
  `DrawImageRaw(surf, surface, &surfaceRect, &rect, 0)` already passes
  `dst = &surfaceRect`, `src = &rect` (offset copy), so only the declaration
  was corrected; row is now `100%`. No reference string mentions the name or
  parameters.
- **STATUS_UI_WRAPPER::CreateEdit (0x10011300) exact and REA recheck:** the
  reference failure path calls `CControl::~CControl` once before
  `operator delete`; the explicit `edit->~CEdit()` was a duplicate destructor
  call on top of `delete edit`. Removing the explicit destructor makes the row
  `100%`, with successful path, `m_font` store, engine SEH frame and field
  writes verified against the reference body.
- **STATUS_UI_WRAPPER::CreateCustomControl (0x10011400) exact and REA recheck:**
  the reference failure path calls `CScroll::~CScroll` once before
  `operator delete`, via `delete`; the explicit `customControl->~CScroll()` was
  a duplicate destructor call. REA IDA/Ghidra bodies confirm the new/Setup
  failure path, `m_flags |= 0x10`, widget append (`m_widgets[count]->m_type = 1`)
  and SEH frame; removing the explicit destructor makes the row `100%`.
- **DrawImageRect (0x10013210) exact and naming/REA recheck:** the accepted
  branch returns `DrawSpriteBlend` directly; the rejected-handle path has no
  explicit return value in the reference (C4715 expected, EAX left untouched)
  instead of returning zero. The semantic `image`/`dx`/`dy`/`flag` names match
  the reference roles (`image` in `GetSpriteRect`/`DrawSpriteBlend`, `dx`/`dy`
  in `OffsetRect`, `flag` passed to `DrawSpriteBlend`); no reference string
  mentions the name or parameters. REA IDA/Ghidra bodies confirm
  `GetSpriteRect(image, &src)`, `dst = src`, `OffsetRect(&dst, dx, dy)`,
  `ClipScreenRects(&src, &dst)`,
  `DrawSpriteBlend(0, g_currentSurface, image, &dst, &src, flag)`. Row is now
  `100%`.
- **BlitImageAuto (0x100132a0) exact and REA recheck:** like `DrawImageRect`,
  the rejected-handle path has no explicit return value in the reference
  (C4715 expected, EAX left untouched); removing `return 0;` makes the row
  `100%`. REA IDA/Ghidra bodies confirm the `surface >= -2 && image >= 0`
  guard, `GetSpriteRect(image, &src)`, `dst = src`, `OffsetRect(&dst, dx, dy)`,
  `ClipScreenRects(&src, &dst)` and
  `DrawSpriteBlend(0, surface, image, &dst, &src, flag)` with `ret 0xc`.
  No reference string mentions the name or parameters.
- **CSChest::NewInventorySelect (0x10007d40) exact and REA recheck:** row is
  now `100%`. REA IDA body confirms the branch/call/field sequence and the
  three visible catch groups. The reference EH table (`maxState 10`, try states
  3 and 5, outer range 0..8, outer catch 9) shows two additional inner
  try/catch wrappers whose bodies are non-throwing and were eliminated by the
  front end while still consuming two EH states each: the `extern "C"`
  `sprintf(fileName, ...)` (states 1,2) and `m_editInvText->m_topLine = 0`
  (states 7,8). Restoring those wrappers with the reference log globals
  `g_strSprintf` / `g_strLogEditInvTextClearCursor` reproduces the reference
  state stores and the `push 0x1000` / `lea ecx` argument order, matching
  `100%`. The canonical signature string
  `"void CSChest::NewInventorySelect(long clikstr)"` anchors the method and
  `clikstr` parameter; `"EditInvText->curmystr = 0;"` is a log label for the
  shared `CEdit::m_topLine` (`+0x1988`) store, whose semantic name is kept
  (used across modules). The first `sprintf(buffer, ...)` is not wrapped.
- **STATUS::ProcessMessage(LPBYTE) (0x100050f0) closure and REA recheck:**
  row is now `100%`. The reference copies the full 16-byte `MESSAGE_HEAD` from
  `pMData` into the stack frame before `g_ui.Broadcast((dword)pMData)`; using
  only a local `dword type` lost the other three copies and the frame size.
  With `MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pMData)->head;` and
  `if (head.type == 0x17)`, the reference copy sequence, `push eax` ordering,
  `cmp esi, 0x17` and SEH handlers match exactly. REA IDA/Ghidra bodies confirm
  every branch/call/field; the canonical `"STATUS::ProcessMessage(LPBYTE
  pMData)"` string anchors the parameter name.
- **CScroll::Setup (0x10012850) exact and REA recheck (2026-12-23):**
  row is now `100%`. REA IDA/Ghidra bodies confirm the full body: `m_id`/
  `m_state`/`m_rect`/`m_enabled`, the `m_orientation`/`m_pageSize`/`m_userData`
  parameter stores, the zero/fixed scroll fields (`m_pos`, `m_min`, `m_max`,
  `m_secondButton`, `m_firstButton`, `unk_1A8`, `unk_1AC`, `m_dirty`), the
  `UpdateThumb()` call and `return 1`; no reference string names the method or
  parameters. The earlier row stored `m_thumbPos`/`m_thumbSize` redundantly
  (both are unconditionally set by `UpdateThumb`), adding code; removing those
  two stores and ordering the reset stores before the parameter assignments
  (`m_pos`/`m_min`/`m_max`/`m_secondButton`/`m_firstButton`, then
  `m_orientation`/`m_pageSize`/`m_userData`, then `unk_1A8`/`unk_1AC`/
  `m_dirty`) reproduces the reference `/Og` schedule with sequential
  load/store pairs for the three arguments and the exact zero-store order.
  `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%,
  `.text` parity `0x1b2fa`; reccmp `--nolib` Accuracy/Progress **87.97%**.
- **CScroll::UpdateThumb (0x100128F0) exact and REA recheck (2026-12-23):**
  row is now `100%`. REA IDA/Ghidra bodies confirm the min/range/height,
  thumb-size/position and `SetEnabled` arithmetic; no reference string names
  the method or locals, so semantic names are retained. Source-shape closure:
  compute `rangeF` and the final `SetEnabled` comparison directly from
  `m_max - m_min`, select the divisor as
  `(rangeF != g_zeroFloat) ? rangeF : g_oneFloat`, keep `divisor`/`pageF`/
  `usable` float and `denom` double with a float cast in its zero test, and
  assign the size/position members directly. This reproduces the reference
  `ebx`/`edi` register allocation and branch layout exactly. `datacmp` remains
  1078 variables / 0 issues, `verexp` empty, 12 vtables 100%, `.text` parity
  `0x1b30a`; reccmp `--nolib` Accuracy/Progress **87.75%**.
- **CEdit::InputChar (0x1000F9D0) exact and REA recheck (2026-12-23):**
  row is now `100%`. REA IDA/Ghidra bodies confirm the mode-2 digit guard,
  printable-ASCII/high-byte validation, clear-flag reset, `strlen`/`m_maxLen`
  insertion guard, append/shift branches and cursor/redraw updates. No
  reference string names the method or its parameter; the canonical PDB symbol
  `?InputChar@CEdit@@QAEHI@Z` and semantic `ch` name are retained. Source shape
  uses the reference validation branch form (`result` flag with `if (result)`)
  and the `m_cursor != length` / `4095 > m_cursor` operand order, reproducing the
  reference register allocation and branch layout. `datacmp` remains 1078
  variables / 0 issues, `verexp` empty, 12 vtables 100%, `.text` parity
  `0x1b30a`; reccmp `--nolib` Accuracy/Progress **87.64%**.
- **CEdit::HandleKey (0x1000FAD0) exact and REA recheck (2026-12-23):**
  row is now `100%`. REA IDA/Ghidra bodies confirm the case-46 delete path
  (`m_clearFlag` clear, `strlen`, cursor-bounded `memcpy` of `4094 - cursor`,
  no cursor change), case 37/39 cursor movement, case 13 `m_result = 1`, arrow
  keys clear-flag/redraw, case 8 backspace clear/`memcpy`/`m_text[length-1] = 0`
  and cursor decrement, and the shared default redraw. It is the same void
  helper shape as the already-closed `INTRO_TEXTBOX::HandleKey` and
  `MenuTextPanel::HandleKey`: reordering the switch arms to the reference
  emitted block order `46, 37, 39, 13, 35/36/38/40, 8`, with case 8 falling
  into the shared default redraw, reproduces the reference jump table, case
  tails and register allocation exactly. No reference string mentions
  `HandleKey`, `CEdit::HandleKey` or its `key` parameter; the canonical PDB
  symbol `?HandleKey@CEdit@@QAEXH@Z` and semantic `key` name are retained.
  `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%,
  `.text` parity `0x1b31a`; reccmp `--nolib` Accuracy/Progress **88.08%**.
- **STATUS_DATA::LoadSkills (0x10003D60) exact and loader closure (2026-12-22):**
  row is now `100%`. REA IDA/Ghidra bodies confirm the loop, `SetString`,
  inlined `GetField` fallback to `m_scratch` (`"0"` fill) and field offsets.
  The former diff was source shape: `STATUS_IDF::Close` was defined in the same
  TU (`a_idf.cpp`) and got inlined (extra `ebp` zero register across the early
  return and missing reference `call 0x10001270`). Moving the definition to
  `z_late.cpp` makes a_idf callers emit the reference out-of-line call and also
  closes `LoadShips`, `LoadCannons`, `LoadNations`, `LoadOfficers`, `LoadItems`
  and `LoadIslands` at 100%. No reference string names the method/parameters;
  the field keys (`name`, `filename`, `upgrade_per_point`, `min_value`,
  `max_value`, `text`) anchor the existing semantic names. `datacmp` remains
  1078 variables / 0 issues, `verexp` empty, 12 vtables 100%.
- **CSStuff::OfficerEditCallback (0x1000EBA0) exact and REA recheck
  (2026-12-23):** row is now `100%`. REA IDA body confirms the no-SEH callback
  body: `m_redraw = 1`, `Measure(..., g_strSampleAbcd_1, 0, &lineHeight)`,
  `min(m_lineCount, m_visibleLines)` for the vertical offset, the direct
  `edit->m_rect.top` term in the offset expression alongside the captured
  `top` local used for `y`, and the loop bound recomputed as
  `m_topLine + m_visibleLines` each iteration. Source-shape closure:
  `int lineHeight;` stays uninitialized for `Measure`'s out-parameter, the
  loop bound is no longer cached in a local (removes the extra frame slot,
  restoring `sub esp, 0x40c`), and the line-count minimum is the ternary
  `edit->m_lineCount > edit->m_visibleLines ? edit->m_visibleLines :
  edit->m_lineCount`, which reproduces the reference `ecx`/`eax` allocation
  and `jle`/`mov` sequence. No reference string names the callback or its
  parameters; the canonical PDB symbol
  `?OfficerEditCallback@CSStuff@@SIXPAVCEdit@@PAD@Z` anchors the signature and
  semantic `edit`/`userData` names are retained. `datacmp` remains 1078
  variables / 0 issues, `verexp` empty, `.text` parity `0x1b31a`; reccmp
  `--nolib` Accuracy/Progress **88.31%**.
- **STATUS_ParseRect (0x100052B0) exact and REA recheck (2026-12-23):**
  row is now `100%`. REA IDA/Ghidra bodies confirm the marker sequence
  (`xo:`/`yo:`/`xl:`/`yl:`/`xr:`/`yr:`), `FindMarker`/`STATUS_CutToken`/
  `sscanf` parsing, `rect->right/2` and `rect->bottom/2` center offsets,
  float scaling (`fild`/`fmul`/`fisub`) and the six result assignments. Source
  shape: locals are uninitialized (the reference else paths read the
  uninitialized center slot without a zero store), the coordinate scale is a
  plain `int * float` expression (no `(double)` casts), and separate
  `centerX`/`centerY` locals are stack-colored into the reference single
  center slot (`+0x14`), which also reproduces the reference register
  allocation (`value` `esi`, `rect` `edi`, `resultX` `ebx`, `resultY` `ebp`)
  and slots (`coordY +0x10`, center `+0x14`, `coordX +0x18`). No reference
  string names the locals or parameters; the canonical symbol
  `?STATUS_ParseRect@@YIXPBDPAUtagRECT@@PAH2@Z` anchors the signature and
  `value`/`rect`/`outX`/`outY`/`coordX`/`coordY`/`centerX`/`centerY` remain
  semantic names. `datacmp` remains 1078 variables / 0 issues, `verexp`
  empty, 12 vtables 100%, `.text` parity `0x1b31a`; reccmp `--nolib`
  Accuracy/Progress **88.43%**.
- **IsEditCharAllowed (0x1000F490) exact and REA/naming recheck
  (2026-12-23):** row is now `100%`. REA IDA/Ghidra bodies confirm the
  null-character reject, the alphanumeric `'A'..'Z'`/`'a'..'z'`/`'0'..'9'`
  accept chain, the high-byte `0xC0..0xDF`/`0xE0..0xFF` accept chain and the
  final `strchr(g_strTokenDelimiters, ch) != 0` lookup. Rewriting the second
  clause as the reference `(ch >= 0xC0 && ch <= 0xDF) || (ch >= 0xE0 && ch <= 0xFF)`
  early return reproduces the separate `mov eax, 1`/`ret` block and the exact
  branch layout. No reference string names the function or its parameter; the
  canonical PDB symbol `?IsEditCharAllowed@@YIHE@Z` anchors the name and the
  semantic `ch` name is retained. `datacmp` remains 1078 variables / 0 issues,
  `verexp` empty, 12 vtables 100%, `.text` parity `0x1b32a`; reccmp `--nolib`
  Accuracy/Progress **88.69%**.
- **STATUS_UI_MANAGER::Remove (0x10013590) exact and REA recheck
  (2026-12-23):** row is now `100%`. REA IDA/Ghidra bodies confirm the null
  panel and `UI_PANEL::Stop()` guards, scan for the matching widget, reset of
  `m_hover`/`m_prevHover`, compacting shift loop, decrement of `m_count`, and
  final `m_rebuild = 1` loop over the remaining widgets. Rewriting the body as
  the reference nested `for` loops (scan outer `for`, inner shift `j` loop,
  trailing rebuild `for`) reproduces every branch and the exact instruction
  sequence. `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12
  vtables 100%, `.text` parity `0x1b32a`; reccmp `--nolib`
  Accuracy/Progress **88.81%**.
- **CSGoods::Realize (0x10008ba0) exact and REA recheck (2026-12-23):**
  row is now `100%`. REA IDA/Ghidra bodies confirm the rebuild block,
  `BlitImageAuto`/`UpdateAll` calls, the three flag stores
  (`m_rebuild`/`m_redrawGoods`/`m_redraw`), the two `STATUS_DrawText` calls
  (max weight with ship capacity vararg, total weight with
  `CalculateVirtualWeight` result), `isDrawTovars`, the guarded
  `DrawImageRect` and both SEH catch handlers. The only residual was source
  shape: passing the ship capacity through a local `capacity` changed the
  `STATUS_DrawText` argument-load/register schedule (and the following
  `DrawImageRect` call); inlining
  `g_data->m_ships[g_partyShipIndex].m_capacity` as the vararg reproduces the
  reference instruction order and registers exactly. No reference string names
  the method parameters or locals; the canonical `"BOOL CSGoods::Realize()"`
  string anchors the method name. `datacmp` remains 1078 variables / 0 issues,
  `verexp` empty, 12 vtables 100%, `.text` parity `0x1b32a`; reccmp `--nolib`
  Accuracy/Progress **88.94%**.
- **STATUS_FONT::ClipBlit (0x10011D50) exact and REA recheck (2026-12-23):**
  row is now `100%`. REA IDA/Ghidra bodies confirm the `GetSpriteRect` query,
  the four clipping branches and inverse-scaled source edges. Use the
  single-precision source shape (same as `MenuFont::ClipBlit`): `dstLeft`,
  `dstTop`, `dstWidth`, `dstHeight`, `srcRight`, `srcLeft`, `float scaleX`,
  `srcBottom`, `srcTop`, `float scaleY` with no `(double)` casts and the
  reference `(dstLeft + dstWidth - bounds.right)` expression. No reference
  string names the function or parameters; the canonical PDB symbol
  `?ClipBlit@STATUS_FONT@@QAEXKPAUtagRECT@@0@Z` anchors the signature.
  `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%,
  `.text` parity `0x1b32a`; reccmp `--nolib` Accuracy/Progress **89.07%**.
- **STATUS_FONT::STATUS_FONT (0x10011E90) exact and REA recheck (2026-12-23):**
  row is now `100%`. REA IDA body confirms the `rect` 0/0/5/5 setup,
  `m_api = api`, `m_api2d = GetService(GetLayerId(), 1)` with null guard,
  `new STATUS_PATH(fonts.ini, RESOURCE\INI\, empty)`, `m_fontCount = 0`,
  `m_scale = 1.0f`, `CreateSprite`/`GetSpriteDC`/`SetMapMode(MM_TEXT)`, the
  `0x74`/`0x45`/`0x16` constants, `m_hasAvg = 0` and the
  `OutputDebugStringA` failure path. The only residual was source shape:
  calling `GetService`/`GetLayerId` through the `api` parameter kept `api` in
  `edi` and `vtable` in `ebx`, forcing `ebp` as the zero register and an
  extra push; routing both calls through `m_api` after `m_api = api`
  reproduces the reference `ecx` parameter load, `mov [esi], ecx` before the
  first call, `ebx` zero register, `edi` vtable and the exact 269-byte body
  (`.text` 0x1b32a -> 0x1b31a). No reference string names the constructor or
  parameters; the canonical symbol `??0STATUS_FONT@@QAE@PAVVAPI@@PAVAPI2D@@Z`
  anchors the signature and `api`/`api2d` remain semantic names (`api2d` is
  unused in the reference). `datacmp` remains 1078 variables / 0 issues,
  `verexp` empty, 12 vtables 100%, `.text` parity `0x1b31a`; reccmp `--nolib`
  Accuracy/Progress **89.45%**.
- **STATUS_ScaleRect (0x10012BA0) exact and REA recheck (2026-12-23):**
  row is now `100%`. REA IDA body confirms the four integer-to-float scale
  products (`left*scaleX`, `right*scaleX`, `top*scaleY`, `bottom*scaleY` with
  `__ftol` and stores interleaved with the next `fild`); the reference
  evaluates x-axis fields (`left`, `right`) before y-axis fields (`top`,
  `bottom`). Reordering the four assignments in that order reproduces the exact
  71-byte body and all register/store scheduling. No reference string names the
  helper or parameter; the canonical PDB symbol
  `?STATUS_ScaleRect@@YIXPAUtagRECT@@@Z` anchors the signature and `rect`
  matches its in-place RECT role. `datacmp` remains 1078 variables / 0 issues,
  `verexp` empty, 12 vtables 100%, `.text` parity `0x1b31a`; reccmp `--nolib`
  Accuracy/Progress **89.33%**.
- **STATUS_FONT::GetFont (0x10012020) exact and REA recheck (2026-12-23):**
  row is now `100%`. REA IDA/Ghidra bodies confirm the null-face early return,
  `GetGameConfig`/`GetString`/`sscanf` config parse, the cache scan and glyph
  extent loop, `_strlwr`/`_strcmpi` seadogs bold check, and the `SelectObject`
  restore. Source shape fixes: sequential float height updates
  (`fontHeight = (float)size; *= scale; *= configScale`) reproduce the
  `fild`/`fmul` order; repeated `m_fonts[fontIndex]` accesses (no local entry
  pointer) reproduce the reference address form; declaring `configScale`
  before `scale` reproduces the hoisted store order; a nested
  `_strcmpi(_strlwr(...), ...)` keeps the reference separate cdecl cleanups;
  the unsigned `psizl.cx > 0U` test gives the `ja` branch. The canonical PDB
  symbol `?GetFont@STATUS_FONT@@QAEHPADH@Z` anchors the signature (no reference
  string names it). `datacmp` remains 1078 variables / 0 issues, `verexp`
  empty, 12 vtables 100%, `.text` parity `0x1b2fa`; reccmp `--nolib`
  Accuracy/Progress **89.46%**.
- **STATUS_CreateText (0x100054E0) exact and REA recheck (2026-12-23):** row
  is now `100%`. REA IDA/Ghidra bodies confirm the 0x1D0 memset, default
  surface `0xFFFFFB2E`, `g_path->GetString` empty-string return, font/file/rgb/
  txt/run/rgbfont marker parsing, `Measure` text rectangle, image and text
  `STATUS_ParseRect`/`OffsetRect` passes, `CreateSurface` + `BlitImageAuto`
  replacement of the image surface, both `STATUS_DrawText` calls and the
  final `m_hasAvg` reset. Reference has no `desc->m_type = -1` store in this
  helper (remove it); `fontSize`, `textWidth` and `textHeight` are
  uninitialized in the reference (no entry stores); initialize
  `alreadyScaled = 1`, `hasImage = 0`, `color = 0x9cff` in that declaration
  order to reproduce the three hoisted entry stores; assign `textRect.top`
  before `textRect.left`; capture `oldSurface = desc->m_surfaces[0]` before
  the `strlen(desc->m_text)` test so its store reuses the reference `formatString`
  slot. The x87 denominator needs the sequential local form
  `float scale = g_scaleXBase; scale += g_fontScaleBias;` so the compiler
  emits `fld g_scaleXBase; fadd g_fontScaleBias` before `fdivp` (the inline
  sum emitted the operands in symbol-table order). No reference string names
  this helper or parameters; the canonical PDB symbol
  `?STATUS_CreateText@@YIHPBD0HPAUSTATUS_ITEM_DESC@@@Z` anchors the
  signature. `datacmp` remains 1078 variables / 0 issues, `verexp` empty,
  12 vtables 100%, `.text` parity `0x1b30a`; reccmp `--nolib`
  Accuracy/Progress **89.60%**.
- **CSStuff::ButtonCallback (0x1000E3E0) REA/source-shape pass (2026-12-23):**
  row is raw **93.71%** (up from 68.37%) and functionally identical. REA
  IDA body confirms the full body: button state save/reset, `BlitImageAuto`
  of the current surface, `clicked || dragStep` guard, the `m_id` switch
  (exit/panel switches, skill points, officer fire, crew mode buttons,
  edit top-line scroll/update, officer/skill scrolling) and both catch
  handlers. Source-shape fixes that closed all but one instruction:
  declaring `clicked`, `dragStep`, `shift` in that order reproduces the
  reference prologue (shift in `ebx`, dragStep at `[ebp-0x14]`, clicked at
  `[ebp-0x18]`, same initialisation order); the switch cases are emitted in
  the reference block order `0,4,2,3,5,6,14,7,8,9,11,10,12,13,15..18`; the
  crew-mode 8/9 block is a `switch` (giving the reference
  `sub eax,8/je/dec eax/jnz` chain and mode9-then-mode8 layout);
  `self->m_crewAmount -= abs(diff)` reproduces the reference inline
  `cdq/xor/sub` absolute value; and writing the case-0 button pointer
  expression directly (no local `cancel`) puts the `m_result` store before
  the vtable load. The remaining difference is one encoding in case 13:
  reference `imul ebx,[ebp-0x14]` versus ours `imul ebx,eax` (dragStep is
  live in `eax` from the dispatch load); the 1-byte size difference only
  shifts later relative branches and jump-table entries. Operand order,
  casts, local temporaries, loop forms and declaration/scope variants all
  still emit `imul ebx,eax`; a volatile reference reaches raw 100% but is
  prohibited artificial volatility, so the clean source keeps the residue.
  The canonical `"CSStuff::ButtonCallback(CButton *b, char *Temp)"` string
  anchors the method and parameter names; no reference string names the
  locals. `datacmp` remains 1078 variables / 0 issues, `verexp` empty,
  12 vtables 100%, `.text` parity `0x1b30a`; reccmp `--nolib`
  Accuracy/Progress **89.71%**.
- **CSStuff::ButtonCallback (0x1000E3E0) compiler-source recheck (2026-12-26):**
  REA IDA body re-confirms functional identity (all branches, calls, fields,
  switch blocks and both SEH handlers match); the only row difference stays
  the case-13 operand encoding (`imul ebx,[ebp-0x14]` vs `imul ebx,eax`).
  Compiler evidence: `c2/regalloc/local_color_registers.c` resets the
  holder/rotation state per function, and declaration-order permutations
  show the operand mode follows C2's local register assignment of `dragStep`:
  both case-12/13 multiplies switch together between `imul ebx,eax` and the
  folded `imul ebx,[ebp-0x14]`. Exhaustive clean variants (48 declaration/
  initialization orderings, expression/assignment/operand-order/cast forms,
  braced case locals and aliases/pointers/inline helpers, lexical/`try`
  scopes, guard and case-label/default order, downstream loop/condition
  rewrites) reproduce the reference prologue only with both multiplies in
  `eax`; none yields the mixed reference pair without volatile. No prohibited
  volatility/asm was added; row remains raw **93.71%**, STATUS reccmp
  `--nolib` Accuracy/Progress **99.73%**, Implemented **229 / 229**.
- **CSStuff::ButtonCallback (0x1000E3E0) closure and REA/naming recheck
  (2026-12-27):** row is now raw **100.00%** (up from 94.08%); STATUS
  `--nolib` Accuracy/Progress **99.74 -> 99.82%**, Implemented **229 / 229**,
  `.text` parity `0x1b1ca`, `datacmp` **1079 variables / 0 issues**, `verexp`
  empty, 12 vtables 100%, annotations lint clean, `blindspots`
  `gap-unexplained: 0` (0 strong), structure audit clean. The sole residual
  was the case-13 multiply operand (`imul ebx,[ebp-0x14]` vs `imul ebx,eax`):
  not the multiply source shape, but the preceding loop shape. Writing the
  case-13 affordability loop with the cached `CalculateVirtualMoney()` result
  (`int virtualMoney = self->CalculateVirtualMoney(); while (virtualMoney < 0)
  { --self->m_crewAmount; virtualMoney = self->CalculateVirtualMoney(); }`)
  inside the case-13 block makes C2 use the `dragStep` home memory operand in
  the multiply and removes the 1-byte branch/jump-table displacement shift,
  while every other instruction (prologue, both multiplies' result path, both
  EH catch handlers) stays identical. REA IDA/Ghidra pseudocode confirms the
  reference loop evaluates `CalculateVirtualMoney()`, decrements
  `m_crewAmount`, and re-evaluates until non-negative; the cached
  `virtualMoney` name follows that role (no reference string names locals;
  canonical `"CSStuff::ButtonCallback(CButton *b, char *Temp)"` anchors method
  and parameters; `clicked`/`dragStep`/`shift` names rechecked against the
  IDA/Ghidra temporaries). Remaining below-100 rows are
  `STATUS::Execute` 88.09%, `CSStuff::CalculateVirtualMoney` 89.32%,
  `STATUS_PATH::ResolveIni` 93.19%, `STATUS_PATH::ResolveAt` 87.19%.
- **STATUS_EditTextCallback (0x100068C0) exact and REA recheck (2026-12-23):**
  row is now `100%`. REA IDA/Ghidra bodies confirm the edit-text layout body:
  `m_redraw = 1`, `BlitRect`, `GetFont`, vertical centering with the
  line-count minimum, the line loop with single-line trimming and word-wrap
  measuring/drawing, and both `STATUS_DrawText` paths. Source-shape closure:
  keep `lines` as the max/min ternary, use `edit->m_lineHeight` directly, and
  recompute `edit->m_topLine + edit->m_visibleLines` in the loop bound so the
  frame is `0x1424`; reuse the single `totalWidth` float slot for the later
  horizontal cursor and declare `totalWidth`/`wordCount` before the word loop
  so stack coloring matches the reference slots and array layout. No reference
  string names the helper or parameters; the canonical PDB symbol
  `?STATUS_EditTextCallback@@YIXPAVCEdit@@PAVUI_PANEL@@@Z` anchors the
  signature. `datacmp` remains 1078 variables / 0 issues, `verexp` empty,
  12 vtables 100%, `.text` parity `0x1b2ca`; reccmp `--nolib`
  Accuracy/Progress **89.99%**.
- **STATUS_PATH::GetValue (0x100104B0) exact and REA/naming recheck
  (2026-12-23):** row is now `100%`. REA IDA body confirms the
  `GetPrivateProfileStringA` + `ResolveIni`/`ResolveAt` load, `out` null guard,
  `$` language expansion over the full `strlen(out) + 1` range with the
  terminator stored in both branches, and final `strcpy(out, expanded)`. The
  reference body is byte-for-byte the same shape as `TWN_PATH::ReadKey`
  (0x1000EEE0, `void`) and leaves EAX untouched as a void helper does; the
  earlier reconstructed `const char *` return type was a naming/signature
  error (no reference string names the method, all call sites ignore the
  return). Corrected to `void` in `STATUS.h`, the implementation, and the
  catalogue symbol `?GetValue@STATUS_PATH@@QAEXPBD0PAD@Z`; the TWN-style
  `do/while` with the guarded loop matches the reference 260-byte body
  exactly. `datacmp` remains 1078 variables / 0 issues, `verexp` empty,
  12 vtables 100%; reccmp `--nolib` Accuracy/Progress **90.13%**.
- **STATUS_PATH::GetText (0x100106E0) exact and REA/naming recheck
  (2026-12-23):** row is now `100%`. REA IDA/Ghidra bodies confirm the
  `GetPrivateProfileStringA` + `ResolveIni`/`ResolveAt` load, `$` language
  expansion, inlined `strcpy`, `\`+`n` newline expansion loop, and trailing
  `ResolveIni(source)`. Source-shape closure: mirror `GetString`'s guarded
  expansion loop (`if (localizedKey != NULL)` around the loop and `strcpy`, with
  `expanded[outPos] = 0` in both branches) and `ExpandText`'s `do/while`
  newline loop reading `m_key[sourceIndex]`/`m_key[sourceIndex + 1]` with
  separate increments; declaring `sourceIndex` before `source[0] = 0`
  reproduces the reference immediate store and the `0x408` local frame. The
  canonical PDB symbol `?GetText@STATUS_PATH@@QAEPBDPBD0PAD@Z` anchors the
  method and signature; no reference string names the method or parameters
  (`GetTextExtentPoint32A` is the only `GetText` string). Aligned the header
  parameter name to `source` (the in-place text buffer resolved by
  `ResolveIni`). `datacmp` remains 1078 variables / 0 issues, `verexp` empty,
  12 vtables 100%, `.text` parity `0x1b2aa`; reccmp `--nolib`
  Accuracy/Progress **90.57%**.
- **CLogBook::Realize (0x10002130) exact and REA/naming recheck
  (2026-12-23):** row is now `100%`. REA IDA body confirms the rebuild/redraw
  block, `BlitImageAuto`/`UpdateAll` calls, the four marque label draws
  (index 1 skipped) and both SEH handlers. The five relation/letter-of-marque
  text buffers are one `char m_marqueText[5][0x100]` member indexed by the
  player's marque state (`shl ecx,8; lea ecx,[ecx+esi+0x60]`) rather than five
  separate fields plus a local pointer array, which also restores the
  reference `sub esp,0xc` frame; `CLogBook::Init` fills the slots through the
  same array and stays `100%`. Reading the state into a local
  `int state = flags[i]` reproduces the reference `ecx`/`edx` temporary
  assignment and instruction order. No reference string names the field or
  local; the canonical `CLogBook::Realize()` string anchors the method.
  `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12 vtables
  100%, `.text` parity `0x1b2aa`; reccmp `--nolib` Accuracy/Progress
  **90.28%**.
- **CSChest::DrawInventory (0x10007790) exact and REA/naming recheck
  (2026-12-24):** row is now `100%`. REA IDA/Ghidra bodies confirm the
  `BlitRect` background restore, `Measure(..., g_strSampleWicked, &width,
  &height)`, loop over `m_scroll->m_pos .. m_visibleLines + m_pos`, selected-row
  highlight blits, item description `sprintf`/`STATUS_LoadTextFromFile`/
  `STATUS_DrawText`, two control updates and `m_redraw = 1`, plus both SEH
  handlers. Source-shape closure: leave `textWidth`/`textHeight` uninitialized
  (the reference has no zero stores before `Measure`), keep the loop bound and
  `m_scroll->m_pos` reads in the `for` condition/body (the reference reloads
  them each iteration instead of caching `first`/`end`), and assign the
  highlight rectangle in reference order left/right/bottom/top. The canonical
  `"void CSChest::DrawInventory()"` string anchors the method name; no
  reference string names the locals. `datacmp` remains 1078 variables / 0
  issues, `verexp` empty, 12 vtables 100%, `.text` parity `0x1b29a`; reccmp
  `--nolib` Accuracy/Progress **90.72%**.
- **Accepted first-pass bar:** functional identity + audit passed; reccmp
  accuracy closure (100.00%) is still open. Worktree note: `sd1_source/STATUS/`
  and `reccmp/annotations/STATUS.cpp` are new files; `tools/recon/targets.json`
  STATUS flags are local-only and were not staged (the MAP row edit in that
  file belongs to another session).

## LIBC `rand.obj` closure restored (2026-12-20)

The reference links `LIBC.LIB` member `rand.obj`: `_srand` at `0x100141cb`
(10 B) and `_rand` at `0x100141d5` (30 B), called once and five times from
`STATUS::Realize` / `STATUS::Init`. The first pass had reimplemented both as
module helpers (`STATUS_SetSeed`/`STATUS_Rand`) over a local `g_field234F0`,
so `rand.obj` was absent from our link. `s_status.cpp` now calls CRT `srand`/
`rand`; the helper definitions and local seed global are removed and the
catalogue marker at `0x100141cb` is `LIBRARY: ... _srand`. `rand.obj` brings
its static `_holdrand` seed (reference address `0x100234f0`, 1), restoring the
library closure. Because the CRT member changes ICF survivor selection, the
folded stub markers were remapped to the current PDB names (`0x10001000`
`?Execute@Entity`, `0x10001010` `?CreateState@Entity`, `0x10001670`
`?v9@UI_PANEL`, `0x1000a8f0` `?Stop@CSShip`). Missing code-member scan is
clean; imports and `.rsrc` are unchanged. `reccmp --nolib` is 81.16% with
Implemented 229/229, all 12 vtables 100%, `verexp` empty; `.text` parity is
`0x1b22a` accepted/analysis. `datacmp` reports 1077 variables / 0 issues
(the CRT static `_holdrand` has no PDB public symbol, so its annotation
`GLOBAL` row is not paired; the value/address itself is the reference seed).
Remaining Rich difference is `0xc1c7b` AliasObj and closure counts
(`0x10000 73/70`, `0xa1fe8 86/81`, `0xb20ff 20/17`); no code member,
import or resource is missing.
- **STATUS_CreateEdit (0x100058F0) exact and REA/naming recheck (2026-12-24):**
  row is now `100%`. REA IDA/Ghidra bodies confirm the font/type/shadow/dx/dy/
  rgb/rgb1 marker parsing, float font-scale and dx/dy ternary scaling,
  `sscanf` RGB packing, `rect.left`/`rect.top` zeroing before `STATUS_ParseRect`,
  `OffsetRect`, type sprite lookup, shadow blit, `STATUS_UI_WRAPPER::CreateEdit`
  call and `m_color`/`m_shadowColor` stores. The `/Od /Og` frame-pack tie order
  was the remaining diff: declaring the RGB temporaries block-scoped in each
  `if` (as in `TWN_CreateText`) like the reference joins each block's
  `red`/`green`/`blue` into one packed slot and reproduces the reference stack
  layout; `textColor`/`altColor` initializer declaration order reproduces the
  prologue register sequence. No reference string names the helper or its
  parameters; semantic names are retained. `datacmp` remains 1078 variables /
  0 issues, `verexp` empty, 12 vtables 100%, `reccmp --nolib`
  Accuracy/Progress **91.04%**.
- **STATUS_UI_MANAGER::BringToFront (0x10013800) exact and REA/naming recheck
  (2026-12-24):** row is now `100%`. REA IDA body confirms the split index
  guards, `m_widgets[0]->m_modal` and `m_canBringToFront` checks, pointer walk
  over `m_widgets[0..m_count)`, shift loop, and the `m_hover`/`m_prevHover`
  reset when the target is not found. Rewriting the body to the sibling
  `TWN_UI_MANAGER::UiBringToFront` shape (early separate returns, nested
  found/shift loops, reset after the scan) reproduces the reference prologue,
  registers and branch layout exactly. No reference string names the method or
  `index` parameter; canonical `?BringToFront@STATUS_UI_MANAGER@@QAEXH@Z`
  anchors the signature. The source change also updated the folded stub
  survivor in the catalogue: `0x10001000` now names our PDB public
  `?f2@Entity@@UAEKK@Z` (with `?CreateState@Entity`/`?LoadState@Entity`/
  `?Execute@Entity` folded), restoring the `Entity`/`STATUS` vftable rows.
  `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%,
  `.text` parity `0x1b27a`; reccmp `--nolib` Accuracy/Progress **91.13%**,
  Implemented **229 / 229**.
- **CButton::ProcessMessage (0x1000EFA0) exact and REA/naming recheck
  (2026-12-24):** row is now `100%`. REA IDA/Ghidra bodies confirm the
  enabled guard, switch over `WM_TIMER`/`WM_MOUSEMOVE`/`WM_LBUTTONDOWN`/
  `WM_LBUTTONUP`, `PtInRect(&m_rect, ...)` hit tests, drag offset/step
  arithmetic, `g_sound->PlaySoundByName(m_title, 0, 0)`, recursive
  `ProcessMessage(point, WM_MOUSEMOVE, x, y)` calls and `m_dragging` resets.
  Source-shape closure: order the case blocks as `WM_LBUTTONUP`,
  `WM_LBUTTONDOWN`, `WM_MOUSEMOVE`, `WM_TIMER`; pass `*(POINT *)point`
  directly to `PtInRect` (the local `POINT` copy produced rotated register
  allocation in every hit test); normalize the move state with
  `(inside != 0)` and clear `state` via `if (state == 1 && !(m_flags & 2))`;
  and compute the timer step with `if (m_dragStep > 0) m_dragOffset =
  amount - m_dragStep * step; else m_dragStep = 0;` (single `idiv`/`imul`, no
  second modulo). No reference string names the method or locals; the canonical
  `?ProcessMessage@CButton@@UAEKPAHKKK@Z` symbol anchors the signature and
  semantic names are retained. `datacmp` remains 1078 variables / 0 issues,
  `verexp` empty, 12 vtables 100%, `.text` parity `0x1b29a`; reccmp `--nolib`
  Accuracy/Progress **91.17%**, Implemented **229 / 229**.
- **STATUS_UI_MANAGER::STATUS_UI_MANAGER (0x100134e0) exact and REA/naming
  recheck (2026-12-24):** row is now `100%`. REA IDA body confirms the simple
  field initializer (`m_count = 0`, `m_hover = -1`, `m_prevHover = -1`,
  `m_modal = 0` at +0x44/+0x48/+0x4c/+0x40 with no arguments beyond `this`).
  Reordering the assignments to match the reference store order reproduces its
  registers and instruction order exactly. Canonical
  `??0STATUS_UI_MANAGER@@QAE@XZ` anchors the constructor signature; field names
  are confirmed by the manager methods. `verexp` empty, 12 vtables 100%,
  `.text` parity `0x1b2ea`; reccmp `--nolib` Accuracy/Progress **91.65%**,
  Implemented **229 / 229**.
- **STATUS_IDF::STATUS_IDF (0x10001060) exact and REA/naming recheck
  (2026-12-24):** row is now `100%`. REA IDA/Ghidra bodies confirm the
  vtable store followed by the member initializers (`m_recordCount`,
  `m_hFile`, `m_header2`, `m_offsets`, `m_keys`, `m_currentRecord = -1`,
  `m_cacheCount`, `m_cacheNext`, `m_cacheEnabled = 1`, no arguments beyond
  `this`). Reordering the assignments to the reference store order reproduces
  its instruction order exactly. Canonical `??0STATUS_IDF@@QAE@XZ` anchors the
  constructor signature; field names are confirmed by the IDF methods.
  `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%,
  `.text` parity `0x1b2ea`; reccmp `--nolib` Accuracy/Progress **91.82%**,
  Implemented **229 / 229**.
- **CLogBook::LoadFile (0x10001e50) exact and REA/naming recheck
  (2026-12-24):** row is now `100%`. REA IDA body confirms the
  `CreateFileA`/`GetFileSize`/two `malloc`s/`ReadFile`/`CloseHandle` setup,
  the `\n\r`/`\r\n` pair collapse, the single `\n`/`\r` collapse, the
  unchanged-character copy, and the `free(raw)`/return path. Source-shape
  closure: the loop iterates on the original `size` variable directly, the
  `*dst++ = '\r'` store is written in both the pair and single branches, the
  pair/single conditions dereference `*src` directly, and the ordinary branch
  uses `*dst++ = *src; src++; size--;`. That shape reproduces the reference
  `push ecx` local `read`, the `out` spill into the incoming argument slot,
  the `bl = 0x0D` constant CSE, and the exact loop block layout/register
  allocation (`ecx`=src, `eax`=dst, `dl`=char, `bl`=`'\r'`, `esi`=size).
  The canonical PDB symbol `?LoadFile@CLogBook@@QAEPADPAD@Z` anchors the
  signature; no reference string names the method or parameter, and `filename`
  matches the `CreateFileA` file-name role. `datacmp` remains 1078 variables /
  0 issues, `verexp` empty, 12 vtables 100%, `.text` parity `0x1b2ea`; reccmp
  `--nolib` Accuracy/Progress **92.12%**, Implemented **229 / 229**.
- **CSGoods::isDrawTovars (0x10009b00) exact and REA/naming recheck
  (2026-12-25):** row is now `100%`. REA IDA/Ghidra bodies confirm the
  `m_goodVisibleCount > 0` guard, the `m_goods[m_goodIndexList[m_selectedIndex]]`
  entry pointer computed once before the `m_redrawGoods` test, `DrawTovars`,
  the six-argument `sprintf` with `m_templates[entry->m_type]` and
  `entry->m_params[0..4]`, the `m_editInvChars` `SetText`, a second independent
  `m_goods[m_goodIndexList[m_selectedIndex]].m_description` lookup for
  `m_editInvText`, and the final `m_redrawGoods = 0` store (plus both SEH catch
  handlers). Introducing the semantic `good` entry pointer and writing the
  second `SetText` through the fresh array lookup reproduces the reference
  `edi` entry pointer, recomputed index, and exact instruction/register
  schedule. The canonical `"void CSGoods::isDrawTovars()"` string anchors the
  method name; no reference string names locals. `datacmp` remains 1078
  variables / 0 issues, `verexp` empty, 12 vtables 100%, `.text` parity
  `0x1b30a`; reccmp `--nolib` Accuracy/Progress **92.30%**, Implemented
  **229 / 229**.
- **STATUS_UI_MANAGER::Add (0x10013510) exact and REA/naming recheck
  (2026-12-25):** row is now `100%`. REA IDA/Ghidra bodies confirm the null
  guard, widget lookup loop, existing-widget shift/return branch, new-widget
  shift loop, `m_widgets[0] = panel`, `m_count++`, `panel->Start()` and the
  `m_hover`/`m_prevHover` resets. Rewriting the body with direct `m_count`
  references (no cached `count` or `index` locals), nested scoped loops and a
  reused old-scope loop variable reproduces the reference `edx` count/index,
  in-place `dec`/`inc`, interleaved `m_count` reload and exact branch layout.
  No reference string names the method or `panel`; canonical
  `?Add@STATUS_UI_MANAGER@@QAEXPAVUI_PANEL@@@Z` anchors the signature.
  `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%,
  `.text` parity `0x1b30a`; reccmp `--nolib` Accuracy/Progress **92.48%**,
  Implemented **229 / 229**.
- **CSStuff::CrewEditCallback (0x1000EA70) exact and REA/naming recheck
  (2026-12-25):** row is now `100%`. REA IDA body/pseudocode confirm the no-SEH
  callback shape: `self->m_redraw = 1`, `BlitRect(self->m_canvasSurface,
  self->m_backgroundSurface, &edit->m_rect, 0, 0, 0)`, `Measure(...,
  g_strSampleAbcd_0, 0, &lineHeight)`, `min(m_lineCount, m_visibleLines)` for
  the vertical offset alongside the captured `top` local for `y`, and the loop
  bound recomputed as `edit->m_topLine + edit->m_visibleLines` each iteration;
  `STATUS_DrawText` uses horizontal flag `0` and `"%s"` (`g_strFormatStr_15`).
  Source-shape closure: `lineHeight` stays uninitialized for `Measure`, the
  ternary `edit->m_lineCount > edit->m_visibleLines ? edit->m_visibleLines :
  edit->m_lineCount` and direct `edit->m_rect.top` term match the reference
  register allocation, and removing the cached `lineEnd` local restores
  `sub esp, 0x40c` and the reference block layout. No reference string names
  the callback or its parameters; canonical PDB symbol
  `?CrewEditCallback@CSStuff@@SIXPAVCEdit@@PAD@Z` anchors the signature and
  semantic `edit`/`userData` names are retained. `datacmp` remains 1078
  variables / 0 issues, `verexp` empty, 12 vtables 100%, `.text` parity
  `0x1b30a`; reccmp `--nolib` Accuracy/Progress **92.84%**, Implemented
  **229 / 229**.
- **STATUS_PLAYER::UpdateExperience (0x10002970) exact and REA/naming recheck
  (2026-12-25):** row is now `100%`. REA IDA/Ghidra bodies confirm the outer
  parent loop with `delta /= 2`, the XP accumulation and threshold/rank loop,
  the rank-up block, the next-rank threshold walk, the block-flag skill point
  awards and the level/return/clamp tail. Source-shape closure: the two
  threshold walks use separate `threshold`/`stepThreshold` locals (which also
  gives the reference `+0x14`/`+0x10` `/Od` stack-slot hash order), the rank-up
  path increments `newRankNum` for the loop limit, and the level local is
  `unsigned int blockLevel` with the sign clamp checked through `cur->m_level`,
  reproducing the reference operand order and `jns` clamp (the signed/combined
  forms canonicalised to the `neg`/`add 6` shape). No reference string names
  the method or its parameter; canonical `UpdateExperience` is retained.
  `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%,
  `.text` parity `0x1b30a`; reccmp `--nolib` Accuracy/Progress **93.03%**,
  Implemented **229 / 229**.
- **STATUS_GetIniRect (0x100049d0) exact and REA/naming recheck
  (2026-12-25):** row is now `100%`. REA IDA body confirms the 212-byte
  function: `GetString` plus inline `strlen` guard, five-int `sscanf` with
  `%d,%d,%d,%d,%d`, rectangle adjustment by `dx`/`dy`, and the optional `out`
  scaling with `g_scaleXBase`/`g_scaleYBase`. The reference has no return-value
  store on the normal path and shares the epilogue after the guarded block, so
  the return type is corrected from `int` (which added a trailing
  `xor eax,eax`) to `void`; the empty-path EAX=0 is only the `repne scasb`
  setup's zero. Source-shape closure: five scalar locals
  (`ignored,left,right,top,bottom`) instead of an array plus separate locals,
  statement order `left += dx; top += dy; right += dx; bottom += dy;`, field
  store order `left,right,top,bottom`, and plain `int * float` scaling (no
  `double` casts) reproduce the reference register allocation, stack slots and
  instruction order without `ebx`. No reference string names the helper or its
  parameters; the helper name and `app`/`key` (`GetString` arguments) are
  retained, while `flags`/`surface` and the first parsed int are unused by the
  reference body. Annotation symbol updated to the void decoration
  `?STATUS_GetIniRect@@YIXPBD0HHHHPAUtagRECT@@@Z`. `datacmp` remains 1078
  variables / 0 issues, `verexp` empty, 12 vtables 100%, `.text` parity
  `0x1b2ea`; reccmp `--nolib` Accuracy/Progress **93.35%**, Implemented
  **229 / 229**.
- **CSShip::ButtonCallback (0x1000B5E0) closure and REA/naming recheck
  (2026-12-25):** row is now `100%` (up from 55.70%; STATUS Accuracy/Progress
  93.35 -> 93.55, Implemented 229 / 229, `.text` parity `0x1b2ea`, `datacmp`
  1078 variables / 0 issues, `verexp` empty, 12 vtables 100%). REA IDA body and
  pseudocode confirm the full body: `clicked = (b->m_result == 1)` boolean,
  `dragStep = b->m_dragStep`, clearing both fields, direct
  `Temp->m_buttons[b->m_id].m_surfaces[b->m_state]` selection and
  `BlitImageAuto(Temp->m_canvasSurface, ..., b->m_rect.left, b->m_rect.top, 1)`;
  the `clicked || dragStep` guard; switch on `b->m_id` with cases 6/7 (party index
  step, `STATUS_FindShipIndex`, conditional `b->SetEnabled(0)`,
  `STATUS_SwitchScreen(2)`, enabling the opposite button), 0/1/2/4/5
  `STATUS_SwitchScreen` targets; the final `Temp->m_redraw = 1`; and both EH
  catch handlers. Source-shape closure: the bool `clicked` local occupies EBX
  (with `dragStep` in the `[ebp-0x14]` slot) so `Temp` binds to EDI; caching
  `id`/`surface` locals had changed register allocation and evaluation order,
  so direct field expressions are used; and the switch case labels are ordered
  to the reference emitted block order `6,7,0,4,1,2,5`. The canonical
  `"void CSShip::ButtonCallback(CButton *b, char *Temp)"` string anchors the
  method and parameter names; no semantic names conflict. `datacmp` remains
  1078 variables / 0 issues, `verexp` empty, 12 vtables 100%.
- **STATUS_UI_MANAGER::Execute (0x100136F0) closure and REA/naming recheck
  (2026-12-25):** row is now `100%` (up from 55.70%; STATUS Accuracy/Progress
  93.55 -> 93.74, Implemented 229 / 229, `.text` parity `0x1b2ea`, `datacmp`
  1078 variables / 0 issues, `verexp` empty, 12 vtables 100%). REA IDA/Ghidra
  bodies confirm the `m_count <= 0` early return, `GetCursorPoint`, the
  `m_widgets` scan selecting the first widget under the cursor or with
  `m_modal`, the `m_hover` / `m_prevHover` override when non-negative, and the
  `m_widgets[hit]->Execute(delta)` call before returning 1. Source-shape
  closure: an unbounded `for (;;)` with the `hit >= m_count` failure block at
  the top (like `MenuUiManager::MouseMove`) places `or edi, -1` on the loop
  exhaustion edge; direct `m_widgets[hit]` expressions (no cached `widget`
  local) make VC6 keep the slot pointer in ESI, reload `m_widgets[hit]` for the
  modal check, and hoist the `OffsetRect` import into EBP; and separate
  `if (m_hover >= 0) hit = m_hover;` plus
  `if (m_hover < 0 && m_prevHover >= 0) hit = m_prevHover;` reproduce the
  reference non-merged hover branch. No reference string names the method or
  `delta`; canonical `?Execute@STATUS_UI_MANAGER@@QAEKK@Z` anchors the
  signature and the semantic parameter name is retained.
- **CSGoods::ButtonCallback (0x10009420) closure and REA/naming recheck
  (2026-12-25):** row is now `100%` (up from 54.78%; STATUS Accuracy/Progress
  93.74 -> 93.94, Implemented 229 / 229, `.text` parity `0x1b2fa`, `datacmp`
  1078 variables / 0 issues, `verexp` empty, 12 vtables 100%). REA
  IDA/Ghidra asm and pseudocode confirm the full body: old `b->m_dragStep`
  count and `b->m_result == 1` click saved and cleared, `BlitImageAuto` of the
  current button surface at `b->m_rect.left/top`, `GetAsyncKeyState(VK_SHIFT)`
  step 1/10, the `clicked || dragStep` guard, the `b->m_id` switch (OK commits
  `g_player->m_goods[idx] -= pending` and clears pending/edit text/rebuild,
  LEFT/RIGHT adjust and clamp pending and update the edit, EXIT/STUFF/CHEST/
  SHIP/LOGBOOK switch screens, ITEMUP/DOWN loop `ProcessMessage(WM_KEYDOWN,
  VK_UP/VK_DOWN, 0)` `dragStep` times), `m_redraw = 1`, and both EH catch
  handlers. Source-shape closure: `clicked = (b->m_result == 1)` then
  `dragStep = b->m_dragStep`; the OK case uses the inline compound assignment
  `g_player->m_goods[self->m_goodIndexList[self->m_selectedIndex]] -=
  self->m_pendingAmount` before clearing pending (keeping the zero constant in
  ECX); switch cases are ordered `6,7,8,0,1,4,3,5,9,10`; and omitting the
  explicit `default:` label (no empty GOODS case) reproduces the shared
  case7/8 tail layout. The canonical
  `"void CSGoods::ButtonCallback(CButton *b, char *Temp)"` string anchors the
  method and parameter names; locals use the sibling panel names `clicked`/
  `dragStep` (the earlier `wasPressed`/`oldClicked` names were misleading).
- **STATUS_UI_MANAGER::Dispatch (0x10013870) functional closure and REA/naming
  recheck (2026-12-25):** row is now 99.51% (up from 54.41%; STATUS
  Accuracy/Progress 93.94 -> 94.13, Implemented 229 / 229, `.text` parity
  `0x1b2ea`, `datacmp` 1078 variables / 0 issues, `verexp` empty, 12 vtables
  100%). REA IDA/Ghidra bodies confirm the 554-byte body: early `m_count <= 0`
  return, `m_prevHover = -1` on `WM_LBUTTONDOWN`, cursor hit-test over
  `m_widgets` with `OffsetRect`/`PtInRect`/`m_modal`, `m_hover`/`m_prevHover`
  override on `WM_MOUSEMOVE`, modal-first `m_widgets[0]` guard, virtual
  `ProcessMessage(iMsg, wParam, lParam)` dispatch (slot 6, vtable `+0x18`),
  then the `WM_LBUTTONDOWN` re-hit-test/`BringToFront`/hover update and the
  `WM_LBUTTONUP` hover swap. The body is instruction-for-instruction the same
  shape as `MAP_UI_MANAGER::UiDispatch` / `MenuUiManager::Dispatch`; adopting
  that pointer-walk loop plus the separated hover `if`s and `switch` reproduces
  the full body. The sole residual is the compiler scheduling tie-break that
  places the initial `mov edi, esi` pointer initialization one instruction
  before `jle` (branch displacement `0x61` versus reference `0x63`), the same
  residual as the two sibling managers; no reference string names the method or
  parameters, and canonical `?Dispatch@STATUS_UI_MANAGER@@QAEKKKK@Z` anchors
  the signature.
- **CEdit::Layout (0x1000F4F0) closure and REA/naming recheck (2026-12-25):**
  row is now `100%` (up from 53.71%; STATUS Accuracy/Progress 94.13 -> 94.34,
  Implemented 229 / 229, rows raw 100% 204, `.text` parity `0x1b29a`, `datacmp`
  1078 variables / 0 issues, `verexp` empty, 12 vtables 100%). REA IDA/Ghidra
  bodies confirm the 488-byte function is instruction-identical to
  `INTRODUCTION::INTRO_TEXTBOX::Layout` (`0x100044A0`): `line[0]=0` and
  `lineIndex=0` before the empty-string check, `m_lines[0].start=text`,
  `GetFontId`, `maxWidth = 2 * (m_rect.right - m_rect.left) - 20`, glyph table
  pointer, and a running `TEXT_LINE *outLine` pointer. The word-break pass uses
  the direct range checks plus `strchr(g_strTokenDelimiters, prevChar)` (VC6
  inlines them), `breakScan`/`breakCount` declared before the `if (*scan)`
  block, a shared `if (breakCount > 0)` accept path and the fallback trim
  outside `if (charCount > 0)`; the source does not store characters into
  `line[]` (see `docs/original-engine-bugs.md` entry 15). Adopting that exact
  source shape removes the extra frame slots (frame returns to `0x418`),
  reproduces the reference register/stack allocation, and matches all 488
  bytes. The canonical `?Layout@CEdit@@QAEHHPBDH@Z` symbol anchors the method
  and `text` parameter names; the unused first/third parameters stay unnamed.
  `datacmp` remains 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%.
- **CSGoods::DrawTovars (0x10008DC0) exact and REA/naming recheck
  (2026-12-25):** row is now `100%` (up from 53.53%; STATUS Accuracy/Progress
  94.34 -> 94.54, Implemented 229 / 229, `.text` parity `0x1b2ca`, `datacmp`
  1078 variables / 0 issues, `verexp` empty, 12 vtables 100%). REA IDA/Ghidra
  bodies confirm the `BlitRect` background restore, `GetSpriteRect` sample
  query, cached edit font face/size and `Measure("WICKED")`, the
  `m_scroll->m_pos .. +m_visibleLines` row loop with `m_goodVisibleCount`
  guard, same-row selection `BlitImageRect`, the three `STATUS_DrawText` calls
  (name, on-board weight `%d`, count `%d`), the guarded
  `GetRectEx`/`BlitImage` selected good icon, `m_redraw = 1`, and both EH
  catch handlers. Source-shape closure: cache `fontName`/`fontSize` locals
  before `Measure`; write the `m_goods[m_goodIndexList[row]]` and
  `g_player->m_goods[m_goodIndexList[row]]` expressions directly (no repeated
  `idx`/`amount`/`divisor`/`value` locals) and pass the value expression
  inline to the second `STATUS_DrawText`; keep the reference dead stores into
  the address-taken `sampleRect.top`/`.bottom` (`row * lineHeight` and
  `(row + 1) * lineHeight`), which reproduce the `0x40` frame, register
  allocation and exact instruction schedule; inline the selected icon texture
  lookup. The canonical `"void CSGoods::DrawTovars()"` string anchors the
  method; no reference string names locals, and `fontName`/`fontSize`/`y`/
  `lineHeight` remain semantic.
- **STATUS_SwitchScreen (0x10004AB0) exact and REA/naming recheck
  (2026-12-25):** row is now `100%` (up from 52.17%; STATUS Accuracy/Progress
  94.54 -> 94.75, Implemented 229 / 229, `.text` parity `0x1b2ca`, `datacmp`
  1078 variables / 0 issues, `verexp` empty, 12 vtables 100%). REA IDA/Ghidra
  asm confirms the 42-byte body: `screen < 0` early return, load
  `g_prevScreen`, store `g_screenChanged = 1` and `g_currentScreen = screen`,
  negative-prev early return, then virtual `Stop()` tail dispatch through
  `g_screens[prev]` (`mov ecx, [g_screens + eax*4]; mov eax, [ecx]; jmp
  [eax+8]`). Source-shape closure: read `g_prevScreen` directly in the
  `if (g_prevScreen >= 0)` guard and index `g_screens[g_prevScreen]` directly
  (no cached `prev`/`panel` locals), which reproduces the reference direct
  `ecx` object load and `eax` vtable load instead of the extra
  `eax`->`ecx` copy. The canonical decorated symbol
  `?STATUS_SwitchScreen@@YIXH@Z` anchors the `void __fastcall(int)` signature;
  no reference string mentions the function or `screen`, and the semantic
  parameter name is retained.
- **CSStuff::DrawSkills (0x1000CCD0) exact and REA/naming recheck
  (2026-12-25):** row is now `100%` (up from 51.55%; STATUS Accuracy/Progress
  94.75 -> 94.96, Implemented 229 / 229, rows raw 100% 207, `.text` parity
  `0x1b2ba`, `datacmp` 1078 variables / 0 issues, `verexp` empty, 12 vtables
  100%). REA IDA asm confirms the 931-byte body and the call-site signature
  correction: `GetSkills` is a non-static member (`__thiscall`, `ret 0Ch`,
  `mov ecx, esi` before the call), not `static __stdcall`; its declaration and
  definition are now `void CSStuff::GetSkills(long, long *, long *)` (body
  remains 100%; the canonical `"CSStuff::GetSkills(long code, long
  *our_points, long *officer_points)"` string anchors the signature), and the
  catalogue symbol follows the PDB name `?GetSkills@CSStuff@@QAEXJPAJ0@Z`.
  Source-shape closure: the image index is the direct
  `m_skillImages[row][(row != m_selectedSkill) ? 1 : 0]` (no cached
  `selected`/`imageIndex` locals); `ownPoints` is uninitialized while only
  `otherPoints = 0` is initialized before `GetSkills`; sign and
  `abs((int)otherPoints)` produce the reference `test`/`jg` and
  `cdq`/`xor`/`sub`; `m_skillText[row]` shares the reference cached
  `row * 0x200 + esi` base; `m_skillRowRects[row].bottom` uses
  `m_skillDxDy[1] + yOffset`; the tail is `step = m_skillDxDy[1]; yOffset +=
  step; usedHeight += step; if (step + usedHeight >= m_skillsRect.bottom -
  m_skillsRect.top)` (no `nextUsed`/`height`/`span` locals), which restores the
  reference `xOffset` EBX / `yOffset` EDI / spilled `row` allocation and the
  `add ecx,eax`/`add edi,eax`/`add eax,ecx` order; declaring the locals at the
  top of the `try` block and initializing `usedHeight = 0; m_skillDrawStart =
  m_skillFirst; row = m_skillFirst;` restores the reference
  `m_skillDrawStart`-before-`row` spill order and the rowrect bottom schedule
  (`mov ecx,[step]; add ecx,edi`). All branches, calls, fields and both SEH
  catch handlers match the reference body.

- **CSStuff::CalculateVirtualMoney (0x1000E320) source-shape fix and REA
  recheck (2026-12-25):** row is now `89.32%` (up from 51.49%; STATUS
  Accuracy/Progress 94.96 -> 95.13, Implemented 229 / 229, `.text` parity
  `0x1b2ba`, `datacmp` 1078 variables / 0 issues, `verexp` empty, 12 vtables
  100%). REA IDA/Ghidra asm confirms the 187-byte body: `m_crewValue = 0`,
  ship lookup from `g_data->m_ships[g_partyShipIndex]`, and `switch
  (m_crewMode)` with the reference `sub eax,8 / je` (case 8), `dec eax / jnz`
  (case 9) dispatch; case 9 only clamps `m_crewAmount = currentCrew` when
  `currentCrew - m_crewAmount < 0` and falls through to the shared final
  `*g_playerGoldPtr - m_crewValue` return; case 8 clamps the requested crew to
  `ship->m_maxcrew - currentCrew`, then `0`, then sets `m_crewValue = 5 *
  m_crewAmount` when positive. Source shape: a `switch` with block-scoped
  `currentCrew` in each case and the shared return (no early-return copy, no
  `newCrew`/`oldValue` locals) reproduces the reference case 9 epilogue and
  final register allocation; the canonical
  `g_strLogCSStuffCalculateVirtualMoney` string (`"CSStuff::CalculateVirtualMoney()"`)
  anchors the name. Remaining residue is a compiler scheduling/register
  tie-break only: the reference materializes `m_crewAmount` into EBX before
  dereferencing `g_playerCrewPtr` (`push ebx; mov ebx,[ecx+0x12150];
  mov edx,[eax]; mov eax,[esi+0x48]; mov esi,edx; add esi,ebx; pop ebx`) while
  our equivalent emits `mov esi,[ecx+0x12150]; add esi,edx` (4-byte shorter,
  shifting only the `jne`/`jns`/`jle` displacements); all other instructions
  match and compiler probes with operand order, local/declaration variants
  and flag combinations consistently coalesce the sum into ESI. No missing
  branch or handler. Closed on 2026-12-27 by inlining `*g_playerCrewPtr` in
  case 9 (see the exact entry below).

- **ClipRects (0x10013090) exact and REA/naming recheck (2026-12-25):**
  row is now `100%` (up from 48.85%; STATUS Accuracy/Progress 95.56,
  Implemented 229 / 229, `.text` parity `0x1b29a`, `datacmp` 1078 variables /
  0 issues, `verexp` empty, 12 vtables 100%). REA IDA/Ghidra asm confirms the
  126-instruction integer/float clipping body: cached bounds/dst/src fields,
  `xScale = (float)dstWidth / (srcWidth)` and `yScale = (float)dstHeight /
  (srcHeight)` with the zero checks, and the four independent left/top/right/
  bottom clip branches writing `dst` edges and inverse-scaled `src` edges via
  `__ftol`. Source-shape closure: assignment order loads the four `bounds`
  fields first (including `boundsTop` before the `dst` fields), computes
  `xScale` before loading `src->bottom`/`src->top` and `yScale`, and uses
  single-precision `src - delta * scale` expressions (no `(double)` casts),
  which reproduces the reference slot layout and exact `fmul st, st(2)` form.
  No reference string names the helper or parameters; `src`/`dst`/`bounds`
  match the field read/write roles. The 126 instructions match the reference
  exactly.

- **STATUS_CreateScroll (0x10006C90) exact and REA/naming recheck
  (2026-12-25):** row is now `100%` (up from 48.39%; STATUS Accuracy/Progress
  **95.79%**, Implemented 229 / 229, `.text` parity `0x1b29a`, `datacmp` 1078
  variables / 0 issues, `verexp` empty, 12 vtables 100%). REA IDA/Ghidra
  confirm the helper body: `g_path->GetString(app, key)` feeds `sscanf` with
  `g_strFormatInt8` (`"%d,%d,%d,%d,%d,%d,%d,%d"`), four stack int destinations
  (the first initialized to `-1`; the reference passes only four pointers to an
  eight-conversion format) and a `wrapper->CreateCustomControl(id, &rect, 10,
  callback, (int)user)` call. Source-shape closure: inline the `GetString`
  call as the first `sscanf` argument so VC6 evaluates the vararg pointer/format
  pushes before the GetString call (matching the reference interleaved push
  order) instead of loading the string into a separate statement; the local
  declaration order preserves the reference stack-slot layout. No reference
  string names the helper or its parameters; `app`/`key` match the
  `GetString` call roles.

- **CLogBook::ListPages (0x10001F20) exact and REA/naming recheck
  (2026-12-26):** row is now `100%` (up from `91.10%`; STATUS Accuracy/Progress
  **99.78%**, Implemented 229 / 229, `datacmp` 1078 variables / 0 issues,
  `verexp` empty, 12 vtables 100%). REA IDA/Ghidra asm confirms the full
  word-wrap body: `while (breakCount > 0)` backward scan ending at the trim
  loop, `charCount` unchanged for the trailing trim, single shared space-skip
  loop, and a single `breakScan`/`breakCount` setup before `if (*scan)`.
  Source-shape closure: split the four local declarations (`linesPerPage`,
  `maxWidth`, `linesLeft`, `glyphs`) from their initializers and put
  `char *scan = t;` before the assignments, then assign `linesPerPage`,
  `maxWidth`, `linesLeft`, `glyphs`, `m_lineCount`, `m_lines[0]` in that order.
  This reproduces the reference prologue allocation and spill: `left` in EBX,
  `right`/width in EDX, `linesPerPage` spilled to `[ebp-0x24]` and reloaded
  into ECX for `linesLeft`, `maxWidth` in `[ebp-0x28]`, plus the exact reload
  order and all 168 instructions. Canonical names `linesPerPage`, `maxWidth`,
  `linesLeft`, `glyphs`, `scan`, `lineWidth`, `charCount`, `breakScan`,
  `breakCount` match their roles; no reference string names the body locals
  beyond the canonical `CLogBook::ListPages(char *t)` signature.

- **CSStuff::EditHelpCallback (0x1000E8E0) exact and REA recheck
  (2026-12-26):** row is now `100%` (up from `98.02%`; STATUS Accuracy/Progress
  99.72 -> **99.73%**, Implemented 229 / 229, `.text` parity `0x1b1ca`,
  `datacmp` 1078 variables / 0 issues, `verexp` empty, 12 vtables 100%). REA
  IDA/reccmp confirm the full body: `self->m_redraw = 1`, `BlitRect(...)`,
  `lines = min(e->m_lineCount, e->m_visibleLines)`, `offset = (bottom - top -
  lines * lineHeight) >> 1`, the visible-line redraw loop (`strncpy` + NUL,
  inline x/y, `STATUS_DrawText` with `g_strFormatStr_12`), and both EH
  handlers. The last residue was the loop-condition commutative operand order:
  using the shared ternary min idiom `int lines = e->m_lineCount >
  e->m_visibleLines ? e->m_visibleLines : e->m_lineCount;` makes VC6 emit the
  reference `mov edx,[esi+0x1988]` / `mov ecx,[esi+0x198c]` order (C2 operand
  rank tie-break) while keeping all 124 instructions otherwise identical. No
  reference string names the locals; the canonical
  `CSStuff::EditHelpCallback(CEdit *e, char *Temp)` signature anchors `e`/`Temp`.

- **CLogBook::ButtonCallback (0x10002650) exact and REA recheck
  (2026-12-25):** row is now `100%` (up from 47.40%; STATUS Accuracy/Progress
  **96.42%**, Implemented 229 / 229, `.text` parity `0x1b29a`, `datacmp` 1078
  variables / 0 issues, `verexp` empty, 12 vtables 100%). REA IDA asm confirms
  the 314-byte body: save `m_result == 1` as `clicked` and `m_dragStep` as
  `dragStep`, clear both, blit `m_buttons[m_id].m_surfaces[m_state]` onto
  `m_canvasSurface` at `m_rect.left/top`, and on `clicked || dragStep` dispatch
  `m_id`: 0/1/2/3/4 switch screen, 6/7 page by `2 * dragStep`/`-2 * dragStep`; then
  set `m_redraw = 1`, with both EH handlers unchanged. Source-shape closure:
  restore the shared panel idiom `int clicked = (b->m_result == 1); int dragStep =
  b->m_dragStep;`, inline the `BlitImageAuto` member accesses in the argument
  list (fixing the push/index-order difference), switch directly on `b->m_id`,
  and keep the reference case-block order `0, 6, 7, 2, 4, 1, 3`. No reference
  string names the method parameters beyond the canonical
  `CLogBook::ButtonCallback(Cbutton *b, char *Temp)` signature.

- **CSShip::EditShipNameCallback (0x1000B970) exact and REA/naming recheck
  (2026-12-25):** row is now `100%` (up from 47.20%; STATUS Accuracy/Progress
  **96.65%**, Implemented 229 / 229, 212 rows raw 100% / 29 below 100%,
  `.text` parity `0x1b2aa`, `datacmp` 1078 variables / 0 issues, `verexp`
  empty, 12 vtables 100%). REA IDA body confirms the full 711-byte body: RECT
  `rect = e->m_rect` shifted by ±7 and blitted, redraw flag, party-0 ship-name
  `strncpy`, `centerY`, one-line redraw loop with inline `STATUS_DrawText`
  expressions, blink branch with two `Measure` calls, `cursorPos` truncation,
  final cursor `STATUS_DrawText`, and both EH handlers. Source-shape closure:
  `RECT rect = e->m_rect` with `-= / += 7` (hoists the cached rect pointer and
  Temp in EBX), inline DrawText arguments, repeated `m_lines[...]` member
  accesses, `int cursorPos` local, and `g_cursorOffsetScale * g_scaleXBase`
  operand order (reference `fld g_scaleXBase; fmul g_cursorOffsetScale`).
  Canonical string `"void CSShip::EditShipNameCallback(CEdit *e, char *Temp)"`
  anchors the method and parameter names (`e`/`Temp`). `datacmp` remains 1078
  variables / 0 issues, `verexp` empty, 12 vtables 100%.

- **STATUS::Execute (0x10004AE0) source-shape pass and REA recheck
  (2026-12-25):** row is now **85.67%** (up from 47.08%; STATUS
  Accuracy/Progress 96.65 -> **96.82%**, Implemented 229 / 229, `.text`
  parity `0x1b2fa`, `datacmp` 1078 variables / 0 issues). REA IDA asm confirms
  the full 1310-byte body: lazy `g_player` fetch through `Send_Message(0xBC5)`,
  face/title/rank/crew pointer setup, ship-index search in `g_data->m_ships`,
  tavern-list update with daily crew drift (`rand() % (m_type + 1)`, the
  `rand() % 14 == 7` reduction, 800 cap), party child scan, screen-change UI
  dispatch and the three EH handler pairs. Source-shape fixes: use global
  `g_player`/`g_tavernInfo` accesses (the compiler reloads them around calls
  exactly as in the reference), drop the local `months`/`cur` temporaries
  (keeping the single `days` expression inline as the reference does), compute
  `g_partyCount` directly during the party scan, and keep the reference
  `try`/`catch (...)` scope around the party scan (the two EH states 5/6 and the
  state-5/state-0 stores around the party loop match the reference). Remaining
  residue is register/scheduling only: the ship-loop index merge leaves an
  extra post-loop compare/reload, `list` is allocated to EDI instead of the
  reference EBX (so the tavern loop entry address is recomputed after
  `FindIsland` and the post-loop zero lives in EBX instead of ECX), and
  `g_fontScale = 0.0f` stores an immediate instead of the live zero register.
  All statements, branches, calls, fields and EH handlers are present.

- **FindMarker (0x1000FEF0) exact and REA/naming recheck (2026-12-25):**
  row is now `100%` (up from 46.51%; STATUS Accuracy/Progress 96.82 ->
  **97.06%**, Implemented 229 / 229, 213 rows raw 100% / 28 below 100%,
  `.text` parity `0x1b2fa`, `datacmp` 1078 variables / 0 issues, `verexp`
  empty, 12 vtables 100%). REA IDA/Ghidra asm confirms the 177-byte body,
  identical to the sibling module `FindMarker` bodies: the two null guards,
  the explicit `strlen(text)` zero test followed by the cached `strlen(text)`/
  `strlen(marker)`, the marker match loop restoring the marker pointer on
  mismatch, the space-skip at the found position, and the two shared exits
  (return pointer or zero). The source uses the sibling module shape with the
  dead `scanLength == 0` tail test reproduced via `goto fail`/`goto found`
  labels, matching every instruction and stack slot. No reference string names
  the helper or its parameters; `text` and `marker` remain semantic names for
  the searched string and marker substring, and the call sites are unchanged.

- **CLogBook::EditHelpCallback (0x100027B0) exact and REA recheck (2026-12-25):**
  row is now `100%` (up from 46.15%; STATUS Accuracy/Progress 97.06 ->
  **97.29%**, Implemented 229 / 229, 214 rows raw 100% / 27 below 100%,
  `.text` parity `0x1b30a`, `datacmp` 1078 variables / 0 issues, `verexp`
  empty, 12 vtables 100%). REA IDA asm confirms the 438-byte body: the
  expanded `RECT` (`left/top/right/bottom` from `e->m_rect`, `right` widened by
  `g_editHelpExtraWidth * g_scaleXBase` via FPU `fiadd` + `__ftol`), the
  `Temp->m_redraw = 1` store and `BlitRect(Temp->m_canvasSurface,
  Temp->m_backgroundSurface, &rect, 0, 0, 0)` call, the `g_uiFont` average-color
  fields (`m_hasAvg = 1`, `m_avgR = 0xEF`, `m_avgG = 0xDE`, `m_avgB = 0xB5`),
  the visible-line loop (`i < e->m_visibleLines + e->m_topLine`, skip when
  `i >= e->m_lineCount`, clamp `length` to `0x3FF`, `strncpy` + NUL,
  `STATUS_DrawText` with `%s` and `buffer`), `m_hasAvg = 0`, and both EH
  catch/log/rethrow handlers. Source-shape closure: place
  `Temp->m_redraw = 1` before the `RECT rect = e->m_rect` copy, write the right
  edge as `rect.right = (int)(g_editHelpExtraWidth * g_scaleXBase + rect.right)`
  (yields the reference stack store then `fiadd`), and keep the loop bound
  expression inline instead of hoisting `startLine`/`endLine` locals (frame
  `sub esp, 0x420`, `rect` at `ebp-0x28`, `buffer` at `ebp-0x42c`). No reference
  string names the body locals beyond the canonical
  `CLogBook::EditHelpCallback(CEdit *e, CLogBook *Temp)` signature.

- **CSGoods::EditHelpCallback (0x100096A0) exact and REA recheck (2026-12-25):**
  row is now `100%` (up from 45.32%; STATUS Accuracy/Progress 97.29 ->
  **97.53%**, Implemented 229 / 229, 215 rows raw 100% / 26 below 100%,
  `.text` parity `0x1b30a`, `datacmp` 1078 variables / 0 issues, `verexp`
  empty, 12 vtables 100%). REA IDA/Ghidra asm confirms the 415-byte body,
  instruction-for-instruction equal to sibling `CSShip::EditHelpCallback`:
  redraw flag, `BlitRect`, cached `top`, centered `yOffset` via
  `g_half`/`__ftol`, visible-line loop (`line < topLine + visibleLines`,
  `line < lineCount`), 256-byte `strncpy`/NUL buffer, inline `STATUS_DrawText`
  `x`/`y` expressions, and both EH catch/log/rethrow handler pairs plus
  exception funclets. Source-shape closure: declare `top`, `yOffset` and
  `product = e->m_lineHeight * e->m_lineCount` then `yOffset -= product` (as
  in the identical CSShip reference), and inline the `x`/`y` call arguments
  instead of precomputing locals; this restores frame `sub esp, 0x11c`
  (buffer at `ebp-0x128`, `top` at `ebp-0x24`, catch value at `ebp-0x28`).
  Canonical string `"void CSGoods::EditHelpCallback(CEdit *e, char *Temp)"`
  anchors the method and parameter names (`e`/`Temp`); no reference string
  names the body locals.

- **ClipScreenRects (0x10012F40) exact match and REA recheck (2026-12-25):**
  row is now `100%` (up from 44.76%; STATUS Accuracy/Progress 97.53 ->
  **97.77%**, Implemented 229 / 229, 216 rows raw 100% / 25 below 100%,
  `.text` parity `0x1b2fa`, `datacmp` 1078 variables / 0 issues, `verexp`
  empty, 12 vtables 100%). REA IDA/Ghidra asm confirms the 335-byte body:
  screen width/height from the scale globals and rounding bias, `dstLeft`/
  `dstTop`/`width`/`height` from the destination rect, single-precision
  `scaleX`/`scaleY` from the source extents, then left/top/right/bottom
  clips with source edges read directly. Matching the already-exact sibling
  `MapClipScreenRects`/`TWN_ClipScreenRects` source shape (float
  `(float)int / (float)int` divisions, `dstLeft`/`dstTop` locals, direct
  `src->left/right/top/bottom` reads, no cached source-edge locals or
  `origLeft`) gives the reference `fidiv` forms, 10-slot 0x28 frame, `edx`
  left spill reloads after both `__ftol` calls and the exact 104-instruction
  body. No reference string names the function or locals; the canonical
  `?ClipScreenRects@@YIXPAUtagRECT@@0@Z` symbol anchors the signature and
  the semantic `dstLeft`/`dstTop` names are retained.

- **STATUS_CutToken (0x10012EE0) exact and REA/naming recheck (2026-12-25):**
  row is now `100%` (up from 44.68%; STATUS Accuracy/Progress 97.77 ->
  **98.01%**, Implemented 229 / 229, 217 rows raw 100% / 24 below 100%,
  `.text` parity `0x1b2fa`, `datacmp` 1078 variables / 0 issues, `verexp`
  empty, 12 vtables 100%). REA IDA/Ghidra asm confirms the 90-byte body:
  null guards for `src`/`dst`/`delims`, inlined `strlen` (`repne scasb`),
  `while (length--)` copy loop breaking at `*delims`, NUL-terminated output,
  and the ternary return (`length > 0 ? src + 1 : src`, preserving the
  reference quirk that a delimiter at the final character returns the
  delimiter position). Source-shape closure: keep direct parameter
  increments (no cursor/out aliases), declare `char *out = dst;` before
  `int length = (int)strlen(src);` (yields `push ebx`/`push esi` then
  shrink-wrapped `push ebp`/`push edi`, `ebp` output, `ebx` delimiters),
  and use the ternary return (single shared epilogue with `jg`). No
  reference string names the function or parameters; the canonical
  `?STATUS_CutToken@@YIPADPBDPAD0@Z` symbol anchors the `(const char *src,
  char *dst, const char *delims)` signature.

- **STATUS_DrawText (0x10012280) exact and REA recheck (2026-12-25):**
  row is now `100%` (up from 43.79%; STATUS Accuracy/Progress 98.01 ->
  **98.06%**, Implemented 229 / 229, 218 rows raw 100% / 23 below 100%,
  `.text` parity `0x1b28a`, `datacmp` 1078 variables / 0 issues, `verexp`
  empty, 12 vtables 100%). REA IDA asm confirms the 1024-byte body:
  `vsprintf` buffer, `GetFont`/`MeasureFont` calls, two scaled sprite
  canvases, horizontal/vertical `OffsetRect` flag handling, `DrawTextA` on the
  temp sprite, `BlendSurfaces`, clipped second blit, and sprite releases.
  Source-shape closure: move `MeasureFont` below `STATUS_DrawText` with
  `#pragma inline_depth(0)` around `DrawText` to keep the reference out-of-line
  `MeasureFont` call; use `canvasRect = measureRect; positionedRect =
  measureRect;` in that order, compute `result = canvasRect.right -
  canvasRect.left`, clear `left`, compute `canvasRect.bottom -= canvasRect.top`,
  clear `top`, then `result += result;`, store `right`, and double `bottom` with
  `+=` so VC6 emits `add eax,eax`/`add edx,edx` in the reference order; assign
  `flags` checks directly (`if (flags & 1)` etc.) and declare `bottomAligned`
  with the other flag locals so the reference reloads `[flags]` per branch.
  No reference string names this function or its locals; the canonical PDB
  symbol `?STATUS_DrawText@@YAJPAVSTATUS_FONT@@PADHHHHHHK1ZZ` anchors the
  signature and semantic local names are retained.

- **STATUS::~STATUS (0x100043D0) exact and REA recheck (2026-12-25):**
  row is now `100%` (up from 43.37%; STATUS Accuracy/Progress 98.06 ->
  **98.50%**, Implemented 229 / 229, 219 rows raw 100% / 22 below 100%,
  `.text` parity `0x1b26a`, `datacmp` 1078 variables / 0 issues, `verexp`
  empty, 12 vtables 100%). REA IDA asm confirms the 280-byte EH-wrapped
  destructor: `this` vtable write (`STATUS::vftable`), `ReleaseSurfaces()`,
  then eight null-tested `delete` calls for `g_path`, `g_uiFont`, `g_stuff`,
  `g_chest`, `g_ship`, `g_goods`, `g_logBook`, `g_data` (each caching the
  global in `esi`, calling the direct destructor, then `operator delete`),
  and the final `Entity::vftable` restore. Source-shape closure: replacing
  the split `g_x->~T(); ::operator delete(g_x);` pairs with plain
  `delete g_x;` lets VC6 evaluate the global once into `esi` and keep `this`
  live in `edi`, reproducing the reference register/frame layout and both
  vtable writes. No reference string names the destructor or locals; the
  canonical PDB symbol `??1STATUS@@UAE@XZ` anchors the identity (the IDA
  `std::locale::_Locimp` name was a wrong inventory name).

- **STATUS_UI_WRAPPER::ReleaseWidgets (0x10011190) exact and REA recheck
  (2026-12-25):** row is now `100%` (up from 40.00%; STATUS Accuracy/Progress
  98.50 -> **98.77%**, Implemented 229 / 229, 220 rows raw 100% / 21 below
  100%, `.text` parity `0x1b26a`, `datacmp` 1078 variables / 0 issues,
  `verexp` empty, 12 vtables 100%). REA IDA/Ghidra asm confirms the 89-byte
  body: widget-count guard, per-slot null test and `delete widget` (inlined
  `CControl` vtable reset then `operator delete`), count reload each iteration,
  then `m_active = -1`, `m_widgetCount = 0`, `m_mouseDown = 0`. Source-shape
  closure: the widget loop was already semantically complete, but in
  `u_ui.cpp` the compiler emitted an out-of-line `CControl::~CControl` call and
  kept the pointer/counter in callee-saved registers. Moving
  `ReleaseWidgets` into `u_control.cpp` beside the `CControl::~CControl`
  definition lets VC6 inline the empty base destructor (`mov [eax], CControl
  vftable` + `operator delete`) with `eax`/`edi`/`ebx` allocation matching the
  reference exactly, while `CreateButton`/`CreateEdit` in `u_ui.cpp` keep the
  reference out-of-line destructor calls and `CScroll::~CScroll` keeps its
  inlined base-dtor tail. No reference string names the method or locals; the
  canonical PDB symbol `?ReleaseWidgets@STATUS_UI_WRAPPER@@QAEXXZ` anchors the
  identity and `widget` remains the semantic local name.

- **STATUS_FONT::BlendSurfaces (0x10011AB0) exact match with approved inline
  asm (2026-12-25):** row is now `100%` (up from 24.71%; STATUS
  Accuracy/Progress 98.77 -> **99.30%**, Implemented 229 / 229, 221 rows raw
  100% / 20 below 100%, `.text` parity `0x1b1ea`, `datacmp` 1078 variables / 0
  issues, `verexp` empty, 12 vtables 100%). REA IDA disassembly
  `0x10011AB0` (659 bytes) is byte-for-byte the same hand-written pixel-loop
  assembly as the verified `TWN_FONT::BlendSurfaces` (`0x1000FFE0`, 659
  bytes) and `MenuFont::BlendSurfaces` (`0x10010800`, 659 bytes), differing
  only in the global addresses: `LockSprite` source/destination,
  `GetSpriteRect` byte pitches (`g_blendSrcPitch`/`g_blendDstPitch`),
  flipped-screen 565 vs 555 shift/mask and `m_avgR/G/B` fill-color selection
  (`g_blendShift`, `g_blendColorKey`, `g_blendAvg`), then the two-row
  16-bit lane blend loop (`(p0 | p1) != 0`, fill zero 16-bit lanes,
  low/high/green channel averages into `g_blendPixA`/`g_blendPixB`,
  `g_blendWidth`/`g_blendHeight`/`g_blendRow`/`g_blendCol` loop counters, two
  source rows per destination row) and both `UnlockSprite` calls. The
  fill-color C part now uses the same branch form as the TOWN/MENU/INTRODUCTION
  siblings and the pixel loop uses the reference-matching `__asm` block under
  the user-approved 2026-12-25 inline-assembly exception (see `AGENTS.md`
  rule 4). No `#pragma optimize` is needed because inline assembly itself
  disables `/Oy` frame-pointer omission and reproduces the reference EBP
  frame, register allocation and instruction stream exactly. Naming recheck:
  the decorated symbol `?BlendSurfaces@STATUS_FONT@@QAEXHH@Z` confirms the two
  `int` surface parameters; no reference STATUS DLL string names the method or
  local variables, so the semantic `destSurface`/`sourceSurface` names and the
  existing STATUS global names are retained.

- **CSGoods::Scroll_Tovar (0x10009840) exact and REA recheck (2026-12-25):**
  row is now `100%` (up from 33.07%; STATUS Accuracy/Progress -> **99.39%**,
  Implemented 229 / 229, `.text` parity `0x1b1ea`, `datacmp` 1078 variables /
  0 issues, `verexp` empty, 12 vtables 100%). REA IDA/Ghidra bodies confirm
  the switch over `m_drawMode` (case 0 scroll thumb, case 1 the two control
  buttons), `GetSpriteRect(g_scrollThumbMiddleImage, &rect)` + `BlitRect` +
  thumb top/middle/bottom blits, the `(thumbSize == 0)` normalization, and
  the `m_dirty` -> `m_redrawGoods`/`m_redraw` tail. The canonical
  `g_strLogCSGoodsScrollTovar` signature string anchors `(CScroll *s, char
  *Temp)`. Source-shape closure: use `switch` (case 1 laid out inline, case 0
  after), model `CScroll` +0x19C/+0x1A0 as `CControl *m_buttons[2]` indexed by
  the button loop (update `CScroll::Setup` zeroing), reuse the `RECT rect`
  top/bottom fields for the thumb y/bottom positions so the frame is `0x20`
  and the loop index stays in `edi`, and keep the separate `part`/`buttonIndex`
  loops (sharing one pre-switch index spills `s` and adds 4 frame bytes).

- **CSStuff::ProcessMessage (0x1000DEA0) exact and REA/naming recheck
  (2026-12-26):** row is now `100%` (up from 23.36%; STATUS Accuracy/Progress
  99.30 -> **99.72%**, Implemented 229 / 229, 223 rows raw 100% / 18 below
  100%, `.text` parity `0x1b1ca`, `datacmp` 1078 variables / 0 issues,
  `verexp` empty, 12 vtables 100%). REA IDA/Ghidra bodies confirm the full
  body: unconditional cursor/wrapper dispatch, LMouse row hit-tests over
  `m_officerRowRects`/`m_skillRowRects`, `WM_KEYDOWN` `wParam` switch over
  VK_DELETE/`=`/VK_ADD/VK_ESCAPE (jump table with 27..107 range and byte case
  map), wheel delta `(short)(wParam >> 16) * g_wheelDeltaScale`, officer/skill
  rect hit-tests and per-step `m_result`/`m_dragStep`/`Update`, plus both EH
  handlers. Source-shape closure: use the reference branch tree
  `if (iMsg <= WM_LBUTTONDOWN) { if (iMsg != WM_LBUTTONDOWN) { if (iMsg ==
  WM_KEYDOWN) ... } else ... } else if (iMsg == WM_MOUSEWHEEL) ...`; hold the
  LMouse point in one branch-scope `POINT hit`; make the skill-loop match
  `break` rather than an inner `return 1` (same result, single shared
  epilogue); order the keyboard cases Delete, `=`/VK_ADD, Escape (the reference
  emitted block order, which matches the jump table indices and shared
  epilogue); use `short delta` + `int steps` and `abs(steps)` in the wheel
  loop; and cast `m_buttons[buttonId].m_control` directly at the three wheel
  calls so the vtable load stays after the stores. The canonical
  `"CSStuff::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)"` log
  string anchors the method and parameter names; no reference string names
  the locals. The 87-byte switch byte table at 0x1000e11c is compiler-emitted
  inside the function extent; its address-only `LIBRARY` marker is kept at
  EOF with no symbol line so `ref_inventory --check-catalogue` still sees the
  IDA pseudo-body marked while reccmp keeps the table inside the ProcessMessage
  extent (previously it split the extent at 0x1000e11c and penalised the row).

- **CSStuff::ProcessOfficersOrder (0x1000D120) exact and REA/naming recheck
  (2026-12-26):** row is now `100%` (was raw 96.97%; STATUS `--nolib`
  Accuracy/Progress remains 99.72%, Implemented 229 / 229, `.text` parity
  `0x1b1ca`, `datacmp` 1078 variables / 0 issues, `verexp` empty, 12 vtables
  100%). REA IDA/Ghidra bodies confirm the 81-byte body: first pass over the
  six `g_player->m_slots` pointers writes each present officer index into
  `m_officerOrder` while counting present officers, second pass over the same
  slots fills the remaining entries with each absent index. The only diff was
  the schedule of the independent `xor eax,eax` (loop index) and
  `lea edx,[ecx+0x12134]` (destination pointer) prologue instructions;
  declaring `int i = 0;` before `int *dst = &m_officerOrder[0];` and using an
  empty for-init reproduces the reference `xor eax,eax` then `lea edx` order
  exactly. The canonical `g_strLogCSStuffProcessOfficersOrder` string
  (`"CSStuff::ProcessOfficersOrder()"`) anchors the method name; no reference
  string names the locals, so the semantic `officerCount`/`i`/`dst`/`j` names are
  retained.

- **CSChest::CSChest (0x10006EE0) exact (2026-12-26):** row is now `100%` (up
  from 93.75%; STATUS `--nolib` Accuracy/Progress remains 99.72%, Implemented
  229 / 229, 231 rows raw 100% / 10 below 100%, `.text` parity `0x1b1ca`, 12
  vtables 100%). The sole diff was the vtable store position: the reference
  initializes the ten common `UI_PANEL` fields first and writes
  `CSChest::vftable` just before the derived `m_wrapper` zero store. The other
  four panel constructors (`CLogBook::CLogBook`, `CSGoods::CSGoods`,
  `CSShip::CSShip`, `CSStuff::CSStuff`) had the same shape, so the shared
  common-field initializer was restored as inline `UI_PANEL::UI_PANEL()` in
  `STATUS.h` and removed from the five derived constructors; all five now emit
  the reference ordering and match at 100%. The canonical `??0CSChest@@QAE@XZ`
  symbol and `"CSChest::CSChest()"` log string anchor the constructor identity.

- **CSStuff::AddOneSkillPoint (0x1000D080) and CSStuff::DelOneSkillPoint
  (0x1000D0D0) exact (2026-12-26):** rows are now `100%` (from 85.71%; STATUS
  `--nolib` Accuracy/Progress remains 99.72%, Implemented 229 / 229, 233 rows
  raw 100% / 8 below 100%, `.text` parity `0x1b1ca`, `datacmp` 1078 variables /
  0 issues, 12 vtables 100%). REA IDA/Ghidra bodies confirm the guards
  (`m_freeSkillPoints <= 0`, `m_selectedSkill < 0`, `m_stats[skill] == 9` for
  Add, `<= 0` for Del) and the two adjustments. The only diff was the register
  holding the final stat load/inc/store: both reference bodies use `esi`
  (already saved for the free-skill-points value) where ours used `ecx`
  (`this`). In the reference source the `m_rebuild = 1` assignment follows the
  stat update, so `ecx` stays live across the update and VC6 allocates `esi`;
  the compiler still hoists the independent `mov [ecx+0x3c],1` before the stat
  load, giving the exact reference order (`dec/inc esi; mov [ecx+0x3c],1; mov
  [eax+0x3e0],esi; mov esi,[eax+edx*4+0x83c]; inc/dec esi; mov ...`). Moving
  `m_rebuild = 1` after the stat update in both methods reproduces it. The
  redundant player-view cast was removed because `PLAYER`
  already declares `m_freeSkillPoints` and `m_stats`; no reference string or
  symbol names the locals, and the canonical catalogue symbols
  `?AddOneSkillPoint@CSStuff@@QAEXXZ` / `?DelOneSkillPoint@CSStuff@@QAEXXZ`
  anchor the identity.

- **STATUS_UI_MANAGER::Dispatch (0x10013870) exact (2026-12-26):** row is now
  `100%` (up from 99.51%; STATUS `--nolib` Accuracy/Progress remains 99.72%,
  Implemented 229 / 229, 234 rows raw 100% / 7 below 100%, `.text` parity
  `0x1b1ca`, `datacmp` 1078 variables / 0 issues, `verexp` empty, 12 vtables
  100%). The sole diff was the first scan's `jle`/`mov edi,esi` schedule. An
  explicit pointer `p = m_widgets` coalesced with index in one block and
  scheduled `mov edi,esi` before `jle`; array indexing alone made C2 create a
  pointer induction whose live-range tie stole `ebx` from the loop index (swapping
  `ebx`/`edi` from the guard through `ProcessMessage`). Keeping a separate scan
  counter `int i = 0; int index;` and assigning `index = i` on the found-widget
  break (and `index = -1` on exhaustion) reproduces the reference
  `xor ebx,ebx; test eax,eax; jle; mov edi,esi` schedule and register roles with
  all 205 instructions exact. Naming recheck: no STATUS string mentions
  `Dispatch` or `STATUS_UI_MANAGER`; the `iMsg`/`wParam`/`lParam` bytes occur
  only in the `CLogBook::ProcessMessage` log string, and the canonical
  `?Dispatch@STATUS_UI_MANAGER@@QAEKKKK@Z` symbol anchors the signature.
  `method_queue.py refresh` removes the row from the queue.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **61** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 61

Changed rows: `0x100016c0` CLogBook::Init, `0x10001c90` CLogBook::Start, `0x10001db0` CLogBook::SetCurrentQuest, `0x10001f20` CLogBook::ListPages, `0x10002130` CLogBook::Realize, `0x10002280` CLogBook::Execute, `0x10002370` CLogBook::ProcessMessage, `0x10002440` CLogBook::NewPage (+53 more; see report).

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

- **CSStuff::CalculateVirtualMoney (0x1000E320) exact (2026-12-27):** row is
  now `100%` (up from 89.32%; STATUS `--nolib` Accuracy/Progress 99.78 ->
  **99.86%**, Implemented 229 / 229, 3 rows below 100%, `.text` parity
  `0x1b1ca`, `datacmp` 1079 variables / 0 issues, `verexp` empty, 12 vtables
  100%). The 187-byte body now matches all 53 instructions and branch
  displacements. The last residue was the C2 register-allocation/coalescing
  tie in case 8: with a local `int currentCrew` in case 9, the whole-function
  live-range order let `coalesce_copy_live_ranges` fold the `m_crewAmount`
  load into the sum destination (`mov esi,[ecx+0x12150]; add esi,edx`, 4
  bytes shorter); the reference materializes `m_crewAmount` in a
  shrink-wrapped EBX temporary and copies `currentCrew` into ESI
  (`push ebx; mov ebx,[ecx+0x12150]; mov edx,[eax]; mov eax,[esi+0x48];
  mov esi,edx; add esi,ebx; pop ebx; cmp esi,eax`). C2 lowering ties the
  two-address destination through `get_tied_source_operand` /
  `enforce_two_address_form` (`c2/lower/`) and the commutative swap in
  `operand_pair_constraints` (`c2/ir/`), while `coalesce_copy_live_ranges`
  (`c2/regalloc/`) picks the fold from the function-wide live-range order.
  Source-shape closure: case 9 uses the direct pointer twice
  (`if (*g_playerCrewPtr - m_crewAmount < 0) m_crewAmount = *g_playerCrewPtr;`),
  with C2 CSE producing the same case 9 instructions while changing the
  live-range ordering so case 8 takes the reference EBX temporary tie.
  This replaces the block-scoped `currentCrew` in case 9; semantically the
  same statement, and every instruction matches. No reference string names
  the body locals beyond the canonical
  `g_strLogCSStuffCalculateVirtualMoney` anchor. `method_queue.py refresh`
  removes the row from the queue.

- **STATUS::Execute (0x10004AE0) source-shape pass and REA recheck
  (2026-12-27):** row is now **98.92%** (up from 88.09%; STATUS `--nolib`
  Accuracy/Progress 99.86 -> **99.91%**, Implemented 229 / 229, 3 rows below
  100%, `.text` parity `0x1b19a`, `datacmp` 1079 variables / 0 issues,
  `verexp` empty, 12 vtables 100%, `blindspots` `gap-unexplained: 0`).
  REA IDA asm/Ghidra pseudocode re-confirm the full 1310-byte body and all
  three EH handler pairs: lazy `g_player` fetch through `Send_Message(0xBC5)`,
  face/title/rank/crew pointer setup, ship-index search in
  `g_data->m_ships`, tavern-list update with daily crew drift, party child
  scan, screen-change UI dispatch, cursor/UI execute and the catch/log/rethrow
  paths. Source-shape changes: `g_fontScale` is an `int` (only ever written 0;
  reference uses the live zero register `mov dword_10025A4C, ebx`); the ship
  search now uses canonical `_strcmpi(g_data->m_ships[i].m_filename,
  player->m_model)` with a scoped `player` and a `found_ship` search-exit
  label sharing the single `i = -1` store; the tavern loop uses nested
  `if (!_strcmpi(...)) { ... break; }` instead of `continue`, restoring the
  reference loop-latch layout, `list` in EBX, retained entry pointer in EDI and
  post-loop zero register in ECX; assigning `player` after `strcpy` and using
  it for the rank/crew pointer stores lets C2 avoid carrying `g_player` through
  the ship loop and restores the reference tavern-loop temp allocation. The
  sole remaining residue is the setup scheduling around `strcpy`: reference
  computes the crew pointer from `g_player`/EDX before `rep movsb` and the Rank
  pointer after `mov edi,edx`, while ours computes both from `player`/EDI
  after `strcpy` with `cmp` scheduled before the LEAs (2 diff chunks plus the
  1-byte branch displacement); all statements, branches, calls, fields and EH
  handlers match. No reference string names the Execute locals; the canonical
  `?Execute@STATUS@@UAEKK@Z` symbol and `"STATUS::Execute(DWORD DeltaTime)"`
  string anchor the method and parameter name.

- **STATUS_PATH::ResolveAt (0x10010240) exact and REA/naming recheck
  (2026-12-27):** row is now raw **100.00%** (up from 87.19%); STATUS
  `--nolib` Accuracy/Progress **99.91 -> 99.97%**, Implemented **229 / 229**,
  239 / 241 rows raw 100% (remaining `STATUS::Execute` 98.92%,
  `STATUS_PATH::ResolveIni` 93.19%), `.text` parity `0x1b19a`, `datacmp`
  **1079 variables / 0 issues**, `verexp` empty, 12 vtables 100%, annotations
  lint clean, `blindspots` `gap-unexplained: 0` (0 strong). REA IDA asm
  confirms the 624-byte body is instruction-for-instruction the same shape as
  `INTRODUCTION_NEW` `INTRO_PATH::ResolveAt`: guard the whole body with
  `if (marker)` instead of a separate early `return 0`, keep one
  `segmentResume` and reassign `marker` to `keyCursor` / `0` during key
  extraction, test `marker` (not `keyCursor`) in the key guard, and use the
  single `int length` `while (length--)` token loop. That source shape reproduces
  the shared early-exit epilogue, the loop-top reload of `segmentResume`, the
  `marker` guard test and every remaining instruction exactly. Naming rechecked
  against the canonical PDB symbol `?ResolveAt@STATUS_PATH@@QAEPBDPBDPAD@Z`:
  `const char *STATUS_PATH::ResolveAt(const char *app, char *source)` (`app`
  is the `GetPrivateProfileStringA` application name, `source` the in-place
  text buffer); no reference string names the method or parameters.
  `method_queue.py refresh` removes the row from the queue.

## Remaining PLAYER panel views removed (2026-12-28)

`STATUS_PLAYER_SHIP_VIEW` (s_ship.h), `STUFF_PLAYER_VIEW` and the `PlayerView`
helper (s_stuff.h/.cpp), the `STUFF_TAVERN_INFO` typedef, and
`CHEST_PLAYER_MODEL` (s_chest.h) were removed. The panels now use the canonical
`PLAYER`/`PLAYER_*` fields at the same offsets: ship name/model/hull/weapon at
`m_ship.*`, rig counts/damage at `m_rig.*`, profile name/title/rank/experience/
gold/reputation/skill points at `m_profile.*`, location type at
`m_profile.m_location.m_type`, and the ship model at `m_ship.m_model` (+0x4F8).
All 241 report rows (229/229 implemented, Accuracy/Progress 99.97%, `.text`
parity `0x1b19a` bytes on both sides, `datacmp` 1079 variables / 0 issues) are
unchanged against the pre-pass baseline.

## Shared goods record

`STATUS_GOODS_ENTRY` (`STATUS/s_goods.h`) now derives from the canonical
`COMMON_H/game_data.h` `GAME_GOODS` record (`0x288` bytes) and appends
`unk_288` at `+0x288` (total `0x28C`). The former local `m_text`/`m_texture`
fields are the canonical `GAME_GOODS::m_description` (`+0x054`) and
`GAME_GOODS::m_image` (`+0x284`); `CSGoods` accesses use those names. VC6
layout probe confirms `sizeof(STATUS_GOODS_ENTRY) == 0x28C` and the same field
offsets. `STATUS` rebuilt with no report-row or metric regression: 229/229
implemented, Accuracy/Progress 99.97%, `datacmp` 1079 variables / 0 issues,
`.text` parity `0x1b19a` bytes on both sides (`STATUS::Execute` matching
improved from 97.83% to 98.92% with the rebuilt PDB; all other rows and diffs
match baseline).

## Current string-global state

- The 86 log strings at `0x1001d14c..0x1001de90` are restored as `char[]`
  `GLOBAL` arrays (reference `.rdata` placement); `g_playerTitle`,
  `g_iniKeyDelim`, `g_atKeyDelim` stay the other kept string globals.
  `datacmp` 207 variables / 0 issues; rows and `.text 0x1b19a` parity
  unchanged.

## Batch F UI cleanup (2026-12-30)

`STATUS` path RECT calls now pass `&rect` directly; `LOCALIZED_PATH::GetRect`, `GetRectEx` and
`GetRectWithText` take `RECT *out` and write `left/top/right/bottom` in reference order, with
mangled `SYMBOL` markers updated (`PAH` -> `PAUtagRECT@@`). The earlier 4 `*::Init` row drops
(`CLogBook`/`CSChest`/`CSGoods`/`CSShip`) are resolved: those rows are back at 1.0, including the
functions under `#pragma inline_depth(0)`, because no helper call remains in the changed methods.
`RectToIntPtr` remains in `COMMON_H/path.h` only for the shared `GetRectKey(int *)` calls in
`STATUS/s_stuff.cpp` and `MAP/10_cmainmap2.cpp` (outside `inline_depth(0)`, inlined, rows 1.0).
No other STATUS row, vtable, export or data variable changes: 229/229 implemented,
Accuracy/Progress 99.97%, datacmp 0 issues, verExp empty, 12/12 vtables 100%.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: STATUS: acc 99.97->99.96 (d=-0.01) rows=241->241 fc=229->229 changed=2
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10004ae0 match STATUS::Execute:0.9892->STATUS::Execute:0.9783
- 0x10005c40 match STATUS_CreateLabel:1.0000->STATUS_CreateLabel:0.9887

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **99.97%**, Progress **99.97%**, Implemented **229/229**; rows vs `baseline-batchG`: no score regression.
- `STATUS::Execute` (0.989159891) and `STATUS_CreateLabel` (1.0) restored without any dead include: `s_status.cpp` no longer includes `message_cursor.h` (it only needs `MESSAGE_HEAD`), and the five semantic `GAME_DATE_TIME` clock accessors (`GetMinute/GetHour` used by `SUN.cpp`, `GetDay/GetMonth/GetYear` used by `s_status.cpp`) keep VC6 type-info parity; `STATUS.h` is back to the HEAD header set with no `<math.h>`.

## Array-offset cleanup H1/H2/H3 (2026-12-30)

- A01 `CSStuff::DrawOfficers` (`s_stuff.cpp`): applied typed pointer-to-array
  `char (*skillName)[0x200]` (`skillName = &m_skillName[0]`, `sprintf(..., *skillName)`,
  `++skillName`), keeping `statPtr`/`skillIndex` unchanged. This removes the `0x200` byte
  cursor step and matches the reference function bytes/relocs exactly (1.0 retained;
  earlier plain indexed-loop and local-char* variants had dropped to 0.910714).
- A31 (`s_chest.h`/`s_chest.cpp`): removed duplicate `CHEST_ITEM_DESC`; `m_buttons`,
  `m_titles`, `m_itemDesc` use `STATUS_ITEM_DESC`; removed 12 casts.
- A34 (`STATUS.h`/`0_globals.cpp`/`i_create.cpp`): `g_typeImages` typed `int[8][8]`
  (same 64-int layout); calls use `g_typeImages[type][0]`.
- Build: STATUS analysis rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `0_globals.cpp`, `STATUS.h`, `a_idf.cpp`, `c_logbook.cpp`, `i_create.cpp`, `s_chest.cpp`, `s_goods.cpp`, `s_ship.cpp`, `s_stuff.cpp`, `u_control.cpp`, `u_font.cpp`, `u_path.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-01: LoadTextureName/LoadCachedImage (`0x10012c90`/`0x10012d40`) zero 253 bytes from `buffer+2`/`key+2`; replaced with `sizeof(...) - sizeof(prefix) - 1` and `sizeof(prefix)` (same reference behavior).

## P5 named constants

- Touched files: `0_globals.cpp`, `STATUS.h`, `a_idf.cpp`, `c_logbook.cpp`, `i_create.cpp`, `p_player.cpp`, `s_goods.cpp`, `s_ship.cpp`, `s_ship.h`, `s_status.cpp`, `s_stuff.cpp`, `z_late.cpp`.
- `g_surfaces` uses the `UI_SURFACE_CAPACITY` macro from `ui_globals.h` (macro preserved baseline codegen for `STATUS_CreateLabel`). J2 loops use `sizeof` on `m_labels`, `m_surfaces`, `m_buttons`, `m_weapons`, `m_deckcannons`, `m_children`, `m_slotBlock.m_slots` and `m_goodIndexList` (32 entries; `g_player->m_ship.m_goods` is 128 and was deliberately not used as the bound).
- `g_cacheNames` declaration/definition in `STATUS.h`/`0_globals.cpp` use `[UI_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY]` (0x400 x 128, same surface cache contract as `g_surfaces`). `STATUS.h` includes `ui_globals.h`. `LoadCachedImage` builds `char key[256]` then `strcpy`s into a 128-byte cache row with no clamp; reference behavior preserved and the boundary is noted like `g_surfacePathCache`.
- `CSShip::m_shipDesc` uses `STATUS_SHIP_CAPACITY` (64 rows matching `GAME_DATA::m_ships[64]`, 0x200 description width); `s_ship.cpp` `LoadTextFromFile` uses `sizeof(m_shipDesc[iShipDesc])` (0x200), same contract as TOWN/RANSACK ship descriptions.

## Style-rule audit (L-STATUS, 2027-01-01)

- Tree state: branch `main`, HEAD `da5cbf08`, unstaged edits only in
  `sd1_source/STATUS/**`, `docs/style-rules-audit.md`, `notes/status.md`; no
  index changes.
- Scanner before: `STATUS` findings 297 = candidate 74, likely_exempt 222,
  approved_exception 1 (rules: r1 5, r2 1, r5 2, r6 61, r7 1, r8 4). Scanner
  after: `STATUS` candidate 63 = documented exceptions (r2 1, r6 61, r8 1);
  likely_exempt 222 and approved_exception 1 unchanged.
- Fixed 11: rule 1 5 (typed `MESSAGE_CURSOR` header read in
  `STATUS::ProcessMessage(LPBYTE)`; typed `POINT *cursorPoint` reads in
  `CButton::ProcessMessage`), rule 5 2 (`found_ship` goto/label in
  `STATUS::Execute` replaced by structured `for (i = 0;; ++i)` search-exit
  loop with identical reference branch layout and row 98.92%/same diff
  chunks), rule 7 1 (`src += 2`/`size -= 2` in `CLogBook::LoadFile` ->
  `STATUS_LOG_LINEBREAK_PAIR_LENGTH`), rule 8 3 (`CSGoods::m_scrollData[0x54]`
  -> `STATUS_GOODS_SCROLL_DATA_CAPACITY 84`; `CLogBook::Start`
  `m_lineCount + 0x14` -> `STATUS_LOG_LAST_PAGE_OFFSET`; `CLogBook::ListPages`
  `2 * width - 0x14` -> `STATUS_LOG_WRAP_MARGIN`).
- New constants (all decimal UPPER_SNAKE): `STATUS.h:57-59`
  `STATUS_LOG_LINEBREAK_PAIR_LENGTH 2`, `STATUS_LOG_WRAP_MARGIN 20`,
  `STATUS_LOG_LAST_PAGE_OFFSET 20`; `s_goods.h:9`
  `STATUS_GOODS_SCROLL_DATA_CAPACITY 84`.
- Documented exceptions remain in `docs/style-rules-audit.md` §8.5 with exact
  lines/evidence: reference callback/method parameter names
  `b`/`e`/`s`/`Temp`/`q`/`t` (28 `placeholder_name` + 32
  `single_letter_name`); required INI parse sink `ignored` (`i_create.cpp:12`,
  rule 2); virtual slot `UI_PANEL::v8` (`z_late.cpp:115`, rule 6);
  flexible-tail `STATUS_TAVERN_INFO m_entries[1]` (`STATUS.h:128`, rule 8).
- No new original-engine bug was identified by these style-only changes
  (existing #7/#15/#17 preserved); no source comments added; scanner/tests
  unchanged. STATUS headers (`STATUS.h`, `STATUS_data.h`, `s_chest.h`,
  `s_goods.h`, `s_ship.h`, `s_stuff.h`) are not included by external modules,
  so only STATUS was rebuilt.
- Verification: STATUS accepted+analysis rebuilt (`pwsh 7`) OK;
  `build_debug_vc6.py --target STATUS --skip-build` parity `.text 0x1b19a`
  bytes on both sides; `update_html.py STATUS --include-exact` regenerated
  `STATUS.html`, `STATUS_full.html`, `STATUS.json`, `STATUS_full.json` and
  `index.html`; all 210 canonical JSON reports semantically equal
  `baseline-style-audit` (0 row/matching/diff differences; only the
  `STATUS::Execute` residue source snippet updated; other 208 JSON files
  untouched); STATUS 229/229, overall 4632/4632, 99.361729% (STATUS
  Accuracy/Progress 99.965528% / 99.97%); STATUS `datacmp` 0 issues (`212`
  variables), `verexp` empty, `annotations_lint --strict` clean, pytest 177
  passed, `git diff --check` clean, EOL preserved; final scan
  `%TEMP%\opencode\style-audit-after-status.json` (`STATUS` candidate 63,
  total candidate 1061).

## R-016 develop cleanup (2027-01-02)

- `FONT::BlendSurfaces` pixel loop uses `BlendFontPixel2x2`. Covered by `test/behavior/test_font_blend.cpp` (STATUS). `STATUS` rebuilt clean.

## Original bug fixes in touched functions (2027-01-02)

- #7: `STATUS_PATH::GetPairScaled` scales the Y coordinate by `sy`; covered by `test/behavior/test_status_path.cpp`. `STATUS` rebuilt clean.
- #17: `STATUS_CreateScroll` parses four integers through `ParseFourCommaIntegers` (`COMMON_H/parse_int_list.h`), ignoring extra numbers without variadic UB; covered by `test/unit/test_helpers.cpp`. `STATUS` rebuilt clean.
- #61: `LoadCachedImage` stores `g_cacheNames` rows through `CopySurfacePath` (bounded to `UI_SURFACE_PATH_CAPACITY - 1` with NUL terminator); covered by `test/behavior/test_image_cache_status.cpp` and `test/behavior/test_image_cache_path.cpp`. `STATUS` rebuilt clean.

## Original bug fixes (2027-01-02)

- #46: `CSGoods` now initializes `m_sampleSpriteId` to -1 in the constructor and assigns `g_textureWhite` in `Init`, so `DrawTovars` no longer passes an uninitialized sprite handle to `GetSpriteRect`.
- #84: `STATUS_CreateLabel` initializes marker coordinates (and dx/dy/measure locals) to 0 and only calls `sscanf` when the corresponding `xMarker`/`yMarker` pointer is non-null, so marker-less or malformed layouts no longer pass NULL/uninitialized values.
- #85: All three layout position parsers use rect-center defaults (`centerX = rect->right / 2`, `centerY = rect->bottom / 2`), initialize parsed token values/coordinates to 0, and return deterministic 0 instead of truncated pointers (RANSACK) or stale values on the no-marker path.
- #86: `CSStuff::DrawOfficers` parses `dy_officer` through `ParseStatusIntOrDefault(..., 0)`, so missing/malformed values default deterministically to 0 instead of scaling an uninitialized `rowHeight`.
- #412: `STATUS::Init` now checks the `api` pointer and returns 0 before calling `api->GetLog()`/`DeleteFileA`, removing the NULL virtual call.
- #413: `STATUS` `IDF::Open` now normalizes `INVALID_HANDLE_VALUE` to 0, closes the file handle and clears offsets/keys on ReadFile/LoadIndex failure, bounds the filename copy to `MAX_PATH` with NUL termination, and `LoadIndex` frees `m_offsets` if key allocation fails.
- `CEdit::Layout` subtracts the removed glyph width; `WORLD_DATA` loaders zero records, bound arrays, parse fractional `firerange`/full `map_cell`, clear nation `filename` and zero goods params (#15/#62/#65/#313/#345).
