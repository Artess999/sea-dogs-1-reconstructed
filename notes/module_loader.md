# MODULE_LOADER - first round record

Status: **CLOSED** (2026-12-13). 11 module functions, all implemented,
Accuracy **100.00%**, Progress **100.00%** (effective), Implemented 11/11; the
raw score is 100.00 (`Init` is exact under `/Ow` scheduling). `datacmp` 0
issues; `verexp` empty; both vtables 100; Rich set identical including the
compiler/build keys (`COMPILER-MATCH`). PE structural audit: no span in the
module range but `padding`/`data`, no strong structure-only start.

Residue: the link order of the five folded `Entity` bodies (bodies identical,
addresses permuted) and the `.data` margin below. Neither is a missing body.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 11/11 |
| raw function rows | 11 at 1.0000 (raw 100.00) |
| `datacmp --all` | 1 variable, 0 issues (`g_pending` MATCH) |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | ours `0x4362`, reference `0x4372` (-16, the asm/CRT body ordering PLAYER also carries) |
| `.rdata` | `0x856` both |
| `.data` | ours `0xee0`, reference `0xd60` (+0x180: four extra `atof` locals) |
| `.reloc` | ours `0x596`, reference `0x556` |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich `COMPILER-MATCH` (C objects 43 vs 39, the `atof` locals) |
| structure audit | `gap-unexplained` 0, 1 outside-IDA start 0 strong, every span in `0x10001000..0x10001320` is `padding`/`data` |

## Inventory

`python tools/recon/ref_inventory.py --target MODULE_LOADER`: 119 bodies,
**11 module**, 108 library, **0 unknown**; export `0x10001000`. IDA 119,
Ghidra 100 (19 IDA-only), crosscheck ok.

| ref address | report row | body / our symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity` | `new 0x90`, one vptr store; `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001020 | `Entity::Init` | `mov eax,1; ret 4`; `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001030 | `Entity::Realize` | `xor eax,eax; ret 8` folded pair (PDB survivor `?CreateState@Entity@@UAEKKK@Z`) | 100 |
| 0x10001040 | `Entity::ProcessMessage(unsigned char *)` | `xor eax,eax; ret 4` folded group; `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x10001050 | `Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)` | `xor eax,eax; ret 0Ch`; `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001060 | ``Entity::`scalar deleting destructor'`` | scalar deleting destructor (32 B); `??_GMODULE_LOADER@@UAEPAXI@Z` | 100 |
| 0x10001080 | `MODULE_LOADER::Init` | `Init` (185 B); `?Init@MODULE_LOADER@@UAEHPAX@Z` | 100 |
| 0x10001140 | `MODULE_LOADER::Execute` | `Execute` (431 B); `?Execute@MODULE_LOADER@@UAEJK@Z` | 100 |
| 0x100012f0 | `MODULE_LOADER::ProcessMessage(unsigned long, unsigned long, unsigned long)` | `ret 0Ch`, returns 0; `?ProcessMessage@MODULE_LOADER@@UAEJKKK@Z` | 100 |
| 0x10001300 | `MODULE_LOADER::ProcessMessage(unsigned char *)` | `ret 4`, returns 0; `?ProcessMessage@MODULE_LOADER@@UAEJPAE@Z` | 100 |
| 0x10001310 | `MODULE_LOADER::Realize` | `ret 8`, returns 0; `?Realize@MODULE_LOADER@@UAEJKJ@Z` | 100 |

Vtables: **0x10006098** `MODULE_LOADER` (9 slots), **0x100060bc** `Entity`
(9 slots). The class overrides `Init`, `Execute`, `Realize` and both
`ProcessMessage` overloads; the three out-of-line stubs in the reference
(`0x100012f0` `ProcessMessage(3-arg)`, `0x10001300` `ProcessMessage(LPBYTE)`
and `0x10001310` `Realize`) do not fold with the identical base bodies - VC6
emits out-of-line member functions without COMDAT, so `/OPT:ICF` cannot merge
them. The base bodies are inline in `entity.h` (COMDAT) and fold as usual.

## Contract facts

- **Object 0x90.** `+0x84` api, `+0x88` world interface, `+0x8C` the slot 0x51
  context. No constructor: `CreateEntity` is `operator new(0x90)` plus one
  vptr store, and the engine zeroes nothing else.
- **`Init`** scheduling (`0x100010ad`/`0x100010ae`): the reference pushes the
  `GetCoreInterface` argument (`eax` from `CreateCore(0)`) before storing it to
  `m_contextIndex` (`[esi+0x8C]`). Plain `/O2` stores first; the translation
  unit's `/Ow` scheduling (`#pragma optimize("w", on)` in `MODULE_LOADER.cpp`)
  produces the reference push/store order and keeps `Execute` byte-identical
  (raw row 98.15 -> 100.00).
- **`Init`** is `api->v51(0)`, then `api->v60(context)` for the *world*, then
  `world->v29(&size[2])` (two longs), the canonical 0x61-byte
  `ENGINE_CAMERA_RECORD` handed to `world->v68`, `api->v30(4)`, and the
  pending flag `g_pending = 1` at `0x10007800`. The view descriptor is
  `m_flags = 1` at +0x00, zeros at +0x30/+0x34 and the screen size at
  +0x38/+0x3C (`m_rect.right`/`m_rect.bottom`). `memset(&viewState.m_rect, 0, 0x10)`
  followed by the two assignments is what reproduces the reference: VC6 inlines
  the 16-byte clear as four stores through one zeroed register and does **not**
  dead-store-eliminate the +0x38/+0x3C zeros (a plain `field = 0; field = x`
  pair is merged and loses the row ~16 points).
