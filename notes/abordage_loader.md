# ABORDAGE_LOADER - first round record

Status: **IN PROGRESS** (2026-12-23). First pass done: **50/50** catalogued
body rows implemented and matched (`Implemented == function_count`);
`reccmp --nolib` reads Accuracy **98.89%**, Progress **98.89%**;
`datacmp` **148 variables / 0 issues**; `verexp` empty; all **3 vtables 100%**;
PE structural audit clean in the module range. Forty-seven function rows are
exact (`NormalizeAngle`, `CalcAngle`, `InitFace`, `Realize`, `ResolveIni`,
`FindMarker`, `ProcessMessage(unsigned char *)` and the helper/loader bodies
remain exact; `Execute` improved from 68.09% to **89.53%** in the 2026-12-23
pass). Three rows are open compiler codegen tie-breaks (Init instruction
scheduling, Execute frame-slot assignment and nonfade tail scheduling, and
ExtractToken lazy save/loop order), with every reference call, branch, field
offset, string, event and handler present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.89%**, Progress **98.89%**, Implemented **100.00% (50 / 50)** |
| exact rows | **47 / 50** function rows at 1.0 + **3 / 3** vtables at 100.00%; 3 open rows listed below |
| `reccmp-datacmp --all --verbose` | **148 variables, 0 issues** (all catalogued module globals/strings MATCH; literal-pool float/double constants except `g_zeroF`/`g_pi` are matched by value) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `ABORDAGE_LOADER` `0x1000a0c8`, `Entity` `0x1000a0ec`, `IDF` `0x1000a17c` |
| `.text` | ref **`0x8b3c`**, accepted/analysis **`0x8b22`** (-`0x1a`; analysis parity equal) |
| `.rdata` | ref **`0xa98`**, accepted **`0xa98`** (exact module constants/vtables layout; analysis shifts by debug-directory entry) |
| `.data` | ref virtual **`0x24ed8`**, accepted/analysis **`0x3738`**; module initialized strings/constants/globals block matches the reference byte-for-byte (`datacmp` 148/148), remaining size difference is CRT/library closure |
| `.reloc` | ref **`0xd16`**, ours **`0x8dc`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x13 vs ref x14) + RTM `VC98\LIB`, `/ML`; Rich **`LIB-DIFF`** (verified benign discarded-TU/library closure: ref-only `0x0c1c7b` product 12 build 7291 = `AliasObj60` weak-alias objects x3; count diffs `0x10000` 63/50, `0xa1fe8` 81/65, `0xb20ff` 14/13, `0x131f62` 7/5; see "Rich LIB-DIFF" below) |
| target row | `tools/recon/targets.json`: `libs` `[]`; cflags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (without `/Ow` accuracy drops to 86.78; default `/O2` drops to 87.70) |
| analysis parity | `.text 0x8b22 bytes on both sides` (`build_debug_vc6.py --target ABORDAGE_LOADER --skip-build`) |
| structure audit | module range `0x10001000..0x10003683`: **no** `code`, `unclassified`, `data` or padding spans inside the module code range (there are 0 spans below `0x10003683`); no strong structure-only start; all unexplained spans are CRT/library at/above `0x100037c0`. `blindspots`: `gap-unexplained: 1 (0 with non-padding bytes)`, 2 outside-IDA starts (0 strong: `0x1000497b`, `0x1000870f`), Ghidra 178 procedures / 177 same-start / 29 IDA-only / 0 Ghidra-only |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target ABORDAGE_LOADER`: **207** bodies,
**46 module**, **159 library**, **2 unknown**; export `0x10001000` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The catalogue has **50 FUNCTION**
markers, **121 LIBRARY** markers, **148 GLOBAL** markers, **1 STRING** marker
and **3 VTABLE** markers.

- All 46 inventory module bodies are marked (`module not markers` empty).
- The 2 `unknown` bodies are `0x10002070` (30 bytes, `IDF`
  scalar deleting destructor) and `0x10002140` (94 bytes, Ghidra-only;
  `IDF::Close` inside IDA's merged start). Both are
  catalogued `FUNCTION` with their PDB symbols and match 100.
- `0x100020a0` (`IDF::Open`) is hidden inside IDA's merged
  `0x10002090` body (IDA merged destructor + `Open`); the catalogue marks
  `0x10002090`, `0x100020a0` and `0x10002140` separately against our PDB
  symbols; `marker_audit` reports the interior starts as expected.
- `0x100032b0` (`nullsub_1`, 1 byte `ret`) is the empty
  `ABORDAGE_LOADER_PATH` destructor; the inventory heuristic puts it in
  `library`, but the module destructor calls it, so it is catalogued
  `FUNCTION` with `??1ABORDAGE_LOADER_PATH@@QAE@XZ` and matches 100.
- `0x10003683` is the CRT `_srand` body pulled by `srand` in
  `ABORDAGE_LOADER::Init`; inventory counts it as module, and it is
  catalogued `FUNCTION` with `SYMBOL _srand` (our CRT body) and matches 100.
- All matching reference CRT/library bodies (121, including
  `__DllMainCRTStartup@12`) are catalogued `LIBRARY`.

### Function map

| ref address | body | catalogue symbol | row |
|---|---|---|---:|
| 0x10001000 | export `CreateEntity` (`new ABORDAGE_LOADER`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001040 | Entity `Init` stub | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001050 | Entity `LoadState` stub | `?LoadState@Entity@@UAEKK@Z` | 100 |
| 0x10001060 | Entity `f5` stub | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001070 | Entity `CreateState` stub | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001080 | Entity scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100010a0 | `ABORDAGE_LOADER` scalar deleting destructor | `??_EABORDAGE_LOADER@@UAEPAXI@Z` | 100 |
| 0x100010c0 | `NormalizeAngle` (wrap to [0, 2pi)) | `NormalizeAngle` | 100 |
| 0x10001130 | `CalcAngle` (`atan` + quadrant normalization) | `CalcAngle` | 100 |
| 0x100011b0 | `InitFace` (fill 0x20-byte face) | `InitFace` | 100 |
| 0x100011f0 | `ABORDAGE_LOADER::~ABORDAGE_LOADER` | `??1ABORDAGE_LOADER@@UAE@XZ` | 100 |
| 0x10001230 | `ABORDAGE_LOADER::Init` (services, path, faces, nodes, loaders, event 2030) | `?Init@ABORDAGE_LOADER@@UAEKPAX@Z` | 99.67 |
| 0x10001670 | `ABORDAGE_LOADER::Execute` (tick/fade, node placement, travel interpolation) | `?Execute@ABORDAGE_LOADER@@UAEKK@Z` | 89.53 |
| 0x10001ab0 | `ABORDAGE_LOADER::Realize` (check v73, textures, fade end, events 3007/0x0e/2030) | `?Realize@ABORDAGE_LOADER@@UAEJKJ@Z` | 100 |
| 0x10001e10 | `ABORDAGE_LOADER::ProcessMessage` (0x0e boarding setup, 0x17 v77) | `?ProcessMessage@ABORDAGE_LOADER@@UAEKPAE@Z` | 100 |
| 0x10002010 | `ABORDAGE_LOADER::f5` stub | `?f5@ABORDAGE_LOADER@@UAEKKKK@Z` | 100 |
| 0x10002020 | `IDF` ctor | `??0IDF@@QAE@XZ` | 100 |
| 0x10002070 | `IDF` scalar deleting destructor | `??_GIDF@@UAEPAXI@Z` | 100 |
| 0x10002090 | `IDF` destructor body (merged start) | `??1IDF@@UAE@XZ` | 100 |
| 0x100020a0 | `IDF::Open` | `?Open@IDF@@UAEHPBD@Z` | 100 |
| 0x10002140 | `IDF::Close` | `?Close@IDF@@QAEXXZ` | 100 |
| 0x100021a0 | `IDF::LoadIndex` | `?LoadIndex@IDF@@QAEHXZ` | 100 |
| 0x10002270 | `IDF::ReadHeader` | `?ReadHeader@IDF@@QAEHXZ` | 100 |
| 0x100022b0 | `IDF::LoadRecord` (32-entry cache) | `?LoadRecord@IDF@@QAEHH@Z` | 100 |
| 0x10002490 | `IDF::FindField` | `?FindField@IDF@@QAEPBDHPBD@Z` | 100 |
| 0x10002500 | `ABORDAGE_LOADER_WORLD` ctor | `??0ABORDAGE_LOADER_WORLD@@QAE@XZ` | 100 |
| 0x10002540 | `SetString` (bounded copy helper) | `SetString` | 100 |
| 0x10002580 | `ABORDAGE_LOADER_WORLD` destructor (jmp to IDF dtor thunk) | `??1ABORDAGE_LOADER_WORLD@@QAE@XZ` | 100 |
| 0x10002590 | `ABORDAGE_LOADER_WORLD::LoadShips` | `?LoadShips@ABORDAGE_LOADER_WORLD@@QAEHXZ` | 100 |
| 0x10002940 | `ABORDAGE_LOADER_WORLD::LoadCannons` | `?LoadCannons@ABORDAGE_LOADER_WORLD@@QAEHXZ` | 100 |
| 0x10002ae0 | `ABORDAGE_LOADER_WORLD::LoadNations` | `?LoadNations@ABORDAGE_LOADER_WORLD@@QAEHXZ` | 100 |
| 0x10002bc0 | `ABORDAGE_LOADER_WORLD::LoadOfficers` | `?LoadOfficers@ABORDAGE_LOADER_WORLD@@QAEHXZ` | 100 |
| 0x10002d90 | `ABORDAGE_LOADER_WORLD::GetField` | `?GetField@ABORDAGE_LOADER_WORLD@@QAEPBDHPBD@Z` | 100 |
| 0x10002de0 | `ABORDAGE_LOADER_WORLD::LoadItems` | `?LoadItems@ABORDAGE_LOADER_WORLD@@QAEHXZ` | 100 |
| 0x10002eb0 | `ABORDAGE_LOADER_WORLD::LoadSkills` | `?LoadSkills@ABORDAGE_LOADER_WORLD@@QAEHXZ` | 100 |
| 0x10002fc0 | `ABORDAGE_LOADER_WORLD::LoadIslands` | `?LoadIslands@ABORDAGE_LOADER_WORLD@@QAEHXZ` | 100 |
| 0x10003100 | `ABORDAGE_LOADER_WORLD::LoadAll` | `?LoadAll@ABORDAGE_LOADER_WORLD@@QAEXXZ` | 100 |
| 0x10003190 | `FindMarker` (`#` marker / space scanner) | `FindMarker` | 100 |
| 0x10003250 | `ExtractToken` (`#key#` tokenizer) | `ExtractToken` | 55.10 |
| 0x100032b0 | empty `ABORDAGE_LOADER_PATH` destructor (`ret`) | `??1ABORDAGE_LOADER_PATH@@QAE@XZ` | 100 |
| 0x100032c0 | `ABORDAGE_LOADER_PATH` ctor (cwd + slash + dirs + interface.ini) | `??0ABORDAGE_LOADER_PATH@@QAE@PBD00@Z` | 100 |
| 0x100033a0 | `ABORDAGE_LOADER_PATH::GetIniString` | `?GetIniString@ABORDAGE_LOADER_PATH@@QAEKPBD0PAD@Z` | 100 |
| 0x100033d0 | `ABORDAGE_LOADER_PATH::ResolveIni` (`#key#` -> INI lookup) | `?ResolveIni@ABORDAGE_LOADER_PATH@@QAEXPAD@Z` | 100 |
| 0x10003500 | `InitNodes` (stores node API pointer) | `InitNodes` | 100 |
| 0x10003520 | `SetCurrentNode` | `SetCurrentNode` | 100 |
| 0x10003530 | `SetScale` | `SetScale` | 100 |
| 0x10003550 | `GetCursorPoint` | `GetCursorPoint` | 100 |
| 0x10003560 | `ReleaseNodes` | `ReleaseNodes` | 100 |
| 0x100035c0 | `AllocateNode` | `AllocateNode` | 100 |
| 0x10003683 | CRT `_srand` body called from `ABORDAGE_LOADER::Init` | `_srand` | 100 |

