# EXPLOSION - first round record

Status: **CLOSED** (2026-12-23). 10 module functions, all implemented,
Accuracy **100.00%**, Progress **100.00%**, Implemented 10/10. `datacmp` 2
variables / 0 issues; `verexp` empty; both vtables 100; Rich set identical
including counts (`COMPILER-MATCH`). `.rdata` `0x87f`, `.data` `0xd20` and
`.reloc` `0x57c` equal the reference; our `.text` is `0x46e2`, the same size as
the reference (the folded Entity stub order differs from the reference, see
below). Structure audit: `gap-unexplained` 0, 0 strong structure-only starts, no
`code`/`unclassified` span inside the module range `0x10001000 .. 0x1000164f`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 10/10 |
| `datacmp --all` | 2 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | reference `0x46e2`, ours `0x46e2` (`Init` 620 B, `ProcessMessage` 197 B) |
| `.rdata` / `.data` / `.reloc` | identical (`0x87f` / `0xd20` / `0x57c`) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts (38 / 1 / 40 / 3 / 1 / 10 / 3) |

Every function row is raw 100: the factory, every Entity stub including the
deleting destructor, `Init`, `Execute`, `ProcessMessage`, `Realize` and both
tables are exact. The target row carries `/Ow`; no open row remains.

## Inventory

`python tools/recon/ref_inventory.py --target EXPLOSION`: 120 bodies, **10
module**, 110 library, **0 unknown**; export `0x10001000` (the factory is the
first body, the TOUCH shape). IDA 120 / Ghidra 103, crosscheck ok (18 IDA-only).
`--check-catalogue` reports no missing module body.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity`, `new 0x384`, no argument | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001020 | Entity `ProcessMessage(dword, dword, dword)` (`ret 0Ch`) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001030 | Entity `ProcessMessage(unsigned char *)` (`xor eax,eax; ret 4`) | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x10001040 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001050 | Entity `Realize` (`xor eax,eax; ret 8`) | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001060 | deleting destructor | `??_GEntity@@UAEPAXI@Z` (`Entity::\`scalar deleting destructor'`) | 100 |
| 0x10001080 | `Init` (620 B) | `?Init@EXPLOSION@@UAEHPAX@Z` | 100 |
| 0x100012f0 | `Realize` (472 B) | `?Realize@EXPLOSION@@UAEJKJ@Z` | 100 |
| 0x100014d0 | `ProcessMessage` (197 B) | `?ProcessMessage@EXPLOSION@@UAEJPAE@Z` | 100 |
| 0x100015a0 | `Execute` (168 B) | `?Execute@EXPLOSION@@UAEJK@Z` | 100 |

Vtables: **0x10006098** `EXPLOSION` (9 slots - the class adds no virtuals of its
own) and **0x100060bc** `Entity` (9 slots), both 100.

The reference folded Entity stubs are named by the **analysis PDB survivor**.
The catalogue uses `?ProcessMessage@Entity@@UAEJKKK@Z` (0x10001020, report
`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`),
`?ProcessMessage@Entity@@UAEJPAE@Z` (0x10001030, report `Entity::ProcessMessage(unsigned char *)`),
`?Init@Entity@@UAEHPAX@Z` (0x10001040), `?Realize@Entity@@UAEJKJ@Z`
(0x10001050, report `Entity::Realize`) and `??_GEntity@@UAEPAXI@Z`
(0x10001060, report `Entity::scalar deleting destructor`); the reference
addresses, bodies and vtables all match.

## Contract facts

- **Object 0x384.** `+0x0C` `m_flags` (1), `+0x10` the `fire.tf` handle,
  `+0x84`/`+0x88`/`+0x8C` the emitter origin (the draw adds it to each particle,
  the message pass folds 10% of the payload direction into it), `+0x90` 1.0f,
  `+0x94`/`+0x98` 0, `+0xA0` a 500 ms budget (signed), `+0xA8` the 20-particle
  array (stride 0x24), `+0x378` the api, `+0x37C` the draw service and `+0x380`
  the "eboom" service.
- **The particle is `{dword limit; dword counter; float ratio; pos[3]; vel[3];}`**
  and `limit`/`counter` are **unsigned** (`dword`): `(float)counter / limit`
  then compiles to the reference's `mov [esp+..],0; fild qword [esp+..]` zero
  extension followed by `fidiv dword`. With `long` the row loses 24 points
  (probe TU with `/FA` settled it).
