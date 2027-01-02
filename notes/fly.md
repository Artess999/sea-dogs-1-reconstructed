# Fly - closed record

Status: **CLOSED** (2026-12-19, second pass). 17 module functions, all
implemented and raw exact: `reccmp --nolib` reads Accuracy **100.00%**,
Progress **100.00%**, Implemented **17/17**; all 17 function rows and all 3
vtables are 100.00%. `datacmp` 0 variables / 0 issues, `verexp` empty, Rich set
identical including counts (`COMPILER-MATCH`). PE structural audit:
`gap-unexplained` 0, no strong structure-only start, and the module code range
`0x10001000..0x100016a0` is clean.

The first pass left two compiler tie-breaks (`FLY::ProcessMessage` 0.8916 and
`FLY::Realize` 0.7243); the second pass closed both to raw 100 by restoring the
original source shape: the `CVECTOR` float constructor, the hoisted payload
cursor, and local computed `x`/`y`/`z` values stored in `x`/`y`/`z` order.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 17/17 |
| rows below 100 | none (all 17 function rows + 3 vtables raw 100) |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` / `.rdata` / `.data` / `.reloc` | `0x4702` / `0x8b9` / `0xd20` / `0x58e` against the reference `0x4702` / `0x8b9` / `0xd20` / `0x592` |
| `build_debug_vc6.py` | `.text 0x4702 bytes on both sides` |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts, `COMPILER-MATCH`, no ref-only/ours-only |
| structure audit | `gap-unexplained` 0, 0 strong structure-only starts, module range clean |

`.text`, accepted `.rdata` and `.data` match the reference sizes exactly.
`.reloc` is four bytes short (`0x58e` vs `0x592`), matching the documented
reference padding/layout tail.

## Inventory

`python tools/recon/ref_inventory.py --target Fly`: 126 bodies, **17 module**,
109 library, **0 unknown**; export `0x10001150`
(`?CreateEntity@@YAPAVEntity@@XZ`, the no-argument factory).

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY` constructor (69 B) | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | Entity scalar deleting destructor (32 B) | `??_EGAME_ENTITY@@UAEPAXI@Z` (`Entity::\`scalar deleting destructor'`) | 100 |
| 0x10001070 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001080 | `ret 8`, returns 0 (folded pair) | `?CreateState@Entity@@UAEKKK@Z` (`Entity::Realize`) | 100 |
| 0x10001090 | `ret 4`, returns 0 (folded 4-way) | `?f2@Entity@@UAEKK@Z` (`Entity::ProcessMessage(unsigned long)`) | 100 |
| 0x100010a0 | `ret 0Ch`, returns 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x100010b0 | `GAME_ENTITY::Init`: `m_flags = 0x10` | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | `ret 4`, returns 0 (folded base `ProcessMessage`/`Execute`) | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x100010d0 | `SetAllValues` (68 B) | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001120 | `SetValue(dword, float)` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | `CreateEntity`: `new 0x47C` | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001180 | FLY scalar deleting destructor (62 B), with the dtor inlined | `??_EFLY@@UAEPAXI@Z` (`FLY::\`scalar deleting destructor'`) | 100 |
| 0x100011c0 | `FLY::Init` (215 B) | `?Init@FLY@@UAEHPAX@Z` (`FLY::Init`) | 100 |
| 0x100012a0 | `FLY::Realize` (220 B), the draw | `?Realize@FLY@@UAEJKJ@Z` (`FLY::Realize`) | 100 |
| 0x10001380 | `FLY::ProcessMessage` (315 B) | `?ProcessMessage@FLY@@UAEJPAE@Z` (`FLY::ProcessMessage`) | 100 |
| 0x100014c0 | `FLY::Execute` (465 B), the swarm update | `?Execute@FLY@@UAEJK@Z` (`FLY::Execute`) | 100 |

Vtables: **0x10006098** `GAME_ENTITY` (11 slots), **0x100060c4** `Entity` (9),
**0x100060e8** `FLY` (11). The base adds `SetValue`/`SetAllValues`; FLY overrides `Init`,
`Execute`, `Realize`, `ProcessMessage` and declares its own destructor.

## Contract facts

- **Object 0x47C.** The shared 0x158 base prefix (id, flags +0x0C, handle +0x10 =
  -1, +0x18 = 1, `0x40` at +0x84, three dwords at +0x104, position +0x140,
  direction +0x14C) and: byte +0x158 (draw allowed), texture +0x15C, particle
  count +0x160, elapsed ms +0x164, squared distance +0x168, 32 `FLY_PARTICLE`
  (+0x16C, stride 0x18, position then three phase coefficients), api +0x46C,
  drawing service +0x470, particle service +0x474, node +0x478.
- **`Init`** stores the api, builds two services with `api->v59(api->v50(2))`
  and `api->v59(api->v50(3))`, takes `api->v75(0)` as the node, sets
  `m_flags = 0x11`, loads `"fly.tf"`, then count = 0, flag = 1, time = 0. Every
  step null-checks and returns 0. Using the `m_api` member (not the parameter)
  for both service builds is what reproduces the reference register use
  (`ecx` for the api, `edi` for the vtable); the parameter form scored 0.6429.
