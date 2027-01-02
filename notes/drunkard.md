# drunkard - tavern drunkard entity (first pass)

Status: **IN PROGRESS**. First pass complete: **28/28**
catalogued module bodies implemented and matched
(`Implemented == function_count`); `datacmp` **0 variables / 0 issues**;
`verexp` empty; all five vtables **100%**; PE structural audit clean in the
module range. 27 function rows are exact 100.00% (including
`DRUNKARD::ProcessMessage` and `DRUNKARD::Execute`); one row remains a
compiler register/scheduling/stack-colour residue with every reference
operation, call, branch and store present: `DRUNKARD::LoadAnimSet` **95.61**.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.84%**, Progress **99.84%**, Implemented **28 / 28** (`function_count` 28) |
| exact function rows | **27 / 28** at 100.00%; one open row listed below |
| `reccmp-datacmp --all --verbose` | **0 variables, 0 issues**; 25 `STRING` markers cover the module literals (`c_load.cpp` is include-only after string-constant inlining) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%** (`0x100090c0` `GAME_ENTITY`, `0x100090ec` `Entity`, `0x10009110` `DRUNKARD`, `0x1000913c` `DRUNKARD_MIDDLE`, `0x10009168` `DRUNKARD_IDF`) |
| `build_debug_vc6.py` | `.text 0x7d3c bytes on both sides` |
| `.text` | ref **0x7d1c**, accepted/analysis **0x7d3c** (+0x20) |
| `.rdata` | ref **0xa21**, accepted **0xa31** (+0x10), analysis **0xa51** (+0x20 debug directory) |
| `.data` | ref **0x2418**, accepted/analysis **0x2338** (-0xe0); the 25 STRING-annotated literals match; difference is CRT/library closure data (see below) |
| `.reloc` | ref **0x8a0**, accepted/analysis **0x82e** (-0x72) |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472, `CL` 12.00.8168, `LINK` 6.00.8447) + RTM `VC98\LIB`, `/ML`; 4 module TUs (`0x0b/8447` x4); Rich verdict **LIB-DIFF** (ref-only `0x0c1c7b` x1, count diffs `0x10000` 48/47, `0xa1fe8` 68/65, `0xe1c83` 15/14) |
| target flags | `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Gy","/Ow"]` added to the default `/O2` base in `tools/recon/targets.json` |
| structure audit | module range `0x10001000..0x100029bf` (through `FindField` 0x10002950+0x68, before first library body `??3` at 0x100029c0): **no spans at all**; earliest span class/audit evidence is CRT at `0x10002b7c+`. `blindspots`: `gap-unexplained: 2 (0 with non-padding bytes)`, 2 outside-IDA starts **0 strong** (`0x10003a15`, `0x10007200`, both CRT), Ghidra 155 same-start / 0 Ghidra-only, 178 IDA starts reached/confirmed, 755 starts; span classes whole image padding 852 B / 22, data 71 B / 3, code 27 B / 1, unclassified 109 B / 12, all CRT |
| marker audit | 41 code markers, 41 on proc start, 0 not-start; 183 proc starts, 41 marked; 0 data-side markers in wrong section |

## Inventory and catalogue

`ref_inventory.py`: **183** bodies, **28 module**, **155 library**, **0
unknown**; export `0x10001150` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). Module
code prefix is `0x10001000..0x100029b7`; the first library body is `??3` at
`0x100029c0` (the module-local `_srand` wrapper sits at `0x10002a29` between
library helpers).

The catalogue marks all 28 module bodies (27 functions + `_srand`) with
`FUNCTION`/`SYMBOL` markers, 13 used CRT/library bodies with `LIBRARY`
markers (`??3`, `__fpmath`, `__cfltcvt_init`, `??2`, `_rand`, `_sprintf`,
`_sscanf`, `_free`, `_malloc`, `__CRT_INIT@12`, `_DllMainCRTStartup@12`,
`_DllMain@12`, `__strcmpi`), **0 `GLOBAL`** markers, **25 `STRING`** markers
and 5 `VTABLE` markers. `ref_inventory.py --check-catalogue
reccmp/annotations/drunkard.cpp` reports **28 module bodies, no missing module
body**.

