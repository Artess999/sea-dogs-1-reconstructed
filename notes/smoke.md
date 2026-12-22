# Smoke - first pass record

Status: **IN PROGRESS** (2026-12-16). First pass done: **35/35** module bodies
implemented and matched (`Implemented == function_count`); `datacmp` **4
variables / 0 issues**; `verexp` empty; all five vtables 100%; PE structural
audit clean in the module range. Twenty-six rows are raw-exact, two more are
effective 100* (`CFireFort::Update` and `CSmoke::SpawnParticle`); the seven open
rows are source-order / stack-slot / register-allocation tie-breaks with every
statement, call, branch and handler present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **96.81%**, Progress **96.81%**, Implemented **35 / 35** (`function_count` 35) |
| `reccmp-datacmp --all --verbose` | **4 variables, 0 issues**: `s_firePhaseSpeed`, `g_fireFortTexture`, `g_soundService`, `g_log` - all MATCH |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%** (`0x100080a8`, `0x100080d4`, `0x10008108`, `0x10008138`, `0x100081a8`) |
| `.text` | ref **0x643a**, accepted/analysis **0x644a** (+16 B) |
| `.rdata` | ref **0xb3e**, accepted **0xb0e**, analysis **0xb2e** (debug-directory shift) |
| `.data` | ref **0xde0**, accepted/analysis **0xdc0** (-0x20) |
| `.reloc` | ref **0x7a4**, accepted/analysis **0x79c** (-8) |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects x4) + RTM `VC98\LIB`, `/ML`; target flag **`/Ob2`** (required for destructor inlining in the scalar deleting destructors; default `/O2` was `/Ob1`); Rich **COMPILER-MATCH**, all 7 entries and counts identical (44 / 1 / 42 / 10 / 4 / 12 / 3) |
| analysis parity | `.text 0x644a bytes on both sides` (`build_debug_vc6.py --skip-build`) |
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
missing module body; the catalogue marks **35 FUNCTION**, **10 LIBRARY**, **4
GLOBAL**, **5 VTABLE**.

The common `Entity::ProcessMessage(MESSAGE *)` signature is kept unchanged;
inside `CSmokeContainer::ProcessMessage(MESSAGE * message)` the payload is read
through a local typed `SMOKE_FIELD * data` cursor over the named union in
`SMOKE_MESSAGE_0E`.

