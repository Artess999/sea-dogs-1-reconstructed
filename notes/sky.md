# sky - procedural sky dome

Status: **IN PROGRESS** (2026-12-15). First pass done: 11/11 module bodies
implemented and matched, `datacmp` 0 variables / 0 issues, `verexp` empty,
both vtables 100%, PE audit clean in the module range. Four raw rows are
below 100 (`SKY::SKY` 0.9167 effective 100 aligned, `SKY::f4` 77.74,
`SKY::Realize` 78.05, `SKY::ProcessMessage` 82.98; three effective rows);
all are compiler codegen/layout tie-breaks, and every statement, call and
field update is present. The target flag `/Ow` raised Accuracy 84.05 -> 85.16
(`ProcessMessage` 68.45 -> 80.65); forcing the `m_C8` field store/read order
in `ProcessMessage` raised it to 85.37 (`ProcessMessage` 80.65 -> 82.98);
inlining `f4`'s shade expression and matching the `0xE0` frame raised `f4`
40.00 -> 52.57 (86.52); grouping the light vector into `SKY_VEC3 m_light` and
ordering the constructor raised `SKY::SKY` 38.10 -> 91.67 raw / 100
effective (92.15); a REA functional comparison found the missing P3 colour
write in `f4`, restoring it raised `f4` to 55.08 and Accuracy to 92.37;
moving the outer ring setup under the `cols > 0` guard and matching the view
copy order/field sequence raised `f4` to 76.54 and Accuracy to 94.32;
making the loop accumulator `total` volatile raised `f4` to 77.74 and
Accuracy to 94.43.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **94.43%**, Progress **94.43%**, Implemented 11/11 (raw sum 10.304384, effective sum 10.387717; 5 aligned functions) |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | ref `0x6b62`, accepted/analysis `0x6b72` (16 bytes larger; `.text` parity between accepted and analysis confirmed) |
| `.rdata` | ref `0x9a9`, accepted `0x9a9` (analysis `0x9c9`, debug directory) |
| `.data` | ref `0x1040`, ours `0x1040` |
| `.reloc` | ref `0x72c`, ours `0x72a` |
| toolchain | VS6 **SP3** (`0x0b/8447` module object, **one** TU) + RTM `VC98\LIB`, `/ML`, `/GX-`; default `/O2` + `/Ow` target flags; Rich identical including counts, `COMPILER-MATCH` |
| analysis parity | `.text` `0x6b72` on both accepted and analysis builds |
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
| 0x10001070 | `SKY::SKY` (180 B) | `??0SKY@@QAE@XZ` | 91.67 raw (100 eff aligned) |
| 0x10001130 | `ret 0C`, returns 0 | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001140 | shared scalar deleting destructor (writes Entity table, `??3`) | `??_GSKY@@UAEPAXI@Z` | 100 |
| 0x10001160 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001170 | folded `ret 4`, returns 0 group | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` (survivor) | 100 |
| 0x10001180 | folded `ret 8`, returns 0 group | `?CreateState@Entity@@UAEKKK@Z` (survivor) | 100 |
| 0x10001190 | `SKY::f4` (2099 B) - dome grid draw | `?f4@SKY@@UAEKKK@Z` | 77.74 |
| 0x100019d0 | `SKY::Realize` (75 B) - phase accumulator | `?Realize@SKY@@UAEKK@Z` | 78.05 |
| 0x10001a20 | `SKY::ProcessMessage` (328 B) - type `0x0E` setup | `?ProcessMessage@SKY@@UAEKPAUMESSAGE@@@Z` | 82.98 |

The folded `ret 8` survivor is `?CreateState@Entity@@UAEKKK@Z` for this
translation-unit order (the ctor emits the vtables; `?f4@Entity` is the same
folded body but is not the survivor the linker keeps here). Both vtables are
9 slots:

- **SKY** at `0x100080a8`: destructor, `SKY::Init`, `Entity::ProcessMessage`
  stub, `SKY::Realize`, `SKY::f4`, `Entity::f5`, `SKY::ProcessMessage`,
  folded `ret 4`, folded `ret 8`.
- **Entity** at `0x100080cc`: destructor, `Entity::Init`, folded `ret 4` x3,
  folded `ret 8` x2, `Entity::f5`.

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
+0x084  float m_84  phase accumulator (0 .. 1, Realize)
+0x088  float m_88  ctor 0 (unused in f4)
+0x08C  float m_8C  ctor 0.5 (unused in f4)
+0x090  VAPI *m_api
+0x094  SERVICE *m_service (api->v59(api->v50(2)))
+0x098  float m_98  ctor 0.5 (unused in f4)
+0x09C  float m_9C  ctor 0.002 (grid texel scale)
+0x0A0  float m_A0  ctor 0 (phase speed)
+0x0A4  float m_A4  ctor 1.0 (pow exponent)
+0x0A8  long m_A8  colour range high (ctor 0xFF)
+0x0AC  long m_AC  full dword at msg+0x1C
+0x0B0  long m_B0  colour range low (ctor 0xFF)
+0x0B4  dword m_B4 colour (ctor 0xFFFFFF)
+0x0B8  long m_B8  timer (ctor 0)
+0x0BC  long m_BC  randomize enable (ctor 0)
+0x0C0  SKY_VEC3 m_light  light x/y/z (ctor {0,0,1})
+0x0CC  long m_CC  channel R scale (ctor 0)
+0x0D0  long m_D0  channel G scale (ctor 0)
+0x0D4  long m_D4  channel B scale (ctor 0)
```

## Interface slots

