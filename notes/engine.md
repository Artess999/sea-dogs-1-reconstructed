# ENGINE.exe - reconstruction record

Status: **IN PROGRESS** (functional first pass + review fixes complete; accuracy
closure pending). All callable reference module bodies have a recompiled
counterpart, all 15 reference vtables match at 100%, and remaining row
differences are compiler tie-breaks and implementation-detail residues.

## String globals and literals

- 166 returned-address error strings (108 `g_strDd*`, 56 `g_strD3d*`, 2
  `g_strEngineErrorMaxSprites*`) are inline literals in `g08_errors.cpp` /
  `g04_render.cpp` with `STRING` markers (all row metrics unchanged).
- The 17 `g_strIniKey*` table targets stay `GLOBAL`: converting them makes
  `g_iniKeyNames` pointer matching ambiguous against the duplicate key literals
  in `g01_server.cpp` and regresses `ENGINE_INI_NAME::Parse` 1.0 -> 0.9975.
- `g_strIniValueCore`, `g_strIniValueEnglish`, `g_strNone`, `g_strNoneAlt`
  stay `GLOBAL` (`strcpy` codegen: literals take the constant-length path;
  the duplicate `"none"` globals at distinct `.data` addresses also prove
  they were separate module arrays under `/Gf`).
- Reference `.rdata` trace/name strings converted by the previous cleanup
  are restored as 21 `const char[]` `GLOBAL` arrays: 18 file-local
  `static const char[]` in their single use TUs plus 3 dead `d_strings.cpp`
  globals (`g_strProcessorFeaturePresent`, `g_strKernel32ModuleName`,
  `g_strPositiveExponentZero`). The 5 `g02_server.cpp` trace strings
  (`g_strTraceServerHardwareRestart`, `g_strTraceServerRealize`,
  `g_strTraceServerRealizeCore`, `g_strTraceServerProcessSystemMessages`,
  `g_strTraceServerProcessMessages`) stay inline literals: restoring them
  changes the TU symbol table and regresses `SERVER::Realize_Layers`
  1.0 -> 0.9979.
- `g_strTraceServerRealizeLayers`, `g_strTraceExclusiveEntityExecute`,
  `g_strTraceServerExecuteLayers`, `g_strTraceSoundExecute`,
  `g_strStormEngineVersionFormat` and `g_strScreenshotTgaName` stay `GLOBAL`
  (two-use address identity / varargs schedule / indexed mutation).
- Current verification: `.text` parity `0x2fa4a`, 560 report rows (545/545
  implemented), Accuracy/Progress **99.023867%** (reported 99.02%), `datacmp`
  176 variables / 0 issues, 34 raw / 30 effective residue rows below 100
  (single remaining `SERVER::Realize_Layers` loop-exit reload tie is 0.997899
  effective, described in the Residues section).

## Toolchain and build configuration

- Target `ENGINE`, EXE, reference `ref/ENGINE.exe`, base `0x400000`, entry
  `0x427a3e` (`start`, CRT `WinMainCRTStartup`).
- `toolchain_fingerprint.py --target ENGINE`: reference module objects are
  RTM `0x0b/8168` (41 module TUs + 3 C++ CRT objects), so build with
  `SD1_TC=rtm`. Our build is RTM; remaining Rich differences are AliasObj,
  Cvtres/import/tool ids and closure counts (`LIB-DIFF`).
- Current `tools/recon/targets.json` ENGINE row:
  - `cflags`: `["/Ob2", "/GX", "/Ow"]`
  - `ldflags`: `["/INCLUDE:__CIsqrt"]` (pulls `LIBC.LIB sqrt.obj`)
  - `libs`: `["comctl32.lib", "ddraw.lib", "dsound.lib", "winmm.lib"]`
- Section layout and file size: `build.ps1` links the EXE with `/FIXED`
  (reference `Characteristics` `0x10f`, `RELOCS_STRIPPED`, no `.reloc` section);
  DLLs keep `/FIXED:NO`. `g_traceBuffer`/`g_traceLength` use ordered
  `.data$A`/`.data$B` subsections instead of a custom `.trcb` section, so the
  accepted image has the reference four-section layout (`.text`, `.rdata`,
  `.data`, `.rsrc`) and is **299008 bytes**, equal to `ref/ENGINE.exe`.
  `SizeOfImage` still differs (`0x5ba000` vs `0x5b7000`) because `.data`
  virtual size is `0x575e14` vs `0x572854`; that does not affect the file size.
- Shared engine object definitions are consolidated: `ENGINE_SERVER_TYPES.h`
  owns `SERVER`/`ENGINE_SERVER`/`ENGINE_IDF`/`ENGINE_API_OBJECT`/`ENGINE_BASE`/
  `ENGINE_CONFIG`, `LOG_BASE`/`LOG_OBJECT`, font/sprite/cache types, geometry
  records, `ENGINE_GEOM_*`, `ENGINE_3D_RENDERER` types, `GEOMETRY`/`GEOMETRY`, collision
  types, `ENGINE` and `ENGINE_TEXTURE_*` descriptors; `g01_api_base.h`
  owns the `IEngineApi`/`IRenderApi`/`ICoreApi`/`ISoundApi` interfaces;
  `g03_sound.h` owns `CSOUND`; `g09_layer.h` owns `ENGINE_ENTITY`/`LAYER`
  (including all chain methods `LAYER::Link`/`Unlink`/`Build_ChainList`/
  `FindRoot`/`Add_ChainNode`/`ExecuteChain`/`SetChainField`/`MoveInOrder`/
  `MoveToEdge`). Group headers include these definitions; a duplicate-class
  scan over `sd1_source/ENGINE/*.h` reports zero duplicates.
- Reference layout checks for the consolidated types:
  - `LOG_OBJECT` is 0x1008 bytes (`g_mciVideo` follows `g_log` at
    `0x9a2c68 + 0x1008 = 0x9a3c70`).
  - `FontTextureCache`/`ENGINE_DATA_TABLE` is 0x424 bytes; `Initialize`
    (`0x4084d0`) clears `+0x0c..+0x41f` and writes `+0x420` (`g_dataTable`
    at `0x7c8900`, ending at `0x7c8d20`).
  - `ENGINE` (single class covering the engine context and skin renderer
    views) ctor `0x41e240` calls `FontTextureCache::Initialize` at
    `+0x9c4b0` and writes vtable `0x431c90`; fields through `m_dataTable`
    (size 0x9c8d4) were offset-checked by a compiled probe (slots `+0x0c`,
    context textures `+0x90178`, device `+0x9c17c`, dimensions `+0x9c3f0`,
    gamma/value `+0x9c4ac`); `#pragma pack(push, 4)` keeps the 4-byte vfptr
    and clip-plane offsets despite the 8-byte clip doubles.
  - `GEOMETRY` ctor `0x40ec50`/`LoadFile` `0x40ecd0`: 0x1000 records of
    0x13c, header count/total at `+0/+4`, clear/free fields at `+0x2c/+0x30/
    +0x40`; `GeometryGroup` keeps a canonical `GAME_MATRIX m_matrix` at `+0x54..+0x93`
    (translation at `+0x84..+0x8c`, light fields `+0x10..+0x20` from `ENGINE_LIGHT_*`).
    `GeometryGroup::m_unk_04` stays `m_unk_04` (matches canonical
    `GeometryGroup::m_unk_04`; the submesh alternative is ambiguous).
  - `LAYER` offsets checked against `Init` `0x411d10` (`m_pIdf +8`, four API
    interfaces `+0x0c..+0x3b`), `AddCamera` `0x414900` (camera records
    `+0x205c`, stride 0x61; fov `+0x10`, rect `+0x30`, enabled `+0x4c`,
    param `+0x5d`), `AddEvent`/`RemoveEvent` `0x414500`/`0x414600` (events
    `+0x2d1c`, count `+0x3d1c`), and the constructor `0x411830`.
  - `ENGINE_FONT_MANAGER` ctor `0x40d590` zeros vertices `+0x404..+0x4c3`
    and writes vertex color fields `+0x40c/+0x410/+0x414/+0x418` stride 0x20;
    temp/glyph/clip rects are `+0x4c4/+0x4d4/+0x4e4`.
  - `ENGINE_ENTITY` (0x15C view) and `ENGINE_LAYER_NODE` mirror the canonical
    `GAME_ENTITY` prefix/tail names: `ENGINE_ENTITY_FIELDS` splits `+0x58..+0x83`
    into `pad_058/unk_7C/pad_080`; `ENGINE_ENTITY` uses `pad_0C4`,
    `m_unk_E8` + `pad_0EC` (`m_unk_E8` is written by `LAYER::CreateEntity`),
    `GAME_VECTOR m_angle`, `CVECTOR m_boundsA/m_boundsB/unk_128`, the
    `m_radius`/`m_syncState` union and `unk_138/unk_13C`;
    `ENGINE_LAYER_NODE_FIELDS` splits `+0x34..+0x43` into
    `m_linkId/pad_038/m_categoryFlags` and `+0x50..+0x83` into
    `m_owner/pad_054/unk_7C/pad_080`; `ENGINE_LAYER_NODE` uses `void *m_vtable`,
    `GAME_VECTOR m_angles`, `CVECTOR m_boundsA/m_boundsB/unk_128` and
    `unk_138/unk_13C`; `GeometryObject::m_id2/m_id3` map to
    `m_serviceId/m_linkId`. Removing the unused `g12_math.h` include from
    `g02_server.h` keeps the `SERVER::Realize_Layers` reload order aligned (the
    extra field symbols otherwise cross VC6's translation-unit type-info growth
    threshold and swap the `mov edi,[ebp-0x2c]` / `mov eax,[ebp-0x28]` reload
    order; the current report row is 0.997899 effective with that loop-exit
    swap, see the Residues section).
  - `ENGINE_API_OBJECT` (size 0x160) now uses the canonical `GAME_ENTITY`
    fields: `m_id`/`m_serviceId` at `+0x04`/`+0x08`, the shared prefix
    `unk_1C`/`m_refId`/`unk_24`/`m_level`/`pad_02C`/`m_linkId`/`pad_038`/
    `m_categoryFlags`/`pad_044`/`m_owner`/`pad_054`/`unk_7C`/`pad_080` at
    `+0x1C..+0x83`, `pad_0C4`/`unk_E4`/`pad_0E8` at `+0xC4..+0x103`, and
    `CVECTOR unk_128` at `+0x128..+0x133`. Moving the `SERVER_LIMITS`
    declaration next to its `SERVER::Realize_Layers` use preserves the
    reference inner-loop exit reload order (`mov edi,[ebp-0x2c]` before
    `mov eax,[ebp-0x28]`); all 560 ENGINE rows matched the then-current
    baseline. The current report still records `Realize_Layers` at 0.997899
    effective with the one-hunk loop-exit reload swap described in Residues;
    earlier 100% statements in these pass notes are historical.
  - Shared `COMMON_H` structural views keep intentional opaque fields where
    the reference has no field evidence:
    - `FONT_ENTRY` (`COMMON_H/font.h`) is an intentional union of
      `FONT_GLYPH wrap[5]` at `+0x00..+0x3B` and
      `{ byte pad_000[0x38]; int height; }`; the entry stride is `0xD0C`,
      glyphs 251..255 overlap the next entry's first `0x3C` bytes, and
      `height` at `+0x38` aliases the tail of `wrap[4]`.
    - `RENDER_NODE` (`COMMON_H/engine_views.h`) keeps `unk_00[0x08]` and
      `unk_18[0x0C]`: all consumers (FIRE1, CANNON, FORT_CANNON, Fakel2,
      Fakels_Group, FirePlace2, Make_Light, coordinator, land_sector) touch
      only `kind` at `+0x08`, `pos` at `+0x0C`, `color` at `+0x24`,
      `m_scale` at `+0x30` and `m_exponent` at `+0x34`; no reference access
      or canonical type defines the first 8 bytes or the `+0x18..+0x23` gap.
- `/OPT:ICF` + `/O2` default function-level COMDAT reproduces the reference's
  folded identical virtual/default stubs and yields **15/15 vtables at 100%**.
  `/Gy-` is not accepted by VC6 (`D4002 ignoring unknown option '/G-'`), and
  `/Od /Ox` without `/Gy` leaves the vtables partial; do not use those.
- Folded-stub matching in source:
  - `ENGINE_BASE::Notify0/0b/1/2/3/4/5` are inline `{ return 0; }` in both
    `ENGINE.h` and `g01_types.h`; out-of-line definitions were removed from
    `b_small_classes.cpp`.
  - `LOG_BASE::v01` is inline in `g01_types.h` / `g02_server.h`; the
    out-of-line definition was removed from `g01_server.cpp`.
  - Derived out-of-line `ENGINE_API_OBJECT::ProcessMessage(LPBYTE)` folds with
    `API_BASE_CON::UnknownStub15`.
- Shared folded-stub annotation markers name the actual PDB-selected symbols
  from the current build: `0x401090` (`?GetResourceNames@IEngineApi@@UAEJJPAPAD0@Z`),
  `0x401d80` (`?UnknownStub15@API_BASE_CON@@UAEKK@Z`), `0x410b70`
  (`_ENGINE_TraceLog`), `0x411980` (`?GetFont@IEngineApi@@UAEPAXK@Z`),
  `0x411990` (`?DrawFontText@IEngineApi@@UAEXKPAURECT_F@@PBDK@Z`), `0x4119a0`
  (`?SetFontClipRect@IEngineApi@@UAEXURECT_F@@K@Z`), `0x4119b0`
  (`?GetLog@IEngineApi@@UAEPAXXZ`), `0x4119c0`
  (`?MeasureText@IEngineApi@@UAEJJPBD@Z`), `0x4119d0`
  (`?GetSetTimeScale@IEngineApi@@UAEXMPAM@Z`), `0x4119e0`
  (`?LoadFont@IEngineApi@@UAEJPBD0@Z`), `0x4119f0`
  (`?ReleaseLoadedResource@IEngineApi@@UAEXPAX@Z`), `0x411a00`
  (`?DrawGlyphQuad@IEngineApi@@UAEJJPAME@Z`), `0x411a10`
  (`?CreateEntity@IEngineApi@@UAEJPBD0JJJJ@Z`), `0x411a20`
  (`?GetEntityCount@IEngineApi@@UAEJXZ`), `0x411a30`
  (`?LoadModule@IEngineApi@@UAEJPBD@Z`), `0x411a40`
  (`?Send_Command@IEngineApi@@UAAXJJJPADZZ`), `0x411a50`
  (`?SetWorldState@IEngineApi@@UAEXJJJ@Z`), `0x411a60`
  (`?SetCoreState@IEngineApi@@UAEJJJJJ@Z`), `0x411a70`
  (`?SetEvent@IEngineApi@@UAEJJJJJJ@Z`), `0x411c00`
  (`?DrawSpriteQuads@ICoreApi@@UAEXKKKKKK@Z`), `0x411c10`
  (`?GetMusicProgress@ISoundApi@@UAEMK@Z`). If build flags or object/COMDAT
  order change, remap to the new PDB `decorated_name` before measuring vtables.
- Source layout: existing `ENGINE.h`, `a_idf.cpp`, `b_small_classes.cpp`,
  `d_strings.cpp`, `ENGINE_strings.h`, plus reconstructed groups
  `g01_*`..`g12_*` and `g01_globals.cpp`; `g_view.h` holds typed inline view
  helpers for shared engine objects.
- Value/type conventions (verified 2026-12-28, ENGINE report row-identical to
  baseline):
  - `ENGINE_GDIFONT_GLYPH::m_textureHandle`, `FontTexturePage::m_textureHandle[4]`,
    and `FontTexturePage::m_currentTextureHandle` are signed `int` handles
    initialized/stored as `INVALID_TEXTURE`/`-1` or `CreateTexture` results;
    the reference constructor stores `-1`, `CreatePageTexture` tests the
    `CreateTexture` result signed (`jge`), and `BindTexture`/`BindTextureSlot`
    take `int`, so the compensating `(int)` casts are removed and all
    `FontTexturePage` rows remain 100%.
  - `ENGINE_GEOM_SUBMESH::m_vertexCount`, `ENGINE_GEOM_SUBHDR::m_vertexCount`,
    and `GeometryGroup::m_vertexCount` are signed `int`: the reference compares
    those fields directly with signed `jle`/`jge` in `GEOMETRY::LoadFile`,
    `GEOMETRY::LoadGeometry`, and the duplicate-submesh loop, and the
    compensating `(int)` casts in `g05_geom.cpp`/`g07_parse.cpp` are removed.
    `CollisionMesh::m_vertexCount` (pointer-offset arithmetic only) and
    `SHIP_MESH_RESULT::m_vertexCount` (signed test on the existing `int` local)
    stay `dword`.
  - `ENGINE_GEOM_SUBMESH::m_textureHandle` and the local
    `ENGINE_GEOM_SUBRECORD::m_textureIndex` in `g05_geom.cpp` are signed `int`
    engine texture handles, matching `ENGINE_FONT_DATA::m_textureHandle` and
    the local `int texTable[1024]` of `CreateTexture` results; the
    compensating `(dword)` casts in `g05_geom.cpp` are removed. The
    `ENGINE::m_textureHandles[0x400]` / `m_sprites` union stays `dword` as the
    raw pointer-width debug view, and `SERVER::m_cursorTexture` stays `dword`
    as the cursor value passed through `SetCursorValue`/`GetCursorValue`.

## Reference inventory and catalogue

- `ref_inventory.py --target ENGINE`: 1021 bodies / 0 module / 992 library /
  29 unknown because an EXE has no export root. By IDA layout the module
  range is `0x401000..0x4267df` with 944 IDA procedures; three hidden
  vtable-target bodies (`0x401810`, `0x4025b0`, `0x402710`) are added as real
  `FUNCTION` markers, giving **545 FUNCTION markers** (the canonical
  `function_count` is 545).
- `annotations/ENGINE.cpp` documents the 12 data/artifact rows (not
  `FUNCTION` markers): `0x401808`, `0x401814`, `0x402048`, `0x402360`,
  `0x402570`, `0x4026d8`, `0x402715`, `0x4083cc`, `0x40eb74`, `0x4135ac`,
  `0x41eac0`, `0x421bf0` (switch/index tables, alignment, tail fragments).
- **179 GLOBAL markers** cover the remaining module data and **327 STRING
  markers** cover the inline / remaining literals (395 LIBRARY markers cover
  the CRT/library bodies). The 26 former GLOBAL
  aliases inside `SERVER` (`0x7B4840`..`0x7C77A4`) are removed so references
  resolve as `g_server+offset`, matching the reconstructed field accesses.
  `g_clipScaleB` at `0x711f70` is the single storage written by
  `SetGlobal711F70`; `g_alphaRamp` owns `0x44d710` and points at `g_gammaRamp`.
  The input/movie/cheat globals at `0x9A3DD0..0x9A3DDC` and `g_typedBuffer`
  `0x7C9344`, the screen-save scratch `g_screenSaveBuffer` `0x4388B0` and
  `Engine_Trace` are actual standalone definitions/catalogue entries, not
  `g_server` field aliases, so they remain separate.
- **15 VTABLE markers**: `ENGINE_API_OBJECT`, `ENGINE_BASE`,
  `ENGINE_FONT_MANAGER`, `IDF`, `ENGINE_SOUND_API`, `ENGINE_CORE_API`,
  `ENGINE_2D_API`, `API_BASE_CON`, `IEngineApi`, `IRenderApi`, `ICoreApi`,
  `ISoundApi`, `ENGINE` (0x431C90), `SERVER_MOVIE_API` and
  `SERVER_MOVIE_API_BASE`.
- Coverage-gap evidence from `ref/rea/ida/ENGINE/coverage.json`: 17 gap rows
  start in padding, body-split tails, or switch/pointer tables; all 17 start
  addresses are documented in the catalogue. No unannotated game body remains.

## Source cleanup and functional review

- Style fixes applied:
  - Added `sd1_source/ENGINE/g_view.h` (`ViewAs<T>(void*)` and
    `ViewAddress<T>(unsigned long)`) and replaced shared-global C-style cast
    chains (`ENGINE`, `ENGINE_SERVER`, `ENGINE_3D_RENDERER`,
    `ENGINE_LIGHT_CACHE`, `GEOMETRY`, `ENGINE_INI_NAME`,
    `FontTextureCache`, `ENGINE_LIGHT_*`, `LAYER` list views) with typed views.
  - `g02_server.cpp` `ProcessMessages` reads a typed `MESSAGE *`
    (`message->head.id`) instead of a raw `dword *` cursor.
  - `g06_api2.cpp` `SaveScreenTga` uses a typed 18-byte `TgaFileHeader`
    layout instead of word-cast stores.
  - `g03_sound.cpp`: removed `goto nextLine` (state `endOfLine` + `break`),
    replaced the `AllocateStreamBuffer` `goto done`, and changed
    `ControlMusic` volume to `long` (removes `(long *)&volume`).
  - `g05_gdi.cpp`: render-state caches use `int` arrays and pass their
    addresses directly.
  - `g09_layer.cpp`: removed dead header locals in `ProcessMessages` and
    `TransferMessage`; `g09_layer.h` keeps `#pragma pack(push, 1)` only for
    the packed `ENGINE_CAMERA_RECORD` (byte `m_enabled` at `+0x5C`, unaligned
    float `m_param5D` at `+0x5D`), with an explanatory comment.
  - Replaced all unused-parameter `(void)param;` statements in the module
    with unnamed parameters in the function/method definitions (`g01_entry`,
    `g02_server`, `g03_texture`, `g03_util`, `g05_gdi`, `g06_api1`,
    `g06_api2`, `g06_api3`, `g06_layer`, `g09_layer`, `g11_skin`); no
    `(void)` cast remains in the ENGINE sources, headers or annotations.
  - Audited the module for `volatile`, inline asm, `#pragma optimize`, dummy
    variables and raw typed punning casts: none remain; only the documented
    pack pragma and the standard cleanup `goto` in `g09_layer.cpp` remain.
