# Smoke - first pass record

Status: **IN PROGRESS** (2026-12-26). First pass done: **35/35** module bodies
implemented and matched (`Implemented == function_count`); `datacmp` **6
variables / 0 issues**; `verexp` empty; all five vtables 100%; PE structural
audit clean in the module range. Thirty-three rows are raw-exact; the open
rows (`CSmoke::Init`, `CSmokeContainer::ProcessMessage`) are source-order /
stack-slot / register-allocation tie-breaks with every statement, call, branch
and handler present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.27%**, Progress **99.27%**, Implemented **35 / 35** (`function_count` 35) |
| `reccmp-datacmp --all --verbose` | **6 variables, 0 issues**: `s_firePhaseSpeed`, `s_processMessageName`, `_TI1H`, `g_fireFortTexture`, `g_soundService`, `g_log` - all MATCH |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%** (`0x100080a8`, `0x100080d4`, `0x10008108`, `0x10008138`, `0x100081a8`) |
| `.text` | ref **0x643a**, accepted/analysis **0x643a** |
| `.rdata` | ref **0xb3e**, accepted **0xb3e**, analysis **0xb5e** (debug-directory shift) |
| `.data` | ref **0xde0**, accepted/analysis **0xde0** |
| `.reloc` | ref **0x7a4**, accepted/analysis **0x7a4** |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects x4) + RTM `VC98\LIB`, `/ML`; target flag **`/Ob2`** (required for destructor inlining in the scalar deleting destructors; default `/O2` was `/Ob1`); Rich **COMPILER-MATCH**, all 7 entries and counts identical (44 / 1 / 42 / 10 / 4 / 12 / 3) |
| analysis parity | `.text 0x643a bytes on both sides` (`build_debug_vc6.py --skip-build`) |
| structure audit | module range `0x10001000..0x10002490`: only span is `0x10001722` (+2 B) classified **padding**; no `code`/`unclassified`, no strong structure-only start; `blindspots`: `gap-unexplained: 3 (0 with non-padding bytes)`, `0 strong` outside IDA; all other spans are CRT at `>= 0x10002490` |

## Target flags and exception shape

The module uses `try`/`catch` in `CSmokeContainer::ProcessMessage` and links the
VC6 EH runtime (`___CxxFrameHandler`, `__CxxThrowException@8`, `_CallSETranslator`,
etc.). The reference does **not** carry the extra `/GX` constructor-unwind frames
in `CreateEntity` (unlike `MESSAGE_TERMINAL`), so Smoke stays on the default
`/GX-`; VC6 emits warning C4530 for the try/catch and still produces the same
SEH frame and catch funclets as the reference. The reference module's own
objects are 4 x `0x0b/8447`, matched by the four TUs
`a_base.cpp`, `b_fire.cpp`, `c_smoke.cpp`, `d_container.cpp`.

`tools/recon/targets.json` carries `"cflags": ["/Ob2"]` for Smoke only. Without
`/Ob2` the out-of-line virtual destructors of `CFireFort` and `CSmoke` are
called from the scalar deleting destructors instead of being inlined, and the
Rich set itself is unaffected (Rich matched before and after).

`CFireFort::Update` is wrapped in a local `#pragma optimize("w", on)` /
`#pragma optimize("w", off)`. The reference sets `m_started = 1` before the
`PlaySoundByName` call, and VC6 schedules that store between the final argument
push and the call only under `/Ow`: with the default alias schedule the
pre-call source order scores 98.21 and the post-call order 99.11, while `/Oa`
also reallocates the rest of the function. All other functions in `b_fire.cpp`
are unchanged by `/Ow`; `CFireFort::Update` is now raw-exact at 100.00%.

## Inventory and catalogue