## Object and data layout

- Module source is split into 13 active translation units (`a_main.cpp`,
  `b_0_consts.cpp`, `b_0_norm.cpp`, `b_1_calc.cpp`, `b_2_init.cpp`,
  `b_3_execute.cpp`, `b_4_realize.cpp`, `b_5_message.cpp`, `b_idf.cpp`,
  `c_world.cpp`, `d_path.cpp`, `e_util.cpp`, plus the empty `b_const.cpp`
  placeholder) with `ABORDAGE_LOADER.h` holding the reconstructed layouts;
  the files are ordered so the per-TU literal pools concatenate into the
  reference `.rdata` order. Reference Rich has 14 module objects, ours 13
  (module count is not an acceptance criterion; the Rich difference is
  investigated below).
- `ABORDAGE_LOADER : Entity` is `0x34EE8` bytes: `+0x004 m_04, +0x008 m_08,
  +0x00c m_flags, +0x088 game-info pointer, +0x08c gameInfo1 (0xe4),
  +0x170 gameInfo2 (0xe4), +0x254 handle1, +0x258 handle2, +0x25c m_world`.
  The module header uses shared `COMMON_H` types: `ENGINE_CONFIG` for the
  game-info copies, `GAME_ENTITY_VIEW` for `entity1/2`, `PLAYER` for
  `shipData1/2` (`m_ship.m_hullMax`, `m_ship.m_crewCur`,
  `m_block.m_stats[6]`), `RECT` for `spriteRect`, and `CAMERA_NODE`
  (`COMMON_H/engine_views.h`) for camera nodes.
