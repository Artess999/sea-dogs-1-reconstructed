# cam_twn - town camera entity first pass

Shared `CVECTOR` definition lives in `COMMON_H/cvector.h` (layout and inline operators shared with the other camera/geometry modules).

Status: **IN PROGRESS** (2026-12-25). First pass done: **21/21** catalogued
module bodies implemented and matched; `datacmp` **12 variables / 0 issues**;
`verexp` empty; all three vtables 100%; PE structural missed-method audit
clean in the module range. Seventeen module rows are exact, one more
(`CAM_TWN::CheckZombi`) is an effective 100.00% match (raw 95.08), and three
rows remain compiler generation residues (instruction scheduling, stack-slot
colouring, branch layout and the folded/duplicated tails described below). Every
reference call, switch arm, field offset, global read, event format and catch
handler is present. Module data literals are restored in both `.data` and
`.rdata` (including the five dead strings and the `.PAD`/`.H` RTTI
descriptors).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.75%**, Progress **98.75%**, Implemented **100.00% (21 / 21)** |
| exact rows | 17/21 functions at 1.0 + 3 vtables at 100%; effective row: `CAM_TWN::CheckZombi` 100.00%* (raw 95.08); open rows: `CAM_TWN::Execute` 87.20, `CAM_TWN::ProcessMessage(DWORD,DWORD,DWORD)` 94.08, `CAM_TWN::ProcessMessage(BYTE*)` 92.37 |
| `datacmp --all --verbose` | **12 variables, 0 issues**, all MATCH: nine function-name `GLOBAL` arrays (`g_funcInitName`, `g_funcCheckName`, `g_funcExecuteName`, `g_funcXyzName`, `g_funcSetVertName`, `g_funcProcessName`, `g_funcCheckPosName`, `g_funcFreePosName`, `g_funcProcessDataName`) plus `g_log`, `g_controls`, `_TI1H`; the remaining 16 module strings are `STRING` markers |
| `verexp` | empty (exit 0) |
| `vtable` | **3 tables, 100%**: `GAME_ENTITY` `0x100090c0`, `Entity` `0x100090ec`, `CAM_TWN` `0x10009300` |
| `.text` | ref `0x71ba`, accepted/analysis `0x715a` (analysis parity equal: `0x715a` both sides); module prefix ref `0x10001000..0x10002920` |
| `.rdata` | ref `0x1060`, accepted `0xf70`, analysis `0xf90` (debug-directory shift); module block `0x2f4` bytes at ref `0x100090c0..0x100093b4` / accepted `0x100080a8..0x1000839c` same size/order, only relocated pointers differ |
| `.data` | ref `0x2260`, accepted/analysis `0xe20`; module initialized block `0xd0` bytes at ref `0x1000b040..0x1000b110` / accepted `0x10009030..0x10009100` byte-identical except pointer relocations; the earlier pre-module `0x10` bytes and the remaining size difference are CRT closure |
| `.reloc` | ref `0xa32`, ours `0x800` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **3** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; `CL.EXE` 12.00.8168, `C1`/`C1XX` 12.00.8472, `C2` 12.00.8447, `LINK` 6.00.8447; target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`; Rich `COUNT-DIFF` (module objects `0x0b20ff` 3/3 match; no ref-only/ours-only keys; missing CRT closure: `0x10000` 50/44, `0xa1fe8` 66/41, `0xe1c83` 15/11) |
| analysis parity | `.text 0x715a bytes on both sides` (`build_debug_vc6.py --target cam_twn`) |
| structure audit | module range `0x10001000..0x10002920`: **0** audit spans (no `code`/`unclassified`/`padding` span in the module range), 0 strong structure-only starts; all 38 audit spans are CRT/library at or above `0x100029e7`; `blindspots`: `gap-unexplained: 2 (0 with non-padding bytes)`, 1 outside-IDA weak start (`0x10005eb1`, CRT), 0 strong |

The target flags were selected by comparison: empty cflags (default `/O2`)
gave Accuracy 87.56 with `Realize` 54.94; `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy
/Ow` raised `Realize` to 60.29 / overall to 87.88 (the `/Ow` aliasing rule
changes the x87/CVECTOR local layout in `Realize`). Restoring the reference
TU/link layout and data afterwards raised the total to 88.12. `/Ob2` was
tested and rejected: it changed the folded entity-stub survivor names and
dropped Implemented to 17/21 and the vtables below 100%; `/Ob1` is kept.

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target cam_twn`: **211** bodies, **21
module**, **169 library**, **21 unknown**; export `0x10001150` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`. The module code prefix is
`0x10001000..0x10002920`; the first library body is `??3` at `0x10002920`.

All 21 inventory `unknown` entries are EH plumbing, not separate functions:
fourteen interior catch funclets, two per `try` body (`Init` `0x10001424` /
`0x10001458`, `CheckZombi` `0x10001609` / `0x1000163d`, `Realize`
`0x10001d16` / `0x10001d53`, `xyztoaxay` `0x10001ef8` / `0x10001f2c`, `f5`
`0x1000215d` / `0x10002191`, `chaek_free_pos` `0x1000253e` / `0x1000257b`,
`ProcessMessage(BYTE*)` `0x1000289c` / `0x100028d0`), and seven 10-byte SEH
thunks at `0x10008150..0x100081b0`. They are not catalogued. The catalogue has
63 markers: 21 `FUNCTION`, 11 `LIBRARY` (`??3`, `__fpmath`,
`__cfltcvt_init`, `??2`, `__CxxThrowException@8`, `__CRT_INIT@12`,
`__DllMainCRTStartup@12`, `_DllMain@12`, `_strcpy`, `_memset`, `_memcpy`),
12 `GLOBAL`, 16 `STRING` and 3 `VTABLE` markers.
`ref_inventory --check-catalogue reccmp\annotations\cam_twn.cpp` reports
`module bodies: 21, marked: 32` with no missing module body; the review list
is exactly the 11 library markers. `annotations_lint.py` is clean.

The catalogue names use the current PDB survivors after ICF:
`0x10001050` `?Init@Entity`, `0x10001060` `?Realize@Entity`,
`0x10001070` `?LoadState@Entity`, `0x10001080` `?ProcessMessage@Entity`
(report `Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`),
`0x10001090` `??_GEntity` (folded base/Entity scalar deleting destructor),
`0x100010c0` `?Execute@GAME_ENTITY` (report `GAME_ENTITY::ProcessMessage`),
`0x10001d70` `?xyztoaxay@CAM_TWN`, `0x100028f0` `?Find@KEY_TABLE`.
The base class is the shared canonical `GAME_ENTITY`; the runtime method-name
strings and exception strings match the reference bytes, including
`CAM_TWN::Execute(DWORD time)` in the slot-3 virtual override (`Realize` in our
`entity.h` slot naming) and
`CAM_TWN::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)` in the slot-5
`ProcessMessage(unsigned long, unsigned long, unsigned long)` override.

| ref address | body | catalogue symbol / row name | row |
|---|---|---:|---:|
| 0x10001000 | `GAME_ENTITY` ctor (zero matrix/104/value, `m_18=1`, `m_handle=-1`) | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | folded `mov eax,1; ret 4` Entity `Init` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001060 | folded `xor eax,eax; ret 8` Entity `Realize` | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001070 | folded `xor eax,eax; ret 4` Entity `ProcessMessage(unsigned long)` | `?LoadState@Entity@@UAEKK@Z` | 100 |
| 0x10001080 | folded `xor eax,eax; ret 0C` Entity `ProcessMessage(unsigned long, unsigned long, unsigned long)` | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001090 | shared Entity/base scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100010b0 | `GAME_ENTITY::Init`: `m_flags=0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | `GAME_ENTITY::ProcessMessage` folded ret-4 zero | `?Execute@GAME_ENTITY@@UAEJK@Z` | 100 |
| 0x100010d0 | `GAME_ENTITY::SetAllValues`: six dwords into `m_value` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001120 | `GAME_ENTITY::SetValue`: `m_value[index]=value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001140 | `GAME_ENTITY::Realize`: `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | export `CreateEntity`: `new CAM_TWN` (0x510 bytes) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001180 | `CAM_TWN::Init`: log, context-2/3 services, control event 0xBD4, fields, v77/v78/v62 | `?Init@CAM_TWN@@UAEHPAX@Z` | 100 |
| 0x10001490 | `CAM_TWN` scalar deleting dtor: v62(0,m_id,0), active=0, base vptr, delete | `??_GCAM_TWN@@UAEPAXI@Z` | 100 |
| 0x100014e0 | `CAM_TWN::CheckZombi`: query `zombi`/`drunkard` handles, v40 lookup, xz distance < 0.5 | `?CheckZombi@CAM_TWN@@QAEHXZ` | 95.08 raw / 100* eff |
| 0x10001670 | slot-3 `CAM_TWN::Execute(DWORD time)`: follow/man camera, height clamp, trunk trace, xyztoaxay, push-out, view v05 | `?Execute@CAM_TWN@@UAEJK@Z` | 87.20 |
| 0x10001d70 | `CAM_TWN::xyztoaxay`: two horizontal CVECTOR normalizations and atan2 Y/X angles | `?xyztoaxay@CAM_TWN@@QAEXMMMMMMPAM0@Z` | 100 |
| 0x10001f50 | slot-5 `CAM_TWN::ProcessMessage(DWORD,DWORD,DWORD)`: v33 gate, 0x100/0x101/0x200 mouse/key handling, events 0x77F | `?ProcessMessage@CAM_TWN@@UAEJKKK@Z` | 94.08 |
| 0x100021b0 | `CAM_TWN::chaek_free_pos`: midpoint/look target 0.7, six-radius 1.1 scan with three v32 traces, fallback | `?chaek_free_pos@CAM_TWN@@QAEMHH@Z` | 100 |
| 0x100025a0 | slot-6 `CAM_TWN::ProcessMessage(BYTE*)`: 9 message types, man/free-pos/event handling | `?ProcessMessage@CAM_TWN@@UAEJPAE@Z` | 92.37 |
| 0x100028f0 | `KEY_TABLE::Find`: 96-entry stride-0x14 control lookup | `?Find@KEY_TABLE@@QAEKKK@Z` | 100 |

