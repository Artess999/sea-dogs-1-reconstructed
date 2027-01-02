# FALL - first pass record

Status: **IN PROGRESS** (2026-12-27). First pass done: **15/15**
catalogued module bodies implemented and matched
(`Implemented == function_count`); `datacmp` **0 variables / 0 issues**;
`verexp` empty; all three vtables 100%; Rich `COMPILER-MATCH`; PE structural
audit clean in the module range. Fourteen function rows and all three tables
are exact (100.00%); the only open row is `FALL::Execute` (catalog symbol
`?Execute@FALL@@UAEKK@Z`, noted earlier as `FALL::Realize`) **56.62%** (raw;
all reference calls, fields, branches and arithmetic operations have analogs,
the remaining gap is compiler stack-slot/source-temporary materialisation and
x87 scheduling).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **97.11%**, Progress **97.11%**, Implemented **15 / 15** (`function_count` 15) |
| exact rows | 14/15 functions at 100.00% + 3 vtables 100%; open row `FALL::Execute` 0.5662 |
| `reccmp-datacmp --all --verbose` | **0 variables, 0 issues**; the six module strings are direct literals catalogued as `STRING` markers at `0x1000a030..0x1000a05f` |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%** (`GAME_ENTITY` `0x100090a0`, `Entity` `0x100090cc`, `FALL` `0x100090f0`) |
| `.text` | ref **0x7522**, accepted/analysis **0x7502** (-0x20) |
| `.rdata` | ref **0x9fd**, accepted **0x9fd** (equal size; analysis `0xa0d` = +0x10 debug directory) |
| `.data` | ref/accepted/analysis **0x1060** (reference module strings `sea`, `island`, `fort`, `model`, `alphablender`, `l` at `0x1000a030..0x1000a05f`, catalogued as `STRING` markers; accepted literals fill the same-size `.data` in compiler emission order) |
| `.reloc` | ref **0x782**, accepted/analysis **0x77e** (-4) |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects x2) + RTM `VC98\LIB`, `/ML /GX-`; target flag **`/Ow`**; Rich **COMPILER-MATCH**, all 7 entries and counts identical |
| analysis parity | `.text 0x7502` bytes on both sides (`build_debug_vc6.py --target FALL --skip-build`) |
| structure audit | module range `0x10001000..0x1000257f` contains no `code`/`unclassified` span and no strong structure-only start; first audit span is CRT at `0x10002609`; `blindspots`: `gap-unexplained: 1` (0 with non-padding bytes), 0 strong structure-only starts, 1 outside-IDA start (0 strong), Ghidra 128 same-start / 0 Ghidra-only, 154 IDA starts reached / 156 confirmed |

`FALL::Execute` improved 50.88% (Accuracy 96.73%) to 56.62% (Accuracy 97.11%)
by matching the original source constructs: the half extents are the shared
`CVECTOR m_size` member at `+0x11C`, the squared extent denominator and the
collision extent length use `~m_size` (so VC6 does not CSE the repeated scalar
extent-length expression across the grid force terms), `upAxis` is a named
`CVECTOR`, and the collision reflection declares the velocity/reflected
component directions in reference evaluation order. The remaining gap is
compiler FPU/stack-slot tie-break; `/Ow` is required for the matching
stack-slot / scheduling behaviour.

## Inventory and catalogue

`ref_inventory.py --target FALL`: **222** bodies, **15 module**, **207
library**, **0 unknown**; export `0x10001150` is
`?CreateEntity@@YAPAVEntity@@PAD@Z` (takes the ignored `char *`). The module
code prefix is `0x10001000..0x1000257f`; the first library body is `??3` at
`0x10002580`.

The catalogue marks all 15 module bodies, 9 LIBRARY markers (`??3`, `__fpmath`,
`__cfltcvt_init`, `??2`, `__CIpow`, `_pow`, `__CRT_INIT@12`,
`__DllMainCRTStartup@12` at the inventory's `DllEntryPoint` address, and
`_DllMain@12`), 6 `STRING` markers, and the 3 VTABLE markers.
`ref_inventory --check-catalogue reccmp\annotations\FALL.cpp` reports no missing
module body; the review list is exactly the 9 library markers.
`annotations_lint.py reccmp\annotations\FALL.cpp` is clean.

