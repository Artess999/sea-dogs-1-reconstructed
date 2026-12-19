# ENGINE.exe - reconstruction record (in progress, two checkpoints)

Status: **IN PROGRESS** (2026-12-19, pass 1 partial). This is not a completed
first pass. Checkpoint 1 (`0a11ed4`) established the RTM toolchain, dump,
inventory, full catalogue and `ENGINE_IDF`. This continuation added the
cleanly closed small classes/objects listed below and verified them against
the reference; **27 of 549 module bodies** are implemented and 522 remain
provisional debt. The target stays IN PROGRESS.

## Toolchain and build configuration

- Target `ENGINE`, EXE, reference `ref/ENGINE.exe`, image base `0x400000`,
  entry `0x427a3e` (`start`, CRT `WinMainCRTStartup`).
- `python tools\recon\toolchain_fingerprint.py --target ENGINE`: reference
  Rich has 10 entries: `0x00000000` product 0 x5, `0x00010000` product 1
  x119, `0x000606b8` product 6 build 1720 x1, `0x000a1fe8` product 10 build
  8168 x96, `0x000b1fe8` product 11 build 8168 x44, `0x000c1c7b` product 12
  build 7291 x6, `0x000e1c83` product 14 build 7299 x25, `0x00131f62`
  product 19 build 8034 x11, `0x001d227e` product 29 build 8830 x1,
  `0x00252233` product 37 build 8755 x5. Module objects `0x0b/8168` x44
  (41 module TUs + 3 C++ CRT objects): **RTM back end**, build with
  `SD1_TC=rtm`. Our partial analysis build is RTM and `LIB-DIFF`,
  `ours-only: -`.
- `tools\recon\targets.json` ENGINE (HEAD `8effbb2`, not edited locally):
  cflags `["/Ob2","/GX"]`, libs
  `["comctl32.lib","ddraw.lib","dsound.lib","winmm.lib"]`, ldflags `[]`.
  `/Ob2` is required for the reconstructed scalar deleting destructors to
  inline the destructor body as in the reference. `/GX` is required by the
  reference C++ EH runtime; the DirectX/WINMM libs by the reference's direct
  imports (`DirectDrawEnumerateA`, `DirectDrawCreateClipper`,
  `DirectSoundCreate`, `mmio*`/`mci*`).

### Important toolchain finding: `/OPT:ICF`

