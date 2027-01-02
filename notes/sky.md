# sky - procedural sky dome

Status: **IN PROGRESS** (2027-01-01). All 11 module bodies are implemented and
matched (`Accuracy/Progress 99.336161%`), `datacmp` 0 variables / 0 issues,
`verexp` empty, both vtables 100%, PE audit clean in the module range. One raw
row remains below 100 (`SKY::Realize` 92.70); `SKY::SKY`, `SKY::Execute` and
`SKY::ProcessMessage` are closed at 100.00%. Original-engine bugs recorded:
#328, #329 (behavior preserved). The remaining row differs only in compiler codegen/layout tie-breaks
and statement-for-statement functionality is complete. `SKY::ProcessMessage`
was reconstructed with the original
payload cursor walk, the packed-color byte extraction order, and the CVECTOR
`operator*=` normalisation; the module uses the same release flag set as the
sibling weather modules (`/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`, including
`/Ow` alias analysis). `SKY::Realize` was improved by reconstructing the
sequential `dot`/`faceY` shade temporaries, the `camPos` copy from the canonical
`ENGINE_CAMERA_RECORD::m_vecA`, inline
angle expressions, and loop-update ordering. Writing the first three face
vertices in x/y/z field order also matches the reference's expression schedule
and raises the row to 92.70; the remaining instruction mismatches are x87
scheduling, stack-slot-coloring ties, and base-register addressing.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.336161%**, Progress **99.336161%**, Implemented 11/11 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | ref `0x6b62`, accepted/analysis `0x6b62` (matches; `.text` parity between accepted and analysis confirmed) |
| `.rdata` | ref `0x9a9`, accepted `0x9a9` (analysis `0x9c9`, debug directory) |
| `.data` | ref `0x1040`, ours `0x1040` |
| `.reloc` | ref `0x72c`, ours `0x72a` |
| toolchain | VS6 **SP3** (`0x0b/8447` module object, **one** TU) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`; Rich identical including counts, `COMPILER-MATCH` |
| analysis parity | `.text` `0x6b62` on both accepted and analysis builds |
| structure audit | no span in the module range `0x10001000..0x10001b6f`; `gap-unexplained` 1 (0 non-padding bytes), 0 strong structure-only starts, 1 outside-IDA start (0 strong); the 4 `code` spans and 17 `unclassified` spans all lie in the CRT range above the module |

## Inventory

`ref_inventory` reports 1 module + 3 unknown because IDA merged the export
tail-jump with the constructor and split neither `0x10001020` nor
`0x10001070`; Ghidra gives `0x10001020` (74 B) and `0x10001070` (180 B).
The real module prefix is `0x10001000..0x10001b6f`, then `??2` at
`0x10001b70` (CRT). Eleven real module bodies, all catalogued:

| ref address | body | catalogue symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity` (27 B): `new 0xD8`, tail-jumps to the ctor | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001020 | `SKY::Init` (74 B) | `?Init@SKY@@UAEKPAX@Z` | 100 |
| 0x10001070 | `SKY::SKY` (180 B) | `??0SKY@@QAE@XZ` | 100 |
| 0x10001130 | `ret 0C`, returns 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001140 | shared scalar deleting destructor (writes Entity table, `??3`) | `??_GSKY@@UAEPAXI@Z` | 100 |
| 0x10001160 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001170 | folded `ret 4`, returns 0 group | `?ProcessMessage@Entity@@UAEJPAE@Z` (survivor) | 100 |
| 0x10001180 | folded `ret 8`, returns 0 group | `?CreateState@Entity@@UAEKKK@Z` (survivor) | 100 |
| 0x10001190 | `SKY::Realize` (2099 B) - dome grid draw | `?Realize@SKY@@UAEJKJ@Z` | 92.70 |
| 0x100019d0 | `SKY::Execute` (75 B) - phase accumulator | `?Execute@SKY@@UAEKK@Z` | 100 |
| 0x10001a20 | `SKY::ProcessMessage` (328 B) - type `0x0E` setup | `?ProcessMessage@SKY@@UAEKPAE@Z` | 100 |