Folded/ICF names used in the catalogue are the PDB survivors:
`?Init@Entity@@UAEHPAX@Z` (0x10001050), `?ProcessMessage@Entity@@UAEJPAE@Z`
(0x10001060), `?Realize@Entity@@UAEJKJ@Z` (0x10001070),
`?ProcessMessage@Entity@@UAEJKKK@Z` (0x10001080), `??_GEntity@@UAEPAXI@Z`
(0x10001090), base 0x100010c0 `?Execute@GAME_ENTITY@@UAEJK@Z` (folded base
`ProcessMessage`/`Execute`), `??_EDRUNKARD@@UAEPAXI@Z` (0x10001190),
`??_GDRUNKARD_IDF@@UAEPAXI@Z` (0x10002480).

| ref address | size | body | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 69 | `GAME_ENTITY` ctor: vptr, zero `m_matrix`/`m_104`/`m_values`, `m_18=1`, `m_handle0=-1` | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | 8 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001060 | 5 | folded Entity `ProcessMessage(unsigned char *)` | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x10001070 | 5 | folded Entity `Realize` | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001080 | 5 | folded Entity `ProcessMessage(dword, dword, dword)` | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001090 | 32 | shared Entity/base scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100010b0 | 15 | `GAME_ENTITY::Init`: `m_flags=0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | 5 | folded base `ProcessMessage`/`Execute` (`ret 4`, 0) | `?Execute@GAME_ENTITY@@UAEJK@Z` | 100 |
| 0x100010d0 | 68 | `GAME_ENTITY::SetAllValues`: six dwords into `m_values.u[0..5]` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001120 | 23 | `GAME_ENTITY::SetValue`: `m_values.f[index]=value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001140 | 8 | `GAME_ENTITY::Realize`: `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | 58 | `CreateEntity`: `new DRUNKARD` (`0x2333C`), inlined ctor stores | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001190 | 49 | `DRUNKARD` scalar deleting destructor (destroys file member/fields, deletes if flag) | `??_EDRUNKARD@@UAEPAXI@Z` | 100 |
| 0x100011d0 | 280 | `DRUNKARD::Init`: VAPI contexts 2/3, screen size, flags 0x1B, queue clear, `srand(GetTickCount())` | `?Init@DRUNKARD@@UAEHPAX@Z` | 100 |
| 0x100012f0 | 1005 | `DRUNKARD::ProcessMessage`: type `0x7E9` model load/anim service/4 frame arrays; `0x2380/0x238C`/`0x2381/0x2397` mode | `?ProcessMessage@DRUNKARD@@UAEJPAE@Z` | 100 |
| 0x100016e0 | 5 | 3-dword `ProcessMessage` overload (`ret 0C`, 0) | `?ProcessMessage@DRUNKARD@@UAEJKKK@Z` | 100 |
| 0x100016f0 | 1201 | `DRUNKARD::Execute`: 32 ms accumulator, 15-slot animation queue, weighted random choice, frame advance, btl1/btl2/mug1/mug2 visibility flags, service `v23` | `?Execute@DRUNKARD@@UAEJK@Z` | 100 |
| 0x10001bb0 | 8 | `DRUNKARD::f2` (`mov eax,1; ret 4`) | `?f2@DRUNKARD@@UAEKK@Z` | 100 |
| 0x10001bc0 | 2160 | `DRUNKARD::LoadAnimSet`: strip path, open anim_types.idf, find character, open anim IDF, parse name/start/end/class into 35 anims | `?LoadAnimSet@DRUNKARD@@QAEXPBD@Z` | 95.61 |
| 0x10002430 | 67 | `DRUNKARD_IDF` ctor | `??0DRUNKARD_IDF@@QAE@XZ` | 100 |
| 0x10002480 | 121 | `DRUNKARD_IDF` scalar deleting destructor | `??_GDRUNKARD_IDF@@UAEPAXI@Z` | 100 |
| 0x10002500 | 100 | `DRUNKARD_IDF::~DRUNKARD_IDF` (close/free/reset; out-of-line for C dtor call) | `??1DRUNKARD_IDF@@UAE@XZ` | 100 |
| 0x10002570 | 198 | `DRUNKARD_IDF::Open`: CreateFile, read 12-byte header, LoadIndex, copy filename, reset cache | `?Open@DRUNKARD_IDF@@UAEHPBD@Z` | 100 |
| 0x10002640 | 94 | `DRUNKARD_IDF::Close`: close/free/reset | `?Close@DRUNKARD_IDF@@QAEXXZ` | 100 |
| 0x100026a0 | 208 | `DRUNKARD_IDF::LoadIndex`: allocate offset/size arrays, scan record offsets | `?LoadIndex@DRUNKARD_IDF@@QAEHXZ` | 100 |
| 0x10002770 | 466 | `DRUNKARD_IDF::LoadRecord`: cache lookup, read field count/fields, store cache entry | `?LoadRecord@DRUNKARD_IDF@@QAEHH@Z` | 100 |
| 0x10002950 | 104 | `DRUNKARD_IDF::FindField`: bounds check, load record, case-insensitive field name scan | `?FindField@DRUNKARD_IDF@@QAEPBDHPBD@Z` | 100 |
| 0x10002a29 | 10 | module-local `_srand` wrapper | `_srand` | 100 |
| 0x100090c0 | - | vtable `GAME_ENTITY` | VTABLE | 100 |
| 0x100090ec | - | vtable `Entity` | VTABLE | 100 |
| 0x10009110 | - | vtable `DRUNKARD` | VTABLE | 100 |
| 0x1000913c | - | vtable `DRUNKARD_MIDDLE` | VTABLE | 100 |
| 0x10009168 | - | vtable `DRUNKARD_IDF` | VTABLE | 100 |

Four TUs: `a_base.cpp` (`GAME_ENTITY` ctor and methods; shared Entity
inline stubs via `entity.h` COMDAT), `b_drunkard.cpp` (`CreateEntity`,
`DRUNKARD::Init/f2/Execute/ProcessMessage` overloads and `LoadAnimSet`),
`c_load.cpp` (include-only TU after string-constant inlining), `d_file.cpp`
(`DRUNKARD_IDF` methods). Header `drunkard.h`
defines the complete 0x2333C object layout.

## Object layout and data facts

- `GAME_ENTITY` is `0x158` bytes (Entity 9-slot vtable + shared base
  prefix: matrix at +0x84, scratch dwords at +0x104, values union at
  +0x140). `DRUNKARD_MIDDLE` adds `0x14` bytes so the IDF file member starts
  at **+0x16C**.
- `DRUNKARD_IDF` is a **member** of `DRUNKARD` at +0x16C (size `0x222C8`,
  ending at +0x22434), not a second base: this reproduces the single
  `DRUNKARD` vtable and the external `DRUNKARD_IDF` vtable layout without a
  secondary vtable, and matches `CreateEntity`'s construction order. The
  constructor/Open/CreateFile string data lives in the member's
  `m_filename[MAX_PATH]` at +0x221AC and the member's record cache.
- `DRUNKARD` fields follow +0x22434: VAPI/service pointers, accumulator,
  model/anim handles, target, `m_currentFrame` pointer at **+0x2318C**
  (typed `DRUNKARD_FRAME *`, stored once per frame from `v21` and reused
  uniformly by the btl1/btl2/mug1/mug2 array stores), btl/mug frame pointer
  arrays and counts, 35 animation entries (`DRUNKARD_ANIM`, 76 B each at
  +0x224EC), total weight at +0x230CC, 17-dword queue at +0x230D0 (indices
  0..14 used), scalar state, model name/path and `m_animFile[0x100]` ending
  at +0x2333C.
- `DRUNKARD::ProcessMessage` parses the type `0x7E9` payload through a typed
  `DRUNKARD_MESSAGE_CURSOR` union over `message->reserved`: the word view
  reads the leading length and the sequential tail dwords, the byte view
  skips the variable-length model name; these are typed byte/word cursor
  steps (no `char *` cast or raw pointer arithmetic). The four frame tags are
  `strcmp(m_modelName, "btl1"/"btl2"/"mug1"/"mug2")` against compiler string
  literals; VC6 converts each literal-length `strcmp` to the reference inline
  fixed-length `repe cmpsb` and places the eight `b_drunkard` literals in the
  exact reference `.data` order.
- `DRUNKARD` has an explicit inline `virtual ~DRUNKARD() {}` so its scalar
  deleting destructor stores the `DRUNKARD` vtable (matches reference); the
  file destructor is out-of-line in `d_file.cpp`, so the `DRUNKARD` dtor calls
  `??1DRUNKARD_IDF` (matches reference).
- Reference string literals match byte-for-byte, including the original typo
  `"error load druncard prior"` at `0x1000a208` and the duplicate `"name"`
  entries at `0x1000a188/0x1000a1b8/0x1000a1c0/0x1000a1d0`.
- **Module `.data` layout matches the reference order.** The module literal
  pool (`"RESOURCE\\WORLDS\\%s"`, `"model"`, the four frame tags, `"error"`,
  `"max_prior=0"`, the `LoadAnimSet` name literals and the former c_load
  string arrays) is preserved in reference order and annotated with 25
  `STRING` markers; `c_load.cpp` is now an include-only TU (`#include
  "drunkard.h"`, 22 bytes) after the string constants were inlined to
  annotations. `LoadAnimSet` lives in `b_drunkard.cpp`; `datacmp` reports 0
  variables / 0 issues with 0 `GLOBAL` markers.
- **`.data` size difference is CRT/library closure data, not module data.**
  Reference `.data` is `0x2418`, ours `0x2338` (-0xe0). Beyond the 4-byte
  `0x00000001` prefix at `0x1000a030`, reference `.data` contains CRT data
  from its library closure that is absent from our accepted DLL: a 12-entry
  month-pointer table at `0x1000a22c..0x1000a25b`, month name strings
  `January`..`December` at `0x1000a25c..0x1000a2c7`, and the date format
  string `"%s %d, %d, %d.%d"` at `0x1000a2c8`; byte searches for `January`,
  `December` and the format string succeed only in `ref/MODULES/drunkard.dll`.
  This corresponds to the Rich `LIB-DIFF` (ref-only LNK 5.12 entry
  `0x0c1c7b`) and the different CRT closure; our module data block itself
  matches exactly.
- `.text` is `0x7d3c` vs reference `0x7d1c` (+0x20). Our PDB places
  `Execute`/`f2` before the pointer `ProcessMessage` compared with the
  reference layout; all 28 module bodies and all calls are present, and
  `build_debug_vc6.py` confirms accepted/analysis `.text` parity.

## Flag and source experiments

- Toolchain fingerprint: reference module objects are `0x0b/8447` (SP3 back
  end); CRT objects are `0x0a/8168` / `0x0b/8168` from RTM `VC98\LIB`.
  Four module TUs compile with `/ML`; verdict `LIB-DIFF` only leaves the
  LNK 5.12 reference library Rich entry `0x0c1c7b` and library count deltas
  (expected for a DLL linked with the local VC6 library set).
- Target flags `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Gy","/Ow"]`
  were selected against the reference: default `/O2` did not reproduce the
  literal `strcmp`/`memcmp` `repe cmpsb` form; `/Ob2` made `DRUNKARD_IDF`'s
  scalar deleting destructor exact 100%; `/Ow` improved register/scheduling
  rows (`Init`, `ProcessMessage`, `Execute`).