- **`Execute`** runs once. `g_pending` guards the whole body (`if (g_pending) {
  ... } return 0;` - the reference jumps to the shared epilogue; an early
  `return 0` produces an inline epilogue and costs 0.13). It loads
  coordinator, sky, shelf, sea (flags `0x40`) and sun through `world->v35`,
  takes `world->v40(sun)` and calls `Realize(1, 0)` on it, then event `0x0E`
  with target `sun`, format `"ffl"` and the ten-argument v1 layout, then
  `world->v75(0)` (the camera object; its `+8` is filled with
  `v35("camera_follow", 0x200, 0)`), then `v40(v42("camera_follow", 0))`,
  `api->v78(&rect[2])` and `ProcessMessage(WM_MOUSEMOVE, 0, id)` where
  `id = (((rect[1]+1)&0xFFFF) << 16) ^ ((rect[0]+1)&0xFFFF)`.
  **The nested call shape matters**: `world->v40(world->v42("coordinator", 0))`
  makes VC6 cache the interface table in `ebx`/`edi` across the two calls, as
  the reference does; two separate locals reload it and cost 0.12 each.
  The XOR operand order decides the register pair (`eax` = the `&0xFFFF` half):
  writing the shifted half first matches the reference.
- **VAPI slots used** (all on the interface obtained from slot 0x51 -> 0x60,
  except where noted): `0x29` two-long screen size, `0x30` dword, `0x35`
  name+flags+0 module/id lookup, `0x40` id -> `Entity *`, `0x42` id from name,
  `0x46` event (called through an `API_EVENT` typedef at `0xB8/4`), `0x51`/`0x60`
  the world pair, `0x68` view descriptor, `0x75` camera, `0x78` rect (on the
  `m_api` member).
- **`0x40160000`** is pushed raw as the seventh event argument (0x40160000 =
  2.34375f); the format string is `"ffl"` and the call passes five trailing
  dwords, exactly as the reference pushes them.
- **Strings** (`coordinator`, `sky`, `shelf`, `sea`, `sun`, `ffl`,
  `camera_follow` x2) are string literals; VC6 puts them in `.data` in this
  project, which is why the reference has them at `0x10007030`.

## The discarded text/number helper (CRT closure)

The reference `.text` is `0x4372` and links the whole printf float cluster
(`__cfltcvt_init`, `__cftoe/f/g`, `__fltout`, `__fptostr`, `___strgtold12`,
`__ld12cvt`, `___dtold`, `_$I10_OUTPUT`, the `__control87` package) plus
`__isctype`/`_tolower`/`__setmbcp`. None of the 11 surviving bodies calls any of
them, so the original translation unit carried code that `/OPT:REF` discarded
while its undefined symbols still pulled the CRT members - the same mechanism
`notes/player.md` measured (`PLAYER`'s library set is this one minus
operator new/delete, plus `__ftol`/`__strcmpi`).

`MODULE_LOADER_TextValue` in `MODULE_LOADER.cpp` reproduces that closure with
the `atof`/`_ecvt`/`strncpy`/`tolower`/`isalpha` shape; it is unreferenced and
leaves no body in the image. With it `.rdata` is byte-length identical to the
reference (`0x856`) and `.text` is within 16 bytes (`0x4362`); without it they
are `0x7c6` and `0x2a6e`. Ours pulls four extra locals (`__atodbl`, `__atoflt`,
`__ld12tod`, `__ld12tof`, `__fpclear`) that the reference does not, which is the
`+0x180` in `.data` and the `43` vs `39` C objects in the Rich table; `PLAYER`'s
accepted closure carries the same extras.

## Residue: the folded base bodies are in a different order

Every body in the module range is byte-identical to the reference, but the
linker places the five folded `Entity` bodies at different addresses:

| report row | reference | ours |
|---|---|---|
| `Entity::Init` (`mov eax,1; ret 4`) | 0x10001020 | 0x10001050 |
| `Entity::Realize` (folded `ret 8` pair) | 0x10001030 | 0x10001020 |
| `Entity::ProcessMessage(unsigned char *)` (folded `ret 4` group) | 0x10001040 | 0x10001060 |
| `Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)` (`ret 0Ch`) | 0x10001050 | 0x10001070 |
| ``Entity::`scalar deleting destructor'`` | 0x10001060 | 0x10001030 |

The five module functions themselves are at the reference addresses
(`0x10001080`, `0x10001140`, `0x100012f0`, `0x10001300`, `0x10001310`) and are
byte-identical apart from data operands. The permutation is a **linker order**
artefact of the object's symbol sequence, which is the fingerprint of the
discarded source (`notes/player.md` records the same class of limit): adding or
removing a single dropped helper, or renaming it, reorders the group (measured:
placing the helper before `CreateEntity` vs after it swaps `Init` and the
destructor). `reccmp` pairs functions by symbol name and both vtables are
compared by name too, so the rows and the tables read 100%; only a byte diff of
the image shows the difference. Not pursued further: a match would be a
coincidence of one guessed symbol sequence.

`datacmp`'s `g_pending` row is exact (`MATCH`); its reference address
(`0x10007800`) is the marker address in the catalogue.

## What a next pass could try

- `.text` `-16`: two 8-byte asm bodies (`__NLG_Notify`, `RtlUnwind`) that IDA
  splits differently; the same deficit `PLAYER` documents.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `MODULE_LOADER.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
