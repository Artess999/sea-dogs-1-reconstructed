# Fire_Candle2 - closed record

Status: **CLOSED** (2026-12-17; raw residue cleared 2026-12-26). 18 module
functions, all implemented, Accuracy **100.00%**, Progress **100.00%**,
Implemented 18/18, all 18 rows raw exact. `datacmp` 0
variables / 0 issues; `verexp` empty; all three vtables 100; Rich set identical
including counts (`COMPILER-MATCH`). `.rdata` `0x892`, `.data` `0xd40`,
`.text` `0x4712` and `.reloc` `0x568` equal the reference. Structure audit:
`gap-unexplained` 1 with **0 non-padding bytes** (the 6-byte `0xCC` gap between
the last module body and the first CRT body), 0 strong structure-only starts,
no `code`/`unclassified` span inside the module range `0x10001000 ..
0x1000166f`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 18/18 (all 18 rows raw exact) |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x4712` on both sides |
| `.rdata` / `.data` / `.reloc` | identical (`0x892` / `0xd40` / `0x568`) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`, target flag `/Ow`; Rich identical including counts (38 / 1 / 40 / 3 / 2 / 10 / 3) |

Every function row and all three tables are raw 100.

## Inventory

`python tools/recon/ref_inventory.py --target Fire_Candle2`: 128 bodies, **18
module**, 110 library, **0 unknown**; export `0x10001150`. IDA 128 / Ghidra 108,
crosscheck ok (21 IDA-only). `--check-catalogue` reports no missing module body.

