# Fire_Candle2 - first round record

Status: **IN PROGRESS** (2026-12-17). 18 module functions, all implemented,
Accuracy **99.64%**, Progress **99.64%**, Implemented 18/18. `datacmp` 0
variables / 0 issues; `verexp` empty; all three vtables 100; Rich set identical
including counts (`COMPILER-MATCH`). `.rdata` `0x892`, `.data` `0xd40` and
`.reloc` `0x568` equal the reference; `.text` `0x4702` against `0x4712` (16
bytes, the one open row). Structure audit: `gap-unexplained` 1 with **0
non-padding bytes** (the 6-byte `0xCC` gap between the last module body and the
first CRT body), 0 strong structure-only starts, no `code`/`unclassified` span
inside the module range `0x10001000 .. 0x1000166f`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.64%**, Progress **99.64%**, Implemented 18/18 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | ours `0x4702`, reference `0x4712` |
| `.rdata` / `.data` / `.reloc` | identical (`0x892` / `0xd40` / `0x568`) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`, target flag `/Ow`; Rich identical including counts (38 / 1 / 40 / 3 / 2 / 10 / 3) |

Rows at 100: the constructor, every Entity stub, the whole `FIRE_CANDLE2_BASE`
layer, the factory, both deleting destructors, the class destructor,
`Realize`, `f4` and the three tables. Residue: `ProcessMessage` 0.935 (`Init`
is 100).

## Inventory

`python tools/recon/ref_inventory.py --target Fire_Candle2`: 128 bodies, **18
module**, 110 library, **0 unknown**; export `0x10001150`. IDA 128 / Ghidra 108,
crosscheck ok (21 IDA-only). `--check-catalogue` reports no missing module body.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `FIRE_CANDLE2_BASE` constructor (69 B) | `??0FIRE_CANDLE2_BASE@@QAE@XZ` | 100 |
| 0x10001050 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001060 | `xor eax,eax; ret 8` | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x10001070 | `xor eax,eax; ret 4` | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001080 | `ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001090 | deleting destructor (base) | `??_GFIRE_CANDLE2_BASE@@UAEPAXI@Z` | 100 |
| 0x100010b0 | `m_flags = 0x10` | `?Init@FIRE_CANDLE2_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | `ret 4`, returns 0 | `?Realize@FIRE_CANDLE2_BASE@@UAEKK@Z` | 100 |
| 0x100010d0 | six dwords into `+0x140` | `?Set6@FIRE_CANDLE2_BASE@@UAEKKKKKKK@Z` | 100 |
| 0x10001120 | `m_pos[index] = value` | `?SetValue@FIRE_CANDLE2_BASE@@UAEKKM@Z` | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?f4@FIRE_CANDLE2_BASE@@UAEKKK@Z` | 100 |
| 0x10001150 | `CreateEntity`, `new 0x670`, no argument | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001180 | deleting destructor (class) | `??_EFIRE_CANDLE2@@UAEPAXI@Z` | 100 |
| 0x100011a0 | `Init` (172 B) | `?Init@FIRE_CANDLE2@@UAEKPAX@Z` | 100 |
| 0x10001250 | destructor (59 B) | `??1FIRE_CANDLE2@@UAE@XZ` | 100 |
| 0x10001290 | `ProcessMessage` (593 B) | `?ProcessMessage@FIRE_CANDLE2@@UAEKPAUMESSAGE@@@Z` | 0.935 |
| 0x100014f0 | `Realize` (113 B) | `?Realize@FIRE_CANDLE2@@UAEKK@Z` | 100 |
| 0x10001570 | `f4` (250 B) | `?f4@FIRE_CANDLE2@@UAEKKK@Z` | 100 |

Vtables: **0x10006098** `FIRE_CANDLE2_BASE` (11 slots), **0x100060c4** `Entity`
(9 slots), **0x100060e8** `FIRE_CANDLE2` (11 slots), all 100.

