# SUN - sun/moon/sky weather controller

Status: **IN PROGRESS** (2026-12-17). First pass done: **13/13** module bodies
implemented and matched (`Implemented == function_count`), `datacmp` 2 variables
/ 0 issues, `verexp` empty, both vtables 100%, module `.data`/`.rdata` blocks
match the reference, Rich **COMPILER-MATCH** (7/7 entries identical), and the
PE audit is clean (no strong structure-only start, `gap-unexplained: 0`).
Eight function rows and both vtables are exact 100%. The five open rows are
source-shape / register / stack-slot / scheduling residues listed below; every
reference call, branch, switch arm, field update and handler has a counterpart
in our source.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **88.56%**, Progress **88.56%**, Implemented **13 / 13** (`function_count` 13) |
| exact rows | **9 / 13** functions + **2 / 2** vtables at 100.00%; open: `f4` 49.30, `Realize` 60.55, `LoadWeatherIni` 85.59, `ProcessMessage` 55.86 |
| `reccmp-datacmp --all --verbose` | **2 variables, 0 issues** (`g_funderTime`, `g_defaultTexture`, both MATCH) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **2 tables, 100%** (`0x1000a0c0` SUN, `0x1000a0e4` Entity; IDA merged the two adjacent 9-slot tables into one 18-slot listing) |
| `build_debug_vc6.py` | `.text 0x8680 bytes on both sides` |
| `.text` | ref `0x8790`, accepted/analysis **`0x8680`** (-0x110) |
| `.rdata` | ref `0xab9`, accepted **`0xab9`** (equal), analysis `0xad9` (+0x20 debug directory) |
| `.data` | ref `0x24a0`, accepted/analysis **`0x24a0`** (equal) |
| `.reloc` | ref `0x8c6`, accepted/analysis **`0x8c6`** (equal) |
| toolchain | VS6 **SP3** (`0x0b/8447` module object, 1 TU) + RTM `VC98\LIB`, `/ML`, `/GX-`; flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` |
| Rich | **`COMPILER-MATCH`**: all 7 entries and counts identical (module object `0x0b/8447`, CRT objects `0x0a/8168` x69, `0x0b/8168` x3, etc.) |

## Inventory and catalogue

`ref_inventory`: 177 bodies, **13 module**, 164 library, **0 unknown**; export
`0x10001000` (`?CreateEntity@@YAPAVEntity@@XZ`, no arguments). One translation
unit (`0x0b/8447` x1). `--check-catalogue` reports 13 module bodies, no missing
body (review-only extras: 17 marked LIBRARY CRT bodies). `_strtoul` at
`0x10003a71` is the compiler/CRT `strtoul` wrapper classified module by
reachability; it is emitted by calling `strtoul` and matches 100%.

| ref address | size | body | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 93 | `CreateEntity` - `new 0x11BDC`, inlined SUN constructor | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001060 | 5 | folded ret 0C / return-0 stub (slot 5) | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001070 | 5 | folded ret 8 / return-0 stub (slots 4, 8) | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x10001080 | 32 | SUN/Entity scalar deleting destructor (ICF survivor) | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100010a0 | 8 | Entity `Init` (`mov eax,1; ret 4`, slot 1) | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x100010b0 | 5 | folded ret 4 / return-0 stub (slots 2, 3, 6, 7) | `?LoadState@Entity@@UAEKK@Z` (row displays `Entity::ProcessMessage`) | 100 |
| 0x100010c0 | 275 | `SUN::Init` | `?Init@SUN@@UAEKPAX@Z` | 100 |
| 0x100011e0 | 3349 | `SUN::f4` - coordinator/sky/l_flare events, sun/moon quads, debug day string | `?f4@SUN@@UAEKKK@Z` | 49.30 |
| 0x10001f00 | 183 | `SUN::Realize` - funder timer/event, time-of-day advance | `?Realize@SUN@@UAEKK@Z` | 60.55 |
| 0x10001fc0 | 4523 | `SUN::LoadWeatherIni` - 64x4 textures, 31-key table, ini parse | `?LoadWeatherIni@SUN@@QAEXXZ` | 85.59 |
| 0x100031f0 | 267 | `SUN::UpdateWeather` - `sea_sector` check, coordinator flags 11 | `?UpdateWeather@SUN@@QAEXXZ` | 100 |
| 0x10003300 | 768 | `SUN::ProcessMessage` - types 13/14 time/speed/flags | `?ProcessMessage@SUN@@UAEKPAUMESSAGE@@@Z` | 55.86 |
| 0x10003a71 | 23 | CRT `strtoul` wrapper (`_strtoxl(...,1)`) | `_strtoul` | 100 |

The scalar deleting destructor body is ICF-folded with `Entity`'s; our PDB
currently keeps `??_GEntity@@UAEPAXI@Z` (and `??_EEntity@@UAEPAXI@Z`) at
`0x100010a0`, while the reference's folded body is at `0x10001080`. The
catalogue uses the PDB survivor name `??_GEntity`; if link/source order changes,
re-check the survivor before trusting the row and the vtable markers.

Two vtables (both 100%):

- `0x1000a0c0` **SUN** (9 slots: scalar dtor, Init, folded Execute, Realize,
  f4, folded f5, ProcessMessage, folded LoadState, folded CreateState).
- `0x1000a0e4` **Entity** (9 slots, contiguous with the SUN table).

## Object layout (0x11BDC)

`SUN : public Entity`; `Entity` contributes the vptr at `+0x000`.

Fixed fields:
`+0x004..+0x083` base/padding (`m_0C=1` in Init), `+0x084 m_presetIndex`
(initial 11, overwritten from the first ini line), `+0x088 m_dayFlag`,
`+0x08C` unused, `+0x090 m_count`, `+0x094 m_lastDay`, `+0x098 m_presets[64]`
(each 0x46C), `+0x11B98 m_angle` (pi/4 default), `+0x11B9C m_time` (hours,
negative), `+0x11BA0 m_speed`, `+0x11BA4 m_flags` (default `0xFFFFFFFF`),
`+0x11BA8 m_textureSun`, `+0x11BAC m_textureMoon`, `+0x11BB0 m_api`,
`+0x11BB4 m_renderer` (context 2), `+0x11BB8 m_soundService` (context 3),
`+0x11BBC m_coordinator`, `+0x11BC0 m_counter`, `+0x11BC4/0x11BC8` padding,
`+0x11BCC unk_11BCC` (`-5e-7`), `+0x11BD0 m_sunSize`, `+0x11BD4 m_moonSize`,
`+0x11BD8 m_fade` (10.0 after a time message, cleared by f4).

One preset is 0x46C bytes: `m_angle` +0x00, `m_fogColor` +0x04, `m_fogMax`
+0x08, `m_fogDensity` +0x0C, `m_ambient` +0x10, `m_ambientSpectrum` +0x14,
`unk_18` +0x18, `m_directSpectrum` +0x1C, `m_specular` +0x20, `m_contrast`
+0x24, `m_skySpeed` +0x28, `m_skyFogNear` +0x2C, `m_skyFogFar` +0x30,
`m_skyColor` +0x34, `m_skyTile` +0x38, `m_skySpecular` +0x3C,
`m_skyBrightArea` +0x40, `m_seaSpeed` +0x44, `m_seaAmplitude` +0x48,
`m_seaFrequency` +0x4C, `m_waterTransparency` +0x50, `m_seaTile` +0x54,
`m_sunSize` +0x58, `m_moonSize` +0x5C, `m_moonAngle` +0x60, `m_flags` +0x64,
four 256-byte texture name buffers at +0x68/+0x168/+0x268/+0x368, and
`m_windSpeed` at +0x468 (case 0 sets it to 1.0; case 30 parses it).

The constructor inlined into `CreateEntity` initialises `m_presetIndex=11`,
`m_dayFlag=0`, `m_count=0`, `m_lastDay=1`, `m_speed=0`, `m_flags=-1` and
`memset`s the 64 presets to zero.

## Behaviour

- **Init** (`0x100010c0`, exact): stores api; returns 0 if null; resolves
  `m_renderer = v59(v50(2))` and `m_soundService = v59(v50(3))` returning 0 if
  either is null; clears `m_coordinator`; `v42("coordinator","coordinator")`
  then `v40` if the signed handle is >=0; sets `m_0C=1`, `m_angle=0.78539819`,
  `m_time=0`, `unk_11BCC=-5e-7`, `m_fade=10.0`; calls `LoadWeatherIni`; sets
  `m_time = -m_presets[m_presetIndex].m_angle` and `m_counter=0`; returns 1.
- **f4** (`0x100011e0`, open): uses `cur = m_presets[m_presetIndex]`; builds
  ambient/direct colour vectors from the two spectrum dwords; sets `m_dayFlag`
  from bit 1 of the preset flags; computes the sun direction from
  `((flags&1)*moonAngle - time + 12)*pi/12`, `m_angle` and `contrast`,
  clamping negative Y to 0 and normalising twice; when `|m_fade| > 0.03125`:
  if coordinator exists, pushes ambient/fog/spectrum/specular/sea/sky fields
  according to the **object's** `m_flags` (bits 0..0x800), updates the
  incrementing `m_counter`, sets int 1, ints 4/5/6 and float 0 (wind jitter
  `(rand()*6.1037022e-6 + 0.9)*windSpeed`); sends sky event `0x0E` to
  `v42("sky",0)&0xFFFF` with format `"ffllllffff"` and tile/speed/near-alpha/
  sky-specular/far-alpha/sky-colour/dir xyz/bright-area; resolves texture
  handles `v06` for sun/moon; writes `v06(textureSky)` to sky `+0x10` and calls
  sea slot `+0x30` with `v06(textureSea)`; clears `m_fade`. Then calls
  `v75(v73(b))`; sets `m_sunSize`; sends l_flare event `0x0E` with format
  `"lfff"` and direction*99999; render states 19=10, 20=2, 27=1; draws two
  sun triangles through renderer `v10(m_textureSun, &face, 0)` when
  grey-shaded colour `128 - (int)(cos(light)*sin(angle)*-25499744/sunSize)` is
  non-zero; repeats for the moon (`m_moonSize`, its own phase/size/colour) and
  restores states 19=2, 20=1, 27=0; formats `"day:%lu, time:%f"` into a local
  256-byte buffer; returns 1.
- **Realize** (`0x10001f00`, open): if coordinator exists, its `GetInt(11)` is
  odd and `GetTickCount() > g_funderTime`, computes
  `delay = (dword)(15000*rand())/0x7FFF`, stores
  `g_funderTime = delay + GetTickCount() + 10000` and calls
  `m_soundService->v01("funder",0,0)`. Always advances
  `m_time -= delta * m_speed * 0.001f * 0.00027777778f` and returns 1.
- **LoadWeatherIni** (`0x10001fc0`, open): fills all 64x4 texture buffers from
  the empty default; builds the 31x36 local key table; opens
  `RESOURCE\weather.ini`; reads the first CRLF line, replaces the CR with NUL
  and stores `atoi` into `m_presetIndex`; reads keyword/value pairs character
  by character with `ReadFile`/`SetFilePointer`, case-insensitive
  `lstrcmpiA`, flush-to-newline/terminate handling; runs all 31 cases 0..30
  (`angle` = `atoi*24 + atof`, packed RGB colours via three `strtoul` calls,
  floats via `strtod`, textures via `strcat`, `wind_speed` at +0x468); sets
  `m_count = period + 1` and closes the file. Unknown keys skip to the next
  key without consuming the value, as in the reference.
- **UpdateWeather** (`0x100031f0`, exact): if the signed return of
  `v42("sea_sector",0)` is > 0 and coordinator exists, reads coordinator
  `GetInt(11)`; when `preset.m_seaAmplitude > 0.0006f` clears bit 1, then if
  `!(rand()&1) && amplitude < 0.001f` clears bits 0/3; otherwise sets bit 0
  and sets bit 3 unless `(rand()&7)==0 && amplitude < 0.001f`; when amplitude
  <= 0.0006f sets `(flags & ~9) | 2`; all paths end in a single
  `SetInt(11, flags)`. The source keeps a single final `SetInt` call after
  the `if`/`else` chain; VC6 tail-duplicates it per branch and shrink-wraps
  `push edi` past the two guard checks (replacing the old per-branch
  `return` shape restored the exact 267-byte body).
- **ProcessMessage** (`0x10003300`, open): null returns 0. Copies the 4-dword
  header and switches on type 14 / 13:
  - type 14: sets `m_fade=10`, `m_time=-payload.time`,
    `m_speed=payload.speed`, `m_flags=payload.flags`; gets `v60(-1)`; if
    non-null calls event slot `0xB8` with `(0xBC5,5,0,0)` and takes the
    returned pointer (else falls back to the message pointer); if the pointer
    is non-null overrides `m_time = -(wordE8*0.016666668f + wordEC)`; computes
    `m_lastDay = ceil(lastPreset.angle*0.041666668f)`, normalises `m_time`
    into range with a `new == old` guard, scans presets for
    `preset[i].angle <= -m_time < preset[i+1].angle` (last preset if none),
    stores `m_presetIndex`, calls `UpdateWeather()` and returns 1.
  - type 13: same state stores and day normalisation (without the equality
    guard), same preset scan and `m_presetIndex` store, but **does not** call
    `UpdateWeather()` (the reference type-13 branch returns directly).
  - other types return 1.
- **f5 / f4 / Execute / LoadState / CreateState**: folded Entity base stubs
  (return 0 with ret 0C / ret 8 / ret 4).
- **`_strtoul`**: `push 1; push end; push str; push base; call _strtoxl; ret`
  wrapper emitted from `strtoul`.

## Data annotations and section match

Module string literals are used directly in code (the reference keeps them in
`.data`, not `.rdata`); all 43 occurrences are annotated with `STRING` markers
at their reference addresses, including the 31 ini keyword strings and the two
duplicate `"coordinator"` / `"sky"` copies. BSS data `g_funderTime`
(`0x1000bef8`) and `g_defaultTexture` (`0x1000befc`) are annotated GLOBAL and
compare MATCH.

- Module `.data` block `0x1000b030..0x1000b24e` (coordinator .. weather.ini ..
  sea_sector .. wind_speed) is **byte-identical** to the reference and in the
  same order.
- Module `.rdata` constant block `0x1000a108..0x1000a177` (float/double
  constants) is **byte-identical** to the reference.
- Full `.data` size `0x24a0` equal, `.rdata` accepted `0xab9` equal (analysis
  `0xad9` has the +0x20 debug directory), `.reloc` `0x8c6` equal.

## Toolchain and flags

`toolchain_fingerprint --target SUN`: reference 7 Rich entries, module object
`0x0b/8447` x1; our build with VS6 SP3 + RTM `VC98\LIB`, `/ML`, `/GX-`, one TU
and flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` gives **COMPILER-MATCH** with
no ref-only or ours-only entries. Those flags were added to the `SUN` row of
`tools/recon/targets.json`.