`python tools/recon/ref_inventory.py --target Smoke`: **188** bodies, **33
module**, **150 library**, **5 unknown**; export `0x100020d0`
(`?CreateEntity@@YAPAVEntity@@PAD@Z`). Two of the five `unknown` bodies are real
module scalar deleting destructors (`0x10001180` `CFireFort`, `0x10001920`
`CSmoke`) and are marked `FUNCTION`; the remaining three unknowns are the two
compiler catch funclets inside `CSmokeContainer::ProcessMessage`
(`0x10002370`, `0x100023a4`, within the function extent) and the
compiler-generated SEH handler `SEH_10002220` at `0x10007430` (tail of `.text`,
after the CRT). Those are not separate module bodies and are not separately
marked.

`ref_inventory --check-catalogue reccmp/annotations/Smoke.cpp` reports no
missing module body; the catalogue marks **35 FUNCTION**, **10 LIBRARY**, **6
GLOBAL** (`s_firePhaseSpeed`, `s_processMessageName`, `_TI1H`,
`g_fireFortTexture`, `g_soundService`, `g_log`), **5 VTABLE**.

The common `Entity::ProcessMessage(LPBYTE)` signature is kept unchanged;
inside `CSmokeContainer::ProcessMessage(LPBYTE data)` the payload is read in
place by advancing `data` through the named message layout, reproducing the
reference's `add eax,0x10/4; mov [ebp+8],eax` parameter-slot updates.

| ref address | body | catalogue symbol / row | row |
|---|---|---|---:|
| 0x10001000 | `GAME_ENTITY` ctor | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | `Entity::Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001060 | folded `ret 8` zero stub | `?Realize@Entity@@UAEJKJ@Z` (`Entity::Realize`) | 100 |
| 0x10001070 | folded `ret 4` zero stub | `?ProcessMessage@Entity@@UAEJPAE@Z` (`Entity::ProcessMessage(unsigned char *)`) | 100 |
| 0x10001080 | folded `ret 0C` zero stub | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x10001090 | shared scalar deleting destructor | `??_EGAME_ENTITY@@UAEPAXI@Z` (`Entity::\`scalar deleting destructor'`) | 100 |
| 0x100010b0 | `GAME_ENTITY::Init` (`m_flags=0x10`) | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | base `ProcessMessage` folded | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x100010d0 | base `SetAllValues` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001120 | base `SetValue` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001140 | base `Realize` (`mov eax,1; ret 8`) | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | `CFireFort` ctor | `??0CFireFort@@QAE@XZ` | 100 |
| 0x10001180 | `CFireFort` scalar deleting destructor | `??_GCFireFort@@UAEPAXI@Z` | 100 |
| 0x100011c0 | `CFireFort` plain destructor | `??1CFireFort@@UAE@XZ` | 100 |
| 0x100011f0 | `CFireFort::Init` | `?Init@CFireFort@@QAEXMMMJ@Z` | 100 |
| 0x10001290 | `CFireFort::Reset` | `?Reset@CFireFort@@QAEXXZ` | 100 |
| 0x100012d0 | `CFireFort::Update` | `?Update@CFireFort@@QAEXMMMH@Z` | 100 |
| 0x10001440 | `CFireFort::SetUV` | `?SetUV@CFireFort@@QAEXHH@Z` | 100 |
| 0x100014d0 | `CFireFort::Prepare` | `?Prepare@CFireFort@@QAEXMMM@Z` | 100 |
| 0x10001740 | `CFireFort::SetQuad` | `?SetQuad@CFireFort@@QAEXHMMMMMM@Z` | 100 |
| 0x100017d0 | `CFireFort::Draw` | `?Draw@CFireFort@@QAEXPAVSERVICE@@@Z` | 100 |
| 0x100018c0 | `CSmoke` ctor | `??0CSmoke@@QAE@XZ` | 100 |
| 0x10001920 | `CSmoke` scalar deleting destructor | `??_GCSmoke@@UAEPAXI@Z` | 100 |
| 0x10001950 | `CSmoke` plain destructor | `??1CSmoke@@UAE@XZ` | 100 |
| 0x10001970 | `CSmoke::Init` | `?Init@CSmoke@@QAEXMMMHPAMJKMM@Z` | **93.75** |
| 0x10001a70 | `CSmoke::Transform` | `?Transform@CSmoke@@QAEXPAM@Z` | 100 |
| 0x10001ad0 | `CSmoke::Update` | `?Update@CSmoke@@QAEXKMM@Z` | 100 |
| 0x10001d10 | `CSmoke::Draw` | `?Draw@CSmoke@@QAEXPAVSERVICE@@@Z` | 100 |
| 0x10001e90 | `CSmoke::SpawnParticle` | `?SpawnParticle@CSmoke@@QAEEHMM@Z` | 100 |
| 0x100020d0 | `CreateEntity` - `new CSmokeContainer` (0x16064) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10002120 | `CSmokeContainer` scalar deleting destructor (32 clouds) | `??_GCSmokeContainer@@UAEPAXI@Z` | 100 |
| 0x10002160 | `CSmokeContainer::Init` | `?Init@CSmokeContainer@@UAEHPAX@Z` | 100 |
| 0x10002220 | `CSmokeContainer::ProcessMessage` | `?ProcessMessage@CSmokeContainer@@UAEJPAE@Z` | **80.57** |
| 0x100023c0 | `CSmokeContainer::Realize` (draw 32 clouds) | `?Realize@CSmokeContainer@@UAEJKJ@Z` | 100 |
| 0x10002400 | `CSmokeContainer::Execute` (coordinator wind, update) | `?Execute@CSmokeContainer@@UAEJK@Z` | 100 |

