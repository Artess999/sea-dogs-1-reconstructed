# exp_piece - flying explosion piece entity

Status: **IN PROGRESS** (2026-12-14). First pass done: **15/15** module bodies
implemented and matched, `datacmp` 0 variables / 0 issues, `verexp` empty, all
three vtables 100, Rich set identical (`COMPILER-MATCH`), PE audit clean in the
module range. Twelve rows are exact; the three open rows (`Init` 95.79,
`ProcessMessage` 96.21, `Realize` 60.83) are compiler generation residuals with
no missing statement, call or handler. `Realize` is written through inline
`EXP_VEC` struct operators (the reference's vector temp-copy shape): it now
matches the reference's 337-instruction count and most blocks instruction for
instruction, with the remainder stack-slot/layout and compare/scheduling
tie-breaks.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **96.86%**, Progress **96.86%**, Implemented 15/15 (raw sum 14.528359, effective sum 14.528359) |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | ref `0x4b82`, ours `0x4b92` (0x10 long) |
| `.rdata` | ref `0x8b2`, ours `0x8b2` (same size, constant order/duplicate differs, see Residues) |
| `.data` | `0xda0` on both sides; module string blocks equal in order and bytes |
| `.reloc` | ref `0x5c0`, ours `0x5bc` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **two** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`; Rich identical including counts, `COMPILER-MATCH` |
| analysis parity | `.text` `0x4b92` on both accepted and analysis builds |

## Inventory

`ref_inventory`: 125 bodies, **15 module**, 110 library, **0 unknown**; export
`0x10001150` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). The module's own code is the
prefix `0x10001000..0x10001af9`; `0x10001b00` is `??3` (operator delete).
The module links two translation units (`0x0b/8447` x2): `BASE.cpp` first (base
class and export) and `exp_piece.cpp` second (derived class).

| ref address | body | catalogue symbol / our symbol | row |
|---|---|---|---|
| 0x10001000 | `EXP_PIECE_BASE::EXP_PIECE_BASE` (69 B) | `??0EXP_PIECE_BASE@@QAE@XZ` | 100 |
| 0x10001050 | `mov eax,1; ret 4` (Entity default Init) | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001060 | folded `xor eax,eax; ret 8` | `?CreateState@Entity@@UAEKKK@Z` (row displays `Entity::f4`) | 100 |
| 0x10001070 | folded `xor eax,eax; ret 4` | `?LoadState@Entity@@UAEKK@Z` (row displays `Entity::ProcessMessage`) | 100 |
| 0x10001080 | `xor eax,eax; ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001090 | shared Entity scalar deleting destructor | `??_GEXP_PIECE_BASE@@UAEPAXI@Z` (PDB public survivor) | 100 |
| 0x100010b0 | base `Init`: `m_flags = 0x10; return 1` | `?Init@EXP_PIECE_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | six stores to `+0x140` | `?Set6@EXP_PIECE_BASE@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | `m_value[index] = value` | `?SetValue@EXP_PIECE_BASE@@UAEKKM@Z` | 100 |
| 0x10001130 | `xor eax,eax; ret 4` (folded base Realize/ProcessMessage) | `?ProcessMessage@EXP_PIECE_BASE@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?f4@EXP_PIECE_BASE@@UAEKKK@Z` | 100 |
| 0x10001150 | `CreateEntity`: `new EXP_PIECE` (0x19C), base ctor, derived vptr | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001180 | derived `Init(api)` (688 B) | `?Init@EXP_PIECE@@UAEKPAX@Z` | 95.79 |
| 0x10001430 | derived `ProcessMessage` (464 B) | `?ProcessMessage@EXP_PIECE@@UAEKPAUMESSAGE@@@Z` | 96.21 |
| 0x10001600 | derived `Realize(delta)` (1273 B) | `?Realize@EXP_PIECE@@UAEKK@Z` | 60.83 |

Three tables, contiguous at `0x10006098`, `0x100060c4`, `0x100060e8`:
**EXP_PIECE_BASE** (11 slots: Entity's 9 plus `SetValue`/`Set6`), **Entity**
(9 slots) and **EXP_PIECE** (11 slots: inherited destructor, Init, Realize,
f4, ProcessMessage, SetValue/Set6). All three tables are 100%.

## Object layout (0x19C)

`EXP_PIECE_BASE` (0x158 bytes) has the same shape as the SPYGLASS/ITEM bases:

```
+0x004  m_id / +0x008 m_8 / +0x00C m_flags (0x10 base Init, 0x12 derived Init)
+0x010  long m_handle (ctor -1; v06 result)
+0x014  m_14 / +0x018 m_18 (ctor 1) / +0x020 m_20 / +0x034 m_34
+0x084  m_quad[16] (0x40), zeroed by the base ctor
+0x104  m_104[3] (0x0C), zeroed
+0x140  float m_value[6] (0x18), the SetValue/Set6 array:
        [0..2] position x/y/z, [3..5] orientation angles
```

`EXP_PIECE` fields after the base:

```
+0x158  VAPI *m_api
+0x15C  SERVICE *m_service             context 2 (v59(v50(2)))
+0x160  float m_vx, +0x164 m_vy, +0x168 m_vz  velocity
+0x194  long m_fire                   "fire" entity handle (-1 when none)
+0x198  long m_timer                  lifetime counter, decremented by delta
```

`EXP_NODE` is the object `VAPI::v40` resolves to: id at `+0x20`, six
floats at `+0x140..+0x154`. `EXP_PIECE` is 0x19C bytes.

## Interface slots

| offset | slot | use |
|---|---|---|
| API 0x18 | v06 | `v06(1, "particleN.clf")` model load, returns handle |
| API 0x88 | v34 | thiscall `v34(name, 40, parent)` - creates the child effect, returns handle |
| API 0x8C | v35 | thiscall `v35("fire", 40, 0)` - ProcessMessage child creation |
| API 0xA0 | v40 | resolve handle to `EXP_NODE *` |
| API 0xB4 | event (cdecl) | `(api, 0x0C, 0, (word)m_id, 0)` - remove/unregister notification |
| API 0xB8 | event (cdecl) | `(api, 0x0E, target, 0, "lfff", long, double, double, double)` |
| API 0xBC | event (cdecl) | same cdecl event shape: `"lfff"` or `"ff"` with double args |
| API 0xC8 | v50 | context kind 2 (renderer) |
| API 0xEC | v59 | context object -> `SERVICE *` |
| SERVICE 0x80 | v32 | float trace/collision call `(oldPos, newPos, &probe x3, out, 24, info)`; returns fraction in ST0 and fills the 6-float `out` block (normal at [0..2], surface value at [3]) |

`service.h` gained the real `v32` signature; `vapi.h` gained `v34(char*,dword,
dword)` (thiscall returning a handle).

## Behaviour

- **CreateEntity** (`0x10001150`): `operator new(0x19C)`, calls the
  `EXP_PIECE_BASE` constructor, stores the derived vtable.
- **Base methods**: ctor zeroes `+0x84` (0x40), `+0x104` (0x0C), `+0x140`
  (0x18), sets `m_18 = 1` and `m_handle = -1`; `Init` sets `m_flags = 0x10`;
  `Set6`/`SetValue` write the six-float block; `Realize`/`ProcessMessage`
  return 0 (folded `ret 4`), `f4` returns 1 (`ret 8`).
- **`Init`** (`0x10001180`): stores `m_api`, rejects null; gets
  `m_service = v59(v50(2))`, rejects null; builds the 5x256-byte local name
  table `"particle0.clf".."particle4.clf"`; sets `m_flags = 0x12`,
  `m_vx = m_vy = m_vz = 0`; picks `index = (rand() * 5 - 5) / 32767` and
  loads `m_handle = v06(1, names[index])`, returns 0 on `-1`; sets
  `m_value[1] = 1.0f` (position y), `m_value[3] = m_value[4] = m_value[5] =
  rand() * 0.000030518509f` around `m_fire = -1`; sets `m_timer = rand() *
  8000 / 32767`; returns 1.
- **`ProcessMessage`** (`0x10001430`): null returns 0; copies the 0x10-byte
  message head; only type `0x0E` acts (otherwise returns 1):
  `m_34 = values[0]`; `memcpy(m_value, &values[1], 0x18)`; reads `scale` and
  `spread` from payload dwords 7/8; computes `c1/s1 = cos/sin(m_value[4])`,
  `c2/s2 = cos/sin(m_value[3])`; sets
  `m_vx = (rand()*spread*C + c2*s1) * scale`,
  `m_vy = (rand()*spread*C - s2) * scale`,
  `m_vz = (rand()*spread*C + c2*c1) * scale` with `C = 0.000030518509f`. On
  `rand() & 1`, creates `m_fire = v35("fire", 40, 0)`, emits `0xB8`
  `(api,0x0E,m_fire,0,"lfff",m_id, double(m_value[0]) x3)` and, if the handle
  is valid and `v40` resolves, writes `node->x = 0.05f`, `node->m_ownerId =
  m_id`, `node->y = node->z = node->rotX = 0.0f`, `node->rotY = 1.0f`,
  `node->rotZ = 0.0f`. Returns 1.
- **`Realize`** (`0x10001600`): `dt = (float)delta * 0.001f`; decrements
  `m_timer` by delta; `m_vy -= dt * 0.5f`; reads `vx/vy/vz`; computes
  `speed = sqrt(vx*vx + vy*vy + vz*vz)` (evaluated vz/vy/vx order) and
  `half = speed*0.5`; if `half < 0.02f && timer > -1000000` sets timer to
  `-1000000`; `v8 = half * dt`; advances `m_value[3] += v8`,
  `m_value[4] += 2*v8`, `m_value[5] += 4*v8`; builds old/new positions and the
  6-float output block; sets info `{m_34, -1}` and calls `m_service->v32`.
  Let `t = (float)result`. If `t <= 1.0f`: computes the collision point by
  scaling the old->new delta by `t`, scales `speed` clamp factor
  `0.6/speed` (or `0.8` when `speed < 0.6`); when `speed > 1.0f` applies `t`
  again to the collision delta and emits `0xBC` `(api,0x0E,0,0,"lfff",
  (long)out[3], double(px),double(py),double(pz))` then `v34("fire",40,handle)`.
  Reflects the velocity about `out[0..2]`:
  `dot = out[2]*vz*f + out[1]*vy*f + out[0]*vx*f`,
  `vel' = vel*f - 2*out*dot`, stores `m_vx/m_vy/m_vz`, and offsets the
  collision point by `vel' * 0.01f`. After the branch, if `pos.y < 0.0f ||
  m_timer < -1004000` emits `0xB4(api,0x0C,0,(word)m_id,0)`, `0xBC "ff"`
  with `(double)m_value[0],(double)m_value[2]`, and `v34("fountain",40,handle)`.
  If `pos.y < 0.0f || m_timer < 0` and `m_fire != -1`, emits `0xB8` `(api,
  0x0E,m_fire,0,"lfff",-1, double m_value[0..2])` and clears `m_fire = -1`.
  Stores `pos` back to `m_value[0..2]` and returns 1.

## Data

Target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` disable `/O2`'s `/Gf`
string pooling so repeated literals stay separate and match the reference
`.data` order/bytes (`particle0.clf..particle4.clf`, `fire`, `lfff`, `lfff`,
`fire`, `ff`, `fountain`, `lfff` at `0x10007030..0x100070b3`). `.data` is
`0xda0` on both sides. `.rdata` size is also equal (`0x8b2`), but the module
constant pool order differs: the reference keeps two separate copies of
`0.000030518509f` (Init `0x10006114` and ProcessMessage `0x10006118`), while
our identical literal is shared/pooled and the remaining float constants are
emitted in a different order. The reference `_rand` (`0x10001b69`) and `__ftol` (`0x10001b88`) bodies carry `LIBRARY` markers with our PDB names so the call targets compare by symbol; without them the calls rendered as `<OFFSET21>` against our `_rand`/`__ftol` and the score was 95.47. No global needs a `GLOBAL` marker (`datacmp` 0).

## Residues

1. **`Init` 95.79.** All statements, calls, strings and register/stack values
   match. The reference interleaves the four field stores (`m_flags = 0x12`,
   `m_vx/m_vy/m_vz = 0`) inside the aggregate initialization of the 5x256 name
   array; ours emits them after the array. The `v06` vtable load (`mov edi,
   [edx]` before `_rand`) is scheduled after `_rand` on our side and the index
   base is formed in `edx` instead of `ecx`. Instruction ordering only.
2. **`ProcessMessage` 96.21.** All statements, trig calls, random calls,
   events, node stores and return paths are present. The message-head copy and
   the type test branch layout differ (our head fields land in slightly
   different stack slots, and the node field stores reorder `node->m_140` with
   the `m_id` load); the `rand()&1` path and both event calls match. The
   constant at `.rdata` `0x10006118` is shared with `Init` on our side.
3. **`Realize` 60.83.** Rewriting the body with `EXP_VEC` struct locals and
   inline `+`/`-`/`*` operators reproduces the reference's vector temp-copy
   shape and its 337-instruction count (8 calls, 40 pushes, 19 `fadd`, 29
   `fmul`, 1 `fild`, 1 `fsqrt`, 1 `fdiv`, 9 `sub`, 3 `cmp`); the collision
   vector block matches instruction for instruction once stack offsets are
   normalised. Remaining differences: our frame is `0x7c` against `0x6c`
   because VC6 keeps three 12-byte expression-temp structs where the reference
   reuses two plus the `out[4..5]` tail, and keeps `factor` in its own 4-byte
   slot while the reference reuses the speed slot for factor/dot; the x87
   reflection multiplication order, the `0.6/speed` `fdiv` operand form, the
   two `fcom`/`fcomp` probes and the velocity prologue store schedule differ by
   a few positions. No reference instruction lacks a semantic counterpart.
4. **Folded stubs / section sizes.** Our folded Entity stubs link in the order
   `f5` (`0x10001050`), ret-4 zero (`0x10001060`), ret-8 zero (`0x10001070`),
   scalar deleting destructor (`0x10001080`), `Init` (`0x100010a0`) against
   the reference's `Init` (`0x50`), ret-8 zero (`0x60`), ret-4 zero (`0x70`),
   `f5` (`0x80`), destructor (`0x90`). Reccmp matches by catalogue symbol and
   all rows/vtables are 100; `.text` is `0x4b92` against `0x4b82`, `.reloc`
   `0x5bc` against `0x5c0`. `.rdata` constant pool order/duplicate also differs
   as described above; `.data` bytes/order match.

## Missed-method audit

`blindspots --module exp_piece`: 125 procedures, annotated 21 at start, 0
interior-only, 104 blind, `gap-unexplained: 0` (**0 with non-padding bytes**),
0 strong structure-only starts, 1 outside-IDA start (0 strong), Ghidra 103
same-start. `structure_audit --module exp_piece`: every unexplained span starts
in the CRT range (`0x10003ad7..0x10005b82`); the single `code` span is the CRT
body at `0x10005891`. The module range `0x10001000..0x10001af9` has no
unexplained span outside padding/data; all 15 module bodies carry markers on
their real starts.
