# Binokular - first round record

Status: **IN PROGRESS** (2026-12-13). 9 module functions, all implemented,
Accuracy **99.14%**, Progress **99.14%**, Implemented 9/9. `datacmp` 0
variables/0 issues (the module has no marked data), `verexp` empty, both vtables
100, Rich set identical **including counts** (`COMPILER-MATCH`), and all four
section sizes equal to the reference. PE structural audit: no unexplainable span
in the module range, no strong structure-only start.

Residues: `Init` 0.9412 (store scheduling), `f4` 0.9814 (FPU evaluation order).
The target row carries `/Ow`; it raised Accuracy 97.57 -> 99.14.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.14%**, Progress **99.14%**, Implemented 9/9 |
| function rows below 100 | `Init` 0.9412, `f4` 0.9814 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` / `.rdata` / `.data` / `.reloc` | `0x4382` / `0x862` / `0xd20` / `0x540` - **all four identical to the reference** |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts, `COMPILER-MATCH`, no ref-only/ours-only |
| structure audit | `gap-unexplained` 0, 1 outside-IDA start 0 strong, every span in `0x10001000..0x10001330` is `padding`/`data` |

## Inventory

`python tools/recon/ref_inventory.py --target Binokular`: 117 bodies, **9
module**, 108 library, **0 unknown**; export `0x10001000`. IDA 117, Ghidra 101
(16 IDA-only), crosscheck ok.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity` (`new 0x134`, one vptr store) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001020 | `ret 0Ch`, returns 0 | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001030 | `ret 4`, returns 0 (folded 4-way) | `?Execute@Entity@@UAEKK@Z` (survivor) | 100 |
| 0x10001040 | `ret 8`, returns 0 (folded pair) | `?CreateState@Entity@@UAEKKK@Z` (survivor) | 100 |
| 0x10001050 | scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001070 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001080 | `Init` (90 B) | `?Init@BINOKULAR@@UAEKPAX@Z` | 94.12 |
| 0x100010e0 | the 0xE0 per-frame slot (528 B) | `?f4@BINOKULAR@@UAEKKK@Z` | 98.14 |
| 0x100012f0 | `SetQuad` (62 B, `__stdcall`, 8 args) | `?SetQuad@@YGXPAUBINOKULAR_FACE@@MMMMMMKK@Z` | 100 |

Vtables: **0x10006098** `BINOKULAR` (9 slots), **0x100060bc** `Entity`
(9 slots). The class overrides `Init` and `f4` only; slot 4 is the per-frame
call (`ret 8`), slot 1 `Init`, the rest are the shared `Entity` bodies.

## Contract facts

- **Object 0x134.** `+0x04` id, `+0x0C` flags (`|= 1` in Init), `+0x84` api,
  `+0x88` service, `+0x8C` built flag, `+0x90` four `BINOKULAR_FACE` quads
  (0x20 each), `+0x110` a 0x20-byte copy of the first quad, `+0x130` the
  texture returned by `SERVICE::v06("Binokular2.tf")`.
- **`Init`** is `api->v59(api->v50(2))` for the service, `m_flags |= 1`,
  `m_ready = 0`, `m_texture = service->v06("Binokular2.tf")`. There is **no
  null check** on `api` - the reference dereferences it immediately.
- **The face struct** (the engine's quad, drawn by `SERVICE::v12(face, tex)`):
  `+0x00` float x, `+0x04` float y, `+0x08` float u, `+0x0C` float v (0.5),
  `+0x10` color (0xFFFFFF), `+0x14` back (0xFF000000), `+0x18` float tw,
  `+0x1C` float th. `SetQuad(q, x, y, u, v, tw, th, color, back)` is
  `__stdcall` (the reference body ends `ret 24h`), which is why the row needs
  the `YG` mangling.
- **`f4`** builds the four quads from the camera entity returned by
  `api->v75(0)` on the first call only (`m_ready`), then every frame:
  five `SERVICE::v27(state, value)` calls (`0x0F,0`, `0x1B,1`, `0x13,1`,
  `0x14,3`, `3,3`), two `SERVICE::v12(face, texture)` draws (`&m_face[0]` and
  `&m_face[2]`), then `0x1B,0`, `3,1`, `7,1`, and returns 1.
- **The quad corners** come from the camera view rect at `+0x30`/`+0x34`/`+0x38`/
  `+0x3C`, read in the order top, bottom, left, right (the order of the `fild`s
  in the reference). Left/top get `- 0.1f` (`flt_100060E0` = 0.1f, not 1.0f);
  right/bottom are used raw. The texture v coordinate is `y / (float)size[1]`
  from `api->v29(size)` - computed **inside each call**, not hoisted, or the
  division is emitted once and four `fild`/`fdiv` pairs disappear.
  Corners: `(left,top)` tw 0, `(right,top)` tw 1, `(right,bottom)` tw 1,
  `(left,bottom)` tw 0.

## Residues

1. **`Init` 0.9412.** The body is semantically identical; two scheduling
   clusters differ: (a) the reference stores `m_api` *after* `push 2` and before
   loading the vtable, ours stores it before the push; (b) after `v59` the
   reference stores in the order flags, service, ready, ours service, ready,
   flags, and pushes the texture-name string later. Source variants tried: the
   plain assignment order, `m_flags |= 1` first (0.72), `(VAPI *)api->v50(2)`
   through the parameter with the `v59` on the member (same 0.80). The body is
   90 bytes and every remaining difference is a store/push position.
2. **`f4` 0.9814.** One instruction: the reference loads `[eax+0x34]` first and
   ours differs in the last FPU pair's slot assignment; the arithmetic, the
   constants, the four calls and the draw sequence match.

## No discarded helper

Unlike `MODULE_LOADER`, Binokular's own code uses floating point and the quads,
so the reference CRT closure (`__fpmath`, `__fpclear`, `__cfltcvt_init`, the
float cluster) is pulled by the surviving bodies: our `.text`, `.rdata`, `.data`
and `.reloc` are **exactly** the reference sizes and the Rich table matches
including counts. No dropped COMDAT is needed.
