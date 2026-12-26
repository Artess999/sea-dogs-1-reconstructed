# Shadow - first round record

Status: **CLOSED** (2026-12-13). 10 module functions, all implemented,
`reccmp --nolib` reads Accuracy **100.00%**, Progress **100.00%**, Implemented
**10/10**. `datacmp` 1 variable / 0 issues (`g_texture` = -1), `verexp` empty,
both vtables 100, Rich set identical including counts (`COMPILER-MATCH`). PE
structural audit: `gap-unexplained` 0, no strong structure-only start, and no
`code`/`unclassified` span in `0x10001000..0x100014c0` (the module's only
code-class span is the CRT `__seh_longjmp_unwind@4` jump table).

One row is an effective-only match: `f4` (raw 0.6684). It is the same
instructions in a different register/schedule assignment - reccmp scores it
100% effective because nothing observes the order. No statement, handler or
body is missing. `ProcessMessage` is a raw 100 under `/Ow` scheduling.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 10/10 (raw sum 9.6684) |
| rows raw below 100 / effective below 100 | 1 / 0 (`f4` 0.6684) |
| `datacmp --all` | 1 variable, 0 issues |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` / `.rdata` / `.data` / `.reloc` | `0x4552` / `0x85f` / `0xd20` / `0x564` against the reference `0x4552` / `0x85f` / `0xd40` / `0x568` |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts, `COMPILER-MATCH`, no ref-only/ours-only |
| structure audit | `gap-unexplained` 0, 0 strong structure-only starts, module range all `padding`/instruction |

The `.data`/`.reloc` difference is one 12-byte string and its relocation: the
reference carries **two** copies of `"coordinator"` (0x10007040 and 0x1000704c)
because the two arguments are two distinct literal objects; our compiler merges
the identical literals in one expression, so one copy survives. Every push still
matches (Init is a literal 100%), and the two strings the module passes are
identical, so this is not a behavioural difference.

## Inventory

`python tools/recon/ref_inventory.py --target Shadow`: 120 bodies, **10 module**,
110 library, **0 unknown**; export `0x10001000`
(`?CreateEntity@@YAPAVEntity@@PAD@Z`, the one-argument factory).

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity`: `new 0x9C`, vptr + `[+0x84] = -1` inlined (there is no separate constructor body) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001030 | `ret 0Ch`, returns 0 | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001040 | `ret 8`, returns 0 (folded pair) | `?f4@Entity@@UAEKKK@Z` (survivor) | 100 |
| 0x10001050 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001060 | `ret 4`, returns 0 (folded 4-way) | `?Execute@Entity@@UAEKK@Z` (survivor) | 100 |
| 0x10001070 | scalar deleting destructor (32 B), stores the Entity table | `??_ESHADOW@@UAEPAXI@Z` | 100 |
| 0x10001090 | `SHADOW::Init` (195 B) | `?Init@SHADOW@@UAEKPAX@Z` | 100 |
| 0x10001160 | `SHADOW::ProcessMessage` (89 B) | `?ProcessMessage@SHADOW@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x100011c0 | `SHADOW::f4` (746 B), the draw | `?f4@SHADOW@@UAEKKK@Z` | 100 effective |
| 0x100014b0 | `ret 4`, returns 0 | `?Realize@SHADOW@@UAEKK@Z` | 100 |

Vtables: **0x10006098** `SHADOW` (9 slots), **0x100060bc** `Entity` (9 slots).
The class overrides `Init`, `Realize`, `f4` and `ProcessMessage`; slot 2
(Execute) and slot 7 (LoadState) stay the shared Entity bodies, slot 8 the folded
`ret 8`. `Realize` is a separate body only because the source declared it.
IDA's `vtables.json` reports 0x10006098 with 18 entries: that is the two 9-slot
tables printed as one run.

## Contract facts

- **Object 0x9C.** `+0x00` vptr, `+0x0C` flags (= 1 in Init), a 0x74 gap,
  `+0x84` target id (-1 in the constructor, -1 again when a message id does not
  resolve), `+0x88` api, `+0x8C` service, `+0x90` the coordinator node,
  `+0x94` the vertical offset, `+0x98` the shade ramp.
- **`Init`** stores the api, builds the service with
  `api->v59(api->v50(2))` (null checks both), loads `"shadow.tf"` through
  `SERVICE::v06` **once per process** into the module global `g_texture`
  (-1 means not loaded), then `v42("coordinator", "coordinator")` and, when the
  returned id is `>= 0`, `v40(id)` into `+0x90`. Flags become 1 and
  `m_offset = rand() * 1.831110552075188e-07f + 0.001f` (0.001 .. ~0.007).
- **The service slots this module needs** were missing from `service.h` and are
  now declared there: slot 0x28 `v10(texture, face*, flag)` draws one face and
  slot 0x74 `v29()` returns the palette descriptor whose `+0x04` is the byte
  ramp. `vapi.h` gained the second string of `v42` and the argument of `v73`
  (the same slots MODULE_LOADER and Binokular call).
- **`ProcessMessage`** has no null check (the message is dereferenced
  immediately). It copies the four head dwords, and for `head.type == 0x0E`
  stores `message->reserved` in `+0x84` and re-resolves it through `v40`; a zero
  answer means -1. It always returns 0.
- **`f4`** first refreshes the shade ramp from `SERVICE::v29()`, resolves the
  target node with `v40(+0x84)` and returns 0 when it is gone. The shade comes
  from the horizontal distance only:
  `index = (long)((float)sqrt(dx*dx + dz*dz) * 255.0f)` clamped to 0xFFFF, the
  byte at `m_palette[index]`, squared, shifted right 8 and stored as
  `(a<<16)|(a<<8)|a` (the reference's shift/or tree, not a multiply by 0x010101,
  which VC6 compiles with `add`s).
- **The four corners** are built from the node position at +0x140/+0x144/+0x148
  (x, y, z) with `+/-0.25` in x and z and `+m_offset` in y, `u` fixed at 0.5,
  the computed colour, back 0xFF000000 and texture coordinates
  (0,0) (1,0) (0,1) (1,1). The frame is 4 x `SHADOW_FACE` (0x20 each), and only
  faces 0 and 1 are drawn.
- **The draw sequence** is `v27(0x0E,0)`, `(0x16,1)`, `(0x0F,0)`, `(0x1B,1)`,
  `(0x15,2)`, `(0x13,1)`, `(0x14,4)`, two `v10(g_texture, &face[0..1], 0)`,
  then `(0x1B,0)`, `(0x16,3)`, `(0x0E,1)`; return 1.
- **`Init` and `ProcessMessage` need their source shape**, too: the
  `VAPI * api = (VAPI *)m_api;` local before the message store is what makes the
  reference load `m_api` before the payload; without it the two instructions
  swap and the row stops at 0.9310. `ProcessMessage` is wrapped in
  `#pragma optimize("w", on)` / `#pragma optimize("", on)`: the reference
  schedules the `GetEntity` argument push before the `+0x84` target store, as
  `/Ow` does; plain `/O2` writes the store before the push (0.9655). The
  pragma resets to command-line options after the function, keeping `Init` and
  `f4` at their `/O2` schedules.

