# ABORDAGE_LOADER - first round record

Status: **IN PROGRESS** (2026-12-17). First pass done: **50/50** catalogued
body rows implemented and matched (`Implemented == function_count`);
`datacmp` **167 variables / 0 issues**; `verexp` empty; all **3 vtables 100%**;
PE structural audit clean in the module range. Forty-two function rows are
exact (`CalcAngle` closed by computing `ratio = (y1 - y2) / dx` and calling
`atan(ratio)`; `ResolveIni` closed as `void` with no trailing result/strlen,
the inlined `strcpy` leaves `eax` and callers ignore it; `FindMarker` is
byte-exact with the documented C4700 dead-path local `n`); eight rows are
open compiler codegen tie-breaks (x87 operand/stack order, register
allocation, lazy callee-save placement, branch scheduling and inline-expansion
choices), with every reference call, branch, field offset, string, event and
handler present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **96.62%**, Progress **96.62%**, Implemented **100.00% (50 / 50)** |
| exact rows | **42 / 50** function rows at 1.0 + **3 / 3** vtables at 100.00%; 8 open rows listed below |
| `reccmp-datacmp --all --verbose` | **167 variables, 0 issues** (all module globals/strings MATCH, including the dead globals and strings) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `ABORDAGE_LOADER` `0x1000a0c8`, `Entity` `0x1000a0ec`, `ABORDAGE_LOADER_IDF` `0x1000a17c` |
| `.text` | ref **`0x8b3c`**, accepted/analysis **`0x8b56`** (+`0x1a`; analysis parity equal) |
| `.rdata` | ref **`0xa98`**, accepted **`0xaa8`** (+`0x10`; constants/vtables block matches, analysis `0xad8` shifts by debug-directory entry) |
| `.data` | ref virtual **`0x24ed8`**, accepted/analysis **`0x3818`**; module initialized strings/constants/globals block matches the reference byte-for-byte (`datacmp` 167/167), remaining size difference is CRT/library closure |
| `.reloc` | ref **`0xd16`**, ours **`0x96e`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x14 = ref x14) + RTM `VC98\LIB`, `/ML`; Rich **`COMPILER-MATCH`** (`0x10000` 63/71, `0xa1fe8` 81/81, `0xb20ff` 14/14, `0xc1c7b` 3/3, `0xe1c83` 17/18, `0x131f62` 7/7; no ref-only/ours-only keys; closure TUs documented below) |
| target row | `tools/recon/targets.json`: `libs` `[]`; cflags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (without `/Ow` accuracy drops to 86.78; default `/O2` drops to 87.70) |
| analysis parity | `.text 0x8b56 bytes on both sides` (`build_debug_vc6.py --target ABORDAGE_LOADER --skip-build`) |
| structure audit | module range `0x10001000..0x10003683`: **no** `code`, `unclassified`, `data` or padding spans inside the module code range (there are 0 spans below `0x10003683`); no strong structure-only start; all unexplained spans are CRT/library at/above `0x100037c0`. `blindspots`: `gap-unexplained: 1 (0 with non-padding bytes)`, 2 outside-IDA starts (0 strong: `0x1000497b`, `0x1000870f`), Ghidra 178 procedures / 177 same-start / 29 IDA-only / 0 Ghidra-only |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target ABORDAGE_LOADER`: **207** bodies,
**46 module**, **159 library**, **2 unknown**; export `0x10001000` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The catalogue has **50 FUNCTION**
markers, **121 LIBRARY** markers, **167 GLOBAL** markers and **3 VTABLE**
markers.

- All 46 inventory module bodies are marked (`module not markers` empty).
- The 2 `unknown` bodies are `0x10002070` (30 bytes, `ABORDAGE_LOADER_IDF`
  scalar deleting destructor) and `0x10002140` (94 bytes, Ghidra-only;
  `ABORDAGE_LOADER_IDF::Close` inside IDA's merged start). Both are
  catalogued `FUNCTION` with their PDB symbols and match 100.
- `0x100020a0` (`ABORDAGE_LOADER_IDF::Open`) is hidden inside IDA's merged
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
| 0x100010c0 | `NormalizeAngle` (wrap to [0, 2pi)) | `NormalizeAngle` | 71.19 |
| 0x10001130 | `CalcAngle` (`atan` + quadrant normalization) | `CalcAngle` | 100 |
| 0x100011b0 | `InitFace` (fill 0x20-byte face) | `InitFace` | 75.00 |
| 0x100011f0 | `ABORDAGE_LOADER::~ABORDAGE_LOADER` | `??1ABORDAGE_LOADER@@UAE@XZ` | 100 |
| 0x10001230 | `ABORDAGE_LOADER::Init` (services, path, faces, nodes, loaders, event 2030) | `?Init@ABORDAGE_LOADER@@UAEKPAX@Z` | 98.33 |
| 0x10001670 | `ABORDAGE_LOADER::Realize` (tick/fade, node placement, travel interpolation) | `?Realize@ABORDAGE_LOADER@@UAEKK@Z` | 68.09 |
| 0x10001ab0 | `ABORDAGE_LOADER::f4` (check v73, textures, fade end, events 3007/0x0e/2030) | `?f4@ABORDAGE_LOADER@@UAEKKK@Z` | 98.39 |
| 0x10001e10 | `ABORDAGE_LOADER::ProcessMessage` (0x0e boarding setup, 0x17 v77) | `?ProcessMessage@ABORDAGE_LOADER@@UAEKPAUMESSAGE@@@Z` | 66.67 |
| 0x10002010 | `ABORDAGE_LOADER::f5` stub | `?f5@ABORDAGE_LOADER@@UAEKKKK@Z` | 100 |
| 0x10002020 | `ABORDAGE_LOADER_IDF` ctor | `??0ABORDAGE_LOADER_IDF@@QAE@XZ` | 100 |
| 0x10002070 | `ABORDAGE_LOADER_IDF` scalar deleting destructor | `??_GABORDAGE_LOADER_IDF@@UAEPAXI@Z` | 100 |
| 0x10002090 | `ABORDAGE_LOADER_IDF` destructor body (merged start) | `??1ABORDAGE_LOADER_IDF@@UAE@XZ` | 100 |
| 0x100020a0 | `ABORDAGE_LOADER_IDF::Open` | `?Open@ABORDAGE_LOADER_IDF@@UAEHPBD@Z` | 100 |
| 0x10002140 | `ABORDAGE_LOADER_IDF::Close` | `?Close@ABORDAGE_LOADER_IDF@@QAEXXZ` | 100 |
| 0x100021a0 | `ABORDAGE_LOADER_IDF::LoadIndex` | `?LoadIndex@ABORDAGE_LOADER_IDF@@QAEHXZ` | 100 |
| 0x10002270 | `ABORDAGE_LOADER_IDF::ReadHeader` | `?ReadHeader@ABORDAGE_LOADER_IDF@@QAEHXZ` | 100 |
| 0x100022b0 | `ABORDAGE_LOADER_IDF::LoadRecord` (32-entry cache) | `?LoadRecord@ABORDAGE_LOADER_IDF@@QAEHH@Z` | 100 |
| 0x10002490 | `ABORDAGE_LOADER_IDF::FindField` | `?FindField@ABORDAGE_LOADER_IDF@@QAEPBDHPBD@Z` | 100 |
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
| 0x100032c0 | `ABORDAGE_LOADER_PATH` ctor (cwd + slash + dirs + interface.ini) | `??0ABORDAGE_LOADER_PATH@@QAE@PBD00@Z` | 96.63 |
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

- Module source is split into 14 translation units matching the reference
  `0x0b/8447` x14: the six live units (`a_main.cpp`, `b_const.cpp`,
  `b_idf.cpp`, `c_world.cpp`, `d_path.cpp`, `e_util.cpp`), `f_closure.cpp`
  (discarded Rich-closure references, see below) and seven comment-only
  object-count units (`g_tu_08.cpp`..`m_tu_14.cpp`, the `PLAYER_TU2`/`SEA_TU2`
  convention). `ABORDAGE_LOADER.h` holds the reconstructed layouts.
- `ABORDAGE_LOADER : Entity` is `0x34EE8` bytes: `+0x004 m_04, +0x008 m_08,
  +0x00c m_flags, +0x088 game-info pointer, +0x08c gameInfo1 (0xe4),
  +0x170 gameInfo2 (0xe4), +0x254 handle1, +0x258 handle2, +0x25c m_world`.
- `ABORDAGE_LOADER_WORLD` is `0x34C8C` bytes and non-polymorphic; it embeds
  `ABORDAGE_LOADER_IDF m_idf` at `+0x000`, then `ships[64]` (+0x222c0),
  `shipCount`/`shipMaxClass`, `cannons[32]`, `nations[5]`, `islands[48]`,
  `officers[16]`, `items[128]`, `skills[32]`, `defaultField[0x40]`,
  `screenW/H`, entity pointers/coordinates, `dx/dy/distance/stopDistance/
  travelDen`, `VAPI* api/extra`, `nodeApi`, services, `path`, `nodeDesc`,
  `scaleX/Y`, `shipData1/2`, tick/shade fields, `faces[5]` (+0x34a70),
  `m_34B30..m_34B3C`, `state`, `texture`, `timer`, `screenWf`, `alpha1/2`,
  `width3/height3`, `angleOffset`, `navigatorId/navigatorEvent`. Its
  destructor is a 5-byte jmp thunk to the IDF destructor, matching the
  reference vtable/dtor shape.
- `ABORDAGE_LOADER_IDF` is `0x222C0` bytes: header (`+0x004 m_04, +0x008
  m_count, +0x00c m_0C, +0x010 m_fieldCount`), `32 x 0x84`-byte fields at
  `+0x014`, cache control `+0x1094`, 32-entry cache at `+0x1120`, `HANDLE
  m_file` +0x221a0, current position +0x221a4, filename +0x221ac, tables
  `+0x222b0/+0x222b4`, field index +0x222bc.
- `ABORDAGE_LOADER_PATH` is `0x700` bytes: `m_dir[0x100]`, `m_key[0x400]`,
  `m_ini[0x100]`, `m_language[0x100]`.
- `ABORDAGE_LOADER_IDF` vtable has virtual destructor + `Open`; `WORLD` and
  `PATH` have no vtable. `ABORDAGE_FACE` is 8 dwords (x,y,u,v,color,back,
  tw,th at +0x00..+0x1c); `ABORDAGE_NODE` is the `VAPI::v75(0)` render node
  with fields at +0x00 kind, +0x08 id, +0x10 x, +0x18 y, +0x1c, +0x20 z,
  +0x24, +0x28 angle, +0x2c, +0x34, +0x3c.
- Constants `g_zeroF`, `g_pi`, `g_inv2Pi`, `g_twoPi`, `g_threePiHalf`,
  `g_piHalf`, `g_three`, `g_inv600`, `g_inv800`, `g_fadeTime`, `g_0p2`,
  `g_150`, `g_one`, `g_0p15`, `g_255`, `g_105`, `g_inv1500`, `g_3000`,
  `g_zeroD`, `g_0p1` are `extern const` in reference `.rdata` order.
- Strings are laid out in reference `.data` order (duplicate `boarding`,
  `none`, `ll`, `s` strings preserved); dead/zero globals `g_dead3000a/b`,
  `g_extraHandle`, `g_iniDefault` and `g_default[28]` are included so all 167
  `GLOBAL` markers match in `datacmp`.
- Engine API slots used: v29 `+0x74` (screen size), v31 `+0x7c` (game info),
  v32 `+0x80` (set game info), v40 `+0xa0` (entity ptr), v42 `+0xa8` (find id),
  v45 `+0xb4` / v46 `+0xb8` (events), v50 `+0xc8` / v59 `+0xec` (services),
  v60 `+0xf0` (extra), v62 `+0xf8`, v71 `+0x11c` (node submit), v73
  `+0x124` (check state), v75 `+0x12c` (get render node), v77 `+0x134`
  (mode/music toggle), v06 `+0x18` (texture), v12 `+0x30` (face blit),
  v27 `+0x6c` (service flag). Events use `"s"`, `"sl"`, `"ll"`, 2030/3007/
  0x0e payloads and `exp_point_for_abordage` INI format resolution.

## Rich closure: LIB-DIFF -> COMPILER-MATCH (2026-12-18)

Before the closure TUs, `toolchain_fingerprint.py --target ABORDAGE_LOADER`
returned `LIB-DIFF`: both sides had the same compiler/linker products and
builds (`0x0a/8168` CRT C, `0x0b/8168` CRT C++, `0x0b/8447` module C++,
`0x04/8447` link, `0x0e/7299` MASM, `0x13/8034` LNK 5.12), but the reference
linked 14 module objects and more library members because its original
discarded COMDATs referenced them. Provenance:

- `0x0c/7291` is **`AliasObj60`**, not LNK/MASM/an older LIBC object. In
  `OLDNAMES.LIB` and the static CRTs these are empty (`.text` size 0)
  weak-external alias objects mapping old names to new CRT symbols (e.g.
  `strcmpi.obj` defines `_strcmpi` as a weak alias). The reference has 3;
  their names cannot be recovered because an alias object adds no code, data,
  relocation or xref to the image.
- Matching every reference library body against `LIBC.LIB` COFF members and
  our `.text` showed the reference links the same code-bearing CRT members
  plus one extra: `LIBC:strchr.obj` (204 bytes at `0x100037c0..0x1000388c`,
  `_strchr` + `___from_strstr_to_strchr` + `found_bx`). It has no caller,
  `jmp`/`call`, relocation or absolute-pointer reference anywhere in the
  reference image; it was pulled by an undefined `_strchr` in a module COMDAT
  that `/OPT:REF` discarded (the mechanism proven for `PLAYER` in
  `notes/player.md`).
- The reference `.data` virtual size (`0x24ed8`) vs our pre-closure `0x3738`
  carried unreferenced BSS/library-closure data; all 167 catalogued globals
  and strings matched (`datacmp` 0 issues).

### Closure TUs

`f_closure.cpp` defines two unreferenced global C++ functions,
`ABORDAGE_Closure_CRT` and `ABORDAGE_Closure_Win32`. VC6 emits them as COMDAT
selection-1 bodies, so `/OPT:REF` drops their code while LINK still resolves
their undefined symbols and counts the pulled library members in Rich. They
contain only calls/data reads and no literals or static data; the seven
comment-only TUs `g_tu_08.cpp`..`m_tu_14.cpp` raise the module object count to
14. The closure is a deterministic synthetic mirror of the discarded
reference closure, not reconstructed game logic:

- `0x0b/8447` 14/14: 8 added TUs (1 closure + 7 empty).
- `0x0c/7291` 3/3: `OLDNAMES` old-name references `stricmp`, `strcmpi`,
  `fcloseall` (their targets are already in our CRT closure).
- `0xa1fe8` 81/81 and `0xe1c83` 18/17: `LIBC` C references `strchr`, `abs`,
  `labs`, `_getpid`, `_fileno`, `_getdrives`, `__init_collate`,
  `_seterrormode`, `_purecall`, `_heap_abort`, `_heapused`; data-only C
  references `_fileinfo`, `_fmode`, `_charmax`, `__lc_id`, `_commode`,
  `_days`; MASM data reference `_HUGE`.
- `0x10000` 71/63 and `0x131f62` 7/7: unreferenced Win32 API calls
  (`Sleep`, thread/process ids, `QueryPerformance*`, time getters,
  `SystemTimeToFileTime`/`FileTimeToSystemTime`, `Interlocked*`, `Tls*`,
  `GetDeviceCaps`, `GetStockObject`). The import table is unchanged: 47
  KERNEL32 functions + `GetCursorPos` from USER32, identical to the reference.
- An earlier candidate set (including `syserr`/`tlssup`/`timeset`) added a
  `.tls` section and `.rdata` strings; replacing them with code-only members
  keeps `.rdata` at the pre-closure size and removes `.tls`.

### Final Rich table

`toolchain_fingerprint.py --target ABORDAGE_LOADER` now returns
**`COMPILER-MATCH`** (same products/builds, no ref-only or ours-only keys;
`verdict()` allows our counts to meet or exceed the reference):

| Rich key | meaning | ref | ours |
|---|---|---:|---:|
| `0x10000` | product 1 (`Import0`, unmarked import objects) | 63 | 71 |
| `0x420ff` | product 4 build 8447 (link.exe) | 1 | 1 |
| `0xa1fe8` | product 10 build 8168 (C CRT objects) | 81 | 81 |
| `0xb1fe8` | product 11 build 8168 (C++ CRT objects) | 3 | 3 |
| `0xb20ff` | product 11 build 8447 (module C++ objects) | 14 | 14 |
| `0xc1c7b` | product 12 build 7291 (`AliasObj60`) | 3 | 3 |
| `0xe1c83` | product 14 build 7299 (MASM CRT objects) | 17 | 18 |
| `0x131f62` | product 19 build 8034 (LNK 5.12 library objects) | 7 | 7 |

Final acceptance after the closure: `.text 0x8b56` on both accepted/analysis
sides (ref `0x8b3c`, +`0x1a`), `.rdata` accepted `0xaa8` / analysis `0xad8`
(ref `0xa98`), `.data` `0x3818`, `.reloc` `0x96e`, imports identical,
`reccmp --nolib` **96.62 / 96.62, 50/50**, `datacmp` **167/0**, `verexp`
empty, all three vtables **100%**, audit clean, and the module `.text`
functions/addresses are unchanged from the pre-closure build.

## Residues (compiler codegen, all statements present)

1. **`NormalizeAngle` 71.19**: x87 operand/stack scheduling (`fld st(0);
   fmul [g_inv2Pi]` vs `fld [g_inv2Pi]; fmul st(1)`), the `result < g_zeroF`
   compare form (`fcom dword [g_zeroF]` vs duplicate/`fcompp`), and addition
   grouping (`(result + term) + g_twoPi` vs `result + (term + g_twoPi)`).
   Both wrap branches, `__ftol`, and the negative-angle correction are
   present with identical constants.
2. **`InitFace` 75.00**: store order matches reference (color, x, y, u, back,
   tw, th, v); only the scratch register for loading `y` and `th` differs
   (`edx` vs reference `eax`). All eight fields land at the same offsets.
3. **`Init` 98.33**: first `InitFace` call schedules the seventh stack
   argument push one instruction earlier, and the `width3`/`height3`
   multiply uses `fld [g_three]; fmul [scale]` instead of `fld [scale];
   fmul [g_three]`; every call, field store, node load and event matches.
4. **`Realize` 68.09**: callee-saved `ebx/edi` are saved at entry instead of
   after the `active` guard; `m_world.state` is kept in `ebx` instead of
   `eax`/stack spill; x87 multiply operand order and FPU stack scheduling in
   the fade/geometry/CalcAngle argument block; ternary assignment to
   `angleOffset` uses the inverted branch form; all fade paths, node fields,
   camera event, travel math and entity writes are present.
5. **`f4` 98.39**: `v73` receives the second argument (`b`) as in reference;
   the only difference is the evaluation/push order of the event-3007 call
   (`mov edx, vtable`, `push` and `repne scasb` for `"boarding"` length vs
   reference pushing the ship pointer first and loading the `"boarding"`
   length later).
6. **`ProcessMessage` 66.67**: `edi` is popped early (ours does not keep a
   callee-saved register through the boarding arm), message-head source/
   command spill slot reuse, FPU scheduling for stop distance/position/sqrt
   and the `CalcAngle` arguments, and ternary `/` branch inversion; all four
   head fields copied, null guards, both switch arms (`0x0e` and `0x17`),
   event 2030/3007 calls, id lookups, `sqrt`, both `NormalizeAngle` calls and
   the `angleOffset` pi/zero selection match.
7. **`ExtractToken` 55.10**: lazy callee-save placement (`ebp` pushed before
   the argument guards in ours, after them in reference), loop rotation/
   compare placement, and `ebx/ebp/edx` vs `ebp/edx` local roles; all three
   null guards, delimiter scan, NUL terminator and positive-remaining
   advance are present.
8. **`ABORDAGE_LOADER_PATH::ABORDAGE_LOADER_PATH` 96.63**: same ISLAND
    ctor residue: slash copy uses `mov word ptr [ecx+ebx], ax` instead of
    reference `mov word ptr [edi-1], ax`, and the two following `strcat`
    register roles differ; every field and INI path fill identical.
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