## Object layout and behaviour notes

- `GAME_ENTITY` (0x158): 11-slot entity base (Entity 9 slots + `SetValue`,
  `SetAllValues`); ctor zeroes matrix `+0x84` (16 floats), `+0x104` (3 dwords) and
  `+0x140` (6 dwords), sets `+0x18=1`, `+0x10=-1`.
- `CFireFort` (0x234): virtual destructor only; `+0x04` elapsed, `+0x08`
  duration, `+0x0C` 1/duration, `+0x10` 4 phase floats, `+0x20` 16 faces
  (0x20 B each, four quads), `+0x220`/`+0x224` start args, `+0x228` flags,
  `+0x22C` effect handle (`"fortfire"`), `+0x230` started byte. `Init`
  resets faces (`u=1.0`, colour/back, tw/th), duration; `Prepare` builds four
  quads around world position using the rotation/offset flags; `Update` sends
  `SERVICE::v01("fortfire", pos, 1)`, `v02(handle,0,pos)`,
  `v02(handle,2,value)` and advances four atlas phases with speeds
  `{1.0, 1.4, 0.8, 0.9}`; `Draw` draws eight triangles with `"fire_fort.tf"`.
- `CSmoke` (0xAF8): active byte, duration/inv, elapsed, parity, countdown,
  local/world transform, 32 `SMOKE_PARTICLE` records (0x44 B, life/bezier control
  and target positions, alpha/frame/size/flag), fade/size, embedded
  `CFireFort`, spawn accumulator, `"smoke_n.tf"` texture. `Init` transforms the
  point into local space, starts the fire-fort when flags bit 0x100 is set;
  `Update` evolves particles, spawns when `affluence > 500` and world Y > -0.01,
  computes fade/fire size; `Draw` draws active particles with `SERVICE::v11`
  and `v27` states, then the inner fire-fort.
- `CSmokeContainer` (0x16064): base + 32 `CSmoke` clouds + `m_api`,
  `m_service` (renderer context 2), `m_coord` (`v40(v42("coordinator",
  "coordinator"))`); `Init` stores global `g_log` from `VAPI::v12()`, global
  context-3 service; `ProcessMessage` handles type `0x0E` with payload
  duration/flags/floats, bit 0x80 clears all clouds (`m_active=0` +
  `CFireFort::Reset`), otherwise activates the first inactive cloud;
  `Realize` draws active clouds; `Execute` reads coordinator slots at vtable
  `+0x2C(1)` / `+0x2C(0)*0.2f` for angle/radius and updates active clouds.

## Residues (compiler tie-breaks only)