The catalogue uses the PDB survivor names for the folded Entity/base COMDATs:
`?Realize@Entity@@UAEJKJ@Z` at `0x10001050`, `?Init@Entity@@UAEHPAX@Z` at
`0x10001060`, `?ProcessMessage@Entity@@UAEJPAE@Z` at `0x10001070`,
`?ProcessMessage@Entity@@UAEJKKK@Z` at `0x10001080`; the shared scalar
deleting destructor is `??_EFALL@@UAEPAXI@Z` (report `Entity::scalar deleting
destructor`).

| ref address | size | body | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 69 | `GAME_ENTITY` ctor: vptr, zero 0x84/0x104/0x140 blocks, `m_18=1`, `m_10=-1` | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | 5 | folded Entity `ret 8` zero stub | `?Realize@Entity@@UAEJKJ@Z` (`Entity::Realize`) | 100 |
| 0x10001060 | 8 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001070 | 5 | folded Entity `ProcessMessage(unsigned char *)` | `?ProcessMessage@Entity@@UAEJPAE@Z` (`Entity::ProcessMessage(unsigned char *)`) | 100 |
| 0x10001080 | 5 | folded Entity `ProcessMessage(dword, dword, dword)` | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x10001090 | 32 | shared Entity/FALL scalar deleting destructor | `??_EFALL@@UAEPAXI@Z` (report `Entity::scalar deleting destructor`) | 100 |
| 0x100010b0 | 15 | `GAME_ENTITY::Init`: `m_flags=0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | 5 | folded base `ProcessMessage` (`ret 4`, 0) | `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x100010d0 | 68 | `GAME_ENTITY::SetAllValues`: six dwords into `m_values.u[0..5]` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001120 | 23 | `GAME_ENTITY::SetValue`: `m_values.f[index]=value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001140 | 8 | `GAME_ENTITY::Realize`: `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | 41 | `CreateEntity`: `new FALL` (`0x18C`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001180 | 140 | `FALL::Init`: store api, ctx-2 service `v59(v50(2))`, flags 0x11, zero `m_vec3` | `?Init@FALL@@UAEHPAX@Z` (`FALL::Init`) | 100 |
| 0x10001210 | 4841 | `FALL::Execute`: neighborhood query, position/velocity integration, 4x4x4 sea/terrain force grid, target scan and collision trace, sink fade/delete | `?Execute@FALL@@UAEJK@Z` (`FALL::Execute`) | **56.62** |
| 0x10002500 | 117 | `FALL::ProcessMessage`: type 0x0E copies 8 payload dwords through a dword pointer walk | `?ProcessMessage@FALL@@UAEJPAE@Z` (`FALL::ProcessMessage`) | 100 |

Two module TUs: `a_base.cpp` (`GAME_ENTITY` ctor/methods; shared Entity inline
stubs as COMDAT) and `b_fall.cpp` (`CreateEntity`, derived `Init`/`Execute`/
`ProcessMessage`, six direct `.data` string literals, static inline vector
helpers).

## Object and interface layout

`GAME_ENTITY : Entity` (0x158 bytes): `+0x004 m_04`, `+0x008 m_08`,
`+0x00C m_flags`, `+0x010 m_10` (ctor -1), `+0x014 m_14`, `+0x018 m_18`
(ctor 1), `+0x084 float m_matrix[16]` (zeroed), `+0x104 dword m_104[3]`
(zeroed), `+0x11C CVECTOR m_size`, `+0x140 union m_values`
(`f[6]`/`u[6]` for `SetValue`/`SetAllValues`, with `GetPos`/`SetPos` and
`GetVel`/`SetVel` CVECTOR accessors preserving the reference payload).

`FALL : GAME_ENTITY` (0x18C bytes): `+0x158 dword m_state`, `+0x15C float m_15C`,
`+0x160 m_velocity`, `+0x16C m_angularVelocity`, `+0x178 unk_vec3`, `+0x184 VAPI *m_api`,
`+0x188 SERVICE *m_service`.

The shared `VAPI` interface keeps the VAPI vtable spacing (slots
`+0x14`, `+0x37`, `+0x40`, `+0x42`, `+0x50`, `+0x59`, `+0x85` have real
signatures; `+0xB4/+0xB8` are consumed through the standard `VAPI_SEND_COMMAND_OF` /
`VAPI_SEND_MESSAGE_OF` cdecl dispatch macros). The `SERVICE` interface keeps the context
service spacing (slots `+0x50`, `+0x54`, `+0x7C`, `+0x80`, `+0x94`). The sea
object reached through `v40(v42("sea",0))` exposes `GetHeight` at vtable
`+0x2C`; the target object reached through `v40(targetId)` has flags at `+0x0C`,
a handle at `+0x10` and its 4x4 matrix at `+0x84`.

## Behaviour

- **Init**: stores api; if null returns 0; resolves context-2 service through
  `v59(v50(2))`; if null returns 0; sets `m_flags=0x11`; zeroes `m_vec3` via a
  local zero vector copy; returns 1.
- **ProcessMessage**: null returns 0; for `head.type == 0x0E` walks the payload
  dwords from `&message->reserved` into `m_state` (+0x158), `m_vec1`
  (+0x160..168), `m_vec2` (+0x16C..174), and `m_15C` from the last payload
  dword; returns 1 for every non-null message.
- **Execute(delta)**: `dt = delta * 0.001f` (fdiv via the reference's
  `fild qword` conversion). Calls api `s85(m_04, &scan)`, copies `scan.count`
  dwords to a `dword ids[256]` local and takes `targetId = ids[1]`. Computes
  `d2 = dt * m_vec2` and `v1 = dt * m_vec1`; if `m_state & 0x100`, scales
  `d1.y` by `max(|m_vec2.z|*0.1 - 0.03, 0)` (or `dt*0.05` when zero) and
  updates `m_vec2.z` with `pow(1.2f, dt) - 1`. Advances `m_values.pos` by
  `d1`, `m_values.vel` and local `pos` by `d2`; calls service `s37(targetId)`
  and `s37(m_04)`; resolves `obj = v40(targetId)` (returns -1 if null) and
  `sea = v40(v42("sea", 0))`.
  If sea is null or `m_state & 4`, `m_vec1.y -= dt`. Otherwise runs the
  4x4x4 sample grid over `samplePoint = (i*m_11C, k*m_120, j*m_124) * 2/3 - size`
  (x/y/z), transforming each sample by the entity matrix and the target
  object matrix; below sea height adds buoyancy `1/m_15C - m_vec1*3`,
  cross-products `Cross(samplePoint, axis/m_15C)*10/|size|`,
  `Cross(samplePoint, localDiff)*30/|size|^2`, and `-m_vec2*5`; above water adds only
  the unconditional `Cross(samplePoint, -axes)*10/|size|` and gravity `-1` on
  `accel.y`; scales accumulated vectors by `0.015625` and integrates them with
  `dt`, zeroing `m_vec2.y`.
  When `(m_state & 2) == 0`, builds the island/fort/model target list through
  api `s05`, builds `scanVel` (from `m_values.vel`) and `scanExtent`
  (`size*8`) and calls service `s31(&pos, &scanVel, &scanExtent, &scanResult,
  4, targets)`; on success clears obj flag bit 3, loops service `s20/s21`
  groups and points, transforms points by both matrices and calls service
  `s32` for a trace fraction, updating `hitPos`, reflecting `m_vec1` against
  the returned normal and computing `m_vec2` torque from the hit offset;
  restores the updated vectors and position. Finally sets obj flag bit 3,
  writes `m_values.pos = pos`, and when `pos.y < -3.0f` looks up
  `"alphablender"`, emits the `0x10005` `"l"` event for `ids[1..count-1]`
  (releasing each id) and deletes `m_04` with command `0x0C`. Returns 1.

## Residues

1. **`FALL::Execute` 56.62 (4841-byte reference body, 1142 instructions).**
   The source uses the original vector-operator style (`CVECTOR` with inline
   `+`, `-`, unary `-`, `*`, `/`, `~`, `Cross`), including the `CVECTOR m_size`
   member at `+0x11C`, a `CVECTOR step` copy of `linearStep`, compound
   `+=`/`-=`/`*=` updates, direct `m_values` component adds, the
   `(normal + normal) * dot` reflection form, named `upAxis`, named collision
   direction components in reference order, and direct `obj->m_handle` /
   `group->m_vertexCount` loop expressions. The `~m_size` forms on the squared extent
   denominator and the collision extent length prevent VC6 from CSE-ing the
   repeated scalar extent-length sum across the grid force terms (the
   reference evaluates it separately in each place). All 21 call sites match
   in order and target offsets: `s85/+0x154`, two `__CIpow` calls, `s37/+0x94`
   twice, `v40/+0xA0` twice, `v42/+0xA8`, `sea +0x2C`, `s05/+0x14` three
   times, `s31/+0x7C`, `s20/+0x50`, `s21/+0x54`, `s32/+0x80`, `v42/+0xA8`,
   `v40/+0xA0`, `VAPI_SEND_MESSAGE_OF +0xB8`, `s37/+0x94`,
   `VAPI_SEND_COMMAND_OF +0xB4`. The opcode multiset difference is:

   | opcode | delta (ours - ref) |
   |---|---:|
   | fld | -3 |
   | fstp | -5 |
   | fmul | -3 |
   | fdiv | +3 |
   | fmulp | +3 |
   | fdivr | -2 |
   | fdivrp | -1 |
   | fst | -1 |
   | fsub | -1 |
   | fsubr | +1 |
   | nop | +1 |

   Total instructions 1134 vs 1142 (-8). The function's frame is `0x560`
   against the reference `0x558`; the large `ids[256]` array is at the same
   entry-relative offset `E-0x400`. The remaining differences are compiler
   stack-slot coloring of the vector temporaries, x87 spill/reload count, the
   collision reflection's direction-vector division/spill schedule, and FPU
   evaluation order/register roles; no reference call, field offset, branch,
   constant, handler or arithmetic operation lacks a counterpart. Probes that
   did not improve the row: scalar-only source 18.99 (`.text` 0x7122), explicit
   named cross-product intermediates 38.50, explicit parenthesis grouping of
   the extent sqrt (44.60), default flags 37.94, `/Op` 26.18 (forces an EBP
   frame), CVECTOR direction vectors 55.40 with a `0x578` frame. The residue is
   recorded as a compiler code-generation tie-break, not as missing
   functionality.
2. **Diagnostics outside acceptance.** `.text` is 0x20 short (`0x7502` vs
   `0x7522`), `.reloc` 4 bytes short (`0x77e` vs `0x782`); `.rdata` accepted
   equals the reference size (`0x9fd`) and `.data` equals `0x1060`; Rich is
   `COMPILER-MATCH` with identical 7 entries/counts.

## Audit

`blindspots --module FALL`: 220 reference procedures, 24 annotated at start,
0 interior-only, 0 documented-unannotated, 196 blind (all CRT/library at or
after `0x10002580`), `gap-unexplained: 1` (**0 with non-padding bytes**),
1 outside-IDA start (0 strong), Ghidra 130 procedures / 128 same-start /
0 Ghidra-only. `structure_audit --module FALL`: module range
`0x10001000..0x1000257f` has no `code`/`unclassified`/strong span; the first
unexplained span is CRT at `0x10002609`; all 48 spans are CRT/library at or
above `0x10002609` (`padding=3044B/29s`, `data=93B/3s`, `code=2024B/4s`,
`unclassified=730B/12s`), 0 strong structure-only starts.

- The simulation vectors use the original common `CVECTOR`
  (`COMMON_H/cvector.h`); the base `m_values` union stays POD `f[6]/u[6]` for
  the exact `SetValue`/`SetAllValues` rows and exposes CVECTOR through inline
  Get/Set accessors.
- Original-engine bug references: #274 and #507 preserved.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: FALL: acc 97.11->96.92 (d=-0.19) rows=18->18 fc=15->15 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10002500 match FALL::ProcessMessage:1.0000->FALL::ProcessMessage:0.9714

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **97.11%**, Progress **97.11%**, Implemented **15/15**; rows vs `baseline-batchG`: no score regression.
- `FALL::ProcessMessage` restored by the typed cursor pointer/index IR forms; row matches baseline.

## Develop cleanup (2027-01-02)

- Scratch arrays now use `FALL_CHAIN_ID_CAPACITY` (256) and `FALL_COLLISION_TARGET_COUNT` (4); `FALL` rebuilds clean.

## Original bug fixes (2027-01-02)

- #274: initialized scanOut.count, bounded chain memcpy/loop to FALL_CHAIN_ID_CAPACITY, defaulted missing ids[1] target to -1, and null-checked GetEntity in the sinking branch.
- #507: added FALL constructor initializing state/mass/velocities/API pointers; Execute guards uninitialized API/service and null GetTrack group/points.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