| offset | slot | use |
|---|---|---|
| API 0xC8 | v50 | context `2` |
| API 0xEC | v59 | resolve context to `SERVICE` |
| API 0x12C | v75 | call `v75(0)` -> view descriptor (camera pos +0x18, look dir +0x24) |
| SERVICE 0x28 | v10 | draw one 3-vertex face: `(texture, &face[0], 0)` |
| SERVICE 0x6C | v27 | state pair: `0x0E` (0/1), `0x17` restore |
| SERVICE 0x70 | v28 | get state `0x17` into an 8-byte local; only first dword restored |

`SKY_FACE` is 0x20 bytes: `x,y,z,u,color,shade,tw,th`. The module never writes
`u` (+0x0C); `color` (+0x10) is `m_B4` and `shade` (+0x14) is the packed
per-vertex dword below. One face pointer is drawn as a triangle of three
consecutive vertices; `f4` fills `face[0..2]`, calls `v10`, overwrites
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
  assigns a local `SKY_VEC3 light = {0,0,1}` to `m_light` (reproducing the
  reference 0x0C stack frame and `lea` to `+0xC0`), vptr to the SKY table.
- **Init**: stores `api`, takes the context-2 service through `v50(2)`/`v59`,
  sets `m_flags = 1`, returns 1; returns 0 on null api/service.
- **Realize(delta)**: `t = (double)delta * m_A0 + m_84; whole = (long)t;
  m_84 = (float)(t - (double)whole); return 1`.
- **f4** (ignores `a,b`): if `m_BC`, arms a random timer (`rand() & 0x3F ==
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
match the reference sizes. Target flags are `/O2` plus `/Ow` (`/Ow` raised
`ProcessMessage` 68.45 -> 80.65 and Accuracy 84.05 -> 85.16). The volatile
casts in our source are codegen-control devices: `SKY_FACE_Y` stops VC6 from
hoisting the elevation `atan`/`fabs` out of the inner loop and sharing it
between the two vertices of a ring, and the volatile `m_C8` store/read in
`ProcessMessage` keeps the early `fst dword [ecx+C8]` and the reference
`fsqrt` stack cleanup (raising `ProcessMessage` 80.65 -> 82.98). Neither
changes any value.

## Residues

1. **`SKY::SKY` raw 0.9167 (33/36 instructions), effective 100 aligned.**
   Grouping `+0xC0..+0xC8` into `SKY_VEC3 m_light` and assigning the local
   `{0,0,1}` vector reproduced the reference 0x0C stack frame, `lea` to
   `+0xC0`, the `edx`/`ecx` constant registers and 33 of 36 instruction slots
   (38.10 -> 91.67 raw). The only remaining ordering differences are the
   `m_84` store position relative to `m_10` and the two dead light-zero
   stores relative to `m_88/m_BC/m_B8`; every value is identical.
2. **`SKY::f4` 77.74.** All statements are present; call counts match exactly
   (30 calls: 4 `__CIpow`, 16 `__ftol`, 3 `_rand`, 2 `v10`, `v27` x3, `v28`,
   `v75`). Inlining the sqrt/dot/atan shade expression and dropping the
   explicit shade temporaries made the frame `0xE0` (matching the reference)
   and raised the row 40.00 -> 52.57. A REA Ghidra comparison of the reference
   and accepted `sky.dll` at `file-offset:0x1190` showed that the fourth
   vertex (P3) must reload `face[0].color = m_B4` after the first `v10`; that
   missing store was restored (52.57 -> 55.08; assembly 493 vs 500
   instructions). Moving the outer ring setup into `if (cols > 0)`, matching
   the reference's incremental order (`step`, `row`, `cols`) and copying the
   view fields in reference order raised it to 76.54 (94.32 overall): the
   frame slots now match the reference for half/ax/face/camPos/y0/cols/c1/
   sin/cos/row/r1/a0/r0/j, leaving only a permutation of the five middle slots
   `s0/c0/az/s1/y1/step/total` and x87 scheduling/spill grouping. Making the
   loop accumulator `total` volatile raised it further to 77.74 (94.43
   overall). All four
   `fpatan`/`fabs` computations, the `fimul`/`fiadd` P3 form and the packed
   shade formula are present; REA pseudocode matches statement-for-statement
   modulo stack-slot naming.
3. **`SKY::Realize` 78.05.** Same double expression and `__ftol` remainder;
   only the first five instructions differ in order (`fld m_A0; fild delta;
   fmulp` vs `fild delta; fmul m_A0`, and the two zero/high stack stores are
   swapped). Every value and the return are identical.
4. **`SKY::ProcessMessage` 82.98.** Same fields, same extraction values and
   the same normalisation (`fsqrt`, reciprocal, three multiplications). `/Ow`
   closed most of the register/pointer scheduling gap (68.45 -> 80.65); the
   volatile `m_C8` pairing closed the `fst [C8]`/`fsqrt` cleanup sequence
   (80.65 -> 82.98). The remaining differences are the byte-extraction
   scheduling (`v3` shifts vs a spilled dword for byte2, single masked `m_B4`
   store vs full-then-masked pair) and the final `C8` multiply (our volatile
   read emits `fld [C8]; fmul st(1); fstp [C8]; fstp st(0)` instead of the
   reference's `fmul [C8]; fstp [C8]`).

Diagnostics outside acceptance: `.text` is 16 bytes larger (`0x6b72` vs
`0x6b62`), `.reloc` 2 bytes smaller (`0x72a` vs `0x72c`); `.rdata` and
`.data` sizes match. Rich is `COMPILER-MATCH` (7 entries, counts equal).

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