- `ABORDAGE_LOADER_WORLD` is `0x34C8C` bytes and non-polymorphic; it embeds
  `IDF m_idf` at `+0x000`, then `ships[64]` (+0x222c0),
  `shipCount`/`shipMaxClass`, `cannons[32]`, `nations[5]`, `islands[48]`,
  `officers[16]`, `items[128]`, `skills[32]`, `defaultField[0x40]`,
  `screenW/H`, entity pointers and the three `CVECTOR` position members
  `entity1Pos` (+0x3389C), `entity2Pos` (+0x338A8), `pos` (+0x338B4),
  `dx/dy/distance/stopDistance/
  travelDen`, `VAPI* api/extra`, `nodeApi`, services, `path`, `spriteRect`,
  `scaleX/Y`, `shipData1/2`, tick/shade fields, `faces[5]` (+0x34a70),
  `m_34B30..m_34B3C`, `state`, `texture`, `timer`, `screenWf`, `fov/baseFov`,
  `viewportBottom/Top`,
  `width3/height3`, `angleOffset`, `navigatorId/navigatorEvent`. Its
  destructor is a 5-byte jmp thunk to the IDF destructor, matching the
  reference vtable/dtor shape.
- `IDF` (`COMMON_H/idf_reader.h`) is `0x222C0` bytes: header (`+0x004
  m_header0, +0x008 m_recordCount, +0x00c m_header2, +0x010 m_fieldCount`),
  `32 x 0x84`-byte fields at `+0x014`, cache control `+0x1094`, 32-entry
  cache at `+0x1120`, `HANDLE m_hFile` +0x221a0, current position
  `m_currentRecord` +0x221a4, filename +0x221ac, tables `+0x222b0/+0x222b4`,
  last field index `m_lastFieldIndex` +0x222bc.
