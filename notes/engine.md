# ENGINE.exe - reconstruction record (partial scaffold)

Status: **PARTIAL / IN PROGRESS** (2026-12-19). This is a first-pass
scaffold, not a completed module. It establishes the RTM toolchain, the
reference dump/inventory, a full catalogue of reference bodies (549 module
markers + 395 library markers), and a clean reconstructed slice
(`ENGINE_IDF`, 6 functions, 1 vtable). The remaining 543 module bodies and
their data/vtables are not implemented yet. The target stays IN PROGRESS.

## Toolchain and build configuration

- Target `ENGINE`, EXE, reference `ref/ENGINE.exe`, image base `0x400000`,
  entry RVA `0x27a3e` (`start`, CRT `WinMainCRTStartup`), entry VA `0x427a3e`.
- `python tools\recon\toolchain_fingerprint.py --target ENGINE`:
  reference Rich has 10 entries: `0x00000000` product 0 x5,
  `0x00010000` product 1 x119, `0x000606b8` product 6 build 1720 x1,
  `0x000a1fe8` product 10 build 8168 x96, `0x000b1fe8` product 11 build
  8168 x44, `0x000c1c7b` product 12 build 7291 x6, `0x000e1c83` product 14
  build 7299 x25, `0x00131f62` product 19 build 8034 x11, `0x001d227e`
  product 29 build 8830 x1, `0x00252233` product 37 build 8755 x5.
  Module objects are `0x0b/8168` x44 (41 module TUs + 3 C++ CRT objects):
  **RTM back end**, so builds require `SD1_TC=rtm`. Our partial analysis
  build confirms RTM (`0x0b/8168` x4 for its two TUs and CRT objects; verdict
  `LIB-DIFF`, `ours-only: -`; the remaining Rich entries are CRT/library
  closure that only appears once the full module is linked).
- Local `tools\recon\targets.json` ENGINE edit (NOT committed): cflags
  `["/Ob2"]`, libs `["comctl32.lib"]`, ldflags `[]`.
  - `/Ob2` is required for the reconstructed IDF bodies: the reference
    scalar deleting destructor at `0x4113c0` has the destructor body inlined;
    with `/Ob2` and the global object instantiated in another TU,
    `ENGINE_IDF::\`scalar deleting destructor'` is 100.00%, whereas without
    `/Ob2` it calls `~ENGINE_IDF` and is 37.50%.
  - Needed for the completed module (not all exercised by this scaffold):
    final cflags should include **`/GX`** after the script's `/GX-` because
    the reference links the C++ EH runtime (`___CxxFrameHandler`,
    `?__CxxThrowException@8`, `?_CallSETranslator`, `?_JumpToContinuation`,
    catch funclets). Reference imports `DDRAW.dll`, `DSOUND.dll` and
    `WINMM.dll` directly (`DirectDrawEnumerateA`,
    `DirectDrawCreateClipper`, `DirectSoundCreate`, `mmio*`/`mci*`), so
    final libs should add `ddraw.lib dsound.lib winmm.lib` alongside the
    existing `comctl32.lib`.
- Source layout: `sd1_source/ENGINE/ENGINE.h`, `a_idf.cpp`, `z_entry.cpp`.
  `z_entry.cpp` currently defines an **unmarked placeholder WinMain** (returns
  0) to provide the CRT root plus a global `ENGINE_IDF g_engineIdf` scaffold
  so the reconstructed class is linked. Both are temporary: reference
  `WinMain` is `0x417b20` and the reference `IDF` object is the subobject at
  `0x77dd28 + 0x824 = 0x77e54c` inside the server object.

## Dump and inventory

- `python tools\rea-dump\dump.py --provider both --only ENGINE --force`:
  `ida: procedures=944 pseudocode_failed=4 recognized=148 crosscheck=ok`,
  `ghidra: procedures=653 pseudocode_failed=0 recognized=0 crosscheck=ok`,
  `crosscheck: ok=True same_start=572 ida_only=372 ghidra_only=0
  unclassified=0`.
- `python tools\recon\ref_inventory.py --target ENGINE`: **1021 bodies,
  0 module, 992 library, 29 unknown; export 0x0**. Because an EXE has no
  export directory, the export-reachability walk has no root and the
  library-name backfill misclassifies the game bodies as `library`; this is
  an inventory classification artifact for EXE, not evidence that the module
  is CRT.
- By IDA procedure addresses and the code layout, the module's own code is
  `0x401000..0x4267df`: **549 IDA procedures** (147779 B of bodies; range
  `0x257e0` = 153568 B). `0x4267e0` starts the import thunks
  (`DirectDrawEnumerateA`, `DirectDrawCreateClipper`, `DirectSoundCreate`)
  and CRT/library bodies (`??3`, `__fpmath`, `__cfltcvt_init`, type_info
  destructors, EH runtime, LIBC). `0x4267c0` (18 B wrapper calling
  `sub_422A30`) is still module code. `ref_weight.py` reports 153726 B own
  code because its learned CRT signature boundary is at `0x42687e`
  (`?_JumpToContinuation`), 0x9e bytes past the last module body.