- Review rework experiments:
  - Replacing the type `0x7E9` `(dword *)((char *)payload + len)` walk with
    the typed `DRUNKARD_MESSAGE_CURSOR` union (`words`/`bytes` views) plus
    sequential word reads preserved the reference cursor/frame layout
    (frame `0x14` and instruction structure); an intermediate tail-struct
    variant compiled to a larger frame and scored only 41.75 on
    `ProcessMessage` and was removed in favor of the typed cursor.
  - Making `+0x2318C` a real `DRUNKARD_FRAME *m_currentFrame` and using it
    uniformly in all four tag branches removed the `(dword)frame` /
    `(DRUNKARD_FRAME *)` type puns; the compiler keeps the frame in `eax`
    for the first branch and reloads the field later.
  - The four frame tags are `strcmp(m_modelName, "btl1"/"btl2"/"mug1"/"mug2")`
    against compiler string literals, which is the exact reference form: VC6
    converts each literal-length `strcmp` to the inline fixed-length `repe
    cmpsb` (`ecx=5`) and emits the reference `mov ecx,5` schedule and literal
    pool order. Named static arrays compared with `memcmp(..., 5)` emitted the
    same comparison instructions but scheduled `mov ecx,5` earlier in the
    three tail compares; those eight reference strings are annotated as
    `STRING` markers in `reccmp/annotations/drunkard.cpp`.
  - Moving `LoadAnimSet` into `b_drunkard.cpp` and leaving `c_load.cpp` as
    the 17 shared string-array definitions produced the reference module
    `.data` layout (502-byte block equal); `LoadAnimSet` remained **83.99**.
    `loadError`/`error` and `names` literals sit in the same relative order
    as reference.
  - `g_zero[] = "0"` placed between `g_nameMatch` and `g_fmtString` and
    annotated at `0x1000a1c8` accounts for the second reference `"0"` string
    in the c_load block. Comparing with `memcmp(name, g_zero, 2)` compiles
    to a direct 2-byte word compare (`mov cx`/`cmp cx`) instead of the
    reference `repe cmpsb` with `ecx=2`, lowering `LoadAnimSet` from
    **86.60** to **83.99** (one of the c_load GLOBAL variables).
  - Earlier `LoadAnimSet` source variants: changing the inner `for(;;)` to
    `while (strcmp(...) != 0)` + post-check raised the row to 87.37 before
    the data/layout rework but was not kept; a `for(;;)` head-field variant
    scored 83.07; keeping `m_file` direct without a reference alias restored
    86.60 at that stage.
  - `Execute`: reaching 100.00% requires two separate mode `if`s
    (`m_mode == 0`, then `m_mode != 0`), direct `m_anims[m_queue[m_slot]]`
    frame loads (no local `nextAnim`), the mug threshold tested as
    `m_frame >= m_anims[8].start_action`, `++m_slot; m_slot %= 15;` (keeps the
    increment in `dl`), and `ComputeAnimation(m_animHandle, (float)m_frame++)`
    / `(float)m_frame--` in the two branches. That emits the reference
    1201-byte body and reaches **100.00%**.
  - `Open`: combining the null-file and `ReadFile` failures with `||` scored
    82.96; keeping separate `if` returns is the exact form.
  - `Init`: clearing the queue through the explicit 17-entry loop
    (`m_queue[queueIndex] = 0`) is idiom-lowered by VC6 to `rep stosd` with
    the reference schedule (`lea edi` before `mov ecx,0x11` / `xor eax,eax`);
    the `memset` form scheduled `lea edi` after those setup instructions.
  - `ProcessMessage`: signed switch dispatch on `(int)head.type`, direct
    `m_target` member accesses, `memset` zeroing of `unk_128.v`,
    `GetBounds(m_target->m_handle, m_target->m_boundsB.v,
    m_target->m_boundsA.v)`, typed cursor word reads, separate single-label
    mode cases (`case 0x2380: m_mode = 1; break;` etc., which makes VC6 keep
    zero in `ecx` from the prologue through the `m_mode = 0` arm), `strcmp`
    against the frame-tag string literals, and the cursor tail
    (`*cursor.words` plus `cursor.words[1]`) give the exact 267-instruction /
    1005-byte reference body at **100.00%**.