All residue rows keep the same calls, branches, constants and values; no
statement or handler is missing. Reccmp's per-row diffs show only the
following codegen ties:

`CSmoke::SpawnParticle` is now raw-exact: loading
`m_particles[particleIndex].targetZ` into a single-use local before the `ctrlZ`
expression folds back to the same direct memory load but flips that add's
operand order to the reference `fld targetZ; fadd worldZ`.

1. **`CSmoke::Init` 93.75.** Placing `m_active`/`m_size` between the
   `localX += offsetZ * matrix[2]` and `localX += offsetX * matrix[0]` terms,
   `m_parity` after the last term, `m_countdown` between `m_fade` and
   `m_elapsed`, and storing `m_localZ` after the zero stores raises the row from
   91.25 to 93.75. The instruction multiset is identical to the reference (80
   instructions, same call/data/branch operands); only two C2 tie-break groups
   remain. In the first row the reference emits
   `faddp; fld st(3); mov size; mov dl,bl` as
   `mov dl,bl; mov size; faddp; fld st(3)` (a four-slot scheduler reorder), and
   for the countdown/zero/loop tail the reference allocates the countdown
   temporary to `eax` and hoists `mov edx,0x20`, while ours allocates it to
   `edx` and emits `mov edx,0x20` after `fild`; from the loop onward the streams
   are identical (the `fireExtentX`/`fireExtentZ` registers match the reference
   in this allocation). Checked against C2's `c2/regalloc` scores/tie ordering
   and `c2/sched` priority graph: source-order permutations of the 21 statements
   (including all 120 late-order permutations and all 210 scalar placements),
   combined/direct row expressions, inline transform/fire helpers, local
   aliases/references, const/register/cast/literal/loop/index/declaration-order
   variants, block scopes and optimization pragmas/flags (`/Ow`, `/Oa`, `/Op`,
   `/Os`, `/Ot`, `/Ob1`, `/Oi-`, `/G3`-`/G6`, sizing/security flags) do not
   produce both the reference early schedule and its countdown register; all
   keep the same statements and calls, and none closes the row. All 840
   whole-block orders were previously byte-compared, and splitting all three
   scalar stores across the last `localX` term makes VC6 emit `fadd st(1)` +
   cleanup `fstp st(0)` instead of `faddp`, so the current split is the closest
   clean form.
2. **`CSmokeContainer::ProcessMessage` 80.57.** The head copy, in-place
   `LPBYTE data` payload cursor (`add eax,0x10/4; mov [ebp+8],eax`),
   `flags & 0x80` split, 32-cloud search/clear loops, `CSmoke::Init` argument
   order, `CFireFort::Reset` calls and both catch handlers are present and
   functionally identical. The catch (`char *`) handler logs then executes
   `throw 0;` exactly as the reference (`push __TI1H; lea ecx,[ebp-0x4c];
   ... __CxxThrowException`), while `catch (...)` rethrows (`push 0; push 0`).
   Inline helpers `CSmoke::IsActive` (`bool`, inlined to the byte test) and
   `CSmoke::Kill` (inlined pointer + `Reset` call) produce the reference
   frame-home layout for the payload/head/loop/catch slots; our single inlined
   clear pointer temp is at `-0x50` (the reference has the active byte home at
   `-0x50` and the clear pointer temp at `-0x54`, frame `0x4c` against our
   `0x48`), and the payload local names/declarations yield the reference
   stack-slot order (`-0x14..-0x2c` payload, `-0x3c..-0x30` head,
   `-0x40/-0x44` clear/spawn indices, `-0x48` catch object, `-0x4c` throw
   temp).
   Remaining differences are compiler tie-breaks only: our `bool` active test
   folds to `cmp byte ptr [eax+0x15c],0` instead of the reference
   `mov al,[esi+0x15c]; mov [ebp-0x50],al; test al,al` (and frame `0x48` vs
   `0x4c` from the missing byte home); the clear loop's initial home store is
   placed before the `flags & 0x80` branch and its loop rotated, instead of the
   reference store at the else-loop head; and the spawn loop base/argument
   registers use eax instead of esi. Every statement, call, branch and handler
   is present; `COMMON_H/entity.h` is unchanged. The static string
   `s_processMessageName` (45 bytes at `0x10008178` in `.rdata`) and the
   runtime type descriptor `_TI1H` (at `0x100086b8`) are annotated as `GLOBAL`
   so reccmp resolves the reference string/type-info operands to the same
   stored symbols; the reference `.rdata`/`.data` placement is preserved.
   Compiler-source check: only a byte/char-returning inline `IsActive`
   reproduces the reference active-byte home store and `0x4c` frame, but the
   C2 live-range colourer then assigns the spawn base to eax (active temp in
   dl, flags in ebx, duration in ecx/memory) rather than the reference
   esi/al/edx/ebx; probing declaration order/scope, loop forms, helper bodies
   and optimization flags did not change that colouring without either moving
   the payload/head registers off the reference match or adding stores/extra
   slots.