- The 944 IDA procedures split into **549 module addresses** and **395
  library/import addresses** (`>= 0x42687e` plus the thunks/CRT helpers from
  `0x4267e0`).

## Catalogue

`reccmp/annotations/ENGINE.cpp` (UTF-8, not compiled):
- **549 FUNCTION markers** in address order `0x401000..0x4267c0`.
  - Six use the symbols actually defined in our PDB (see implemented slice).
  - The remaining **543 are debt markers** with provisional names
    `sub_XXXXXX` that do not exist in our PDB; they keep the full reference
    body count in `function_count` and show `Implemented 6 / 549`, so the
    target is not falsely marked implemented. Their names must be replaced
    by real PDB symbols as each body is reconstructed.
- **395 LIBRARY markers** for every IDA procedure `>= 0x4267e0` (CRT/import
  thunks, EH runtime and LIBC). The four used by IDF have our PDB names
  (`??3@YAXPAX@Z`, `??2@YAPAXI@Z`, `_free`, `_malloc`); the entry
  `0x427a3e` is `_WinMainCRTStartup`. The rest use provisional IDA names;
  `--nolib` excludes all of them.
- **1 VTABLE marker**: `ENGINE_IDF` at `0x4313c0`. The other **11 reference
  vtables** (`0x4311f0`, `0x4315bc`, `0x431634`, `0x4317ac`, `0x431c90`,
  `0x434004`, `0x434054`, `0x4379c0`, `0x437a38`, `0x437a60`, `0x437e34`)
  are not catalogued yet.
- `python tools\recon\ref_inventory.py --target ENGINE
  --check-catalogue reccmp\annotations\ENGINE.cpp`: reports 1021 bodies,
  0 module bodies, no missing module body (the EXE inventory has no module
  class); it lists all marked addresses as "markers on non-module bodies"
  because of the export-root classification artifact above. The 549
  module markers were derived directly from the IDA procedure list and the
  `0x4267e0` CRT boundary.
- `python tools\reccmp\annotations_lint.py --strict`: clean (exit 0).

## Implemented slice: ENGINE_IDF (6 functions, 1 vtable)

`ENGINE_IDF` is the engine's indexed data file reader (the same format as
`SHIP_IDF`/`TARGET_IDF` but with only 6 bodies in this module):
`0x411370` constructor, `0x4113c0` scalar deleting destructor (`??_E` folded
with `??_G`), `0x411440` destructor, `0x4114b0` `Open`, `0x411580`
`LoadIndex`, `0x411650` `LoadRecord`; vtable `0x4313c0` (2 slots: scalar
deleting destructor, `Open`). Layout: 12-byte file header (`m_header04`,
`m_recordCount`, `m_header0C`), `ENGINE_IDF_FIELD m_fields[32]` at `+0x14`
(132 bytes each: id + name[64] + value[64]), cache fields/tables
(`m_cacheEnabled` `+0x1094`, `m_cacheCount` `+0x1098`, `m_cacheNext`
`+0x109c`, `m_cacheIndices[32]`, `m_cache[32]` of count + 32 fields),
`m_file` `+0x221a0`, `m_cachedRecord` `+0x221a4`, `m_fileName[260]`
`+0x221ac`, `m_recordOffsets` `+0x222b0`, `m_recordKeys` `+0x222b4`;
class size `0x222c0`. Source uses typed fields, `strcpy`, `memcpy` and
CRT calls; no raw pointer arithmetic, no dummy variables, no inline asm.

## Measured state (final local build, `SD1_TC=rtm`, `/Ob2` only)

| Check | Result |
|---|---|
| `reccmp --nolib` | Accuracy **99.07%**, Progress **1.08%**, Implemented **1.09% (6 / 549)**, `function_count` 549 |
| matched rows | `ENGINE_IDF::ENGINE_IDF` 100.00% (`0x411370` -> `0x4010f0`), scalar deleting destructor 100.00% (`0x4113c0` -> `0x401070`), `~ENGINE_IDF` 100.00% (`0x411440` -> `0x401000`), `Open` **94.44%** (`0x4114b0` -> `0x401140`), `LoadIndex` 100.00% (`0x411580` -> `0x401210`), `LoadRecord` 100.00% (`0x411650` -> `0x4012e0`) |
| vtables | **1 table, 100% match**: `ENGINE_IDF::\`vftable'` `0x4313c0`; 11 reference tables pending |
| datacmp | **0 variables, 0 issues** (no GLOBAL/STRING markers yet; module data/strings are not annotated, so this is not data coverage) |
| verexp | empty (no exports; exit 0) |
| `.text` parity | `build_debug_vc6.py --target ENGINE --skip-build`: `.text 0x326e bytes on both sides` |
| annotations lint | clean (`--strict`, exit 0) |
| `update_html.py ENGINE` | wrote `reports/reccmp/ENGINE.html`, `ENGINE_full.html`, refreshed `reports/reccmp/index.html` |
| blindspots | 944 IDA procedures, 944 annotated at start, **blind 0**; `gap-unexplained: 17 (7 with non-padding bytes)`; Ghidra 649 procedures / 572 same-start / 372 IDA-only / 0 Ghidra-only |
| structure audit | `structure_only_strong`: 0; `structure_only_exact`: 0; structure spans: 2823 starts, 750 IDA starts reached, 743 confirmed, 0 outside-IDA strong; 12796 unexplained bytes / 163 spans; span classes over full `.text`: padding 102 B / 21, data 3409 B / 71, code 1968 B / 12, unclassified 7317 B / 59. **Not clean yet** (unclassified/code spans remain in the module/CRT ranges; full per-span documentation is deferred until the bodies are reconstructed) |

