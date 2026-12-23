# CANCLOUDS — smoke cloud record

Status: **IN PROGRESS** (2026-12-23). First pass done: 10/10 module bodies
implemented and matched, `datacmp` 0 issues, `verexp` empty, both vtables 100,
PE audit clean. Two rows are open (`ProcessMessage` 87.50 and `Execute` 86.32);
both are compiler codegen tie-breaks (register allocation, stack-slot reuse and
instruction order), and no statement is missing.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **97.38%**, Progress **97.38%**, Implemented 10/10 |
| `datacmp --all` | 3 variables, 0 issues (`s_rand_scale`, `g_texture`, `g_eventData`) |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | ref `0x4872`, ours `0x4852` (32 bytes short) |
| `.rdata` | accepted `0x8bf` on both sides; analysis `0x8df` (debug directory) |
| `.data` | ref `0xd40`, ours `0xd20` |
| `.reloc` | `0x5a6` on both sides |
| toolchain | VS6 **SP3** (`0x0b/8447` module object, **one** TU) + RTM `VC98\LIB`, `/ML`; Rich identical including counts, `COMPILER-MATCH` |

## Inventory

`ref_inventory`: 120 bodies, **10 module**, 110 library, 0 unknown; export
`0x10001000` (`?CreateEntity@@YAPAVEntity@@XZ`, no argument). The module's own
code is the prefix `0x10001000..0x100017d6`; `0x100017e0` is `??2`
(operator new).

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity` (27 B) | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001020 | `ret 0C`, returns 0 | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001030 | shared Entity scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001050 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001060 | folded `ret 4`, returns 0 group | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` (survivor) | 100 |
| 0x10001070 | folded `ret 8`, returns 0 group | `?f4@Entity@@UAEKKK@Z` (survivor) | 100 |
| 0x10001080 | `Init(api)` (247 B) | `?Init@CANCLOUDS@@UAEKPAX@Z` | 100 |
| 0x10001180 | `f4(a,b)` — draw pass (312 B) | `?f4@CANCLOUDS@@UAEKKK@Z` | 100 |
| 0x100012c0 | `ProcessMessage` (235 B) | `?ProcessMessage@CANCLOUDS@@UAEKPAUMESSAGE@@@Z` | 87.50 |
| 0x100013b0 | `Execute(delta)` - spawn/update (1063 B) | `?Execute@CANCLOUDS@@UAEKK@Z` | 86.32 |

`CreateEntity` is `new CANCLOUDS` (size `0x47C`); the base vtable at
`0x100060C0` shares the Entity destructor and the three stubs. The derived
`Realize`/`f4`/`ProcessMessage` are out-of-line; the base `ProcessMessage` and
`Realize` stubs fold into the shared `ret 4` body.

## Object layout (0x47C)

```
+0x004  m_04 (word id used by the release event)
+0x00C  m_0C (1 from Init)
+0x084  m_84 wind x   +0x088 m_88 wind z
+0x08C  m_8C offset x +0x090 m_90 offset y +0x094 m_94 offset z
+0x098  m_98 dir x    +0x09C m_9C dir y    +0x0A0 m_A0 dir z
+0x0A4  m_A4 (zeroed by Init; not read)
+0x0A8  m_A8 lifetime budget (100 from Init, decremented each Realize)
+0x0AC  m_AC fractional spawn accumulator
+0x0B0  m_particle[20], stride 0x30, flags cleared by Init
+0x470  m_api
+0x474  m_renderer  (context 2 via v50/v59)
+0x478  m_node      (v40(v42("coordinator","coordinator")))
```

Each particle (`0x30` bytes): `pos x,y,z` `+0x00..+0x0B`, `long limit`
`+0x0C`, `dword counter` `+0x10`, `vx,vy,vz` `+0x14..+0x1F`, `flags`
`+0x20`, `scale` (v11 arg4) `+0x24`, `grow` `+0x28`, `ratio` `+0x2C`.

## Interface slots this module proves

| offset | slot | use |
|---|---|---|
| 0x18 | v06 | renderer: load a texture by name — `"smoke.tf"` |
| 0x2C | v11 | renderer: 9-argument billboard draw |
| 0x2C | — | coordinator node vtable: `float f(dword 0/1)` called by ProcessMessage |
| 0x6C | v27 | renderer: render-state pair |
| 0xA0 | v40 | resolve coordinator id to the node pointer |
| 0xA8 | v42 | `v42("coordinator", "coordinator")` |
| 0xC8 | v50 | context kind (`2` = renderer) |
| 0xEC | v59 | context object |
| 0xB4 | v45 | event `(12, 0, word id, &g_eventData)` — 5 cdecl arguments incl. api |

The event is **5 arguments** here: `VAPI_SEND_COMMAND_OF(m_api)(m_api, 0x0C, 0, (word)m_id,
&g_eventData)`, where `g_eventData` is the zero dword at `0x100077E4`.

## Data

- `0x10006098` `const float s_rand_scale = 0.000030518509f` (1/32767), in
  `.rdata` immediately before the two vtables.
- `0x10007030` `long g_texture = -1`; `0x10007034` and `0x10007040` two
  `"coordinator"` literals, `0x1000704C` `"smoke.tf"`.