## Object and interface layout

- `GAME_ENTITY : Entity`, size **0x158** (shared base layout; the source
  uses the canonical `GAME_ENTITY` base):
  `+0x004 id, +0x00C flags, +0x010 handle=-1, +0x018=1, +0x040,
  +0x050, +0x084 matrix[16], +0x104 dword[3], +0x140 value[6]
  (camera x/y/z, ax/ay/az)`.
- `CAM_TWN : GAME_ENTITY`, size **0x510**: `+0x1F4 VAPI* m_api`,
  `+0x330 m_mouseSensitivity 0.002, +0x364 context id, +0x368/+0x36C mouse deltas,
  +0x380 SERVICE* m_renderService, +0x388 follow flag, +0x3B8 man entity pointer,
  +0x3C0/+0x3C4/+0x3C8 follow target, +0x3D0 last man angle,
  +0x3E4 active byte, +0x3E8 m_freePosAngle free-position probe angle, +0x3EC follow height,
  +0x3F4 SOUND_API* m_soundService, +0x400 initialized, +0x40C free-pos flag,
  +0x410/+0x414 free xz, +0x418/+0x41C/+0x420 look xyz, +0x424 fixed
  man id, +0x4F0 use fixed man id flag, +0x4F8 m_yawOffset (yaw offset)`. Note the 4-byte
  pad at `+0x4F4` (object is 0x510, not 0x50c).
