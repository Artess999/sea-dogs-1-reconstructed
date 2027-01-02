# Binokular - first round record

Status: **CLOSED** (2026-12-17). 9 module functions, all implemented,
Accuracy **100.00%**, Progress **100.00%**, Implemented 9/9. `datacmp` 0
variables/0 issues (the module has no marked data), `verexp` empty, both vtables
100, Rich set identical **including counts** (`COMPILER-MATCH`), and all four
section sizes equal to the reference. PE structural audit: no unexplainable span
in the module range, no strong structure-only start.

Closed in two source-form changes: `SetQuad` is a non-static member of
`BINOKULAR` (`__thiscall`), and `Init` calls both `v50`/`v59` through the
`m_api` member. The target row carries `/Ow`; it raised Accuracy 97.57 -> 99.14
before the `SetQuad` member change, then 99.14 -> 99.35 before `Init` closed the
last row.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 9/9 |
| function rows below 100 | none |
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
| 0x10001020 | `ret 0Ch`, returns 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001030 | `ret 4`, returns 0 (folded 4-way) | `?f2@Entity@@UAEKK@Z` | 100 |
| 0x10001040 | `ret 8`, returns 0 (folded pair) | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001050 | scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001070 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001080 | `Init` (90 B) | `?Init@BINOKULAR@@UAEHPAX@Z` | 100 |
| 0x100010e0 | `Realize` per-frame slot (528 B) | `?Realize@BINOKULAR@@UAEJKJ@Z` | 100 |
| 0x100012f0 | `SetQuad` (62 B; non-static member) | `?SetQuad@BINOKULAR@@QAEXPAUTEXTURED_SPRITE_FACE@@MMMMMMKK@Z` | 100 |

Report display rows are `Entity::ProcessMessage` (0x10001020),
`Entity::LoadState` (0x10001030), `Entity::Realize` (0x10001040),
`Entity::`scalar deleting destructor'` (0x10001050), `Entity::Init` (0x10001070),
`BINOKULAR::Init` (0x10001080), `BINOKULAR::Realize` (0x100010e0) and
`BINOKULAR::SetQuad` (0x100012f0); the folded catalogue symbols above are the
ones present in our analysis PDB.

Vtables: **0x10006098** `BINOKULAR` (9 slots), **0x100060bc** `Entity`
(9 slots). The class overrides `Init` and `Realize` only; slot 4 is the per-frame
call (`Realize`, `ret 8`), slot 1 `Init`, the rest are the shared `Entity` bodies.

## Contract facts

- **Object 0x134.** `+0x04` id, `+0x0C` flags (`|= 1` in Init), `+0x84` api,
  `+0x88` service, `+0x8C` built flag, `+0x90` four `TEXTURED_SPRITE_FACE` quads
  (0x20 each), `+0x110` a 0x20-byte copy of the first quad, `+0x130` the
  texture returned by `SERVICE::v06("Binokular2.tf")`.
- **`Init`** is `m_api->v59(m_api->v50(2))` for the service, `m_flags |= 1`,
  `m_ready = 0`, `m_texture = service->v06("Binokular2.tf")`. There is **no
  null check** on `api` - the reference dereferences it immediately. Both
  virtual calls go through `m_api`, not through the `api` parameter:
  `m_api = (VAPI *)api; m_service = (SERVICE *)m_api->v59(m_api->v50(2));`.
- **The face struct** (the engine's quad, drawn by `SERVICE::v12(face, tex)`):
  `+0x00` float x, `+0x04` float y, `+0x08` float u, `+0x0C` float v (0.5),
  `+0x10` color (0xFFFFFF), `+0x14` back (0xFF000000), `+0x18` float tw,
  `+0x1C` float th. `SetQuad(quad, x, y, u, v, tw, th, color, back)` is a
  non-static member of `BINOKULAR` (`__thiscall`; hidden `this` in `ecx`, no
  `this` use in the body). VC6's `__thiscall` pops its stack arguments like
  `__stdcall` (the body ends `ret 24h`), so the 62-byte body is unchanged while
  each call site sets `mov ecx, ebx`.
- **`Realize`** builds the four quads from the camera entity returned by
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

None. Both earlier rows are resolved:

- **`Init` 94.12 -> 100 (2026-12-17).** With the inner call written through
  `(VAPI *)api` the compiler emitted `mov eax, edi; call [eax + 0xc8]` (instead
  of the reference `call [edi + 0xc8]`), shifted the following store/push
  positions by 8 bytes and cost a point. Writing both receivers through `m_api`
  (`m_api->v59(m_api->v50(2))`) removes the `eax` copy and reproduces the exact
  reference stream, including the `mov ecx, [esi + 0x84]` reload before `v59`;
  every instruction and the 8-byte shorter body align. The outer call still
  reloads `m_api` from memory, so `m_api` is stored before the argument push.
- **`Realize` 0.9814 -> 100 and `SetQuad` (2026-12-17).** With `SetQuad` declared
  as a free `__stdcall` function every other instruction matched; the only
  difference was four missing `mov ecx, ebx` (`this` setup) at the four
  `SetQuad` call sites (`0x113c`, `0x11b0`, `0x11d4`, `0x1219`), which also made
  ours 8 bytes shorter inside `Realize` (`.text` stayed `0x4382` through padding).
  `c2/lower/assign_register_argument.c` in the decompiled compiler shows the
  mechanism: a non-`fastcall` convention passes its first argument in
  `g_thiscall_arg_regs` (`ecx`). Declaring `SetQuad` as a member of `BINOKULAR`
  reproduces all four instructions and makes both `Realize` and `SetQuad` exact.
  Catalogue symbol updated to
  `?SetQuad@BINOKULAR@@QAEXPAUTEXTURED_SPRITE_FACE@@MMMMMMKK@Z`.

## No discarded helper

Unlike `MODULE_LOADER`, Binokular's own code uses floating point and the quads,
so the reference CRT closure (`__fpmath`, `__fpclear`, `__cfltcvt_init`, the
float cluster) is pulled by the surviving bodies: our `.text`, `.rdata`, `.data`
and `.reloc` are **exactly** the reference sizes and the Rich table matches
including counts. No dropped COMDAT is needed.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `BINOKULAR.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (Binokular)

- Tree state: branch `main`, HEAD `fa18cd7f`; unstaged batch S-2 edits (SM-04).
- Scanner: `python tools\recon\style_rules_scan.py --module Binokular --include-exempt --json %TEMP%\opencode\style-audit-after-s2.json`
- Summary: before candidate=8 (r6 8) -> after candidate=0; fixed 8, retained 0. Final global scan candidate 468; Binokular candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5, 7-8 | 0 | 0 | - | - |
| 6 names | 8 | 8 | fixed 8 | `BINOKULAR.h:18` and `BINOKULAR.cpp:62-73` `SetQuad` params `u/v/w/h` -> `texU/texV/texWidth/texHeight` (write `u/v/tw/th`); `x/y` remain conventional coordinates |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `BINOKULAR.h` included only by `BINOKULAR.cpp`; only Binokular rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x4382` bytes on both sides.
  - reccmp --nolib: 9/9 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none (100.00%).

## Original bug fixes (2027-01-02)

- #388: Init checks null API/service and INVALID_TEXTURE result, returning 0 on failure.