The folded `ret 8` survivor is `?CreateState@Entity@@UAEKKK@Z` for this
translation-unit order (the ctor emits the vtables; `?f4@Entity` is the same
folded body but is not the survivor the linker keeps here). Both vtables are
9 slots:

- **SKY** at `0x100080a8`: destructor, `SKY::Init`, `Entity::ProcessMessage`
  stub, `SKY::Execute`, `SKY::Realize`, `Entity::ProcessMessage` (3-arg
  folded stub), `SKY::ProcessMessage`, folded `ret 4`, folded `ret 8`.
- **Entity** at `0x100080cc`: destructor, `Entity::Init`, folded `ret 4` x3,
  folded `ret 8` x2, and the folded Entity stubs.

IDA's `vtables.json` reports one 16-slot table at `0x100080b0` (starting at
slot 2 of SKY); the two real 9-slot tables are annotated at `0x100080a8` and
`0x100080cc`.

## Object layout (0xD8)

```
+0x000  vptr
+0x004  Entity fields (unused here)
+0x00C  m_flags (Init sets 1)
+0x010  long m_handle (ctor -1; passed to SERVICE::v10 as the texture handle)
+0x014  pad to +0x084
+0x084  float m_84  phase accumulator (0 .. 1, Execute)
+0x088  float m_88  ctor 0 (unused in Realize)
+0x08C  float m_8C  ctor 0.5 (unused in Realize)
+0x090  VAPI *m_api
+0x094  SERVICE *m_service (api->v59(api->v50(2)))
+0x098  float m_98  ctor 0.5 (unused in Realize)
+0x09C  float m_9C  ctor 0.002 (grid texel scale)
+0x0A0  float m_A0  ctor 0 (phase speed)
+0x0A4  float m_A4  ctor 1.0 (pow exponent)
+0x0A8  long m_A8  colour range high (ctor 0xFF)
+0x0AC  long m_AC  full dword at msg+0x1C
+0x0B0  long m_B0  colour range low (ctor 0xFF)
+0x0B4  dword m_B4 colour (ctor 0xFFFFFF)
+0x0B8  long m_B8  timer (ctor 0)
+0x0BC  long m_BC  randomize enable (ctor 0)
+0x0C0  CVECTOR m_light  light x/y/z (ctor {0,0,1})
+0x0CC  long m_CC  channel R scale (ctor 0)
+0x0D0  long m_D0  channel G scale (ctor 0)
+0x0D4  long m_D4  channel B scale (ctor 0)
```

## Interface slots

| offset | slot | use |
|---|---|---|
| API 0xC8 | v50 | context `2` |
| API 0xEC | v59 | resolve context to `SERVICE` |
| API 0x12C | v75 | call `v75(0)` -> `ENGINE_CAMERA_RECORD` (`m_vecA` camera pos +0x18, `m_vecB` look dir +0x24) |
| SERVICE 0x28 | v10 | draw one 3-vertex face: `(texture, &face[0], 0)` |
| SERVICE 0x6C | v27 | state pair: `0x0E` (0/1), `0x17` restore |
| SERVICE 0x70 | v28 | get state `0x17` into an 8-byte local; only first dword restored |

`SKY_FACE` is 0x20 bytes: `x,y,z,u,color,shade,tw,th`. The module never writes
`u` (+0x0C); `color` (+0x10) is `m_B4` and `shade` (+0x14) is the packed
per-vertex dword below. One face pointer is drawn as a triangle of three
consecutive vertices; `Realize` fills `face[0..2]`, calls `v10`, overwrites
`face[0]` with the fourth corner and calls `v10` again.

## Message type 0x0E (`ProcessMessage`)

Payload dwords start at `message->reserved` (+0x10):