- `CVECTOR` (`COMMON_H/cvector.h`): 3 floats, inline `operator/` component
  division and `operator!` = length normalize; reproduces the reference's
  repeated CVECTOR return/copy temporaries.
- `CVECTOR4` (`CAM_TWN.h`): four-float homogeneous vector matching the sibling
  PotC `COMMON_H/CVector4.h`; the `chaek_free_pos` `midpoint` occupies a
  16-byte home with x/y/z at `-0x7c/-0x78/-0x74` and an unaccessed w at
  `-0x70`.
- `VAPI` (shared `COMMON_H` interface): 79 slots through v78; slot 0x84
  `v33(float, void*)` has the real signature, `v46` is the variadic cdecl
  event entry.
- `SOUND_API::SetSoundParams(...)` at slot 0x14 is the
  context-3 service reached through `v59(v50(3))`; `SERVICE::v32` at 0x80 is
  the context-2 trace service (`a,b` endpoints, three `void*` outputs,
  `float*` normal output, flag 1, two-dword context `[m_contextId,-1]`).
- `KEY_TABLE`: 96 records at `+0x104`, stride 0x14, fields at `+0x00`,
  `+0x0C`, `+0x10`; global `g_controls` comes from event `v46(0xBD4,3,0,0)`
  on `v60(-1)`.
- Message and data strings use separate literal arrays in reference source
  order: `.data` `model`, `ball.cff`, `zombi`, `drunkard`, `man`, `l`, `man`,
  `l`, `man`, `man`, `man`, `man` (`0x1000b040..0x1000b087`), then the
  compiler RTTI descriptors `??_R0PAD@8` (`0x1000b088`, name `".PAD"` at
  `0x1000b090`) and `??_R0H@8` (`0x1000b098`, name `".H"` at `0x1000b0a0`),
  then the dead controls constants in the controls TU
  `RESOURCE\INI\controls.ini` (`0x1000b0a4`), `control%d` (`0x1000b0c0`),
  `Controls` (`0x1000b0cc`) and `%d,%d,%d,%d,%d` (`0x1000b0d8`), followed by
  the CRT/type_info descriptor block (`0x1000b0e8..0x1000b120`). `g_log` and
  `g_controls` remain at `0x1000bcb0`/`0x1000bcb4`.
- `.rdata` function-name strings are now complete in reference order:
  `0x10009110` Init, `0x10009130` CheckZombi, `0x1000914c` Execute,
  `0x10009170` xyztoaxay, `0x100091d0` dead
  `void CAM_TWN::SetVertByaXaY(CVECTOR *a,float ax,float ay,float _rad,float _ht,float dx,float dz)`,
  `0x10009234` ProcessMessage(DWORD...), `0x10009278` dead
  `float CAM_TWN::check_pozition(float angle)`, `0x100092a4` chaek_free_pos,
  `0x100092d4` ProcessMessage(BYTE*). The two dead strings have no code/data
  reference in the reference binary; they are defined as `extern const char`
  arrays in `b_cam_twn.cpp` (a file-scope `static const` array is dropped by
  VC6 when unreferenced). `CreateEntity` was moved into `b_cam_twn.cpp` to
  reproduce the original TU/link order: base/Entity vtables, then strings,
  then `CAM_TWN` vtable at `0x10009300`, then the floating constants; this
  also makes `CAM_TWN::Init` match at 100%.
- All seven catches are `catch (char *e)` as in the reference (the catch
  funclet logs the pointer and rethrows `0` as int). That is what emits the
  `??_R0PAD@8` (`.PAD`) RTTI type descriptor, while `throw 0` emits
  `??_R0H@8` (`.H`); both descriptors and all seven handler entries match the
  reference layout.
- `datacmp` checks 12 variables: the nine function-name `GLOBAL` arrays at
  `0x10009110..0x100092d4`, `g_log`, `g_controls` and `_TI1H`; the 16 module
  `.data` strings and dead controls literals are `STRING` markers, all at the
  reference addresses. The module
  `.data` block (`0xd0` bytes starting at `model`) matches byte-for-byte except
  for five relocated pointer fields; the module `.rdata` block (`0x2f4` bytes
  from the base vtable through the type_info descriptor) has the same size and
  ordering, with only 31 relocated pointer bytes differing. Remaining section
  size differences are the smaller CRT closure: ref has an extra `0x10` bytes
  before `model` in `.data` and an extra `0x18` bytes before the module block
  in `.rdata`, and the linked CRT/BSS tail is smaller.