- Functional review fixes against reference asm:
  - `ENGINE_CORE_API::BindTextureSlot` now calls `ENGINE::BindTextureSlot`
    (`0x40B8B0`) instead of `ENGINE::BindTexture` (`0x4251F0`).
  - `SERVER::ProcessMessages` dispatches through `TransferMessage`
    (and thus the core module) instead of calling `ProcessSystemMessage`
    directly.
  - `GEOMETRY::LoadFile` now accounts the `+4` per-submesh pointer slot
    in `totalSize` (and `part->m_totalSize` / output allocation).
  - `ENGINE_RENDER_CACHE::AddColor` fixed the 16-bit packing shifts:
    green mask `0x3E0` main path packs 555 (`<<5` then `<<5`), green mask
    `0x7E0` main/fallback packs 565 (`<<5` then `<<6`), matching the
    reference (including the reference's `0x3E0` fallback `<<6` quirk, recorded
    as #409 in `docs/original-engine-bugs.md`).
  - `ENGINE_RENDER_CACHE::AddColor` (`0x40E3B0`) coverage raised from 65.90%
    to 67.53% matching by seeding `maxComponent` before `fallbackGreenScale`
    (the reference `fst`/`fcomp` x87 max chain) and storing the entry handle
    bytes directly (the reference end reload order). Remaining residue: VC6
    assigns the early `&m_currentHandle`, `caps` and zero live ranges to
    ebx/edi/ebp instead of ebp/ebx/edi, rotating the `bits`/loop-counter/scale
    stack slots (`esp+34..40`) and reversing the fallback `fld color; fmul
    scale` operand order; control flow, packing and all calls/writes match the
    reference.
  - `SERVER::AppendTrace` only appends text + newline (no `WriteTraceLog`);
    `SERVER::Execute` adds the explicit `WriteTraceLog` on the outer catch,
    has separate `catch (char *)` paths logging exception text through
    `g_logPointer->v01`, and matches the reference catch paths for
    exclusive entity, layers and sound.
  - `ENGINE_ERROR_STRING::Append` is now called through a typed
    `ENGINE_ERROR_STRING` view in Init/LoadResourceByName/SetErrorText/
    TransferMessage instead of duplicating the append logic.
  - `ENGINE::BindTexture` returns early on a cached stage match
    without reissuing `SetTexture`, and the low-detail path advances the file
    pointer/source pixels as in the reference.
  - `ENGINE_SERVER::SetWorldState` preserves the reference's invalid-handle
    return-value behavior.
  - `API_BASE_CON::GetService` returns the interface of the layer at
    `m_nLayerIndex` (reference `[ecx+4]`), not `m_layerPtrs[a]`; the wrong
    layer's core interface caused the new-game crash in
    `ENGINE_LIGHT_CACHE::RealizeNode`.
  - `LAYER::AllocSlot` places a new lower priority before the next used
    higher priority (`m_slots[nextUsed].m_first - 1`) and shifts the
    priority ranges as in the reference.
  - `LAYER::DeleteEntity` uses the priority's `m_last` boundary for both
    the current-priority and lower-priority removal paths, moving the last
    entity into the deleted slot and compacting ranges; this removes the
    holes that caused `invalid entity pointer` exceptions in
    `LAYER::ExecuteNormal` during new-game loading.
  - `ENGINE_ENTITY` now models the module entity slot 0 as a virtual
    destructor (the reference's scalar deleting destructor signature) instead
    of a `Destroy(dword)` method; layer/server cleanup calls use `delete` as
    the reference does. The old `delete` on the old view skipped the module's
    scalar deleting destructor and called ENGINE's CRT `free` on a
    module-allocated object, which raised an exception in every
    `LCORE::LoadMain` frame while destroying the menu core; the loading strip
    then stayed frozen at the top-left over the scene. `LAYER::Reset` is at
    98.72% (one `mov edx,[edi]` vtable load scheduled after the entity-slot
    clear instead of before it; identical instruction set and behaviour).
  - `g06_interfaces.h` `SERVER` layout now includes the missing
    `m_cursorTexture` dword before `m_cursorMode`, matching `g01_types.h`.
    The reference stores the active cursor texture handle at
    `SERVER+0x498C4` (initialized to -1 in the constructor, get/set through
    `SetCursorValue`/`GetCursorValue` and VAPI slots v76/v79; MAP passes
    `g_cursorTex[cursorIndex]`). Without this field, the `ENGINE_CORE_API` TU placed
    `m_cursorMode`/`m_cursorPos`/`m_cursorCenter` four bytes early, so
    `API_BASE_CON::GetCursorState` returned the wrong cursor center and `CAM_TWN`
    accumulated a constant mouse delta, spinning the town camera; the same
    shift broke the API TU's `m_unk_49A50` sound-enabled offset.
  - `GEOMETRY::TraceBsp` was missing the second edge test of the
    barycentric triangle check (`cross(point - v0, v2 - v0) . normal >= 0`).
    Without it rays passing through the extended plane of a BSP triangle
    registered false hits, producing an invisible collision wall in the
    open HighRock courtyard; the reference assembly has all three edge
    tests. Restoring the test matches the reference collision behaviour.
  - `LAYER` `g09_layer.cpp` exception handlers now match the reference: every
    `catch (char *errorText)` logs both strings and throws `0`, followed by a
    separate `catch (...)` that logs the trace string and rethrows. This fixes
    `_DeleteEntity`, `CreateEntity`, `Transfer_Message`, `ExecuteServerMessage`,
    `ProcessMessages` (also `throw` -> `throw 0`), `Execute`,
    `ExecuteExclusive`, `ExecuteNormal`, and `ProcessEvent` against the
    reference handler blocks (`0x412c60`, `0x4130f2`, `0x41337a`, `0x41351b`,
    `0x41365c`, `0x4137f7`, `0x4138d6`, `0x413ca0`, `0x414835`).
    `LAYER::Execute` stays 100%; the function name/parameter match the
    reference trace string `LAYER::Execute(DWORD DeltaTime)`.
  - `SERVER::Realize` (`0x420120`) exception handlers now match the reference
    (`0x4201c4`/`0x4201f8`): `catch (char *text)` logs both strings and throws
    `0`, followed by the existing `catch (...)` catch-all that logs
    `SERVER::Realize()` and rethrows. The row is 100%; the name matches the
    reference trace string `SERVER::Realize()`.
  - `LAYER::Reset` (`0x411e40`) now matches the reference exactly (100%):
    the reference loads the `m_baseApi` vtable before clearing the entity
    slot (`mov edx,[edi]` ahead of `mov [eax+ebx*4],0`). The VC6 scheduler
    keeps the store/load alias edge without `/Ow`; enabling `/Ow` on the
    ENGINE target removes it and produces the exact instruction order. The
    target flags and measured state below were refreshed for this build.
  - `EngineMatrixMultiply` (`0x426680`) now initializes its accumulator from
    the reference `g_f_zero` constant (`0x4312A0`) instead of a `0.0f`
    literal, matching the reference operand and reaching 100%.
  - `ENGINE_FONT_MANAGER::MeasureWord`/`MeasureText` (`0x40DD30`/`0x40DE30`)
    seed `total` from `g_f_zero`, and `GEOMETRY::ComputeAnimation`/`GetBounds`/
    `GetInstanceDistance` (`0x4102C0`/`0x410650`/`0x410A50`) return `g_f_zero`
    for their zero paths, matching the reference `fld dword ptr [g_f_zero]`.
    All three rows are 100%. `ComputeAnimation` uses a function-local
    `#pragma optimize("aw", off)` so VC6 emits the reference load/inc/store
    split for `g_animationUpdateCount` around the matrix math instead of a
    fused memory increment; `GetBounds` and `GetInstanceDistance` keep the
    normal `/Ow` model.
  - `GEOMETRY::AnimateInstance` (`0x410AC0`) now matches at 100%: the draw
    count is a ternary over `index` with the direct nested
    `m_records[index].m_frames[m_records[index].m_animIndex]->m_count`
    access, and the render loop has no extra outer `drawCount > 0` guard,
    reproducing the reference `or ebx,-1` else branch and register allocation
    (`this` in `edi`, `index` in `esi`).
  - `ENGINE::ReleaseSprite` (`0x40ACE0`) now matches the reference at
    100.00%: the code already matched the REA assembly (`0x40ACE0`), and the
    remaining diff was the reference compiler throw descriptor `__TI2PAD` at
    `0x432510`, now catalogued as `GLOBAL: ENGINE 0x00432510 void * _TI2PAD`.
    The shared descriptor also normalized the other `__TI2PAD` throw sites.
    The function name/signature `?ReleaseSprite@ENGINE@@QAEXH@Z` matches the
    reference symbol.
  - `ENGINE::BeginFrame` (`0x40A180`) now matches the reference: the
    render-state blit condition is `state != 3 || (m_flags & 2) != 0`
    (the previous `== 0` inverted the flag test), and `state` is left
    uninitialized before `GetRenderState` as in the reference. The
    `+0x090168/+0x09016C/+0x090170` fields in `ENGINE` were renamed from
    `m_surface0/1/2` to the semantic `m_primarySurface`/`m_renderSurface`/
    `m_zbufferSurface` matching `ENGINE`. The row is 100%.
  - `ENGINE_SOUND_API::PlayMusic` (`0x402F30`) now reads the loading-trace
    flag from the reference `SERVER::m_logLoading` field (`g_server+0x49A70`,
    `0x7C7798`) instead of the separate reconstructed `g_traceEnabled` global.
    The remaining users, `ENGINE_2D_API::CreateSprite` (`0x4011C0`) /
    `LoadSprite` (`0x401160`) and `CSOUND::LoadSound` (`0x422E80`), use the
    same field and the non-reference `g_traceEnabled` global was removed.
    PlayMusic is 100%; `?PlayMusic@ENGINE_SOUND_API@@UAEXPADPAX@Z` keeps the
    reference `char *name, void *loop` signature.
  - `ENGINE_2D_API::CreateSprite` (`0x4011C0`) and `LoadSprite` (`0x401160`)
    now match the reference at 100%: both reuse the incoming argument slot as
    `int id` (`lea edx/eax,[esp+8]`) without zeroing it. Removing the `int id = 0`
    initializer removes the extra `mov [esp+0x10],0`; the symbols
    `?CreateSprite@ENGINE_2D_API@@UAEJPAUtagRECT@@@Z` /
    `?LoadSprite@ENGINE_2D_API@@UAEJPBD@Z` and the trace strings confirm
    `CreateSprite`/`rect` and `LoadSprite`/`name` naming.
  - `CSOUND::ReadIniLine` (`0x424430`) now matches the reference at 100%: the
    inner scan is a `while (count < 256)` loop rather than `for (;;)` with an
    explicit `if (count >= 256) break`, reproducing the reference branch layout
    (`cmp edi,100h; jl loop; jmp exit`). The function name/arguments are not
    present in reference strings; the semantic names `stream`/`buffer` remain.
  - `ENGINE::GetFreeVideoMemory` (`0x424AB0`) now matches the reference at
    100%: REA shows only the `DDSCAPS2 caps` local is zeroed (`memset` plus
    `caps.dwCaps = DDSCAPS_TEXTURE`); the output parameters `total` and
    `freeMem` are left uninitialized before `GetAvailableVidMem`. Removing the
    two zero initializers drops the extra stores at `0x40843f/0x408443`.
    `GetFreeVideoMemory` is not present in reference strings; the semantic
    name and `m_ddraw` (`IDirectDraw4 *` at `+0x90164`) usage are consistent.
  - `ENGINE::ShutdownDirect3D` (`0x409EF0`) now matches the
    reference at 100%: the cleanup loop tests `m_modelFlags[i] & 1` with
    `jnz` taken to the `operator delete` block and the COM `Release` path as
    fallthrough, so the source condition is inverted (`& 1 == 0` for
    `Release`, else `operator delete`). The function name is not present in
    reference strings; the semantic name/signature and the `m_texSlots`,
    `m_modelPtrs`/`m_modelFlags`, and COM field offsets remain consistent.
  - `LAYER::LAYER` (`0x411830`) matches the reference at 100%: the
    `0x2CFC..0x2D1B` render/light state returned by `GetLayerData()` is
    modeled as `LAYER_DATA` (`m_alphaRamp`, `m_depthAlphaScale`,
    `m_lightScale`, `m_lightR/G/B`, `m_fogColor`), cleared with one
    `memset(&m_layerData, 0, sizeof(m_layerData))` after the scalar zero
    stores and initialized with `m_alphaRamp = (byte *)g_gammaRamp`, matching
    the reference `rep stosd` and pointer store. The class/constructor name
    matches the reference `LAYER::...` trace strings; field offsets verified.
  - `ENGINE_IDF::Open` (`0x4114B0`) now matches the reference at 100%: the
    `m_file == 0` and `ReadFile` failure paths use a shared cleanup label
    (`goto failure` at the end, `failure: return 0;`) while the
    `INVALID_HANDLE_VALUE` and `LoadIndex` failures stay inline, reproducing
    the reference `jz`/`jnz` block layout and shared `xor eax,eax` return block.
    The function name/parameter are not present in reference strings; the
    semantic `fileName`/`read` names and `m_file`/`m_unk_04` offsets remain.
  - `SERVER::PlayMovie` (`0x41E7A0`) now matches the reference at 100%:
    `g_soundStateFlags` was a separate reconstructed global aliasing the
    reference field at `g_server+0x4783C` (`0x7C5564`), which is
    `m_config.changeFlags` (`ENGINE_CONFIG+0x6C`). Replaced every use with
    `g_server.m_config.changeFlags` and removed the standalone global and its
    declarations; this also aligns the sound-volume pending flags with the
    config block read by `ChangeMode`/`CSOUND::Execute`.
  - `ENGINE_SERVER::LoadResourceByName` (`0x41FDF0`) now matches the reference
    at 100%: the nullable name check precedes the `try`, the type dispatch is
    `switch` with geometry first and texture as the `type == 2` fallthrough
    (`dec eax; jz geometry; dec eax; jnz default`), and `g_traceLength` is
    signed `int` so the buffer-length test emits `jle` as in the reference.
    The trace-buffer null branch expands the append body inline while the
    non-null overflow path calls `ENGINE_ERROR_STRING::Append`, matching the
    reference call/inline split. Changing `g_traceLength` to `int` raised the
    target from 78.94% to 79.12% (295 -> 305 exact rows).
  - `API_BASE_CON::SetChainField` (`0x402CE0`) now matches the reference at
    100%: the wrapper keeps the `m_nLayerIndex < 0` guard and forwards
    `(rootId, field, value, mode)` directly to
    `static_cast<ENGINE_LAYER *>(g_server.m_layerPtrs[m_nLayerIndex])->SetChainField(...)`,
    which evaluates the layer lookup between the argument pushes as in the
    reference (`mov ecx,[eax*4+g_layerList]` before the final push). The
    function/argument names are not present in reference strings; the semantic
    forwarding order matches the reference call setup.
  - `ENGINE::CreateSprite` (`0x40AB30`) now matches the reference at 100%:
    `g_server.NotifyExclusiveLayer()` is called after the free-slot scan and
    max-sprites check (the reference skips the notification when no slot is
    available), the `DDSURFACEDESC2` field stores follow the reference order
    (width, caps, height, pixel format), and the local `DDCOLORKEY` initializes
    only `dwColorSpaceLowValue` as in the reference at `0x40AC4C` (the high
    dword is left untouched by the original). The trace strings
    `Creating sprite: [%d x %d]` / `Creating sprite: error -> zero rect pointer`
    support the `CreateSprite`/`rect` naming; `outIndex` stays the semantic
    output-index name.
  - `SERVER::Execute` (`0x422240`) matched the reference at 100% at the time
    of this pass (later regressed when `SERVER::AppendTrace` was moved out of
    line; see the 2026-12-27 entry):
    `m_deltaTime` is scaled with the float expression
    `TruncToDword(m_deltaTime * m_timeScale)` (`fild qword; fmul dword`),
    stored and reused through a local `scaledDelta` for the exclusive entity;
    the exclusive-entity `try` wraps the null check so the reference try-level
    transitions match; the three nested `catch (char *)` blocks now `throw 0`
    as in the reference (`__TI1H`) while `catch (...)` rethrows; and the layer
    filter reads `g_server.m_layerPtrs[i]->m_shareMode` directly, matching the
    reference register setup. The name matches the reference trace string
    `SERVER::Execute()`.
  - `FontTexturePage::FontTexturePage` (`0x40C850`) now matches the reference
    at 100%: the constructor no longer clears the uninitialized `+0x3C` slot
    and initializes `+0x2A5C`, `+0x2A58`, `+0x24` only after the texture
    handle/buffer loop, in the reference order. Field roles were rechecked
    against the other FontTexturePage methods; `+0x24`/`+0x2A58`/`+0x2A5C`
    are constructor-only placeholders in this module while `m_maxTextureWidth`/
    `m_maxTextureHeight`/`m_maxTextureSize` are confirmed by `AttachDevice` and
    `Load`. The class/method names are not present in reference strings;
    semantic names remain.
  - `FontTexturePage::AttachDevice` (`0x40C8D0`) now matches the reference at
    100% (was 78.79%). REA (`0x40C8D0`..`0x40C9AE`, IDA/Ghidra pseudocode and
    assembly) confirms: store the device pointer in `m_device`, zero the glyph
    table (`0x2800`) and six vertices (`0xC0`), initialize the six
    `D3DFVF_XYZRHW | DIFFUSE | SPECULAR | TEX1` vertices (`z=0.999989986`,
    `rhw=0.5`, diffuse color, specular `0xFF000000`, `u=v=0`), then query
    `IDirect3DDevice3::GetCaps` with two zeroed `D3DDEVICEDESC` (size `0xFC`);
    on success copy `dwMaxTextureWidth`/`dwMaxTextureHeight` and store their
    minimum in `m_maxTextureSize`. The residue was a naming/type-model error,
    not a compiler scheduling tie-break: the source had a synthetic
    `ENGINE_RENDERER` vtable, `dword[0x3F]` descriptors and misnamed
    `m_surfaceWidth`/`m_surfaceHeight`/`m_a`/`m_b`/`m_rgb`/`m_alpha` fields.
    Restoring canonical `IDirect3DDevice3`, `IDirect3DDevice3::lpVtbl->GetCaps`,
    `D3DDEVICEDESC`, `DDSURFACEDESC2` and vertex field names, and ordering the
    six vertex stores as `rhw, z, u, v, specular, diffuse`, reproduces the
    reference exactly. Naming recheck: neither `FontTexturePage`/`AttachDevice`
    nor its `device` argument appears in reference strings; `SetDevice` and the
    callers now take/forward `IDirect3DDevice3 *` and the annotation symbols
    use `PAUIDirect3DDevice3`. No compiler-source residue remains.
  - `FontTexturePage::SetColor` (`0x40D4D0`) now matches the reference at 100%:
    the six vertex colour slots are written through a `dword *` cursor and
    the cursor is returned (`this+0x2928`). The reference reloads `m_color`
    each loop iteration, i.e. VC6 does not apply `/Ow` aliasing to this body;
    `g05_gdi.cpp` now brackets the includes and the first function definition
    with `#pragma optimize("w", off/on)` so VC6 honors the function pragma
    (it ignores optimize pragmas once a prior function has been emitted),
    leaving all other functions under `/Ow`. Mapping/return semantics were
    verified against REA `0x40D4D0`; class/method/parameter names have no
    reference string, so semantic names remain.
  - `DirectDrawErrorMessage` (`0x407D20`) now matches the reference at 100%:
    all 107 switch labels use the canonical `DDERR_*` names from `ddraw.h` in
    the reference's alphabetical case-body order (`DD_OK` last). The previous
    numeric-value order returned identical strings for all tested codes, but
    VC6 lays out the case blocks and jump-table targets in source order, so the
    layout differed. Mapping was verified by tracing the reference and our
    build over 1030 error codes (0 differences). The function/parameter names
    are not present in reference strings; semantic `DirectDrawErrorMessage` /
    `errorCode` remain.
  - `API_BASE_CON::UpdateCamera` (`0x402AE0`) now matches the reference at
    100%: the direct `g_server.m_layerPtrs[m_nLayerIndex]->UpdateCamera(...)`
    call keeps the layer lookup in `ecx` between the `desc` and `slot` pushes.
    The function/argument names are not in reference strings; the mangled
    `?UpdateCamera@API_BASE_CON@@UAEJJPBX@Z` confirms `long` and
    `const void *desc`, and the semantic `slot`/`desc` names remain.
  - `API_BASE_CON::MoveEntityToEdge` (`0x4021E0`) now matches the reference at
    100%: the direct `static_cast<ENGINE_LAYER *>(g_server.m_layerPtrs[m_nLayerIndex])->MoveToEdge(...)`
    call keeps the layer lookup in `ecx` between the `down` and `id` pushes;
    `ViewAs<ENGINE_LAYER>(layer)` had hoisted the load into `eax`. The
    function/argument names are not in reference strings; the mangled
    `?MoveEntityToEdge@API_BASE_CON@@UAEJJJ@Z` confirms the three `long`
    parameters and the semantic `id`/`down` names remain.
  - `API_BASE_CON::FindEntityByName` (`0x402160`) now matches the reference at
    100%: the direct `g_server.m_layerPtrs[m_nLayerIndex]->FindEntityByName(...)`
    call keeps the layer lookup in `ecx` between the `dataName` and
    `moduleName` pushes. The function/argument names are not in reference
    strings; the mangled symbol confirms the `const char *` parameters and the
    semantic `moduleName`/`dataName` names remain.
  - `API_BASE_CON::SetCameraVectors` (`0x402B10`) now matches the reference
    at 100%: the direct `g_server.m_layerPtrs[m_nLayerIndex]->SetCameraVectors(...)`
    call keeps the layer lookup in `ecx` after pushing `vecB`, `vecA`, `slot`.
    The function/argument names are not present in reference strings; the
    mangled symbol confirms the `void const *` `vecA`/`vecB` API types and the
    semantic `slot`/`vecA`/`vecB` names remain.
  - `API_BASE_CON::CreateEntityDefault` (`0x402050`) now matches the reference
    at 100%: the direct `g_server.m_layerPtrs[m_nLayerIndex]->CreateEntityDefault(...)`
    call keeps the layer lookup in `ecx` after the three argument pushes, as
    in the reference (the local `LAYER *layer` load hoisted it earlier). The
    function/argument names do not appear in reference strings (only
    `LAYER::CreateEntity(%s)` exists); semantic `name`/`type`/`initArg` names
    and the `m_nLayerIndex` `+4` guard remain.
  - `ENGINE_SERVER::Shutdown` (`0x41FC80`) now matches the reference at 100%:
    `m_coreIndexMap` is cleared by the explicit 1024-entry loop (reference
    `lea edi; mov ecx,0x400; or eax,-1; rep stosd` order), `m_messageSize`
    is cleared before the message-buffer free, `g_lightCache` is deleted
    through an empty `ENGINE_LIGHT_CACHE` destructor instead of the
    `EngineLogNoop` workaround, and module cleanup uses unsigned
    `SERVER_MODULE::refCount > 0` with direct indexed accesses. The function
    name is semantic (no reference string mentions `Shutdown`); the reference
    `cmp [edi],0; jbe` branch establishes the unsigned refcount type. Folded
    annotations `0x410B70` and `0x411C00` were remapped to the current
    PDB-selected names (`??1ENGINE_LIGHT_ITEM@@QAE@XZ`,
    `?DrawSpriteBlend@IRenderApi@@UAEXKKKKKK@Z`).
  - Error-class review batch (layer-call shape, exception handlers, cleanup
    and API signatures):
    - `API_BASE_CON::CreateEntity_By_LogicName` (`0x402020`) renamed from
      the obsolete-helper model to the canonical reference-string name
      `CreateEntity_By_LogicName` (`obsolete function call :
      CreateEntity_By_LogicName()`); it now forwards to
      `LAYER::CreateEntity_By_LogicName` (`0x414150`) with the three
      arguments. `LAYER::CreateEntity_By_LogicName` is the reference
      throw helper. The forwarding row is 100%; the `LAYER` row stays at
      60% as a reccmp strict-window artifact, not a code difference. The
      24-byte body (IDA/Ghidra size 24) and its 8-byte NOP alignment
      padding are byte-identical to the reference. Reccmp's reference
      parser continues past the non-terminator `call __CxxThrowException@8`
      into that padding, while our PDB `S_GPROC32` Cb is 0x18 and the
      recompiled side ends at the call; no source change can give the
      padding a counterpart without changing the code.
    - `ENGINE_CORE_API::GetInstanceDistance`/`ICoreApi::GetInstanceDistance`
      lost the nonexistent `float` second parameter (`ret 4`, not `ret 8`),
      both now 100%.
    - `ENGINE::GetSpriteRect` now takes `RECT *outRect` before `int index`
      (`?GetSpriteRect@ENGINE@@QAEPAUtagRECT@@PAU2@H@Z`); the
      `ENGINE_2D_API::GetSpriteRect` wrapper (`0x401330`) matches 100% and
      only calls `GetSpriteRect` when `out` is non-null.
    - API/server wrappers were changed from local `LAYER *layer` loads to
      direct `g_server.m_layerPtrs[m_nLayerIndex]->...` calls where the
      reference keeps the layer lookup in `ecx` after argument pushes
      (`DeleteEntity`, `GetEntity`, `FindEntityByServiceId`, `SetWatcher`,
      `SetEvent`, `SetControlledEntity`, camera methods, `LinkEntity`,
      `UnlinkEntity`, `ExecuteChain`/`BuildChainList`/`FindRoot`,
      `GetCameraSlotByIndex`/`GetCameraIndexBySlot` return `0` on invalid
      layer, `GetEntityByIndex` no longer checks `m_nLayerIndex`).
    - Exception-handler gaps closed: `SERVER::HardwareRestart`,
      `Realize_Core`, `Realize_Layers`, `ProcessSystemMessages`,
      `ProcessMessages`, `LAYER` message helpers and `Send_Message` now use
      `catch (char *errorText) { ...; throw 0; }` with a separate
      `catch (...) { log; throw; }`; `ENGINE::CreateTexture` (both
      overloads) and `GEOMETRY::LoadFile` are wrapped with the existing
      trace strings; the first `CreateTexture` parameter is the canonical
      `uni_name`.
    - Formatting/operation bodies were aligned (`Send_Command`,
      `Send_Message`, `Send_Event_For_Reply`, `DrawSpriteClipped`,
      `RealizeLightNode`); folded markers were remapped to the current PDB
      names (`0x401D80` `?UnknownStub15@API_BASE_CON@@UAEKK@Z`, `0x410B70`
      `??1ENGINE_LIGHT_ITEM@@QAE@XZ`, `0x4119F0`
      `?SetFontCacheClipRect@IEngineApi@@UAEXPBX@Z`, `0x411C00`
      `?DrawSpriteProjected@@YAXKKKKKM@Z`).
  - `CSOUND` now reads the sound/music enable flags and volumes from
    `g_server.m_config` (`soundOff`, `musicOff`, `soundVolume`, `musicVolume`,
    reference `0x7C5514..0x7C5520`), matching the config block written by the
    options module through `GetGameConfig()`. The separate zero-initialized
    globals made DirectSound use `-5000` instead of the configured level
    (`-999` for `SOUND_VOL 0.8`, `-1800` for `MUSIC_VOL 0.64`).
    `ENGINE_CONFIG` (shared `COMMON_H/engine_config.h`) fields carry the
    `engine.ini` names (`windowMode`, `windowWidth`, `windowHeight`, `bpp`,
    `ddrawDevice`, `antialiasMode`, `soundOnRaw`/`soundOff`/`musicOff`,
    `soundVolume`/`musicVolume`, `moduleName`, `changeFlags`, `gamma`,
    `language`, `textureDetail`, `systemMonitor`, `clearScreen`, `eaxSetting`,
    `languageMask`, `sleepTime`), and `ENGINE_INI_NAME::Parse/Save` take the same
    type; `ENGINE_SOUND_API::IsSoundEnabled`/`IsMusicEnabled` read the config
    flags (both rows now 100%).
- Low-row audit: `ENGINE::ClipPolygon` (helper factorization vs inlined
  plane clipping), `GEOMETRY::LoadGeometry`, `ENGINE_LIGHT_ITEM` ctor
  (all 0x74 bytes initialized with reference values), `DrawMesh`,
  `GeometryScaleVector`, `LAYER::AddEvent`/`UpdateCamera`, `MoveCoreZOrder`,
  `DrawText`, `BlendRawSprite`, `CollisionWorld::TestObject`,
  `TraceMeshTriangles`, `DrawSpriteQuads`, `GetLight`, `FreeData` and
  `CSOUND::InitMusic` (reference calls `ReleaseStreams`; our compiler inlines
  it) were checked for missing branches/calls/fields/arguments; no remaining
  behavioral omission found beyond the fixes above. Remaining low scores are
  compiler scheduling/register/factored-layout residues, not missing bodies.
- `ENGINE::ENGINE` (`0x41E240`) and `ENGINE::~ENGINE` (`0x41E280`) now match
  100%. The constructor was already behaviourally complete: the implicit
  `ENGINE_DATA_TABLE` member construction calls `FontTextureCache::Initialize`
  at `+0x9C4B0`. The missing piece was cataloguing the `ENGINE` vtable at
  `0x431C90`; its slot `+4` pointed directly at the reference body `0x4088D0`.
  Removed the extra `ENGINE::SetDisplayMode` wrapper and moved the body to
  `ENGINE::SetDisplayMode` (`?SetDisplayMode@ENGINE@@UAEPBDHHHHHPAUHWND__@@@Z`).
  The move exposed naming/type drift: `ENGINE` now uses the reference semantic
  fields `m_vidMemCaps10002000Free`/`m_vidMemCaps1000Free` and `m_is565` at
  `+0x9C370`; its primary/render/zbuffer surfaces are `IDirectDrawSurface4 *`
  (matching `IDirectDraw4::CreateSurface` and `IDirect3D3::CreateDevice`).
  The three folded-stub markers whose PDB-selected names changed with the
  rebuild were remapped (`0x401d80`, `0x410b70`, `0x411c10`).
- `ENGINE::SpriteLock` (`0x40B2C0`) now matches 100%. REA confirms the
  `id == -1` screen-lock branch leaves `DDSURFACEDESC2` uninitialized apart
  from `dwSize`; removing the extra `memset` also lets VC6 place that
  descriptor at `[ebp-0x114]` and the sprite descriptor at `[ebp-0x98]` as in
  the reference. The trace string `ENGINE::SpriteLock(long id)` confirms the
  canonical parameter type; the signature and annotation symbol now use
  `long id` (`?SpriteLock@ENGINE@@QAEPAXJ@Z`).
- `FontTextureCache::ReleaseAllPages` (`0x408540`) now matches 100%. The source
  called `page->~FontTexturePage()` before `delete page`, invoking the
  destructor twice; the reference emits only the destructor call from `delete`
  followed by `operator delete`. Removed the explicit call. The function name
  and `m_pages` are not present in reference strings; the semantic name and
  `?ReleaseAllPages@FontTextureCache@@QAEXXZ` symbol remain.
- `ENGINE::ReleaseSpriteDC` (`0x40C260`) now matches 100%. The reference loads
  `m_sprites[index]` even for the allowed `index == -1` sentinel and falls back
  to `m_renderSurface` only when that pointer is null; the source's extra
  `index >= 0` guard changed that behavior and is removed. The function name
  and parameters are not present in reference strings; the semantic names and
  `?ReleaseSpriteDC@ENGINE@@QAEHHPAUHDC__@@@Z` symbol remain.
- `CSOUND::InitDirectSound` (`0x422CA0`) now matches 100%. REA at `0x422D18`..
  `0x422E70` shows no zeroing of `DSCAPS` before `GetCaps`, explicit zero
  writes to `DSBUFFERDESC::dwBufferBytes`/`lpwfxFormat`, an uninitialized local
  `IDirectSoundBuffer *primary` written by `CreateSoundBuffer`, and volume
  conversion against the shared `g_f_one_1` (`0x4312DC`) global rather than a
  fresh literal. Matching the reference source shape/order (including the
  `WAVEFORMATEX` field write order) removes the frame-slot/density and
  scheduling residue. Function name/parameters are not present in reference
  strings; the semantic name and `?InitDirectSound@CSOUND@@QAEKPAUHWND__@@@Z`
  symbol remain.
- `ENGINE_3D_RENDERER::DrawClippedPolygon` (`0x41C170`) now matches 100% (was
  99.69%). REA at `0x41C170`..`0x41C5FC` confirms the full projection/clip/draw
  path; source-shape fixes restored the clip-coordinate accumulation order,
  `float invZ`, projection x/y multiplication order, `alphaIndex` int clamp,
  the `g_d_alphaRampScale`-based alpha scale, direct screen-vertex indexing and
  `m_polyCount > 3 && i >= 3` branch layout. The remaining insert-branch
  reload-order difference was also source shape rather than a scheduler
  tie-break: declaring one function-scope `int i` shared by both loops makes
  VC6 restore the spilled loop values in the reference `esi, edx, ecx` order
  instead of `edx, ecx, esi` for a second loop-local `int i`. Function
  name/parameters are not in reference strings; the semantic name and
  `?DrawClippedPolygon@ENGINE_3D_RENDERER@@QAEXHPBUENGINE_TL_VERTEX@@H@Z`
  symbol remain. Accuracy/Progress is **81.62%**, Implemented **541/541**,
  13/13 vtables 100%, `.text` parity `0x2af2a`.
- `ENGINE::SetProjection` (`0x40B580`) now matches 100% (was 84.44%). The
  reference computes in `float` with the shared `g_f_half` (`0x43130C`) and
  `g_f_one_1` (`0x4312DC`) globals plus the `1.5700001f` float literal
  (`0x431314`); the old source used `double` literals `0.5`/`1.5700001`,
  changing precision and x87 operand order. Splitting `halfFov`, `halfWidth`
  and `halfHeight` into compound multiplies and writing
  `(width * tanHalfFov) * g_f_half` reproduces the reference `fld arg;
  fmul g_f_half` schedule. The three projection fields use their existing
  semantic aliases (`m_tanHalfFov`, `m_planeScaleB`, `m_planeInvA`,
  `m_planeInvB`). Function name/parameters are not present in reference
  strings; the semantic name and `?SetProjection@ENGINE@@QAEXMMMMM@Z` symbol
  remain. Accuracy/Progress is **81.07%**, Implemented **541/541**, 13/13
  vtables 100%, `.text` parity `0x2af1a`.
- `LAYER::SetExclusiveEntity` (`0x414020`) now matches 100% (was 84.11%). REA
  at `0x414062`..`0x41413B` shows `mode != 0` outer branch with
  `mode > 0 && mode <= 2` valid path, `g_strNone` for invalid modes,
  `g_strNoneAlt` for zero, and the loaded entity stored to
  `m_exclusiveEntity` before the null check, then `m_exclusiveEntity->Init`
  and `m_active = 1`. Restructuring the branches and using the member for the
  post-create calls reproduces the reference `je`/`jle`/`jg` layout and
  register allocation. Function name/parameters are not present in reference
  strings; the semantic name and `?SetExclusiveEntity@LAYER@@QAEXHPBD@Z`
  symbol remain. Accuracy/Progress is **81.10%**, Implemented **541/541**,
  13/13 vtables 100%, `.text` parity `0x2af2a`.
- `WriteTraceLog` (`0x426410`) now matches 100% (was 83.48%). The reference
  passes `FILE_SHARE_WRITE` (`2`) to `CreateFileA`, not `FILE_SHARE_READ`, and
  computes `lstrlenA(buffer)` directly as the `WriteFile` argument; `written`
  is left uninitialized before the API writes it. Matching those details
  removes the extra zero store and restores the reference `lstrlenA`/`WriteFile`
  stack order. Function name/parameters are not present in reference strings;
  the semantic name and `?WriteTraceLog@@YAXPBDZZ` symbol remain.
  Accuracy/Progress is **81.13%**, Implemented **541/541**, 13/13 vtables 100%,
  `.text` parity `0x2af2a`.
- `ENGINE::SetGamma` (`0x40C790`) now matches 100% (was 83.17%). REA at
  `0x40C790`..`0x40C84D` uses `g_f_one_1` (`0x4312DC`) for both the `gamma`
  and `g_lastGamma` comparisons (the int is converted with `fild`/`fcomp`) and
  `g_d_one` (`0x4312D0`) for the reciprocal. The reference epilogue leaves EAX
  untouched on the unchanged-gamma path and after the ramp call, confirming
  `void SetGamma(float gamma)` rather than `int`; the header, definition and
  annotation symbol (`?SetGamma@ENGINE@@QAEXM@Z`) were corrected and the
  shared one-constants declared locally. Function name/parameters are not in
  reference strings; semantic names remain. Accuracy/Progress is **81.16%**,
  Implemented **541/541**, 13/13 vtables 100%, `.text` parity `0x2af2a`.
- `ENGINE_SERVER::ReleaseLoadedResource` (`0x41FFE0`) now matches 100% (was
  82.93%). The reference tests the flag bit directly with
  `test byte ptr [esi+0xC], 0x80`; replacing the `(signed char)flags < 0`
  cast with `flags & 0x80` removes the extra `mov al`/`test al` pair and
  restores the branch offset. Function name/parameters are not in reference
  strings; semantic names and `?ReleaseLoadedResource@ENGINE_SERVER@@QAEXPAX@Z`
  remain. Accuracy/Progress is **81.20%**, Implemented **541/541**, 13/13
  vtables 100%, `.text` parity `0x2af2a`.
- `ENGINE_SERVER::FindResourceHandle` (`0x421690`) now matches 100% (was
  82.72%). REA at `0x421690` shows the normalization order
  (`!argModule` fallthrough, `if (!argData) dataName = argModule; else ...`,
  then `moduleName`), a single loop-index variable reused for both searches,
  and the spill slot overlapping the second incoming argument (`[esp+0x18]`).
  Restructuring the source with one `i` for both loops and the `else`-branch
  `if (!argData)` order reproduces the reference register allocation and
  stack slot. The symbol `?FindResourceHandle@ENGINE_SERVER@@QAEHPBD0@Z`
  matches; neither function nor parameter names appear in reference strings,
  so semantic `argModule`/`argData` and `moduleName`/`dataName` names remain.
  Accuracy/Progress is **81.23%**, Implemented **541/541**, 13/13 vtables
  100%, `.text` parity `0x2af2a`.
- `ENGINE::CreateTexture(char const *)` (`0x424E90`) now matches 100% (was
  82.69%). REA confirms no header zeroing, uninitialized `bytesRead`, and the
  texture-detail flag stored in `g_server.m_config.textureDetail` (`+0x47868`,
  reference `0x7C5590`), not in the removed standalone
  `g_disableTextureScaling`; `UpdateTextureCache` uses the same config field
  and rises 59.12% -> 60.58%. Direct `m_textureEntries[empty]` indexing
  reproduces VC6's spilled base pointer at `[ebp-0x2C]` and the `0x228` frame.
  The canonical names `CreateTexture`, `uni_name` and `fname` are confirmed by
  reference strings `ENGINE::CreateTexture(char * uni_name)` and
  `ENGINE::CreateTexture(char *fname)`; the header declaration now also uses
  `uni_name`. Accuracy/Progress is **81.26%**, Implemented **541/541**,
  13/13 vtables 100%, `.text` parity `0x2af1a`.
- `CSOUND::PlayMusic` (`0x424550`) now matches 100% (was 82.61%). REA confirms
  the reference prologue zero-initializes the two `__int64` locals at entry and
  the music-entry scan reloads `m_musicCount` through a `for (;;)` loop that
  returns `1` on exhaustion; matching that source shape removed the duplicate
  count checks and register-allocation residue. Naming recheck: reference
  strings do not mention `PlayMusic` or its parameters (only
  `CSound.Execute(DeltaTime)` exists for `CSOUND::Execute`). The second
  argument is stored at `+0x49`, whose only other reader (`Execute` at
  `0x424071`) restarts the track from position 0 when playback reaches
  `m_musicLength`, and `ControlMusic(-1)` clears it; therefore the previous
  `fromStart` parameter and `m_musicPaused` field names were incorrect and
  were renamed to `loop` / `m_musicLoop` across `CSOUND` and `ISoundApi`
  (`?PlayMusic@CSOUND@@QAEHPBDD@Z`). Accuracy/Progress is **81.30%**,
  Implemented **541/541**, 13/13 vtables 100%, `.text` parity `0x2af1a`.
- `API_BASE_CON::Send_Command` (`0x402210`, 312 B) now matches 100% (was
  81.90%). REA (`0x402210`..`0x402347`) confirms the complete behaviour: pick
  the layer message buffer at `LAYER+0x3D4C` when `m_nLayerIndex >= 0`, else
  the server default message at `0x7B54AC`; store message/destination/source at
  `+4/+8/+0xC`; parse `fmt` (`B`/`b`, `W`/`w`, `L`/`l`, `S`/`s`, `F`/`f`) into
  `msg+0x10`, including the `S` length dword, source pointer and `memcpy`; write
  the total size at `+0`; then call `LAYER::AppendStream` or
  `ENGINE_SERVER::QueueMessage`. No branch/statement was missing. The residue
  was block layout: use the positive `m_nLayerIndex >= 0` guard for both
  dispatch branches, test `fmt && *fmt` and loop with `char *formatCursor = fmt; do {...}
  while (*formatCursor);`, emit `B, W, L, S, F` cases in reference source order, and in
  `S` store the length/advance `out` before reading `src` so VC6 keeps the
  reference block and instruction schedule. Naming recheck: the reference trace
  string `0x431240` names `API_BASE_CON::Send_Message(long _Message,long
  _Destination,long _Source,char *_Data_Format,...)` for `0x4023A0`; neither
  `Send_Command` nor its parameter names appear in reference strings. Its
  semantic names/order `message, destination, source, fmt` match the `+4/+8/
  +0xC` field stores, module slot `+0xB4` call sites and the
  `?Send_Command@API_BASE_CON@@UAAXJJJPADZZ` symbol, so they remain unchanged;
  the canonical `Send_Message` names are untouched. Accuracy/Progress is
  **81.33%**, Implemented **541/541**, 13/13 vtables 100%, `.text` parity
  `0x2af1a`.
- `ENGINE::UnlockSprite` (`0x40B470`) now matches 100% (was 81.69%). REA
  (`0x40B470`..`0x40B4DD`) confirms the existing implementation was already
  functionally identical: range/null checks return `index`; `index == -1`
  reads `m_lockedScreen`, unlocks `m_renderSurface` only when non-null, clears
  `m_lockedScreen`, and returns the unlock result; otherwise a sprite with
  `(m_spriteFlags[index] & 1) == 0` unlocks its surface, while a flagged
  sprite returns `index` unchanged. The residue was control-flow layout only
  (`if (result == 0) return result;` emitted an inline `xor eax,eax; ret 8`
  block instead of jumping to the shared epilogue). Changing the branch to
  the reference's positive `if (result != 0) { ...; return result; }` with the
  sprite path as `else if` restores the shared epilogue (`je`) exactly.
  Naming recheck: the only sprite lock/unlock trace string in the reference
  is `0x4312E8` `ENGINE::SpriteLock(long id)` (for `0x40B2C0`); no string
  names `UnlockSprite`. The canonical `API2D` name is `UnlockSprite` and the
  wrapper `ENGINE_2D_API::UnlockSprite(dword surface, void *spriteData)` matches
  100%; the internal `?UnlockSprite@ENGINE@@QAEHHH@Z` keeps the canonical
  name, `int index`, and an unnamed unused second `int` (all reference call
  sites pass the locked pixel pointer, but the reference body never reads it).
  The folded markers remapped after this rebuild are `0x410B70`
  (`?EngineLogNoop@@YAXPAXPBDZZ`) and `0x411C10`
  (`?GetMusicProgress@ISoundApi@@UAEMK@Z`). Accuracy/Progress is **81.36%**,
  Implemented **541/541**, 13/13 vtables 100%, `.text` parity `0x2af0a`.
- `LAYER::SelectNextEntity` (`0x412D90`) now matches 100% (was 81.69%). REA
  (`0x412D90`..`0x412DD6`) confirms the existing behaviour was already
  functionally identical: scan `m_currentSlot + 1 .. m_entityCount - 1` for the
  first non-null entity with `m_serviceId == m_currentServiceId`, store the
  found slot in `m_currentSlot`, and return its id (or `-1`). The reference
  overwrites the entity register with the loaded `m_serviceId` and reloads
  `m_entities[i]` for the return, so returning `m_entities[i]->m.m_id` instead
  of the retained local pointer reproduces the exact register allocation and
  reload. Naming recheck: neither `SelectNextEntity` nor any parameter (none)
  appears in reference strings; the canonical `API_BASE_CON::SelectNextEntity`
  name and the `m_currentSlot`/`m_currentServiceId` scan-state fields remain.
  Accuracy/Progress is **81.39%**, Implemented **541/541**, 13/13 vtables
  100%, `.text` parity `0x2af0a`.
- `SERVER::ProcessSystemMessages` (`0x420D80`) now matches 100% (was 81.56%).
  REA (`0x420D80`..`0x420EF9`) exposed a functional naming error in the core
  loop: the reference reads `[core+0xBD9C]` (`m_shareMode`, checked for 3/1),
  not `m_layerMode` (`+0x3D44`). The source now accesses `m_cores[k]` directly
  instead of keeping a `LAYER *core` local, which restores the reference
  register allocation (`ebx` outer index, `edi` inner index, reload of
  `m_cores[k]` for the `ProcessInput` call) and removes the extra 4-byte
  spill frame (`sub esp, 0xc`). Naming recheck: the reference trace string
  `SERVER::ProcessSystemMessages()` confirms the function name; the method
  has no parameters; `m_shareMode` is the canonical field at `+0xBD9C`.
  Accuracy/Progress is **81.42%**, Implemented **541/541**, 13/13 vtables
  100%, `.text` parity `0x2af0a`.
- `LAYER::ExecuteChain` (`0x415A30`) now matches 100% (was 80.90%). REA
  (`0x415A30`..`0x415AA6`) confirms the complete behaviour:
  `Build_ChainList(rootId)`, loop `i = 1 .. m_chainCount - 1`, send command
  `0x0C` to `m_baseApi` when `id == m_executingId1`, otherwise
  `_DeleteEntity(id, 1)`, then return 1. The residue was the redundant explicit
  `if (m_chainCount <= 1) return 1;` guard: with only the
  `for (int i = 1; i < m_chainCount; ++i)` loop VC6 emits the reference
  `mov ebx,1; cmp eax,ebx; jle` entry check and the two copied `return 1`
  epilogues; the extra guard added a `cmp eax,1; jg` shrink-wrapped return and
  a duplicated loop guard. Naming recheck: neither `ExecuteChain` nor its
  `rootId` parameter appears in reference strings; the adjacent string-confirmed
  chain methods are `LAYER::*`, and `ENGINE_LAYER` was a synthetic empty
  derived class. `ExecuteChain`/`SetChainField`/`MoveInOrder`/`MoveToEdge` were
  moved into `LAYER` (declarations in `g09_layer.h`, annotations updated, no
  call-site code changes). The four added member declarations shift one pair of
  independent stack reloads in `LAYER::_DeleteEntity` (`66.38% -> 66.17%`; same
  instruction set and behaviour, compiler tie-break).
- `ENGINE::LockScreen` (`0x40B4E0`) now matches 100% (was 80.00%). REA
  (`0x40B4E0`..`0x40B537`) confirms the reference only sets
  `desc.dwSize = sizeof(DDSURFACEDESC2)` (`0x7C`) and leaves the remaining
  `DDSURFACEDESC2` fields uninitialized before
  `m_renderSurface->Lock(0, &desc, 1, 0)`; removing the extra `memset` restores
  the exact 90-byte body. Naming recheck: reference strings mention neither
  `LockScreen` nor its parameter (only `ENGINE::SpriteLock(long id)` for
  `0x40B2C0`); the canonical `ENGINE::LockScreen` name and semantic `outPitch`
  output parameter (written from `desc.lPitch`) remain with signature
  `?LockScreen@ENGINE@@QAEPAXPAH@Z`. Accuracy/Progress is **81.49%**,
  Implemented **541/541**, 13/13 vtables 100%.
- `ENGINE::InitTextureCache` (`0x424AF0`) now matches 100% (was 78.38%).
  REA (`0x424AF0`..`0x424BE2`) confirms the complete behaviour and exposed
  source-shape differences rather than a compiler tie-break: the `DWORD`
  outputs `total`/`freeMem` are left uninitialized before
  `GetAvailableVidMem`, `m_lowDetail` is cleared before `m_frameCounter`,
  `m_textureTimeout` is assigned and then clamped in memory, and the reset
  loop uses direct `m_textureEntries[i]` indexing (the local `entry` pointer
  shifted VC6's induction base by 4 bytes). The reference returns no value
  (the only caller at `0x409229` ignores EAX and the reference epilogue emits
  no `strlen` recomputation; EAX merely retains the inlined `strcpy` length),
  so the declaration/definition return type is `void` and the annotation
  symbol is `?InitTextureCache@ENGINE@@QAEXXZ`. Naming recheck: no reference
  string names `InitTextureCache` (it has no parameters); the canonical name
  is retained. Accuracy/Progress is **81.57%**, Implemented **541/541**,
  13/13 vtables 100%.
- `ENGINE::SetDisplayMode` (`0x4088D0`) is now 94.05% (was 72.14%). REA
  (`0x4088D0`..`0x40945F`, IDA assembly/pseudocode) confirms the complete
  behaviour: initial device fields and projection (shared `g_f_one_1`/`g_f_half`
  globals, inline integer-to-float casts), COM/DirectDraw initialization,
  primary/render/z-buffer creation through one reused `DDSURFACEDESC2` and
  `DDSCAPS2`, three explicit Blt/Flip pairs plus common clear, D3D
  device/viewport setup with 32-bit `aspect`/`g_f_half`, filter/render-state
  setup, alpha ramp/clip scale, and gamma QueryInterface. Source-shape fixes
  restore the reference descriptor/caps reuse, `m_is565` branch, direct
  `m_vidMemCaps1000Free == 0` back-buffer branch, and repeated `fx` writes.
  Remaining residue is VC6 register allocation: ours keeps `&m_ddraw` in `esi`
  and spills `&m_primarySurface` (the reference keeps `&m_primarySurface` in
  `esi` and `&m_ddraw` in `edi`), which shifts the `caps`/spill slots and
  produces the register/temporary differences; plus the early flags/width
  argument register swap, the `fidiv` schedule in the viewport setup (same
  class as `ResetDirect3D`), the multiply operand order in `needed`, and the
  missing `mov ecx, ebx` before `SetClipScaleB` (reference passes ENGINE
  `this` in ECX, suggesting the callee was declared as a member). No missing
  branch, call, field or semantic difference remains. Naming recheck: no
  reference string names `SetDisplayMode` or its parameters; canonical
  `?SetDisplayMode@ENGINE@@UAEPBDHHHHHPAUHWND__@@@Z` and semantic names
  remain. Accuracy/Progress is **82.11%**, Implemented **541/541**, 13/13
  vtables 100%.
- `ENGINE::SetDisplayMode` (`0x4088D0`) is now **94.33%** (was 94.11%).
  Two source fixes: the filter fallback is `(dword)&m_gammaControl`
  (`+0x90174`, the gamma-control field at `0x4091D9`), not
  `(dword)&m_primarySurface` (`+0x90168`); and the initial field order
  `m_width = width; m_height = height; m_flags = flags; m_hwnd = hwnd;`
  reproduces the reference prologue register allocation/order (`edx=flags`,
  `eax=width`, `ecx=height`, `edx=hwnd`) and also aligns the `needed`
  multiply operand order (`m_height * m_width`). Remaining residue is VC6
  register allocation in the early COM setup: ours holds `&m_ddraw` in
  `esi` and spills `&m_primarySurface` to the stack (the reference keeps
  `&m_primarySurface` in `esi` and `&m_ddraw` in `edi`), which shifts the
  low stack-slot coloring (`esp+0x04`/`esp+0x08`/`esp+0x18`) and the later
  `filter`/`SetRenderState` register choice; plus the viewport `fidiv`
  schedule (same class as `ResetDirect3D`). No missing branch, call, field
  or semantic difference remains. Accuracy/Progress is **97.90%/97.54%**,
  Implemented **543/545** (ENGINE overall), 13/13 vtables 100%.
- `ENGINE::ResetDirect3D` (`0x409470`) is now 99.53% (was 77.07%).
  REA (`0x409470`..`0x409EF0`, IDA/Ghidra assembly) confirms the complete
  behaviour: release the six interfaces, update dimensions/projection with the
  shared `g_f_one_1`/`g_f_half` constants, recreate primary/render/z-buffer
  surfaces through one reused `DDSURFACEDESC2` and one reused `DDSCAPS2`,
  create the D3D device/viewport, configure render/texture states, and
  QueryInterface the gamma control. Source-shape fixes restore the three
  explicit Blt/Flip pairs, the `m_vidMemCaps1000Free == 0` branch with one
  `needed` computation, the `m_is565` branch, descriptor field order, and the
  single `desc`/`caps` reuse (the reference keeps the same stack slots for all
  surface descriptors and both capability probes). The viewport uses 32-bit
  `aspect` and `g_f_half`; field `m_unk_9C38C` was renamed to the canonical
  `m_projScale`. Naming recheck: no reference string mentions `ResetDirect3D`
  or its parameters; canonical `width`/`height` remain. Remaining residue is
  only VC6's unstable equal-density stack-slot ordering: the two 4-byte
  compiler temporaries (the `&m_primarySurface` spill at `0x2c` and the
  viewport width temporary at `0x30`) swap slots, affecting four memory
  operands; every instruction, register, operand and branch matches.
  Accuracy/Progress is **81.62%**, Implemented **541/541**, 13/13 vtables
  100%.
- `ENGINE::ReleaseLostTextures` (`0x425190`) now matches 100% (was 70.42%).
  REA at `0x425190`..`0x4251E9` shows the reference has no return-value
  materialization on any exit, so the canonical signature is
  `void ReleaseLostTextures()` (`?ReleaseLostTextures@ENGINE@@QAEXXZ`) and the
  sole caller ignores EAX. The reference clears the eight texture stages with
  a recognized loop (emitting `lea edi` before `or eax,-1`), and indexes
  `m_textureEntries[i]` directly so VC6 emits the texture-null store before
  loading the surface for release. Restoring those source shapes gives the
  89-byte body instruction-for-instruction. Naming recheck: no reference string
  mentions `ReleaseLostTextures`; the canonical name remains.
  Accuracy/Progress is **82.17%**, Implemented **541/541**, 13/13 vtables 100%.
- `ENGINE::ReleaseTextures` (`0x424BF0`) now matches 100% (was 74.16%). REA at
  `0x424BF0`..`0x424C4D` shows the reference does not retain the surface
  `Release` result: it overwrites the return value each iteration from the
  texture pointer (`mov eax, [ebx+4]`), calls `Release` when non-null, and
  leaves `0` when null, so the function returns the last texture release
  result. Writing the texture pointer into `result` before the conditional
  `Release` removes the extra `jmp`/`xor` pair. The local `texture` pointer
  anchors the induction base at the entry's `m_surface` field (`+0x124`),
  reproducing the reference 94-byte body exactly. Naming recheck: no reference
  string mentions `ReleaseTextures`; the canonical name and
  `?ReleaseTextures@ENGINE@@QAEHXZ` symbol remain. Accuracy/Progress is
  **81.75%**, Implemented **541/541**, 13/13 vtables 100%, `.text` parity
  `0x2af1a`.
- `ENGINE_SERVER::UnloadByName` (`0x421500`) now matches the reference
  function (`100.00%*`, raw 92.73%, was 73.33%): after `strcmp` matches the
  module name, `--m_modules[i].refCount` reaching zero calls `FreeLibrary`
  and decrements `m_loadedModules`, then returns instead of continuing the
  scan. The argument normalization (`argModule`/`argData` fallback), the
  `dataName`-guarded first loop, and the strcmp loop bodies match the reference
  instruction stream; the only residue is VC6's register tie (`dataName`
  `edx` vs `ebp`, data-loop index `ebp` vs `edx`), which reccmp marks
  effective. Naming recheck: no reference string mentions `UnloadByName` or
  its arguments; the canonical `?UnloadByName@ENGINE_SERVER@@QAEXPBD0@Z`
  symbol and semantic names remain. Accuracy/Progress is **81.80%**,
  Implemented **541/541**, 13/13 vtables 100%, `.text` parity `0x2af3a`.

## Measured state (current local build, `SD1_TC=rtm`, `/Ob2 /GX /Ow`, default ICF)

| Check | Result |
|---|---|
| `reccmp --nolib` | Accuracy **99.023867%**, Progress **99.023867%**, Implemented **100.00% (545 / 545)**, `function_count` 545 |
| function rows | 545 function rows: 34 raw / 30 effective below 100% (511 raw exact / 515 effective exact); all 15 vtables at 100%; total 560 report rows |
| vtables | **15 found, 15 at 100%** (`reccmp-vtable`: `Vtables found: 15. 100% match.`) |
| datacmp | **176 variables, 0 issues** |
| verexp | empty (no exports, exit 0) |
| `.text` parity | `.text 0x2fa4a bytes on both sides` (accepted == analysis) |
| annotations lint | clean (`--strict`, exit 0) |
| blindspots | 944 procedures, 932 annotated at start, 3 interior, 9 documented-unannotated, **blind 0**, **gap-unexplained 0 (0 non-padding)** |
| structure audit | `structure_only_strong` 0, `structure_only_weak` 0, 163 span classes; span classes padding 102B/21, data 3409B/71, code 1968B/12, unclassified 7317B/59; all module-range code/unclassified spans are documented below (no missing game body) |
| update_html | wrote `ENGINE.html`, `ENGINE_full.html`, refreshed `index.html` |

## Residues and open work

- **`0x409470` `ENGINE::ResetDirect3D` (99.53%)**: only the
  equal-density stack-slot tie between the `&m_primarySurface` spill and the
  viewport width temporary (`0x2c`/`0x30`) differs; all instructions,
  registers, operands and branches match. Compiler-source check: frame layout
  (`stack_frame_layout_pass`) runs before scheduling and late stack-temp
  forwarding, and `pack_stack_slots`/`sort_stack_slots_by_density` order locals
  by `refs * 1000 / size` once local bytes exceed `0x80`; all other slots sort
  by their distinct densities (`s10` 2750, `s14` 1000, `caps` 875, `gamma` 750,
  `vp` 295, `zpf` 250, `desc` 201, `pf` 187, `fx` 90, `clearFx` 30, `hwDesc` 19,
  `swDesc` 15), while the two 4-byte, 2-reference slots tie at density 500.
  `sort_stack_slots_by_density` is non-stable: an initial `[gamma, primary,
  width]` sorts to `[gamma, width, primary]` (ours), whereas the reference's
  `[gamma, primary, width]` requires the opposite initial order. Clean
  source-shape variants that keep the exact instruction stream (named/const
  aliases for the width and primary slot, viewport/descriptor/hwDesc
  field-order permutations, condition/cast/commutative rewrites, statement
  permutations, scoped `hr`, hoisted declarations, separate/reused struct locals,
  pointer aliases) either compile byte-identical or change the instruction
  stream, never swapping only the two slot operands. A 2026-12-22 recheck
  confirmed functional identity against the IDA/Ghidra dumps and verified that
  no reference string names `ResetDirect3D` or its parameters; `width`/`height`
  remain the canonical names. A 2026-12-26 compiler-source follow-up confirmed
  the refcounts from the stack-home operands (`gamma` 3: store, `filter`
  reference, final QueryInterface; `primary` 2: store, final QueryInterface;
  `width` 2: store, `fidiv`) and the tie dynamics (removing the `filter`
  `&m_gamma` reference moves gamma into the 500-density tie and the three slots
  settle to primary/width/gamma). Source probes with member/reference pointers,
  parameter/local renames, declarations, redundant reads/stores and `this`
  aliases either compile byte-identically with the same layout or change
  instructions; the remaining `0x2c`/`0x30` swap is the VC6
  `order_stack_object`/`sort_stack_slots_by_density` tie residue.
- **`0x415820` `LAYER::Add_ChainNode` (100.00%, was 67.39%)**: REA confirms
  the recursive chain append, the first-child lookup, the sibling walk with
  the `g_strInfinityCycleAlt2` cycle check, and both `catch` handlers. The
  source now uses the inline `IsValidNode` validation predicate (entity count,
  handle range, `m_handleMap` slot bounds, node non-null) and re-indexes the
  node with `m_nodes[m_handleMap[id]]` plus a caller null check; that source
  shape preserves the reference's two node-null tests (`test edx,edx; jz;
  mov eax,edx; test eax,eax; jz`) instead of folding them. The chain append
  stores `node->u.f.id` before loading `firstChild` and reloads `m_chainCount`
  after the store, matching the reference schedule. Naming recheck: reference
  string `g_strTraceLayerAddChainNode` is
  `"LAYER::Add_ChainNode(long root_id)"`, so the method and parameter names
  remain unchanged. Accuracy/Progress is **82.70%**, Implemented
  **541/541**, 13/13 vtables 100%, `.text` parity `0x2b01a`.
- **`0x415640` `LAYER::FindRoot` (74.19%, was 67.74%)**: REA confirms the
  parent walk, the post-increment `m_chain[m_chainCount++]` append, and the
  repeated `m_entityCount`/handle bounds/`m_handleMap`/node null lookup per
  step. The source now uses the inline `FindNodeInline` lookup helper and
  `m_chain[m_chainCount++]`; the int `ThrowInfo` at `0x432420` is catalogued as
  `_TI1H` so the `throw 0` handler resolves. Remaining residue is the lookup
  source shape (the reference preserves both the predicate's node-null check
  and the caller's redundant null check; the `Add_ChainNode` fix shows that a
  validation predicate plus re-indexing reproduces it) plus VC6 register
  swaps: the count/child-id registers differ, and the next-parent test is
  scheduled as `test esi` then `mov eax,esi` instead of `mov eax,esi` then
  `test eax`. Behaviour matches the REA pseudocode.
- **`0x414690` `LAYER::ProcessEvent` (100.00%, was 77.85%)**: REA at
  `0x414690` confirms the loop over `m_eventCount`, the field-index range
  check, the `event_code` 1/2 branches with `g_strLetterSAlt1/Alt2`, and both
  catch handlers. Source shape: `FindEntityInline` uses the validation
  predicate plus re-indexed assignment (`if (index >= 0 && index <
  m_entityCount && m_entities[index] != 0) entity = m_entities[m_handleMap[handle]];`),
  which reproduces the reference's double entity-null test and copy
  (`mov edx,[ecx+eax*4]; test edx; je; mov eax,edx; test eax; je`) and the
  reference loop-head register allocation (`event_code` in `eax`, event-entry
  base in `ecx` via `lea`, event-code load in `edx`). `LAYER::ExecuteNormal`
  assigns the helper result directly to `parent`, keeping its reference
  `edi`/`ebx` roles and 97.24%. Naming recheck: reference trace string
  `LAYER::ProcessEvent(long event_code,long event_data_size,int *event_data_PTR)`
  confirms the method and parameter names. No residue. Verification:
  `reccmp --nolib` ProcessEvent **100.00%**, ENGINE Accuracy/Progress
  **98.22%**, Implemented **545/545**, `datacmp --all --verbose` **502
  variables / 0 issues**.
- **Function accuracy 81.80%**: every body has a recompiled counterpart and
  no known missing statement/handler, but VC6 scheduling, register allocation,
  and factored helper layout differ on many rows. Lowest rows to revisit first
  (compiler/idiom closure only): `0x4191a0` `ENGINE::ClipPolygon` (4.04%),
  `0x40ecd0` `GEOMETRY::LoadFile` (4.06%), `0x4168a0` `ENGINE_LIGHT_ITEM` ctor
  (6.00%), `0x4251f0` `ENGINE::BindTexture` (6.31%), `0x403db0`
  `GEOMETRY::LoadGeometry` (8.25%), `0x41d5a0`
  `ENGINE_3D_RENDERER::DrawMesh` (10.65%), `0x413f80` `LAYER::UpdateCameras`
  (12.37%), `0x414500` `LAYER::AddEvent` (14.46%), `0x421ff0`
  `ENGINE_SERVER::MoveCoreZOrder` (14.58%), `0x40df20`
  `ENGINE_FONT_MANAGER::DrawText` (15.18%), `0x414cc0` `LAYER::UpdateCamera`
  (16.81%), `0x4066c0` `CollisionWorld::TestObject` (16.88%), `0x40b940`
  `ENGINE::BlendRawSprite` (17.96%), and factored helper layout.
- **Folded VTABLE symbols are build-order sensitive**: the annotation
  markers above must use the exact PDB-selected names. A rebuild after source
  or link-order changes should re-dump the PDB and re-check the folded
  markers (`0x410b70`, `0x411980`, `0x4119a0`, `0x4119b0`, `0x4119c0`,
  `0x4119e0`, `0x411a60`, `0x411c00`, `0x411c10`) plus the `0x401090` group
  before committing.
- **Structure audit documentation**: within the module range
  `0x401000..0x4267e0` the code/unclassified spans are all accounted for and
  none is a missing game body:
  - `0x40d650` (40 B, code) = annotated `ENGINE_FONT_MANAGER::~ENGINE_FONT_MANAGER`;
  - `0x40e230` (46 B) = annotated `ENGINE_RENDER_CACHE::~ENGINE_RENDER_CACHE`;
  - `0x40ec80` (66 B) = annotated `GEOMETRY::~GEOMETRY`;
  - `0x417f00` (21 B) = annotated `ENGINE_MCI_VIDEO::~ENGINE_MCI_VIDEO`;
  - `0x422c80` (17 B) = annotated `CSOUND::~CSOUND`;
  - `0x41656a` (2 B), `0x416e63` (2 B), `0x416e6e` (1 B), `0x41726a` (5 B),
    `0x41786c` (3 B) = IDA/walker split fragments inside adjacent annotated
    bodies;
  - `0x41e290` (1 B), `0x41e292` (1 B), `0x41e294` (6 B) = CRT static-init/
    atexit thunk bytes in the `0x41e220..` startup lump;
  - `0x41e518` (19 B) = alignment/tail between `CleanupTraceBuffer` and
    `SERVER::SERVER` in the same startup lump;
  - `0x41e760` (61 B) = `SERVER::~SERVER` (implemented in `g01_server.cpp`
    / PDB; IDA lumped it into `0x41e320..0x41e79d`).
  The remaining module-range spans are padding/data (switch tables, jump
  tables, alignment), and all spans above `0x4267e0` are CRT/library code or
  data. The structural walker reports `structure_only_strong` empty.
- **No CP1251/DMC constraint**: reference code/`.rdata` contains no Cyrillic;
  sources are ASCII/UTF-8.

## `sqrt.obj` and Cvtres500 resource closure restored (2026-12-20)

- `tools/recon/targets.json` adds `/INCLUDE:__CIsqrt` to the ENGINE
  `ldflags`, pulling `LIBC.LIB sqrt.obj` (`_sqrt`/`__CIsqrt`, 186 B `.text`).
  The reference calls `__CIsqrt` from `GEOMETRY::LoadGeometry`
  (`0x4043a3`, `0x404aef`); our `/O2 /GX` build inlines `fsqrt`, so the member
  had been absent. Missing code-member scan is now clean; imports unchanged;
  `reccmp --nolib` is 78.22% / 541-541 implemented, `datacmp` 503/0,
  all 12 vtables 100%, `verexp` empty; `.text` parity is `0x2b1da`
  accepted/analysis (reference `0x2f8ba`).
- `sd1_source/ENGINE/ENGINE.rc` + `ENGINE_resource_102.bin` restore the
  reference resource tree `BINARY/102/1049` (63 041 data bytes). The built
  `.rsrc` matches reference `vsize 0xf6b8` / `raw 0x10000`, resource tree
  and data; the only byte difference in the raw section is the DataRVA field
  (`0x5a7070` ref vs `0x5a6070` ours) caused by the remaining section-RVA
  layout residue, not resource content.
- Rich remaining `LIB-DIFF`: ours gets Cvtres500 `0x606c7` (installed
  `cvtres` build 1735) where the reference has `0x606b8` (build 1720; not in
  the local toolchain), plus `0xc1c7b` AliasObj and import/SDK tool ids
  (`0x0`/`0x1d227e`/`0x252233` vs ours `0x1923fa`) and CRT/TU counts
  (`0xa1fe8 96/94`, `0xb1fe8 44/52`, `0x10000 119/116`). No code-bearing
  library member, import or resource content is missing.


## `ENGINE_RENDER_CACHE` ctor closure (2026-12-23)

- `0x40e1d0` `ENGINE_RENDER_CACHE::ENGINE_RENDER_CACHE` now matches 100%.
  The reference stores only `m_loaded`, `m_pixelData`, `m_currentHandle` and
  `m_targetLayer`, zeroes the four color entries with `rep stosd` and sets
  their handles to -1 and `m_colorCount` to 0; it does **not** initialize
  `m_lineHeight` or `m_maxComponent`. Removing those two stores from
  `g05_bfont.cpp` also removes the extra `push ebx`/`xor ebx,ebx` prologue
  and matches the reference instruction-for-instruction.

- The renderer/server `m_frustum[4]` field and `g12_math.h` include use the
  original common `CVECTOR` (`COMMON_H/cvector.h`); the ENGINE API types
  `GeometryVec3`, `ENGINE_FLOAT3` and `ENGINE_VECTOR3F` are unchanged.

## `ENGINE_SERVER::ChangeMode` and `ENGINE::SetClipScaleB` (2026-12-23)

- `ENGINE_SERVER::ChangeMode` (`0x41EC00`) matches **100.00%**. REA confirms
  the direct-copy path is the trailing `if (directCopy)` arm (`newConfig` update
  first), the window fields store as `windowHeight`, `bpp = 16`,
  `windowWidth`, `windowMode` around the `ResetDirect3D` arguments, the
  clearScreen flag uses `m_flags |= 2` / `&= ~2u` with a single context/flags
  load, and the trace update works on a shared `g_traceBuffer`-derived buffer.
  The trace update keeps one shared `strcpy` after the fresh-allocation and
  existing-buffer paths: allocation failure and the `Clear`/`Append` path jump
  to `WriteTraceLog`, while the existing-buffer `g_traceLength > strlen(error)`
  case jumps to the shared copy. That shape reproduces the reference block
  layout, including the `mov edi, esi` hoisted before the buffer test and the
  fresh-success `jmp` over the compare block.
- `SetClipScaleB` (`0x418100`) is an `ENGINE` member, not a free `__stdcall`
  helper: every reference call site loads `ecx` with the `ENGINE` pointer
  (`this` in `SetDisplayMode`, `lpContext` in the server methods). Declaring
  and defining it as `ENGINE::SetClipScaleB` (symbol
  `?SetClipScaleB@ENGINE@@QAEKK@Z`) restores the missing `mov ecx, lpContext`
  at all callers; the row stays 100%.

## CSOUND::LoadConfig (2026-12-23)

- `CSOUND::LoadConfig` (`0x424110`) now matches 100.00% (was 66.53%). REA confirms
  the resource line parsing, `_atoi` variant-count conversion, and the two
  `CSOUND` passes over `msound.ini`/`mmusic.ini`. Naming recheck: neither
  `LoadConfig` nor its helpers appear in reference strings; `ReadIniLine`
  (`0x424430`) is a `CSOUND` member (`ecx == this` at both call sites) and the
  annotation now names `?ReadIniLine@CSOUND@@QAEHPAU_iobuf@@PAD@Z`; the CRT
  wrapper at `0x427347` is `_atoi` (not `_atol`), fixing the annotation symbol.
  The variant clone loop keeps the reference's `m_sounds[variant].m_buffers`
  clearing (the original target-index quirk), explicit 16-entry buffer-fill
  loops reproduce the converter's `rep stosd` schedule, and the outer `target`
  initializer reproduces the reference's `mov ecx, 0x10` register artifact.
- Accuracy/Progress is **82.76%** with Implemented **541/541**, 13/13 vtables
  100%, and `.text` parity unchanged.

## Folded-stub marker refresh (2026-12-23)

- The current PDB selects `??1ENGINE_LIGHT_ITEM@@QAE@XZ` for the 1-byte folded
  empty stub at `0x410b70` (reference `nullsub_1`) and
  `?Execute@ENGINE_API_OBJECT@@UAEKK@Z` for the folded stub at `0x401d80`.
  The catalogue markers name those PDB-selected symbols; `ENGINE_SERVER::Shutdown`
  (`0x41FC80`) and the other callers of the empty stub are at 100%. `reccmp --nolib`
  is **82.57% Accuracy / 82.57% Progress**, **541/541 implemented**, all 13
  vtables at 100%.

## LAYER::_DeleteEntity (2026-12-27)

- `LAYER::_DeleteEntity` (`0x412610`) now matches **100.00%** (was 99.80%).
  REA (`0x412610`..`0x412CB5`) confirms the behaviour is functionally identical;
  the reference trace string `_DeleteEntity(long Id,BOOL free_entity_memory)`
  confirms the method and parameter names. Evaluating `int type` before
  `int serviceId` (both loaded from the same `ENGINE_ENTITY`) aligns the
  post-`ProcessEvent` entity/field load schedule and `edi` serviceId spill,
  the `m_issued` `MoveEntitySlot` target-pointer register, the
  `type == m_currentPriority` slot-address temporary (`edx`), and the coupled
  `[ebp-0x18]` reload/`m_slots[type].m_last` store.
  The last residue was the order of two independent spill reloads after event
  removal (`mov ebx,[ebp-0x14]` for `slotIndex` and `mov edi,[ebp+8]` for `Id`):
  the reference reloads `slotIndex` then `Id`, while the previous source
  reloaded `Id` then `slotIndex`. Copying the handle argument into a local
  `entityId` after the `m_entityCount == 0` guard and using it for the rest of
  the body aligns VC6's live-range ordering while the compiler coalesces the
  copy to the same argument home; the emitted prologue, reloads and frame stay
  byte-identical to the reference, with no missing instruction, statement or
  exception handler.
- Accuracy/Progress is **98.02%** / **97.66%**, Implemented **543/545**,
  `.text` parity `0x2f59a`.

## LAYER::AppendStream (2026-12-23)

- `LAYER::AppendStream` (`0x413150`) now matches **100.00%** (was 65.67%).
  REA (`0x413150`..`0x4131BA`) confirms the existing behaviour was already
  functionally identical: reject `m_streamLength + length >= 0xFFFF`, copy
  `length` bytes into `m_streamBuffer + m_streamLength`, update
  `m_streamLength`, and return 1. The reference copies the 16-byte
  `ENGINE_STREAM_PACKET` header to a stack local before testing `m_size`; the
  local's first field stays in `ecx` while the other three are spilled, and
  the copy uses the original packet pointer as `memcpy` source. Defining
  `ENGINE_STREAM_PACKET` as the full 16-byte header (`m_size`, `m_message`,
  `m_destination`, `m_source`, matching `ENGINE_MESSAGE_BUFFER`'s first four
  fields) and copying it by value in `AppendStream` reproduces the reference
  frame (`0x10` bytes), `ebx` new-length register, pre-copy
  `m_streamLength` store, and `lea ebx,[edx+ecx]` operand order exactly.
  Naming recheck: reference strings do not mention `AppendStream` or its
  parameter; the canonical symbol `?AppendStream@LAYER@@QAEHPBUENGINE_STREAM_PACKET@@@Z`
  and parameter name `packet` remain.
- Accuracy/Progress is **82.90%**, Implemented **541/541**, 13/13 vtables
  100%, `.text` parity `0x2b06a`.

## CSOUND::GetMusicProgress (2026-12-23)

- `CSOUND::GetMusicProgress` (`0x4244A0`) now matches **100.00%** (was 65.25%).
  REA (`0x4244A0`..`0x424547`) confirms the complete behaviour: optionally copy
  `m_musicName` to `name`, return the shared `g_f_negOne` when
  `!m_musicActive`, query `IMediaSeeking::GetPositions` into an uninitialized
  `__int64 current`, return the shared `g_f_one_1` when `current >=
  m_musicLength`, otherwise return `(float)(100 * current / total) * 0.01f`.
  Restoring the shared float globals, removing the `current` zero initializer,
  casting the 64-bit quotient directly to `float` (qword `fild`) and writing
  the early `current >= total` return reproduces the reference registers,
  branch layout and instruction sequence exactly.
- Naming recheck: the mangled reference symbol
  `?GetMusicProgress@CSOUND@@QAEMPAD@Z` confirms the method, `float` return and
  `char *` parameter; the semantic `name` name remains.
- Accuracy/Progress is **82.96%**, Implemented **541/541**, 13/13 vtables
  100%, `.text` parity `0x2b05a`.

## LAYER::GetCamera (2026-12-23)

- `LAYER::GetCamera` (`0x414C80`) now matches **100.00%** (was 65.00%).
  REA confirms the reference body obtains the slot index through the same
  bounds checks as `GetCameraIndexBySlot` (`-1` on invalid count, slot or
  mapped index) and only computes `&m_cameras[index]` when the index is valid.
  Implementing the body as `int index = GetCameraIndexBySlot(slot); if (index
  < 0) return 0; return &m_cameras[index];` lets VC6 inline the helper and
  reproduce the reference branch layout (`jl` to the shared `xor eax,eax; ret
  4` block before the pointer computation) exactly.
- Naming recheck: reference strings do not mention `GetCamera` or its
  parameter; the mangled symbol `?GetCamera@LAYER@@QAEPAUENGINE_CAMERA_RECORD@@H@Z`
  and the semantic `slot` name remain.
- Accuracy/Progress is **83.03%**, Implemented **541/541**, 13/13 vtables
  100%.

## API_BASE_CON::Send_Message (2026-12-24)

- `API_BASE_CON::Send_Message` (`0x4023A0`) now matches **100.00%** (was
  63.76%). REA (`0x4023A0`..`0x402508`) confirms the complete behaviour:
  select the layer message buffer (`LAYER+0x3D4C`) when `m_nLayerIndex >= 0`,
  else the server default message (`g_server+0x37784`); store
  message/destination/source at `+4/+8/+0xC`; if `_Data_Format` is non-null,
  iterate its characters by index (not a pointer) and parse `B`/`b`,
  `W`/`w`, `L`/`l`, `S`/`s` and `F`/`f` into `msg+0x10` with the `S` length
  stored before copying, write the total size at `+0`; then call
  `LAYER::Transfer_Message` or `SERVER::Transfer_Message`. The source wraps
  the entire body in the `try`/`catch` block (so the SEH state is initialized
  at entry and the frame is `0x10`), uses the positive `m_nLayerIndex >= 0`
  guard for both layer dispatch branches and keeps the indexed formatting
  loop; this reproduces the reference registers (`edi` buffer, `edx`
  `va_list`, `esi` format reload/index), frame and branch layout exactly.
- Naming recheck: the reference trace string `0x431240` names
  `API_BASE_CON::Send_Message(long _Message,long _Destination,long _Source,char *_Data_Format,...)`
  for `0x4023A0`; canonical `Send_Message` and parameter names remain.
  Accuracy/Progress is **83.30%**, Implemented **541/541**, 13/13 vtables
  100%, `.text` parity `0x2b01a`.

## ENGINE_SERVER::ProcessSystemMessage (2026-12-24)

- `ENGINE_SERVER::ProcessSystemMessage` (`0x421A50`) now matches **100.00%**
  (was 63.70%). REA (`0x421A50`..`0x421BCD`) confirms the reference copies the
  full 16-byte `MESSAGE_HEAD` into stack locals (`sub esp,10h` and four dword
  copies), switches on `head.type`, and reloads `message->reserved` (+0x10)
  independently in each case. The source now uses `MESSAGE_HEAD head =
  message->head;` and reads `message->reserved` per case instead of one
  function-level `value` local, which restores the reference frame, register
  allocation and case block order. In case `0x2A`, using
  `dword reserved = message->reserved; if (!reserved) m_exclusiveLayerActive =
  reserved; else m_exclusiveLayerActive = 1;` reproduces the reference's
  `mov edx,[edx+0x10]; test edx,edx; jne` branch with the zero path storing
  `edx` (not an immediate) and the nonzero path storing 1.
- Naming recheck: no reference string mentions `ProcessSystemMessage` (the
  trace strings name `SERVER::ProcessSystemMessages*`); the mangled symbol
  `?ProcessSystemMessage@ENGINE_SERVER@@QAEPAXPAUMESSAGE@@@Z` confirms the
  class, method and `MESSAGE *` parameter, and existing field names
  (`m_exclusiveLayerActive`, `m_overrideDelta`, `m_eventCount`, `m_exitCode`,
  `m_messageAbort`) match the reference offsets.
- Accuracy/Progress is **83.36%**, Implemented **541/541**, 13/13 vtables
  100%, `.text` parity `0x2b06a`.

## ENGINE_FONT_MANAGER::WrapText (2026-12-26)

- `ENGINE_FONT_MANAGER::WrapText` (`0x40E0B0`) now matches **100.00%** (was
  96.51%). REA (`0x40E0B0`..`0x40E1C3`) confirms the complete behaviour:
  validate the font slot, initialize `lineOrigin` from `m_clipRect.left + 1.0f`,
  scan the NUL-terminated text with a `do`/`while (*text)` loop, measure each
  word with `MeasureWord`, wrap and record byte offsets in `m_lineStarts` when
  the measured word plus `lineX` reaches `m_clipRect.right`, and advance
  `lineX` by the glyph bounds width plus font spacing.
- Two source-shape details close the row. The reference's `0x4312DC` operand is
  the shared `1.0f` compiler literal (COMDAT-pooled by the linker), not a
  mutable/global object; converting ENGINE's synthetic `g_f_one_1` uses to
  `1.0f` literals and removing the synthetic GLOBAL marker makes VC6 emit
  `fld [esi+4E4]; fadd [1.0f]` in the reference order (an `extern const float`
  global instead canonicalized to `fld g_f_one_1; fadd [esi+4E4]`). Using the
  `text` parameter directly as the cursor (no local `p`) and declaring
  `charIndex` outside the `if (*text)` guard restores the reference register
  allocation (`ebx` font index, `ebp` line count) and places
  `mov [esp+0x20],ebp` before the loop test.
- Naming recheck: the canonical mangled symbol
  `?WrapText@ENGINE_FONT_MANAGER@@QAEHHPAPAXPBD@Z` confirms the method,
  `int` return, `int` font slot, `void **` line starts and `const char *`
  text; no reference string mentions `WrapText` or its parameters.
- Verification: `reccmp --nolib` WrapText **100.00%**, ENGINE
  Accuracy/Progress **97.90% / 97.54%**, Implemented **543/545**, `datacmp
  --all --verbose` **503 variables / 0 issues**, `verexp` empty, `.text`
  parity **0x2f56a bytes on both sides**; `method_queue.py refresh` removes
  the row from the queue.

## GeometryCross (2026-12-24)

- `GeometryCross` (`0x406640`) now matches **100.00%** (was 62.96%). REA
  (`0x406640`..`0x406694`) confirms the complete behaviour: the three
  cross-product components are evaluated in `x`, `y`, `z` order
  (`right.z * left.y - left.z * right.y`,
  `left.z * right.x - right.z * left.x`,
  `left.x * right.y - right.x * left.y`), each spilled to a stack local, then
  copied to `out` and the `out` pointer returned. The reference evaluates all
  three components before writing `out`; materializing them in a
  `GeometryVec3 crossProduct` local and copying it through a typed view forces VC6
  to keep the three stack slots and reproduces the reference instruction
  sequence, stack offsets and register allocation exactly.
- Naming recheck: the mangled symbol `?GeometryCross@@YIPAMPAMPBM1@Z` confirms
  the `float *` return, `__fastcall` convention and three `float *`/`const
  float *` parameters; no reference string mentions `GeometryCross`. The
  `out`/`left`/`right` names remain semantic.
- Accuracy/Progress is **83.56%**, Implemented **541/541**, 13/13 vtables
  100%, `.text` parity `0x2b0aa`.

## CSOUND::AllocateStreamBuffer (2026-12-24)

- `CSOUND::AllocateStreamBuffer` (`0x4234C0`) now matches **100.00%** (was
  62.50%). REA (`ref/rea/ida/ENGINE/procedures.json`: `0x4234c0`, size 193)
  confirms the complete behaviour: scan the sixteen buffer slots of the current
  sound; if an existing buffer is not `DSBSTATUS_PLAYING`, or all sixteen slots
  are playing, store that slot index in `m_currentSub` and return 1. When a null
  slot is found, return 0 for slot 0, otherwise call `DuplicateSoundBuffer`
  from slot 0 into it, `AddRef` slot 0 and return 1 with `m_currentSub` set.
  Keeping the duplicate block inside the loop's `!soundBuffer` branch and breaking to
  the shared `m_currentSub = bufferIndex; return 1;` epilogue restores the reference
  loop shape (no first-iteration peel), register allocation and stack frame;
  `status` is left uninitialised before `GetStatus` as in the reference.
- Naming recheck: the canonical mangled symbol
  `?AllocateStreamBuffer@CSOUND@@QAEHXZ` confirms the class and `int` return;
  no reference string mentions the method.
- Accuracy/Progress is **83.63%**, Implemented **541/541**, 13/13 vtables
  100%, `.text` parity `0x2b09a`.

## LAYER::GetEntity (2026-12-27)

- `LAYER::GetEntity` (`0x4125C0`, 68 bytes) now matches **100.00%** (was
  62.22%). REA (`ref/rea/ghidra/ENGINE/asm/4125C0.asm`) confirms the
  behaviour: count/handle/handle-map/index bounds, non-null `m_entities[index]`
  check, return entity or 0.
- The old residue was source shape, not a compiler tie-break. The reference
  tests the slot directly with `cmp dword ptr [ecx+eax*4],0; jne load; xor
  eax,eax; ret 4; load: mov eax,[ecx+eax*4]; ret 4`. Splitting validation into
  the inline predicate `IsValidEntity(handle)` (the same early-return predicate
  style as `IsValidNode` in `g10_layer.cpp`) and then returning
  `m_entities[m_handleMap[handle]]` reproduces the reference's memory-compare
  plus separate reload, branch layout and register allocation exactly. A
  direct nested-if return in `GetEntity` makes VC6 fold both uses into one
  `mov eax,[...]; test eax,eax; jne` and remains at 62.22%.
- Naming recheck: reference strings do not mention `GetEntity`; the mangled
  symbol `?GetEntity@LAYER@@QAEPAVENGINE_ENTITY@@H@Z` and the semantic
  `handle`/`m_entityCount`/`m_handleMap`/`m_entities` names remain.
  `IsValidEntity` is an internal inline predicate parallel to `IsValidNode`,
  with no reference string name.
- Verification: RTM build `SD1_TC=rtm`; `.text` parity `0x2f8da` bytes on both
  sides; `reccmp --nolib` GetEntity **100.00%**, ENGINE Accuracy/Progress
  **98.45%**, Implemented **545/545**; `datacmp --all --verbose` **501
  variables / 0 issues**; `verexp` empty; reports refreshed.

## SERVER::Init (2026-12-24)

- `SERVER::Init` (`0x41F390`) improved from 62.17% to 86.54% at this pass
  (current canonical report row **91.84%**). REA
  (`ref/rea/ghidra/ENGINE/asm/41F390.asm`, `pseudocode/functions/41F390.c`;
  IDA `41F390.c`) confirms the functional shape restored here: the first
  `SetDisplayMode` passes `m_config.bpp` (not a literal), the retry loop is
  a `while ((int)m_config.ddrawDevice < lpContext->m_modeCounter)` loop that
  increments only `lpContext->m_modeCounter`, the sound-failure stores write
  `musicOff` before `soundOff`, `m_timing` is zeroed as a block (`memset`),
  the core load tests `module >= 0` as the fallthrough branch, the cursor
  points are copied as `POINT` structs, and the `m_api` 12-byte zero block is
  a `memset`.
- Remaining residue is VC6 code generation, not missing logic: the reference
  has a dead four-instruction guard after `SetupCursor` (`mov eax,1;
  mov [m_exitCode],edi; cmp eax,edi; je 0x41F7D4`; both REA decompilers drop
  it because `1 != 0` is always true). That guard also pins the constant zero
  in `EDI`, so our build uses immediate `push 0` and a different zero/error
  register allocation through the `FindResourceA`/sound/timing block, and
  `SetGamma` uses `ecx` instead of `edx`. In the error-dialog block the
  instruction sequence is otherwise identical, but VC6 tail-merges the two
  `MessageBoxA` calls into the opposite block (our alternate-dialog branch
  jumps forward to the shared call instead of the retry-failure path jumping
  back to it), shifting the `je`/`jg` displacements. No clean source form
  reproduced the dead guard without adding artificial state.
- Current canonical report row (`0x41F390 SERVER::Init`): matching
  **0.9183829138 (91.84%)**; ENGINE Accuracy/Progress **99.023867%**,
  Implemented **545/545**. Residue remains the dead four-instruction guard,
  the opposite `MessageBoxA` tail merge and the zero/error register allocation
  described above; all calls, branches and handlers are present.

## ENGINE_FONT_MANAGER::LoadFont (2026-12-24)

- `ENGINE_FONT_MANAGER::LoadFont` (`0x40D6A0`) now matches **100.00%** (was
  62.11%). REA (`ref/rea/ida/ENGINE/asm/40D6A0.asm`; Ghidra/IDA pseudocode)
  confirms the implementation was functionally identical; the differences were
  source shape. Addressing `m_fonts[i]`/`m_fonts[slot]` directly instead of
  keeping local `existing`/`font` pointers restores the reference register
  allocation, reloads and block order. `read` is left uninitialised before
  `ReadFile` (the reference has no zeroing store), and the font height uses
  `float` `256.0f` factors so the reference emits `fmul dword ptr [256.0]`.
- Naming recheck: the canonical mangled symbol
  `?LoadFont@ENGINE_FONT_MANAGER@@QAEHPBD0@Z` confirms the method, `int`
  return, and two `const char *` parameters; no reference string mentions the
  parameters.
- Report: Accuracy/Progress **83.81%**, Implemented **541/541**, `datacmp`
  0 issues, `vercmp` 0 issues, 13/13 vtables 100%, `.text` parity `0x2b10a`.

## ENGINE::FillSprite (2026-12-25)

- `ENGINE::FillSprite` (`0x40B260`) improved from 61.22% to **93.88%**. REA
  (`ref/rea/ida/ENGINE/asm/40B260.asm`) confirms the implementation: build the
  `DDBLTFX` stack block (`dwSize = 0x64`, `dwFillColor = color`) before the
  bounds test, select `m_renderSurface` for negative indices or
  `m_sprites[index]` otherwise when `index < 0x400`, call `Blt(0, 0, 0,
  0x1000400, &fx)`, and return 0. Moving the `DDBLTFX` declaration and its two
  stores above the `if` restores the reference's scheduled initial stores and
  register allocation.
- Remaining residue is one dead store after the call:
  `mov [esp+0x6c], eax` (the `Blt` HRESULT written to the caller's `color`
  argument slot) before `xor eax, eax`. Functional behaviour is identical
  (the slot is dead after the call). A local probe matrix on the RTM compiler
  (ignored result, named `HRESULT` local, assignment to `color`, `FAILED`/
  `SUCCEEDED` folds, `switch`, ternary, comma expression) shows VC6 eliminates
  every non-volatile dead store; only artificial `volatile` or address-taken
  scratch reproduces the instruction, which the matching rules forbid. No
  source change was made for that residue.
- Residue recheck (2026-12-26) against the decompiled C2 sources and the RTM
  compiler (12.00.8168, exact `g04_render.cpp` flags):
  `c2/ilread/reader_load_value.c` sets operand flag `0x40` only when the IL
  load/store carries the volatile
  qualifier (`0x800`); `c2/ir/node_has_side_effects.c` treats that flag as a
  side effect, so ordinary `color = Blt(...)` / local `HRESULT` stores are
  removed by `c2/globopt/liveness_transfer_tuple.c` and
  `globopt_dead_code_elim.c`. Re-probed plain assignment to `color`/`index`/
  locals, pointer/reference stores, `if`/`switch`/loop/ternary/comma/condition
  folds, `FAILED`/`SUCCEEDED`, `/Zi` and `/Og-` variants: only a volatile
  destination emits `mov [esp+0x6c], eax`, and `/Og-` changes the whole
  function shape. No clean non-volatile source form matches the reference
  while preserving the rest of the body.
- Naming recheck: the canonical mangled symbol
  `?FillSprite@ENGINE@@QAEHHK@Z` confirms `int __thiscall ENGINE::FillSprite(int,
  unsigned long)`; no reference string mentions `FillSprite` or its parameters.
- Report: Accuracy/Progress **83.874278%** for `ENGINE`, Implemented
  **541/541**, 13/13 vtables 100%, `ENGINE::FillSprite` raw **93.88%**.

## ENGINE::UpdateTextureCache (2026-12-25)

- `ENGINE::UpdateTextureCache` (`0x426050`) now matches **100.00%** (was
  60.58%). REA (`ref/rea/ghidra/ENGINE/asm/426050.asm`; IDA pseudocode) confirms
  the complete behaviour: query 2048 entries in one pass, update the global
  named/loaded/byte counters, release expired entries using the same
  `DDSCAPS2 caps` storage for a second `GetAvailableVidMem` query, release
  low-detail entries when the `1.3333f` accounted VRAM budget fits, and
  increment/return `m_frameCounter`.
- Matching details: scope the first-call `total`/`freeMem` temporaries inside a
  nested block so they leave the alias-analysis scope before the loop's virtual
  calls; this lets VC6 share their stack slots with the loop counter and the
  `fild` spill. Reuse `caps` for the second query (uninitialised `total`/
  `freeMem`/`total2`/`free2` as in the reference), index
  `m_textureEntries[i]` directly rather than through an `entry` pointer, use
  `float` `1.3333f` for the x87 multiply, and keep `freed = 0` before the global
  counter stores.
- Naming recheck: no reference string contains `UpdateTextureCache` or its
  locals; the canonical mangled symbol `?UpdateTextureCache@ENGINE@@QAEHXZ`
  remains.
- Report: Accuracy/Progress **83.95%**, Implemented **541/541**, `datacmp`
  0 issues, `vercmp` 0 issues, 13/13 vtables 100%, `.text` parity `0x2b0fa`.

## LAYER::ProcessMessages (2026-12-25)

- `LAYER::ProcessMessages` (`0x4135D0`) is at **97.75%** in the current canonical
  report (was 97.06% at the 2026-12-26 build, 60.47% before this pass).
  REA (`ref/rea/ida/ENGINE/asm/4135D0.asm`) confirms the function walks the
  stream buffer with a packet pointer, advances by each packet's `m_size`,
  copies the header into a local `ENGINE_STREAM_PACKET` and uses the same
  `result` accumulator as the stream offset. Replacing the separate offset and
  buffer reload with this pointer walk, `result += size`, a saved `next`, and
  the typed header copy reproduces the reference's stack frame, locals
  (`total`, `next`, header fields) and every loop instruction, including the
  `-1` exception path and in-place `memcpy` cleanup.
- Remaining residue: the reference stores `total` to `[ebp-0x18]` just after
  the `m_processAbort = 0` store inside the `total < 0xFFFF` branch; VC6 places
  our identical spill store immediately before `jge`. Probed declaration order,
  signed/const/long/header-copy forms, early-return and loop forms, and
  declaration placement; all emit the same pre-branch spill. The instruction
  set and behaviour are identical; this is a single scheduler/register-spill
  placement tie-break.
- Naming recheck: the canonical mangled symbol
  `?ProcessMessages@LAYER@@QAEHXZ` and the trace string
  `LAYER::ProcessMessages()` confirm the name and signature.
- Report: Accuracy/Progress **84.01%** for `ENGINE`, Implemented **541/541**.
- Re-verified 2026-12-26 after the RTM 8168 rebuild (`SD1_TC=rtm`):
  `LAYER::ProcessMessages` was **97.06%** at that build while `ENGINE` read
  Accuracy **97.89%**, Progress **97.53%**, Implemented **543/545**; the
  current canonical report is **97.75%** with ENGINE **99.023867%**, 545/545.
  The remaining delta is the single `mov [ebp-0x18], edx` placement.
  Compiler research (`c2/regalloc/build_live_ranges.c`): when a register
  candidate definition is live out of its block, the spill store is inserted
  immediately after the defining tuple.  Our one-definition `total` is loaded
  in the pre-branch block, so the store is emitted before `jge`; a separate
  branch-block definition can only be obtained with a second alias base
  (`self`/pointer load), which VC6 turns into a `mov edx, ecx` copy and a
  different condition register, not the reference's single edx value.  No
  clean source form with identical instruction stream and registers moves only
  the store.

## FontTextureCache::SetPose (2026-12-25)

- `FontTextureCache::SetPose` (`0x408770`) now matches 100% (was 60%).
  REA/ref disassembly (`0x408770..0x4087ab`) shows `m_hasPose = 0`, then for a
  non-null clipRect `m_hasPose = 1` and a 16-byte `RECT` copy into `+0x40c..+0x41b`
  (`add ecx, 0x40c` plus the four dword moves); it returns nothing, so the old
  `dword` return and early `ret 4` were reconstruction drift. The `m_state[4]`
  array is replaced by `RECT m_clipRect`; `SetPose` takes `const RECT *` with a
  `void` return and assigns `m_clipRect = *clipRect`. With the ENGINE `/Ow /Ob2`
  flags the reference's load-before-`m_hasPose` schedule and shared `ret 4`
  reproduce exactly.
- The same typed member also lets `DrawCurrentPage` use
  `page->m_clipRect = m_clipRect`; that function now matches 100% too (was
  48.39%). `API_BASE_CON::SetFontCacheClipRect` remains 100%.
- Naming recheck: no reference string contains `SetPose`; the method sets the
  font-cache clip state used by `DrawCurrentPage`, and the canonical method name
  `FontTextureCache::SetPose` is kept. Annotation symbol updated to
  `?SetPose@FontTextureCache@@QAEXPBUtagRECT@@@Z`.
- Report: Accuracy/Progress **84.26%** for `ENGINE`, Implemented **541/541**.

## ENGINE_MATRIX4::SetFromAngles (2026-12-25)

- `ENGINE_MATRIX4::SetFromAngles` (`0x4266F0`) now matches **100.00%** (was 60%).
  REA (`ref/rea/ida/ENGINE/asm/4266F0.asm`; Ghidra pseudocode) confirms a pure
  rotation/translation matrix build with seven float arguments (the last
  unused): `cosY`, matrix zero/translation stores, then
  `sinY`/`cosX`/`sinX`/`cosZ`/`sinZ` and the row expressions. The math was
  already identical; only the stack frame differed.
- Matching detail: the reference reserves one 4-byte local (`push ecx`) for
  `cosX` and places `sinX`/`sinZ`/`cosZSinX` in dead incoming argument slots.
  The slot choice depends on the source order of the trig initialisers
  relative to the matrix stores: keeping `cosY`, `sinY`, `cosX` before the
  stores and leaving `sinX`, `cosZ`, `sinZ` after reproduces the reference
  frame and every instruction. Moving only `cosY` before the stores reuses the
  dead `posX` slot and drops the frame; moving all trig before the stores adds
  a `sinZ` spill/reload.
- Naming recheck: no reference string contains `SetFromAngles` or
  `ENGINE_MATRIX4`; the canonical mangled symbol
  `?SetFromAngles@ENGINE_MATRIX4@@QAEXMMMMMMM@Z` confirms the method and seven
  float parameters, and the semantic `posX..angleZ` names (unused seventh)
  remain.
- Report: Accuracy/Progress **84.33%** for `ENGINE`, Implemented **541/541**.

## GEOMETRY::TraceBsp (2026-12-25)

- `GEOMETRY::TraceBsp` (`0x405C70`) is raised from 59.37% to **67.28%**.
  REA (`ref/rea/ida/ENGINE/asm/405C70.asm`; Ghidra `405C70.c`) confirms the
  full loop, BSP split recursion, barycentric edge tests, and hit-normal
  selection were already functionally present; no missing branch, handler or
  body remains.
- Matching fixes: use the shared `g_d_zero` (`0x4312A8`) and `g_d_one`
  (`0x4312D0`) globals instead of immediate literals; switch the triangle id
  handling to signed `int` (`sar` group index) and the reference high-bit loop
  exit `(id & 0x80000000) != 0`; match the near/far front-vs-back branch
  orientation and the index-before-pointer loop increment; keep the inline
  `point - vertex1` expressions (as in the Ghidra/ref schedule) and the
  hit-normal store order `[1],[0],[2]`.
- Naming recheck: no reference string names `TraceBsp` or its parameters; the
  canonical annotation symbol `?TraceBsp@GEOMETRY@@QAEDPAUBspNode@@PBN1@Z`
  and the `(BspNode *, const double *, const double *)` signature remain. The
  shared double constants use the existing `g12_math.cpp` names `g_d_zero` and
  `g_d_one`.
- Remaining difference is compiler stack-slot allocation / x87 scheduling
  residue: the reference frame is `0x9c` with separate `pointToV1X`/toPoint
  slot sharing and FPU spill temporaries in the hit path, while our VC6 build
  allocates `0x84` and shares the `pointToV1` temporaries with the edge-cross
  slots; the resulting `[esp+N]` operands and a few FPU load/order
  instructions differ without changing behaviour.
- Report: Accuracy/Progress **84.42%** for `ENGINE`, Implemented **541/541**.

## ENGINE_ERROR_STRING::Append (2026-12-25)

- `ENGINE_ERROR_STRING::Append` (`0x41EE60`) is raised from 59.26% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/41EE60.asm`; Ghidra `41EE60.c`)
  confirms the function is the shared null-text guard plus the two buffer
  paths: allocate `strlen(text) + 1` bytes and `strcpy` when `data` is null,
  otherwise grow `capacity` by `strlen(text)`, `realloc` and `strcat`.
- The only difference was branch layout: the reference tests `data` and jumps
  to the `realloc` path while the `malloc` path is the fallthrough. Reordering
  the helper branches to test `!str->data` first reproduces the exact
  instruction sequence; the two `g02_server.cpp` callers that inline the
  helper remain unchanged at 100%.
- Naming recheck: the reference symbol `?Append@ENGINE_ERROR_STRING@@QAEXPBD@Z`
  confirms the class and method name; no reference string names `Append` or
  its `text` parameter, and the semantic `text` name remains.
- Report: Accuracy/Progress **84.50%** for `ENGINE`, Implemented **541/541**.

## CSOUND::ControlSound (2026-12-25)

- `CSOUND::ControlSound` (`0x423590`) is raised from 57.89% to **100.00%**.
  REA (`ref/rea/ida/ENGINE/asm/423590.asm`; Ghidra `423590.asm`) confirms the
  complete behaviour: guard on `m_dsound && !m_soundDisabled`; signed
  `soundIdx = id & 0xFFFF` and `sub = (int)id >> 16` range checks; when the
  buffer exists, start plays slot `0x30` (`Play(0, 0, 0)`) and otherwise stops
  slot `0x48`; `id == -1` stops every buffer in the 768x16 table.
- Functional detail restored: the reference returns the low `char` of the
  `Play`/`Stop` `HRESULT` directly (`start && buffer` then the stop path as a
  separate `if`), and the `-1` sweep / invalid-id paths fall through the
  combined `if` without writing `AL` (the reference emits no `xor al, al`;
  C4715 missing-return warning is expected). The previous source returned 0 on
  every path and wrapped the checks as separate early returns, producing four
  extra instructions and a different branch layout.
- Naming recheck: no reference string names `ControlSound` or its parameters;
  the canonical mangled symbol `?ControlSound@CSOUND@@QAEDID@Z` confirms the
  `char` return and `(unsigned int, char)` parameters, and the semantic `id`/
  `start` names remain. `ENGINE_SOUND_API::ControlSound` (`0x402F00`) is the
  sole caller and ignores the return value.
- Report: Accuracy/Progress **84.73%** for `ENGINE`, Implemented **541/541**,
  `.text` parity `0x2b12a`.

## GEOMETRY::GetFrameCount and GEOMETRY::DrawInstance (2026-12-25)

- `GEOMETRY::GetFrameCount` (`0x410170`) is raised from 51.43% to **100.00%**.
  REA (`ref/rea/ida/ENGINE/asm/410170.asm`; Ghidra `410170.c`) confirms the
  bounds check and direct nested
  `m_records[index].m_frames[m_records[index].m_animIndex]->m_count` access;
  removing the local `record` pointer reproduces the reference index math.
- `GEOMETRY::DrawInstance` (`0x4106B0`) is raised from 57.88% to **100.00%**.
  REA (`ref/rea/ida/ENGINE/asm/4106B0.asm`; Ghidra `4106b0.c`) confirms the
  complete behaviour: core-index/entity lookup, record-index check,
  visibility test, camera-distance ratio, `0x2000` flag update, animated frame
  selection/light realization, `GetFrameCount` loop with the `0x200` render
  flag, and the `0x40` `DrawMesh` fallback. Source-shape fixes restore the
  reference order/register allocation: compute the squared camera deltas inline
  in the ratio expression; bind that expression to `const float &ratio` so the
  ratio stays in its reference stack slot across the `inst->m_flags & 2`
  branch instead of being sunk into the `frameCount > 1` block by `/Ow`;
  test the field directly with the true-first branch/early return; use the
  `renderFlags = 0; if (inst->m_flags & 0x200) renderFlags = 1;` form; and call the now
  matching `GetFrameCount` for the inlined bounds/count path.
- Naming recheck: neither `DrawInstance` nor `GetFrameCount` appears in
  reference strings; the canonical annotations
  `?DrawInstance@GEOMETRY@@QAEHHH@Z` and `?GetFrameCount@GEOMETRY@@QAEHH@Z`
  confirm the existing names and signatures, and `modelHandle`/`coreItemId`
  remain the semantic parameters.
- Folded-stub markers remapped to the current PDB survivors after the rebuild:
  `0x401D80` -> `?UnknownStub15@API_BASE_CON@@UAEKK@Z`, `0x410B70` ->
  `_ENGINE_TraceLog`, `0x411C10` -> `?GetAnimTime@ICoreApi@@UAEMM@Z`.
- Report: Accuracy/Progress **84.89%** for `ENGINE`, Implemented **541/541**,
  `.text` parity `0x2b15a`.

## ENGINE_INI_NAME::Parse (2026-12-25)

- `ENGINE_INI_NAME::Parse` (`0x410B80`) is raised from 57.47% to **100.00%**.
  REA (`ref/rea/ida/ENGINE/asm/410B80.asm`) shows the parser has no `ok`
  flag: every `ReadFile` failure and empty-token check closes `hFile` and
  returns `0` directly, while the loop always finishes with `CloseHandle` and
  `return 1`. Source shape follows that flow with one shared, uninitialized
  `DWORD read`, a separate `ReadFile` check and `read != 1` check at each
  site, and `if (soundOnValue)` / `if (atol(text))` branches for the sound and
  music flags; this restores the reference frame (`0x118`), local slots and
  cleanup-block layout.
- The switch cases are emitted in reference source order (1-8, 0, 16, 9-15).
  The `g_iniKeyNames` pointer table and the `BPP`/`EAX` strings were moved into
  `d_strings.cpp` alongside the other ini key strings, matching the reference
  data layout where `g_iniKeyNames[17]` ends at `g_strIniKeyCoreModule`; this
  resolves the `cmp esi, g_strIniKeyCoreModule` operand label as well.
- Naming recheck: the catalogue symbol `?Parse@ENGINE_INI_NAME@@QAEHPAUENGINE_CONFIG@@@Z`
  confirms the class/method name; no reference string names `Parse` or its
  parameter, so the semantic `config` name remains.
- Report: Accuracy/Progress **84.97%** for `ENGINE`, Implemented **541/541**,
  `.text` parity `0x2b15a`.

## ENGINE_SERVER::GetCoreVisual (2026-12-25)

- `ENGINE_SERVER::GetCoreVisual` (`0x421F90`) is raised from 57.14% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/421F90.asm`) shows the handle
  validation is exactly `GetCoreIndex`'s checks plus the `handle == -1` visual
  shortcut (`&g_apiBaseCon`). The original source called `GetCoreIndex(handle)`
  and checked the returned index; VC6 `/Ob2` inlines it and produces the
  reference block layout (`jl` to the final core block, shared fail `xor
  eax,eax; ret 4`, then `test eax,eax; jnz; ret 4; add eax,0Ch; ret 4`).
  Calling `GetCoreIndex` from `GetCoreVisual` reproduces the reference
  instruction-for-instruction.
- Naming recheck: no reference string contains `GetCoreVisual`, `m_baseApi` or
  `g_apiBaseCon`; the canonical symbol
  `?GetCoreVisual@ENGINE_SERVER@@QAEPAXH@Z` confirms the `void *` return and
  `int` parameter, and `handle`/`index`/`core` remain semantic names.
- Report: Accuracy/Progress **85.05%** for `ENGINE`, Implemented **541/541**,
  `.text` parity `0x2b16a`.

## CSOUND::ReleaseStreams (2026-12-25)

- `CSOUND::ReleaseStreams` (`0x424830`) is raised from 56.76% to **100.00%**.
  REA (`ref/rea/ida/ENGINE/asm/424830.asm` and the Ghidra dump) shows the
  reference has no local result variable and no value-setting return: it
  releases `m_graph`, `m_mediaControl`, `m_mediaSeeking`, `m_basicAudio` in
  order, sets `m_musicDisabled = 1`, and returns with whatever `EAX` already
  holds (the last `Release` result when the `m_basicAudio` branch is taken, or
  `0` from the skipped null test). The source omits the local `result` and
  final return under `#pragma warning(disable : 4716)`, matching the reference
  instruction-for-instruction.
- Naming recheck: the canonical symbol `?ReleaseStreams@CSOUND@@QAEKXZ`
  confirms the `dword` return type, method name and no parameters; no
  reference string names it, so the semantic name remains.
- Recorded as an original-engine defect in `docs/original-engine-bugs.md`
  #18.
- Report: Accuracy/Progress **85.21%** for `ENGINE`, Implemented **541/541**,
  `.text` parity `0x2b16a`.

## GEOMETRY::DrawInstance projection alias (2026-12-25)

- Replaced the leftover anonymous `ENGINE::m_unk_9C450` union alias with the
  semantic `m_projInvTan` (`union { float m_projInvTan; float m_planeInvA; }`,
  offset `+0x09C450`) and updated `GEOMETRY::DrawInstance` to read
  `ctx->m_projInvTan`. This matches `ENGINE::SetProjection` writing
  `m_planeInvA = 1.0f / tanHalfFov` and the sibling `ENGINE_3D_RENDERER`
  name; code generation and all row scores are unchanged.
- Folded-stub marker `0x410B70` remapped to the current PDB survivor
  `??1ENGINE_INI_NAME@@QAE@XZ` after the latest ENGINE rebuild.
- Verification: reccmp **Accuracy/Progress 85.38%**, Implemented **541/541**;
  `datacmp --all --verbose` issues **0**; `.text` parity `0x2b16a`;
  `GEOMETRY::DrawInstance` and `GEOMETRY::GetFrameCount` remain **100.00%**.

## CSOUND::SetMasterVolume (2026-12-26)

- `CSOUND::SetMasterVolume` (`0x424890`) is raised from 53.33% to **100.00%**.
  REA (`ref/rea/ida/ENGINE/asm/424890.asm`; Ghidra `424890.asm`) shows the
  method is `void`: the reference has no return-value store because the
  original symbol is `?SetMasterVolume@CSOUND@@QAEXM@Z`, not `...QAEKM@Z`; the
  old `dword`/`return 1` reconstruction added `mov eax,1` and forced two
  epilogues. Signature corrected in `g03_sound.h` and the catalogue.
- Source shape restored: direct `m_sounds[i].m_subs[sub]` indexing (a local
  `SOUND_VOICE &s` made VC6 choose `&m_x` as the induction base and kept
  `soundVolume` in `EBP`); an intermediate `float musicRange`/`soundRange` for
  `(float)(-10000 - volume)` keeps the reference `fild; fld g_f_one_1; fsub;
  fmulp` x87 sequence; `g_f_one_1` replaces the literal `1.0f` so the
  reference `.rdata` operand matches. VC6 then emits the same separate
  `push ebp` around the nested loop and the same stack slots.
- Naming recheck: no reference string contains `SetMasterVolume` or its
  parameter; the catalogue name now matches the void-thiscall symbol; parameter
  `factor` stays semantic.
- Report: Accuracy/Progress **85.72%** for `ENGINE`, Implemented **541/541**,
  `.text` parity `0x2b1aa`, `datacmp` issues **0**.

## CSOUND::IsSoundPlayingId (2026-12-26)

- `CSOUND::IsSoundPlayingId` (`0x424A50`) is raised from 52.94% to **100.00%**.
  REA (`ref/rea/ida/ENGINE/asm/424A50.asm`) shows signed range checks on both
  index values (`test eax,eax; jl`, `cmp eax,[ecx+0x6A6EC]; jge`,
  `test edx,edx; jl`, `cmp edx,0x10; jge`), so `soundIdx` and `sub` are `int`
  locals derived from the unsigned `id`; the lookup keeps
  `m_sounds[soundIdx].m_buffers[sub]` as an array index. The final flag path
  initializes an `int playing = 1` and clears it when
  `!(status & DSBSTATUS_PLAYING)`, reproducing the reference
  `mov cl, byte ptr [esp+8]; mov eax,1; test al,cl; jne; xor eax,eax` shared
  epilogue instead of the branchless `and eax,1` form from a direct return of
  `!= 0`. The `DWORD status` local stays uninitialized, matching the reference
  `GetStatus(&status)` call with no preceding store.
- Naming recheck: the canonical symbol `?IsSoundPlayingId@CSOUND@@QAEHI@Z`
  confirms the `int` return, `CSOUND` owner and `unsigned int id` parameter; no
  reference string names the method or parameter, so `id` remains semantic.
- Report: Accuracy/Progress **85.95%** for `ENGINE`, Implemented **541/541**,
  `datacmp` issues **0**.

## GEOMETRY::GetTrack (2026-12-26)

- `GEOMETRY::GetTrack` (`0x4101B0`) is raised from 52.31% to **100.00%**.
  REA (`ref/rea/ida/ENGINE/asm/4101B0.asm`; Ghidra `4101B0.c`) confirms the
  bounds checks, `m_records[index].m_frames[m_records[index].m_animIndex]`
  lookup, `m_tracks[subIndex]` selection, and the two returned key-data bases
  (`&m_keyData[0]` and `&m_keyData[40 * m_frameBase]`). Removing the local
  `record` pointer and indexing `m_records[index]` directly in the nested
  expression reproduces the reference duplicate index math (index*79 in two
  registers feeding `m_animIndex` and `m_frames`), matching the existing
  `GetFrameCount` source shape.
- Naming recheck: the canonical symbol
  `?GetTrack@GEOMETRY@@QAEPAUGeometryGroup@@PAPAX0HH@Z` confirms the class,
  return type and parameter roles; no reference string names the method or its
  parameters, so `outKeyBase`/`outKeyBase2` remain semantic.
- Report: Accuracy/Progress **86.04%** for `ENGINE`, Implemented **541/541**,
  `.text` parity `0x2b1aa`, `datacmp` issues **0**.

## FontTexturePage::Draw (2026-12-26)

- `FontTexturePage::Draw` (`0x40D0B0`) is raised from 52.30% to **100.00%**.
  REA (`ref/rea/ida/ENGINE/asm/40D0B0.asm`; Ghidra `40D0B0.c`) confirms the
  state save/restore loops and glyph loop. The renderer calls go directly
  through `m_device->lpVtbl` (the reference reloads `m_device` from `this` for
  every call) instead of a hoisted local `ENGINE_RENDERER *`, which removes the
  extra spill frame slot (`0x38` -> `0x34`). The glyph loop is a plain
  `while (*text)` without a NULL guard, and the state tables use the D3D enum
  types.
- Naming recheck: the canonical symbol `?Draw@FontTexturePage@@QAEHHHPAE@Z`
  confirms the class and `(int x, int y, byte *text)` roles; no reference
  string names the method or parameters, so `x`/`y`/`text` stay semantic.
- Report: Accuracy/Progress **86.11%** for `ENGINE`, Implemented **541/541**,
  `.text` parity `0x2b1ba`, `datacmp` issues **0**.

## ENGINE_INI_NAME::Save (2026-12-26)

- `ENGINE_INI_NAME::Save` (`0x411070`) is raised from 50.00% to **100.00%**.
  REA (`ref/rea/ida/ENGINE/asm/411070.asm`; Ghidra `411070.c`) shows the
  reference switch block order `1..7, 0, 16, 8..15`, all integer cases
  tail-merged into one `__ltoa` call, and the two string cases kept separate;
  reordering the switch cases and dropping the extra `written = 0` store makes
  VC6 emit the same block layout and shared `__ltoa` tail.
- The sound, music and monitor flags are explicit `if` branches with `_ltoa`
  in each arm (music/system cases share the same `push 0`/`push 1` tails), and
  case 6 keeps the single `_ltoa(config->soundOnRaw, ...)` after the store so
  VC6 tail-duplicates it with the reference store/reload sequence; the
  ternaries compiled to `sete`/`setne` instead.
- Naming recheck: the canonical symbol
  `?Save@ENGINE_INI_NAME@@QAEHPAUENGINE_CONFIG@@@Z` confirms the class, method and
  `ENGINE_CONFIG *` parameter; no reference string names `Save` or its
  parameter, so `config` remains semantic.
- Report: Accuracy/Progress **86.31%** for `ENGINE`, Implemented **541/541**,
  `.text` parity `0x2b19a`, `datacmp` issues **0**.

## GEOMETRY::IsInstanceVisible (2026-12-26)

- `GEOMETRY::IsInstanceVisible` (`0x410920`) is raised from 46.06% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/410920.asm`; Ghidra `410920.c`)
  shows four frustum-corner visibility tests against `inst->m_radius`, with
  `lpContext` kept in `ECX` and the corner/light operands read directly from
  memory.
- Removed the four hoisted float locals (`lx`, `ly`, `lz`, `radius`) that
  forced a spill frame (`sub esp, 8`) and stack loads; the reference reads
  `ctx->m_corners[i][j]` and `ctx->m_lightDir[j]` directly and compares
  against `inst->m_radius`.
- The x87 expression order matches VC6 right-to-left evaluation: the reference
  evaluates the four conditions with term orders `z, x, y` (corners 0, 3) and
  `x, z, y` (corners 1, 2), so writing the same operand order reproduces the
  reference `fld`/`fmul`/`faddp` sequence instruction-for-instruction.
- Naming recheck: the canonical symbol `?IsInstanceVisible@GEOMETRY@@QAEHHH@Z`
  confirms the class, `int` return and two `int` parameters; no reference
  string names the method or its parameters, so `modelHandle`/`coreItemId`
  remain semantic.
- Report: Accuracy/Progress **86.52%** for `ENGINE`, Implemented **541/541**,
  `.text` parity `0x2b17a`, `datacmp` issues **0**.

## FontTexturePage::MeasureText (2026-12-26)

- `FontTexturePage::MeasureText` (`0x40D520`) is raised from 46.67% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/40D520.asm`; Ghidra `40D520.c`)
  shows the reference reads the first text byte without a NULL guard and walks
  the string with an index/induction pointer, adding
  `m_glyphs[ch].m_rect.right - m_glyphs[ch].m_rect.left` for `0x20 <= ch < 0x100`.