- `[0]` -> `m_9C`, `[1]` -> `m_A0` (floats, raw dwords)
- `[2]` high byte -> `m_B0`
- `[3]` full -> `m_AC`; byte2 -> `m_CC`, byte1 -> `m_D0`, byte0 -> `m_D4`
- `[4]` high byte -> `m_A8`
- `[5]` low 24 bits -> `m_B4`; bit 24 (`(long>>24)&1`) -> `m_BC`
- `[6]` -> `m_C0`, `[7]` -> `m_C4`, `[8]` -> `m_C8` (light vector)
- `[9]` -> `m_A4` (pow exponent)

Then `(m_C0,m_C4,m_C8)` is normalised by `1/sqrt(x^2+y^2+z^2)`. A null
message returns 0; any non-null message returns 1, with no work for other
types.

## Behaviour

- **Construct**: sets the ctor fields from the table above, `m_handle = -1`,
  assigns a local `CVECTOR light = {0,0,1}` to `m_light` (reproducing the
  reference 0x0C stack frame and `lea` to `+0xC0`), vptr to the SKY table.
  Placing `m_handle` before `m_phase`, the two 0.5 stores after them, and the
  local light after the random fields reproduces the reference store order
  and `edx`/`ecx` constant registers at 100.00%.
- **Init**: stores `api`, takes the context-2 service through `v50(2)`/`v59`,
  sets `m_flags = 1`, returns 1; returns 0 on null api/service.
- **Execute(delta)**: `float phase = (float)delta * m_A0 + m_84;
  long whole = (long)phase; m_84 = phase - (float)whole; return 1`. The float
  locals reproduce the reference `fild`/`fmul`/`fadd` order and close the row
  at 100.00%.
- **Realize(delta, viewport)** (ignores args): if `m_BC`, arms a random timer (`rand() & 0x3F ==
  0x3F` -> `m_B8 = rand() & 0x1F`) and burns a random tick while `m_B8 > 0`;
  saves/restores state `0x17` around render state `0x0E`; reads the view;
  rotates the dome by `-view.dir.y`; then draws six rings (row 0..5,
  columns 8,10,12,14,16,18). Ring radius `r = 1100*(row*0.2)^2 - 200`, height
  `y = 125 - 0.1*r`, column coordinate `a = j*120 - cols*60`; each quad is
  split into two triangles `(a,r)/(a+120,r)/(a,r+1)` and
  `(a+120,r+1)/(a+120,r)/(a,r+1)`. Per vertex: `tw = x*m_9C + m_84`,
  `th = z*m_9C + m_84`, camera x/z added to position, colour `m_B4`,
  `pow = ((x*m_C0 + y*m_C4 + z*m_C8)/len + 1)*0.5 ^ m_A4`, elevation byte
  `fabs(atan(ring / y) * 0.6366385484641095) * (m_A8-m_B0) + m_B0`, packed as
  `elev<<24 | (int)(pow*m_CC)<<16 | (int)(pow*m_D0)<<8 | (int)(pow*m_D4)`.
  Finally restores state `0x17` first dword and returns 1.
- **ProcessMessage**: table above, then vector normalise.

## Data and flags

No module globals (`datacmp` 0 variables). The module `.rdata` holds the
double `0.6366385484641095` at `0x100080A0`, the two 9-slot vtables, and the
nine float literals `0.5, 1.0, 120, 125, 0.1, 200, 1100, 0.2, 60` at
`0x100080F0..0x10008113`; accepted `.rdata` (`0x9a9`) and `.data` (`0x1040`)
match the reference sizes. Target flags are `/Od /Og /Oi /Ot /Oy /Ob1 /Gs
/Gy /Ow`.

## Residues