## Residues

All open rows have the same reference call multiset and the same object-field
offset multiset as our build (checked function by function); the remaining
differences are compiler code-generation choices, not missing statements.

1. **`CAM_TWN::CheckZombi` 100.00%* effective (raw 95.08).** REA IDA/Ghidra
   and the reference assembly confirm both
   `zombi` and `drunkard` loops call `v42`/`v40`/`v43` in order, call `v40`
   before the `id<=0` break, and test `(z-z1)^2+(x-x1)^2 < 0.5` in double;
   the catch funclets match. The source now uses the reference loop shape
   (`entityId` initializer, `while (1)` with `if (entityId <= 0) break` and
   the `SelectNextEntity` assignment at the body end for both loops), which
   restores the body fall-through / `jle` layout; the semantic local
   `entityId` (hash bucket 0) before `entity` (bucket 7) restores the
   reference frame slots (`entityId -0x14`, `entity -0x18`, `errorText
   -0x1c`). Only the loop-2 virtual-call scratch register remains swapped:
   reference loads the vtable temp in `eax`/`edx`/`eax` for `FindEntityByName`
   / `GetEntity` / `SelectNextEntity`, ours uses `edx`/`eax`/`edx` at
   `0x10001588`, `0x10001591`, `0x100015a2`, `0x100015a5`, `0x100015eb`,
   `0x100015ed`. Compiler evidence: `c2/regalloc/select_local_register.c`
   rotates `g_local_rotation_cursor` through `g_local_register_order` on each
   local temp selection; loop 1's three selections leave the cursor on `edx`
   in our build whereas the reference starts loop 2 on `eax`. Variants
   (`do`/`while`, `while (true)`, `for (;;)`, `if`/`else`, scoped locals,
   distinct id variables, entity declared in the loop) all measured raw below
   100%. Additional 2026-12-26 probes confirmed the emitted layout stays at
   `0x190` bytes / 125 instructions with the same alternating picks for
   declaration reordering, declarations moved before `try`, cast removal,
   nested `if`/`else` loop forms, extra scope braces, `continue`, local
   aliases/intermediate result locals (those add instructions), an inline
   distance helper, and per-function `#pragma optimize` switches; only
   disabling `/Og` changes the picks, but it also changes the function layout
   to 167 instructions, so it is not a source-legal route. Further probes in a
   minimal TU confirm the cursor is fixed for every control-flow spelling that
   emits the same stream (`while`/`for`/`do`/comma-assignment conditions,
   `if`/`else`/`continue`/goto), call-expression wrappers (deref/array/casts,
   inline `m_api` accessor, tiny inline conversion helpers), local variable
   names/types/initializers, literal spellings, and VAPI parameter/return type
   combinations; tested optimization-flag/CPU-target combinations and
   per-function pragmas either keep the baseline picks or change the emitted
   stream (e.g. `/Ot` off yields all-`eax` and a 114-instruction stream). The
   only source change that flips cursor parity is an extra local read/stack
   temp (`int tmp = entityId;` makes the picks start `edx,eax,...` but adds
   `mov eax,[ebp-14]; mov [tmp],eax` and grows the frame), so no clean source
   form moves the loop-2 picks without adding instructions. The remaining
   difference is a local-rotation register-choice tie-break ignored by the
   effective metric.

   Follow-up compiler-source check against `C2.DLL` 12.00.8447: the
   initialised `g_local_register_order` at `0x107adff4` is
   `[1,2,3,7,8,4,6,0]` (EAX, ECX, EDX, ESI, EDI, EBX, EBP, 0), so
   selecting EAX leaves the cursor on ECX, selecting EDX advances past the
   rotatable prefix and wraps to EAX, and `select_local_register.c` only
   bypasses the rotation through the `order_next` preference (or a conflict
   against EDX). Thus the reference loop-2 FindEntityByName can only pick EAX
   if its vtable temp has an EAX preference or if EDX is unavailable at that
   selection; after loop-1 SelectNextEntity the cursor is on ECX. Additional
   2026-12-26 probes tested both mechanisms without finding a clean source
   form: VAPI `FindEntityByName`/`GetEntity`/`SelectNextEntity`
   return/parameter combinations, global string linkage/constness,
   entityId/entity type and cast matrices (`int`/`long`/`dword`/unsigned,
   `void*`/`char*`), `register`/const/volatile qualifiers, alternative local
   names in the same C1XX hash buckets (0/7), C++ reference aliases
   (`const int&`, `VAPI&`, pointer/entity references), inline identity/cast/
   accessor/reference helper wrappers around loop-1 and loop-2 operations,
   pointer/array/offset field spellings, float identity expressions and local
   float temporaries, labels/empty scopes and goto CFG shapes, scoped and
   initialised declarations, and arithmetic/cast/comma wrappers around the
   calls. Every variant either emitted the baseline 124-instruction listing
   (including the two handler-thunk bytes) with the same `eax,edx,eax`/
   `edx,eax,edx` picks or added instructions/stack slots; none moved the
   rotation to the reference picks at unchanged output.

   Final 2026-12-27 compiler-source/probe recheck: the cursor transitions are
   exact (`EAX` -> `ECX`; `EDX` -> wrap to `EAX`), so the reference loop-2
   `eax` pick requires a prior extra selection that wraps the cursor or an
   `EDX` unavailability/preference at that temp. Re-tested unchanged-output
   routes against the live source: all equivalent loop spellings (`while`,
   `for`, `do`, comma condition, nested `if`/`else`, goto, braces) emit the
   baseline picks; call/argument/field spelling and cast variations, inline
   value/reference getters and conversion helpers, dead or `if(0)` branches,
   identities/comma/cancellation expressions, unreachable `goto` blocks,
   extra scoped declarations, and post-RA fold candidates either disappear
   before `local_color_registers` (leaving the baseline) or add instructions,
   frame slots or global-candidate register changes. A local `VAPI`/entity
   alias or a temporary result local resets local picks only by adding code or
   a frame slot, which changes the reference layout. Thus no clean source form
   reaches raw 100% without an invented dead tuple/local, and the row remains
   a local-register rotation tie-break (effective 100.00%).