- `0x100077E4` zero-initialized `dword g_eventData` passed to the release
  event. Our build places it at `0x100077D0` (`.data` `0xd20` vs `0xd40`),
  but the GLOBAL annotation pairs it by name and `datacmp` reports MATCH.

## Behaviour

- `Init`: remembers `api`, takes the renderer through `v50(2)`/`v59`; bails
  on a null api or renderer; resolves `"coordinator"` (`v42`/`v40`) when the
  id is non-negative; sets `m_0C = 1`, the lifetime budget `100`, zeros the
  offsets, sets the default direction `(1, 0, 0)`, loads `"smoke.tf"` once
  into `g_texture` and clears the flags of all 20 particles.
- `f4`: sets render states `1B/1, 13/5, 14/2, 0E/0, 07/1, 1A/0, 0F/0`; for
  each active particle (reverse order) computes
  `frame = (long)((1 - ratio) * 15)` and draws it at
  `(pos + m_8C/m_90/m_94)` with `scale`, `g_texture`, weight `1.0f`, 4, 4,
  `frame`; then restores states `0E/1, 07/1, 1A/1, 1B/0`.
- `ProcessMessage`: type `0x0E` reads three floats (`+0x10..+0x18`) into the
  offsets, the next two floats as radius/angle (`+0x1C/+0x20`), builds the
  spawn direction `(sin(angle)*cos(radius), -sin(radius),
  cos(angle)*cos(radius))`, and when `m_node` exists queries its vtable slot
  `0x2C` with `1` and `0`, setting wind `(cos(a)*b*0.08, sin(a)*b*0.08)` —
  the code calls `n0B(1)` first then `n0B(0) * 0.08f`.
- `Realize`: converts delta to seconds; while the budget is positive
  accumulates `dt*100 + m_AC` and spawns up to `target` particles (at least
  one slot scan per call) at the origin with random velocities around the
  current direction, `limit = 8000 + rand`, `flags = 0x80000000`, `scale =
  0.2f`, `grow` from `rand` and `|vz|`, `ratio = 1`; subtracts delta from the
  budget. Then updates all active particles in reverse: bit 0 of `flags`
  selects the growing/damping branch (`scale += dt*grow` and velocity
  thresholds 0.1/0.1/0.15) or the initial clamping branch (`1 - dt*2.8`,
  `1 - dt*3.4`, `vz *= 0.3`, flags |= 1 when `|vz| < 0.4`), integrates
  `pos += (wind/const + vel) * dt * 0.5`, updates `ratio = 1 - counter/limit`,
  counts survivors (`counter < limit`) and clears the flag at the end of
  life. When no survivor remains and the budget is below zero it posts event
  12 with `&g_eventData`. Returns 0.

## Residues

1. **`ProcessMessage` 87.50.** Every statement matches. Hoisting the cursor
   initialization out of the type branch reproduces the reference prologue and
   head copy (`add eax,0x10` before the header copy, payload pointer kept in
   `eax`). Remaining differences are VC6 stack-slot/FPU tie-breaks: the
   reference keeps `radius` in the x87 stack, spills `angle` into the reused
   head slot `[esp+8]`, stores `cos(radius)` in the dead argument slot
   `[esp+0x18]` (frame `0x10`); ours evaluates angle first, keeps both in the
   x87 stack and reloads them, or (with radius-first declarations) puts `angle`
   in the argument slot and `cos(radius)` in a new local slot (frame `0x14`),
   which shifts every displacement. The offset-copy load order and the two
   node-vtable call registers (`eax`/`edx`) also differ. The trig sequence,
   radius/angle math, wind formula and node slot offset match instruction for
   instruction.
2. **`Execute` 86.32.** Every statement matches; the reference and our code
   execute the same spawn/update math and event path (`ProcessMessage`/`Execute`
   checked against the REA disassembly). The remaining gap is compiler
   tie-breaks: the reference keeps `ebx` as the zero constant and spills
   `spawned` into `[esp+0x18]`, while ours coalesces the initial `spawned = 0`
   with the zero constant and rematerialises zero with `xor eax,eax`; the
   reference performs the three spawn position zero stores before loading the
   direction components and copies them with x87 `fld`/`fstp` into the
   `[esp+0x20]/[esp+0x1c]/[esp+0x14]` slots, while ours schedules them after the
   first velocity expression and uses integer moves into
   `[esp+0x20]/[esp+0x1c]/[esp+0x18]`; the counter/limit conversion scratch
   slots are swapped (`0x30/0x28` vs `0x28/0x30`) and the first horizontal clamp
   emits `fld st(0)` one instruction later. Moving the independent position
   zero-initialisation after the `vx` assignment and writing the horizontal
   clamp as an `if` plus one ternary reproduce the reference register roles and
   most of the layout; no instruction is missing.

## Missed-method audit

`blindspots --module CANCLOUDS`: 120 procedures, annotated 20 at start, 0
interior-only, `gap-unexplained: 0` (0 with non-padding bytes), 0 strong
structure-only starts, 1 outside-IDA start (CRT, not game code).
`structure_audit`: module range `0x10001000..0x100017d6` contains only padding;
the 1 code / 9 unclassified spans and 1 outside-IDA start are all in the CRT
range above `0x100037d7`. All 10 module bodies carry markers on their real
starts.
