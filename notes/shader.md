# SHADER — screen veil record

Status: **CLOSED** (2026-12-17). 17/17 module bodies implemented and matched;
`reccmp --nolib` Accuracy **100.00%** / Progress **100.00%**. All seventeen
rows are raw 100. `datacmp` 0 issues,
`verexp` empty, all three vtables 100, PE audit clean; Rich identical including
counts (`COMPILER-MATCH`). The target row carries `/Ow`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 17/17 |
| `datacmp --all` | 3 variables, 0 issues (`g_face`, `g_interface`, `g_texture`) |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x4792` on both sides |
| `.rdata` | `0x89f` on both sides (accepted; analysis `0x8bf`) |
| `.data` | `0xec0` on both sides; globals at reference addresses `0x100077d0`, `0x10007878`, `0x1000795c` |
| `.reloc` | ref `0x5c2`, ours `0x5bc` (same 593 relocation entries; block/padding layout differs) |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **two** of them) + RTM `VC98\LIB`, `/ML`; target flag `/Ow`; Rich identical including counts, `COMPILER-MATCH` |

## Inventory

`ref_inventory`: 126 bodies, **17 module**, 109 library, 0 unknown; export
`0x10001150`. The module's own code is the prefix `0x10001000..0x10001725`;
`0x10001730` is `??3` (operator delete).

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY::GAME_ENTITY` (69 B) | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | shared Entity scalar deleting destructor | `??_EGAME_ENTITY@@UAEPAXI@Z` | 100 |
| 0x10001070 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001080 | folded `ret 8` group | `?Realize@Entity@@UAEJKJ@Z` (report `Entity::Realize`) | 100 |
| 0x10001090 | folded `ret 4` group | `?ProcessMessage@Entity@@UAEJPAE@Z` (report `Entity::ProcessMessage(unsigned char *)`) | 100 |
| 0x100010a0 | `ret 0C` | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x100010b0 | `m_0C = 0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010c0 | six float stores at +0x140 | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | `m_value[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001130 | `ret 4`, returns 0 — **both** the ProcessMessage and Execute slot | `?Execute@GAME_ENTITY@@UAEJK@Z` (report `GAME_ENTITY::ProcessMessage`) | 100 |
| 0x10001140 | `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001150 | `CreateEntity` (0x198 bytes) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001180 | `SHADER` scalar deleting destructor | `??_ESHADER@@UAEPAXI@Z` | 100 |
| 0x100011c0 | `Init(api)` (604 B) | `?Init@SHADER@@UAEHPAX@Z` | 100 |
| 0x10001420 | `Execute(delta)`, returns 1 | `?Execute@SHADER@@UAEJK@Z` | 100 |
| 0x10001430 | `Realize(delta, unused)` (420 B) | `?Realize@SHADER@@UAEJKJ@Z` | 100 |
| 0x100015e0 | `ProcessMessage` (325 B) | `?ProcessMessage@SHADER@@UAEJPAE@Z` | 100 |

`GAME_ENTITY` declares no destructor, so Entity's `??_G` serves all three
tables (the derived class's own destructor is a body of its own because it
calls the sound service's `SetMasterVolume`).

## Tables and the two translation units

Three 9/11-slot tables, contiguous at `0x10006098`, `0x100060c4`,
`0x100060e8`:

- `0x10006098` **GAME_ENTITY**, 11 slots: Entity's 9 plus `SetValue` and
  `SetAllValues`. It overrides Init (0x100010b0), ProcessMessage (0x10001130,
  also the inherited Execute slot) and Realize (0x10001140, returns 1).
- `0x100060c4` **Entity**, 9 slots.
- `0x100060e8` **SHADER**, 11 slots: its own destructor, Init, Execute,
  Realize, ProcessMessage; `SetValue`/`SetAllValues` inherited.

`CreateEntity` is `new SHADER`; VC6 inlines the derived constructor into it and
calls the base constructor (it lives in the other translation unit), which is
why the reference's `CreateEntity` is `operator new(0x198)` + `call
GAME_ENTITY::GAME_ENTITY` + the derived vptr store.

The linker order is `BASE.cpp` then `SHADER.cpp`; that reproduces the
reference layout (`GAME_ENTITY` at 0x10001000, `CreateEntity` at 0x10001150,
the derived bodies after it). The derived `Execute`/`Realize` are non-COMDAT
out-of-line definitions, so they do not fold into the Entity stubs, while
the base `ProcessMessage`/`Execute` slots *do* share one body (both slots
point at 0x10001130).

Object: `GAME_ENTITY` is 0x158 bytes, `SHADER` 0x198.

```
+0x004  m_04, this entity's id ("shader" tag search skips it)
+0x00C  m_0C (1 from Init, 0x10 from the base Init)
+0x010  m_10  = -1         (base ctor)
+0x018  m_18  = 1          (base ctor)
+0x084  m_quad[16], zeroed by the base ctor
+0x104  m_104[3], zeroed
+0x140  m_value[6], the SetValue/SetAllValues array
+0x158  m_target, m_flag, m_end, m_current, m_ratio, m_base, m_scale,
+0x174  m_alpha, m_base2, m_scale2      (the fade state)
+0x18C  m_api
+0x190  m_render   (context 2)
+0x194  sound service `SOUND_API *` (context 3; source field currently
        named `m_material`)
```

## Interface slots this module proves

| offset | slot | use |
|---|---|---|
| 0x18 | v06 | renderer: load a texture by name — `"toolbar\\white-zapolnenie.tf"` |
| 0x24 | SOUND_API slot | `SOUND_API::SetMasterVolume(float)` — the alpha |
| 0x30 | v12 | renderer: `v12(face, texture)` — draws the quad |
| 0x50 | v50 | `v50(2)` renderer / `v50(3)` sound — the context kind |
| 0x59 | v59 | `v59(kind)` — the context object |
| 0x6C | v27 | renderer: `v27(state, value)` — 15/27/19/20 while fading, 27 afterwards |
| 0x74 | v29 | screen size |
| 0x7C | v31 | current interface descriptor (0xE4) |
| 0xA8 | v42 | `v42("shader", 0)` — the first tagged object |
| 0xAC | v43 | the next "shader" object, returns 0 at the end |
| 0xB4 | v45 | event `(12, 0, id, 0)` — posted for every other shader and when the fade is done |

Two slot numbers are easy to get wrong here and cost real rows: the event is
**0xB4** (45), not the `0xB8` `TOOLS_LAUNCHER` uses, and `v42` is the ordinary
two-argument `v42(name, 0)` — an earlier reading of the `push 0` at
`0x100013c3` as unrelated code produced a one-argument call through a cast,
which cost 2 points on `Init` and the whole event loop. `vapi.h` gained
`v31`/`v32`/`v43`/`v52`/`v65`/`v77` from `TOOLS_LAUNCHER`; the context-3
context is the shared `SOUND_API` and slot 0x24 is
`SOUND_API::SetMasterVolume` (not a `SERVICE` slot).

## Behaviour

- `GAME_ENTITY::GAME_ENTITY`: zeroes `m_quad` (0x40 B), `m_104` (12 B) and
  `m_value` (0x18 B), sets `m_18 = 1` and `m_10 = -1`.
- `Init`: remembers the api, takes the renderer (context 2) and the sound
  service (context 3) through `v50`/`v59`, bails if there is no renderer, asks the api
  for the screen size, then builds the five faces of the full-screen veil:
  colour `0xFFFFFF`, back `0xFF000000`, `u = 0`, `v = 0.5`, corners
  `(0,0) (w,0) (w,h) (0,h)`; `g_face[4]` is a copy of the first face. The fade
  state is reset to 1.0, the fill texture is loaded, the current interface
  descriptor is copied to `g_interface`, and every other object tagged
  `"shader"` gets event 12.
- `ProcessMessage`: type `0x4046` seeks the fade to `argument[0]`; type `0x0D`
  starts one — `[0x10]` is the target (sign = direction), `[0x14]` the
  "apply alpha" flag, `[0x18]` the frame count. A positive target starts from
  0 with a positive scale, a negative one from 1 with a negative scale.
- `Realize`: while `m_current < m_end`, sets render states 15/27/19/20, maps the
  current value through `base + current*scale/end` into a grey level
  (`level | level<<8 | level<<16`) and writes it into every face's colour,
  advances by the delta, pushes the alpha (`base2 + current*scale2/end`,
  clamped to 0..1) to the sound service, draws `g_face` and `g_face[2]` with the
  texture and clears state 27. Once the fade has run out it sets the alpha to
  1, posts event 12 and stops drawing.
- `Execute` returns 1 without doing anything; `GAME_ENTITY`'s folded
  `ProcessMessage`/`Execute` body returns 0 and base `Realize` returns 1.

## Residues

1. **`Init` exact (100, 2026-12-26).** The source must initialize each face as
   one complete block (`color`, its position/uv fields, then `back`) instead of
   grouping all four colours/backs before the zero blocks. With the per-face
   order VC6 keeps both constants live (`ecx = 0xFFFFFF`, `eax = 0xFF000000`)
   and reproduces the reference's interleaved `back` stores and `mov ecx, 8`
   placement. The earlier grouped-order source was a raw 96.90 scheduler
   residue (effective 100).
2. **`Realize` exact (100, 2026-12-17).** The formula shape matters: `float span =
   (float)m_end` before the expression, `float ratio = ... / span + m_base` and
   a separate `m_ratio = ratio` are what produce the reference's `fild end` /
   `fild cur` / `fmul scale` / `fdiv st(1)` (the divisor has to survive for the
   alpha expression, which then reuses `fdivrp st(1)`); with a plain
   `(float)m_end` in both expressions VC6 fuses the conversion into `fidiv`.
   The level is `dword level = (long)(ratio * 255.0f); dword color = (level <<
   8) | level; color = (color << 8) | level;` - writing it as one
   `level | (level << 8) | (level << 16)` gives the same value in the other
   register and cost 20 points. The last tie-break was the loop-bound operand:
   the reference addresses are `g_face` `0x100077d0`, an unreferenced 8-byte
   global at `0x10007870` (nothing in the image references it), `g_interface`
   `0x10007878` and `g_texture` `0x1000795c`, giving `cmp eax, 0x10007880`
   (`g_interface[8]`). Plain zero-filled statics go to `.bss`, where VC6
   orders them by size and drops the unreferenced `g_gap`, putting `g_texture`
   first and `g_face` 8 bytes later (`g_interface[16]`). Explicit zero
   initialization keeps the four statics in `.data` in declaration order, with
   `g_gap[2]` occupying the reference slot, and `Realize` is raw 100. `.data` is
   `0xec0` on both sides.
3. **`ProcessMessage` exact (100, 2026-12-17).** The typed
   `SHADER_MESSAGE_CURSOR` union restores the reference payload walk: `eax`
   points at `message->reserved`, `m_target = *cursor.words++` emits the
   `mov ecx,[eax]; add eax,4` pair, then `cursor.words[0]` / `cursor.words[1]`
   read the flag and end from `[eax]` / `[eax+4]`. A `switch ((long)msg.type)`
   with `case 0x0D` before `case 0x4046` makes the first `cmp` test `0x0D` and
   jumps over the inline `0x4046` body to the out-of-line `0x0D` block. Target
   flag `/Ow` is essential for the register allocation: without it the body is
   84 instructions (target kept in `ecx`, flag in `edx`) instead of the
   reference's 83 (flag `ecx`, end `edx`, target reloaded into `eax`); with
   `/Ow` the whole row is instruction-identical and the module `.text` grows
   from `0x4782` to the reference `0x4792`.

## Catalogue: the CRT startup markers must sit on the body start

The first run read `18/18` at 96.25 with a `__DllMainCRTStartup@12` row at
91.78. That row was not a code difference: the catalogue had
`__CRT_INIT@12` at `0x100017df` (inside the 184-byte body that starts at
`0x100017c3`) and `__DllMainCRTStartup@12` at `0x10001c2f` (not a body start at
all). With no marker on `0x1000187b`, the reference's `DllEntryPoint` body was
paired with our `__DllMainCRTStartup@12` and every call operand in it rendered
as `<OFFSETn>`, so the row could never reach 100. The addresses are the ones
`reports/inventory/SHADER.json` reports (`__CRT_INIT@12` `0x100017c3`,
`DllEntryPoint`/`__DllMainCRTStartup@12` `0x1000187b`, `_DllMain@12`
`0x10002659`); with them the body is a LIBRARY entity again, `--nolib` drops
it, and the report reads **17/17 at 96.51** — the same shape as
`MODULE_LOADER`, which never listed the row. (After the `Realize`/`ProcessMessage`
work the same report reads 17/17 at 100.00; the marker fix is worth 0.26
points on its own because the spurious row was dragging the mean down.)

## Missed-method audit

`blindspots --module SHADER`: 126 procedures, `gap-unexplained: 1` (**0 with
non-padding bytes**), 0 strong structure-only starts, 1 outside-IDA start
(`0x10005028`, inside `__setmbcp`, CRT). `structure_audit` finds no `code`,
`unclassified` or `data` span in the module's own range
`0x10001000..0x10001725`: every span there is padding.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: SHADER: acc 100.00->99.26 (d=-0.74) rows=20->20 fc=17->17 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x100015e0 match SHADER::ProcessMessage:1.0000->SHADER::ProcessMessage:0.8743
SHADER ProcessMessage uses typed cursor Peek+Skip; remaining diff is load/store scheduling tie-break.

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **100.00%**, Progress **100.00%**, Implemented **17/17**; rows vs `baseline-batchG`: no score regression.
- `SHADER::ProcessMessage` restored by the typed cursor header forms; row matches baseline.

## P5 named constants

- Touched files: `SHADER.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (SHADER)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-09).
- Scanner: `python tools\recon\style_rules_scan.py --module SHADER --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=1 (r8 1) -> after candidate=0; fixed 1, retained documented exceptions 0. Final global scan candidate 413; SHADER candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-7 | 0 | 0 | - | - |
| 8 magic/capacity | 1 | 1 | fixed 1 | `SHADER.cpp:8` `SHADER_GAP_DWORD_COUNT 2`; `:11` `g_gap[...]` preserves the unreferenced 8-byte `.data` gap (`notes/shader.md` Residues item 2) |

- Retained exceptions: none.
- Original-engine bug references: #147/#148 and #494 preserved; GOG patches: none.
- Cross-module checks: `SHADER.h` unchanged and included only by SHADER sources; only SHADER rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x4792` bytes on both sides.
  - reccmp --nolib: 17/17 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.

## Original bug fixes (2027-01-02)

- #147: Constructor and Init initialize all fade fields and ProcessMessage resets level/alpha scales for target == 0.
- #148: Init rejects a missing sound/material service; constructor and destructor guard m_material and all master-volume uses check it.
- #494: SHADER::Init checks GetGameConfig() for null before memcpy into g_interface.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