| ref address | body | catalogue symbol / row | row |
|---|---|---|---:|
| 0x10001000 | `SMOKE_BASE` ctor | `??0SMOKE_BASE@@QAE@XZ` | 100 |
| 0x10001050 | `Entity::Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001060 | folded `ret 8` zero stub | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x10001070 | folded `ret 4` zero stub | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001080 | folded `ret 0C` zero stub | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001090 | shared scalar deleting destructor | `??_GSMOKE_BASE@@UAEPAXI@Z` | 100 |
| 0x100010b0 | `SMOKE_BASE::Init` (`m_flags=0x10`) | `?Init@SMOKE_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | base `Realize`/`ProcessMessage` folded | `?Realize@SMOKE_BASE@@UAEKK@Z` (row `ProcessMessage`) | 100 |
| 0x100010d0 | base `Set6` | `?Set6@SMOKE_BASE@@UAEKKKKKKK@Z` | 100 |
| 0x10001120 | base `SetValue` | `?SetValue@SMOKE_BASE@@UAEKKM@Z` | 100 |
| 0x10001140 | base `f4` (`mov eax,1; ret 8`) | `?f4@SMOKE_BASE@@UAEKKK@Z` | 100 |
| 0x10001150 | `CFireFort` ctor | `??0CFireFort@@QAE@XZ` | 100 |
| 0x10001180 | `CFireFort` scalar deleting destructor | `??_GCFireFort@@UAEPAXI@Z` | 100 |
| 0x100011c0 | `CFireFort` plain destructor | `??1CFireFort@@UAE@XZ` | 100 |
| 0x100011f0 | `CFireFort::Init` | `?Init@CFireFort@@QAEXMMMJ@Z` | **86.36** |
| 0x10001290 | `CFireFort::Reset` | `?Reset@CFireFort@@QAEXXZ` | 100 |
| 0x100012d0 | `CFireFort::Update` | `?Update@CFireFort@@QAEXMMMH@Z` | **99.11** (100.00*) |
| 0x10001440 | `CFireFort::SetUV` | `?SetUV@CFireFort@@QAEXHH@Z` | 100 |
| 0x100014d0 | `CFireFort::Prepare` | `?Prepare@CFireFort@@QAEXMMM@Z` | **88.47** |
| 0x10001740 | `CFireFort::SetQuad` | `?SetQuad@CFireFort@@QAEXHMMMMMM@Z` | 100 |
| 0x100017d0 | `CFireFort::Draw` | `?Draw@CFireFort@@QAEXPAVSERVICE@@@Z` | 100 |
| 0x100018c0 | `CSmoke` ctor | `??0CSmoke@@QAE@XZ` | 100 |
| 0x10001920 | `CSmoke` scalar deleting destructor | `??_GCSmoke@@UAEPAXI@Z` | 100 |
| 0x10001950 | `CSmoke` plain destructor | `??1CSmoke@@UAE@XZ` | 100 |
| 0x10001970 | `CSmoke::Init` | `?Init@CSmoke@@QAEXMMMHPAMJKMM@Z` | **91.25** |
| 0x10001a70 | `CSmoke::Transform` | `?Transform@CSmoke@@QAEXPAM@Z` | 100 |
| 0x10001ad0 | `CSmoke::Update` | `?Update@CSmoke@@QAEXKMM@Z` | **92.27** |
| 0x10001d10 | `CSmoke::Draw` | `?Draw@CSmoke@@QAEXPAVSERVICE@@@Z` | 100 |
| 0x10001e90 | `CSmoke::SpawnParticle` | `?SpawnParticle@CSmoke@@QAEEHMM@Z` | **98.54** (100.00*) |
| 0x100020d0 | `CreateEntity` - `new CSmokeContainer` (0x16064) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10002120 | `CSmokeContainer` scalar deleting destructor (32 clouds) | `??_GCSmokeContainer@@UAEPAXI@Z` | 100 |
| 0x10002160 | `CSmokeContainer::Init` | `?Init@CSmokeContainer@@UAEKPAX@Z` | **82.46** |
| 0x10002220 | `CSmokeContainer::ProcessMessage` | `?ProcessMessage@CSmokeContainer@@UAEKPAUMESSAGE@@@Z` | **47.62** |
| 0x100023c0 | `CSmokeContainer::f4` (draw 32 clouds) | `?f4@CSmokeContainer@@UAEKKK@Z` | 100 |
| 0x10002400 | `CSmokeContainer::Realize` (coordinator wind, update) | `?Realize@CSmokeContainer@@UAEKK@Z` | 100 |

## Object layout and behaviour notes

- `SMOKE_BASE` (0x158): 11-slot entity base (Entity 9 slots + `SetValue`,
  `Set6`); ctor zeroes matrix `+0x84` (16 floats), `+0x104` (3 dwords) and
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
  `f4` draws active clouds; `Realize` reads coordinator slots at vtable
  `+0x2C(1)` / `+0x2C(0)*0.2f` for angle/radius and updates active clouds.

## Residues (compiler tie-breaks only)

All residue rows keep the same calls, branches, constants and values; no
statement or handler is missing. Reccmp's per-row diffs show only the
following codegen ties:

1. **`CFireFort::Init` 86.36.** The loop and all face setup are exact; after
   the loop the reference stores `duration(+8)`, `m_220`, `m_224` in that load
   order, while our build emits the same three stores reordered as `m_224`,
   `duration`, `m_220` (same `[esp+...]` sources, same values). The subsequent
   `1.0f / duration` and handle-release paths are instruction-identical.
2. **`CFireFort::Update` 99.11 (effective 100*).** Only the store of
   `m_started = 1` sits after the `v01` call in our build (and before it in
   the reference); all other instructions match (`s_firePhaseSpeed` global
   matches 4 floats). Relative branch offsets differ by that one-store slot.
3. **`CFireFort::Prepare` 88.47.** Same arithmetic and four `SetQuad` calls:
   the flags&2 branch stores `a` with `fst`/keeps it in ST0 in the reference
   vs `fstp` + reload in ours; the SetQuad argument-building FPU/stack schedule
   and the final 16-face colour loop register roles (`ecx` count/`eax` data vs
   `edx` count/`ecx` data) differ; switch jump-table offsets shift by 4 bytes.
4. **`CSmoke::Init` 91.25.** Computing `localX` before the scalar initialization
   block (`m_active`/`m_size`/`m_parity`/`m_countdown`) moves the stores into the
   first row's FPU latency window and raises the row from 88.75 to 91.25. The
   remainder is scheduler tie-break only: the reference starts the `m_active`/
   `m_size`/`m_parity` stores before `faddp`/`fmul matrix[0]`, while ours emits
   `faddp`/`fmul matrix[0]` first; the reference stores `m_countdown` during the
   `localZ` row while ours stores it at the end of `localY`. From `0x19ec` to
   `ret 0x24` the two streams are identical. All 840 whole-block orders of the
   independent assignment/transform blocks were byte-compared to the reference;
   none is exact, and splitting `localX` across the field stores makes VC6 emit
   `fadd st(1)` + cleanup `fstp st(0)` instead of the reference `faddp`, so the
   clean contiguous transform form is kept. `/Ow`/`/Oa` do not close the row and
   lower the module total.