## Residues (no missing call, branch, arm or handler)

1. **`SUN::f4` 49.30** (ref 0x1f00-0x11e0 = 0xd20 bytes incl. padding / IDA
   3349 B; ours `0x11e0..0x1df0` = 0xc10 = 3088 B; normalized harness 902 ref
   instructions vs ours 822). All 54 call sites and all 11 virtual-dispatch
   offsets/counts match exactly (8x+0x30, 3x+0x40, 7x+0x38, 4x+0xa8, 2x+0xb8,
   4x+0x18, 2x+0xa0, 1x+0x124, 1x+0x12c, 6x+0x6c, 4x+0x28). The frame is now
   `0x1b4` like the reference and the aggregate slots match: `dir` at `0x38`,
   `face` at `0x48`, `colorAmbient` at `0xa8`, `colorDirect` at `0xb4`
   (`ColorToVec` returns `CVECTOR` by value so the reference's temp-copy
   sequence is reproduced; direct `dir` component assignments and their order
   give the reference density packing). Missing reference instructions are:
   - three no-op `(int)(float)` round-trips used by the reference to rebuild
     `m_fogColor` byte-by-byte before `SetInt(2, fogColor)` (3 `__ftol` calls,
     ~20 instructions). We use the equivalent `cur->m_fogColor & 0xFFFFFF`;
     the pack is already a 24-bit RGB value so the result is identical on every
     channel; a literal cast chain is forbidden by the style guide.
   - dead reads of the **next** preset (`next = (idx == m_count-1) ? 0 : idx+1`;
     `next->m_fogColor` and `next->m_skyColor` are loaded and immediately
     overwritten/never used in the reference). Keeping them would require
     unused dummy locals, forbidden by the style guide (precedent:
     `WSPOPUP::Init` dead RECT local in `notes/wspopup.md`).
   - The rest is scalar stack-slot assignment and FPU-stack scheduling /
     source-spelling: the reference keeps its scalar temps in a different
     density order (`moonAngle`/`sinAngle`/`cosAngle`/`phaseCos`/`specular`/
     `fogDensity`/`fogColor` vs our slots), and its `fld`/`faddp`/`fxch`
     schedule in the direction normalisation and sun/moon vertex blocks differs
     from our named intermediates. Every arithmetic step, edge/clamp, render
     state, event argument order, texture lookup, face vertex/uv/colour update
     and the final `sprintf` is present and verified against the reference
     pseudocode/assembly.