- Removing the NULL check and writing the loop as `for (int i = 0; text[i]; i++)`
  with direct `m_glyphs[text[i]]` indexing makes VC6 strength-reduce the index
  to the reference `esi` pointer and emit the `xor edx, edx` / `mov dl, [esi]`
  zero-extension plus the same glyph `lea`/`mov`/`sub`/`add` sequence
  instruction-for-instruction.
- Naming recheck: the canonical symbol `?MeasureText@FontTexturePage@@QAEHPAE@Z`
  confirms the class, `int` return and `byte *` parameter; no reference string
  names the method or parameter, so `text` remains semantic.
- Report: Accuracy/Progress **87.18% / 86.70%** for `ENGINE`, Implemented
  **538/541**, `.text` parity `0x2b24a`, `datacmp` issues **0**.

## WinMain (2026-12-26)

- `WinMain` (`0x417B20`) is raised from 46.23% to **100.00%**. REA
  (`ref/rea/ida/ENGINE/asm/417B20.asm`; Ghidra `417B20.c`) and the EH table
  `stru_432CD0` show the message loop is wrapped in a `try`/`catch (...)`
  whose catch funclet at `0x417C4D` calls `ExitProcess(0xFFBADBAD)`. Restoring
  that try/catch reproduces the reference SEH prologue/frame, the `[ebp-4]`
  state transition before the loop, the `EBX` zero register and `CMP EAX, EBX`
  test; placing `g_hInstance = hInstance` before the `WNDCLASSEXA` field
  stores matches the reference store schedule.