5. **`CSmoke::Update` 92.27.** The entire particle update loop matches; the
   spawn block differs only in stack/register allocation for the local
   `sinR`/`cosR` (reference materialises both in stack slots before pushing
   `SpawnParticle` args; ours folds them into the push slots and computes
   cos before sin). The trig formula, SpawnParticle arguments and branch
   condition are identical; branch displacements differ by 10 bytes.
   Compiler-source check: once the scalar locals are not address-taken, C2's
   `lower/convert_arg_copies_to_push.c` rewrites both local copies into the
   outgoing argument pushes and `globopt`/lowering reorders the pure intrinsic
   evaluations right-to-left (cos first); declaration order (sin first or cos
   first) and an array/struct local do not change that rewrite (an array/struct
   keeps the memory stores but puts the two floats at contiguous slots
   `[esp+0x10]`/`[esp+0x14]`, not the reference `[esp+0x10]`/`[esp+0x1c]`).
   The reference's two scalar homes are exactly what VC6 emits when the two
   locals are address-taken/memory-resident, and binding them to a pointer or
   `const float &` alias reproduces the reference body 100.00 (including the
   `mov ecx,[esp+0x10]` / `mov eax,[esp+0x1c]` interleave), but such
   artificial aliases exist only to force codegen and violate the repository
   clean-source rule; the plain local form is kept.
6. **`CSmoke::SpawnParticle` 98.54 (effective 100*).** One operand order in
   the `ctrlZ` expression: reference emits `fld targetZ; fadd worldZ`; ours
   `fld worldZ; fadd targetZ`. X/Y control points and every other instruction
   match exactly.
7. **`CSmokeContainer::Init` 82.46.** Same calls and globals: `test edi,edi`
   is scheduled after the `g_log`/`m_api` stores in ours (before in the
   reference); the second context-3 lookup uses different callee-saved
   register roles/reload ordering around the `v50(3)`/`v59` pair and
   `g_soundService` store vs `v42`; all vtable slots/strings/values are equal.
8. **`CSmokeContainer::ProcessMessage` 47.62.** The head copy, typed
   `SMOKE_FIELD * data = msg->fields` cursor, payload field loads,
   `flags & 0x80` split, 32-cloud search/clear loops, `CSmoke::Init` argument
   order, `CFireFort::Reset` calls and both catch handlers (`char *` log +
   rethrow, `...` log + rethrow) are all present and match in substance. The
   reference updates its stack parameter slot in place (`add eax,0x10/4; mov
   [ebp+8],eax`); our clean `MESSAGE *` override updates a local cursor slot
   instead, and the remaining differences are frame stack-slot coloring for
   the cached head/payload locals (different `[ebp-xx]` offsets), null compare
   `cmp` vs `test`, and register roles/layout of the two loop bodies. All
   branches, calls and handlers are present; no payload-specialized
   `Entity` signature trick is used and `COMMON_H/entity.h` is
   unchanged from the common reconstruction.
9. **`CSmoke::Draw` 100.00.** Exact after the shared `SERVICE::DrawGridSprite`
   signature was corrected to `float y`; the particle loop no longer needs a
   bit-cast temporary for the y coordinate.

"effective 100*" rows are reported with `*` by reccmp because only relative
branch/segment offsets differ; the console prints 100.00% for them.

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
  `Entity::ProcessMessage(MESSAGE *)` is not parameterized or specialized for
  Smoke. Smoke's virtual overrides use the same `MESSAGE *` signature, and the
  4-byte payload cursor is a local `SMOKE_FIELD *` pointer over the named union
  in `SMOKE_MESSAGE_0E`. This costs exact codegen in `ProcessMessage` because
  the reference cursor updates its parameter slot in place; that loss is
  recorded as the honest row residue above instead of changing the shared base
  class.
- The 27 raw-exact rows include all scalar deleting destructors, both plain
  destructors, `CreateEntity`, the base/derived vtable bodies and the two
  large `CSmoke` geometry/draw/particle functions; 22 functions are counted
  aligned by reccmp. The eight residue rows above account for the remaining
  ~3.2% accuracy loss; none contains a missing statement, call, handler or
  branch.