2. **`SUN::Realize` 60.55** (same size 0xc0 on both sides, 54 vs 55
   instructions). The entire body matches modulo callee-saved register roles:
   reference keeps `this` in `edi` and the timer delay in `esi`; our build
   keeps `this` in `esi` and the delay in `edi` (the compiler swapped the two
   equivalent registers, affecting every `[reg+off]` operand and the
   shrink-wrapped `push/pop`). Our unsigned-division magic `0x20005`, two
   `fmul` constants (`0.001f`, `0.00027777778f`), `GetTickCount` ordering,
   timer global store and service call are all identical. This is a pure
   register-allocation tie-break (the same source compiled with this VC6
   backend cannot be steered to `edi` by declaration order, local order or
   nested-if spelling; tried variants all produced `esi`).
3. **`SUN::LoadWeatherIni` 85.59** (our function incl. jump table
   `0x10001eb0..0x10003110`; ref `0x10001fc0..0x100031f0`; code mnemonics now
   agree at 0.9688 ratio). All 31 keyword rows, all 31 cases 0..30, all 64x4
   texture initialisations, the first-line parse, whitespace/value/flush loops,
   CRLF terminating writes, all RGB `strtoul` parsing (through the shared
   `static inline ParseWeatherColor` helper), all `strtod` calls and
   `CloseHandle` are present and functionally identical to the reference.
   Source-shape fixes that recovered the alignment:
   - the trailing flush loop is written with explicit
     `ReadFile(...) != 1` / `bytesRead != 1 || trailingChar == '\n'` break
     checks (`while (1)`), matching the reference's `cmp eax,1` and restoring
     the `hFile`/`trailingChar` stack-slot order;
   - `lineCursor = inputBuffer - 1` is hoisted to the top of the outer parse
     loop, which makes the compiler keep the cursor in memory and lets key
     length/index use registers again; the NUL write still goes through
     `inputBuffer[keyLength - 1]`.
   Remaining differences (no missing call, branch, switch arm or handler):
   - stack layout: our frame `0x59c`, key table at `0x30`, indexBuffer at
     `0x48c`, inputBuffer at `0x4ac`, `endPtr`/`bytesRead`/`keyIndex` and
     `keyNames` match. The last three scalar slots are still rotated:
     reference has `hFile` at `0x1c`, `trailingChar` at `0x23` (slot `0x20`),
     `pLine` at `0x24`; ours has the temporary `inputBuffer-1` base at
     `0x1c`, `hFile` at `0x20`, `trailingChar` at `0x27` (slot `0x24`).
     That is a stack-slot density/interference ordering difference from C2.
   - key read loop: the reference keeps `keyLength` in `esi`, `hFile` in
     `edi` and addresses `inputBuffer` as `[esp+esi+0x4ac]`; ours keeps the
     same loop control but strength-reduces the address to an `edi` induction
     pointer and reloads `hFile` into `ecx` each iteration.
   - key lookup loop: the reference has one shared compare block with
     `keyIndex` in `esi` and the `keyNames` pointer in `edi`; ours peels the
     first compare and uses `edi`/`esi` for index/pointer with stores after
     the increment. Same CFG shape but register/loop-rotation tie-break.
   - value loop: the reference reloads `pLine` into `esi` per iteration and
     keeps `bytesRead` in `ecx`; ours reloads the `inputBuffer-1` base into
     `eax`/`ecx` and compares the `bytesRead` slot. The `lineIndex` is in
     `edi` on both sides and the flush loop now matches.
   - the colour cases are inlined through `ParseWeatherColor`; our compiler
     produces the two shared tails as B (case 2/13/15) and A (case 6/8),
     whereas the reference has A after case 2 (cases 2/6/8) and B after
     case 15 (cases 13/15). Same instruction content, different tail-merge
     layout; avoiding `goto` spaghetti is per the style guide.
