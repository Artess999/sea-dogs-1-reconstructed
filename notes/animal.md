# animal - closed record

Status: **CLOSED** (2026-12-22). 15 module functions, all implemented,
`reccmp --nolib` reads Accuracy **100.00%**, Progress **100.00%**, Implemented
**15/15**. `datacmp` 0
variables / 0 issues, `verexp` empty, three vtables 100, Rich set identical
including counts (`COMPILER-MATCH`). `.text` `0x4672`, `.rdata` `0x8bf` and
`.data` `0xd20` equal the reference (`.text` size, not bytes); `.reloc` is
`0x584` against `0x588`. PE structural audit: `gap-unexplained` 0, 0 strong
structure-only starts, and no `code` / `unclassified` span inside the module
range `0x10001000 .. 0x10001610` (every span in the range is `padding`; the 32
unexplained spans all start at `0x100035c7` or later, in the CRT region).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 15/15 (all rows raw 100) |
| rows below 100 | none |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` / `.rdata` / `.data` | `0x4672` / `0x8bf` / `0xd20` - identical to the reference |
| `.reloc` | ours `0x584`, reference `0x588` |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`, target flag `/Ow`; Rich identical including counts, `COMPILER-MATCH` |
| `build_debug_vc6.py` | `.text 0x4672 bytes on both sides` |
| structure audit | `gap-unexplained` 0, 0 strong structure-only starts, module range all `padding`/instruction |

## Inventory

