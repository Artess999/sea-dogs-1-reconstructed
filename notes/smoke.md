# Smoke - first pass record

Status: **IN PROGRESS** (2026-12-22). First pass done: **35/35** module bodies
implemented and matched (`Implemented == function_count`); `datacmp` **4
variables / 0 issues**; `verexp` empty; all five vtables 100%; PE structural
audit clean in the module range. Twenty-nine rows are raw-exact, three more are
effective 100* (`CFireFort::Update`, `CSmoke::SpawnParticle` and
`CSmokeContainer::Init`); the open rows (`CFireFort::Update`, `CSmoke::Init`,
`CSmoke::Update`, `CSmoke::SpawnParticle`, `CSmokeContainer::Init`,
`CSmokeContainer::ProcessMessage`) are source-order / stack-slot /
register-allocation tie-breaks with every statement, call, branch and handler
present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.07%**, Progress **99.07%**, Implemented **35 / 35** (`function_count` 35) |
| `reccmp-datacmp --all --verbose` | **4 variables, 0 issues**: `s_firePhaseSpeed`, `g_fireFortTexture`, `g_soundService`, `g_log` - all MATCH |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%** (`0x100080a8`, `0x100080d4`, `0x10008108`, `0x10008138`, `0x100081a8`) |
| `.text` | ref **0x643a**, accepted/analysis **0x642a** (-16 B) |
| `.rdata` | ref **0xb3e**, accepted **0xb3e**, analysis **0xb5e** (debug-directory shift) |
| `.data` | ref **0xde0**, accepted/analysis **0xde0** |
| `.reloc` | ref **0x7a4**, accepted/analysis **0x7a4** |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects x4) + RTM `VC98\LIB`, `/ML`; target flag **`/Ob2`** (required for destructor inlining in the scalar deleting destructors; default `/O2` was `/Ob1`); Rich **COMPILER-MATCH**, all 7 entries and counts identical (44 / 1 / 42 / 10 / 4 / 12 / 3) |
| analysis parity | `.text 0x642a bytes on both sides` (`build_debug_vc6.py --skip-build`) |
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

The common `Entity::ProcessMessage(LPBYTE)` signature is kept unchanged;
inside `CSmokeContainer::ProcessMessage(LPBYTE data)` the payload is read in
place by advancing `data` through the named message layout, reproducing the
reference's `add eax,0x10/4; mov [ebp+8],eax` parameter-slot updates.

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
| 0x100011f0 | `CFireFort::Init` | `?Init@CFireFort@@QAEXMMMJ@Z` | 100 |
| 0x10001290 | `CFireFort::Reset` | `?Reset@CFireFort@@QAEXXZ` | 100 |
| 0x100012d0 | `CFireFort::Update` | `?Update@CFireFort@@QAEXMMMH@Z` | **99.11** (100.00*) |
| 0x10001440 | `CFireFort::SetUV` | `?SetUV@CFireFort@@QAEXHH@Z` | 100 |
| 0x100014d0 | `CFireFort::Prepare` | `?Prepare@CFireFort@@QAEXMMM@Z` | 100 |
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
| 0x10002160 | `CSmokeContainer::Init` | `?Init@CSmokeContainer@@UAEKPAX@Z` | **96.49** (100.00*) |
| 0x10002220 | `CSmokeContainer::ProcessMessage` | `?ProcessMessage@CSmokeContainer@@UAEKPAUMESSAGE@@@Z` | **83.82** |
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

1. **`CFireFort::Update` 99.11 (effective 100*).** Only the store of
   `m_started = 1` sits after the `v01` call in our build (and before it in
   the reference); all other instructions match (`s_firePhaseSpeed` global
   matches 4 floats). Relative branch offsets differ by that one-store slot.
   Compiler check: putting `m_started = 1` before the call, in the call
   expression's arguments, or through an inline helper moves the store to the
   start of the block before the call setup (98.21 raw, effective 100*); only
   the after-call statement keeps the call setup exact. C2's region scheduler
   (barrier at the call tuple plus ready-list index order) therefore leaves
   the reference's store between the last `push` and the call unreachable
   without an artificial dependency; the plain statement order is kept.
2. **`CSmoke::Init` 91.25.** Computing `localX` before the scalar initialization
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
3. **`CSmoke::Update` 92.27.** The entire particle update loop matches; the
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
4. **`CSmoke::SpawnParticle` 98.54 (effective 100*).** One operand order in
   the `ctrlZ` expression: reference emits `fld targetZ; fadd worldZ`; ours
   `fld worldZ; fadd targetZ`. X/Y control points and every other instruction
   match exactly.
5. **`CSmokeContainer::Init` 96.49 (effective 100*).** All calls, globals and
   instructions match, including the first context-2 lookup on the parameter
   API, the second context-3 lookup reloaded through `m_api`, the parameter
   home-slot spill `[esp+0x14]`, the cached vtable across the nested
   `FindEntityByName`/`GetEntity` calls, and all vtable slot indices and
   values. Only two intra-block orderings differ: `test edi,edi` is scheduled
   after the `g_log`/`m_api` stores in ours (before in the reference), and the
   `g_soundService` store sits right after the context-3 `GetService` call in
   ours (after the two `"coordinator"` pushes in the reference). No statement,
   call, branch or handler is missing.
6. **`CSmokeContainer::ProcessMessage` 83.82.** The head copy, in-place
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
   is present; `COMMON_H/entity.h` is unchanged.
7. **`CSmoke::Draw` 100.00.** Exact after the shared `SERVICE::DrawGridSprite`
   signature was corrected to `float y`; the particle loop no longer needs a
   bit-cast temporary for the y coordinate.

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
  `CSmoke` geometry/draw/particle functions; 22 functions are counted aligned
  by reccmp. The open residue rows above account for the remaining ~0.93%
  accuracy loss; none contains a missing statement, call, handler or branch.