- `ABORDAGE_LOADER_PATH` is `0x700` bytes: `m_dir[0x100]`, `m_key[0x400]`,
  `m_ini[0x100]`, `m_language[0x100]`.
- `IDF` vtable has virtual destructor + `Open`; `WORLD` and
  `PATH` have no vtable. `TEXTURED_SPRITE_FACE` is 8 dwords (x,y,u,v,color,back,
  tw,th at +0x00..+0x1c); `CAMERA_NODE` (`COMMON_H/engine_views.h`) is the
  0x40-byte shared prefix of `ENGINE_CAMERA_RECORD`: +0x00 `m_flags`, +0x04
  `m_slot`, +0x08 `m_entityA`, +0x0c `m_entityB`, +0x10 `m_fov`, +0x14
  `unk_14`, +0x18 `m_vecA[3]` position, +0x24 `m_vecB[3]` angles, +0x30
  `m_rect[4]` viewport (top at +0x34, bottom at +0x3c).
- Only `g_zeroF` and `g_pi` remain shared `extern const` globals
  (`b_0_consts.cpp`), preserving the non-folded `g_zeroF - g_pi` operation in
  `CalcAngle`; each TU also declares the non-`g_zeroF`/`g_pi` float/double
  constants as literals in reference `.rdata` first-use-reverse order, so the
  accepted `.rdata` byte layout matches the reference exactly.