`python tools/recon/ref_inventory.py --target animal`: 124 bodies, **15 module**,
109 library, **0 unknown**; export `0x10001150`. IDA 124 / Ghidra 103,
crosscheck ok (22 IDA-only bodies). `--check-catalogue` reports no missing
module body.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY` constructor (69 B) | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001060 | `xor eax,eax; ret 8` | `?Realize@Entity@@UAEJKJ@Z` (`Entity::Realize`) | 100 |
| 0x10001070 | `xor eax,eax; ret 4` | `?Execute@Entity@@UAEJK@Z` (`Entity::ProcessMessage(unsigned long)`) | 100 |
| 0x10001080 | `xor eax,eax; ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x10001090 | deleting destructor (all three tables) | `??_GEntity@@UAEPAXI@Z` (report ``ANIMAL::`scalar deleting destructor'``) | 100 |
| 0x100010b0 | `m_flags = 0x10`, return 1 | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | six float stores into `+0x140` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001110 | `m_pos[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001130 | `xor eax,eax; ret 4` | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | `CreateEntity`, `new 0x1C0`, `char *` argument | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001180 | `Init` (470 B) | `?Init@ANIMAL@@UAEHPAX@Z` (`ANIMAL::Init`) | 100 |
| 0x10001360 | `Execute` (581 B) | `?Execute@ANIMAL@@UAEJK@Z` (`ANIMAL::Execute`) | 100 |
| 0x100015b0 | `ProcessMessage` (95 B) | `?ProcessMessage@ANIMAL@@UAEJPAE@Z` (`ANIMAL::ProcessMessage`) | 100 |

Vtables: **0x10006098** `GAME_ENTITY` (11 slots), **0x100060c4** `Entity`
(9 slots), **0x100060e8** `ANIMAL` (11 slots), all 100.

The three tables share one deleting-destructor body: no class declares a
destructor, so `entity.h`'s inline virtual destructor supplies the only `??_G`
body and ICF folds all three copies (they differ only in the vtable relocation,
which VC6's ICF ignores).

## Contract facts
- **Vector fields and locals use the original common `CVECTOR`**
  (`COMMON_H/cvector.h`); `GAME_ENTITY::SetAllValues` takes six floats and
  stores x/y/z directly, and `SetValue` indexes `v[3]`.

- **The export takes `char *`** (`?CreateEntity@@YAPAVEntity@@PAD@Z`), the TOUCH
  shape, but the body ignores the argument.
- **Object 0x1C0.** The base class is byte-for-byte the `GAME_ENTITY` prefix
  (0x158): `+0x0C` flags, `+0x10` the `albatros.cff` handle, `+0x84`..`+0x0C3`
  and `+0x104`..`+0x10F` cleared by the constructor, the `GetBounds` output at
  `+0x110`/`+0x11C`, `+0x128` cleared dwords, `+0x134` the texture scale, the
  position triple at `+0x140` and the orientation triple at `+0x14C` (the second
  vector's y is the swim heading, `+0x150`).
- **`GAME_ENTITY` is the shared base.** Its six bodies and the 0x158 layout are
  identical to Fire2's base (see `notes/fire2.md`).
- **`ANIMAL` (`+0x158`..`+0x1BF`)** adds the texture frame count `+0x158`, the
  100 ms clock `+0x15C`, the drift timer/interval `+0x160`/`+0x164`, the fixed
  `+0x168 = 2` / `+0x16C = 1000` / `+0x180 = 100.0f`, the 1-based frame
  `+0x178`, the height target `+0x184`, heading drift `+0x188`, home x/z
  `+0x18C`/`+0x190`, the three cleared dwords `+0x194`..`+0x19C`, the forward
  speed `+0x1AC`, the turn rate `+0x1B0` and the api/service pair
  `+0x1B4`/`+0x1B8`/`+0x1BC`.
- **`Init`** stores the api, sets `m_flags = 0x12`, takes two services
  (`VAPI::GetService(GetLayerId(), 2)` into `+0x1B8`,
  `VAPI::GetService(GetLayerId(), 3)` into `+0x1BC`; the second guard
  re-tests `m_renderService`, a copy-paste duplicate the reference keeps), loads
  `albatros.cff` through `VAPI::LoadResourceByName(1, name)`, and on a valid
  handle takes `SERVICE::GetBounds(handle, m_boundsB, m_boundsA)` into
  `+0x134` and clears `unk_128`.
  Then the fixed block, then four `rand()` draws: forward speed
  `rand*0.00025*(1/32767)+0.00015`, turn rate `rand*(0.002/32767)-0.001`,
  `y = (rand%30)*0.1+2.0`, and the turn rate is overwritten by
  `rand*0.0002*(1/32767)` after the home x/z are cleared.
- **`Execute`** steps the 100 ms clock; each tick increments the frame
  unconditionally and wraps it to 1 when `m_handle >= 0 && frame >= m_158`.
  A 1-in-4096 `rand() & 0xFFF == 0xFFF` spawns the `"seal"` decal through
  `m_secondaryService->PlaySoundByName("seal", &vec, 0)` from `+0xB4` (a
  **copy** of the vector is passed). The drift timer re-randomises the interval
  `rand()*10000/32767+10000`, the heading drift
  `rand*(0.02/32767)-0.01` and the height target `rand*(1.5/32767)+0.5`.
  `step = (float)delta * m_forwardSpeed`; the x/z are advanced along the heading with
  `sin`/`cos`, the height moves `0.001` per call toward the target, x/z are
  clamped to home `+-10.0`, and the heading advances by
  `(float)delta * m_turnRate + m_headingDrift`.
- **`ProcessMessage`** returns -1 on a null message; for `head.type == 0x0E` it
  stores message `+0x10` into the home x and current x, and `+0x14` into the
  home z and current z (`m_pos.x = m_18C = value`, so home is written first).
- **The by-value vector is built through a three-float constructor.** The
  reference builds `pos(m_B4[0], m_B4[1], m_B4[2])` with x87 loads/stores, then
  copies it to a second local before the call. Member-wise float assignment
  makes VC6 forward the three dwords into the argument temp and reuse the
  incoming argument slot, which costs the 0x18 frame and 60 points on the row.
- **The sin/cos product is `double`, not `float`.** The reference writes
  `float x = sin(m_angle.y) * step + m_pos.x;` with no cast: `sin` returns
  `double`, so the multiply is a double product and VC6 emits
  `fld st(1); fmulp st(1),st` (`fxch st(1); fmulp` for the cos). Casting the
  result to `float` makes it a float multiply (`fmul st(1)`) and costs 1.45
  points. The stored x/z are still floats (the `fst`/`fstp` are dword).
- **Constant pool order is first-use-reverse**: 0.00025, 1/32767, 0.00015,
  0.002/32767, 0.001, 0.1, 2.0, 0.0002 in `Init`, then 10.0, 0.5, 1.5/32767,
  0.01, 0.02/32767 in `Realize`. The two-multiply `rand` products need a local
  (`float rnd = (float)rand() * 0.00025f; m_1AC = rnd * (1.0f/32767.0f) + ...`);
  writing the three factors in one expression lets VC6 fold the two constants
  into 7.63e-09.

## Residues

None. `ANIMAL::Init` has no diff: the target row carries `/Ow`
("assume cross-function aliasing", the VC6 alias-analysis flag used by the
other scheduling-sensitive targets), which lets the scheduler place the
`m_flags = 0x12` store between `push 2` and the `GetLayerId` call exactly as
the reference does. `SERVICE::GetBounds` uses the semantic
`(dword handle, float *outA, float *outB)` signature instead of the erroneous
float-parameter cast view from the earlier naming pass.

## Gotchas

- **The four Entity stubs are ICF survivors and keep the wrong-looking
  addresses.** The catalogue names each *reference* address after the body our
  PDB keeps: 0x10001050 `?Init@Entity` (`Entity::Init`), 0x10001060
  `?Realize@Entity@@UAEJKJ@Z` (`Entity::Realize`), 0x10001070
  `?Execute@Entity@@UAEJK@Z` (`Entity::ProcessMessage(unsigned long)`) and
  0x10001080 `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage`
  3-arg): reccmp pairs by name, so the vtable check compares the same pair on
  both sides.
- **The deleting destructor is catalogued as `??_GEntity@@UAEPAXI@Z`** at
  0x10001090; the report row displays `ANIMAL::scalar deleting destructor`
  because ICF keeps the last-compiled name on the folded body. Both names
  resolve to the same address, so the dtor row matches.
- **`m_158` is read but never written by the module.** It is the texture frame
  count the engine (or a base service) fills; the catalogue documents it by
  offset only.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `ANIMAL.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Original bug fixes (2027-01-02)

- #277: Init checks `m_secondaryService` instead of repeating the render service check.
- #278: Init initializes m_frameCount to 1 and overrides it with GetFrameCount when a valid geometry handle is loaded.
- #279: removed the dead first/discarded second turn-rate computation; m_turnRate now keeps the intended signed [-0.001, 0.001] range.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