- **`Init`** takes the api, then two services through `v50(2)`/`v50(3)` +
  `v59`, sets `m_flags = 1`, `m_A0 = 500`, the origin to zero, `+0x90 = 1.0f`,
  and caches the `fire.tf` handle in the module global `s_texture` (starts at
  -1; a second `Init` reuses it). The 20 particles then get a *spherical* launch
  direction: `radius = (rand()-0x3FFF) * (1/32767) * 0.09f` and a stack
  `float angle[3]` holding `rand() * (1/32767) * 6.2831998f`, so
  `pos.x = (sin3*sin1*cos2 - cos3*sin2) * radius`,
  `pos.y = (cos3*sin1*cos2 + sin3*sin2) * radius`,
  `pos.z = cos1*cos2*radius`; `vel = pos * 1.1f` through `CVECTOR::operator*`
  (which produces the reference's stack temp-then-copy stores);
  `limit = 2500 + (int)((float)((rand()-0x3FFF) * 700) * (1/32767))`.
  The `angle[3]` array gives the reference frame its `0x28` size: `angle[2]`
  keeps an unused slot because its value stays in x87, and the array prevents
  slot sharing with `cosAngle3`. `EXPLOSION_PARTICLE::pos` and `::vel` are
  `CVECTOR`, so both `Init` and `Realize` use that layout; `Init` now matches
  the reference instruction stream and stack layout exactly (620 B).
- **`Realize`** sets four device states (`0x1B,1`, `0x13,5`, `0x14,4`, `0x0E,0`),
  walks the particles backwards and for `ratio < 1.0f` computes
  `frame = (int)(ratio*8.0f)`,
  `weight = ratio < 0.5f ? 1.0f - 2*ratio : (ratio-0.5f)*2`,
  `t = counter * 0.001f`, `len = |vel|`, `speed = len*t - (t*t*0.0005f)`, a
  **second** `|vel|` for the normalization,
  `normalizedVelocity = velocity / velocityLength`,
  `position = normalizedVelocity * speed` (both through the `CVECTOR`
  operators, with `position` then copied into the particle),
  `scale = (1-ratio)*0.15f`, then
  `DrawGridSprite(pos.x+m_84, pos.y+m_88, pos.z+m_8C, scale, m_handle, weight,
  4, 4, frame)`. The two lengths come from an **inlined helper taking the vector
  by `const` reference** (`EXPLOSION_LENGTH`): VC6 inlines it twice and does
  *not* merge the two `fsqrt`s, which is the reference's shape. One `sqrt(...)`
  expression written twice is merged into a single `fsqrt` (probe TU confirmed),
  and passing the vector by value instead copies it to the stack first. The
  accepted form unpacks `z,y,x` into three locals in the helper, keeps
  `normalizedVelocity` and `position` as `CVECTOR` locals, aliases
  `m_particle[particleIndex].vel` through a `const` reference, and indexes
  `m_particle[particleIndex]` directly: this reproduces the `this+0x374` anchor,
  the `fild qword` counter, the x/y normalization spills and the fill-then-copy
  particle stores instruction for instruction.
- **`ProcessMessage`** returns 0 on a null message; for `head.type == 0x0E` it
  reads the 0x1C-byte body at message `+0x14` through one base pointer
  (`EXPLOSION_MSG_BODY`: `pos` at +0x00, unused dword at +0x0C, `dir` at +0x10),
  copies `pos` into the origin, copies `dir` into a local, adds 10% of it per
  axis, then calls `SERVICE::v01("eboom", &m_origin, 0)` on the second service.
  The single body pointer makes VC6 compute the direction address as
  `lea edx,[eax+0x14]; add edx,0x10` (matching the reference 197-byte body);
  flattening the two vectors into separate fields makes it keep the message
  base live and swap the eax/edx colors (row 0.7500).
- **`Execute`** subtracts the delta from `+0xA0`, walks the particles backwards
  and for `ratio < 1.0f` does `counter += delta`,
  `ratio = (float)counter / limit`, `if (ratio < 1.0) ++alive;`; when nothing is
  alive and the budget went negative it calls the cdecl api slot `0xB4` with
  `(api, 0x0C, 0, (word)m_id, 0)`, the same shape FIRE and the WS modules use.
  The `aliveCount` declaration uses `particleIndex` first and its zero is
  assigned after the budget subtraction (`long particleIndex; long aliveCount;
  m_budget -= (long)delta; aliveCount = 0;`): VC6 then schedules
  `sub eax,esi; push edi; xor ebp,ebp; mov [ecx+0xA0],eax; xor ebx,ebx` as the
  reference body, exact at 168 B.
- **The globals are `static float s_rand_scale = 1.0f/32767.0f; static long
  s_texture = -1;`.** `const` on the float puts it in `.rdata` and shifts both
  vtables by 0x28; non-const lands at `0x10007030` as the reference has it.
  Both need `GLOBAL` markers in the catalogue (a real declaration line, not a
  `//` comment) or every `fmul [<OFFSET4>]` counts as a mismatch.

## Residues

No open function residue: `Init`, `Execute`, `Realize` and `ProcessMessage`
all match the reference exactly (620 B, 168 B, 472 B and 197 B). `Realize`
uses the `CVECTOR` operator forms
`normalizedVelocity = velocity / velocityLength` and
`position = normalizedVelocity * speed`, plus the parenthesized
`(elapsedTime * elapsedTime * 0.0005f)` right-hand side of `speed`; this
reproduces the reference scheduler placement of the integer tail chain
`mov [ecx+8],ebp; mov ecx,[edi+0x37c]; mov edx,[edi+0x10]; mov ebp,[ecx]`
before `fstp st(0); fld 1.0; fsub [esi-0x18]` and `push edx; push ecx; fmul`.

- The message body, emitter origin and direction vectors use the original
  common `CVECTOR` (`COMMON_H/cvector.h`); the closed target remains at
  Accuracy 100.00% / Progress 100.00% with the same effective rows.

## Style-rule audit (EXPLOSION)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-10).
- Scanner: `python tools\recon\style_rules_scan.py --module EXPLOSION --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=1 (r6 1) -> after candidate=0; fixed 1, retained documented exceptions 0. Final global scan candidate 413; EXPLOSION candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 1 | 1 | fixed 1 | `EXPLOSION.h:16-20` inline `EXPLOSION_LENGTH` parameter `v` -> `vector`; callers unchanged (`EXPLOSION.cpp:121,123`) |
| 7-8 | 0 | 0 | - | - |

- Retained exceptions: none.
- Original-engine bug references: #149 preserved; GOG patches: none.
- Cross-module checks: `EXPLOSION.h` changed, included only by EXPLOSION sources; only EXPLOSION rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x46e2` bytes on both sides.
  - reccmp --nolib: 10/10 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.

## Original bug fixes (2027-01-02)

- #149: Avoid dividing by zero velocity length; use zero position when velocity length is zero while preserving nonzero direction behavior.