3. **`CSmoke::Draw` 100.00.** Exact after the shared `SERVICE::DrawGridSprite`
   signature was corrected to `float y`; the particle loop no longer needs a
   bit-cast temporary for the y coordinate.

`CSmoke::Update` is raw-exact after binding the two scaled trig results to
`const float &` temporaries (`sinR`, `cosR`). Compiler-source check: once the
scalar locals are not address-taken, C2's
`lower/convert_arg_copies_to_push.c` rewrites their argument copies into the
outgoing `push` slots and `globopt`/lowering reorders the pure intrinsic
evaluations right-to-left (cos first, with direct `fstp [esp]`). The reference
keeps the two argument copies memory-resident in the independently coloured
slots `[esp+0x10]`/`[esp+0x1c]`, evaluates sin before cos and loads
`ecx`/`eax` before pushing; an array/struct local keeps memory homes but
forces contiguous `[esp+0x10]`/`[esp+0x14]`. Binding the temporaries to
`const float &` reproduces the reference body byte-for-byte, the same
reference-to-temporary pattern used by `MAN::Update`, `TWN_FONTOMS::CheckMan`
and the other exact rows. The full function is now 100.00% and `.text` matches
the reference size exactly.

`CSmokeContainer::Init` is raw-exact after using a local `VAPI *api` for the
`GetLog`/`m_api` setup, reading `GetLayerId()` through `m_api`, and wrapping
the function in `#pragma optimize("w", on)` / `#pragma optimize("", on)`. The
reference schedule places `test edi,edi` before the `g_log`/`m_api` stores and
sinks the `g_soundService` store below the two `"coordinator"` pushes and the
`m_api` reload; `/Ow` schedules both blocks that way while the reset restores
the command-line defaults for the rest of the TU.

"effective 100*" rows are reported with `*` by reccmp because only relative
branch/segment offsets or behavior-preserving intra-block instruction order
differ; the console prints 100.00% for them.

## Audit evidence

`python tools/recon/blindspots.py --module Smoke`:

- inventory 185 procedures (reference dump), annotated 45 at start, 0
  interior-only; documented-unannotated 0
- `gap-unexplained: 3` (**0 with non-padding bytes**)
- Ghidra 163 procedures, 160 same-start, 25 IDA-only, 0 Ghidra-only
- structure 576 starts, 182 IDA starts reached, 180 confirmed, 2 outside-IDA
  (**0 strong**); 3230 unexplained bytes / 35 spans; span classes:
  padding 3092 B / 24 spans, data 62 B / 2 spans, code 27 B / 1 span,
  unclassified 49 B / 8 spans
- `structure_audit.py --module Smoke`: `structure_only_strong` empty; the
  only span inside the module range `0x10001000..0x10002490` is
  `0x10001722` (+2 B), classified **padding**; all code/unclassified spans
  are in CRT code above `0x10002490` (`0x10005a65` code span, CRT data/padding
  spans).

## Review notes