- Strings are laid out in reference `.data` order (duplicate `boarding`,
  `none`, `ll`, `s` strings preserved); dead/zero globals `g_dead3000a/b`,
  `g_extraHandle`, `g_iniDefault` and `g_default[28]` are included so all
  catalogued globals/strings match in `datacmp`; `g_zeroF`/`g_pi` remain
  catalogued globals while the other floating constants are compiler literal
  pool entries matched by value.
- Engine API slots used: v29 `+0x74` (screen size), v31 `+0x7c` (game info),
  v32 `+0x80` (set game info), v40 `+0xa0` (entity ptr), v42 `+0xa8` (find id),
  v45 `+0xb4` / v46 `+0xb8` (events), v50 `+0xc8` / v59 `+0xec` (services),
  v60 `+0xf0` (extra), v62 `+0xf8`, v71 `+0x11c` (node submit), v73
  `+0x124` (check state), v75 `+0x12c` (get render node), v77 `+0x134`
  (mode/music toggle), v06 `+0x18` (texture), v12 `+0x30` (face blit),
  v27 `+0x6c` (service flag). Events use `"s"`, `"sl"`, `"ll"`, 2030/3007/
  0x0e payloads and `exp_point_for_abordage` INI format resolution.

- `ProcessMessage(unsigned char *)` is exact: the entity positions are
  `CVECTOR` members written per-component (`entity1Pos.x/z`, `entity2Pos.x/z`),
  and `m_world.pos = m_world.entity2Pos` is a 12-byte struct copy (the
  reference `lea edx,[esi+0x33b10]` plus `edi` loads). The expression order
  `shipData1/2`, four position components, `pos` copy, `stopDistance`,
  `deltaX/Y`, `distance`, `CalcAngle`, angle selection matches the reference
  schedule; both switch arms `break` to the single final `return 1` so VC6
  keeps the lazy `push edi` after the `pData` guard and shares the epilogue.

## Rich LIB-DIFF (verified 2026-12-18)

`toolchain_fingerprint.py --target ABORDAGE_LOADER` returns `LIB-DIFF`, not
`MISMATCH`: both sides have the same compiler/linker products and builds
(`0x0a/8168` CRT C, `0x0b/8168` CRT C++, `0x0b/8447` module C++, `0x04/8447`
link, `0x0e/7299` MASM, `0x13/8034` LNK 5.12). The reference object set is a
strict superset of ours:

