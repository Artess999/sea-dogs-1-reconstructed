# Fly - first round record

Status: **IN PROGRESS** (2026-12-13). 17 module functions, all implemented,
`reccmp --nolib` reads Accuracy **97.74%**, Progress **97.74%**, Implemented
**17/17**. `datacmp` 0 variables / 0 issues, `verexp` empty, three vtables 100,
Rich set identical including counts (`COMPILER-MATCH`). PE structural audit:
`gap-unexplained` 0, no strong structure-only start, no `code`/`unclassified`
span in `0x10001000..0x100016a0`.

Two rows are compiler tie-breaks: `FLY::ProcessMessage` 0.8916 and
`FLY::Realize` 0.7243. `FLY::f4`, `FLY::Init` and the whole base layer are
exact. The target row carries `/Ow`, which raised Accuracy 97.55 -> 97.74.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **97.74%**, Progress **97.74%**, Implemented 17/17 |
| rows below 100 | `FLY::ProcessMessage` 0.8916, `FLY::Realize` 0.7243 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` / `.rdata` / `.data` / `.reloc` | `0x46e2` / `0x8b9` / `0xd20` / `0x58e` against the reference `0x4702` / `0x8b9` / `0xd20` / `0x592` |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts, `COMPILER-MATCH`, no ref-only/ours-only |
| structure audit | `gap-unexplained` 0, 0 strong structure-only starts, module range all `padding`/instruction |

The `.text` size is `0x20` short: `Realize` compiles to `0x1b1` instead of
`0x1d1` because the reference spills the phase time and two products to three
stack slots (frame `0x14`) where ours keeps the phase in the FPU and spills
nothing (frame `0xc`). `.rdata`, `.data` and the Rich table match exactly, so
the constant set is the reference set.

## Inventory

`python tools/recon/ref_inventory.py --target Fly`: 126 bodies, **17 module**,
109 library, **0 unknown**; export `0x10001150`
(`?CreateEntity@@YAPAVEntity@@XZ`, the no-argument factory).

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `FLY_BASE` constructor (69 B) | `??0FLY_BASE@@QAE@XZ` | 100 |
| 0x10001050 | Entity scalar deleting destructor (32 B) | `??_GFLY_BASE@@UAEPAXI@Z` | 100 |
| 0x10001070 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001080 | `ret 8`, returns 0 (folded pair) | `?CreateState@Entity@@UAEKKK@Z` (survivor) | 100 |
| 0x10001090 | `ret 4`, returns 0 (folded 4-way) | `?Execute@Entity@@UAEKK@Z` (survivor) | 100 |
| 0x100010a0 | `ret 0Ch`, returns 0 | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100010b0 | `FLY_BASE::Init`: `m_flags = 0x10` | `?Init@FLY_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | `ret 4`, returns 0 (folded pair) | `?Realize@FLY_BASE@@UAEKK@Z` (survivor) | 100 |
| 0x100010d0 | `Set6` (68 B) | `?Set6@FLY_BASE@@UAEKKKKKKK@Z` | 100 |
| 0x10001120 | `SetValue(dword, float)` | `?SetValue@FLY_BASE@@UAEKKM@Z` | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?f4@FLY_BASE@@UAEKKK@Z` | 100 |
| 0x10001150 | `CreateEntity`: `new 0x47C` | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001180 | FLY scalar deleting destructor (62 B), with the dtor inlined | `??_EFLY@@UAEPAXI@Z` | 100 |
| 0x100011c0 | `FLY::Init` (215 B) | `?Init@FLY@@UAEKPAX@Z` | 100 effective |
| 0x100012a0 | `FLY::f4` (220 B), the draw | `?f4@FLY@@UAEKKK@Z` | 100 |
| 0x10001380 | `FLY::ProcessMessage` (315 B) | `?ProcessMessage@FLY@@UAEKPAUMESSAGE@@@Z` | 86.75 |
| 0x100014c0 | `FLY::Realize` (465 B), the swarm update | `?Realize@FLY@@UAEKK@Z` | 53.33 |

Vtables: **0x10006098** `FLY_BASE` (11 slots), **0x100060c4** `Entity` (9),
**0x100060e8** `FLY` (11). The base adds `SetValue`/`Set6`; FLY overrides `Init`,
`Realize`, `f4`, `ProcessMessage` and declares its own destructor.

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
- **`Realize`** always passes: the flag byte at +0x158 is set to 1, the squared
  xz distance to the node goes to +0x168 (clearing the flag at >= 12.0), within
  1.0 it spawns when the count is negative, outside it frees (`v03(count, 0)`)
  and sets the count to -1, then returns -1 while the count is 0. Each particle
  is moved by
  `x = (sin(a*0.4*0.001) + sin(c*0.001)) * 0.1 + px` (y with b/a and cos, z with
  c/b), where `t = (float)m_time`, `a = t*c0`, `b = t*c1`, `c = t*c2`. The
  intermediates must be **float** (a `double` local forces a frame pointer and
  the row drops from ~0.53 to 0.49).
- **`f4`** returns -1 unless `m_count` is non-zero **and** the flag is set (one
  combined `if (!m_count || !m_158) return -1;` - split checks duplicate the
  epilogue and score 0.9150). Then the five state calls `(0x0F,0)`, `(0x1B,1)`,
  `(0x13,0x0A)`, `(0x14,2)`, `(0x0E,0)`, 32 `v11(x, y, z, 0.02f, texture, 1.0f,
  1, 1, 0)` draws and `(0x0E,1)`, `(0x1B,0)`.
- **The destructor is declared inline in the class**: its cleanup
  (`if (m_count > 0) v03(m_count, 0)`) is inlined into the deleting destructor
  (62 B). An out-of-line `~FLY` adds a separate body and shifts every later
  address by 0x20.

## Residues

1. **`FLY::ProcessMessage` 0.8916.** The head copy, the position store and the
   particle init match; the differences are the pinned `values` pointer (the
   reference advances the message pointer once and reuses `[eax]`, ours folds
   the member offset into the first load) and the scheduling of the particle
   loop setup (`lea edi,[esi+170h]; mov ebx,0x20` is hoisted in ours).
2. **`FLY::Realize` 0.7243 (was 0.5333).** Four source-shape errors were found
   and fixed; only the FPU spill schedule of the 32-particle loop is left.
   - **The coefficient mapping was rotated.** The three phase coefficients sit
     at +0x178 (k0), +0x17C (k1), +0x180 (k2), and the reference uses
     `x = sin(t*k1*0.4*0.001) + sin(t*k0*0.001)`,
     `y = sin(t*k2*0.5*0.001) + cos(t*k1*0.001)`,
     `z = sin(t*k0*0.6*0.001) + sin(t*k2*0.001)` - a cyclic permutation, not
     `x` from k0, `y` from k1, `z` from k2. Writing the obvious mapping is a
     different animation even though it scores higher on alignment.
   - **The branch order was reversed.** `if (m_dist2 >= 1.0f) { free; count =
     -1; } else if (m_count < 0) { spawn; }` makes the far branch the
     fall-through and the near branch the `jne` target, as the reference has it.
   - **The loop constants must keep their types.** `t*c*0.4f*0.001` (float then
     double) leaves the two `fmul`s and the `.rdata` set the reference has;
     `0.4 * 0.001` with plain doubles is folded into one `0.0004` constant.
   - **The order of the temporaries matters.** The reference computes
     `c = t*k2` and `b = t*k1`, evaluates **y**, then computes
     `a = t*k0` and evaluates z and x; the three assignments are written y, z,
     x. Declaring all three up front, or writing x first, changes the FPU
     pressure and moves the row down (0.607-0.635 against 0.716). The spills
     are the reference's: ours puts `c` in the reused argument slot and `b` in
     `[esp+4]`, the reference puts `t` in the argument slot and the two
     products in `[esp+4]`/`[esp+8]`, which is why its frame is `0x14` and ours
     `0x10`. Every reference instruction has a counterpart, the arithmetic and
     the constants match and `.rdata` is identical.

## Gotchas

- **String-pooling of identical literals** is not the only folding trap: VC6
  also constant-folds `rand() * 2pi * (1/32767)` into `rand() * 0.00019175...`
  when written as one expression. The reference keeps two `fmul qword`; a
  `double phase = rand() * 6.28318530718;` intermediate (used once) reproduces
  it, as a probe TU with `/FA` confirmed.
- **`||` shares the return block.** `if (!m_count || !m_158) return -1;` gives
  the single `or eax,-1; ret 8` epilogue the reference has; two separate `if`s
  duplicate it.
- **The constructor/destructor split matters.** FLY's destructor has real
  cleanup, and the reference inlines it into the deleting destructor, so it must
  be defined in the class body. The base (`FLY_BASE`) is the same 0x158 frame
  FAKEL and MARKER use; all ten base bodies score 100 unchanged.
- **One IDA coverage gap needs a note.** `coverage.before` marks
  `0x10001179..0x100011c0` "unexplained" (7 bytes of 0x90 alignment padding
  after CreateEntity plus the deleting destructor at 0x10001180). The catalogue
  mentions the address with its evidence, which closes `gap-unexplained`.