## Residues (functional identity, tie-break differences)

No missing handler, body, call, loop or store remains in the open row;
the differences are VC6 scheduler/register-allocator/spill choices.

1. **`DRUNKARD::LoadAnimSet` 95.61** (ref 545 ins / 2160 B / 18 calls; ours
   549 / 2196 / 18). Path stripping, both file opens, character lookup,
   direct nested `_strcmpi(FindField(...), path)`, 45x45 name table search,
   four `sscanf` field parses, weight sum and error box are all present.
   Source shape matches the reference instruction sequence except 23
   reference lines: the weight loop is written as the ascending sum via a
   countdown `do/while` access (`m_anims[--animRecord]`) because that is the
   source nudge that makes VC6 assign `animRecord` to `ebp`, `this` to
   `[esp+0x14]`, `animIndex` to `[esp+0x18]` and `candidateName` to
   `[esp+0x10]` exactly as the reference; its compiled weight-loop address
   sequence is descending instead of the reference's ascending pointer. Two
   remaining schedule/register spots: `this` reload around `memset` uses
   `esi` instead of `edx`, and candidate-name/animIndex initialization is a
   few instructions apart. Comparison `strcmp(candidateName, "0")` emits the
   reference `repe cmpsb` (`ecx=2`) but its literal address differs: the
   reference uses the c_load-block `"0"` at `0x1000a1c8` (annotated
   `g_zero`), while `b_drunkard.cpp` emits its literal in the local
   animNames literal pool; using the external `g_zero` changes the
   `strcmp` lowering from constant-length `repe cmpsb` to the generic byte
   loop and also alters the frame/register allocation. All calls, branches
   and field offsets match. `DRUNKARD_IDF::Open` is now exact 100%.
   Compiler-source follow-up (2026-12-26): the reference weight body is
   exactly VC6's rotated ascending-count loop (`test ebp,ebp; jle; lea
   eax,[ecx+0x22534]; ...; dec ebp; jne`), which our source reproduces with
   `for (int i = 0; i < animRecord; ++i) m_totalWeight +=
   m_anims[i].priority;`. That source form, however, changes C2 global
   register coloring: `this`, `&m_file` and `animRecord` rotate through
   `ebx`/`ebp`/`esi` and the reference spill layout is lost; the direct
   `FindField` variant moves further to a different permutation. Exhaustive
   source probes over loop keyword/shape (`while(1)`, `for(;;)`, `do/while`,
   pointer/countdown forms), declaration/scope order, temporary `FindField`
   locals, condition polarities, constness/type spellings and target flag
   variants (`/Oa`, `/G5`, `/G6`, `/Os`, `/Ow-`, `/Ob0`/`/Ob1`) either
   normalize to the same code or lower the row; no clean source form keeps
   the reference ascending weight body and restores the reference global
   register allocation. The `do/while` form is kept as the closest clean
   functional match.

## Doubts / follow-ups

- Achieving 100% on `DRUNKARD::LoadAnimSet` would require matching VC6's
  register/scheduling tie-breaks by further source permutation; the row has
  complete behavior and all reference calls/operations, so this is recorded
  as residue rather than unfinished logic.
- The module `.data` string blocks match the reference order (c_load globals
  at the reference addresses; one 4-byte duplicate `"0"` literal from
  `LoadAnimSet` fills the reference CRT-prefix slot at `0x1000a030`); the
  remaining `.data` size delta (-0xe0) is CRT/library closure data
  (`January`..`December`, date format, pointer table and the 4-byte prefix),
  matching the reference-only library object in Rich `LIB-DIFF`.
- Reference `.text` layout has the pointer `ProcessMessage` before the 3-dword
  `ProcessMessage`/`Execute`/`f2`, with `LoadAnimSet` after `f2`; source/TU
  definition order and the remaining residue body size account for the +0x20
  `.text` delta. No acceptance gate uses raw `.text` size, but reordering would
  be needed for closer byte layout.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__ftol` (`ftol.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0x7d3c` accepted/analysis vs ref
`0x7d1c`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: drunkard: acc 99.84->99.56 (d=-0.29) rows=33->33 fc=28->28 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x100012f0 match DRUNKARD::ProcessMessage(unsigned char *):1.0000->DRUNKARD::ProcessMessage(unsigned char *):0.9196

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **99.84%**, Progress **99.84%**, Implemented **28/28**; rows vs `baseline-batchG`: no score regression.
- `DRUNKARD::ProcessMessage` restored by typed cursor pointer forms; row matches baseline.

## Array-offset cleanup H1 (2026-12-30)

- `DRUNKARD::LoadAnimSet` (A13): removed `candidateName` +45 cursor; compares
  `animNames[animIndex]` directly.
- Build: drunkard analysis rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_drunkard.cpp`, `d_file.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `b_drunkard.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (drunkard)

- Tree state: branch `main`, HEAD `c5999e20`; unstaged batch S-3 edits (SM-05).
- Scanner: `python tools\recon\style_rules_scan.py --module drunkard --include-exempt --json %TEMP%\opencode\style-audit-after-s3.json`
- Summary: before candidate=5 (r6 4, r8 1) -> after candidate=2 (r6 2); fixed 3, retained documented exception 2. Final global scan candidate 432; drunkard candidate 2.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 4 | 4 | fixed 2, exception 2 | `drunkard.h:132-133` `m_wordFloat::u/f` -> `dwordValue/floatValue` (uses `b_drunkard.cpp:127-139`); `drunkard.h:86`/`b_drunkard.cpp:49` `f2` virtual slot exception |
| 7 | 0 | 0 | - | - |
| 8 magic/capacity | 1 | 1 | fixed 1 | `drunkard.h:22` `DRUNKARD_SCREEN_SIZE_COMPONENT_COUNT 2`; `:139` `m_screenSize[DRUNKARD_SCREEN_SIZE_COMPONENT_COUNT]` |

- Retained exceptions (documented in 8.49):
  - `drunkard.h:86`, `b_drunkard.cpp:49` `DRUNKARD::f2` virtual slot `?f2@DRUNKARD@@UAEKK@Z`.
- Original-engine bug references: #87/#105, #504 (DRUNKARD_IDF leaks/cache/negative index)
  and #505 (Init/LoadAnimSet/Execute uninit, limits, div0) preserved; GOG patches: none.
- Cross-module checks: `drunkard.h` changed, included only by drunkard sources; only drunkard rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x7d3c` bytes on both sides.
  - reccmp --nolib: 28/28 implemented, Accuracy/Progress 99.84% (baseline `DRUNKARD::LoadAnimSet` residue unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 5/5 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF (pre-existing LF in untouched `c_load.cpp` left unchanged).
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- #8: Changed the preserved typo string "error load druncard prior" to "error load drunkard prior".
- #87: DRUNKARD `MSG_CHARACTER_CONFIGURE` clamps `m_modelName` to destination capacity minus one with NUL termination and builds `m_modelPath` with bounded `_snprintf`; tracked with #505 (test: `test/behavior/group4_test_drunkard.cpp` `drunkard_configure_missing_entity_and_group_cap`).
- #93: Guard ZOMBI START_TALK/REFRESH m_model dereferences and DRUNKARD m_target use after failed entity lookup.
- #105: Bound btl1/btl2/mug1/mug2 group writes to DRUNKARD_ANIMATION_GROUP_CAPACITY.
- #504: Fix DRUNKARD_IDF failure cleanup, invalid handle Close, bounded filename, negative record rejection, and cache-hit m_currentRecord update.
- #505: Initialize DRUNKARD/`m_anims`, bound `LoadAnimSet` record loop by `DRUNKARD_MAX_ANIMS` and action loop by `DRUNKARD_ANIM_NAME_ROW_COUNT`, validate IDF fields, sum `m_totalWeight` over all `m_anims[0..DRUNKARD_MAX_ANIMS-1]`, guard zero-weight/%`m_id` division in `Execute`, and bound model path/payload copies; covered by `drunkard_constructor_and_init_initialize_state`, `drunkard_execute_handles_zero_weights_and_zero_id`, `drunkard_load_anim_set_handles_missing_and_malformed_files`, `drunkard_load_anim_set_bounds_record_count_and_sums_anim_weights`.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