| Rich key | meaning | ref | ours | delta |
|---|---|---:|---:|---:|
| `0x10000` | product 1 (`Import0`, unmarked import objects) | 63 | 50 | +13 |
| `0xa1fe8` | product 10 build 8168 (C CRT objects) | 81 | 65 | +16 |
| `0xb20ff` | product 11 build 8447 (module C++ objects) | 14 | 13 | +1 |
| `0xc1c7b` | product 12 build 7291 (`AliasObj60`) | 3 | 0 | +3 |
| `0xe1c83` | product 14 build 7299 (MASM CRT objects) | 17 | 17 | 0 |
| `0x131f62` | product 19 build 8034 (LNK 5.12 library objects) | 7 | 5 | +2 |

Findings:

- `0x0c/7291` is **`AliasObj60`**, not LNK/MASM/an older LIBC object. In
  `OLDNAMES.LIB` and the static CRTs these are empty (`.text` size 0)
  weak-external alias objects mapping old names to the new CRT symbols (e.g.
  `strcmpi.obj` defines `_strcmpi` as a weak alias). The 3 reference entries
  are old-name alias references from discarded module COMDATs; an alias
  object adds no code, data, relocation or xref to the image, so the three
  names cannot be recovered from the DLL. No tcmap/`_mbs*` alias target
  object is present in the reference.
- The module imports are identical (48 functions: 47 KERNEL32 + 1 USER32), so
  the `0x10000` and `0x131f62` deltas are not import-table differences; they
  are import-library members pulled only by the extra CRT/logic objects.
- A `/VERBOSE` link of our accepted objects plus `/MAP` resolves 85 CRT
  members = the 65 C + 3 C++ + 17 MASM objects counted by our Rich entries.
  Matching every reference library body against `LIBC.LIB` COFF members and
  our `.text` shows the reference links **the same code-bearing CRT members**
  plus one extra: `LIBC:strchr.obj` (204 bytes at `0x100037c0..0x1000388c`,
  `_strchr` + `___from_strstr_to_strchr` + `found_bx`). It has no caller, no
  `jmp`/`call`/relocation/absolute-pointer reference anywhere in the
  reference image (the module's live CRT calls are only `??2`, `??3`,
  `__ftol`, `_srand`, `_sprintf`, `_free`, `_malloc`, `_sscanf`, `_strncat`
  and `__strcmpi`). It was pulled by an undefined `_strchr` in a module
  COMDAT that `/OPT:REF` discarded, and the non-COMDAT library member stayed
  (the same mechanism proven for `PLAYER` in `notes/player.md`).
- The extra C/LNK/import objects and the single extra module object add no
  dedicated code bytes to the final image. They are objects LINK processed
  for references from the original 14 translation units whose functions or
  COMDATs were eliminated; the reference `.data` virtual size (`0x24ed8`
  vs our `0x3738`) similarly carries unreferenced BSS/library-closure data
  while all 148 catalogued globals and strings match (`datacmp` 0 issues).
- Consequence for `.text`: ref `0x8b3c` vs ours `0x8b12` (`-0x2a` = 42 B);
  `strchr.obj` is included at `0x100037c0`, and the remaining 42 B are pull-order
  padding and alignment from the 14-vs-13 object reference order. No module body,
  call, branch, field access or string is missing: all 50 rows are
  implemented and the open row deficits are the compiler codegen tie-breaks
  listed below.

Closing the Rich verdict would mean reconstructing the exact undefined
symbols and dead BSS of 8 unobserved source units, a search over unobservable
discarded source (cf. `notes/player.md`); splitting our 13 TUs into 14 would
align only the `0xb20ff` count and the verdict would remain `LIB-DIFF`. The
difference is therefore recorded as benign linker/CRT-closure residue, not
module debt.

## Residues (compiler codegen, all statements present)

1. **`Init` 99.67**: one `InitFace` stack-argument push (`push ebp`)
   is scheduled one instruction earlier; every call, field store, node load
   and event matches.