2. **`CAM_TWN::Execute` 87.20 (44 diff blocks / 53 differing instructions:
   45 stack displacements, the frame-size immediate, five relative jumps and
   the two x87 operands of one `fadd`).** All 13 calls match and are in
   reference order; the `m_4F0` selection uses the reference `jne` fixed-id
   layout, the locked branch has the reference early-return
   `SetSoundParams`/return tail merged with the unlocked tail, the free branch
   uses the reference `hit <= 1.0f` condition orientation and `p2.x/p2.z/p2.y`
   order, and all field offsets, constants, clamps and both traces match.
   Writing `p3.x = p1.x` (just after `p1.x = m_value[0]`) reproduces the
   reference x87 reuse: `fst [p1.x]` keeps the value on the x87 stack across
   `p1.y`, and `fstp [p3.x]` consumes it, removing the extra reload and
   extra instruction. The reference frame is `0xe0`; our frame is `0x94`.
   The `0x4c` difference is 19 dwords that are never referenced by the body
   or either catch funclet (gaps at `-0x18`, `-0x4c..-0x74`, `-0x88` and
   `-0xbc..-0xd0`). These are unreferenced try-scope source declarations of
   the same class documented for `LAND_SECTOR::LoadGoodsWeight` and
   `CAM_TWN::ProcessMessage(MESSAGE*)`: a `/Od /Og` try/catch probe confirms
   that unreferenced declarations reserve frame slots while assigned scalar
   locals are referenced, so clean source cannot reserve the 19 slots without
   adding forbidden dead locals. All used locals are declared at the
   try-scope with names chosen to place the reachable set at the reference
   offsets (`result` -0x14, `context` -0x20/-0x1c, `p1` -0x2c, `p2` -0x38,
   `p3` -0x44, `rayHit` -0x48, `manPos` -0x80, `cameraDist` -0x84); the
   other used locals fill the reference's 11-slot and single-slot gaps
   (`-0x18`, `-0x4c..-0x74`, `-0x88`) so the reachable offsets stay aligned.
   Remaining mismatches are therefore stack displacements for the locals
   deeper than the compressed frame (and the shifted compiler temp slots
   `-0x94..-0xa0` vs `-0xe0..-0xec`), plus the x87 `fadd` operand order
   (`fld m_freePosHeight; fadd m_cameraHeight` vs the reference
   `fld m_cameraHeight; fadd m_freePosHeight`). Swapping the source addition
   operands does not change the emitted order; it is a compiler tie-break.
3. **`CAM_TWN::xyztoaxay` 100 (resolved 2026-12-26).** The explicitly ordered
   `heading` stores, named `angle` temp and explicit try `return` already
   emitted the reference 124-instruction body and frame `0x84`; the shared
   `CVECTOR::GetLength` helper (`COMMON_H/cvector.h`) then placed the `len`
   temp home after the return-copy temp, closing the row at 100%.