- `sd1_source/COMMON_H/entity.h` is left exactly as in the common tree:
  `Entity::ProcessMessage` is not parameterized or specialized for Smoke.
  The payload is read by advancing the `LPBYTE data` parameter in place, which
  reproduces the reference parameter-slot cursor; inline `CSmoke::IsActive`
  and `CSmoke::Kill` helpers reproduce the inlined call/test-home layout of the
  loop bodies while keeping the shared base class untouched.
- The raw-exact rows include all scalar deleting destructors, both plain
  destructors, `CreateEntity`, the base/derived vtable bodies and the large
  `CSmoke` geometry/draw/particle functions; 28 functions are counted aligned
  by reccmp. The open residue rows above account for the remaining ~0.73%
  accuracy loss; none contains a missing statement, call, handler or branch.
- Original-engine bug references: #492 (`g_soundService` unchecked) and #493
  (`duration == 0` division) preserved.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **1** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 1

Changed rows: `0x10002220` CSmokeContainer::ProcessMessage.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Current string-global state

- The `CSmokeContainer::ProcessMessage(LPBYTE data)` trace string at
  `0x10008178` is restored as a `static const char[]` `GLOBAL` array
  (reference `.rdata` placement). `datacmp` 6 variables / 0 issues; rows and
  `.text 0x643a` parity unchanged.

## Batch H6 boundary-helper residues (O3)

- `d_container.cpp`: attempted per-type `SmokeReadDword/Long/Float` payload cursor helpers in `CSmokeContainer::ProcessMessage`; the helper return temporaries changed stack layout and dropped 0.805654 -> 0.678082, so reverted. The message payload stays a byte-buffer boundary. All Smoke rows unchanged vs `baseline-batchH6`.

## P5 named constants

- Touched files: `b_fire.cpp`, `c_smoke.cpp`, `d_container.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (Smoke)

- Tree state: branch `main`, HEAD `d16d90a1`; unstaged batch S-1 edits (SM-02).
- Scanner: `python tools\recon\style_rules_scan.py --module Smoke --include-exempt --json %TEMP%\opencode\style-audit-after-s1.json`
- Summary: before candidate=9 (r1 7, r6 2) -> after candidate=0; fixed 9, retained documented exceptions 0. Final global scan candidate 549; Smoke candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 7 | 7 | fixed 7 (typed pointer view) | `d_container.cpp:56,58,60,62,64,66,68` replace `*(dword/long/float *)data` with `*reinterpret_cast<dword/long/float *>(data)`; same types, reads and four-byte `data += sizeof(...)` byte cursor/frame; `reinterpret_cast` serialization/raw-buffer pointer view allowed by §8.1 (M-3 Boarding precedent); scanner rule 1 clean; reference `ref/rea/ida/Smoke/asm/10002220.asm` `0x10002287-0x100022d1`; row 80.57% and diff match baseline exactly; §8.33 |
| 2-5, 7, 8 | 0 | 0 | - | - |
| 6 names | 2 | 2 | fixed 2 | `Smoke/smoke.h:41-42` `SMOKE_TIME::f/u` -> `floatValue/dwordValue` (all `b_fire.cpp` uses updated); layout/codegen unchanged |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `smoke.h` included only by Smoke sources; `coordinator.h` untouched; only Smoke rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x643a` bytes on both sides.
  - reccmp --nolib: 35/35 implemented, Accuracy/Progress 99.27% (equal baseline; pre-existing `CSmoke::Init` 93.75%, `CSmokeContainer::ProcessMessage` 80.57% unchanged); canonical JSON matches baseline semantically (Smoke rows and diff identical).
  - datacmp: 6 variables / 0 issues; verexp: empty; reccmp-vtable: 5/5 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing residues unchanged; no open questions.

## Original bug fixes (2027-01-02)

- #231: CSmokeContainer::Init validates api before calling api->GetLog().
- #232: CSmokeContainer::Execute returns 0 when m_coord is null.
- #492: CFireFort guards every g_soundService call (release/play/set-param) and initializes m_invDuration in constructor/Init.
- #493: CSmoke::Init sets m_invDuration to 0 when duration is zero instead of dividing by zero.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