1. **`SKY::Realize` 92.70.** All statements are present; call counts match
   exactly (30 calls: 4 `__CIpow`, 16 `__ftol`, 3 `_rand`, 2 `v10`, `v27` x3,
   `v28`, `v75`). The fourth vertex reloads `face[0].color = m_B4` after the
   first `v10`; all four `fpatan`/`fabs` computations, the `fimul`/`fiadd` P3
   form and the packed shade formula are present. Remaining mismatches are
   x87 scheduling of the radius1/sin/cos precompute and
   its `fst`/`fstp` spill grouping, a cyclic stack-slot-coloring tie among
   `accumulatedStep`/`step`/`sin0`/`y1`/`offsetZ0` (with `fsub`/`fadd` slots
   shifted by one), the view-copy base-register `add eax,0x24` form, and the
   outer-loop end offsets. No statement, call, field update or handler is
   missing.
Diagnostics outside acceptance: `.reloc` is 2 bytes smaller (`0x72a` vs
`0x72c`); `.text`, `.rdata` and `.data` sizes match. Rich is
`COMPILER-MATCH` (7 entries, counts equal).

## Missed-method audit

`blindspots --module sky`: 216 reference procedures, 21 annotated at start
(0 interior-only), `gap-unexplained: 1 (0 with non-padding bytes)`, 0 strong
structure-only starts, 1 outside-IDA start (0 strong), Ghidra 133 / 129
same-start. All 195 blind procedures are CRT library bodies (`??2` is the
first at `0x10001b70`).

`structure_audit --module sky`: no unexplained span in the module range
`0x10001000..0x10001b6f` (all bytes are walked module bodies); the first
unexplained span is the CRT padding at `0x10001c39`, and the four `code`
spans (`0x10004cb7`, `0x10005156`, `0x100053a6`, `0x10007869`) are all in the
CRT range. Both module vtables and all 11 module bodies carry markers on their
real starts.

- All sky message-light and local vectors use the original common `CVECTOR`
  (`COMMON_H/cvector.h`); the `v75(0)` view is the canonical
  `ENGINE_CAMERA_RECORD`, and the initial light is constructed with
  `CVECTOR(0.0f, 0.0f, 1.0f)`.

## Style-rule audit (sky)

- Tree state: branch `main`, HEAD `fa18cd7f`; unstaged batch S-2 edits (SM-04).
- Scanner: `python tools\recon\style_rules_scan.py --module sky --include-exempt --json %TEMP%\opencode\style-audit-after-s2.json`
- Summary: before candidate=7 (r6 7) -> after candidate=1 (r6 1); fixed 6, retained documented exception 1. Final global scan candidate 468; sky candidate 1.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5, 7-8 | 0 | 0 | - | - |
| 6 names | 7 | 7 | fixed 6, exception 1 (`SKY_FACE::u`) | `sky.cpp:99-100,104,111-113,116,193` `SKY_VIEW_BUFFER::f/d` -> `floatValue/dwordValue`; `:141-144,150-176` `sin0/cos0/sin1/cos1` -> `sinInnerFactor/cosNear/sinOuterFactor/cosOuterProduct` (buckets 12/5/13/6 preserved; `SKY::Realize` residue/diff unchanged); `sky.h:16` `SKY_FACE::u` conventional UV field exception 8.1/8.3/8.43 |

- Retained exceptions (documented in 8.43):
  - `sky.h:16` `SKY_FACE::u` conventional D3D texture coordinate (8.1/8.3/8.43).
- Original-engine bug references: existing #328/#329 preserved; no new original-engine bug identified by this style-only batch. GOG patches: none.
- Cross-module checks: `sky.h` unchanged; external includes `CinemaSun/CINEMASUN.cpp` and `SUN/SUN.cpp` untouched, so only sky rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x6b62` bytes on both sides.
  - reccmp --nolib: 11/11 implemented, Accuracy/Progress 99.34% (equal baseline; pre-existing `SKY::Realize` 92.70% residue/diff unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing Realize residue unchanged; no open questions.

## Original bug fixes (2027-01-02)

- #328: zero-initialized viewBuffer before GetRenderState so missing GetCamera(0) uses defined zero angle/position.
- #329: skip light normalization when squared length is zero, preventing NaN/inf light vector.