4. **`CAM_TWN::f5` 94.08 (169-instruction reference including catch funclets;
   159 matched = 148-instruction body + 21-instruction funclets).** The
   source shape now reproduces the reference body exactly except for ten
   stack-displacement instructions (seven in the body and three in the catch
   handler): `case 256` uses the nested `switch
   (wParam)` (`sub eax,0x115; je; dec eax; jne`), the outer switch arms use
   `return 0;` (which reproduces the reference epilogue placement after the
   case-512 block and prevents the cross-jump tail merging), and case 512
   computes the two `(long)mouse - (long)cursorPos` conversions directly (the
   `fild` words are compiler temporaries). `cursorPos[2]` is declared in the
   try block after `timeScale` (same name-hash bucket; newest declaration
   first) so it gets `-0x18/-0x14` and `timeScale` `-0x1c`; `mouseX`/`mouseY`
   are in the case-512 block. All reference instructions and calls are
   present, only the frame is `0x2c` vs `0x30`, `mouseX`/`mouseY` are
   `-0x20/-0x24` instead of `-0x24/-0x28`, the `fild` temp pairs are
   `-0x34/-0x38` instead of `-0x38/-0x3c`, and the catch-handler
   `errorText`/`$T` slots are shifted by the same four bytes.

   Compiler-source/probe recheck (2026-12-26): an `/Fc` listing and `cvdump`
   on `b_cam_twn.obj` show our frame packs `cursorPos` (`-0x18`, 8 bytes),
   `timeScale` (`-0x1c`), `mouseX` (`-0x20`), `mouseY` (`-0x24`),
   `errorText` (`-0x28`), `$T` throw temp (`-0x2c`), one unaccessed 4-byte
   compiler temp home at `-0x30`, and the two 4-byte int-to-float conversion
   temp homes at `-0x34`/`-0x38`. The reference `sub esp,0x30` keeps that
   same unaccessed temp home (`-0x34`) and adds one extra 4-byte home at
   `-0x20` between `timeScale` and `mouseX`. C1XX emits scope locals in
   16-bucket name-hash order (`c1xx/declarations/hash_scope_emit_il.c`) and C2
   `assign_temp_homes_in_reference_order` reserves a separate home for every
   emitted symbol even when unreferenced
   (`c2/common/assign_temp_homes_in_reference_order.c`,
   `c2/ir/frame_alloc_local.c`; EH path in
   `c2/frame/stack_frame_layout_pass.c`). A temporary probe adding one
   unreferenced try-scope local (any name whose hash bucket sorts after the
   bucket-6 `cursorPos`/`timeScale` pair, e.g. bucket 8) reproduces the
   reference frame `0x30` and every offset (`mouseX -0x24`, `mouseY -0x28`,
   `errorText -0x2c`, `$T -0x30`, `fild` pairs `-0x38/-0x3c`), confirming the
   extra `-0x20` slot is a dead source local in the original try scope, not a
   missing statement or hidden compiler temp.

   Final 2026-12-27 compiler-source/probe recheck: the canonical symbol is
   still `?ProcessMessage@CAM_TWN@@UAEKKKK@Z` / `unsigned long __thiscall
   CAM_TWN::ProcessMessage(unsigned long, unsigned long, unsigned long)` and
   the EH string fixes the parameter names `Msg`/`wParam`/`lParam`; no naming
   change was needed. An initialized local (`const float`/`const dword`,
   including `case`-label constants) always emits an initialization store even
   at `/Od`; a reference/pointer alias emits instructions; and `timeScale`
   array/double widening shifts `timeScale` itself to `-0x20`. Only a
   completely unreferenced 4-byte try-scope local reserves `-0x20` with no
   extra code, so no source-legal change can reserve it under the
   no-dummy-locals rule; clean source stays at 94.08%.

   Naming recheck: the reference EH/log string at `0x10009234` is
   `"long CAM_TWN::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)"` and
   the canonical PDB symbol `?ProcessMessage@CAM_TWN@@UAEKKKK@Z` confirms
   `unsigned long __thiscall CAM_TWN::ProcessMessage(unsigned long, unsigned
   long, unsigned long)`; the parameter names `Msg`, `wParam`, `lParam` match
   the reference string, and no reference string names the locals, so their
   semantic names stay.
5. **`CAM_TWN::chaek_free_pos` 100 (resolved 2026-12-27).**
   All 10 calls match (two `v40` lookups, three `v32` traces per angle,
   `LOG::v01` pairs), every branch, constant, x87 operation and object field
   offset matches (`m_418/41C/420` midpoint with `0.7f` look height vs `0.94f`
   midpoint height, radius `1.1f`, `0.8f` -> 999, `1.0f` free test,
   `m_40C/m_410/m_414`, `angles[i]+pi`), and the direction vector is reused
   for the first trace endpoint as in the reference (`endpoint`, a single
   12-byte slot). Renaming/reordering the outer locals by the C1XX name-hash
   buckets reproduces the reference slot layout exactly through `endEntity`
   (`hitScalar` -0x14, `traceContext` -0x18/-0x1c, `scanPoint` -0x20..-0x28,
   `endpoint` -0x2c..-0x34, `secondPos` -0x38..-0x40, `probeAngles`
   -0x44..-0x58, `scanRange` -0x5c, `middleHit` -0x60, `targetActor` -0x64,
   `sampleIndex` -0x68, `endEntity` -0x6c). The former 4-byte frame gap is
   the unused fourth float of a 16-byte `CVECTOR4 midpoint` (x/y/z at
   `-0x7c/-0x78/-0x74`, w at `-0x70`), matching the 16-byte home the reference
   allocates for `midpoint` (frame `0xc8`; all catch and C2 temp homes shifted
   4 bytes below it). The sibling PotC `COMMON_H/CVector4.h` provides the same
   four-float vector type; modeling `midpoint` as `CVECTOR4` instead of a
   12-byte `CVECTOR` closes the entire row at 100% (all 255 body/funclet
   instructions match including branch displacements), without an unused
   local. Naming recheck: the reference string `g_funcFreePosName` fixes
   `float CAM_TWN::chaek_free_pos(int id1,int id2)` and the parameter names;
   no reference string names the locals.