- Naming recheck: the canonical `_WinMain@16` symbol confirms the four `WINAPI`
  arguments; the three unused startup arguments stay unnamed, and no reference
  string names `WinMain` or its locals.
- Report: Accuracy/Progress **87.45% / 86.96%** for `ENGINE`, Implemented
  **538/541**, `.text` parity `0x2b2da`, `datacmp` issues **0**.

## FontTextureCache::Initialize (2026-12-26)

- `FontTextureCache::Initialize` (`0x4084D0`) now matches **100.00%** (was
  45.00%). REA (`ref/rea/ida/ENGINE/asm/4084D0.asm`) shows immediate stores to
  `m_initialized`/`m_device`, a `rep stosd` clear of `m_pages`, and a 16-byte
  `memset`-style clear of `m_clipRect` through `lea ecx, [edx+0x40c]` before
  `m_hasPose`/`m_unk_420`.
- Rewriting `m_clipRect` as `memset(&m_clipRect, 0, sizeof(m_clipRect))` and
  returning `this` directly (dropping the `self` local) lets VC6 reuse the
  `m_pages` zero register `eax` and emit the reference sequence
  instruction-for-instruction.
- Naming recheck: the canonical symbol
  `?Initialize@FontTextureCache@@QAEPAV1@XZ` confirms the method and return
  type; no reference string names the class or method, so the semantic names
  remain.
- Report: Accuracy/Progress **87.47% / 86.98%** for `ENGINE`, Implemented
  **538/541**, `.text` parity `0x2b2da`, `datacmp` issues **0**.

## `ENGINE_RENDER_CACHE::Load` (2026-12-26)

- `ENGINE_RENDER_CACHE::Load` (`0x40E260`) now matches **100.00%** (was
  45.95%). REA (`ref/rea/ida/ENGINE/asm/40E260.asm`) shows the `0x14`-byte
  header copy, then `m_header[0]` glyph rects scattered at
  `&m_glyphRects[fontData[0x14 + i]]` from `fontData + 0x14 + m_header[0]`, then the
  max RGB component scan over `fontData + 0x14 + 17 * m_header[0]`.
- The three dead setup instructions at `0x40E287` (`xor ecx, ecx`),
  `0x40E28D` (`mov eax, 0x1000`) and `0x40E299` (`lea edi, [ebx+0x44]`) come
  from a zero-length `memset(m_glyphRects, sizeof(m_glyphRects), 0)`; VC6
  drops the stores but keeps the register setup, which also drives the
  function's `edx`/`eax`/`ecx` allocation. Preserved and recorded in
  `docs/original-engine-bugs.md` (unlisted glyph rects stay uninitialized).
- Naming recheck: no reference string names `Load` or its locals; the
  canonical symbol `?Load@ENGINE_RENDER_CACHE@@QAEHPBX@Z` keeps the existing
  signature.
- Report: Accuracy/Progress **87.68% / 87.68%** for `ENGINE`, Implemented
  **541/541**, `datacmp` issues **0**.

## CSOUND::Execute (2026-12-26)

- `CSOUND::Execute` (`0x423BF0`) now matches **100.00%** (was 45.53%).
  REA (`ref/rea/ida/ENGINE/asm/423BF0.asm`; Ghidra `423BF0.c`) confirms the
  timer rollover/voice cleanup, config-change blocks, listener update and
  music loop/fade logic.
- Source shape: direct `m_timeAccum += deltaTime` and
  `m_musicFadeRemaining -= deltaTime` updates (no temporaries), a
  function-scope `DWORD status` reused by both `GetStatus` sites, one `int i`
  shared by the two loops in the sound config block, direct `m_sounds[i]`
  indexing, `memcpy` for the `GAME_VECTOR` listener direction copy, and
  `(mode == 0) & 1` in the listener condition reproduce the reference
  instruction stream and stack-slot layout instruction-for-instruction.
- Naming recheck: the canonical symbol `?Execute@CSOUND@@QAEKK@Z` confirms the
  `dword` return and single `dword deltaTime` parameter; no reference string
  names the method or parameter, so the semantic name remains.
- Report: Accuracy/Progress **87.71% / 87.71%** for `ENGINE`, Implemented
  **541/541**, `.text` parity `0x2b2ca`, `datacmp` issues **0**.

## SERVER::SERVER (2026-12-26)

- `SERVER::SERVER` (`0x41E530`) now matches **100.00%** (was 46.83%). The
  constructor build needed a user-provided empty `~CSOUND_TIMER()` so its two
  timer members register the reference cleanup funclets and EH state numbering
  (`0/1/6/7`); the constructor statement order was aligned to the reference
  schedule (`m_layerCount`/`m_traceSize` before the `m_zero_22AE4` clear,
  cursor-saved `memset`, config scalar stores before the `strcpy`, and the API
  tail stores after `g_logPointer`).
- The remaining `mov byte ptr [esp+0x1c], 7` vs `mov dword ptr` diff came from
  the member-initialization EH chain: with every member in the `ENGINE_SERVER`
  base, c2's constructor inlining made the last state record's `toState` `-1`
  instead of `6`, forcing the dword store. Declaring the layout and
  `SERVER` methods in `SERVER` and making `ENGINE_SERVER : public SERVER`
  initializes the members in the constructor that owns them; the reference
  unwind map is `[-1, 0, 1, 2, 3, 4, 5, 6]` and the state store is byte-width.
  Inline view forwarders on `SERVER` keep the existing `g02_server.cpp` calls
  (`LoadModule`, `ProcessSystemMessage`) direct; `g01_entry.cpp`'s
  `EngineServer()` view returns `ENGINE_SERVER *`.
- The constructor's `m_movieApi` vtable operand (`0x431CA8`) and the
  `SERVER_MOVIE_API` destructor thunks (`0x41E710`, `0x41E740`) and base thunk
  (`0x41E720`, vtable `0x431CB0`) are now catalogued in
  `reccmp/annotations/ENGINE.cpp`; all four functions and both vtables match
  100%. `SERVER::~SERVER` (`0x41E760`) remains outside this entry (its current
  body is still the compiler-generated SEH cleanup form).
- Folded-stub markers `0x401D80`, `0x411C00` and `0x410B70` were remapped to
  the current PDB survivors (`?UnknownStub15@API_BASE_CON@@UAEKK@Z`,
  `?DrawSpriteQuads@ICoreApi@@UAEXKKKKKK@Z`, `?EngineLogNoop@@YAXPAXPBDZZ`);
  all 15 catalogued vtables then match at 100%.
- Report: Accuracy/Progress **88.07% / 88.07%** for `ENGINE`, Implemented
  **544/544**, `datacmp` issues **0**, `.text` parity accepted == analysis.

## User-approved ENGINE inline asm restoration (2026-12-26)

User approval `2026-12-26` (recorded in `AGENTS.md`) restored the original
inline `__asm` blocks in four ENGINE bodies.

- `ENGINE_2D_API::SaveScreenTga` (`0x401450`): **100.00%** (was 31.90%). The
  reference 565-to-555 row conversion loop is the same inline-asm form as the
  approved `MENU:SaveSurfaceAsTga` body; the local TGA header uses `word`
  width/height fields, the sprite rect is copied from
  `ENGINE::GetSpriteRect`, and `ENGINE::IsScreenFlipped == 0` selects the
  `memcpy` path. All branch/relocation offsets match the reference.
- `TakeScreenshot` (`0x4264E0`): **100.00%** (was 42.69%). The reference
  scanline conversion loop is the same approved inline-asm form; `pitch` is
  left uninitialized before `LockScreen`, the falling row pointer is updated
  in place, and the dword shift math matches the reference.
- `SERVER::Realize_Layers` (`0x4205C0`): **99.79% effective** (raw
  `0.997899`; was 51.05% before the restoration). Restored the
  four rdtsc points (start/end in each `m_flags & 1` branch, saving/subtracting
  through `g_renderTicks` and storing `item->m_time`), switched the layer/camera
  accesses to direct `m_cores[ci]` indexing, copied the camera rect into a
  local `RECT`, expressed the centre coordinates with the reference local
  variable form and `g_f_half`, restored the direct intro projection
  expressions, and matched the unsigned cheat-decode loop and signed
  end-scene countdown checks. All instructions, operands, branches, SEH
  handlers and calls match `0x4205C0`. The current report keeps one diff hunk
  at `0x420969` (loop exit): the two reloads of the loop state are swapped —
  the reference loads `edi` from `[ebp-0x2c]` (`0x420998`) before `eax` from
  `[ebp-0x28]` (`0x42099b`), while our build emits `mov eax,[ebp-0x28]`
  (`0x4052f8`) before `mov edi,[ebp-0x2c]` (`0x4052fb`). This is a VC6
  instruction-scheduling/stack-slot tie-break, not a missing statement or
  behaviour change; earlier claims that the row was 100% are stale.
- `LAYER::ExecuteNormal` (`0x413930`): **97.24%** (was 45.23%). Restored both
  rdtsc blocks (`g_engineTickSaved` save/subtract/store), left the catch
  `outA`/`outB` outputs uninitialized, moved `m_executingId1 = -1` inside the
  inner `try` after `Execute`, declared `entity` inside the active branch so
  its spill lands before the first rdtsc, changed the owner lookup to the
  reference `FindEntityInline` + memory re-index two-test shape with the
  `ReadOwner` inline accessor guard, and restored both owner range checks and
  the LF/LE entity-pointer sequence. All branches, SEH handlers, matrix math
  and the two tests match `0x413930`. Remaining residue is only VC6 instruction
  scheduling inside the inlined `ComputeEntityMatrix`
  `ENGINE_MATRIX4::SetFromAngles` call setup: our build pipelines the six field
  loads through `EAX/ECX/EDX` (loads 3 before the first push), whereas the
  reference alternates `EAX/EDX` (loads 2 before the first push). The
  instruction set and operands are otherwise identical; this small
  register/schedule tie keeps the row below reccmp 100%.
  - Compiler-source check: `c2/regalloc/local_color_registers.c` resets
    `g_local_rotation_cursor = g_local_register_order` and
    `c2/regalloc/select_local_register.c` rotates local picks through the
    `EAX/ECX/EDX` prefix, bypassed only by `order_next` copy/base preferences
    or conflicts. The `SetFromAngles` `thisarg` (`lea ecx,[ebp-74]`) is lowered
    after the argument push tuples, so in our build `ECX` is free when local
    color assigns the six argument loads and the cursor cycles all three
    registers; the reference must have `ECX` unavailable/conflicted for those
    temporaries (or a different local rotation state), which yields its
    `EAX/EDX` alternation. `/Bk` front-end IL confirms the six loads and
    constant push are emitted in the reference order, and the same wrong
    allocation is reproduced with both RTM C2 12.00.8168 and SP3 C2
    12.00.8447. Source forms preserving the rest of the instruction stream
    (helper split/direct/inverted, pointer/reference/temp placement, parameter
    swap/extra/scale params, const/static/local/float-buffer storage,
    getter/wrapper/member accessors, cast/no-op/assignment argument forms,
    `FindEntityInline`/parent-lookup/`ReadOwner` variants, function-scope
    declarations, post-call aliases, `#pragma optimize` and an optimization
    flag sweep) either collapse to the same C2 output or change other matched
    instructions; none moves the two-register rotation without breaking the
    exact prefix/suffix. No semantic or instruction difference remains; the
    row stays at **97.24%** as a compiler register-allocation tie.