- **`ProcessMessage`** returns -1 on a null message. For `head.type == 0x0E` it
  copies three floats from +0x10 into the position, sets the direction to
  (0,1,0), initialises the 32 particles (all three position fields to m_pos.x,
  then three `rand() * 2pi / 32767` phase coefficients) and spawns through
  `SERVICE::v01("fly", {x, z, z}, 1)`.
- **`Execute`** always passes: the flag byte `m_drawAllowed` at +0x158 is set to 1, the squared
  xz distance to the node goes to +0x168 (clearing the flag at >= 12.0), within
  1.0 it spawns when the count is negative, outside it frees (`v03(count, 0)`)
  and sets the count to -1, then returns -1 while the count is 0. Each particle
  is moved by
  `x = (sin(a*0.4*0.001) + sin(c*0.001)) * 0.1 + px` (y with b/a and cos, z with
  c/b), where `t = (float)m_time`, `a = t*c0`, `b = t*c1`, `c = t*c2`. The
  intermediates must be **float** (a `double` local forces a frame pointer and
  the row drops from ~0.53 to 0.49).
- **`Realize`** returns -1 unless `m_count` is non-zero **and** the flag is set (one
  combined `if (!m_count || !m_drawAllowed) return -1;` - split checks duplicate the
  epilogue and score 0.9150). Then the five state calls `(0x0F,0)`, `(0x1B,1)`,
  `(0x13,0x0A)`, `(0x14,2)`, `(0x0E,0)`, 32 `v11(x, y, z, 0.02f, texture, 1.0f,
  1, 1, 0)` draws and `(0x0E,1)`, `(0x1B,0)`.
- **The destructor is declared inline in the class**: its cleanup
  (`if (m_count > 0) v03(m_count, 0)`) is inlined into the deleting destructor
  (62 B). An out-of-line `~FLY` adds a separate body and shifts every later
  address by 0x20.

## Closure notes

- **All vector fields and locals use the original common `CVECTOR`**
  (`COMMON_H/cvector.h`); the `v75(0)` `ENGINE_CAMERA_RECORD` node position
  (`m_vecA`) is copied into a local `CVECTOR` and the local centre vectors are
  `CVECTOR`, and the sound position reads `centre.v`.

- **`CVECTOR` has the original float constructor.** Adding
  `CVECTOR(float ax, float ay, float az)` (plus an empty default constructor)
  and constructing `CVECTOR centre(m_pos[0], m_pos[2], m_pos[2]);` in both
  `ProcessMessage` and `Realize` reproduces the reference x87
  `fld dword`/`fstp dword` sequence and latency-slot `mov ecx`/`lea eax`
  scheduling. Plain `float centre[3]` assignments compiled to integer `mov`s.
- **`ProcessMessage` hoists the payload cursor before the type check.**
  `FLY_MESSAGE_CURSOR cursor; cursor.words = &message->reserved;` before
  `if (head.type == 0x0E)` makes VC6 compute `add eax,0x10` once before the head
  copy, matching the reference `mov ecx,[eax]` / `add eax,4` walk.
- **`Execute` computes local `y`/`z`/`x` before storing them.** The loop keeps
  the reference order (`y`, `z`, `x` computations, then stores `x`, `y`, `z`),
  which forces the reference frame `0x14` and the `t` spill to the argument
  slot. Writing directly to `m_particles[i].y/z/x` kept `t` in `x87` and shrank
  the frame to `0x10`.
- **The `0.1` multiplier is the float literal `0.1f`.** The left side of the
  multiply is double (`sin + cos`), so `0.1f` promotes to the reference qword
  constant `0.10000000149011612` at `0x10006130`; plain `0.1` emits a different
  double constant.
- The destructor stays inline in the class body (see Gotchas), and `Realize`, `Init`
  and all base rows remain raw 100.

## Gotchas

- **String-pooling of identical literals** is not the only folding trap: VC6
  also constant-folds `rand() * 2pi * (1/32767)` into `rand() * 0.00019175...`
  when written as one expression. The reference keeps two `fmul qword`; a
  `double phase = rand() * 6.28318530718;` intermediate (used once) reproduces
  it, as a probe TU with `/FA` confirmed.
- **`||` shares the return block.** `if (!m_count || !m_drawAllowed) return -1;` gives
  the single `or eax,-1; ret 8` epilogue the reference has; two separate `if`s
  duplicate it.
- **The constructor/destructor split matters.** FLY's destructor has real
  cleanup, and the reference inlines it into the deleting destructor, so it must
  be defined in the class body. The base (`GAME_ENTITY`) is the same 0x158 frame
  FAKEL and MARKER use; all ten base bodies score 100 unchanged.
- **One IDA coverage gap needs a note.** `coverage.before` marks
  `0x10001179..0x100011c0` "unexplained" (7 bytes of 0x90 alignment padding
  after CreateEntity plus the deleting destructor at 0x10001180). The catalogue
  mentions the address with its evidence, which closes `gap-unexplained`.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `Fly.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `Fly.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Original bug fixes (2027-01-02)

- #216: added FLY constructor initializing sound/particle/API fields and guarded destructor ControlSound with m_count > 0 && m_particleService.
- #217: particle initialization uses m_pos.x/y/z for x/y/z respectively.
- #218: sound centre vectors use (m_pos.x, m_pos.y, m_pos.z) in ProcessMessage and Execute.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