6. **`CAM_TWN::ProcessMessage(BYTE*)` 92.37 (240-instruction reference
   body plus 22-instruction catch funclets; 242/262 instructions matched).**
   REA IDA/Ghidra confirm all 13
   calls, all nine switch arms (20, 23, 2026, 2434, 4554, 4566, 5434, 9100,
   9111), the 3 `v40`/`v42`/`v46` message paths and every field offset. The
   clean source now reproduces the reference sequence exactly: head copy at
   `+0`, payload cursor `messageWords = (CAM_TWN_WORD *)pData; messageWords += 4;` (the
   reference's two `[ebp-0x68]` cursor stores), signed `switch
   ((int)messageHead.type)` comparison tree, and the two captured `GetEntity`
   result locals in case 9100. The 242 matched instructions are identical
   including operand order; the 20 remaining instructions are only frame/slot
   displacements (`sub esp,0x78` vs `0x34`, plus the 19 head-field, cursor,
   targetId, GetEntity-result, manEntityId and catch-handler accesses).
   The reference frame is 29 dwords (`-0x14..-0x84`): 11 slots for the same
   locals (4 for `messageHead`, `messageWords`, `targetId`, `targetEntity`,
   `manEntityId`, `manEntity`, catch `errorText` and `$T`), one compiler temp
   home at `-0x84`, and 17 slots that are never read or written by the body or
   either catch funclet. Our `/Fc` listing confirms the clean frame is 12
   dwords (`sub esp,0x34`): the same 11 local slots plus one compiler temp
   home at `-0x40`. Per the compiler-source evidence recorded for
   `LAND_SECTOR::LoadGoodsWeight` (`notes/land_sector.md`), VC6 /Od assigns
   per-block frame slots in name-hash order
   (`c1xx/declarations/hash_scope_emit_il.c`; probes
   `c1-od-locals-in-name-hash-order`, `c2-od-frame-newest-first-within-a-bucket`;
   `c2/frame/stack_frame_layout_pass.c`) and unreferenced locals inside an EH
   function still reserve frame slots. Declaring 17 unused locals to reserve
   those slots is forbidden by the style rule, so clean source remains at
   92.37%. The 2026-12-27 recheck confirmed the reference slots and our
   listing match this accounting with no missing statement, call or handler.
## Audit

`blindspots --module cam_twn`: 196 reference procedures, 32 annotated at
start, 0 interior-only, 0 documented-unannotated, 164 blind (all CRT/library
at or after `0x100029e7`), `gap-unexplained: 2` (0 with non-padding bytes),
Ghidra 175 procedures / 160 same-start / 36 IDA-only / 0 Ghidra-only,
structure 634 starts / 189 IDA starts reached / 186 confirmed / 1
outside-IDA weak (0 strong) at `0x10005eb1` (CRT), 4156 unexplained bytes in
38 spans (all library range). `structure_audit --module cam_twn`: module
range `0x10001000..0x10002920` has **0** unexplained spans (no code,
unclassified or padding span); all 38 spans are CRT/library at or above
`0x100029e7`.

## Review notes

- `tools/recon/targets.json` gains one row: `cam_twn` cflags
  `["/Od","/Og","/Oi","/Ot","/Oy","/Ob1","/Gs","/Gy","/Ow"]` (documented
  above; `/Ob2` rejected because of folded-symbol/vtable changes).
- The source uses the shared canonical `GAME_ENTITY` and `KEY_TABLE` types;
  the earlier reconstruction-side `CAM_TWN_BASE`/`CAM_TWN_CONTROLS` names are
  gone. Reference-visible method names occur in the matched exception strings.
- `ProcessMessage(BYTE*)` is entered through the Entity slot-6 override with
  a `MESSAGE*` parameter (the reference uses `BYTE* pData` for its own method
  name), and the body reads the header/payload through a typed `CAM_TWN_DATA`
  union overlay; the runtime behavior is byte-driven as in reference.
- Rich `COUNT-DIFF` is CRT-closure only (module TUs `0x0b/8447` 3/3 match);
  `.rdata`/`.data` shortfall is the smaller CRT closure (the module's own
  strings, RTTI descriptors and initialized data block now match the
  reference layout), not module data mismatches.
- The dead `.data` string block is in `c_controls.cpp` so it lands after the
  b_cam_twn RTTI descriptors and before the CRT closure as in the reference;
  `.PAD` is not a hand-written dummy string but the real compiler-generated
  type descriptor for the restored `catch (char *)` handlers.

## Missing CRT code closure restored (2026-12-18)

`tools/recon/targets.json` passes `/INCLUDE:` for the 15 LIBC.LIB members missing from our `.text` (dosmap, calloc, llmul, llshl, ulldiv, ullrem, close, commit, lseek, write, _file, _freebuf, closeall, fclose, fflush). Module code is unchanged by that CRT closure; `.text` is now `0x719a` vs ref `0x71ba`; no reference code member is absent; imports are identical to ref. ICF folded `?CreateState@Entity` at marker `0x10001060` to the PDB survivor `?f4@Entity`; row count/accuracy and vtables are restored (`reccmp` 87.91 / 21/21). Remaining Rich difference is COUNT-DIFF data-only closure counts (`0x10000` 50/48, `0xa1fe8` 66/53).

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **7** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 7

Changed rows: `0x10001180` CAM_TWN::Init, `0x100014e0` CAM_TWN::CheckZombi, `0x10001670` CAM_TWN::Execute, `0x10001d70` CAM_TWN::xyztoaxay, `0x10001f50` CAM_TWN::ProcessMessage(unsigned long, unsigned long, unsigned long), `0x100021b0` CAM_TWN::chaek_free_pos, `0x100025a0` CAM_TWN::ProcessMessage(unsigned char *).

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Current string-global state

- The 9 function-name strings at `0x10009110..0x100092d4` are restored as
  `static const char[]` `GLOBAL` arrays (reference `.rdata` placement); the
  remaining 16 strings stay `STRING` literals. `datacmp` 12 variables / 0
  issues; rows and `.text 0x715a` parity unchanged.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `c_controls.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## P5 named constants

- Touched files: `b_cam_twn.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (cam_twn)

- Tree state: branch `main`, HEAD `c70accee`; style-audit edits unstaged, index untouched.
- Scanner before (`%TEMP%\opencode\style-audit-before-m4.json`): candidate=17, likely_exempt=61, approved_exception=0 (r6 15, r7 1, r8 1).
- Scanner after (`%TEMP%\opencode\style-audit-after-m4.json`): candidate=11, likely_exempt=61, approved_exception=0 (r6 10, r8 1, all documented exceptions).
- Triaged: 6 fixed (r6 5, r7 1), 11 retained exception findings.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 0 | 0 | - | - |
| 2 dummy/volatile | 0 | 0 | - | - |
| 3 cast chains | 0 | 0 | - | - |
| 4 asm/intrinsics | 0 | 0 | - | - |
| 5 goto | 0 | 0 | - | - |
| 6 names | 15 | 15 | fixed 5: `CAM_TWN_WORD::d`/`f` -> `dwordValue`/`floatValue` (`b_cam_twn.cpp:24-28`, all reads `:581,590,592,597,605,611,617,623`); `CAM_TWN::Execute` ray locals `p1`/`p2`/`p3` -> `rayStart`/`rayEnd`/`traceUpper` (`:198-202` and uses); exception 10: real reference signature parameters `x1/y1/z1` (`xyztoaxay`, header `CAM_TWN.h:33`, def `b_cam_twn.cpp:359`) and `id1/id2` (`chaek_free_pos`, header `CAM_TWN.h:34`, def `:472`) | `SHIP_DEF_VALUE` union precedent §8.12; Execute names keep C1XX buckets 8/9/10 and `/Od` slots (`p1 -0x2c`, `p2 -0x38`, `p3 -0x44`); reference strings `g_funcXyzName` `0x10009170`, `g_funcFreePosName` `0x100092a4` (`docs/strings/cam_twn.json`); rows equal baseline |
| 7 byte-walking | 1 | 1 | fixed: `messageWords += 4` -> `messageWords += CAM_TWN_MESSAGE_HEAD_WORD_COUNT` (`b_cam_twn.cpp:576`; constant at `:7`) | four-dword `MESSAGE_HEAD` payload offset; same cursor stores/row 92.37% residue unchanged |
| 8 magic/capacity | 1 | 1 | exception: `CAM_TWN_WORD params[1]` flexible-tail layout (`b_cam_twn.cpp:33`) | `CAM_TWN_DATA { MESSAGE_HEAD head; CAM_TWN_WORD params[1]; }`; same class as §8.1/§8.3 `MESSAGE_*` tail arrays |

- Retained exceptions (all documented in `docs/style-rules-audit.md` §8.24):
  - `CAM_TWN.h:33` / `b_cam_twn.cpp:359` `xyztoaxay` parameters `x1`/`y1`/`z1` real reference names (`g_funcXyzName`, `0x10009170`).
  - `CAM_TWN.h:34` / `b_cam_twn.cpp:472` `chaek_free_pos` parameters `id1`/`id2` real reference names (`g_funcFreePosName`, `0x100092a4`).
  - `b_cam_twn.cpp:33` `CAM_TWN_DATA::params[1]` flexible-tail message payload layout.
- New constants: `CAM_TWN_MESSAGE_HEAD_WORD_COUNT 4` (`b_cam_twn.cpp:7`).
- Renames: `CAM_TWN_WORD` union fields `d`/`f` -> `dwordValue`/`floatValue`; Execute locals `p1`/`p2`/`p3` -> `rayStart`/`rayEnd`/`traceUpper`.
- Original-engine bug references: none new. GOG patches: none.
- Cross-module checks: no cam_twn header is included by an external module; only cam_twn rebuilt.
- Mandatory checks:
  - `build.ps1 -Target cam_twn`: accepted+analysis OK (`pwsh 7`).
  - `build_debug_vc6.py --target cam_twn --skip-build`: `.text 0x715a` on both sides.
  - reccmp --nolib: 21/21 implemented, Accuracy/Progress 98.75% (pre-existing `CheckZombi` effective raw 95.08, `Execute` 87.20%, `ProcessMessage(dword,dword,dword)` 94.08%, `ProcessMessage(BYTE*)` 92.37% residues unchanged), all report rows equal baseline (0 row/matching/diff/recomp differences).
  - datacmp: 12 variables, 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations lint: clean; git diff --check: clean; pytest: 177 passed; EOL: C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- #375: Avoid probeAngles[6] OOB and return secondPos.x + pi on all-miss path matching reference behavior.
- #376: Check targetActor/endEntity GetEntity results before use in chaek_free_pos.
- #377: Skip NULL entities after GetEntity in CheckZombi loops instead of dereferencing.
- #378: Guard `Execute` man-entity operations with the `m_man` NULL check and reuse the already checked `m_man` (removed the second unchecked `GetEntity` inside `if (!m_positionInitialized)`); covered by `cam_twn_check_zombi_and_execute_handle_missing_entities`.
- #379: Set/check m_api before calling GetLog, initialize CAM_TWN fields, and guard destructor SetWatcher on m_api.
- #430: Fail CAM_TWN::Init when renderer or sound service is NULL.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