- Re-verification `2026-12-27` against the current `reports/reccmp/ENGINE.json`
  (`0x413930` matching **0.97244**): the only diff is still the
  `SetFromAngles` call setup (`0x413b93..0x413bc4`, seven instructions), and
  every branch, call, field offset, SEH handler and post-call computation is
  identical. Compiler-source check (`c2/regalloc/local_color_registers.c`,
  `select_local_register.c`): the local rotation cursor cycles
  `EAX -> ECX -> EDX`; the reference skips `ECX` for all six field loads,
  which requires `ECX` to be held (the `m_entities` base temp or an earlier
  `thisarg` `lea` tuple) at that point. Clean probe variants (single
  `FindEntityInline` lookup, direct lookup expansion, pointer/reference/array/
  struct temp, inline helpers, direct body expansion, literal forms and flag
  sweeps) all collapse to the same `EAX/ECX/EDX` C2 output; no clean source
  form reproduces the reference rotation without breaking the matched prefix.
- Verification at this build: rows `0x401450`, `0x4264E0` at **100.00%**,
  `0x4205C0` at **99.78%** (two-reload order tie above), `0x413930` at
  **97.24%**; `datacmp` **504 variables / 0 issues**; `verexp` empty (exit 0);
  `.text` parity checked (accepted == analysis); `update_html.py` wrote
  `ENGINE.html`, `ENGINE_full.html` and refreshed `index.html`. (Concurrent unrelated `SERVER` class refactoring in
  `ENGINE_SERVER_TYPES.h`/`g01_*` temporarily reports 15 vtables with 5
  mismatches; before that concurrent header change the target had 13/13
  vtables at 100%.)

## `$CRT_CPP_Initializer(14)` / `SERVER::~SERVER` (2026-12-26)

- `$CRT_CPP_Initializer(14)` (`0x41E320`, the compiler-generated `g_server`
  atexit thunk) now matches **100.00%** (was 50.00%). The reference thunk is
  `mov ecx, g_server; jmp 0x41E760`, so the jump target needed a catalogue
  marker: added `FUNCTION: ENGINE 0x0041E760 SYMBOL` with the PDB name
  `??1SERVER@@QAE@XZ`. `SERVER::~SERVER` itself is now catalogued and matches
  **100.00%** (61 bytes).
- Root cause of the old thunk diff: the compiled `SERVER` destructor was the
  compiler-generated SEH cleanup form because `ENGINE_BASE::~ENGINE_BASE` was
  declared out-of-line in `ENGINE_SERVER_TYPES.h`, preventing VC6 from
  inlining the embedded API member destructors. Guarding that declaration
  with `SD1_INLINE_BASE_DESTRUCTORS` (already defined in `g01_server.cpp` and
  `g01_globals.cpp`) makes the implicit member destructors inline and
  dead-store-eliminate their derived vtables, reproducing the reference body:
  stores to `ENGINE_BASE`, `SERVER_MOVIE_API_BASE`, `ISoundApi`, `IRenderApi` and
  `ICoreApi` vtables, then `add ecx, 0x824; jmp ENGINE_IDF::~ENGINE_IDF`.
- Folded-stub marker remaps required by this rebuild: `0x410B70` →
  `_ENGINE_TraceLog` (the log/stub group at recomp `0x418620`) and `0x411C10`
  → `?GetAnimTime@ICoreApi@@UAEMM@Z` (folded with
  `ISoundApi::GetMusicProgress` at recomp `0x402630`). With these, all 15
  catalogued vtables are 100% and Implemented is **545/545**.
- Naming recheck: no reference string names the thunk or destructor; the thunk
  is the compiler-emitted atexit destructor for `g_server`, and the canonical
  `SERVER::~SERVER` / `??1SERVER@@QAE@XZ` names remain.
- Verification: `reccmp --nolib` **Accuracy 89.09% / Progress 89.09%**,
  Implemented **545/545**, 15/15 vtables 100%, `datacmp --all --verbose`
  **504 variables / 0 issues**, `.text` parity **0x2b1ca bytes on both
  sides**, `update_html.py ENGINE` wrote `ENGINE.html`, `ENGINE_full.html`
  and refreshed `index.html`.

## CollisionWorld::TestObject (2026-12-27)

- `CollisionWorld::TestObject` (`0x4066C0`) is raised from **30.83%** to
  **36.07%**. REA (`ref/rea/ida/ENGINE/asm/4066C0.asm`, pseudocode
  `4066C0.c`) confirms the full body: transform `g_collisionQuery` origin and
  rotation rows by the object rotation/position, compute the three slab plane
  distances, walk the sector node stack, skip duplicate face hits from
  `m_scanStart`, reject triangles with all vertices past any plane, run the
  inlined three-plane polygon clip (`dA`/`dB` crossing, two-boundary insert,
  final epsilon filter), and write `m_objectId`/`m_faceIndex` hits with the
  `(m_flags & 4)` early exit.
- Source shape changes that align VC6 codegen with the reference: the object
  position is kept in a local `float position[3]`, `objectId` is cached from
  `obj->m_id` before the traversal (so the early transform uses `eax` for
  `obj` instead of pushing `edi` and keeping it live), the face-hit write
  uses a local `CollisionHit *hit`, and the clip code is inlined in
  `TestObject` with `normalY = normal[1]` plus explicit per-branch scratch
  arrays (`delta0`/`delta1`, `scaled0`/`scaled1`, `scaled`, `p0`/`pw`/`point`).
  The scratch arrays make VC6 emit the reference-sized `0x5a8` frame with the
  polygon array at `esp+0xf8` and the node stack at `esp+0x1b8`; the reference
  `position` Y/Z spill slots (`0x40`/`0x44`) and the remaining scalar
  spill-slot order/register allocation still differ.
- Residue: below 100 through VC6 x87/integer live-range and stack-slot pack
  tie-breaks, plus the missing Y/Z spill of the object position in the setup
  block (reference stores `posY`/`posZ` before the first rotation row while our
  build keeps them in x87). Every branch, plane test, clip branch, hit write
  and traversal step is present; no behavioral omission found.
- Naming recheck: the canonical decorated symbol is
  `?TestObject@CollisionWorld@@QAEPAXPAUCollisionObject@@@Z`; reference
  strings do not name the method or parameter, so `obj` and the existing field
  names remain.
- Verification (RTM build): `build.ps1 -Target ENGINE`, `reccmp --nolib`
  **Accuracy 98.95% / Progress 98.95%**, Implemented **545/545**,
  TestObject **36.07%**, `datacmp --all --verbose` **502 variables / 0
  issues**, `update_html.py ENGINE` wrote `ENGINE.html`, `ENGINE_full.html`
  and refreshed `index.html`.

## CollisionWorld::Query (2026-12-27)

- `CollisionWorld::Query` (`0x4074D0`) now has the verified reference control
  flow: the `(flags & 3) == 1` handle loop dereferences `LAYER::GetEntity`
  directly without the old null check; the else branch reloads
  `g_server.m_layerPtrs[layerIndex]` per iteration, walks the filter list
  with pointer increments, and selects the second filter with a
  `switch (filterKind)` (`8` = `m_filterIdB`, `0x10` = `m_id`, `0x18` =
  `m_filterIdC`). `TestObject` is still called before the `(flags & 4)` early
  exit check.
- Source shape matching VC6: the rotation matrix is computed in column order
  (`m00`, `m10`, `m20`, `m01`, `m11`, `m21`, `m02`, `m12`, `m22`), corners and
  rotation rows use a POD `GAME_VECTOR`/`MakeCollisionVector` assignment
  so the reference stack vector temporaries and copy ordering are reproduced,
  and the distance check copies `obj->m_position` through a local
  `GAME_VECTOR` before subtracting `origin`. `CollisionQueryState`'s
  corner/rotation-row members are `GAME_VECTOR` (layout-preserving,
  with the existing padding fields; no dynamic initializer added). The
  final return uses an explicit zero-count guard before returning the hit
  buffer, reproducing the reference `mov [outCount],eax` / `neg eax` /
  `sbb eax,eax` epilogue; the mode-1 loop reads a local handle snapshot, the
  matched-handle scan indexes `handles[foundIndex]`, and `earlyExit` is a
  boolean predicate.
- Residue: Query matches **73.07%** raw, not effective (up from 70.18%). The
  remaining diff is a VC6 register-allocation tie: the reference keeps
  `origin` in `ebx`, `handles` in `esi`, `this`/object in `ebp`, and its
  `this`/`layerIndex` local slots at `[esp+0x30]` / `[esp+0x2c]`; our build
  picks a cyclic register permutation (`edi`/`ebx`/`ebp`/`esi`, with those
  two local slots swapped), which also moves loop-reload instructions in the
  diff. Instruction set, operands and branch structure otherwise match; no
  functional difference.
- Report: Accuracy/Progress **98.25% / 98.25%** for `ENGINE`, Implemented
  **545/545**, Query **73.07%**, `datacmp` **502 variables / 0 issues**,
  `verexp` empty, `.text` parity **0x2f5da bytes on both sides**.

## LAYER::ProcessInput (2026-12-26)

- `LAYER::ProcessInput` (`0x414190`, 570 bytes) matches **100.00%**. REA
  (`ref/rea/ida/ENGINE/asm/414190.asm`) confirms the mode-0 dispatch: three
  range checks and the exclusive-entity `ProcessMessage` call, followed by two
  watcher-loop copies selected by `m_watcherLimit` (`< 0` passes every watcher;
  `>= 0` requires `watcher->m_limit < m_watcherLimit`). Each iteration checks
  `m_stopFlag`, validates the watcher id (`m_entityCount`, handle range
  10..0x27ff, `m_handleMap`, index bounds, non-null `m_entities[index]`) and
  re-indexes `m_entities[m_handleMap[id]]`; missing/invalid watchers are
  compacted out by swapping the last watcher into the found slot.
- Source shape: the branch order (`m_watcherLimit < 0` first), `while (i < watcherCount)`
  loop with `++i; watcherCount = m_watcherCount;` at the bottom, inline
  `ValidateEntityInline(id)` (validation predicate plus the re-indexed entity
  reload that preserves the double null test) and inline
  `RemoveWatcherInline(id)` (the `if (watcherCount > 0)` guard plus the swap loop)
  reproduce the reference instruction stream and register allocation
  (`edx` counter, `ecx` predicate `watcherCount`, `esi` this, `ebx` watcher base, `ebp`
  index, `edi` watcher id).
- Naming recheck: the canonical decorated symbol
  `?ProcessInput@LAYER@@QAEHHHH@Z` and parameter order are unchanged; reference
  strings do not name the function parameters, so `message`, `wParam`,
  `lParam`, `m_watcherLimit`, `m_stopFlag`, `m_watchers` and `m_entityCount`
  remain. `ValidateEntityInline` is a local inline helper mirroring the
  reference's expanded validation/reload sequence.
- Verification: `reccmp --nolib` ENGINE **Accuracy 97.94% / Progress 97.58%**,
  Implemented **543/545**, ProcessInput **100.00%**, `datacmp --all --verbose`
  **502 variables / 0 issues** (RTM back end, `SD1_TC=rtm`).

## GEOMETRY::DrawInstanceSimple (2026-12-26)

- `GEOMETRY::DrawInstanceSimple` (`0x410860`) is raised from 38.24% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/410860.asm`; Ghidra
  `410860.c`) confirms the null/record-index guards, `m_flags |= 0x2000`,
  animated `m_animIndex = 0` reset and `GetFrameCount` render loop, and the
  `0x40` `DrawMesh` fallback.
- Source shape: a single `return 1;` after `if (instance->m_flags & 2) { ... }
  else if (instance->m_flags & 0x40) { ... }` (true-first, shared return) makes
  VC6 shrink-wrap `push ebx` after the two early-return checks, test the stored
  flags directly in `ebx`/`al`, and duplicate the return epilogue into both
  branches exactly as the reference does. Direct `instance->m_flags` accesses
  and calling the existing `GetFrameCount` (instead of a local `animation-set view`)
  reproduce the reference `mov ebx,[eax+0xc]`/`or bh,0x20` and inlined
  `GetFrameCount` index math.
- Naming recheck: the canonical symbol
  `?DrawInstanceSimple@GEOMETRY@@QAEHPAUENGINE_GEOM_INSTANCE@@@Z` confirms the
  class, return type and `ENGINE_GEOM_INSTANCE *` parameter; reference strings
  do not name the method or parameter, so `instance`/`drawCount` remain.
- Verification: `reccmp --nolib` target **100.00%**, `datacmp --all --verbose`
  **504 variables / 0 issues**.

## LAYER::SetChainField (2026-12-26)

- `LAYER::SetChainField` (`0x415AB0`, 175 bytes) is raised from 37.68% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/415AB0.asm`) confirms the
  `field >= 0x20` early return, `Build_ChainList(rootId)`, the chain loop with
  node validation, and the mode switch (`0` assign, `1` bitwise OR, `2`
  bitwise AND) on `node + 4 + field * 4`.
- Source shape: the loop tests `m_chainCount` inline, validates each id via
  `IsValidNode` followed by the `m_nodes[m_handleMap[id]]` re-index and caller
  null check (preserving the reference's double node-null test), and uses a
  `switch (mode)` so VC6 emits the reference `sub ecx,0; jz; dec ecx; jz;
  dec ecx; jnz` dispatch and hoists the chain count/value registers.
- Naming recheck: the canonical symbol is
  `?SetChainField@LAYER@@QAEHJHKH@Z`; reference strings do not name the method
  or parameters, so `rootId`, `field`, `value` and `mode` remain.
- Verification: `reccmp --nolib` SetChainField **100.00%** (65/65 instructions,
  type 1); `method_queue.py refresh` removes the row from the queue.

## ENGINE_3D_RENDERER::ApplyCamera (2026-12-26)

- `ENGINE_3D_RENDERER::ApplyCamera` (`0x41BC40`) is raised from 89.37% to
  **93.02%**. REA (`ref/rea/ida/ENGINE/asm/41BC40.asm`) confirms the rotation
  matrix build, the `useMatrix` branch swapping orientation/matrix values, the
  position delta and the view-to-clip matrix products.
- Source shape: the c00..c03 rows use the reference's sequential `+=` form
  (the flat expression form reorders those terms in VC6), the c10..c23 rows
  stay flat, and the global tail starts with `g_clipM00 = c00` so the
  reference's c01 stack spill and reuse of argument slots are reproduced.
  Ordering the `matrix->m4[...]` writes as `m4[0][0], m4[1][0], m4[2][0],
  m4[0][1]` makes VC6's stack-slot coloring match the reference
  (`r00`/`r01`/`r10` in `esp+4`/`esp+8`/`esp+c`) and reproduces the
  `useMatrix` branch instruction-for-instruction.
- Remaining residue: the c01 third product uses `fld view[0]; fmul
  orient[1]` where the reference uses `fld orient[1]; fmul view[0]` (same
  commutative multiply), and VC6's scheduler places/orders the integer global
  load/store moves differently across the c20..c23 x87 tail (all x87
  arithmetic, member stores, stack slots and branch code match exactly).
  Expression-form probes (`+=`, parentheses, mixed grouping), declaration
  moves and global-order permutations preserve the x87 stream only for the
  current shapes; the scheduler residue is a priority/index tie in
  `c2/sched` (`sched_compute_priorities`/`sched_ready_insert`), as in
  `UpdateCamera`. Behaviour is identical; `datacmp` reports 0 issues.
- Naming recheck: the canonical symbol is
  `?ApplyCamera@ENGINE_3D_RENDERER@@QAEXMMMMMMPAUGAME_MATRIX@@H@Z`;
  the reference has no strings naming the method or its parameters, so
  `ApplyCamera`, the positional `posX/posY/posZ/angleX/angleY/angleZ` names,
  `matrix` and `useMatrix` remain.
- Verification: `reccmp --nolib` ApplyCamera **93.02%** (280/301
  instructions), ENGINE Accuracy/Progress **97.97% / 97.61%**, Implemented
  **543/545**, `datacmp --all --verbose` **502 variables / 0 issues**;
  `update_html.py ENGINE` refreshed the canonical and full reports and the
  index.

## CSOUND::ControlMusic (2026-12-26)

- `CSOUND::ControlMusic` (`0x4246B0`, 211 bytes) is raised from 37.50% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/4246B0.asm`) confirms the entry
  guard (`m_musicDisabled || !m_basicAudio` -> shared `return 0` epilogue),
  `value == -1` clearing `m_musicLoop`, `value == 0` stopping `m_mediaControl`
  and clearing the three music flags, the non-fading start path, and the
  fading path that computes `m_musicFadeRemaining / value`, queries the
  current volume through the same stack slot, adjusts it by
  `(int)(-8000.0f / fscaled)` and writes it back.
- Source shape: combining the disabled/basic-audio checks into one early
  return restores the shared failure epilogue; laying out the `value == -1`,
  `value == 0`, `!m_musicFading` and fade paths as linear early returns
  reproduces the reference branch order and block layout; reusing one
  `long volume` local for the scaled count and `get_Volume` target removes
  the zero-initialization store and matches the reference stack-slot reuse.
- Naming recheck: the canonical symbol is
  `?ControlMusic@CSOUND@@QAEHH@Z`; reference strings do not name the method
  or parameter, so `ControlMusic` and `value` remain.
- Verification: `reccmp --nolib` ControlMusic **100.00%**, ENGINE
  Accuracy/Progress **90.62%**, Implemented **545/545**, `datacmp --all
  --verbose` **504 variables / 0 issues**, `verexp` empty, vtables **15/15
  100%**, `.text` parity **0x2b34a bytes on both sides**.

## CSOUND::StopAllVoices (2026-12-26)

- `CSOUND::StopAllVoices` (`0x423770`, 113 bytes) is raised from 37.11% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/423770.asm`) confirms the entry
  guard on `m_dsound`, the descending `0x300` outer and `0x10` inner loops
  over `SOUND_ENTRY::m_buffers`, the `Stop()` plus release-until-zero
  loop per non-null buffer, and the final `m_dsound->Release()` with
  `m_dsound = NULL`.
- Source shape: pointer-walking `do`/`while` loops with countdown locals
  produce the reference `lea ebx,[ebp+0x48cc]`, `add ebx,0x220` and `dec`
  loop counters; a `do { } while ((*buffers)->Release() != 0)` form emits
  the single rotated `test`/`jnz` release loop; keeping one `result` local
  over the `if (m_dsound)` block yields the shared epilogue with `je` over
  the body and `eax = 0` on the null path.
- Naming recheck: the canonical symbol is
  `?StopAllVoices@CSOUND@@QAEKXZ`; reference strings do not name the method,
  so `StopAllVoices` remains.
- Verification: `reccmp --nolib` StopAllVoices **100.00%**, ENGINE
  Accuracy/Progress **91.11%**, Implemented **545/545**, `datacmp --all
  --verbose` **504 variables / 0 issues**; `method_queue.py refresh` removes
  the row from the queue.

## LAYER::Link (2026-12-26)

- `LAYER::Link` (`0x415120`, 610 bytes) is raised from 40.00% to **100.00%**.
  REA (`ref/rea/ida/ENGINE/asm/415120.asm`) confirms the child and parent node
  lookups with their double node-null tests, the parent-child link when the
  parent has no child, the sibling-chain walk with the `0x400` chain limit and
  `g_strInfinityCycle` throw, and both catch handlers.
- Source shape: all four lookups use `FindNodeInline` backed by `IsValidNode`
  plus the `m_nodes[m_handleMap[handle]]` re-index, preserving the reference's
  predicate and caller node-null tests; the chain walk uses
  `m_chain[m_chainCount++]` with `cur->u.f.nextSibling` directly so the
  reference reloads the sibling handle after the store; the first-child path
  ends in its own `child->u.f.nextSibling = -1; return 1;` and the chain path
  has the same tail, which VC6 tail-merges into the shared return-1 epilogue
  with `eax` carrying `child` and the reference `edi`/`esi` allocation.
- Shared helper fix: using direct `m_entityCount` accesses in `IsValidNode`
  (matching the reference in `Add_ChainNode`/`SetChainField`) and the
  predicate-based `FindNodeInline` also raises `LAYER::FindRoot` from 74.19%
  to **99.21%** without changing the 100.00% `Add_ChainNode` and
  `SetChainField` rows.
- Naming recheck: the canonical symbol is `?Link@LAYER@@QAEHJJ@Z`; reference
  string `"LAYER::Link(long child_id,long parent_i"` confirms `Link`,
  `child_id` and `parent_id`.
- Verification: `reccmp --nolib` Link **100.00%**, ENGINE Accuracy/Progress
  **91.26%**, Implemented **545/545**, `datacmp --all --verbose` **504
  variables / 0 issues**, `.text` parity `0x2b3da` bytes on both sides;
  `method_queue.py refresh` removes the row from the queue.

## GEOMETRY::GetBounds (2026-12-26)

- `GEOMETRY::GetBounds` (`0x410650`, 88 bytes) is raised from 34.48% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/410650.asm`; Ghidra
  `410650.asm`) shows the signed index guard returning `g_f_zero`, a `0x13C`
  stride record lookup with the bounds block based at `record + 0x10`, two
  12-byte vector copies to `outA`/`outB`, and the radius return loaded from
  `record + 0x28`. The reference `push esi`/`pop esi` pair and register roles
  come from the two POD vector assignments, not from a loop.
- Source shape: a local bounds view (`CVECTOR m_boundsA`,
  `CVECTOR m_boundsB`, `float m_radius`) over the record's seven existing
  float fields, with the two `reinterpret_cast<CVECTOR *>` vector
  assignments, reproduces the reference instruction sequence and scheduling
  exactly.
- Naming recheck: the canonical symbol is
  `?GetBounds@GEOMETRY@@QAEMHPAM0@Z`; no reference string names the method or
  its parameters, so `index`/`outA`/`outB` remain semantic, and the local
  bounds view fields follow the existing `m_boundsA`/`m_boundsB`/
  `m_boundsRadius` naming in `ENGINE_CORE_API`.
- Verification: `reccmp --nolib` GetBounds **100.00%**, ENGINE
  Accuracy/Progress **91.58%**, Implemented **545/545**, `datacmp --all
  --verbose` **504 variables / 0 issues**, `.text` parity **0x2b36a bytes on
  both sides**; `method_queue.py refresh` removes the row from the queue.

## GeometryScaleVector (2026-12-26)

- `GeometryScaleVector` (`0x405C30`, 63 bytes) is raised from 33.33% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/405C30.asm`) confirms the three
  single-precision divisions `in[i] / scale` evaluated in x, y, z order,
  spilled to the three result stack slots, copied to `out`, and `out`
  returned.
- Source shape: materializing the result in a `GeometryVec3 scaledVector` local and
  copying it through a `reinterpret_cast<GeometryVec3 *>` matches the existing
  `GeometryNegateVector`/`GeometrySubtractVector` pattern and reproduces the
  reference stack slots, x/y copy scheduling between the z divide and its
  `fstp`, and register allocation exactly.
- Naming recheck: the canonical symbol is
  `?GeometryScaleVector@@YIPAMPAMPBMM@Z`; no reference string names the
  function or parameters, so `out`/`in`/`scale` remain semantic.
- Verification: `reccmp --nolib` GeometryScaleVector **100.00%**, ENGINE
  Accuracy/Progress **91.73%**, Implemented **545/545**, `datacmp --all
  --verbose` **504 variables / 0 issues**, `.text` parity **0x2b3ba bytes on
  both sides**; `method_queue.py refresh` removes the row from the queue.

## ENGINE_LIGHT_CACHE::RemoveLight (2026-12-27)

- `ENGINE_LIGHT_CACHE::RemoveLight` (`0x416530`, 369 bytes) now matches the
  reference at **100.00%**. REA (`ref/rea/ida/ENGINE/asm/416530.asm`) confirms
  the negative-id fast exit, `count` decrement, backwards `FreeData` loop over
  `ids[id]`, conditional item delete, free-slot scan, and items/ids compaction;
  the trace strings `"RemoveLight(long Layer_code, long id)"` and
  `"RemoveLight(long Layer_code, long id < 0)"` confirm the parameter names.
- Return type correction: the function is **void**, not `int`. The reference
  epilogue leaves `eax` untouched, so the leftover `eax` from the prologue
  `test eax, eax` (negative `id`) or the final `mov eax, [ecx]` (stored
  `ids[id]`) is not a return value; Ghidra also reports the function as
  `void`. The catalogue symbol is updated from
  `?RemoveLight@ENGINE_LIGHT_CACHE@@QAEHHH@Z` to
  `?RemoveLight@ENGINE_LIGHT_CACHE@@QAEXHH@Z`.
- Source shape: `if (id >= 0)` inside the `try`, direct
  `clusters[Layer_code]` expressions with no local `lightId` (the delete
  condition and `delete` use `clusters.items[clusters.ids[id]]`, and the
  final update stores `ids[freeSlot] = ids[id]` before clearing `ids[id]`),
  `count--` before `i = count`, the `i > ids[id] - 1` loop, and the left-to-
  right free-slot `while` reproduce the reference frame (`sub esp, 0x10`),
  register allocation and instruction schedule exactly.
- Verification: `reccmp --nolib` RemoveLight **100.00%**, ENGINE
  Accuracy/Progress **98.04%**, Implemented **545/545**, `datacmp --all
  --verbose` **502 variables / 0 issues**, `.text` parity **0x2f59a bytes on
  both sides**; `method_queue.py refresh` removes the row from the queue.


## LAYER::AllocSlot (2026-12-27)

- `LAYER::AllocSlot` (`0x411F40`, 1607 bytes) is raised from 41.73% to
  **89.43%**. REA (`ref/rea/ida/ENGINE/asm/411F40.asm`) confirms the
  0x200/10000 special-priority branches, the lower-priority insertion scan,
  the equal-priority `prev` scan, and the greater-priority slot placement.
- Reference control-flow shape: the init guard runs only for non-0x200,
  non-10000 priorities, then the 0x200 and 10000 early-return paths are
  separate guards, leaving the general priority path last. This reproduces the
  reference `cmp 0x200`/`cmp 10000` block layout and redundant 10000 check.
- Source shape mirrors the reference statement order: the new lower-priority
  slot stores `m_first`, `m_last`, then `m_used` and returns `m_last`; the
  equal-priority path mirrors `m_first`/`m_last` placement and returns
  `m_last`; both entity-slot loops post-increment `m_first`/`m_last`; the
  10000 path sets `m_slots[0].m_first = 0` before the `m_used` check. Binding
  the active-block destination to a local `toIndex` before calling
  `MoveEntitySlot` aligns the inlined `m_entities`/`toIndex` registers with
  the reference (`edx`/`eax`), and iterating the lower-priority scan from
  `m_currentPriority` aligns the main branch's register allocation.
- Residue (compiler tie-break): the inlined `MoveEntitySlot` active-block
  tails forward `toIndex` to the `m_issued` store instead of reloading
  `m_issued` and incrementing it after the inline stores (two instructions
  per active copy, shifting relative jump offsets). Equal/greater-priority
  paths also retain register/scheduling tie-breaks in the zero-constant
  handling and slot-base pointers. All control flow, loops and handlers are
  functionally complete.
- Verification: `reccmp --nolib` AllocSlot **89.43%**, ENGINE report
  refreshed; `method_queue.py done ENGINE:0x411f40` marks the row complete.

## FontTexturePage::Load (2026-12-26)

- `FontTexturePage::Load` (`0x40CDD0`, 727 bytes) now matches the reference
  at **100.00%**. REA (`ref/rea/ida/ENGINE/asm/40CDD0.asm`; Ghidra `40CDD0.c`)
  confirms the GDI font creation (`ANTIALIASED_QUALITY`, `VARIABLE_PITCH`,
  flag bit 2 = 700 weight, flag bit 0 = italic), the 32..255 area scan, the
  `sqrt`/`floor`/`g_d_one`/`__ftol` side computation, the highest-set-bit
  power-of-two rounding, the single-page vs multi-page atlas loop with the
  four-page failure path, and the `m_glyphs` 0x500-byte clear.
- Source shape matching the reference: the CreateFont style arguments are
  computed into locals with `if/else` branches (`italic` from
  `(byte)flags & 1` first, then `weight` from `flags & 2` with 700/0).
  This produces the reference flag setup (`and ecx, 0FFh; and ecx, 1`) and
  the `pointSize`/`flags` callee-saved register assignment (`EBX`/`ESI`);
  the literal `(byte)flags & 1` temporary instead byte-restricts the
  parameter range and pins it to `EBX`. `str[1] = 0` precedes
  `ZeroMemory(&size, sizeof(size))`, which matches the reference store order
  and immediate byte zero without promoting the zero constant across the
  CreateFont call. The area scan accumulates `size.cx * size.cy` (VC6 emits
  the reference `mov eax, [size.cy]; imul eax, [size.cx]` operand order),
  and the remaining factor/atlas structure matches the reference.
- Naming recheck: the canonical symbol
  `?Load@FontTexturePage@@QAEHPBDHH@Z` confirms the class, `int` return,
  `const char *` and two `int` parameters; no reference string names them,
  so `faceName`/`pointSize`/`flags` remain semantic.
- Verification: `reccmp --nolib` Load **100.00%** (ENGINE report refreshed),
  `datacmp --all --verbose` **502 variables / 0 issues**, `verexp` empty;
  `method_queue.py refresh` removes the row from the queue.

## FontTexturePage::DrawGlyph (2026-12-26)

- `FontTexturePage::DrawGlyph` (`0x40D210`, 694 bytes) is raised from 35.88% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/40D210.asm`; Ghidra `40D210.asm`)
  confirms the device/range checks, texture-handle flush through
  `BindTexture`, `m_uv`/`m_glyphRectTemp` copy plus `OffsetRect`, the four
  rejection and four edge-clamp tests with `fidiv` atlas scaling, and the
  six-vertex `DrawPrimitive` submission.
- Source shape: access `m_glyphs[ch]` directly instead of keeping a glyph
  pointer local (restores the `lea eax,[edi+edi*4]` / `[ebp+70h]` /
  `[ebp+60h]` indexing); model the glyph's first four floats as
  `ENGINE_GDIFONT_UV m_uv` so `m_uv = m_glyphs[ch].m_uv` emits the reference
  dword-by-dword struct copy; drop the eight float coordinate/texture locals
  so the vertex writes stay in x87/direct form with no spill frame; and group
  the six `m_x`/`m_y` assignments before the six `m_u`/`m_v` assignments to
  reproduce the reference scheduler order (`push` placement, temp slots
  `[esp+0x28]`/`[esp+0x30]`, recalculated `lea`/`fidiv` order and final call
  sequence instruction-for-instruction).
- Naming recheck: the canonical symbol `?DrawGlyph@FontTexturePage@@QAEHEHH@Z`
  confirms the class, `int` return, `unsigned char` character and two `int`
  coordinates; no reference string names the method or parameters, so
  `ch`/`x`/`y` remain semantic and `ENGINE_GDIFONT_GLYPH::m_uv` matches the
  existing `ENGINE_GDIFONT_UV` layout.
- Verification: `reccmp --nolib` DrawGlyph **100.00%**, ENGINE
  Accuracy/Progress **92.44%**, Implemented **545/545**, `datacmp --all
  --verbose` **505 variables / 0 issues**, `verexp` empty, vtables **100%**,
  `.text` parity **0x2b4fa bytes on both sides**; `method_queue.py refresh`
  removes the row from the queue.

## LAYER::RemoveCamera (2026-12-26)

- `LAYER::RemoveCamera` (`0x414BE0`, 148 bytes) is raised from 37.25% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/414BE0.asm`) confirms the
  camera-count/slot/mapped-index guards, the forward shift of the packed
  `0x61`-byte `m_cameras` records, the `m_cameraIndexMap` rebuild, and the
  trailing slot clear and count decrement.
- Source shape: obtain the mapped index through `GetCameraIndexBySlot(slot)`
  and test it for `< 0`, so VC6 inlines the shared guard chain and reproduces
  the reference layout (shared return block before the shift loop and
  `jl` into the loop); iterate with `i < m_cameraCount - 1` directly instead
  of a cached `last` local, so the back-edge reloads `m_cameraCount`, and
  decrement `m_cameraCount` in place.
- Naming recheck: the mangled symbol `?RemoveCamera@LAYER@@QAEHH@Z` confirms
  the class, `int` return and single `int` slot parameter; no reference string
  names the method, so the canonical semantic names remain.
- Verification: `reccmp --nolib` RemoveCamera **100.00%**, ENGINE
  Accuracy/Progress **92.49%**, Implemented **545/545**, `datacmp --all
  --verbose` **505 variables / 0 issues**, `.text` parity **0x2b4fa bytes on
  both sides**; `method_queue.py refresh` removes the row from the queue.

## LAYER::AddWatcher (2026-12-26)

- `LAYER::AddWatcher` (`0x4143D0`, 152 bytes) is raised from 36.73% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/4143D0.asm`) confirms the watcher
  count cap (`< 256`), handle/entity validation, `m_flags2 |= 1`, duplicate
  watcher scan, append of `m_id`/`m_limit`, and trailing count increment.
- Source shape: resolve the entity slot through `GetHandleSlot(handle)` and
  test `< 0` so VC6 inlines the shared handle/index guard chain and places the
  early-return epilogues exactly as the reference does; loop directly with
  `for (int i = 0; i < watcherCount; ++i)` (no outer `if (watcherCount > 0)`, which added a
  duplicate test), and increment `m_watcherCount++` in place so the reference
  reloads the count before storing it.
- Naming recheck: the mangled symbol `?AddWatcher@LAYER@@QAEHHH@Z` confirms
  the class and `int AddWatcher(int, int)` signature; `API_BASE_CON::SetWatcher`
  (`0x402950`) passes its handle and limit arguments straight through, and no
  reference string names the method, so the canonical semantic names remain.
- Verification: the compiled body is byte-identical to the 152-byte reference
  function; `reccmp --nolib` AddWatcher **100.00%**, ENGINE Accuracy/Progress
  **92.62%**, Implemented **545/545**, `datacmp --all --verbose` **505
  variables / 0 issues**; `method_queue.py refresh` removes the row from the
  queue.

## CSOUND::SetSoundParam (2026-12-27)

- `CSOUND::SetSoundParam` (`0x4237F0`) is raised from **72.15%** to
  **87.41%**. REA (`ref/rea/ida/ENGINE/asm/4237F0.asm`, Ghidra dump) confirms
  the dsound / `m_soundDisabled` guard, signed `soundIdx = id & 0xFFFF` /
  `sub = id >> 16` extraction, the 3/0/1/2 switch, the 2D
  `SetPan`+`SetVolume` path, and the 3D volume-distance and pan-angle path.
- Source-shape fixes from the reference and VC6 codegen: keep the reference
  case order `3, 0, 1, 2` with `return 1` trailing after the switch (the
  default epilogue is shared at the end); initialize `soundIdx` from `value`
  with `sub` assigned in the negative branch (this makes VC6 place the 3D
  argument-slot temporaries and x87 expression order as the reference does);
  let the case-0 branches fall through to one outer `return 1`; declare `vol`
  after `dist` so VC6 emits the reference `fstp`/`fld` distance compare; keep
  a single post-clamp `SetPan(newPan)` call so VC6 tail-duplicates the call
  into the two reference paths (`mov eax, 0x2710; push eax`). The positional
  path copies the three source floats into `pc[3]`, stores them to
  `m_pos[3]`, uses `atan(axis2Dot / axis1Dot)`, and clamps volume/pan with
  the reference `if (vol > 0) ... else if (vol < -10000) ...` shape.
  `g03_sound.h` keeps the `m_x`/`m_y`/`m_z` fields with the
  layout-preserving `m_pos[3]` union view.
- Naming recheck: the canonical symbol
  `?SetSoundParam@CSOUND@@QAEHIHH@Z` confirms the method and
  `(unsigned int, int, int)` signature; no reference string names the method
  or its parameters, so the semantic `id`/`type`/`value` names remain.
- Remaining residue is a VC6 global register-allocation tie-break: the
  reference keeps `id` in `ecx` and rematerializes `value` at each case
  (the early validation scratch uses `eax`/`edx`), while our build keeps
  `value` in `ecx` and `id` in `eax` (early scratch uses `edx`/`ebx`). That
  swap accounts for the remaining early-block and case-1/2 register
  differences and the few short branch-offset differences; no missing
  branch, statement or handler remains.
- Verification: `reccmp --nolib` SetSoundParam **87.41%**, ENGINE
  Accuracy/Progress **98.24%**, Implemented **545/545**; method queue entry
  marked done as below 100 after the residue above was recorded.

## ENGINE_LIGHT_ITEM::ApplySpecular (2026-12-27)

- `ENGINE_LIGHT_ITEM::ApplySpecular` (`0x417040`, 1272 bytes) is raised from
  34.50% to **99.51%**. REA (`ref/rea/ida/ENGINE/asm/417040.asm`, Ghidra
  `417040.c`) confirms the range/distance rejection, CVECTOR-based light and
  per-submesh delta transforms, per-vertex normal dot and squared-distance
  specular attenuation with `expHalf = (exponent + 1.0) * -0.5`, direct
  `groups[groupIndex]` record append with the 256-entry capacity growth,
  colour accumulation/clamping, and the trailing `0x2000000` vertex mark,
  `0x20` submesh mark and `g_lightPassCounterB` increment.
- Source shape recovered from the reference instruction stream: use
  `CVECTOR` for `lightLocal`, `localPos`, `baseColor` and the two subtraction
  temporaries (`subDelta` / `localDelta`), keep the base-colour CVECTOR
  assignment copy, use `g_d_zero`/`g_d_one` rather than double literals, and
  access `groups[groupIndex]` directly after calls. The reference reads the
  attenuation limit from the .data global at `0x4373D4`; add
  `g_lightMinAttenuation = 0.0039215689f` next to `g_lightColor2Scale`, use it
  only in ApplySpecular, and catalogue it in `reccmp/annotations/ENGINE.cpp`.
- Inline asm used for the reference hand-written x87 blocks: the per-vertex
  inlined `fyl2x`/`f2xm1`/`fscale` power sequence and the colour accumulation
  block containing the six direct 32-bit `fistp dword` conversions. Both
  blocks emit the reference instruction sequence.
- Naming recheck: the canonical symbol
  `?ApplySpecular@ENGINE_LIGHT_ITEM@@QAEXHPAUENGINE_LAYER_NODE@@@Z` confirms the
  class and `(int, ENGINE_LAYER_NODE *)` signature; the first argument is unused
  in the reference body, and no reference string names the method or its
  parameters.
- Remaining residue is a single compiler scheduling tie-break, not missing
  logic: the prologue save pair `push edi; mov [this], ebx` is scheduled
  after the `dx/dy/dz` FPU differences in our build and four FPU
  instructions later in the reference. Every other instruction, the `0x78`
  EBP frame, stack slot layout and all branch targets match; no missing
  branch, statement or handler remains.
- Verification: `reccmp --nolib` ApplySpecular **99.51%**,
  ENGINE Accuracy/Progress **98.82%**, Implemented **545/545**;
  `datacmp --all --verbose` **502 variables / 0 issues**; method queue entry
  marked done as below 100 after the residue above was recorded.

## CSOUND::LoadSound (2026-12-26)

- `CSOUND::LoadSound` (`0x422E80`, 703 bytes) is raised from 30.08% to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/422E80.asm`; Ghidra `422E80.c`)
  confirms the logging branch, the negative-variant plain `%s.wav` filename
  versus the numbered `%s%d.wav` form, the nested RIFF/fmt/data chunk descent,
  the single reused MMCKINFO for fmt and data, the wave-format read and
  ascend, and the buffer create/lock/read/unlock sequence with `mmioClose`
  only inside the data-chunk block after the create/lock/read chain plus the
  success path.
