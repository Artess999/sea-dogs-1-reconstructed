# CANCLOUDS — smoke cloud record

Status: **IN PROGRESS** (2026-12-26). First pass done: 10/10 module bodies
(Accuracy **98.790036%**, Progress **98.790036%**)
implemented and matched, `datacmp` 0 issues, `verexp` empty, both vtables 100,
PE audit clean. `ProcessMessage` is closed at 100.00; one row is open
(`Execute` 87.90), a compiler codegen tie-break (register allocation, stack-slot
order and instruction order), with no statement missing.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.790036%**, Progress **98.790036%**, Implemented 10/10 |
| `datacmp --all` | 3 variables, 0 issues (`s_rand_scale`, `g_texture`, `g_eventData`) |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | ref `0x4872`, ours `0x4862` (16 bytes short) |
| `.rdata` | accepted `0x8bf` on both sides; analysis `0x8df` (debug directory) |
| `.data` | `0xd40` on both sides |
| `.reloc` | `0x5a6` on both sides |
| toolchain | VS6 **SP3** (`0x0b/8447` module object, **one** TU) + RTM `VC98\LIB`, `/ML`; target flag `/Ow`; Rich identical including counts, `COMPILER-MATCH` |

## Inventory

`ref_inventory`: 120 bodies, **10 module**, 110 library, 0 unknown; export
`0x10001000` (`?CreateEntity@@YAPAVEntity@@XZ`, no argument). The module's own
code is the prefix `0x10001000..0x100017d6`; `0x100017e0` is `??2`
(operator new).

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity` (27 B) | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001020 | `Entity::ProcessMessage(dword,dword,dword)`, `ret 0C`, returns 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001030 | shared `Entity` scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001050 | `Entity::Init`, `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001060 | `Entity::ProcessMessage(unsigned char *)`, folded `ret 4`, returns 0 | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x10001070 | `Entity::Realize`, folded `ret 8`, returns 0 | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001080 | `Init(api)` (247 B) | `?Init@CANCLOUDS@@UAEHPAX@Z` | 100 |
| 0x10001180 | `Realize` (draw pass, 312 B) | `?Realize@CANCLOUDS@@UAEJKJ@Z` | 100 |
| 0x100012c0 | `ProcessMessage(unsigned char *)` (235 B) | `?ProcessMessage@CANCLOUDS@@UAEJPAE@Z` | 100 |
| 0x100013b0 | `Execute(delta)` - spawn/update (1063 B) | `?Execute@CANCLOUDS@@UAEJK@Z` | 87.90 |

`CreateEntity` is `new CANCLOUDS` (size `0x47C`); the base vtable at
`0x100060C0` shares the Entity destructor and the three stubs. The derived
`Realize`/`ProcessMessage(unsigned char *)` are out-of-line; the base
`Entity::ProcessMessage(unsigned char *)` and `Entity::Realize` stubs fold into
the shared `ret 4`/`ret 8` bodies.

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
  event; the current accepted/analysis `.data` is `0xd40` like the reference
  and the `GLOBAL` marker at `0x100077e4` matches in `datacmp`.

## Behaviour

- `Init`: remembers `api`, takes the renderer through `v50(2)`/`v59`; bails
  on a null api or renderer; resolves `"coordinator"` (`v42`/`v40`) when the
  id is non-negative; sets `m_0C = 1`, the lifetime budget `100`, zeros the
  offsets, sets the default direction `(1, 0, 0)`, loads `"smoke.tf"` once
  into `g_texture` and clears the flags of all 20 particles.
- `Realize`: sets render states `1B/1, 13/5, 14/2, 0E/0, 07/1, 1A/0, 0F/0`; for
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

- **`ProcessMessage` closed at 100.00.** The target row carries `/Ow`, which
  restores the reference no-alias payload-load schedule (`mov ecx,[eax]; mov
  edx,[eax+4]; add eax,4; ...`) and the node-call register order. The reference
  spills the angle into the dead `head.type` word of the copied message head
  (`[esp+8]`, offset +4 from the 16-byte head frame home) and keeps
  `cos(radius)` in the dead argument slot (`[esp+0x18]`, frame `0x10`); VC6's
  `pack_stack_slots` only reuses a dead slot when `slot.size <= 2*obj.size`, so
  a separate 4-byte local cannot join the 16-byte head slot. `CANCLOUDS_HEAD_STORAGE`
  overlays a `MESSAGE_HEAD head` and a field view with `float angle` at +4 so
  the angle view shares the dead head.type word while keeping the header copy
  and radius-first trig schedule instruction-identical (all 73 instructions
  match; no raw pointer arithmetic or volatile is used).