| ref address | body | catalogue symbol / report row | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY` constructor (69 B) | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001060 | `xor eax,eax; ret 8` | `?Realize@Entity@@UAEJKJ@Z` (`Entity::Realize`) | 100 |
| 0x10001070 | `xor eax,eax; ret 4` | `?ProcessMessage@Entity@@UAEJPAE@Z` (`Entity::ProcessMessage(unsigned char *)`) | 100 |
| 0x10001080 | `ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x10001090 | deleting destructor (base) | `??_EGAME_ENTITY@@UAEPAXI@Z` (report ``Entity::`scalar deleting destructor'``) | 100 |
| 0x100010b0 | `m_flags = 0x10` | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | `ret 4`, returns 0 | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x100010d0 | six dwords into `+0x140` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001120 | `m_pos[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | `CreateEntity`, `new 0x670`, no argument | `?CreateEntity@@YAPAVEntity@@XZ` (`CreateEntity`) | 100 |
| 0x10001180 | deleting destructor (class) | `??_EFIRE_CANDLE2@@UAEPAXI@Z` (report ``FIRE_CANDLE2::`scalar deleting destructor'``) | 100 |
| 0x100011a0 | `Init` (172 B) | `?Init@FIRE_CANDLE2@@UAEHPAX@Z` (`FIRE_CANDLE2::Init`) | 100 |
| 0x10001250 | destructor (59 B) | `??1FIRE_CANDLE2@@UAE@XZ` (`FIRE_CANDLE2::~FIRE_CANDLE2`) | 100 |
| 0x10001290 | `ProcessMessage` (593 B) | `?ProcessMessage@FIRE_CANDLE2@@UAEJPAE@Z` (`FIRE_CANDLE2::ProcessMessage`) | 100 |
| 0x100014f0 | `Execute` (113 B) | `?Execute@FIRE_CANDLE2@@UAEJK@Z` (`FIRE_CANDLE2::Execute`) | 100 |
| 0x10001570 | `Realize` (250 B) | `?Realize@FIRE_CANDLE2@@UAEJKJ@Z` (`FIRE_CANDLE2::Realize`) | 100 |

Vtables: **0x10006098** `GAME_ENTITY` (11 slots), **0x100060c4** `Entity`
(9 slots), **0x100060e8** `FIRE_CANDLE2` (11 slots), all 100.

The two deleting destructors use the names our PDB keeps: the base's folded
body is `??_EGAME_ENTITY@@UAEPAXI@Z` (report row ``Entity::`scalar deleting
destructor'``; the `??_G` public does not survive) and the class's is
`??_EFIRE_CANDLE2@@UAEPAXI@Z` (report row ``FIRE_CANDLE2::`scalar deleting
destructor'``; the importer keeps the last decorated name at the address, the
vector form, so `??_G` fails to match and the row drops out of the report).

## Contract facts

- **Object 0x670.** The same 0x158 base prefix FIRE/Fire2 use, then `+0x158` the
  api, `+0x15C` the service (both the draw and the "LS" frame source),
  `+0x160` a 64-entry position array (stride 0x0C, 0x300 bytes), `+0x460` the
  64 4-byte state records, `+0x560` the 64 handles (`-1` = free), `+0x660` the
  ready flag, `+0x664` the spawned count and `+0x668`/`+0x66C` the
  `fire3.tf`/`fire4.tf` handles.
- **The state record is `{byte frame; byte gen; byte timer; byte flag;}`.**
  `frame` and `gen` count 0..15, `timer` is a 100 ms byte and `flag` selects the
  texture in the draw pass.
- **The class declares its own destructor** (the only one in the family): it
  walks the 64 handles and releases every non-negative one through
  `SERVICE::v39`, then the compiler emits the vptr stores back to the base
  table. `CreateEntity` calls the base constructor and then installs the class
  table `0x100060e8`.
- **`Init`** clears `m_660`/`m_664`, stores the api **without a null check**
  (the reference dereferences it immediately), takes the service through
  `v50(2)`/`v59`, sets `m_flags = 0x13`, loads both textures through
  `SERVICE::v06`, fails on a negative handle, then zeroes the state array
  (`memset(m_state, 0, 0x100)`) and fills the handle array with `-1` through an
  explicit `for (long i = 0; i < 64; ++i) m_handles[i] = -1;` loop. The loop
  idiom is what reproduces the reference `lea edi, [esi+0x560]` scheduled
  before `mov ecx, 0x40`/`or eax, -1` (a second `memset` puts the `lea` after
  them).
- **`ProcessMessage`** returns -1 on a null message. The type-0x0E payload at
  `message + 0x10` is three floats (`x`, `y`, `z`) followed by **`id` at +0x0C
  (= message +0x1C)**. It is read through the typed cursor union
  `FIRE_CANDLE2_MESSAGE_CURSOR { dword *words; float *floats; }` (the same
  pattern as `DAMAGE`/`WSPOPUP`/`drunkard`), initialized from
  `&message->reserved`: `*cursor.floats++` for x/y/z and `*cursor.words` for
  id. Earlier the source read `message->argument` (`MESSAGE::argument` is
  +0x14, i.e. `y`) and therefore passed the y value as the node id; the id is
  at `payload +0x0C`. For `head.type == 0x0E` the three floats go to the base
  `m_pos`, the node id comes from the fourth word, and `SERVICE::v20(id)` gives
  the frame count. Every frame from `SERVICE::v21(&a, &b, id, i)` whose name
  (at `+0x24`) starts with `"LS"`
  spawns a particle while the count is below 64: the position is the frame
  position at `+0x14` plus `m_pos` (with `+0.01f` on y), the four state bytes
  are `rand() % 2/16/16/100`, the handle comes from `SERVICE::v38()`, and when
  the handle is valid `SERVICE::v40(handle)` returns the object that gets the
  frame position at `+0x0C`, the scale vector `(0.6f, 0.36f, 0.6f)` at `+0x24`
  and `0.3f`/`2.0f` at `+0x30`/`+0x34`. With a non-zero count the pass sets
  `m_660 = 1`.
- **`Execute`** (0x100014f0) returns 0 until `m_660`, adds the delta's low byte
  to each record's timer and, every 100 ms, steps `frame`, then `gen`, and at
  the generation wrap toggles `flag` (`flag = (flag == 0)`).
- **`Realize`** (0x10001570) returns 0 until `m_660`, checks `m_points` (a dead
  pointer test the reference keeps), sets five device states (`0x0F,0`,
  `0x1B,1`, `0x13,0x0A`, `0x14,2`, `0x0E,0`) and draws every spawned particle
  with `v11(x, y, z, 0.15f, m_tex[flag], 1.0f, 4, 4, frame)`.
- **Indexing the member arrays directly is what reproduces the reference.**
  `Realize` was 0.5683 and `Execute` 0.3182 while they walked a local pointer
  (`GAME_VECTOR * pos = m_points;` / `FIRE_CANDLE2_STATE * s = m_state;`);
  `m_points[i]` and `m_state[i]` in the body give both rows 100.00. A kept
  pointer makes the compiler load each byte into a register (and push `edi`
  early); the member form does the reference's in-place `add byte [eax+2], cl`,
  `inc byte [eax]`.
- **`m_660`/`m_664` are signed** (`long`): the reference compares them with
  `jge`/`jle`.

## Residues

- `Init` 0.9783 -> 100 (2026-12-17): replacing the second `memset` with the
  explicit 64-iteration fill loop above aligns the scheduler order of
  `lea edi, [esi+0x560]` with the reference; every instruction matches.
- **`ProcessMessage` raw 0.97546 -> 100 (2026-12-26).** The typed payload
  cursor reproduces the reference payload walk (`eax = message + 0x10`, `add
  eax,4` between the x/y and z/id pairs); `.text` is `0x4712` on both sides.
  The spawn-offset block builds the position through the `__forceinline`
  `MakeFireCandlePos(float, float, float)` helper (the helper's return
  assignment reproduces the constructor-call tuple order that schedules
  `lea edx, [m_points + index]` after `mov eax, [spawnOffset.x]` and the y
  store after `fstp [spawnOffset.z]`). The local `const GAME_VECTOR
  &origin = m_pos;` reference used in the x expression makes the x87 operand
  rank emit `fld [frame.x]` before `fadd [m_pos.x]`; y/z keep `m_pos`
  directly. Do not add user-defined constructors to `GAME_VECTOR` to get
  the same tuple order: their COMDATs perturb ICF survivor names on the folded
  stubs (`??_EGAME_ENTITY`, `?Execute@GAME_ENTITY`) and break the
  catalogue/vtables.
- The earlier raw `dword *values = &message->reserved` + `*values++` +
  `m_pos.bits[i]` shortcut was rejected because it used untyped pointer
  arithmetic and `bits[]` type-punning and bypassed typed payload views. It was
  replaced by the typed `FIRE_CANDLE2_MESSAGE_CURSOR` union above (same idiom
  as the accepted `DAMAGE`/`WSPOPUP`/`drunkard` payload cursors), preserving
  100.00% closure without the raw shortcut.

## P4 union UNCLEAR cleanup (2026-12-31)

- Removed the local `FIRE_CANDLE2_POS` copy of the 3-float vector union;
  `FIRE_CANDLE2_OBJ::scale` and `FIRE_CANDLE2::m_points[64]` now use the
  canonical `GAME_VECTOR` (`x/y/z`, `v[3]`, `bits[3]`, 12 bytes).
- `MakeFireCandlePos`, `nodeScale` and `spawnOffset` use `GAME_VECTOR`; the
  reference-shaping local is `const GAME_VECTOR &origin = m_pos;`.
- Layout probe: `sizeof(FIRE_CANDLE2)=0x670`, `m_points=0x160`, `m_state=0x460`,
  `sizeof(FIRE_CANDLE2_OBJ)=56`, `scale=0x24`, `sizeof(GAME_VECTOR)=12`.
- Analysis build + reccmp `--nolib`: all 18 rows unchanged, Accuracy/Progress
  **100.00%**.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `Fire_Candle2.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (Fire_Candle2)

- Scanner `style_rules_scan.py --module Fire_Candle2 --include-exempt`: candidate=0; only standard `likely_exempt` categories (loop index `i`, coordinates, local scratch/layout placeholders; §4/§9.3).
- Retained exceptions: none.
- Original-engine bug references: #115/#116 preserved; GOG patches: none.
- No code/data-form exceptions remain; acceptance stays 18/18 at 100.00%.

## Original bug fixes (2027-01-02)

- #115: added constructor initialization of API/renderer/handles; Init validates API and renderer and resets node handles before texture loading; destructor checks the renderer before RemoveLight.
- #116: ProcessMessage checks renderer, skips null GetTrack results, and guards GetLight node writes.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