- Source shape: use nested `if` blocks instead of early returns so the open
  and chunk-descent failures share the final `return 0` epilogue; drop the
  memsets on the two MMCKINFO locals (the reference only writes `fccType` and
  `ckid`), reuse one `chunk` for the fmt and data chunks, and access
  `m_sounds[m_currentSound]` and `chunk.cksize` directly instead of keeping
  `entry`/`ckSize` locals. Those locals forced a larger frame and put `ckSize`
  in a stack slot; removing them restores the reference `0x138` frame and the
  EBX/EBP roles (including the local `push ebp`/`pop ebp` save around the
  buffer creation). The lock out-parameters stay uninitialized before `Lock`.
- Naming recheck: the canonical symbol `?LoadSound@CSOUND@@QAEHH@Z` confirms
  the class and `int` argument/return; no reference string names the method
  or parameter, so `variant` remains semantic.
- Verification: `reccmp --nolib` LoadSound **100.00%**, ENGINE
  Accuracy/Progress **92.75%**, Implemented **545/545**, `datacmp --all
  --verbose` **505 variables / 0 issues**, `verexp` empty, vtables **100%**,
  `.text` parity **0x2b4ca bytes on both sides**; `method_queue.py refresh`
  removes the row from the queue.

## FontTextureCache::LoadPage (2026-12-26)

- `FontTextureCache::LoadPage` (`0x408580`, 343 bytes) is raised from 29.38%
  to **100.00%**. REA (`ref/rea/ida/ENGINE/asm/408580.asm`; Ghidra `408580.c`)
  confirms the `%s%d%d` cache key from `wsprintfA`, the existing-page scan on
  `name`, `m_faceKey` and `m_flags` with `AddRef`, the free-slot scan that
  constructs a `FontTexturePage`, `AttachDevice`, `Load`, and the failure
  cleanup that deletes the page and clears the slot, and the final `-1`.
- Source shape: access `m_pages[i]` directly instead of hoisting a local
  `FontTexturePage *page`; the local kept the page in a callee-saved register
  across `_strcmpi` and spilled `this`, growing the frame to `0x108` and
  splitting the shared `AddRef` tail. Removing the local restores the
  reference `0x104` frame, the EBX index / ESI base / EDI slot-address roles,
  and the shared AddRef tail. The previous explicit destructor call before
  `delete` is removed because the reference emits only the destructor from
  `delete`.
- Naming recheck: the canonical symbol
  `?LoadPage@FontTextureCache@@QAEHPBDHH@Z` confirms the class and
  `(const char *, int, int)` signature; no reference string names the method
  or parameters, so the semantic names remain.
- Verification: `reccmp --nolib` LoadPage **100.00%**, ENGINE
  Accuracy/Progress **92.98%**, Implemented **545/545**, `datacmp --all
  --verbose` **505 variables / 0 issues**, `.text` parity **0x2b4ca bytes on
  both sides**; `method_queue.py refresh` removes the row from the queue.

## LAYER::UpdateEntityTransform (2026-12-26)

- `LAYER::UpdateEntityTransform` (`0x413CF0`, 155 instructions) is raised from
  **33.00%** to **95.48%**. REA (`ref/rea/ida/ENGINE/asm/413CF0.asm`; Ghidra
  `413CF0.c`) confirms the handle validation (`m_entityCount`, range
  10..0x27FF, `m_handleMap` bounds, non-null `m_entities[index]`), the
  `m_flags & 0x10` guard, the owner split (`owner <= 0` computes the
  parentless matrix; otherwise a valid non-null parent at `owner < 0x2800` is
  resolved through the entity table) and the inlined `ComputeEntityMatrix`
  paths (root rotation matrix or parent-relative angle add and matrix
  multiply).
- Source shape: nested `if` guards and the `m_entities[m_handleMap[handle]]`
  re-index reproduce the reference double entity-null test; the parent path
  uses the reference `ReadOwner(entity) < 0x2800` guard plus
  `FindEntityInline(owner)` and the memory re-index two-test shape. Writing
  the inline's second bound as `0x2800 > handle` (without a cached count local)
  keeps the reference's second `cmp eax,0x2800; jge` instead of letting VC6
  CSE it against the outer guard. Naming recheck: the canonical symbol
  `?UpdateEntityTransform@LAYER@@QAEXH@Z` confirms the method and `int`
  parameter; no reference string names the parameter, so `handle` remains.
- Residue: only the inlined `ENGINE_MATRIX4::SetFromAngles` call setup VC6
  register/schedule tie remains (our build stages arguments through
  `EAX/ECX/EDX` and places the trailing `lea ecx` after the last push, while
  the reference alternates `EAX/EDX` and places `lea ecx` before the final
  push). This is the same call-setup residue already recorded for
  `LAYER::ExecuteNormal`; behaviour is identical.
- Verification: `reccmp --nolib` UpdateEntityTransform **95.48%**, ENGINE
  Accuracy/Progress **97.98% / 97.62%**, Implemented **543/545**,
  `datacmp --all --verbose` **502 variables / 0 issues**; the method remains
  below 100 and is marked done in the queue as residue.

## ENGINE::RenderGeometry (2026-12-27 closure)

- `ENGINE::RenderGeometry` (`0x418110`, 1618 bytes) is closed at **100.00%**.
  REA (`ref/rea/ida/ENGINE/asm/418110.asm`;
  `pseudocode/functions/418110.c`) confirms the alpha-scale selection,
  `GEOMETRY::GetTrack` out-parameters, submesh-scale and camera/transform
  matrix block, centre frustum distances and rejection/clip tests, transform
  loop, cull-state switch, per-submesh texture-stage setup, triangle counter
  update and indexed draw with the trailing stage-1 disable.
- Compiler-source and probe evidence for the reference inline asm:
  `MSVC6-decomp/c2/ilread/inasm_read_instruction.c` builds opcode `0x5b`
  (`fistp dword`) only from inline asm; the built-in `/QIfist` lowering in
  `c2/lower/lower_x87_tuple.c:221-232` always uses an 8-byte temporary
  (`fistp qword`). The `fnstcw`/`and 0FCFFh`/`fldcw` ... `or 300h`/`fldcw`
  precision-control pair matches the PotC `SEA::Realize` source idiom and
  VC6 emits it from `_asm` statements (probe-verified). The user approved a
  reference-matching inline-asm exception for this method only on 2026-12-27;
  `ENGINE_3D_RENDERER::DrawMesh` now uses the same approved inline-asm transform loop; see its section below for its residue.
- Source shape fixes: allocate a separate `ENGINE_MESH_VERTEX *vertexStart`
  for `GetTrack`'s vertex-pointer output (VC6 reuses the dead `meshIndex`
  stack slot, restoring `mov edi,[ebp+0xc]; push edi` and the reference
  register/stack layout: `this` in `esi` spilled to `[ebp-4]`, header in
  `ebx`, `indexStart` at `[ebp-8]`, `alphaIndex` at `[ebp-0xc]`,
  `vertexCount` at `[ebp-0x10]`, `projScale` at `[ebp-0x14]`, `offX` at
  `[ebp-0x18]`, `offY` at `[ebp+8]`, FPU control word at `[ebp+0x12]`).
  Index `header.submeshes[subIndex]` directly instead of keeping a cached
  `ENGINE_SUBMESH &sub` reference; that restores the reference allocator
  choice (`header` in `ebx`, `this` spilled) and the post-loop submesh code.
  Keep the raw transform loop inside the `__asm` block with the reference
  `fistp dword ptr [alphaIndex]`, `fnstcw`/`fldcw` setup and `or 0x300h`
  restore.
- Naming recheck: the canonical symbol `?RenderGeometry@ENGINE@@QAEXHHK@Z`
  confirms the method and `(int, int, unsigned long)` signature; no reference
  string names the method or parameters, so the semantic names remain.
- Verification: `reccmp --nolib` RenderGeometry **100.00%**, ENGINE
  Accuracy/Progress **98.57% / 98.57%**, Implemented **545/545**; `.text`
  parity **0x2f8ea bytes on both sides**, `datacmp --all --verbose` **501
  variables / 0 issues**. The method is removed from the below-100 queue.

## ENGINE_LIGHT_ITEM::RemoveMesh (2026-12-26)

- `ENGINE_LIGHT_ITEM::RemoveMesh` (`0x417540`, 397 bytes) is raised from
  **27.24%** to **100.00%**. REA (`ref/rea/ida/ENGINE/asm/417540.asm`; Ghidra
  `417540.asm`) matches the mesh-group lookup, `GetAnimIndex`/`SetAnimIndex`
  save-exit selection switch, per-record `GetTrack` vertex colour restore,
  record-array delete, animation-index restore and group removal/compaction
  via `realloc`.
- Source shape: put the restore/delete work inside the matched loop case,
  index `groups[found]` and `groups[found].records[j]` directly (no cached
  group/record/vertex pointers), repeat `ViewAs<GeometryVertex>(keyBase)`
  for the two colour stores, and compare `meshId != groups[found].meshId` to
  reproduce the reference operand order. This preserves the reference's
  `this` spill, EBP keyBase reuse and stack-local record index.
- Naming recheck: the canonical symbol
  `?RemoveMesh@ENGINE_LIGHT_ITEM@@QAEXH@Z` confirms the method and single
  `int` parameter; no reference string names the parameter, so `meshId`
  remains.
- Verification: `reccmp --nolib` RemoveMesh **100.00%**, ENGINE
  Accuracy/Progress **94.21%**, Implemented **545/545**.

## LAYER::AddCamera (2026-12-26)

- `LAYER::AddCamera` (`0x414900`, 635 bytes) is raised from **30.53%** to
  **100.00%**. REA (`ref/rea/ida/ENGINE/asm/414900.asm`; Ghidra
  `414900.c`) confirms the descriptor/slot guards, the 0x61-byte packed record
  copy, enabled/entity-clearing flag paths, frustum geometry, and the tangent
  aspect computation.
- Source shape: access `m_cameras[cameraCount]` directly instead of caching a record
  pointer, clear `m_rect`/`m_vecB`/`m_vecA` with `memset` (giving the reference
  per-branch zero and `lea ecx` layout), keep a local `fov` and use the shared
  `g_f_half`/`g_f_zero` globals (matching the reference `fld fov; fmul g_f_half`
  and `fcomp g_f_zero` operands), and use the inline entity validation plus
  `m_entities[m_handleMap[handle]]` re-index to preserve the reference's two
  null tests (`test ebp; je; mov eax,ebp; test eax; je`). The `flags & 4` branch
  is expressed as the reference's else-first block storing `m_entityB` before
  `m_entityA`, and the `flags & 0x20` path likewise places the default
  `m_enabled = 1` first.
- Naming recheck: the canonical symbol
  `?AddCamera@LAYER@@QAEHPBUENGINE_CAMERA_RECORD@@@Z` confirms the class, `int`
  return, and single descriptor parameter; no reference string names the method
  or parameter, so `desc` remains.
- Verification: `reccmp --nolib` AddCamera **100.00%**, ENGINE
  Accuracy/Progress **94.41%**, Implemented **545/545**, `datacmp --all
  --verbose` **505 variables / 0 issues**, `verexp` empty; `method_queue.py
  refresh` removes the row from the queue.

## LAYER::SetCameraVectors (2026-12-26)

- `LAYER::SetCameraVectors` (`0x4150A0`, 115 bytes) is raised from **27.03%**
  to **100.00%**. REA (`ref/rea/ida/ENGINE/asm/4150a0.asm`; Ghidra
  `pseudocode/functions/4150A0.c`) confirms the camera-count/slot/mapped-index
  guard chain (`0` on invalid count, slot or index), the two 12-byte vector
  copies into `m_vecA`/`m_vecB` of the indexed packed camera record, and the
  success return `1`.
- Source shape: obtain the mapped index through `GetCameraIndexBySlot(slot)`
  and test it for `< 0`, so VC6 inlines the shared guard chain and reproduces
  the reference layout (shared `xor eax,eax; ret 0Ch` block before the copy
  and `jl` into the success block); copy the vectors with `memcpy` so VC6
  emits the reference `push esi` / two destination-pointer (`lea`/`add`)
  sequence for the two 12-byte copies.
- Naming recheck: the canonical symbol
  `?SetCameraVectors@LAYER@@QAEHHPBM0@Z` confirms the `int` return and
  `(int, float const *, float const *)` signature; no reference string names
  the method or parameters, so the semantic `slot`/`vecA`/`vecB` names remain.
- Verification: `reccmp --nolib` SetCameraVectors **100.00%**, ENGINE
  Progress/Accuracy **94.26% / 94.61%** (shared working-tree build),
  `datacmp --all --verbose` **505 variables / 0 issues**, `.text` parity
  **0x2b57a bytes on both sides**; `method_queue.py refresh` removes the row
  from the queue.

## EngineWndProc (2026-12-26)

- `EngineWndProc` (`0x417C80`, 546 bytes, 155 instructions) is raised from
  **89.19%** to **100.00%**. REA (`ref/rea/ida/ENGINE/asm/417C80.asm`; Ghidra
  `pseudocode/functions/417C80.c`) shows the single `switch (Msg)` with the
  input cases as empty `break`s, mouse-button cases pushing
  `WM_KEYDOWN`/`WM_KEYUP` with button `1`/`2`/`4`, and the shared
  `PushEvent(Msg, wParam, lParam)` tail reached by both the input cases and
  `default: goto defproc;`, followed by `DefWindowProcA`.
- Register-allocation quirk: with both `Rect.left = 0;` and `Rect.top = 0;`
  VC6 promotes the integer zero constant candidate above `lParam`, yielding
  `wParam=ebp`, `lParam=ebx`. Keeping the first zero store float-typed
  (`*(float *)&Rect.left = 0.0f;` while `Rect.top = 0;`) emits the same
  `mov dword ptr [esp+0Ch], 0` instruction but avoids the integer candidate,
  giving the reference map `wParam=ebx`, `Msg=esi`, `lParam=edi` and exact
  instruction layout. `/Ob2 /GX /Ow` with the RTM toolchain is required.
- Naming recheck: the canonical symbol
  `?EngineWndProc@@YGJPAUHWND__@@IIJ@Z` and the standard `WinMain` message
  names confirm the signature; no reference string names locals.
- Verification: `reccmp --nolib` EngineWndProc **100.00%**, ENGINE
  Accuracy/Progress **95.40% / 95.22%** (shared working-tree build),
  Implemented **544/545**, `.text` parity **0x2b53a bytes on both sides**,
  `datacmp --all --verbose` **504 variables / 0 issues**, `verexp` empty,
  ENGINE vtable coverage **15 matched / 0 original-unmatched**;
  `method_queue.py refresh` removes the row from the queue.

## GEOMETRY::IntersectMesh (2026-12-27)

- `GEOMETRY::IntersectMesh` (`0x406130`, 1041 bytes) is raised from
  **88.15%** to **94.07%** (originally 28.41%). REA
  (`ref/rea/ida/ENGINE/asm/406130.asm`; Ghidra
  `pseudocode/functions/406130.c`) confirms the complete ray/triangle loop:
  per-triangle vertex/edge extraction, determinant epsilon guard, inverse
  determinant, `GeometryVec3::Set` relative origin, barycentric U/V checks,
  hit distance, cross/length/scale normal with its copy, direction subtraction,
  dot-based normal sign selection, and the hit-group/triangle/result writes.
- Source shape: inline vector helpers `GeometrySubtractVertices`,
  `GeometryCrossInline` and `GeometryDotInline` reproduce the reference's
  inline vector operations while keeping `mesh`/`start`/`end` in
  `ebp`/`esi`/`edi`; the edge-subtract helper's per-component locals reproduce
  the reference `fstp`/copy interleave, `GeometryCrossInline` returns the
  cross-result `GeometryVec3` for `crossRayEdge2` and `crossRelEdge1`, and
  `hitDistance` keeps the reference operand order
  `(`.m_x * edge2[0] + `.m_z * edge2[2] + `.m_y * edge2[1])`.
  `GeometrySubtractVertices`, the `GeometryVec3` typed-view copy for
  `edge2Result -> edge2`, all helper return pointers
  (`Set`/`Cross`/`LengthSquared`/`ScaleVector`/`SubtractVector`/`NegateVector`),
  `g_f_zero`/`g_d_one`/`g_d_zero` comparisons and the inverted final dot
  branch remain. This keeps the reference frame size **0xC8**, all 20
  stack-slot groups at the exact reference offsets, and instruction count
  **270**.
- Compiler-source note: VC6's `c2/misc/hash_operand.c`,
  `c2/ir/compute_tree_cost_and_sort.c` and
  `c2/misc/compare_operand_cost_desc.c` sort commutative operands by operand
  rank/hash before x87 lowering; wrapping the inline vector operations in
  `__inline` helpers changes the inlined temporary/definition hashes and fixes
  the barycentric/hit-distance and edge-copy ordering without altering the
  instruction set.
- Naming recheck: the canonical annotation symbol
  `?IntersectMesh@GEOMETRY@@QAEDPAUGeometryMesh@@PBM1@Z` confirms the
  member name and `(GeometryMesh *, const float *, const float *)` signature;
  no reference string mentions the method or parameters, so `mesh`/`start`/
  `end` and the semantic vector names remain.
- Remaining residue (22 diff rows): VC6's c2 commutative-operand sort/x87
  scheduling still reorders `crossRayEdge2[1]/[2]` FMUL loads and two
  `crossRelEdge1` products, plus the `relativeVec`, normal/direction and
  negation copy/store instructions; all branches, calls, stack slots and
  arithmetic expressions match and no statement/handler is missing.
- Verification: `reccmp --nolib` IntersectMesh **94.07%**, ENGINE
  Accuracy/Progress **97.99% / 97.63%**, Implemented **99.63% (543/545)**,
  `datacmp --all --verbose` **502 variables / 0 issues**. The method remains
  below 100 and is marked `done` in the method queue as residue.

## GEOMETRY::LoadFile (2026-12-26)

- `GEOMETRY::LoadFile` (`0x40ecd0`, 5176 bytes) is closed at **100.00%**
  matching with 0 diff. The method uses per-file `/Od /Oi`; the source
  reconstructs the cache scan, resource load, material/submesh parsing,
  duplicate-mesh copy/reflection, index decompression, animation-key angle
  normalization, and exception handlers.
- The material count guard
  `if (geomFileHeader.m_materialCount <= 0) { __asm { int 3 } }` reproduces the
  reference `cmp [ebp-0x38], 0; jg +1; int 3`. The inline asm block was
  explicitly approved by the user on 2026-12-26.
- Verification: `reccmp --nolib` GEOMETRY::LoadFile **100.00%** (0 diff),
  `.text` parity **0x2f56a bytes on both sides**, `datacmp --all --verbose`
  **504 variables / 0 issues**; `method_queue.py refresh --matching` removes
  the row from the queue.

## ENGINE::BindTexture (2026-12-26)

- `ENGINE::BindTexture` (`0x4251F0`, 3680-byte span) is functionally identical
  to the reference: REA (`ref/rea/ida/ENGINE/asm/4251F0.asm`; Ghidra
  `pseudocode/functions/4251F0.c`) and the reccmp diff show no missing
  statement, handler, call target or branch; only two immediate operands are
  rendered differently by reccmp's address symbolizer. Matching is **99.75%**
  (previously 99.88%).
- The two residues are both `DDSCAPS2` flag constants that coincide with code
  addresses:
  - `desc.ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY | DDSCAPS_COMPLEX |
    DDSCAPS_TEXTURE | DDSCAPS_MIPMAP` (`0x401808`, instruction `0x4257A8`).
    Reference `0x401808` is alignment NOP padding between
    `ENGINE_CORE_API::AnimateInstance` (`0x4017F0`, size `0x16`) and
    `SetGamma` (`0x401810`), so the reference leaves the raw immediate. In our
    analysis image `WinMain` starts at `0x401800` with PDB size `0x15D`, so
    reccmp treats `0x401808` as an interior address and renders `<OFFSET4>`
    while the reference side keeps `0x401808`.
  - `capsData.dwCaps = DDSCAPS_TEXTURE | DDSCAPS_MIPMAP` (`0x401000`,
    instruction `0x42591A`). Reccmp resolves `0x401000` in each image: the
    reference has `ENGINE_API_OBJECT::ENGINE_API_OBJECT` at `0x401000`, while
    our analysis image has `ENGINE_IDF::~ENGINE_IDF` there (its
    `ENGINE_API_OBJECT::ENGINE_API_OBJECT` is at `0x4014F0` because the
    object/link order differs).
- Raw instruction comparison confirms the constants and all non-relocation
  bytes are identical; the only byte differences in the span are relative
  call/jump displacements caused by the different code layout. No source edit
  can change reccmp's symbolization without changing the reference instruction
  or altering unrelated link layout.
- Naming recheck: the canonical symbol `?BindTexture@ENGINE@@QAEHHH@Z`
  confirms `int ENGINE::BindTexture(int, int)` (`__thiscall`); callers pass
  the texture-cache index and stage slot, and no reference string names the
  parameters, so `texIndex`/`stage` remain semantic.
- Verification: `reccmp --nolib` BindTexture **99.75%**, ENGINE
  Accuracy/Progress **97.88% / 97.52%**, Implemented **545/545**,
  `.text` parity **0x2f56a bytes on both sides**, `datacmp --all --verbose`
  **504 variables / 0 issues**; the row remains below 100 and is marked
  `done` in the method queue as reccmp symbolization residue.

## LAYER::FindRoot (2026-12-26)

- `LAYER::FindRoot` (`0x415640`) closes at **100.00%** matching (was 99.21%).
  The remaining diff was the loop's next-parent test order:
  `test esi,esi; mov eax,esi; jge` against the reference `mov eax,esi;
  test eax,eax; jge`.
- Source shape: comparing `parentNode->u.f.parentId` with `parent` and then
  assigning `parent = parentNode->u.f.parentId` again makes VC6 CSE merge the
  two loads into one `mov esi,[edx+0x20]` but keeps the copy into `eax` before
  the sign test, matching the reference exactly without changing behaviour.
- Naming recheck: reference trace string `"LAYER::FindRoot(long child_id)"`
  confirms `FindRoot` and `child_id`.
- Verification: `reccmp --nolib` FindRoot **100.00%**, ENGINE
  Accuracy/Progress **97.88% / 97.52%**, `.text` parity **0x2f56a bytes on
  both sides**; `method_queue.py refresh` removes the row from the queue.

## FontTexturePage::CreatePageTexture (2026-12-26)

- `FontTexturePage::CreatePageTexture` (`0x40C9B0`, 443 bytes) is raised from
  98.28% to **100.00%**. The two remaining differences were the missing
  `and eax,0FFh` before `shr eax,2; and eax,1` on the italic flag and the
  scheduler placement of `mov eax,esi` after `test ecx,ecx`.
- Source shape: normalize the italic bit with an explicit `if/else` assigning
  `italic = 1`/`0` instead of a direct masked initializer; VC6 keeps the
  `m_flags & 0xFF` mask before the shift and schedules the row-toggle copy
  after the height test, matching the reference instruction-for-instruction.
- Naming recheck: the canonical symbol
  `?CreatePageTexture@FontTexturePage@@QAEHHHHPAX@Z` confirms the class, `int`
  return and `int` slot/width/height plus `void *` bits parameters; no
  reference string names the method or parameters, so the semantic names
  remain.
- Verification: `reccmp --nolib` CreatePageTexture **100.00%**, ENGINE
  Accuracy/Progress **97.88% / 97.52%**, `datacmp --all --verbose` **504
  variables / 0 issues**, `update_html.py ENGINE` wrote `ENGINE.html`,
  `ENGINE_full.html` and refreshed `index.html`; `method_queue.py refresh`
  removes the row from the queue.

## ENGINE::DrawSpriteQuads (2026-12-26)

- `ENGINE::DrawSpriteQuads` (`0x40C2F0`, 1169 bytes) remains at **97.57%**
  matching (was 97.57%). REA IDA `asm/40C2F0.asm` and Ghidra
  `pseudocode/functions/40C2F0.c` confirm functional identity: the same
  `BindTexture`/render-state calls, grid UV arithmetic, camera-space row
  transform, clip/reject branches, six-vertex quad assembly, area threshold
  and `SendEntityCommand` submission are present in the same order.
- The seven differing instructions are all one compiler addressing tie-break:
  the reference loop induction pointer is `lea ebp,[edx+8]` (base at the
  `m_y` field, `+0x8`) with field displacements `-4/0/+4/+8/+0x10/+0x14`,
  while ours is `lea ebp,[edx+0xc]` (base at `m_z`, `+0xC`) with
  `-8/-4/0/+4/+0xC/+0x10`. Every effective address is identical.
- Compiler-source evidence: `c2/globopt/widen_iv_subfield_uses.c` +
  `replace_iv_subfield_use.c` derive a loop IV per sprite field access, and
  `merge_parallel_induction_variables.c` resolves the equal-use tie by
  keeping the candidate in the second loop-tuple position. Probes with this
  same VC6 RTM backend and flags show the chosen base offset is the offset
  of the second field access in loop IR. The current source field order
  (`m_cell`, `m_z`, `m_y`, `m_x`) therefore yields `m_z` (`+0xC`).
  Alternative natural reorderings that put `m_y` second (`z,y,x` before the
  cell/UV block, or splitting them around it) do produce `lea [edx+8]`, but
  they also move the `fld/fsub` pairs into the `idiv` latency slot or change
  the x87 stack schedule; they no longer match the reference instruction
  sequence. The current source keeps the exact reference schedule and all
  semantics; the remaining difference is the IV base-displacement tie-break.
- Naming recheck: the shared `SPRITE_TRAIL_VERTEX` layout in
  `COMMON_H/face.h` confirms the 0x20-byte field layout (`unk_00`, `x`, `y`,
  `z`, `m_size`, `m_rotation`, `color`, `m_frameIndex`); no reference string
  mentions `DrawSpriteQuads` or its parameters/struct. The canonical symbol
  `?DrawSpriteQuads@ENGINE@@QAEXHHHHHPAUENGINE_SPRITE_INSTANCE@@@Z` and the
  semantic names remain.
- Verification: no source change; reccmp row remains **97.57%** (281/288
  instruction matches), and the method queue marks `ENGINE:0x40c2f0` done as
  a compiler IV base-displacement residue (not an original-engine bug).

## ENGINE::LoadSprite (2026-12-26)

- `ENGINE::LoadSprite` (`0x40A3A0`, 1926 bytes) is raised from **94.28%** to
  **95.38%** matching (was 550/584, now 557/584 instruction matches). The
  source uses the reference's `DDSURFACEDESC2` field-store order (`dwWidth`,
  `ddsCaps.dwCaps`, `dwHeight`) and appends the constant error suffix with
  the literal `strcat(g_localErrorText, "\nfile is not a 16 bit")`, so VC6
  emits the reference's fixed 22-byte copy (`rep movsd` x5 + `movsw`).
- The reference string at `0x436EF4` is a string literal used only here, not
  a global variable; the catalogue marker is changed from `GLOBAL` to `STRING`
  (matching how the `"\n"` literal of `SERVER::AppendTrace` is catalogued).
  `g04_render.cpp` needs the same per-file `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy
  /Ow` profile as `g01_trace.cpp`/`g02_server.cpp`; the literal `strcat`
  constant-folding and the reference descriptor schedule reproduce under it.
- Remaining 27 differing instructions are compiler register/slot-allocation
  tie-breaks only, functionally identical: the reference keeps the
  `surfaceSlot` address in stack slot `0x30` (`mov ebx,[ebx]` for the Lock
  receiver, fallback `mov ebx/ebp,[esp+0x30]` at depth checks, `esi` reload at
  Unlock) while ours keeps that address in `ebx` and loads the receiver into
  `eax`; consequently the `ddpf`/`desc` register colorings and the `paletteIndex` slot
  (`0x30` vs `0x34`) shift. Candidate source forms (surface variable/pointer
  aliases, declaration scopes/order, temp-buffer types, descriptor orders,
  and flag matrices) did not change the allocator tie without losing the
  matching depth-8 branch; probe evidence is from VC6 RTM 12.00.8168.
- Verification: `reccmp --nolib` LoadSprite **95.38%**, ENGINE
  Accuracy/Progress **97.90% / 97.54%**, `datacmp --all --verbose` **0
  issues**; `method_queue.py refresh` keeps the row and it is marked done as
  a register/slot-allocation residue.

## ENGINE_FONT_MANAGER::MeasureText (2026-12-26)

- `ENGINE_FONT_MANAGER::MeasureText` (`0x40DE30`) is raised from 91.04% to
  **100.00%** matching. REA IDA `ref/rea/ida/ENGINE/asm/40DE30.asm` and Ghidra
  `pseudocode/functions/40DE30.c` show the reference walks the string with a
  pointer in the argument slot and tests the first byte before entering the
  loop.
- Source shape: rewriting the loop from a local `p` pointer to
  `for (int index = 0; text[index]; ++index)` with direct
  `m_fonts[fontIndex]->m_charMap[text[index]]` indexing makes VC6 strength
  reduce the index to the reference `ebx`/`[esp+0x14]` pointer induction
  (`c2/globopt/strength_reduce_loop.c`,
  `sr_materialize_iv_address_uses.c`), reproducing the reference
  `fld g_f_zero` / `push ebx` / `mov ebx,text` / `mov dl,[ebx]` check,
  `lea esi,[ecx+0x4d4]` spill order and shared `pop ebx` after `__ftol`
  instruction-for-instruction. The previous local-pointer form left only the
  pointer-spill rotation tie-break (91.04%).
- Naming recheck: canonical symbol
  `?MeasureText@ENGINE_FONT_MANAGER@@QAEHHPBD@Z`; no reference string names
  the locals; `index` remains semantic.
- Verification: `reccmp --nolib` MeasureText **100.00%**, ENGINE
  Accuracy/Progress **97.92% / 97.56%**, Implemented **543/545**, `.text`
  parity **0x2f56a bytes on both sides**, `datacmp --all --verbose` **502
  variables / 0 issues**; `update_html.py ENGINE` wrote `ENGINE.html`,
  `ENGINE_full.html` and refreshed `index.html`; `method_queue.py refresh`
  removes the row from the queue, so it is not marked `done`.

## ENGINE::CreateTexture (2026-12-26)

- `ENGINE::CreateTexture(char const *, int, int, int, int, int *)`
  (`0x424C50`) is raised from **90.20%** to **96.13%** matching. Removing the
  spurious local `char *name = uniqueName;` alias (use `uniqueName` directly
  in `wsprintfA`, `_strcmpi` and `strcpy`) and materializing
  `int pixelCount = width * height;` for `operator new(2 * pixelCount)`
  reproduces all 174 reference instructions under the RTM 12.00.8168 backend:
  `imul eax, ecx; add eax, eax`, the loop-1 `eax`/`edx`/`ecx` temporary
  rotation, the loop-2 `edx`/`cl` scan and the inlined `strcpy` expansion.
  The extra pointer symbol shifted C2's local register rotation cursor
  (`c2/regalloc/select_local_register.c`); the `pixelCount` local keeps the
  by-2 multiply as `add` rather than `shl`.
- Remaining reccmp difference is only the 14 trailing `0x90` alignment-padding
  bytes after the final non-terminator `call __CxxThrowException@8` at
  `0x424E7D`..`0x424E8F`: the reference parser continues past the call to the
  next marker, while our PDB `S_GPROC32` length ends at the call. Our binary
  has the same 14 NOPs at the same aligned gap; no source change can give the
  padding a recompiled counterpart (the same strict-window artifact documented
  for `LAYER::CreateEntity_By_LogicName`). All 174 real instructions match;
  the row remains **96.13%** and is marked `done` in the method queue.
- Naming recheck: the trace string `ENGINE::CreateTexture(char * uni_name)`
  confirms the canonical method/parameter name; the symbol
  `?CreateTexture@ENGINE@@QAEHPBDHHHHPAH@Z` is unchanged.
- Verification: `reccmp --nolib` CreateTexture **96.13%**, ENGINE
  Accuracy/Progress **97.81% / 97.45%**, Implemented **543/545**, `.text`
  parity **0x2f56a bytes on both sides**, `datacmp --all --verbose` **502
  variables / 0 issues**; `update_html.py ENGINE` wrote `ENGINE.html`,
  `ENGINE_full.html` and refreshed `index.html`.

## GEOMETRY vector locals (2026-12-26)

- Removed the local vector POD from `sd1_source/ENGINE/g04_cache.cpp`.
  The bounds view and the `GEOMETRY::ComputeAnimation` temporaries now use
  the shared `CVECTOR` type from `sd1_source/COMMON_H/cvector.h`; layout and
  behaviour are unchanged.
- Verification: `reccmp --nolib` `GEOMETRY::ComputeAnimation` and
  `GEOMETRY::GetBounds` remain **100.00%**; ENGINE Accuracy/Progress
  **97.94% / 97.58%**, Implemented **543/545**, `.text` parity **0x2f56a bytes
  on both sides**, `datacmp --all --verbose` **0 issues**.

## ENGINE frustum vector state (2026-12-26)

- Removed the local `ENGINE_VECTOR3F` POD from
  `sd1_source/ENGINE/ENGINE_SERVER_TYPES.h`. The `ENGINE` renderer state's
  `m_frustumPlane[4]` field is now a `CVECTOR` array; the layout-overlapping
  `m_corners[4][3]` union was replaced and the `GEOMETRY::IsInstanceVisible`
  dot products read the same storage through `CVECTOR::v`.
- Verification: `reccmp --nolib` has no row changes; `GEOMETRY::IsInstanceVisible`
  remains **100.00%** and `ENGINE::RenderGeometry` was then unchanged at
  **59.80%** (closed on 2026-12-27); ENGINE Accuracy/Progress
  **97.94% / 97.58%**, Implemented **543/545**, `.text` parity **0x2f56a bytes
  on both sides**, `datacmp --all --verbose` **502 variables / 0 issues**.

## ENGINE_SERVER::LoadResourceByName (2026-12-26)

- `ENGINE_SERVER::LoadResourceByName` (`0x41FDF0`) now matches the reference
  at **100.00%** (was 98.75%). REA (`ref/rea/ida/ENGINE/asm/41FDF0.asm`)
  confirms the reference inline `AppendErrorMessage` writes the length through
  `g_traceLength` (`0x007C8E3C`), directly after `g_traceBuffer`
  (`0x007C8E38`).
- The trace state is also accessed as `ENGINE_ERROR_STRING` (`data` at +0,
  `capacity` at +4) through `&g_traceBuffer` by `ENGINE_ERROR_STRING::Clear` /
  `Append` calls in `ChangeMode` and `AppendTraceText`. VC6's BSS layout put
  `g_soundCount` immediately after `g_traceBuffer` in this reconstruction, so
  the generic `str->capacity` store resolved to `g_soundCount` instead of
  `g_traceLength` (both a matching difference and a runtime aliasing error).
  Placed the two zero-initialized globals in ordered `.data$A`/`.data$B`
  data-segment subsections in `g01_globals.cpp` so `g_traceBuffer + 4` is
  `g_traceLength` as in the reference; the inline code now emits
  `mov [g_traceLength], ecx`. `SERVER::Transfer_Message` (`0x421770`) uses the
  same helper and also rises to **100.00%** (was 98.65%).
- Naming recheck: the reference contains `LoadResource` (API name), `"Loading
  geometry: %s"`, `"Loading texture: %s"` and `"Bad resource: %s not loaded"`;
  the canonical `?LoadResourceByName@ENGINE_SERVER@@QAEHHPBD@Z` confirms the
  method and `(int type, const char *name)` parameters.
- Verification: `reccmp --nolib` LoadResourceByName **100.00%**,
  Transfer_Message **100.00%**, ENGINE Accuracy/Progress **97.94% / 97.58%**,
  Implemented **543/545**, `.text` parity **0x2f56a bytes on both sides**,
  `datacmp --all --verbose` **502 variables / 0 issues**; `method_queue.py
  refresh` drops `ENGINE:0x41fdf0` from the queue.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **34** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- DATA_TAB padding trimmed: 1
- EH funclets: 32
- trailing padding trimmed: 1

Changed rows: `0x4023a0` API_BASE_CON::Send_Message, `0x407d20` DirectDrawErrorMessage, `0x40b2c0` ENGINE::SpriteLock, `0x40ecd0` GEOMETRY::LoadFile, `0x412610` LAYER::_DeleteEntity, `0x412de0` LAYER::CreateEntity, `0x4131c0` LAYER::Transfer_Message, `0x4133d0` LAYER::ExecuteServerMessage (+26 more; see report).

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.


## ENGINE_3D_RENDERER::UpdateCamera (2026-12-26)

- `ENGINE_3D_RENDERER::UpdateCamera` (`0x41B870`) is raised from 89.96% to
  **93.89%** (`0x423860` recomp). All 197 non-`mov` instructions (the complete
  x87, memory-store and epilogue sequence) match the reference in exact order
  and operands; the 229-instruction body differs only in the placement/order
  of the integer `mov` global load/store block (the reference starts the
  global store burst at c21, ours at c20; first differing instruction is
  index 168).
- Source shape: row-0/row-1 and row-2 matrix terms use the two-statement
  `c += b + d` / `c = a + b; c += d` groupings that preserve the reference x87
  evaluation order and stack-slot allocation, and `g_clipM20`/`g_clipM21`
  are assigned before `g_clipM01` to change the VC6 scheduler's global-store
  window without changing any arithmetic or memory result. Compiler-source
  checks (`D:\msvc6-research\MSVC6-decomp\c2\sched/*`) confirm the residue is
  scheduling/priority placement of the integer reload/store tuples; RTM and
  SP3 back ends produce the same instruction sequence for this TU, and
  `g6`/`g5`/`g4`/`g3` CPU-target probes do not reproduce the reference
  placement.