2. **`Execute` 89.53**: solved the functional/codegen mismatches by using
   literal-pool constants, signed `fadeState`/`shadeLevel`, the single-return
   `if/else` fade/nonfade layout (which restores the reference lazy
   `ebx/edi` shrink-wrap and guard block layout), and an explicit start-Y
   local for the nonfade `entity1Y` reuse. The remaining diff is compiler
   frame-slot assignment for temporaries (reference `[esp+0x14]/0x18/0x1c`
   vs our rotated `[esp+0x10]/0x14/0x18` slots) plus a few nonfade tail
   register/scheduler choices; every call, branch, field store, x87 arithmetic
   operation, string, camera event and entity write is present. Source
   declaration/order variants do not change the slot selection.
3. **`ExtractToken` 55.10**: lazy callee-save placement (`ebp` pushed before
   the argument guards in ours, after them in reference), loop rotation/
   compare placement, and `ebx/ebp/edx` vs `ebp/edx` local roles; all three
   null guards, delimiter scan, NUL terminator and positive-remaining
   advance are present.
## Audit

`blindspots --module ABORDAGE_LOADER`: 206 reference procedures, 169
annotated at start, 0 interior-only, 0 documented-unannotated; `gap-unexplained:
1` (0 non-padding bytes); Ghidra 178 procedures / 177 same-start / 29 IDA-only
/ 0 Ghidra-only; 2 outside-IDA starts (`0x1000497b`, `0x1000870f`), **0
strong**.

`structure_audit --module ABORDAGE_LOADER`: 809 starts, 199 IDA starts
reached/confirmed, 0 strong structure-only starts, 2 outside-IDA weak starts;
no span in the module code range (`0x10001000..0x10003683`); all
unexplained/padding spans are CRT/library data or code at/above `0x100037c0`
(largest `0x100097a9` is CRT exception/unwind code; `0x10009b3c` is CRT
padding).

## Verification commands

```powershell
.\tools\recon\build.ps1 -Target ABORDAGE_LOADER
python tools\reccmp\build_debug_vc6.py --target ABORDAGE_LOADER --skip-build
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target ABORDAGE_LOADER --nolib `
    --json reports\reccmp\ABORDAGE_LOADER.json --html reports\reccmp\ABORDAGE_LOADER.html
.\.venv-reccmp\Scripts\python.exe tools\reccmp\update_html.py ABORDAGE_LOADER
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target ABORDAGE_LOADER --all --verbose
.\.venv-reccmp\Scripts\reccmp-verexp.exe --target ABORDAGE_LOADER
.\.venv-reccmp\Scripts\reccmp-vtable.exe --target ABORDAGE_LOADER
python tools\recon\ref_inventory.py --target ABORDAGE_LOADER --check-catalogue reccmp/annotations/ABORDAGE_LOADER.cpp
python tools\recon\blindspots.py --module ABORDAGE_LOADER
python tools\recon\structure_audit.py --module ABORDAGE_LOADER
```

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `_strchr` (`strchr.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0x8b12` accepted/analysis vs ref
`0x8b3c`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.

## Init queue recheck (2026-12-24)

REA IDA `0x10001230` (`sub_10001230`, 1078 bytes) confirms the earlier
functional identity and naming recheck: the body initializes the VAPI, core
interface, services, node API, watcher, sound service, loader path, screen
sizes, texture, four faces plus `memcpy` copy, sprite rect, node handles,
scale/current node, world data, cursor, viewport/fade/fov state, srand/ticks,
navigator id/event, config copies and tail state as documented above. The
canonical decorated symbol remains `?Init@ABORDAGE_LOADER@@UAEKPAX@Z`; no
reference ABORDAGE_LOADER DLL string contains `Init` or `api`.

A fresh VS6 SP3 build reports `ABORDAGE_LOADER::Init (0x10001230) is 100.00%*
similar to the original` (effective match; raw 99.67% with the single
reordered `InitFace` stack-argument push already recorded above), Accuracy
**98.89%**, Progress **98.89%**, Implemented **50 / 50**, datacmp 148
variables / 0 issues, vtables 3/3 100%, `verexp` empty, annotation lint
clean, `.text` parity `0x8b22` on both sides; `method_queue.py refresh` drops
the row from the queue.