- **`Execute` 87.90.** Every statement matches; the reference and our code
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
   emits `fld st(0)` one instruction later. Writing the spawn-count check as
   `if (spawned++ >= spawnTarget) break;` keeps the same spawn count (spawned is
   dead after the loop) and raises the row 86.68 -> 87.90 by reproducing the
   reference post-loop scheduling around the increment; the reference still
   increments only on the non-break path.
   Tail type note: the reference converts both the unsigned `counter` and
   `limit` with zero-extended 64-bit qword slots (`mov [esp+0x34],ebx` and
   `mov [esp+0x2c],ebx`, then `fild qword [esp+0x30]`/`fidiv dword [esp+0x28]`),
   which a `dword limit` header (or an unsigned cast in the ratio division)
   reproduces. With that change VC6 spills `spawned` as in the reference, but
   the direction copies remain folded to integer moves and lose the `dirX`/speed
   slot sharing, growing the frame `0x28 -> 0x2c` and lowering the row to
   82.27; it is therefore not kept until the fold/stack-slot residue is solved.
   Compiler-source check: `c2/regalloc/fold_x87_copy_sequences.c` converts the
   adjacent `fld`/`fstp` direction copies to integer moves; a local
   `CVECTOR dir(m_directionX, ...)` produces the surviving `fld`/`fstp` copies
   but in forward order and a 12-byte contiguous local slot, lowering the row.
   No instruction is missing.

## Missed-method audit

`blindspots --module CANCLOUDS`: 120 procedures, annotated 20 at start, 0
interior-only, `gap-unexplained: 0` (0 with non-padding bytes), 0 strong
structure-only starts, 1 outside-IDA start (CRT, not game code).
`structure_audit`: module range `0x10001000..0x100017d6` contains only padding;
the 1 code / 9 unclassified spans and 1 outside-IDA start are all in the CRT
range above `0x100037d7`. All 10 module bodies carry markers on their real
starts.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: CANCLOUDS: acc 98.79->96.74 (d=-2.05) rows=12->12 fc=10->10 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x100012c0 match CANCLOUDS::ProcessMessage:1.0000->CANCLOUDS::ProcessMessage:0.7945
`CANCLOUDS_HEAD_STORAGE` union removed; local `float angle = cursor.PeekFloat(1)` replaces writing angle into dead `MESSAGE_HEAD::type` slot; local register scheduling residue.


## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **98.79%**, Progress **98.79%**, Implemented **10/10**; rows vs `baseline-batchG`: no score regression.
- `CANCLOUDS::ProcessMessage` is back at 1.0 with `CLOUDS_ORIENTATION { float radius; float angle; }` in `CANCLOUDS.h`: the 8-byte local is read sequentially with `PeekFloat(); SkipWords(1); PeekFloat()`, the cursor is aggregate-initialized, and VC6 `join_or_create_stack_slot` places the 8-byte object into the dead 16-byte `MESSAGE_HEAD` stack slot (angle at the reference head.type word), keeping frame `0x10` and the reference trig schedule with no union.


## P5 named constants

- Touched files: `CANCLOUDS.cpp`.
- Replaced fixed-array capacities with named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.
- Review B18-m03 notes that the two reverse loops in `CANCLOUDS.cpp:61,173` still use literal `19` (`CANCLOUDS_PARTICLE_COUNT 20` exists); that source-style follow-up is pending outside these notes.


## Develop cleanup (2027-01-02)

- Reverse particle loops use `CANCLOUDS_PARTICLE_COUNT - 1`; `CANCLOUDS` rebuilds clean.

## Original bug fixes (2027-01-02)

- #241: Added constructor initializing `m_node` to null and reset lookup result before coordinator search, keeping `ProcessMessage` null-safe.
- #242: Constructor initializes `m_windX`/`m_windZ` to zero so particle integration is deterministic without coordinator wind updates.