- Naming recheck: the canonical symbol is
  `?UpdateCamera@ENGINE_3D_RENDERER@@QAEXMMMMMM@Z`; reference strings do not
  name the method or parameters, so `UpdateCamera` and the positional
  `posX/posY/posZ/angleX/angleY/angleZ` names remain.
- Verification: `reccmp --nolib` UpdateCamera **93.89%**, ENGINE
  Accuracy/Progress **97.96% / 97.60%**, Implemented **543/545 (99.63%)**,
  `.text` parity **0x2f57a bytes on both sides**, `datacmp --all --verbose`
  **502 variables / 0 issues**, `verexp`/vtable rows unchanged;
  `update_html.py ENGINE` refreshed the canonical and full reports and the
  index. The method remains below 100 and is marked done in the queue.

## ENGINE_3D_RENDERER::ClipPolygonVertices (2026-12-26)

- `ENGINE_3D_RENDERER::ClipPolygonVertices` (`0x41CAE0`) remains at
  **88.79%** (`0x424160` recomp, 536 reference instructions / 534 ours). The
  reconstruction is functionally complete: all control flow, vertex
  interpolation, color-lerp arithmetic, loop/copy paths, constants and
  `__ftol` conversions are present and match the reference semantics; the
  method is below 100 only through VC6 x87/integer tie-breaks.
- Residue: the reference frame places `curDist` at `[esp+0x28]` (shared with
  `intersectionA.x`) while our build puts it at `[esp+0x14]` because
  `pack_stack_slots`/`join_or_create_stack_slot` group the stack symbols
  differently; this changes the scheduler window for the two color-lerp
  blocks. The reference computes `blend2` with
  `fld st(1); fsub st,st(1); fdivp st(2),st; fstp st(0)`, while our build
  uses the `fsubr st(1); fdivp st(1),st` equivalent. The remaining differences
  are operand-load order in two float plane-distance terms and register/slot
  rotation in the `color1` lerp blocks (the `color0` blocks match).
- Source-shape experiments: pointer locals (worse), explicit distances as
  `double`, `float` blends, cast variants, intermediate channel variables,
  reversed/permuted commutative distance/color statements, declaration and
  scope moves, array intersection storage, and local renames all leave the
  residue or lower the match; RTM and SP3 back ends produce the same result
  for this TU. Compiler-source checks point to the x87 regalloc/scheduler
  (`c2/regalloc`, `c2/sched/sched_fp_*`) and stack-slot packing (`c2/frame`)
  tie-breaks rather than a missing statement.
- Naming recheck: the canonical symbol is
  `?ClipPolygonVertices@ENGINE_3D_RENDERER@@QAEHPAUENGINE_TL_VERTEX@@PBMMH@Z`;
  reference strings do not name the method or parameters. The method stays
  below 100 and is marked done in the queue.

## Folded stub vtable name remap (2026-12-27)

A live vtable audit of all 105 analysis builds (`compare_vtables`) found only
ENGINE still below 100%: `IEngineApi` (0.8737), `IRenderApi` (0.9375),
`ICoreApi` (0.7778), and `ISoundApi` (0.7143). All slot differences came from
two ICF-folded stubs whose catalogue names did not match our analysis PDB:

- Reference `0x4119F0` was catalogued `?SetFontCacheClipRect@IEngineApi@@UAEXPBX@Z`;
  our build's survivor is `?ReleaseLoadedResource@IEngineApi@@UAEXPAX@Z` at
  recomp `0x401F30`.
- Reference `0x411C10` was catalogued `?GetAnimTime@ICoreApi@@UAEMM@Z`; our
  build's survivor is `?GetMusicProgress@ISoundApi@@UAEMK@Z` at recomp
  `0x402690`.

Re-pointing both `SYMBOL` markers to the PDB survivors (folded-name rule)
restores the two missing function pairings and all vtable slots; no source
changed. Measured with the existing analysis build: `reccmp-vtable` **15/15
tables 100%**; reccmp `--nolib` **Implemented 100.00% (545 / 545)**, Accuracy
**98.03%**, Progress **98.03%**; `datacmp --all --verbose` 502 variables,
0 issues; `verexp` empty; annotations lint clean.

## ENGINE::RenderClippedGeometry (2026-12-27)

- `ENGINE::RenderClippedGeometry` (`0x418770`, 2600 bytes) is raised from
  **82.82%** to **95.31%**. REA (`ref/rea/ida/ENGINE/asm/418770.asm`;
  `pseudocode/functions/418770.c`) confirms the full path: `GetTrack`
  out-parameters, camera/transform vertex projection with plane-scale clip
  flags, 64-vertex batch flush, per-triangle clip-count packing, back-face
  determinant test, clipped-vertex screen bound loop, fragment expansion for
  `m_clipCount > 3`, unclipped pass-through vertex copy, and final texture
  stage/submesh draw.
- Source-shape fixes to instruction identity: split the determinant into
  local deltas and `det`/`det +=` terms in the reference order (matching the
  x87 load/spill sequence and, through stack-slot packing, all local frame
  slots); write interpolated/fragment `screenY` as
  `m_screenOffsetY - (float)(proj * m_clipB[...])` so the reference emits
  `fsubr`; index the unclipped pass-through loop through
  `indexStart[triIndex * 3 + k]` so it reloads the index pointer/byte offset;
  and use a bounds-loop reject flag so the break-path check keeps the
  reference `cmp [esp+0x20], 1` / `jle` shape without the extra `valid < 3`
  compare.
- Remaining residue is compiler tie-break only: the transform loop's loop
  pointer is biased to `g_transformedVertices + 8` (`clipZ`) where the
  reference uses `+4` (`clipY`); every instruction and field access is exact
  after normalizing that bias (all `[esi+disp]` accesses shift by 4). Minor
  scheduling/register residues remain in the preheader count spill order
  (`mov [esp+0x18],eax` before vs after `jle`), the clipped-vertex loop
  pointer-init hoist order/register (`eax` vs `ecx`), two indexed
  `g_alphaRamp[alphaIndex]` operand orders (`[edx+eax]` vs `[eax+edx]`), and
  the valid-loop increment schedule (`add esi,0x28` first vs last). Source
  experiments with loop forms, field/struct grouping, declaration and copy
  ordering, local hoisting, and backend flags left the bias/order tie-breaks
  unchanged; no missing statement, branch, call or field offset remains.
- Naming recheck: the canonical symbol
  `?RenderClippedGeometry@ENGINE@@QAEXHHK@Z` confirms the method and
  `(int, int, unsigned long)` signature; no reference string names the method
  or parameters, so the semantic names remain.
- Verification: RTM build `build.ps1 -Target ENGINE` + `build_debug_vc6.py
  --target ENGINE --skip-build` `.text` parity `0x2f58a`; `reccmp --nolib`
  RenderClippedGeometry **95.31%**, ENGINE Accuracy/Progress **98.06%**,
  Implemented **545 / 545**; `datacmp --all --verbose` 502 variables /
  0 issues; `verexp` empty. The row remains below 100 and is marked done in
  the method queue.

## LAYER::Transfer_Message (2026-12-27)

- `LAYER::Transfer_Message` (`0x4131C0`) closes at **100.00%** (was
  81.84%). REA (`ref/rea/ida/ENGINE/asm/4131C0.asm`;
  `pseudocode/functions/4131C0.c`) gives the reference shape: the trace lookup
  tests `m_entities[index] != 0` and then re-loads
  `m_entities[m_handleMap[type]]` before its second null check; case 4 reads
  `int id = m_selectedEntityId` before the `m_entityCount` test so the count
  load is not hoisted ahead of the dispatch; the case 4/default tails share
  the `index` range check and re-load `m_entities[m_handleMap[id/type]]` for
  the second null test; `break` plus the final `return 0` gives the reference
  block order.
- Naming recheck: reference strings contain `LAYER::Transfer_Message(BYTE *
  pTemp)`; the canonical symbol is
  `?Transfer_Message@LAYER@@QAEHPAUENGINE_SERVER_MESSAGE@@@Z`, so the
  method/parameter names remain.
- Verification: RTM build `build.ps1 -Target ENGINE`; `build_debug_vc6.py
  --target ENGINE --skip-build` `.text` parity `0x2f58a` bytes on both sides;
  `reccmp --nolib` Transfer_Message **100.00%**, ENGINE Accuracy/Progress
  **98.10%**, Implemented **545 / 545**; `datacmp --all --verbose` 502
  variables / 0 issues; the row drops from the method queue.

## CSOUND::PlaySoundByName (2026-12-27)

- `CSOUND::PlaySoundByName` (`0x423140`, 884 bytes) remains at **79.17%**.
  REA (`ref/rea/ida/ENGINE/asm/423140.asm`; Ghidra `423140.c`) confirms the
  reconstruction is functionally complete: negative-flag direct buffer
  dispatch, `m_dsound`/`m_soundDisabled` guard, name scan with variant-skip
  stride, first-match variant selection (`rand() % m_variantCount` or `-1`),
  `LoadSound`/`AllocateStreamBuffer` split, 16-buffer playing scan with
  `volume -= 200`, `m_subs` copy and three `SetSoundParam` calls,
  `GetVolume`/`-1000` check, `SetCurrentPosition`, and the flags bit-2/Play
  tail all use the same field offsets, calls, branches and return values
  (`0`, `-1`, `-100`, `-1000`).
- Residue is VC6 register/stack allocation only. The reference keeps `name`
  in `ebx`, `variant` in `edi` and the hoisted `-1` in `esi`, spills `soundIndex` to
  `[esp+0x10]` (reused by `currentVolume`) and recomputes `this + soundIndex*0x220`
  at each access; our build keeps `soundIndex` in `edi`, `variant` in `esi` and a
  CSE base in `ebx`, reloads `name` from its argument slot, and places `volume`
  at `[esp+0x10]` / `currentVolume` at `[esp+0x14]` (reference swaps them).
  All 61 extra reference loop bytes are the repeated index/base recomputation
  from that spill; no statement, call, handler, field or branch is missing.
- Source-shape experiments (all semantic-preserving): declaration/top-scope
  order and scoping, `while`/`for`/`do-while`/rotated forms, condition and
  branch inversions, local aliases/references/pointers (`soundName`, `entry`,
  `sounds`, `match`, `currentVolume` moves), parameter copies, `register`
  storage class, integer signedness/width, and compiler flags (`/Ow`, `/Ob2`,
  `/Oa`, `/Oi`, `/Ot`, `/Oy`, `/GX` and related) either compile identically or
  lower the match; none flips the priority tie to spill `soundIndex`/promote `name`.
- Naming recheck: the canonical symbol
  `?PlaySoundByName@CSOUND@@QAEIPBDHH@Z` confirms the method and
  `(const char *, int, int)` signature; no reference string names the method
  or parameters, so the semantic `name`/`position`/`flags` names stay.
- Verification: source is unchanged from the aligned reconstruction; the row
  stays below 100 and is marked done in the method queue. Functional identity
  is confirmed by REA; the remaining difference is compiler tie-break only.

## LAYER::CreateEntity (2026-12-27)

- `LAYER::CreateEntity` (`0x412DE0`) now matches **100.00%** (was 78.71%).
  REA (`0x412DE0`..`0x413143`) confirms the reconstruction is functionally
  identical: the entity-count cap, type normalization, resource/module
  lookup, entity field setup, handle-map scan/wrap, priority count update,
  `Init` exception handler, transform/flag update, `ProcessMessage` and
  `ProcessEvent` tail all execute the same stores, calls, branches and
  handlers. Naming recheck: the reference string
  `LAYER::CreateEntity(%s)` confirms the method and `name` argument; the
  canonical symbol `?CreateEntity@LAYER@@QAEHPBD0HHHH@Z` and semantic
  parameter names remain.
- Matching source shape in `g09_layer.cpp`: index the handle-map store with
  `m_handleCursor` before saving `handle`; keep the uninitialized `entityId`
  result path with the loop-exit label; test `m_currentPriority >= 0` first
  in the priority branch; store `m_type` before the owner-field
  initializations; and keep the `slotIndex`/`m_entities` update inside the
  `Init` try block. Together these reproduce the reference loop register
  allocation (`ebx`/`ecx`/`edx`), immediate zero stores/test sequence,
  pre/post-`Init` schedule, and exception state reset order.
- Verification: RTM build `build.ps1 -Target ENGINE`; `build_debug_vc6.py
  --target ENGINE --skip-build` `.text` parity `0x2f59a` bytes on both sides;
  `reccmp --nolib` CreateEntity **100.00%**, ENGINE Accuracy/Progress
  **98.14%**, Implemented **545 / 545**; `datacmp --all --verbose` 502
  variables / 0 issues; the row drops from the method queue.

## GEOMETRY::TraceBsp matching pass (2026-12-27)

- `GEOMETRY::TraceBsp` (`0x405C70`) rises from 67.28% to **67.54%**.
  REA (`ref/rea/ida/ENGINE/asm/405C70.asm`; Ghidra `405C70.c`) still confirms
  the full distance classification loop, BSP split recursion, barycentric edge
  tests, hit id/normal selection and far-side interval recomposition are
  functionally identical; no missing branch, call or body remains.
- Matching fix: replace the near-side `g_treeHitT = (float)(splitT *
  g_treeHitT);` with `g_treeHitT *= splitT;`. This keeps the reference
  `fld g_treeHitT; fmul splitT; mov al, 1; fstp g_treeHitT` schedule (the
  explicit cast emitted `mov al, 1` after `fstp`).
- Compiler-model investigation (`D:\msvc6-research\MSVC6-decomp`):
  `pack_stack_slots`/`sort_stack_slots_by_density`/`order_stack_object` explain
  the frame difference: the reference allocates `0x9c` bytes while this build
  allocates `0x84` and uses different slot order/sharing, so the remaining
  mismatches are stack-slot operands (`[esp+N]`) and associated x87 schedule
  choices in the shared source expression tree. Explicit `fromV1` locals,
  array forms for the vector triples, local hit-normal arrays/scalars, and
  reordering the barycentric terms were all measured and reverted (they
  lowered matching and/or changed the frame to `0x94`/`0xac`).
- Naming recheck: no reference string names `TraceBsp` or its parameters; the
  canonical symbol `?TraceBsp@GEOMETRY@@QAEDPAUBspNode@@PBN1@Z` and the
  `(BspNode *, const double *, const double *)` signature stay unchanged.
- Verification: RTM build `build.ps1 -Target ENGINE`; `build_debug_vc6.py
  --target ENGINE --skip-build` `.text` parity `0x2f5da` bytes on both sides;
  `reccmp --nolib` TraceBsp **67.54%**, ENGINE Implemented **545 / 545**,
  Accuracy/Progress **98.25%**. The row remains below 100 and is marked done
  in the method queue; the remaining difference is compiler stack-slot / x87
  scheduling residue.


## ENGINE_LIGHT_ITEM::ApplyDiffuse (2026-12-27)

- `ENGINE_LIGHT_ITEM::ApplyDiffuse` (`0x416990`, 1699 bytes) is raised from
  **64.63%** to **97.34%**. REA (`ref/rea/ida/ENGINE/asm/416990.asm`, Ghidra
  `416990.c`) confirms the range/distance rejection, per-submesh centre
  distance, per-vertex normal/shadow-ray path, dot/vdist/attenuation chain,
  group/record append with 256-entry growth, and the two colour accumulations
  with clamp and `0x2000000` vertex mark all remain functionally identical.
- Source-shape pass from the reference asm: the light position, light vector,
  base colour, scaled colour, shadow normal, scaled normal, shadow origin and
  world point are `CVECTOR` locals (the reference frame `0xa8` is built from
  their 12-byte slots); `oldColor1`/`oldColor2` are separate locals while
  `red`/`green`/`blue` are reused between the two colour writes; the group
  record path uses `groups[groupIndex]` directly and the `TraceModel` call
  result is compared directly. These reproduce the reference stack frame and
  all stack-slot offsets (`0x0c..0xa8`) and leave only the world-transform x87
  operand order and `TraceModel` argument-push scheduling around the call.
- Remaining residue is VC6 x87 scheduling/register-allocation tie-break: the
  reference evaluates the three world coordinates in source order `y,z,x` /
  `z,x,y` and interleaves the `TraceModel` argument pushes with the FPU chain,
  while our build reorders the flat sums (`z,x,y` / `y,z,x`) and places part of
  the push/`mov ecx, g_geometryCache` sequence later. Scalar-temp accumulation,
  parentheses/term permutations, `+=` chains and CVECTOR constructor forms
  were measured; they fix the FP order but change the push schedule and lower
  matching (`temp_plus` 96.90%, constructor 94.46%, nested 90.37%). No missing
  branch, statement, call, field or handler remains.
- Naming recheck: the canonical symbol
  `?ApplyDiffuse@ENGINE_LIGHT_ITEM@@QAEXHHPAUENGINE_LAYER_NODE@@@Z` confirms the
  class and `(int, int, ENGINE_LAYER_NODE *)` signature; no reference string
  names the method or its parameters, so the semantic names stay.
- Verification: RTM build `build.ps1 -Target ENGINE`; `build_debug_vc6.py
  --target ENGINE --skip-build` `.text` parity `0x2f64a` bytes on both sides;
  `reccmp --nolib` ApplyDiffuse **97.34%**, ENGINE Accuracy/Progress
  **98.31%**, Implemented **545 / 545**. The row remains below 100 and is
  marked done in the method queue; the remaining difference is compiler x87 /
  push-scheduling residue.

## SERVER::Execute (2026-12-27)

- `SERVER::Execute` (`0x422240`) is raised from **63.00%** to **98.53%**;
  only six register-name differences in the exclusive-entity catch block
  remain.
- Root cause of the 63% regression: `SERVER::AppendTrace` (`0x422A30`,
  `0x422A30..0x422B84`) was split into `g01_trace.cpp`, so VC6 could not inline
  it into the two outer catch blocks of `SERVER::Execute`. The reference
  inlines the complete `AppendTracePart(text)` + `AppendTracePart("\n")` body
  there, including the constant-string `strcat` fast path documented in
  `c2/lower/lower_strcat.c` (a `%`-role string constant emits fixed loads/stores
  instead of a runtime `repne scasb`/copy loop). Moving `AppendTrace` and its
  `static AppendTracePart` helper into `g01_server.cpp` (with the former
  `g01_trace.cpp` per-file `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` profile moved
  to `g01_server.cpp`; no `/Gf` string pooling) reproduces the inlined catch
  code and keeps `SERVER::AppendTrace` at **100.00%**.
- `LOG_OBJECT::AppendTrace` (`0x4267C0`) moved from `g01_server.cpp` to
  `g03_util.cpp` so its `g_server.AppendTrace(text)` forwarder stays an
  out-of-line call (`0x4267C0` is 18 bytes in the reference); in the same TU as
  the definition VC6 inlined it there as well, regressing that row to 2.70%.
  The forwarder is back at **100.00%**.
- The reference trace string at `0x4377EC` is a string literal, not a global
  array: only `SERVER::Execute` references it and `lower_strcat.c`'s constant
  branch requires a literal. The source now calls
  `AppendTrace("SERVER::Execute()")`; the catalogue marker changed from
  `GLOBAL char g_strTraceServerExecute[18]` to `STRING` `"SERVER::Execute()"`,
  and the unused source/header global was removed. This closes the previous
  39-instruction fixed-copy mismatch and keeps `datacmp` at **0 issues**
  (501 variables).
- Remaining six-instruction residue (compiler register-allocation tie):
  in the exclusive-entity `catch (char *text)` block the reference emits
  `mov eax,[ebp-0x24]; push eax; mov edx,[ecx]; call [edx+4]`, then
  `lea eax,[ebp-0x18]; push __TI1H; push eax`; our clean source emits the same
  calls with `edx` for the caught text, `eax` for the vtable and `ecx` for the
  throw-object temporary. All paths, calls, stores and EH transitions are
  otherwise instruction-identical. VC6's `c2/regalloc` scores these short live
  ranges and breaks the colour-queue tie by tuple ordinal
  (`build_live_ranges.c`, `choose_register_for_live_range.c`); source-form
  probes (catch-variable rename, local aliases `char *message`/`LOG_OBJECT *log`,
  `(*g_logPointer)` form, explicit `const char *` cast, braces/`!= 0` on the
  try condition, moving the `scaledDelta` declaration, shared loop `int i`,
  moving/removing the `owner` local, and moving `AppendTrace` definition order)
  all compiled identically and did not flip that tie. No statement, branch,
  handler or body is missing; this is left as documented register-coloring
  residue and the row is marked done in the method queue.
- Naming recheck: `SERVER::Execute` is confirmed by the reference trace string
  `"SERVER::Execute()"` and the method is not named by any other reference
  string; `SERVER::AppendTrace` is confirmed by the inlined body and the
  standalone `0x422A30` body; no function/parameter names changed.
- Verification: RTM build `build.ps1 -Target ENGINE`; `.text` parity
  `0x2f8ca` bytes on both sides (`build_debug_vc6.py --target ENGINE
  --skip-build`); `reccmp --nolib` SERVER::Execute **98.53%**, ENGINE
  Accuracy **98.33%**, Progress **98.15%**, Implemented **544 / 545**;
  `datacmp --all --verbose` **0 issues**. The row remains below 100 (register
  allocation residue) and is marked done in the method queue.

## Folded nullsub marker remap (2026-12-27)

- `ENGINE_LIGHT_CACHE::RemoveLight` (`0x416530`) is verified functionally
  identical to the reference by REA (`0x416530`..`0x416698`): the cluster
  count decrement, tail free loop, scalar-delete sequence, free-slot scan,
  item/ID compaction and both exception handlers match. The only remaining
  diff was the call at `0x4165E2` to the reference ICF-folded nullsub at
  `0x410B70`.
- Current analysis PDB folds the empty stubs (including `ENGINE_TraceLog`,
  `Engine_Trace`, `EngineLogNoop` and `ENGINE_INI_NAME::~ENGINE_INI_NAME`) to
  `0x4197B0`, whose public survivor is `_ENGINE_TraceLog`. The catalogue
  marker at `0x410B70` named `?Engine_Trace@@YAXPAXPBDZZ`, so it did not pair
  and every caller rendered the target as `<OFFSET6>`.
- Remapping the `0x410B70` `SYMBOL` marker to the current public survivor
  `_ENGINE_TraceLog` restores the pairing (reference row
  `ENGINE_INI_NAME::~ENGINE_INI_NAME`, 100.00%) and closes the eight callers
  that shared the `<OFFSET6>` diff: `LAYER::CreateEntity`,
  `ENGINE_LIGHT_CACHE::RemoveLight`, `CSOUND::LoadSound`,
  `ENGINE_SERVER::Shutdown`, `ENGINE_SERVER::LoadResourceByName`,
  `ENGINE_2D_API::CreateSprite`, `ENGINE_2D_API::LoadSprite` and
  `ENGINE_SOUND_API::PlayMusic`. No source changed.
- Naming recheck: the reference trace string `RemoveLight(long Layer_code, long id)`
  confirms the method and parameter names; the canonical symbol
  `?RemoveLight@ENGINE_LIGHT_CACHE@@QAEXHH@Z` remains unchanged.
- Verification: canonical `reccmp --nolib` RemoveLight **100.00%**, ENGINE
  Accuracy/Progress **98.38% / 98.38%**, Implemented **545 / 545**;
  `datacmp --all --verbose` **501 variables / 0 issues**. RemoveLight leaves
  the method queue.

## ENGINE_LIGHT_ITEM::ApplyMesh (2026-12-27)

- `ENGINE_LIGHT_ITEM::ApplyMesh` (`0x417800`, 798 bytes) is raised from
  **55.90%** to **91.74%** (raw `reccmp --nolib` matching; 230 emitted
  instructions on both sides). REA (`ref/rea/ida/ENGINE/asm/417800.asm`,
  Ghidra `417800.c`) confirms functional identity: the camera-space transform
  rejects out-of-range/flag-0x10/empty meshes, the per-vertex dot and
  attenuation chain rejects non-positive dot and below-threshold atten, the
  two colour accumulations clamp each channel, and the unique counter
  `g_lightPassCounterA` increments only on the updated path.
- Source-shape evidence from the reference frame: `lightLocal`, `baseColor`
  and `litColor` are `CVECTOR` locals, which reproduces the reference 0x38
  frame and its exact stack-slot offsets (`-0x04..-0x38`, including the
  partially materialised `litColor` and saved `verts` slot); the transform
  uses `+=` in y,z,x order, the normal dot uses `+=`, the colour-2 snapshot is
  read once at loop top, and both colour writes use `TruncToDword` with
  `g_lightColor2Scale`. The reference maintains two vertex walks (x through
  the indexed base pointer, the remaining fields through an incrementing
  vertex pointer); mirroring that gives the same 230-instruction schedule and
  stack offsets.
- Remaining residue is VC6 register-allocation/bias tie-break only: the
  indexed vertex-base induction pointer is `ecx` in our build instead of the
  reference `esi` (its stack slot and reload are identical), and the derived
  vertex pointer is based at `+0x08` instead of `+0x10` (all field
  displacements therefore differ by +8); this shifts jump offsets and accounts
  for the 8.26% residual. `c2/regalloc/choose_register_for_live_range.c` and
  `build_colour_queue.c` select register colour from the live-range hash/queue;
  source probes (CVECTOR ctor/assignment/operator forms, top vs inline
  declarations, variable rename, nested-if vs continue, loop/index/increment
  forms, explicit vs indexed second pointer, `register`, `/O*` flag sets and
  `/G5`/`/G6` CPU switches) did not flip the colour tie while keeping the
  reference instruction sequence. No branch, field, statement or call is
  missing.
- Naming recheck: canonical symbol
  `?ApplyMesh@ENGINE_LIGHT_ITEM@@QAEXHHPAUENGINE_LAYER_NODE@@@Z` confirms the
  class and `(int, int, ENGINE_LAYER_NODE *)` signature; no reference string
  names the method or its parameters, so the semantic names remain.
- Verification: RTM build `build.ps1 -Target ENGINE`; `.text` parity
  `0x2f8ea` bytes on both sides (`build_debug_vc6.py --target ENGINE
  --skip-build`); `reccmp --nolib` ApplyMesh **91.74%**, ENGINE
  Accuracy/Progress **98.64% / 98.64%**, Implemented **545 / 545**;
  `datacmp --all --verbose` **501 variables / 0 issues**. The row remains
  below 100 and is marked done in the method queue.

## BspBuildNode::Build (2026-12-27)

- `BspBuildNode::Build` (`0x403140`) is raised from **53.47%** to **59.02%**
  (`reccmp --nolib` raw matching). REA (`ref/rea/ida/ENGINE/asm/403140.asm`)
  confirms the reconstructed body is functionally identical: the candidate
  plane scoring loop, bit-buffer random pick for counts above ten, triangle
  splitting/intersection reconstruction, duplicate-id compaction, front/back
  child recursion and the allocation/free order all match.
- Source-shape fixes from the reference frame and operands: comparison
  literals against zero use `g_d_zero` (the reference `fcomp g_d_zero`), the
  position subtraction/offset helpers take `const double *` to `.m_x` so the
  reference pointer bases are emitted, the dot helper accumulates explicit
  `dot =`/`dot +=` statements in x/y/z order, the redundant `sourceA/B/C`
  locals were removed so the triangle copies read `g_currentTriangle` directly,
  and the top `#pragma optimize("w", off)` was removed to match the reference
  global reload order around calls.
- Remaining residue is VC6 register-allocation/alias information only: our
  build folds `GetPointPlaneDot`'s pointer formals into direct base/displacement
  operands and strength-reduces the `triangles[g_candidateLoop]` /
  `triangles[g_otherLoop]` array accesses to induction pointers, while the
  reference keeps the point pointer in `[ebp-4]` and reloads aliased globals
  around the inlined helper store; this shifts the scratch frame by four bytes
  (`0xb4` vs `0xb0`) and leaves the fallback branch/register choices as
  tie-breaks. No branch, statement, handler or call is missing.
- Tail-merge note (review F9): our compiled body has three calls to
  `operator delete` (`0x4143a0`, `0x4148b6`, `0x4148f9`) against the
  reference's two (`0x403ca5`, `0x403ce8`) because VC6 did not merge the
  coplanar/split delete tail; the same object is freed on both branches, so
  semantics are identical and this is part of the tail-merge/codegen residue.
- Naming recheck: canonical symbol
  `?Build@BspBuildNode@@QAEPAUBspNode@@PAPAUGeometryTriangle@@H@Z` confirms the
  class and `(GeometryTriangle **, int)` signature; no reference string names
  the method or its parameters, so the semantic names remain.
- Verification: RTM build `build.ps1 -Target ENGINE`; canonical `reccmp --nolib`
  Build **59.02%**, canonical report refreshed; `datacmp`/`verexp`/`vtable` are
  unchanged. The row remains below 100 and is marked done in the method queue.

## GEOMETRY::TraceModel (2026-12-27)

- `GEOMETRY::TraceModel` (`0x404d00`) is raised from **45.41%** to
  **48.91%** (`reccmp --nolib` raw matching). REA
  (`ref/rea/ida/ENGINE/asm/404D00.asm`; Ghidra `pseudocode/functions/404D00.c`)
  confirms the reconstructed body is functionally identical: the
  `GetCoreIndex` early-out `999.9990234375f`, `filterCount`/`extraFilter`/
  `filterMode` setup, mode-1 id-list entity loop with bounding-sphere rejection,
  BSP/triangle-scan/mesh-intersection dispatch and hit-id writes, mode-2
  `flags & 8` entity loop with primary/extra id filters, sphere rejection,
  world-to-object transform, cache/mesh dispatch, and final
  `groupOut`/`triangleOut`/`normalOut[0..2]`/`g_bestHitDistance` writes all
  match the reference branches, calls and stores. The reference `normalOut`
  only writes indices 0..2 (already recorded in `original-engine-bugs.md`).
- Source-shape fixes from the reference: extracted the inline
  `SkipByBoundingSphere` helper so the rejection block keeps the reference
  operand/temporary layout, moved the transform local-array declarations and
  mode-2 `hit` reset before the sphere test, and wrote the `TraceBsp` second
  condition as `g_bestHitDistance > g_treeHitT` so VC6 emits the reference
  `test ah, 1` compare/NaN path.
- Remaining residue is VC6 frame/register/x87 tie-break only: the reference
  frame is `0x84` (density-sorted slot packing over the `0x80` threshold)
  while ours is `0x78` (greedy slot joining merges the `cx`/`cy` and
  `filterCount` homes and pairs the branch `pos`/`ex` temp slots differently);
  `modelSlot`, `extraFilter` and `filterCount` stay in `esi`/`edi`/`ebx`
  instead of the reference spill/reload homes, and the commutative operand
  ranking reorders the shared transform/denominator x87 sums. No branch,
  statement, call, field or handler is missing.
- Naming recheck: canonical symbol
  `?TraceModel@GEOMETRY@@QAEMHPBM0PAK11PAMKPBK@Z` confirms the class and
  `(int, const float *, const float *, dword *, dword *, dword *, float *,
  dword, const dword *)` signature; no reference string names the method or its
  parameters, so the semantic names remain.
- Verification: RTM build `build.ps1 -Target ENGINE`; `.text` parity
  `0x2f8ca` bytes on both sides (`build_debug_vc6.py --target ENGINE
  --skip-build`); `reccmp --nolib` TraceModel **48.91%**, ENGINE
  Accuracy/Progress **98.66% / 98.66%**, Implemented **545 / 545**. The row
  remains below 100 (compiler frame/register/x87 scheduling residue) and is
  marked done in the method queue.

## ENGINE::ClipPolygon (2026-12-27)

- `ENGINE::ClipPolygon` (`0x4191a0`) is raised from **41.99%** to
  **50.01%**. REA (`ref/rea/ida/ENGINE/asm/4191a0.asm`) confirms the four
  fully inlined frustum-plane stages, the shared outer plane0/plane1 count
  loops, and the `LerpColor`/intersection expansion. The source now matches
  the reference's direct `g_clipCounts.plane0`/`plane1` byte accumulation,
  uses the reversed comparison form (`Y OUT_TEST scale * X`, with the
  plane0/1/2/3 operators adjusted) so the compiler strength-reduces the `X`
  pointer as in the reference, uses the `1.0e-10` literal directly in the
  intersection guard, and accumulates `LerpColor` into a `dword blendedColor` in
  blue/red/green order. No assembly is used in this function (clean C only).
- Residue: the helper/inlined code is instruction-for-instruction identical
  modulo VC6 register/schedule tie-breaks: the reference colors the loop
  index `i` as `edi` and `prev` as `ebx` while our build uses `ebx` for `i`
  and `edi` for `prev` (and `cur`/count temps rotate between `ecx`/`edx`),
  the inlined `LerpColor` schedules channels in `GBR` order instead of the
  reference's `BRG` order with permuted stack slots, the first loop's
  `if (i >= m_clipCount)` helper-return check emits a compare/reload block,
  and three helper `return 0` paths duplicate epilogues while the reference
  shares `0x41B455`. The instruction counts are 2199 reference / 2280 ours
  (with the remaining deltas in those tie-break blocks); every branch,
  statement, call, field offset and arithmetic operation is present.
- Source-shape experiments: direct macro expansion in `ClipPolygon`,
  pointer/reference helper parameters, member helpers, the one-test
  restructured deletion loop, `LerpColor` component-order/cast/intermediate
  /helper variants, declaration-scope and name permutations, alternative
  loop forms and compiler flags (`/Ot`, `/Oy`, `/Og`, `/Oi`, `/Oa`, `/G6`)
  either leave the register colors unchanged or lower matching. Compiler
  research (`c2/regalloc/score_live_ranges.c`, `build_live_ranges.c`,
  `choose_register_for_live_range.c`) points to live-range priority/tie
  coloring and inlining/scheduling order rather than a missing statement.
- Naming recheck: the canonical symbol is
  `?ClipPolygon@ENGINE@@QAEHXZ`; reference strings do not name the method or
  parameters, so semantic names remain.
- Verification: RTM build `build.ps1 -Target ENGINE`; `.text` parity
  `0x2f8da` bytes on both sides (`build_debug_vc6.py --target ENGINE`);
  `reccmp --nolib` ClipPolygon **50.01%**, ENGINE Accuracy/Progress
  **98.67% / 98.67%**, Implemented **545 / 545**; `datacmp --all --verbose`
  **501 variables / 0 issues**; `verexp` empty; vtable **15 tables / 100%**.
  The row remains below 100 and is marked done in the method queue.

## ENGINE::BlendRawSprite (2026-12-27)

- `ENGINE::BlendRawSprite` (`0x40b940`) is raised from **41.33%** to
  **56.53%** (`reccmp --nolib` raw matching). REA
  (`ref/rea/ida/ENGINE/asm/40B940.asm`;
  `ref/rea/ghidra/ENGINE/pseudocode/functions/40B940.c`) confirms the four
  paths: 1:1 565, 1:1 555, scaled 565 and scaled 555, with the lock/row/pitch,
  colour-mask and `Unlock` structure now matching the reference branch-for-
  branch.
- The 1:1 565 pixel body uses the user-approved 2026-12-27 reference-matching
  `__asm` block (`sd1_source/ENGINE/g04_render.cpp`, three 32-bit `fistp dword`
  conversions); its instruction sequence matches the reference inner loop
  exactly modulo stack-slot offsets. The surrounding C uses the hoisted
  `destLeft`/`srcWidth`/`pitch`/float-constant locals and the scaled and 1:1
  555 paths use explicit `destOffset` induction variables, which restores the
  reference loop strength-reduction shape (our instruction count is 558 vs the
  reference 560).
