# CinemaSun - weather preset / sun-moon controller

Status: **IN PROGRESS** (2026-12-23). **17/17**
catalogued module bodies implemented and matched (the 16 inventory module
bodies plus the reference's own `_DllMain@12` body), `datacmp` **3 variables /
0 issues**, `verexp` empty, both vtables **100%**, `.text` parity between
accepted and analysis builds, and the PE audit clean in the module range.
Sixteen function rows and both vtable rows are exact 100.00%; the one open
row is a compiler scheduler / register-allocation tie-break:
`CINEMASUN::Apply` **97.36**. Every reference call, statement, field update,
switch arm and branch has a counterpart in our source. Apply has the
reference's exact 1309-byte body and 379 instructions on both sides; the
module `.text` matches ref at `0x5fe6`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.84%**, Progress **99.84%**, Implemented **17 / 17** (`function_count` 17) |
| exact rows | **16 / 17** functions + **2 / 2** vtables at 100.00%; open row: `Apply` 97.36 |
| `reccmp-datacmp --all --verbose` | **3 variables, 0 issues** (`g_hInstance`, `g_cinemaSun`, `g_defaultTexture` all MATCH) |
| `reccmp-verexp` | empty |
| `reccmp-vtable` | **2 tables, 100%** (`0x100070a8` `CINEMASUN`, `0x100070cc` `Entity`; IDA merged the two adjacent 9-slot tables into one 18-slot listing) |
| `build_debug_vc6.py` | `.text 0x5fe6 bytes on both sides` |
| `.text` | ref `0x5fe6`, accepted/analysis **`0x5fe6`** (equal) |
| `.rdata` | ref `0x8af`, accepted **`0x8af`** (equal), analysis `0x8cf` (+0x20 debug directory) |
| `.data` | ref `0xf40`, accepted/analysis **`0xf40`** (equal size; module string block same bytes/order) |
| `.reloc` | ref `0x6ce`, accepted/analysis **`0x6ce`** (equal) |
| toolchain | VS6 **SP3** (`0x0b/8447` module object, 1 TU) + RTM `VC98\LIB`, `/ML`, `/GX-`; flag set `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` |
| Rich | **`COMPILER-MATCH`**: all 8 reference entries match exactly; ref-only -, ours-only -, count diffs - (the restored `.rc` resource supplies `0x606c7`) |
| structure audit | module range `0x10001000..0x10002b8f` (first module function through before first library marker `??2@YAPAXI@Z` at `0x10002b90`): **0 spans**; `structure_only_outside` 2 (`0x10002b10` jump table, `0x10005a9f`), **0 strong**; `code_span_starts` only CRT `0x100053b1`, `0x10006f95`; `blindspots`: 129 procedures, 27 annotated at start, 0 interior-only, 0 documented-unannotated, 102 blind CRT (16079 B), `gap-unexplained` 1 (0 non-padding bytes), Ghidra 111 same-start / 0 Ghidra-only |
| `ref_inventory --check-catalogue` | module bodies 16, **no missing module body**; review extras: `_DllMain@12` (module body classified library by the `_` name rule) + 10 LIBRARY CRT markers |

## Inventory and catalogue

`ref_inventory`: 129 bodies, **16 module**, 113 library, **0 unknown**; export
`0x10001000` (`?CreateEntity@@YAPAVEntity@@XZ`, cdecl no arguments for this
module, unlike the usual `PAD@Z` factory). The module code is one translation
unit (`0x0b/8447` x1). `0x10001050` is the reference's own module-defined
`_DllMain@12` (26 B): it stores `hinstDLL` into global `0x100089c0` on
`DLL_PROCESS_ATTACH` and returns TRUE; the reference imports no
`DisableThreadLibraryCalls`, so this is the oracle-specific custom-DllMain case
(same situation as `DemoLogic`). It is implemented in source and catalogued as
`FUNCTION` at its reference address, so the matched function set is 17 (16
inventory module bodies + `_DllMain@12`).

For the 16 inventory module bodies:

| ref address | size | body | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 27 | `CreateEntity` - `new 0x7354`, vptr | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001020 | 5 | folded ret 8 / return-0 stub (`Entity::Realize` survivor) | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001030 | 30 | `CINEMASUN` scalar deleting destructor - calls `~CINEMASUN`, deletes flag | `??_ECINEMASUN@@UAEPAXI@Z` | 100 |
| 0x10001070 | 137 | `CINEMASUN::Init` - `g_cinemaSun`, flags, renderer `v59(v50(2))`, angles/size defaults, `LoadWeatherIni` | `?Init@CINEMASUN@@UAEHPAX@Z` | 100 |
| 0x10001100 | 7 | `CINEMASUN::~CINEMASUN` - stores Entity vtable | `??1CINEMASUN@@UAE@XZ` | 100 |
| 0x10001110 | 8 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001120 | 5 | folded ret 4 / return-0 stub (`Entity::ProcessMessage(unsigned long)` survivor) | `?Execute@Entity@@UAEJK@Z` | 100 |
| 0x10001130 | 5 | folded ret 0C / return-0 stub (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)` survivor) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001140 | 32 | Entity scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001160 | 654 | `CINEMASUN::ProcessMessage` - type 0x0D preset-by-angle, type 0x0E/size 0x13C state copy + fallback, size 0x58 sea update, type 0x4020 index select | `?ProcessMessage@CINEMASUN@@UAEJPAE@Z` | 100 |
| 0x100013f0 | 8 | `CINEMASUN::ProcessMessage(unsigned long, unsigned long, unsigned long)` (`mov eax,1; ret 0Ch`) | `?ProcessMessage@CINEMASUN@@UAEJKKK@Z` | 100 |
| 0x10001400 | 1309 | `CINEMASUN::Apply` - coordinator parameters, sun vector, sky/sea/model events and texture handles | `?Apply@CINEMASUN@@QAEXXZ` | 97.36 |
| 0x10001920 | 190 | `CINEMASUN::Realize` - render states, sun/moon texture by day/night flag, `v11` billboard | `?Realize@CINEMASUN@@UAEJKJ@Z` | 100 |
| 0x100019e0 | 8 | `CINEMASUN::Execute` (`mov eax,1; ret 4`) | `?Execute@CINEMASUN@@UAEJK@Z` | 100 |
| 0x100019f0 | 4384 | `CINEMASUN::LoadWeatherIni` - initialize 25x4 textures, 31-keyword table, read `RESOURCE\weather.ini`, parse 30 field cases, count/close | `?LoadWeatherIni@CINEMASUN@@QAEXXZ` | 100 |
| 0x10002ec5 | 23 | CRT `strtoul` wrapper (`_strtoxl(..., FL_UNSIGNED=1)`) classified module by reachability | `_strtoul` | 100 |

The extra real module body `0x10001050` (`_DllMain@12`) is exact 100.

Two vtables (both 100%):

- `0x100070a8` **CINEMASUN** (9 slots matching the `Entity` layout: scalar
  dtor, Init, Execute, Realize, the two ProcessMessage overloads and inherited
  Entity slots).
- `0x100070cc` **Entity** (9 slots, contiguous with the CINEMASUN table; IDA
  reports the pair as 18 slots).

## Object layout (0x7354)

`CINEMASUN : public Entity`, vptr at 0. Fixed fields:
`+0x004..+0x083` base/padding (`m_0C=1` in Init), `+0x084 m_active`,
`+0x088 m_api`, `+0x08C m_renderer`, `+0x090 m_sun` (`GAME_VECTOR`,
12 bytes sun vector), `+0x09C m_sunAzimuth`, `+0x0A0 m_sunElevation`,
`+0x0A4 m_sunSize` (sun size / abs), `+0x0A8 m_presets[25]` (each 0x468),
`+0x6ED0 m_current` (0x468 copy), `+0x7338 m_count`,
`+0x733C m_textureSun`, `+0x7340 m_textureMoon`, `+0x7344 m_presetIndex`,
`+0x7348 unk_7348`, `+0x734C m_dayFlag`, `+0x7350 m_7350`.

One preset is 0x468 bytes: `m_angle` +0x00 (parsed as `atoi(first)*24 +
atof(rest)`), `fog_color` +0x04, `fog_max` +0x08, `fog_density` +0x0C,
`ambient` +0x10, `ambient_spectrum` +0x14, `m_sunAzimuth` +0x18 (from the 0x13C
message payload; not parsed by the ini), `direct_spectrum` +0x1C, `specular`
+0x20, `contrast` +0x24, `sky_speed` +0x28, `sky_fog_near` +0x2C,
`sky_fog_far` +0x30, `sky_color` +0x34, `sky_tile` +0x38, `sky_specular`
+0x3C, `sky_bright_area` +0x40, `sea_speed` +0x44, `sea_amplitude` +0x48,
`sea_frequency` +0x4C, `water_transparency` +0x50, `sea_tile` +0x54,
`sun_size` +0x58, `moon_size` +0x5C, `moon_angle` +0x60, `flags` +0x64,
four 256-byte texture names at +0x68/+0x168/+0x268/+0x368.

## Behaviour

- **Init**: stores `g_cinemaSun`, clears `m_active`, resolves context 2
  renderer via `v59(v50(2))`, sets `m_0C=1`, `m_dayFlag=1`, `m_sunAzimuth=0`,
  `m_sunElevation=0.785375f` (`0x3f490e56`), `m_sunSize=100.0f`, `m_7350=0`,
  `m_presetIndex=9`, then loads `RESOURCE\weather.ini`.
- **ProcessMessage**: null returns -1; non-null returns 1.
  - type `0x0D`: payload float at `reserved`; finds first preset `i` with
    `preset[i].m_angle <= value < preset[i+1].m_angle` for `i < m_count-1`;
    copies it to `m_current`, stores `m_presetIndex`, calls `Apply`.
  - type `0x0E` / message size `0x13C`: clears `m_current`, copies 0x128 bytes
    of the compact state at `message->argument`, then the four 0x30-byte
    texture blocks to the four 0x100 slots; if `m_sunSize == 0` falls back to
    `m_presets[9]` and index 9; else sets `m_sunSize`, `m_sunAzimuth` from
    `m_current.m_sunAzimuth` and `m_sunElevation` from `m_angle`; negative size sets `m_dayFlag=0`
    and multiplies `m_sunSize` by -1; calls `Apply`.
  - type `0x0E` / message size `0x58`: copies sea fields (amplitude, frequency,
    water transparency, speed, tile) from `message->argument+0x00..0x10`; copies
    0x30-byte sea texture only when its first byte is non-zero; calls `Apply`.
  - type `0x4020`: payload int index; if `0 < index < m_count`, copies preset
    and index, calls `Apply`.
- **Apply**: resolves coordinator with `v42("coordinator","coordinator")` as
  pushed by the reference (type string, class string) then `v40`; requires all
  four current texture names non-empty. Sends direct spectrum color vector
  (index 0), fog density (float 3), fog max (int 0), ambient (float 2),
  sun direction normalized vector (index 1), fog color (int 2), ambient
  spectrum color vector (index 2), specular (float 4), int 1 = 0, sea speed/
  amplitude/water transparency (floats 6/7/8), sea frequency (int 3), sky
  color/specular (int 4/5), sky bright area truncated to int 6. Sends sky
  event `0x0E` to `v42("sky",0)&0xFFFF` with format `"ffllllffff"` (tile,
  speed, near alpha, sky specular, far alpha, sky color, dir xyz, bright
  area). Resolves sun and moon textures with renderer `v06`; looks up sky
  again and writes `v06(texture_sky)` into sky object `+0x10` when >=0; looks
  up sea and calls sea slot `+0x30` with `v06(texture_sea)` when >=0; sends
  model event `0x0E` to the sea handle with `"ffff_ll_fff_f"` (sea speed,
  amplitude, tile, transparency, frequency, `v42("model",0)`, sun xyz,
  ambient); sets `m_active=1`.
- **Realize**: if not active returns 0; render states 0x13=0x0A, 0x14=2, 0x1B=1;
  submits `v11(m_sun.x, m_sun.y, m_sun.z, m_sunSize, day?textureSun:textureMoon, 0, 1, 1,
  0)`; states 0x13=2, 0x14=1, 0x1B=0; returns 1.
- **LoadWeatherIni**: fills all 25x4 texture strings from empty default; builds
  the 31x36 local keyword table (`__THE__NEXT__TIME__PERIOD__`, `angle`,
  `fog_color`, ... `wind_speed`), opens `RESOURCE\weather.ini`, skips first
  line, then reads keyword/value pairs char-by-char with `ReadFile` /
  `SetFilePointer`, matches case-insensitively with `lstrcmpiA`, and runs the
  30 switch arms (0..29; `wind_speed` index 30 falls to default): period
  index from case 0; floats via `strtod`; ints and packed `R,G,B` colors via
  `strtoul(base 0)`; texture names concatenated with `strcat`; finally
  `m_count = period + 1` and closes the file. `CreateFileA` failure leaves
  `m_count` unchanged. The value cursor is `tokenBuffer - 1` with a 0-based
  index; on a newline terminator the NUL is written one byte before the
  newline (stripping CRLF's CR), otherwise at the last value byte when
  `bytesRead == 1`. Direct `tokenBuffer` indexing also strips the CR before
  the newline.
- **DllMain**: on `DLL_PROCESS_ATTACH` stores `hinstDLL` into `g_hInstance`
  (ref `0x100089c0`), returns TRUE.

## Data

Real module data annotated and matched (3 variables, 0 issues):
- BSS globals: `g_hInstance` `0x100089c0`, `g_cinemaSun` `0x100089c8`,
  `g_defaultTexture` (empty string) `0x100089cc`.
- String data (`STRING` markers, not `datacmp` variables): `g_coordinatorClass`
  `0x10008030`, `g_coordinatorType` `0x1000803c`, `g_sky` `0x10008048`,
  `g_skyFormat` `0x1000804c`, `g_skyAgain` `0x10008058`, `g_sea` `0x1000805c`,
  `g_model` `0x10008060`, `g_modelFormat` `0x10008068`, `g_weatherIni`
  `0x10008218`.

The module `.data` section has the same file size (`0xf40`) as the reference
and the same string bytes/order; reference string literals `0x10008078..0x10008217`
are the local keyword table initializer pool. `.rdata` accepted matches ref
size `0x8af`.

## Toolchain and flags

Fingerprint `python tools\recon\toolchain_fingerprint.py --target CinemaSun`
on the reference: 8 Rich entries; module object build `0x0b/8447` x1, CRT
entries `0x0a/8168` x42, `0x0b/8168` x3, etc. Our build with VS6 SP3 + RTM
`VC98\LIB`, `/ML`, `/GX-`, one TU matches all module/CRT entries; Rich verdict
is **`COMPILER-MATCH`** (all 8 entries match, ref-only -, ours-only -, count
diffs -; the restored `.rc` resource supplies `0x606c7`). Target flags stored
in `tools/recon/targets.json`:
`["/Od","/Og","/Oi","/Ot","/Oy","/Ob1","/Gs","/Gy","/Ow"]`.
`/Ob1` is required so `CINEMASUN::~CINEMASUN` stays a separate body called by
`CINEMASUN`'s scalar deleting destructor (`??_GCINEMASUN` vs `??_GEntity`
distinct), as in the reference. `/Ow` was needed for the 100% FPU/scheduling
rows (Init dropped to 89.29 under `/O2`); the `/Od /Og...` group reproduces the
reference `.data` literal placement and `Init`'s exact constant/order. Baseline
`/O2` did not reproduce the destructor split / `.data` layout.

## Residues (compiler tie-breaks only; all operations present)

1. **`CINEMASUN::Apply` 97.36%** (369/379 matched; body 1309 B on both sides,
   379 instructions on both sides; frame `sub esp,0x38` matches). The source
   now uses the reference's shape: separate `FindEntityByName` handle for the
   coordinator and nested `GetEntity(FindEntityByName(...))` for the sky, a
   reusable `CVECTOR workVector` for the two `ColorToVec` results and raw sun vector,
   `cosElevation` stored once, `CVECTOR sunDirVector = workVector` normalized in place,
   and a shared `ColorToVec(long, CVECTOR *)` helper. Same 20+ interface calls,
   coordinator indices, floats, events and string handles. Remaining 10
   mismatched instructions are compiler scheduling tie-breaks only:
   - sun block: three independent direction-copy stores are scheduled between
     `/ around` the `sqrt` term evaluation differently (ref copies x/y/z after
     `fmul [esp+0x1c]`, ours copies x/z before it and y earlier), and the
     `push &sunDirVector; push 1` pair is placed before the x-squared term in
     ours vs after its `fmul` in ref; all operands, stack slots and x87 order
     are otherwise identical;
   - one load-order swap before `SetFloat(6, m_seaSpeed)`: ref loads the
     vtable (`mov eax,[edi]`) before the member (`mov ecx,[esi+0x6f14]`), ours
     reverses those two independent loads;
   - sky event argument setup: ref loads `skyFogFar`/`m_api`/vtable a couple of
     instructions later relative to the `fstp qword [esp]` stores; same
     registers and same arguments, only independent load placement differs.
   No missing statement, call, field or branch.
   Compiler-source audit (2026-12-26): `c2/sched/schedule_instructions.c`
   runs the list scheduler because `/Og` leaves global optimization enabled;
   `sched_compute_priorities.c` ranks tuples by height/successor/pipe flags and
   `sched_ready_insert.c` breaks equal-priority ties by tuple index
   (pre-schedule order). Isolated rebuilds of the same source with every
   dependency-respecting ordering of the three `m_sun.x/y/z` and three `workVector.*`
   assignments (90 orders), all normalization orders, sqrt operand/tree
   permutations, declaration hoisting, local sun scalars, explicit field copies,
   CVECTOR constructor/assignment forms, return-by-value `ColorToVec`, pointer/
   cast argument forms, sky local/alias/virtual-call forms, header `const`/
   `void`/return-type variants, `/G3`-`/G6`/`/GB`, and `#pragma optimize`
   letter toggles either leave the binary byte-identical to the 97.36 form or
   regress it; none changes only these three scheduler windows to the
   reference order. The ten-instruction difference is therefore a VC6
   scheduler tie-break (pre-schedule tuple order/priority), not missing code.
2. **`CINEMASUN::LoadWeatherIni` 100.00%** (closed by restoring the original
   source shape: a separate `headerIndex` for the first-line length, which
   shares the `+0x18` stack home with `currentKey` and restores the
   `hFile`/`currentKey` slot ordering; the positive
   `do { } while (ReadFile(...) == 1 && bytesRead == 1 && discardChar != '\n')`
   CRLF flush loop, which emits the reference `mov ecx,[bytesRead]` reload and
   reuse in `else if` and yields the exact `0x1120` body; and the local array
   reference `char (&tokenBuffer)[256] = tokenBufferStorage;`, which keeps
   VC6 C2's commutative operand-cost order so the NUL store encodes
   `[eax+esi]` rather than the swapped `[esi+eax]`). All 31 keyword rows, 30
   switch arms, 25x4 texture initializations, first-line/whitespace skips,
   value/discard loops, `lstrcmpiA`, `strtoul`/`strtod`/`strcat` calls and
   final `m_count = period+1` + `CloseHandle` now match the reference with
   zero residue.

## Gotchas / decisions for review

- **Custom `_DllMain@12` and function_count 17.** The reference module owns
  `0x10001050` (`mov ecx,[esp+reason]; cmp ecx,1; jnz; mov [0x100089c0],
  hinstDLL; ret 0Ch`) and imports no `DisableThreadLibraryCalls`; it is
  implemented as `DllMain` and marked `FUNCTION`, so reccmp reports
  `Implemented 17/17` while `ref_inventory` counts 16 module bodies (it
  classes `_DllMain@12` as library by the leading `_` rule). This matches the
  `DemoLogic` precedent; `--check-catalogue` reports no missing body and lists
  `_DllMain@12` + the 10 marked CRT bodies under review-only extras.
- **Folded Entity stub survivor.** Adding `DllMain` changed the PDB public
  surviving at the folded bodies: current markers/PDB names are
  `0x10001020` `?Realize@Entity@@UAEJKJ@Z`, `0x10001110`
  `?Init@Entity@@UAEHPAX@Z`, `0x10001120` `?Execute@Entity@@UAEJK@Z` and
  `0x10001130` `?ProcessMessage@Entity@@UAEJKKK@Z`. Both vtables stay 100%
  with these names.
- **Same-content duplicate strings.** The reference has two separate
  `"coordinator"` and two separate `"sky"` copies; named globals keep them
  distinct and all match `datacmp` by name. `weather.ini` path is the last
  module string at ref `0x10008218`.
- **Compiler flags** were selected against the reference; `/O2` alone did not
  reproduce the separate `CINEMASUN::~CINEMASUN` body (ICF folded destructor
  bodies) or the `.data` literal placement.
- **No changes to `plan.md`/`docs/INDEX.md`** (left for lead after review).

## Missing Cvtres500 resources restored (2026-12-18)

`sd1_source/CinemaSun/CinemaSun.rc` restores the reference dialog resource (type 5, ID 101, lang 1049, "Weather Settings"); `tools/recon/build.ps1` compiles `.rc` files with Windows SDK `rc.exe` and VC6 `cvtres.exe`. The accepted/analysis `.rsrc` section is byte-identical to the reference (1064 B), and the Rich `0x606c7` entry is present; Rich verdict is now **COMPILER-MATCH**.


- The sun/moon color and direction vectors use the original common `CVECTOR`
  (`COMMON_H/cvector.h`).

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `CINEMASUN.cpp`, `CINEMASUN.h`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (CinemaSun)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-08).
- Scanner: `python tools\recon\style_rules_scan.py --module CinemaSun --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=2 (r7 1, r2 1) -> after candidate=1 (r2 1); fixed 1, retained documented exception 1. Final global scan candidate 413; CinemaSun candidate 1.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 | 0 | 0 | - | - |
| 2 dummy/volatile | 1 | 1 | exception 1 | `CINEMASUN.cpp:281` `char discardChar` is the real one-byte `ReadFile` buffer in the line-discard loop (`:390-391`); section 7 `dummy_name` false positive |
| 3-6 | 0 | 0 | - | - |
| 7 byte-walking | 1 | 1 | fixed 1 | `CINEMASUN.cpp:114` `payload += 1` -> typed `++payload;` (reference `10001160.asm` `0x10001202 add edx, 4`) |
| 8 | 0 | 0 | - | - |

- Retained exceptions (documented in 8.64): `CINEMASUN.cpp:281` meaningful `discardChar` local.
- Original-engine bug references: none new (existing #106/#107 preserved); GOG patches: none.
- Cross-module checks: `CINEMASUN.h` unchanged and included only by CinemaSun sources; only CinemaSun rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x5fe6` bytes on both sides.
  - reccmp --nolib: 17/17 implemented, Accuracy/Progress 99.84% (baseline `CINEMASUN::Apply` 97.36 residue unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- #106: Bound first-line/header buffers, key and value token buffers, empty-value NUL handling, texture name appends; validate period/preset indices before indexing presets; clamp `m_count`; stopped unknown/indented lines from looping forever and handled missing weather.ini safely. Also guarded zero sun-direction length in SUN::Realize.
- #107: Check `api` and `GetService(...,2)` renderer for null before use; return 0 on failure.
- #439: Add CINEMASUN constructor initializing m_count=0 and reset m_count in Init before LoadWeatherIni so missing weather.ini leaves a deterministic count.