4. **`SUN::ProcessMessage` 55.86** (ours `0x10003220..0x10003500` = 0x2e0 =
   736 B; ref 0x300 = 768 B; normalized harness 226 ref instructions vs ours
   218). All calls/branches match: `v60(-1)` + event slot `0xB8` on the
   type-14 path, two `ceil` and two `__ftol` calls and the two `UpdateWeather`
   call sites in type 14; type 13 returns without `UpdateWeather` (matches
   reference). The payload is now read through `SUN_MESSAGE_FIELD`
   (`message->reserved` union view): `fields++` reproduces the reference's
   `add eax,0x10; add eax,4` pointer materialisation, and the type-14
   `source` if/else matches the reference's `cmp eax,edi; je fallback; call
   ...; jmp; fallback: mov eax,[arg]` shape. Remaining differences are
   register allocation / schedule: the reference keeps the message parameter
   in `eax` and uses `edi` as constant zero; ours keeps message in `edi`, so
   the prologue pushes/stores differ and many operands swap between `eax`,
   `ecx` and `edx`; the head copy uses `edx` vs the reference's temporary
   `ebx` push/pop. The day-length normalisation loop (type 14 with equality
   guard, type 13 without), preset scans and pointer bias are present. The
   8-instruction shortfall is register moves / pointer materialisation, not
   missing logic.

## Missed-method audit

- `blindspots --module SUN`: 177 reference procedures, 30 annotated at start,
  0 interior-only, 0 documented-unannotated, 147 blind CRT procedures (22693 B),
  `gap-unexplained: 0` (0 non-padding bytes), Ghidra 157 same-start / 0
  Ghidra-only, 20 IDA-only.
- `structure_audit --module SUN`: 748 starts, 173 IDA starts reached, 171
  confirmed, 4 outside-IDA starts (**0 strong**: `0x1000316c`, `0x100031e4`,
  `0x10004a6c`, `0x10007db9`; the first two are the 31-entry switch jump table
  at `0x1000316c` and the switch table entry at `0x100031e4`, i.e. data), 35
  unexplained spans. Span classes over the whole image: padding 2266 B/20,
  data 30 B/2, code 27 B/1 (`0x100095b5` `__seh_longjmp_unwind@4` in the CRT
  range, outside the module range), unclassified 49 B/12 (all but one are in
  the CRT range >= `0x10006e37`). The single unclassified byte inside the
  module range is `0x100031d3`, size 1: the high byte (`0x10`) of entry 25
  (`0x10002fca` at `0x100031d0`) of the LoadWeatherIni switch jump table
  (`0x1000316c..0x100031e7`, data, not code). No module body is missed; all 13
  module starts are catalogued.
- `ref_inventory --check-catalogue reccmp/annotations/SUN.cpp`: 13 module
  bodies, no missing body; review-only extras are 17 LIBRARY CRT markers.

## Gotchas / review notes

- **`ProcessMessage` type 13 must not call `UpdateWeather`.** The reference
  type-14 branch contains both `UpdateWeather` call sites (found and
  not-found); the type-13 branch stores `m_presetIndex` and returns 1 without
  calling it. Our source mirrors this; a quick source diff previously showed
  one merged call when type 13 also called it.
- **`f4` uses the object's `m_flags` (set by ProcessMessage, default -1) for
  the coordinator update bits, and the current preset's `m_flags` for
  `m_dayFlag` and the sun phase toggle.** Both are implemented separately.
- **ICF survivor name.** The scalar deleting destructor is currently
  `??_GEntity@@UAEPAXI@Z` at `0x100010a0` (and `??_GSUN`/`??_EEntity` aliases
  may move with link order). The catalogue uses `??_GEntity`; vtables are
  100%. Re-check this if the TU/order changes.
- **No changes to `plan.md` / `docs/INDEX.md`** (left for the lead after
  review). Unrelated worktree files were not touched or staged.

- The sun/moon color and direction vectors use the original common `CVECTOR`
  (`COMMON_H/cvector.h`).