- Residue is VC6 stack-colour/register/schedule tie-break only: the reference
  frame is 0xD0 with the 4-byte slots packed in a different object order (for
  example the reference 8-byte conversion temps sit at `-0x54/-0x44/-0x3c/
  -0x34`, ours at `-0x54/-0x4c/-0x3c/-0x34`, and only the green temp shares the
  same high-half slot), and the 565 pre-guard stores / scaled-loop reload order
  differ while every branch, predicate, field offset, call and FPU operation is
  present. The 555 1:1 path's missing `/255` on the source term is an original
  shipped defect (see `docs/original-engine-bugs.md` #43) and is preserved.
- Naming recheck: canonical symbol `?BlendRawSprite@ENGINE@@QAEXHHPAUtagRECT@@0@Z`
  confirms the class and `(int, int, RECT *, RECT *)` signature; no reference
  string names the method or parameters, so the semantic names remain.
- Verification: RTM build `build.ps1 -Target ENGINE`; `.text` parity
  `0x2f8fa` bytes on both sides (`build_debug_vc6.py --target ENGINE
  --skip-build`); `reccmp --nolib` BlendRawSprite **56.53%**, ENGINE
  Accuracy/Progress **98.70% / 98.70%**, Implemented **545 / 545**;
  `datacmp --all --verbose` **501 variables / 0 issues**; `verexp` empty;
  vtables **15/15 at 100%**. The row remains below 100 and is marked done in
  the method queue.

## GEOMETRY::TraceMeshTriangles (2026-12-27)

- `GEOMETRY::TraceMeshTriangles` (`0x4055e0`) is raised from **34.35%**
  to **99.30%** (`reccmp --nolib` raw matching; the CLI effective flag reports
  `100.00%*`). REA (`ref/rea/ida/ENGINE/asm/4055E0.asm`;
  `ref/rea/ghidra/ENGINE/pseudocode/functions/4055E0.c`) confirms the body is
  functionally identical: the `GetTrack` group/triangle loops, per-group matrix
  transform of all three vertices, edge/cross/normal scaling, plane distances,
  ray/triangle barycentric checks, hit normal sign selection, and hit writes
  all match the reference branches, calls, fields and stores. No assembly was
  added.
- Source-shape fixes from the reference: switched the vector math to
  `CVECTOR` locals and operators (cross/normal/hit/bary/edge3), used a `float
  triPos[3][3]` transform block so its x87 operand order matches, called
  `GetTrack` directly instead of a zero-initializing wrapper,
  removed the redundant early group-count guard so the loop entry combines
  with the guard, used explicit `operator|`/CVECTOR expressions for
  plane/start/end distances and normal checks, and kept `normalLength` and
  `bestHitDistance` through references so VC6 emits the reference stack-home
  and compare instruction forms. The local `GeometryCrossVector` inline helper
  reproduces the reference `cross` field order/scheduling while compiling to
  the same inline body.
- Remaining residue is a single x87 scheduling tie-break in the `endDist` sum:
  the reference evaluates the three terms in `z,y,x` order (`0x4058f9` `faddp
  st(1)`, `0x4058fb` `fld normal.x`, `0x4058ff` `fmul end[0]` unmatched), while
  our build schedules the same three terms as `x,z,y`; all other 425
  instructions (including every branch, call, field offset, stack slot, FPU
  operation and handler path) align. The addition is the same three-term dot
  product modulo the compiler's term order; no branch, statement, call or
  field is missing.
- Naming recheck: canonical symbol
  `?TraceMeshTriangles@GEOMETRY@@QAEDPBM0H@Z` confirms the class and
  `(const float *, const float *, int)` signature; no reference string names
  the method or parameters, so the semantic names remain.
- Verification: RTM build `build.ps1 -Target ENGINE`; `.text` parity
  `0x2f9ba` bytes on both sides (`build_debug_vc6.py --target ENGINE
  --skip-build`); `reccmp --nolib` TraceMeshTriangles **99.30%** raw, ENGINE
  Accuracy/Progress **98.94% / 98.94%**, Implemented **545 / 545**;
  `datacmp --all --verbose` **502 variables / 0 issues**; `verexp` empty;
  vtables **15/15 at 100%**. The row remains below 100 and is marked done in
  the method queue.

## ENGINE_3D_RENDERER::DrawMesh (2026-12-27)

- `ENGINE_3D_RENDERER::DrawMesh` (`0x41D5A0`, 2478 bytes) is raised from
  **22.03%** to **39.78%**. REA (`ref/rea/ida/ENGINE/asm/41D5A0.asm`;
  `ref/rea/ghidra/ENGINE/pseudocode/functions/41D5A0.c`) confirms the vertex
  transform, backface area test, three-vertex screen copy and clip-count
  accumulation, clip-polygon path, reject/output-count handling, group batching
  and `SendEntityCommand` flush.
- The reference transform loop is hand-written inline asm: the
  `fnstcw`/`and 0FCFFh`/`fldcw` ... `or 300h`/`fldcw` 24-bit FPU precision
  control, x87 matrix projection, `sahf`/`setnbe` clip-flag bytes, the
  `g_activeDepthAlphaScale * clipZ` scaling into `fistp dword ptr [alphaIndex]`
  and the inline alpha/color/texcoord/screen stores. Implemented as one
  `__asm` block per the user-approved exception in `AGENTS.md`; the C body
  keeps the triangle/clip control flow in source (`#pragma optimize("g", off)`
  for the reference global-optimization state).
- Residue: our VC6 compile matches the reference transform asm, prologue,
  `imul` index scaling, sequential x87 order and stack-local style, but the
  reference post-transform C retains global CSE/register allocation (e.g.
  `ebx/eax/edi` cached `index * 0x30` in the backface area and the `ecx/edx/
  ebx/edi` vertex-copy loop, plus the `esi` triangle pointer) while still
  emitting `imul` for constant index scaling. With `#pragma optimize("g", off)`
  our compiler emits the matching `imul`/x87 order but recomputes the indexes
  (non-CSE), and with global optimization on it emits `lea`/`shl` expansion and
  reordered x87 scheduling instead; the remaining 60.22% is this codegen-state
  residue plus stack-offset differences (frame `0x7c` vs `0x64`), not missing
  logic.
- Naming recheck: the canonical symbol
  `?DrawMesh@ENGINE_3D_RENDERER@@QAEXPAUENGINE_MESH@@@Z` confirms the method
  and `ENGINE_MESH *` parameter; no reference string names the method or
  parameter, so `mesh` remains.
- Verification: `reccmp --nolib` DrawMesh **39.78%**, ENGINE
  Accuracy/Progress **98.98% / 98.98%**, Implemented **545/545**; `.text`
  parity **0x2f92a bytes on both sides**, `datacmp --all --verbose` **502
  variables / 0 issues**. The method remains below 100 and is marked done in the
  queue as residue.

## Batch D — union/duplicate cleanup residues (2026-12-30)

- `ENGINE_SERVER_TYPES.h`: 42 unions reduced to natural `m_cameraParams` and `ENGINE_GEOM_BSP`; synonyms/raw views removed, COM fields canonical (`IDirect3DDevice3 *m_device`, `IDirectDrawGammaControl *m_gammaControl`), textures/slots unified (`ENGINE_TEXTURE_ENTRY`, `ENGINE_TEXTURE_DATA`), `SERVER`/`ENGINE_SERVER` merged, `ENGINE` folded into `ENGINE`, the former geometry-cache view, `GEOMETRY`, and `GEOMETRY` merged into `GEOMETRY` with one `ENGINE_GEOM_RECORD`, vertex structs unified to `GeometryVertex`.
- Reccmp ENGINE (`SD1_TC=rtm`, `--nolib`): Implemented 545/545, Acc/Prog 98.98/98.98 (was 98.98 before Batch D), vtables 15/15 = 1.0.
- Batch D residue rows closed semantically: all `GEOMETRY` record methods address `m_records[index].field` directly and recover reference field displacements (`DeleteRecord`, `SetAnimIndex`, `ComputeAnimation`, `DrawInstance` all `1.000000`); `GetBounds` uses nested `ENGINE_GEOM_BOUNDS m_bounds` in `ENGINE_GEOM_RECORD` so the record base points at the bounds block (`1.000000`). `ENGINE_RENDER_CACHE::AddColor` assigns `m_entries[m_colorCount].m_handle` directly (no inline setter), restoring `0.666667 -> 0.675325` (pre-existing residue, unchanged from before Batch D). Renamed rows keep identical matching; `SERVER::Realize_Layers` current report is `0.997899` effective (raw 99.79%; single loop-exit reload-order residue, see above), not `1.000000`.
- Global params block is one `int m_globalParams[0x4C]` array; semantic enum and inline accessors (`LowDetail`, `FrameCounter`, `AvailableVidMem`, `Unk90160`) live in internal `g_global_params.h`; `g03_texture.cpp` uses accessors and `SetGlobalParam` does the direct in-range write `m_globalParams[index] = (int)value; return true` (API contract index 0..0x4B); matching restored to `1.000000`.
- All 34 dependent modules rebuilt sequentially after the final `ENGINE_SERVER_TYPES.h` change (`ENGINE_GEOM_BOUNDS`), with zero row diffs vs `baseline-batchD`.
- Documented ABI-view exceptions (DECISION-ARTIFACTS, 2027-01-01; `docs/style-rules-audit.md` §8.3): `ENGINE_3D_RENDERER` renderer overlay over the single ENGINE context, `ENGINE_ERROR_STRING` over adjacent `g_traceBuffer`/`g_traceLength` globals, `ENGINE_LAYER_NODE`/`ENGINE_ENTITY` raw-word field unions, `CollisionQueryWorkspace` over `g_collisionQuery`, and the ENGINE `g01_api_base.h` concrete API interfaces vs `COMMON_H` signatures are kept as proven reference ABI/layout views (evidence: reference addresses and offsets in §8.3; plan decision 12 for `Send_Command`).

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: ENGINE: acc 98.98->98.94 (d=-0.04) rows=560->560 fc=545->545 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x41b470 match ENGINE_3D_RENDERER::SetupCamera:0.9663->ENGINE_3D_RENDERER::SetupCamera:0.7492
`SetupCamera` keeps `GeometryVec3 planeNormal.Set(...)` and copies components into `CVECTOR m_frustum[]` instead of the `CVECTOR*` reinterpret pun; x87/stack layout residue.


## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **98.98%**, Progress **98.98%**, Implemented **545/545**; rows vs `baseline-batchG`: no score regression.
- `ENGINE_3D_RENDERER::SetupCamera` restored by `memcpy(&m_frustum[i], planeNormal.Set(...), sizeof(m_frustum[i]))`, a clean typed copy of the 12-byte normal with no `CVECTOR*` pun; row matches baseline.
- Current canonical report row (`0x41b470 ENGINE_3D_RENDERER::SetupCamera`): matching **0.9663299663 (96.63%)**. Calls, branches, fields and stores are complete; the residue is x87 operand/term order (`fld`/`fmul` swapped at `0x41b645`/`0x41b649`) and frustum-vector stack reload/store ordering.

## Array-offset cleanup H1/H3/H5 (2026-12-30)

- A19 `FontTexturePage::SetColor` (`g05_gdi.cpp`): Batch P3 replaced the dword pointer
  stride with an explicit pointer-to-array
  `dword (*vertexColor)[sizeof(ENGINE_GDRAW_VERTEX) / sizeof(dword)]` over
  `&m_vertices[0].m_diffuse` (`(*vertexColor)[0] = m_color; ++vertexColor;`), returning
  the post-loop cursor; function bytes/relocs and 1.0 match baseline. Earlier plain
  indexed loop / return `&m_unk_2928[0]` dropped 1.0 -> 0.977778 because the reference
  returns the loop cursor (`lea eax,[ecx+0x2928]`); excluded. Build: ENGINE analysis
  rebuilt with SD1_TC=rtm; reccmp --nolib all rows unchanged vs baseline-batchH6.
- A20 (`ENGINE_SERVER_TYPES.h`, `g04_render.cpp`, `g02_server.cpp`):
  `ENGINE::m_deviceNames` typed `char (*)[256]`; callback writes `*m_deviceNames`
  and steps `++m_deviceNames` (typed pointer-to-array, no `0x100` byte step); the
  `EnumerateDisplayDevices(char *namesBuffer)` signature/mangled name is kept for
  reference ABI and converts the parameter once at the boundary; callers pass
  `g_consoleLines[0]`.
- A21 `GEOMETRY::ComputeAnimation` (`g04_cache.cpp`): applied local typed inline helper
  `GeomKeyframes(GeometryTriangleIndices *triangles, int triangleCount)` returning
  `reinterpret_cast<GeometryKeyframe *>(triangles + triangleCount)`, used as
  `GeomKeyframes(triangleBase, group->m_triangleCount) + frame` while keeping the local
  `triangleBase`; function bytes/relocs and 1.0 match baseline. Replacing the local with
  `group->KeyframeAt(frame)`/`GetKeyframes() + frame` remains a residue (frame
  0x5c -> 0x64, 1.0 -> 0.550186).
- A29 `GEOMETRY::LoadFile` (`g05_geom.cpp`): added typed cursor boundary helpers
  (`GeomSubmeshFromSlot`, `GeomSubmeshAfterVertices/Indices/AnimationKeys/Bytes`,
  `GeomSubmeshByteSpan`, `GeomLodFromSubmesh`, `GeomIndexWords`,
  `GeomIndexWordsAfterVertices`, `GeomIndexTrianglesAfterVertices`,
  `GeomAnimationKeysAfterIndices`) and removed the manual casts from `LoadFile`; layout probe
  (VC6): `sizeof(ENGINE_GEOM_SUBMESH)=148`, `sizeof(ENGINE_GEOM_LOD)=16`,
  `offsetof(ENGINE_GEOM_LOD,m_submeshes)=12`, `sizeof(GeometryVertex)=40`,
  `sizeof(ENGINE_GEOM_INDEX_TRIANGLE)=6`, `sizeof(ENGINE_GEOM_ANIMATION_KEY)=28`,
  `offsetof(ENGINE_GEOM_ANIMATION_KEY,m_rot)=12`. A stateful `GeometryBlobCursor` class
  dropped LoadFile 1.0 -> 0.608838 (pointer local -> byte cursor changed register
  allocation); rewrapped as the inline typed helpers above to keep 1.0. The packed-byte
  index expansion still reads bytes from `word *indicesPtr` via the format boundary
  cast `(byte *)indicesPtr`; converting that access with a helper dropped LoadFile
  1.0 -> 0.925361 and was reverted (left as packed-index format boundary).
  `GeomSubmeshFromSlot(ENGINE_GEOM_SUBMESH **slot)` is a packed-layout boundary name:
  the argument is the address of the one-past-end slot of the pointer table inside the
  flexible `ENGINE_GEOM_LOD` allocation, and the helper reinterprets that byte address
  as the first submesh blob (not a real submesh pointer); its offset is bit-identical to
  the old cast (`offsetof(ENGINE_GEOM_LOD,m_submeshes)=12`).
- Build: ENGINE analysis rebuilt with SD1_TC=rtm; reccmp --nolib all rows unchanged
  vs baseline-batchH. ENGINE_SERVER_TYPES.h dependents rebuilt too
  (ACTION_EDITOR, ADDRESS_MAKER, Boarding, CHARACTER_EDITOR, DIALOG_EDITOR,
  QUEST_EDITOR, WS_* / XWINDOWS): all rows unchanged.
- Separate finding, not part of H: `ENGINE/g05_bfont.cpp:41`
  `memset(m_glyphRects, sizeof(m_glyphRects), 0)` keeps the original swapped
  value/count (0 bytes cleared); already recorded in `docs/original-engine-bugs.md`.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_idf.cpp`, `b_small_classes.cpp`, `g01_server.cpp`, `g02_server.cpp`, `g03_sound.cpp`, `g03_texture.cpp`, `g04_ini.cpp`, `g04_render.cpp`, `g05_bfont.cpp`, `g05_font.cpp`, `g05_gdi.cpp`, `g05_geom.cpp`, `g06_layer.cpp`, `g07_parse.cpp`, `g08_d3d.cpp`, `g08_fontcache.cpp`, `g09_layer.cpp`, `g09_layer.h`, `g10_light.cpp`, `g10_render_cache.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I4/I5: ENGINE capacity/loop `sizeof` replacements and geometry blob sizes (`offsetof(ENGINE_GEOM_LOD, m_submeshes)`, `sizeof(ENGINE_GEOM_SUBMESH)`, submesh pointer) verified with zero row changes vs baseline.

## Batch I review fixes (2026-12-31)

- `ENGINE/a_idf.cpp`: IDF cache wrap uses `sizeof(m_cache) / sizeof(m_cache[0])` (32 entries; rows unchanged).
- `ENGINE/g05_gdi.cpp`: `FontTexturePage::Load` clears the leading control glyph block with `sizeof(m_glyphs[0]) * FONT_PRINTABLE_GLYPH_START` (32 glyphs = `0x500` bytes; reference `0x40d06e` uses `0x140` dwords).
- `ENGINE/g07_parse.cpp:651,654-655,709` deferred to **H6 / O6** (`MG-ENGINE-LOCAL` geometry BSP allocation arithmetic: `/4`, `24 * nodeCount >> 2`, line 709 `+ m_extraWords`). These belong to the packed BSP/A29 geometry-boundary pass and were intentionally not changed in Batch I; no silent cleanup is claimed. Evidence: `ref/rea/ida/ENGINE/asm` `LoadGeometry` and audit `MG-ENGINE-LOCAL` (`O6, A29, H5`).

## Batch H6 boundary helpers (O4/O6)

- `g07_parse.cpp` (O6): added `BspSourceWordCount(dword byteCount)` (`(int)byteCount / (int)sizeof(dword)`) and `BspNodeStorageWordCount(dword nodeCount)` (`(unsigned int)(offsetof(BspNode, m_ids) * nodeCount) / sizeof(dword)`) and used them in `GEOMETRY::LoadGeometry` version-1 source/node allocations and the version-2 node allocation with `m_extraWords`; added `<stddef.h>` for `offsetof`. `offsetof(BspNode, m_ids)` is the 24-byte fixed node header, so both `24 * nodeCount >> 2` sites and the `/4` source count are semantic helpers now. `GEOMETRY::LoadGeometry` remains 1.0; all ENGINE rows unchanged.
- `g07_parse.cpp` residue: `BspNodeAtByteOffset` keeps the packed-BSP integer-offset form `byteOffset + (dword)base` because the byte-pointer form swapped the two `add` operands (1.0 -> 0.995781); `BspNodeFromWordCursor`, `BSP_OUTPUT_CURSOR`, and the version-1 word cursor remain boundary helpers. `COMMON_H/g04_track.h` already exposes typed `GetTriangles()`/`GetKeyframes()`/`KeyframeAt()` trailing-layout accessors; the header was left unchanged to avoid a header-wide codegen shift.
- `g04_render.cpp` (O4): added `Tga32RowBytes`, `TgaConvert565`, `TgaPalette565`; 32-bit TGA load uses `Tga32RowBytes` for allocation/row offset/row rewind/read size, and 16-bit/palette conversion uses the two RGB565 helpers. Rows unchanged (`ENGINE::LoadSprite` stays 0.953767).
- `g05_bfont.cpp` (O4): added 3-byte `FontRGBPixel` instead of raw `3 * i`/`p += 3` stepping; `ENGINE_RENDER_CACHE::Load` uses `sizeof(m_header)` (20 bytes) and `sizeof(byte) + sizeof(RECT)` (17 bytes per glyph record) instead of `0x14`/`17`; `ENGINE_RENDER_CACHE::AddColor` indexes `FontRGBPixel` rows. The original `memset(m_glyphRects, sizeof(m_glyphRects), 0)` bug is preserved. Rows unchanged (`Load` 1.0, `AddColor` 0.675325).
- `g03_texture.cpp` (O4): `TakeScreenshot` row cursor is typed `word *` over the 16bpp surface (`pitch >> 1` words per row) instead of byte-pointer `2 * (... >> 1)` arithmetic; `TakeScreenshot` remains 1.0.
- Residue: `g05_gdi.cpp` `FontTexturePage::CreatePageTexture` keeps `destBase += textureWidth` because the indexed `destRow` form regressed 1.0 -> 0.716724; `g04_render.cpp` `BlendRawSprite` (0.565295) pixel/inline-asm loops remain as-is; TGA conversion loops keep explicit `(h-y-1)*w+x` row indexing. All ENGINE rows unchanged vs `baseline-batchH6`.

## P4 union UNCLEAR decisions (2026-12-31)

- `g04_cache.cpp` `DrawInstance`/`DrawInstanceSimple` `reinterpret_cast<ENGINE_MESH *>(recordIndex)` (`0x4106B0`/`0x410860`): the reference loads the dword at instance `+0x10` into `esi` and, after `test al, 40h`, pushes that raw value to `ENGINE_3D_RENDERER::DrawMesh` (`0x41D5A0`); `DrawMesh` dereferences it as `ENGINE_MESH` (`flags/verts/tris/vertCount/triCount`). The instance `+0x0C` is `m_flags` and `+0x10` is the discriminated geometry handle (`GAME_ENTITY::m_handle` slot; the same slot is the natural `m_geometry` union in `GeometryObject`): `0x40` selects a mesh pointer, while other paths treat it as a record/cache index. The cast stays at this boundary as the faithful original raw-handle idiom (no new union, no layout change); `DrawInstance` and `DrawInstanceSimple` remain 100.00%.
- `GeometryObject` in `g07_geometry.h` is a local duplicate of the `GAME_ENTITY` prefix/tail with its own names (ARTIFACT by audit); its `m_geometry { int m_cacheIndex; GeometryMesh *m_mesh; }` field is a natural discriminated union (ORIGINAL by audit). The `g07_query.cpp` casts are ENGINE-internal layer-entity views; full unification with `GAME_ENTITY` remains deferred to the ENGINE duplicate pass (Batch D), not a union UNCLEAR. All ENGINE rows unchanged vs `baseline-batchH6`.

## Batch K1 collision hit capacity (2026-12-31)

- `ENGINE_SERVER_TYPES.h`: added `enum { COLLISION_HIT_CAPACITY = 0x400 };` beside `CollisionHit` and changed `CollisionQueryState::m_hits[0x400]` to `m_hits[COLLISION_HIT_CAPACITY]`; `m_sectors[0x400]` was left unchanged in K1 and is named `COLLISION_SECTOR_CAPACITY` in the P5 section below. Layout/ABI are unchanged.
- `g08_collision.cpp` `CollisionWorld::TestObject`: guard uses `m_hitCount != COLLISION_HIT_CAPACITY` and end check uses `m_hits + COLLISION_HIT_CAPACITY`, matching the reference `0x406a4c` (`cmp esi, 400h`) and `0x40740b` (`cmp eax, offset unk_43BF1C`, with base `0x439F1C + 0x400 * 8 = 0x43BF1C`). This is a valid one-past-end check, not a bug or out-of-bounds write.
- Verification (RTM): `CollisionWorld::TestObject` remains 36.07%; all ENGINE rows equal `baseline-batchI`. The 17 targets that include `ENGINE_SERVER_TYPES.h` (`ACTION_EDITOR`, `ADDRESS_MAKER`, `Boarding`, `CHARACTER_EDITOR`, `DIALOG_EDITOR`, `QUEST_EDITOR`, `WS_BACKGROUND`, `WS_BUTTON`, `WS_EDITSTRING`, `WS_HMENU`, `WS_LIST`, `WS_PROGRESS`, `WS_SLIDER`, `WS_VCHECK`, `WS_VMENU`, `WS_VRADIO`, `XWINDOWS`) were rebuilt and re-measured with 0 row changes. No new residue.


## P5 named constants

- Touched files: `ENGINE_SERVER_TYPES.h`, `b_small_classes.cpp`, `g01_globals.cpp`, `g01_types.h`, `g03_texture.cpp`, `g04_common.h`, `g04_ini.cpp`, `g04_render.cpp`, `g05_bfont.cpp`, `g05_font.cpp`, `g05_gdi.cpp`, `g06_interfaces.h`, `g06_layer.cpp`, `g07_geometry.h`, `g08_collision.cpp`, `g08_d3d.cpp`, `g08_geometry.h`, `g09_layer.h`, `g10_layer.cpp`, `g10_render3d.h`.
- `ENGINE_SERVER_TYPES.h` introduces engine capacity constants as macros (an enum block perturbed `ACTION_EDITOR::BuildQuests` register tie-break) and uses them in `m_lineStarts`, `m_pages`, `m_records`, `m_meshes`, `m_sectors`, `m_textureSlots`, `m_textures`, `m_globalParams`, `m_sprites`/flags/heights/widths; `g_layerList`, `g_gammaRamp`, `g_screenSaveBuffer`, `LAYER::m_chain`, collision node stack and `g04_render` sprite/texture bounds use the same capacities. `COLLISION_HIT_CAPACITY` remains the K1 enumerator, `COLLISION_SECTOR_CAPACITY` is separate.
- `g04_ini`, `g05_gdi`, `g05_font`, `g03_texture`, `g05_bfont`, `b_small_classes` and `g10_layer` loop bounds use `sizeof` array counts or the named layer-chain capacity.

## Format naming

- CFF geometry header: `ENGINE_GEOM_FILEHDR::m_materialCount` is the number of material/texture subrecords (`ENGINE_GEOM_MATERIAL` + `ENGINE_GEOM_SUBRECORD` arrays; fan `MaterialCount`), not a mesh count. `ENGINE_GEOM_FILEHDR::m_lodCount` and `ENGINE_GEOM_RECORD::m_lodCount` count LOD models (`ENGINE_GEOM_RECORD::m_lods[]`, `ENGINE_GEOM_LOD`; fan `LOD`), with the per-LOD header local `lodHeaderPair[0]` holding the submesh count. `m_animIndex`, `GetAnimIndex` and `SetAnimIndex` keep their existing API names and select the active LOD index.
- CFF animation records: `ENGINE_GEOM_ANIMATION_KEY` is the 28-byte per-submesh key (`m_posX/m_posY/m_posZ`, `m_rot`, `m_frame`; fan `ANIMATIONS {TRANSLATION,ROTATION,Frame}`), not skin/bone data. `ENGINE_GEOM_SUBMESH::m_animationKeyCount`, `ENGINE_GEOM_SUBHDR::m_animationKeyCount` and `ENGINE_GEOM_LOD::m_maxAnimationKeyCount` are animation-key counts/capacities. `COMMON_H/g04_track.h` `GeometryKeyframe::m_frame` is the key's frame/time field.
- CFF mesh tag: `ENGINE_GEOM_SUBMESH::m_name` and `ENGINE_GEOM_SUBHDR::m_name` are the 4-byte mesh name/tag (`Name[4]`, fan `name`), copied into `GeometryGroup::m_name` by `LoadFile`.
- TF header: `ENGINE_TEXTURE_FILE_HEADER::m_maskCount` is the 8th header byte, the palette mask count (`MaskCount` in the fan format). The engine does not read it; format/width/height/mips handling is unchanged.

## BSP field naming (2026-12-31)

- `ENGINE_GEOM_RECORD::m_bsp` (`union ENGINE_GEOM_BSP { LONG m_fileOffset; BspNode *m_root; }`) is the optional CFF BSP section slot: `LoadFile` writes `ENGINE_GEOM_FILEHDR::m_bspOffset` into `m_fileOffset` (nonzero = BSP present), then overwrites the same dword with the `BspNode *` returned by `LoadGeometry` (`m_root`); `TraceModel`/`TraceBsp` and the record destructors read it. Reference `40ECD0.asm` confirms the original reuses the one record slot for the offset and later the BSP root.
- Clean `BspNode *m_bspRoot` + local `LONG bspOffset` was tried and dropped `GEOMETRY::LoadFile` 1.0 -> 0.298965 (ENGINE Accuracy 98.98 -> 98.85): the reference keeps the offset in the record slot across the whole LOD parse, so a stack/register local changes the frame and register allocation. The union stays for ABI/codegen fidelity (same 4-byte slot as `ENGINE_GEOM_FILEHDR::m_bspOffset`), not as a type-pun alias. Reverting to the union restores all ENGINE rows to baseline (0 diffs).
- `g07_parse.cpp` `GeometryFileHeader::m_extraWords` is the extra dword count for the version-2 BSP node allocation (`BspNodeStorageWordCount(...) + m_extraWords`), not the file offset.
- `g07_query.cpp` reads `m_records[cacheIndex].m_bsp.m_root` directly as `BspNode *` (no cast); `DeleteRecord`, `GEOMETRY::GEOMETRY` and `GEOMETRY::~GEOMETRY` use `m_bsp.m_root`.

## Style-rule audit (L-ENGINE, 2027-01-01)

- Tree state: branch `main`, HEAD `66eaa946` (`refactor: name extern array extents with capacity constants`), unstaged edits only in `sd1_source/ENGINE/**`, `docs/style-rules-audit.md`, `notes/engine.md`; no index changes.
- Scanner before: `ENGINE` findings 811 = candidate 252, likely_exempt 545, approved_exception 14 (rules: r1 40, r2 10, r3 13, r5 15, r6 106, r7 20, r8 48). Scanner after: ENGINE candidate 96 = documented exceptions (r1 2, r2 1, r3 1, r5 15, r6 68, r7 2, r8 7); no undocumented candidate remains.
- Fixed 156: rule 1/7 typed `reinterpret_cast`/`ViewAs` views, pointer-to-array/member reads, cursor indexing, `sizeof(byte/word/dword/float)` steps and `ENGINE_TRIANGLE_VERTEX_COUNT` stride; rule 2 dummy parameter names and `Unk90160`->`ReservedGlobalParameter`; rule 3 real clean cast removal (intermediate typed locals in `g04_cache.cpp`/`g05_gdi.cpp`, redundant `(double)` casts removed in both `LerpColor` copies; grouping-only parens for the distinct inner `reinterpret_cast` in `g05_geom.cpp:63,104`); rule 6 semantic renames (`free2`->`freeBytes`, `total2`->`totalBytes`, `desc1/2`->`hardwareDesc/softwareDesc`, `key0/1/2`->`firstKey/secondKey/thirdKey`, DVECTOR `v`->`rhs`/`vector`, `a`->`left`/`vertex`, edge names, `prev2`->`previous`, `v1/v2`->`frustumCornerA/B`, `red2/green2/blue2`->`redColor2/greenColor2/blueColor2`, `ENGINE_ENTITY::m`->`m_fields`, `ENGINE_LAYER_NODE::f`->`m_fields`, light `r/g/b`->`m_red/m_green/m_blue`, template `T`->`ViewType`); rule 8 14 decimal constants (see docs §8.3).
- Documented exceptions remain in `docs/style-rules-audit.md` §8.3 with exact lines/evidence: virtual `f2` slots; conventional UV/matrix names and matrix-element notation; `p1` local stack-layout tie-break in exact `GEOMETRY::LoadGeometry`; TGA header format fields; flexible-tail `[1]` members; generic untyped `VectorConstruct` byte-stride advance (`g06_layer.cpp:205`); BSP byte-index expansion (`g05_geom.cpp:351`, typed indexing regresses `GEOMETRY::LoadFile` 1.0 -> 0.983/0.989); `SetErrorText` single-pass `do/while(0)`; `FontTexturePage::Load` cast chain (`g05_gdi.cpp:457`); `goto`/label pairs in `EngineWndProc`, `SERVER::ChangeMode`, `ENGINE::BindTexture`, `LAYER::CreateEntity`, `ENGINE_3D_RENDERER::DrawMesh` (clean rewrites measured and regress the exact reference rows; see §8.3).
- External dependencies: `ENGINE_SERVER_TYPES.h` is included by 18 files in 17 external modules (`ENGINE/ENGINE_SERVER_TYPES.h`; ACTION_EDITOR, ADDRESS_MAKER, Boarding, CHARACTER_EDITOR, DIALOG_EDITOR, QUEST_EDITOR, WS_BACKGROUND, WS_BUTTON, WS_EDITSTRING, WS_HMENU, WS_LIST, WS_PROGRESS, WS_SLIDER, WS_VCHECK, WS_VMENU, WS_VRADIO, XWINDOWS) and transitively exposes `g01_api_base.h`; no other changed ENGINE header is included externally. All 105 targets were rebuilt sequentially (RTM for ENGINE/NAVIGATOR/RANSACK) with zero canonical report diffs vs baseline.
- No new original-engine bug was identified by these mechanical/style-only changes; no source comments added; scanner/tests unchanged.
- Verification: all 105 targets rebuilt (`SD1_TC=rtm` for ENGINE/NAVIGATOR/RANSACK) OK; `build_debug_vc6.py --skip-build` parity 105/105 OK; `update_html.py --include-exact` + `index.html`; 210 canonical JSON vs baseline `semantic_diffs 0`, `line_label_only_diffs 0`, ENGINE 545/545, overall 4632/4632, 99.361729%; `datacmp` 104 zero + CORE only `g_eventNames`; `verexp` 105/105 empty; `annotations_lint --strict` clean; pytest 177 passed; `git diff --check` clean; EOL clean; final scan `%TEMP%\opencode\style-audit-after-engine.json`.


## Develop cleanup (2027-01-02)

- `ENGINE_3D_RENDERER`/`ENGINE_RENDER_DEVICE` were merged into `ENGINE`; `CollisionQueryWorkspace` was folded into `CollisionQueryState` (the temporary unions were removed); `ENGINE_ERROR_STRING` was replaced by `ClearTraceBuffer`/`AppendErrorMessage`/`SetTraceMessage`; `GeometryObject` was replaced by `ENGINE_ENTITY`; API mirrors were aligned with `COMMON_H`.
- `ENGINE_ENTITY`/`ENGINE_LAYER_NODE` keep their raw-word field-index unions as the indexed field contract, guarded by compile-time size checks; field offsets are checked in `test/unit/test_engine_layout.cpp`.
- The deferred-view/ABI exception notes in this file and `docs/style-rules-audit.md` §8.3 describe the reconstructed baseline and are historical.
- User-approved retained source shapes (raw-word `ENGINE_ENTITY`/`ENGINE_LAYER_NODE` unions, direct `CollisionQueryState` fields, single `m_resourceIndex`/`m_mesh` union) are listed in `docs/approved-exceptions.md`; do not re-fix them.

## R-016 develop cleanup (2027-01-02)

- All 14 ENGINE `__asm` blocks removed. `SERVER::Realize_Layers`/`LAYER::ExecuteNormal` elapsed timing now uses `ReadPerformanceCounter` (`QueryPerformanceCounter`, low dword; `COMMON_H/timing.h`); 565->555 scanline conversion uses `ConvertRgb565ToRgb555`; `BlendRawSprite` RGB565 path uses `BlendSourcePixelOverRgb565`; `ApplySpecular` uses `pow` and `RoundToNearestInt` color math; `RenderGeometry`/`DrawMesh` transforms are C++ with `SetFloatingPoint24BitPrecision`/`SetFloatingPoint64BitPrecision`; material-count guard uses `TriggerDebugBreak`. Behavior locked by `test/behavior/test_engine_light.cpp`, `test_engine_render.cpp` and `test/unit/test_r016_helpers.cpp`. `ENGINE` rebuilt clean.

## Original bug fixes in touched functions (2027-01-02)

- #43: `ENGINE::BlendRawSprite` 1:1 555 path uses `BlendSourcePixelOverRgb555` with normalized weights; covered by `test/unit/test_r016_helpers.cpp`.
- #68: `ENGINE_2D_API::SaveScreenTga` now delegates to `SaveScreenToTga` (`ENGINE/g06_tga_save.h`), calls `IsScreenFlipped()` and closes the file on `SpriteLock` failure; covered by `test/behavior/test_engine_tga.cpp`.
- #72/#79: `GEOMETRY::LoadFile` validates header/subrecord counts and texture indices, closes its handle on failure, and uses `NormalizeGeometryRecordAnimationKeys` over every LOD's submeshes and keys; covered by `test/behavior/test_engine_geometry.cpp`.
- #73: `ENGINE_LIGHT_ITEM::ApplySpecular` initializes `selection` via `GetAnimIndex`; covered by `test/behavior/test_engine_light.cpp`. `ENGINE` rebuilt clean.
- #71: `WriteTraceLog` formats with bounded `_vsnprintf` and guards `CreateFileA` for `INVALID_HANDLE_VALUE` before file operations; covered by `test/behavior/test_engine_trace_log.cpp`. `ENGINE` rebuilt clean.
- #75: `FindFreeEngineTextureIndex` returns `INVALID_TEXTURE` for a full cache; `ENGINE::CreateTexture`/`ENGINE::LoadTexture` return failure and set the output index to `INVALID_TEXTURE` before touching `m_textures[ENGINE_TEXTURE_CAPACITY]`/`m_sprites`; covered by `test/behavior/test_engine_texture_cache.cpp`. `ENGINE` rebuilt clean.

## Original bug fixes (2027-01-02)

- #16: `CSOUND::ControlSound` now has an explicit `return 0` on the shared exit (disabled device, out-of-range/null buffer and `SOUND_ID_ALL` paths); Play/Stop low-byte results on the buffer paths are preserved.
- #18: `CSOUND::ReleaseStreams` now returns 0 deterministically after releasing all four interfaces and setting `m_musicDisabled`, removing the pragma-wrapped fall-off.
- #25: `GetSpriteDC` and `ReleaseSpriteDC` now use `m_renderSurface` explicitly for `index == -1` and only index `m_sprites[index]` when `index >= 0`, so `-1` never reads before `m_sprites`.
- #26: `ENGINE_DrawFormattedText` advances past a trailing `%` instead of looping forever, and `%s` treats NULL as empty and copies into `g_textFormatBuffer` with capacity-1 truncation and explicit NUL.
- #27: `FontTexturePage::BuildAtlasPage` now assigns `m_v0`/`m_v1` using `halfH` and `m_u0`/`m_u1` using `halfW` through `SetGlyphAtlasUv`, fixing swapped half-texel offsets for non-square pages; `group7_engine` tests the `SetGlyphAtlasUv` helper only (production `BuildAtlasPage` call site is not linked in the harness; source review + `ENGINE` RTM build).
- #28: `ENGINE_SERVER::SetWorldState` now returns 0 deterministically after the switch while preserving the early invalid-handle returns.
- #29: `ENGINE::BindTexture` now initializes locals/headers/caps, checks `CreateFileA` and `ReadFile`, closes handles and releases temporary surfaces/textures on failure, skips file seeking for memory textures and pixel advancing for file textures in low-detail mode, zeroes `DDSCAPS2` before `GetAttachedSurface`, rejects unknown formats via a default branch, sets `ddpfPixelFormat.dwSize` on the second `DDSURFACEDESC2`, and returns explicit values on cached-stage/final paths.
- #67: Both `SERVER::HardwareRestart` and `SERVER::Init` display-mode retry loops now increment `m_config.ddrawDevice` instead of `lpContext->m_deviceCount`, so adapters are tried and the loop terminates.
- #69: `ENGINE::ClipPolygon` restores `m_planeScaleB` before returning when `ClipPlane3` fails and restores `m_tanHalfFov` when `ClipPlane1` fails.
- #70: `ENGINE::DrawSpriteProjected` raw-sprite branch now fills `destRect` from the screen fractions and `srcRect` from `m_spriteWidths`/`m_spriteHeights` before calling `BlendRawSprite`.
- #74: `CSOUND::LoadConfig` now clones each variant into `m_sounds[target]` through `CloneSoundVariant`, clearing the target record's flags/data size/buffers instead of clearing `m_sounds[variant]`; base entries also use `ClearSoundEntryBuffers`; `group7_engine` tests the helper only (production `LoadConfig` call site is not linked in the harness; source review + `ENGINE` RTM build).
- #76: `ENGINE_LIGHT_CACHE::InitLight` saves `GetAnimIndex(meshId)` before the LOD loop and restores it after processing all LODs.
- #77: `BspBuildNode::Build` now frees `m_frontTriangles`/`m_backTriangles` with `operator delete` when the corresponding side is empty and nulls the pointers.
- #78: `ENGINE_FONT_MANAGER::LoadFont` rejects files larger than `sizeof(ENGINE_FONT_DATA)` (and short/error reads), releases the created texture slot on file/read failures, and keeps the existing success behavior.
- #80: `API_BASE_CON::GetEntityByIndex` now returns 0 when `m_nLayerIndex < 0` before indexing `g_server.m_layerPtrs`.
- #81: `IDF::Open` now normalizes `INVALID_HANDLE_VALUE`, closes the file handle and frees offset/key arrays on ReadFile/LoadIndex failure, and `IDF::LoadIndex` frees `m_offsets` if the key allocation fails.
- #82: `CSOUND::LoadSound` now tracks lock/load state, unlocks when needed, releases the created buffer and resets flags/data size/buffer pointer via `ResetSoundEntryLoadState` on failure, and only sets `m_flags = 1`/`m_dataSize` after a successful read/unlock; `group7_engine` tests the reset helper only (production `LoadSound` paths verified by source review + `ENGINE` RTM build).
- #83: `CSOUND::ReadIniLine` uses `IsIniLineTerminator`, which requires `count > 0` before reading `buffer[count - 1]`, preventing the leading-LF `buffer[-1]` read; `group7_engine` tests `IsIniLineTerminator` helper only (production `ReadIniLine` call site not linked in the harness; source review + `ENGINE` RTM build).
- #409: The 555 fallback colour packing in `ENGINE_RENDER_CACHE::AddColor` now uses the 5-bit green shift (`<< 5`) instead of the 565 `<< 6` shift.