## Residues

1. **`f4` 0.6684 raw, effective 1.0.** The colour chain runs in eax in the
   reference and in ecx in ours, and the four `u = 0.5` stores sit one slot
   later in the reference's schedule. Every reference instruction has a
   counterpart in the same body; the arithmetic, the six calls per face and the
   draw order match.

## Gotchas

- **The destructor symbol.** The reference body at 0x10001070 is the scalar
  deleting destructor that stores the Entity table. Our PDB has both
  `??_GSHADOW@@UAEPAXI@Z` and `??_ESHADOW@@UAEPAXI@Z` at the same address, but
  reccmp's name index resolves only `??_E` ("Failed to match ... with symbol
  '??_GSHADOW@@UAEPAXI@Z'"); the catalogue therefore names it
  `??_ESHADOW@@UAEPAXI@Z`. The row and both vtable slot 0 entries depend on it.
- **The constructor has no body of its own.** `SHADOW() { m_target = -1; }` is
  defined in the class, so `new SHADOW` in `CreateEntity` inlines it: the
  reference's CreateEntity is allocation + vptr + the single -1 store. Defining
  the constructor out of line would add an eleventh module body.
- **`g_texture` is annotated.** `// GLOBAL: Shadow 0x10007030` followed by a
  **real** declaration line (`long g_texture;`, not a commented one) is what
  makes the two global references compare; without it the row reports the
  reference operand as `<OFFSET1>` and `Init` stays at 0.9643.