The reference ENGINE retains duplicate identical bodies, e.g. both
`0x411980` and `0x401d80` are exactly `33 C0 C2 04 00`
(`xor eax,eax; retn 4`), and there are 9 separate `ret` bodies; therefore the
reference ENGINE link did **not** fold identical COMDATs. Our
`build.ps1` appends `/OPT:ICF` unconditionally in the analysis link `$extra`
(line 93, after the target's `ldflags`), while the accepted link honours
`ldflags`. Passing `/OPT:NOICF` in ENGINE `ldflags` makes accepted and
analysis differ in `.text` (`0x4fe2` vs `0x4f82`) and breaks the
`build_debug_vc6.py` parity check; without it the analysis PDB folds the
duplicate stubs, so the second reference address (`0x411980` vs `0x401d80`)
and the two API vtables cannot be 100%. This is a tooling/build-config issue
for the lead: if reference-accurate duplicate bodies are needed, ENGINE
needs `/OPT:NOICF` in **both** links (e.g. teach `build.ps1` not to append
`/OPT:ICF` for a target whose `ldflags` contains `/OPT:NOICF`). Local
`targets.json` was left unchanged (no `/OPT:NOICF`) so accepted/analysis
parity remains green for this checkpoint.

## Dump and inventory

- `python tools\rea-dump\dump.py --provider both --only ENGINE --force`:
  `ida: procedures=944 pseudocode_failed=4 recognized=148 crosscheck=ok`,
  `ghidra: procedures=653 pseudocode_failed=0 recognized=0 crosscheck=ok`,
  `crosscheck: ok=True same_start=572 ida_only=372 ghidra_only=0
  unclassified=0`.
- `ref_inventory.py --target ENGINE`: **1021 bodies, 0 module, 992 library,
  29 unknown; export 0x0**. No export directory on an EXE makes the
  export-reachability classifier classify module bodies as library; this is
  an artifact. By IDA addresses and layout the module code range is
  `0x401000..0x4267df`: **549 IDA procedures** (147779 B of bodies; range
  `0x257e0` = 153568 B). `0x4267e0` starts import thunks/CRT
  (`DirectDrawEnumerateA`, `DirectDrawCreateClipper`,
  `DirectSoundCreate`, `??3`, `__fpmath`, EH runtime, LIBC). `0x4267c0`
  (18 B wrapper calling `sub_422A30`) is still module code.
- `blindspots --module ENGINE`: 944 IDA procedures, 944 annotated at start,
  **blind 0**, `gap-unexplained: 17 (7 with non-padding bytes)`; Ghidra 649
  procedures / 572 same-start / 372 IDA-only / 0 Ghidra-only.
- `structure_audit.py --module ENGINE`: `structure_only_strong` empty;
  2823 starts, 750 IDA starts reached, 743 confirmed, 0 outside-IDA strong;
  12796 unexplained bytes / 163 spans; span classes: padding 102 B / 21,
  data 3409 B / 71, code 1968 B / 12, unclassified 7317 B / 59. The module
  range is **not clean yet**; full per-span documentation is pending the
  remaining bodies.

## Catalogue and implemented slice (27 / 549)

`reccmp/annotations/ENGINE.cpp`:
- **549 FUNCTION markers**, address order. 27 use actual PDB symbols;
  522 are provisional `sub_XXXXXX` debt markers. `function_count` is 549.
- **395 LIBRARY markers** for all IDA procedures `>= 0x4267e0`
  (CRT/import/EH/LIBC); `--nolib` excludes them. The entry `0x427a3e` is
  `_WinMainCRTStartup`.
- **4 VTABLE markers** currently: `ENGINE_API_OBJECT` `0x4311f0` (11 slots,
  **81.82%** because five folded `Notify` slots collapse to one recompiled
  address), `ENGINE_BASE` `0x43121c` (9 slots, **55.56%**, same ICF fold),
  `ENGINE_FONT_MANAGER` `0x431340` **100%**, `ENGINE_IDF` `0x4313c0`
  **100%**. Eight remaining reference tables are not catalogued yet
  (`0x4315bc`/`0x431634`/`0x4317ac` and the others in the dump).
- `ref_inventory --check-catalogue`: 1021 bodies, 0 module, no missing
  module body (EXE classification artifact); all markers listed as
  non-module review. `annotations_lint.py --strict`: clean.

Implemented bodies (all source in `sd1_source/ENGINE/`):

- `ENGINE_IDF` (`ENGINE.h`, `a_idf.cpp`): constructor `0x411370` 100%,
  scalar deleting destructor `0x4113c0` 100% (`??_E` folded with `??_G`),
  destructor `0x411440` 100%, `Open` `0x4114b0` **94.44%**, `LoadIndex`
  `0x411580` 100%, `LoadRecord` `0x411650` 100%, vtable `0x4313c0`
  100%. Layout as in checkpoint 1 (0x222c0 bytes; `m_fields[32]`,
  `m_cache[32]`, cache indices, file/offset/key pointers).
- `ENGINE_BASE` / `ENGINE_API_OBJECT` (`b_small_classes.cpp`): the small
  object constructed at `SERVER+0x498F4` (base vtable `0x43121c` 9 slots,
  derived vtable `0x4311f0` 11 slots):
  - `0x401000` constructor 100% (`m_84[0x40]` zeroed, three dwords at
    `+0x104` zeroed, `m_140[6]` zeroed, `+0x18=1`, `+0x10=-1`);
  - `0x401050` derived scalar deleting destructor 100%;
  - `0x401070` destructor body 100% (sets base vtable);
  - `0x401080` base `InitBase` 100%; `0x401090` base `Notify2` 100%;
  - `0x4010a0` base scalar deleting destructor 100%;
  - `0x4010c0` derived `InitBase` 100% (`m_0C=16`, return 1);
  - `0x4010d0` derived `SetParams` 100% (six floats stored at `+0x140`);
  - `0x401120` derived `SetValue` 100% (indexed float store, return 1);
  - `0x401140` derived `Notify1` 100% (return 1, ret 8);
  - `0x401d80` folded zero stub matched 100% (the `0x411980` duplicate
    remains unmatched only because of the `/OPT:ICF` tooling issue above);
  - `0x4119c0` base `Notify5` 100%.
- `ENGINE_FONT_MANAGER` (`b_small_classes.cpp`): constructor `0x40d590`
  100% (vtable 0x431340, 256 font pointers zeroed, 0x404..0x4C3 and
  0x4E4..0x4F3 zeroed, six colour records a/b/rgb/alpha at stride 0x20,
  scale 1.0/1.0, +0x14FC=0), scalar deleting destructor `0x40d610` 100%,
  destructor `0x40d650` 100% (deletes 256 font pointers), vtable `0x431340`
  100%.
- `ENGINE_CACHE` (`b_small_classes.cpp`): constructor `0x40ec50` 100%
  (count/total zero, 0x1000 entries stride 0x13C clear `+0x00` and `+0x14`),
  destructor `0x40ec80` 100% (deletes used `m_dataA` and `m_dataB` for
  `i < m_count`). Global object at reference `0x7c9388`.
- `ENGINE_INI_NAME` (`b_small_classes.cpp`): constructor `0x410b40` 100%
  (`strcpy` of `"engine.ini"` into the object), empty destructor `0x410b70`
  100% (ICF nullsub_1). This is the class whose methods `0x410b80` and
  `0x411070` parse/save engine.ini; those two bodies are **not implemented
  yet** (they are only reachable from `SERVER::Init`/`ChangeMode`/`Shutdown`,
  still pending).
- `ENGINE_MCI_VIDEO` (`b_small_classes.cpp`): constructor `0x417ef0` 100%
  (device id 0), destructor `0x417f00` 100% (`mciSendCommandA(MCI_CLOSE)`
  with `+4` parms). `SetWnd 0x417f20` is written in source but unreferenced
  by the placeholder root and therefore dropped from the PDB until
  `WndProc`/SERVER exists; its marker remains provisional.

## Measured state (final local build, `SD1_TC=rtm`)

| Check | Result |
|---|---|
| `reccmp --nolib` | Accuracy **99.79%**, Progress **4.91%**, Implemented **4.92% (27 / 549)**, `function_count` 549 |
| exact function rows | 26 of 27 matched function rows raw 100%; only `ENGINE_IDF::Open` 94.44% (branch-layout residue) |
| vtables | 4 catalogued: 2 at **100%** (`ENGINE_FONT_MANAGER`, `ENGINE_IDF`), 2 partial (`ENGINE_API_OBJECT` 81.82%, `ENGINE_BASE` 55.56%) due `/OPT:ICF` folding duplicate `Notify` stubs |
| datacmp | **0 variables, 0 issues** (no GLOBAL/STRING markers yet; module data/strings are not annotated) |
| verexp | empty (no exports; exit 0) |
| `.text` parity | `build_debug_vc6.py --target ENGINE --skip-build`: `.text 0x4f82 bytes on both sides` |
| annotations lint | clean (`--strict`, exit 0) |
| update_html | wrote `reports/reccmp/ENGINE.html`, `ENGINE_full.html`, refreshed `index.html` |
| blindspots | 944 IDA procedures, 944 annotated at start, **blind 0**; `gap-unexplained: 17 (7 with non-padding bytes)` |
| structure audit | `structure_only_strong` empty; 12796 unexplained bytes / 163 spans across `.text`; module not clean yet |

### Residue on `ENGINE_IDF::Open` (94.44%)

All calls/fields/returns match; the diff is the branch/epilogue layout of
the two `CreateFileA` failure checks. Reference shares a later epilogue
with `pop edi; xor eax,eax; pop ebx; ret 4` for the second failure
(`test eax,eax; je ...`), our compiler folds `if (!m_file) return 0;` into
`test eax,eax; jne 5; pop edi; pop ebx; ret 4` because EAX is already
known zero on that path. Tried local vs direct member, separate vs combined
`if` (combined lowers to 82.96%), `/Ob2`; kept the cleanest 94.44% form.
It is a branch-layout/rematerialization tie-break, not a missing branch.

## Placeholder root still present (not acceptable as final)

`z_entry.cpp` still contains the **unmarked placeholder WinMain** returning
0 and `ENGINE.h`/`z_entry.cpp` still define standalone `g_engineIdf` /
`g_apiObject` / `g_fontManager` / `g_geometryCache` / `g_iniName` /
`g_mciVideo` globals so the reconstructed bodies are linked while SERVER is
pending. The reference places `g_engineIdf` at `0x77dd28 + 0x824 =
0x77e54c` inside the SERVER object and constructs the other globals in the
`0x41e320..0x41e79d` static-init block. Replacing the placeholder with real
`WinMain 0x417b20`, `WndProc 0x417c80`, SERVER constructor/destructor
`0x41e530..0x41e760`, and the real SERVER/ENGINE objects remains the major
next task.

## Remaining work (522 module bodies + data + 8 vtables)

- Real entry/server: `WinMain 0x417b20`, `WndProc 0x417c80`,
  `SERVER::Execute 0x422240`, SERVER constructor block
  `0x41e530..0x41e79d`, destructor `0x41e760`, global init thunks.
- `ENGINE` context object `lpContext = 0x906390` built by `0x41e240` /
  `0x4084d0` (+0x9C4B0 subobject): texture/sprite/render/input methods in
  `0x40a000..0x40ecd0` (DirectDraw/DSound init, `ENGINE::SpriteLock
  0x40b2c0`, `GEOMETRY::LoadFile 0x40ecd0`, texture create/load, font
  renderer `0x40e260..0x40e860`, cache methods `0x410110..0x410ac0`,
  engine.ini parse/save `0x410b80`/`0x411070`, geometry cache methods).
- SERVER object (`0x77dd28`, size ~0x49b00): INTERFACE vtables
  `0x4315bc..0x431b0c` (340 slots; 216-slot merged IDA table at
  `0x4315bc` etc), constructor `0x411830` (0xBEB8 object, sub-vtables
  `0x4316e8/0x4316a8/0x4315f4/0x4315bc`), destructor `0x411c40`,
  `LAYER` methods `0x4133d0..0x415820`, `_DeleteEntity 0x412610`,
  `SERVER::HardwareRestart 0x41ef10`, `Realize 0x420120`,
  `Realize_Core 0x420220`, `Realize_Layers 0x4205c0`,
  `ProcessSystemMessages 0x420d80`, `ProcessMessages 0x421940`, sound/
  music/DirectSound methods `0x423140..0x424bf0`, texture wrappers
  `0x424c50/0x424e90`, `0x4264e0` screenshot, helpers `0x417ef0..0x4267c0`.
- All 387 string globals / 47 data globals (module `.rdata`/`.data`/BSS;
  strings at `0x431240..0x431cf4`, `0x434080..0x4379b0`, etc.) and the
  remaining 8 vtables need GLOBAL/STRING/VTABLE annotations for `datacmp`;
  no module data is annotated yet.
- `SetWnd 0x417f20` and other written-but-unreferenced methods will be
  retained once the real vtable/SERVER root exists.
- `structure_audit` still reports code/unclassified spans (163) because
  most bodies are not reconstructed/annotated; must be re-audited and any
  remaining non-padding span documented in this note.

## Review doubts

- The 522 provisional `sub_XXXXXX` markers are intentional debt and have no
  recompiled counterparts; `Implemented` must stay reported as 27/549.
- The `/OPT:ICF` mismatch on `ENGINE_API_OBJECT`/`ENGINE_BASE` vtables and
  the duplicate `0x411980` vs `0x401d80` stub is a build-config/tooling
  issue, not a source-logic gap; needs lead decision on `build.ps1`
  analysis-link `/OPT:ICF`.
- `z_entry.cpp` placeholder WinMain and standalone globals are temporary
  and must be removed before declaring the first pass complete.