### Residue on ENGINE_IDF::Open (94.44%)

The only non-exact reconstructed row is `ENGINE_IDF::Open`. Its logic is
identical to the reference (all calls, returns and fields match); the diff
is the branch/epilogue layout of the two `CreateFileA` failure checks:
reference emits `cmp eax,-1 / jne ...` then shares a later `pop edi; xor
eax,eax; pop ebx; ret 4` block for the second failure (`test eax,eax; je
0x2b`), while our compiler folds the second `if (!m_file) return 0;` into
`test eax,eax; jne 5; pop edi; pop ebx; ret 4` because EAX is already known
zero on that path (no `xor eax,eax` emitted). Tried: local `HANDLE` vs
direct `m_file`, separate vs combined `if`, and `/Ob2`; the combined form
dropped the row to 82.96% and was reverted. This is a branch-layout /
rematerialization tie-break, not a missing branch or call. (Reference
`Open` also fails to match our CRT `_free`/`_malloc` symbols in the full
report because the library linkage is not complete; `--nolib` is the
acceptance view.)

## Remaining work (all open, not residues)

- **543 module bodies** `0x401000..0x4267c0` outside `ENGINE_IDF`:
  - API_BASE_CON/class wrapper region `0x401000..0x402xxx` (sprite/music
    logging, sprite load/create/draw, TGA save, property accessors, many
    small virtual stubs);
  - big SERVER object constructor `0x411830` and its 4 interleaved vtables
    (`0x4315bc` 216-slot interface, `0x4315f4`, `0x4316a8`, `0x4316e8`),
    plus SERVER methods `0x411c40..0x412de0` and `0x41e7a0..0x4266f0`
    (realize/execute/system messages/sounds/geometry/layers);
  - `LAYER` methods `0x4133d0..0x415820` (assertion strings at
    `0x4313f8..0x431598`: ExecuteServerMessage, ProcessMessages, Execute,
    ExecuteExclusive, ExecuteNormal, ProcessEvent, Link, Unlink,
    Build_ChainList, FindRoot, Add_ChainNode); `_DeleteEntity` `0x412610`;
  - `GEOMETRY::LoadFile` `0x40ecd0`; `ENGINE::SpriteLock` `0x40b2c0`;
    `ENGINE::CreateTexture` `0x424c50`/`0x424e90`;
    `SERVER::HardwareRestart` `0x41ef10`; `SERVER::Realize` `0x420120`;
    `SERVER::Execute` `0x422240`; `WinMain` `0x417b20` and `WndProc`
    `0x417c80`; global static-init block `0x41e320..0x41e79d`;
  - 41 TUs/549 bodies total; the reference `.data` virtual size is
    `0x572854` (5.71 MB), mostly BSS, with 387 string globals and 47 data
    globals found by IDA in `.data`/`.rdata*`; none are annotated yet.
- Replace the unmarked `z_entry.cpp` WinMain placeholder with the real
  `0x417b20` body and make the server object + subobjects real so `/OPT:REF`
  retains the module naturally (no extra `/INCLUDE`/`/ENTRY` flags).
- Annotate all module GLOBAL/STRING/VTABLE data so `datacmp` covers data and
  all 12 vtables match; re-run the structural audit and document every
  remaining non-padding span in this range once bodies are present.
- Final targets.json row changes needed by lead: add `/GX` to cflags
  (keeping `/Ob2`), and add `ddraw.lib dsound.lib winmm.lib` to libs
  (`comctl32.lib` already there). No changes needed to kind/filename/defines.

## Review doubts

- The 543 provisional `sub_XXXXXX` markers are intentionally debt and have no
  recompiled counterparts; replacing names as bodies land is required.
- The `ENGINE_IDF` slice is real source, not a placeholder; the only
  placeholder in the scaffold is the unmarked `WinMain` in `z_entry.cpp`.
- The EXE inventory cannot classify module bodies through an export root;
  future passes should keep using the `0x4267e0` boundary and validate with
  `blindspots --module ENGINE` / `structure_audit.py --module ENGINE`.