The two deleting destructors need the names our PDB keeps: the base's folded
body is `??_GFIRE_CANDLE2_BASE@@UAEPAXI@Z` (the `??_GEntity` public does not
survive) and the class's is `??_EFIRE_CANDLE2@@UAEPAXI@Z` (the importer keeps the
last decorated name at the address, the vector form; `??_G` fails to match and
the row drops out of the report).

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
- **`ProcessMessage`** returns -1 on a null message. The type-0x0E payload is
  `FIRE_CANDLE2_MESSAGE_0E` at `message + 0x10`: `x`, `y`, `z` and **`id` at
  +0x0C (= message +0x1C)**. Earlier the source read `message->argument`
  (`MESSAGE::argument` is +0x14, i.e. `y`) and therefore passed the y value as
  the node id; `payload->id` is the correct field. For `head.type == 0x0E` the
  three floats at `+0x10` go to the base `m_pos`, the node id is now
  `payload->id`, and `SERVICE::v20(id)` gives the frame count. Every frame from
  `SERVICE::v21(&a, &b, id, i)` whose name (at `+0x24`) starts with `"LS"`
  spawns a particle while the count is below 64: the position is the frame
  position at `+0x14` plus `m_pos` (with `+0.01f` on y), the four state bytes
  are `rand() % 2/16/16/100`, the handle comes from `SERVICE::v38()`, and when
  the handle is valid `SERVICE::v40(handle)` returns the object that gets the
  frame position at `+0x0C`, the scale vector `(0.6f, 0.36f, 0.6f)` at `+0x24`
  and `0.3f`/`2.0f` at `+0x30`/`+0x34`. With a non-zero count the pass sets
  `m_660 = 1`.
- **`Realize`** returns 0 until `m_660`, adds the delta's low byte to each
  record's timer and, every 100 ms, steps `frame`, then `gen`, and at the
  generation wrap toggles `flag` (`flag = (flag == 0)`).
- **`f4`** returns 0 until `m_660`, checks `m_points` (a dead pointer test the
  reference keeps), sets five device states (`0x0F,0`, `0x1B,1`, `0x13,0x0A`,
  `0x14,2`, `0x0E,0`) and draws every spawned particle with
  `v11(x, y, z, 0.15f, m_tex[flag], 1.0f, 4, 4, frame)`.
- **Indexing the member arrays directly is what reproduces the reference.**
  `f4` was 0.5683 and `Realize` 0.3182 while they walked a local pointer
  (`FIRE_CANDLE2_POS * pos = m_points;` / `FIRE_CANDLE2_STATE * s = m_state;`);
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
- `ProcessMessage` 0.935: the semantic fix (`payload->id` at `message +0x1C`
  instead of `message->argument` at `+0x14`) and writing `obj->b` before
  `obj->a` leave only codegen form/schedule tie-breaks: the reference walks the
  payload with a cursor (`eax = message +0x10`, `add eax,4` between the x/y and
  z/id pairs), while the typed struct uses base displacements; the
  `m_points[m_664]` store has `lea edx` after `mov eax,[esp+0x1c]` and
  `mov [edx+4],ecx` after `fstp [esp+0x24]` against our earlier placements.
  The earlier raw `dword *values` cursor (which produced the reference walk) was
  removed by the typed-struct cleanup; the remaining difference is form only.
- **Style decision (2026-12-17):** restoring `dword *values = &message->reserved`
  + `*values++` + `m_pos.bits[i]` measured 100.00%* effective and `.text`
  `0x4712`, but it bypasses the named `FIRE_CANDLE2_MESSAGE_0E` fields and uses
  untyped pointer arithmetic with `bits[]` type-punning. That violates the
  "types first / no raw pointer arithmetic" rules, so it was reverted to the
  typed `payload->x/y/z/id` form above (99.64, `ProcessMessage` 0.935). The
  cursor is documented as a rejected codegen-shape shortcut, not an accepted
  residue fix.
