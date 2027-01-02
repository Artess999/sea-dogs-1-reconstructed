# FLAG - cloth flag entity

Status: **IN PROGRESS**. **24/24** module bodies
implemented and matched (`Implemented == function_count`), `datacmp` 1 variable
/ 0 issues, `verexp` empty, all three vtables 100%, Rich **COMPILER-MATCH**
(7/7 entries identical), and the PE audit is clean in the module range
(`gap-unexplained: 0`, no strong structure-only start, no code/unclassified
span). Twenty-two function rows and all three vtables are exact 100%;
`FLAG::RebuildMesh` is now raw 100.00% (all 148 instructions aligned). The two
open rows are compiler register / stack-slot / scheduling / source-shape
residues listed below; every call, branch, field update, handler and mesh
loop is present in our source and has a counterpart in the reference.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **97.58%**, Progress **97.58%**, Implemented **24 / 24** (`function_count` 24) |
| exact function rows | **22 / 24** at 100.00%: `GAME_ENTITY::GAME_ENTITY`, `Entity::Realize`, `Entity::Init`, `Entity::ProcessMessage` (both overloads), `Entity::scalar deleting destructor`, `GAME_ENTITY::Init`, `GAME_ENTITY::SetAllValues`, `GAME_ENTITY::SetValue`, `GAME_ENTITY::ProcessMessage`, `GAME_ENTITY::Realize`, `CreateEntity`, `FLAG::scalar deleting destructor`, `FLAG::RebuildMesh`, `FLAG::Realize`, `FLAG_AddVectors`, `FLAG_VEC4::FLAG_VEC4`, `FLAG_VEC4::operator=`, `FLAG_POINT::FLAG_POINT`, `FLAG_DIRECTION::FLAG_DIRECTION`, `FLAG::UpdateWave`, `FLAG::ProcessMessage` |
| effective function rows | **22 / 24**: all exact rows (including `FLAG::RebuildMesh` at raw 100.00%) |
| open function rows | `FLAG::Init` 89.43, `FLAG::Render` 52.48 |
| `reccmp-datacmp --all --verbose` | **1 variable, 0 issues** (`g_waveBase` at `0x1000b030` = 13.0 MATCH) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%** (`GAME_ENTITY` `0x1000a0a0`, `Entity` `0x1000a0cc`, `FLAG` `0x1000a0f0`; IDA merged the three adjacent tables into one 31-slot listing) |
| `build_debug_vc6.py` | `.text 0x8622 bytes on both sides` |
| `.text` | ref `0x86d2`, accepted/analysis **`0x8622`** (-0xb0) |
| `.rdata` | ref `0xaaa`, accepted **`0xaaa`**, analysis `0xaca` (literal-pool order differs, see below) |
| `.data` | ref `0x1060`, accepted/analysis **`0x1060`**; module block `0x1000b030..0x1000b04c` byte-identical to ref |
| `.reloc` | ref `0x7e6`, accepted/analysis **`0x7dc`** (-0xa) |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, 2 TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`, with `b_math.cpp` file flags `/G6 /Ow-` |
| Rich | **`COMPILER-MATCH`**: all 7 entries and counts identical (module objects `0x0b/8447` x2, CRT objects `0x0a/8168` x49, `0x0b/8168` x3, etc.) |

## Inventory and catalogue

`ref_inventory`: 233 bodies, **24 module**, 209 library, **0 unknown** (the
24-byte range `0x100036c8` is the 16-byte ProcessMessage case table plus
padding, not a body). Export `0x10001150` (`?CreateEntity@@YAPAVEntity@@XZ`,
no arguments). Two translation units (`0x0b/8447` x2): `a_core.cpp` holds the
entity base, FLAG methods, FLAG_VEC4 helpers, UpdateWave and ProcessMessage;
`b_math.cpp` holds only `FLAG_AddVectors` so it can carry the per-file
`/G6 /Ow-` flags that reproduce that function's reference P6 scheduler
sequence byte-for-byte. Alphabetical file names keep object order stable
because `build.ps1` links objects in directory order.

| ref address | size | body | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 69 | `GAME_ENTITY::GAME_ENTITY` (shared 0x158 base) | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | 5 | folded `ret 8` / return-0 stub | `?Realize@Entity@@UAEJKJ@Z` (`Entity::Realize`) | 100 |
| 0x10001060 | 8 | folded `ret 4` / return-1 stub | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001070 | 5 | folded `ret 4` / return-0 stub | `?LoadState@Entity@@UAEKK@Z` (`Entity::ProcessMessage(unsigned long)`) | 100 |
| 0x10001080 | 5 | folded `ret 0C` / return-0 stub | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x10001090 | 32 | Entity/GAME_ENTITY scalar deleting destructor (ICF survivor) | `??_GEntity@@UAEPAXI@Z` (`Entity::\`scalar deleting destructor'`) | 100 |
| 0x100010b0 | 15 | `GAME_ENTITY::Init` (m_flags = 0x10) | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | 68 | `GAME_ENTITY::SetAllValues` (six floats to +0x140) | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001110 | 23 | `GAME_ENTITY::SetValue` (+0x140 + index*4) | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001130 | 5 | folded base `ProcessMessage`/`Execute` | `?Execute@GAME_ENTITY@@UAEJK@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x10001140 | 8 | `GAME_ENTITY::Realize` (return 1) | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | 41 | `CreateEntity`: `new 0x1B0`, base ctor, FLAG vtable | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001180 | 81 | `FLAG` scalar deleting destructor (frees mesh faces/vertices/mesh) | `??_GFLAG@@UAEPAXI@Z` | 100 |
| 0x100011e0 | 1024 | `FLAG::Init` - service/coordinator, field defaults, 33 verts / 40 faces | `?Init@FLAG@@UAEHPAX@Z` | 89.43 |
| 0x100015f0 | 528 | `FLAG::RebuildMesh` - Q-mode 62 verts / 60 faces | `?RebuildMesh@FLAG@@QAEXXZ` | 100 |
| 0x10001800 | 234 | `FLAG::Realize` - delta accumulation, LOD thresholds, render states | `?Realize@FLAG@@UAEJKJ@Z` | 100 |
| 0x100018f0 | 6586 | `FLAG::Render` - 3x11 / 2x31 vertex wave animation | `?Render@FLAG@@QAEHKK@Z` | 52.48 |
| 0x100032b0 | 88 | `FLAG_AddVectors` (w=1 sum into out) | `?FLAG_AddVectors@@YIAAUFLAG_VEC4@@AAU1@ABU1@1@Z` | 100 |
| 0x10003310 | 60 | `FLAG_VEC4::FLAG_VEC4(x,y,z,w)` | `??0FLAG_VEC4@@QAE@NNNN@Z` | 100 |
| 0x10003350 | 55 | `FLAG_VEC4::operator=` (copy ctor folded here) | `??4FLAG_VEC4@@QAEAAU0@ABU0@@Z` | 100 |
| 0x10003390 | 60 | `FLAG_POINT::FLAG_POINT(x,y,z)` (w=1) | `??0FLAG_POINT@@QAE@NNN@Z` | 100 |
| 0x100033d0 | 54 | `FLAG_DIRECTION::FLAG_DIRECTION(x,y,z)` (w=0) | `??0FLAG_DIRECTION@@QAE@NNN@Z` | 100 |
| 0x10003410 | 283 | `FLAG::UpdateWave` (rand target 1..20, 3000 ms sine ramp) | `?UpdateWave@FLAG@@QAEXK@Z` | 100 |
| 0x10003530 | 383 | `FLAG::ProcessMessage` (type 13, commands K/L/O/Q/Z) | `?ProcessMessage@FLAG@@UAEJPAE@Z` | 100 |

`ref_inventory --check-catalogue`: 24 module bodies, marked 24, no missing
body; review-only extras are 15 LIBRARY CRT markers used to resolve call
targets (`??2`, `??3`, `_rand`, `__ftol`, `__CIpow`, `_pow`, `_free`,
`_malloc`, `__heap_alloc`, `__nh_malloc`, `_memset`, `__CRT_INIT`,
`__DllMainCRTStartup`, `__cfltcvt_init`, `__fpmath`). The `0x100036c8`
range is documented in the catalogue comment as the ProcessMessage
case table (no body).

The catalogue uses the PDB survivor names (ICF):
- `??_GEntity@@UAEPAXI@Z` at 0x10001090 (report `Entity::scalar deleting destructor`).
- folded Entity stubs: `?Realize@Entity@@UAEJKJ@Z` (ref 0x10001050, ret 8),
  `?Init@Entity@@UAEHPAX@Z` (ref 0x10001060, ret 4 return 1),
  `?LoadState@Entity@@UAEKK@Z` (ref 0x10001070, ret 4 return 0),
  `?ProcessMessage@Entity@@UAEJKKK@Z` (ref 0x10001080, ret 0C).
- `??_GFLAG@@UAEPAXI@Z` at ref 0x10001180 (shared with `??_EFlag`).
- `?Execute@GAME_ENTITY@@UAEJK@Z` at ref 0x10001130 holds the folded
  ProcessMessage/Execute base body.
- `FLAG_VEC4` copy constructor is ICF-folded into `operator=`; the inline
  vector helpers in `FLAG.h` (`FLAG_ScaleVec`, `FLAG_AddVec`, `FLAG_SubVec`,
  `FLAG_NegVec`, `FLAG_CrossVec`, `FLAG_PointSum`, `FLAG_DirScale`,
  `FLAG_DirCross`, `FLAG_DirNeg`) return by value so the calls to the
  constructor / copy ctor / assignment match the reference call pattern.
  Changing the TU order renames the folded Entity stubs again; re-check the
  catalogue if the files are reordered.

## Object layout (0x1B0)

`GAME_ENTITY : Entity` is the shared 0x158-byte base:
`m_id` +0x004, `m_08` +0x008, `m_flags` +0x00C, `m_handle`/`m_mesh` union
+0x010 (base ctor stores -1; `FLAG::Init` stores the `FLAG_MESH *`),
`m_14` +0x014, `m_18` +0x018, unk_20 +0x020 (id used by command Z),
`m_matrix[16]` float +0x084..+0x0C3 (FLAG uses [12..14] at +0x0B4..+0x0BC),
`m_104[3]` float +0x104..+0x10F (`m_104[1]` at +0x108 is the base angle),
`m_110[3]` +0x110, `m_11C[3]` +0x11C, `m_128[3]` +0x128, `m_134` +0x134,
`m_138` +0x138, `m_13C` +0x13C, `m_value[6]` +0x140..+0x157.

`FLAG : GAME_ENTITY` adds: `m_service` +0x158 (`v59(v50(2))`),
`m_coordinator` +0x15C, `m_lastCoord` +0x160 (-1), `m_ready` +0x164,
padding +0x165..0x167, `m_timer` +0x168 (100), `m_timeAccum` +0x16C,
`m_countdown` +0x170, `m_174` +0x174 (-1 after Init), `m_segments` dword
+0x178 (10; 30 after Q), `m_17C` +0x17C (width 0.02 / 0.006),
`m_180` +0x180 (length 0.05 / 0.15), `m_184` +0x184 (phase),
`m_188` +0x188 (wave timer), `m_angleOffset` +0x18C, `m_190` +0x190 (wave
active), `m_194` +0x194 (from), `m_198` +0x198 (to), `m_19C` +0x19C
(current), `m_mode` +0x1A0 (0/1/2), `m_state` +0x1A4 (-1/1/2/3),
`m_stopped` +0x1A8, padding +0x1A9..0x1AB, `m_api` +0x1AC. The allocation
is `new 0x1B0`; `FLAG_MESH` is 0x1C bytes at the +0x10 slot.

Mesh records: `FLAG_MESH` {m_00, vertices +0x04, faces +0x08, vertexCount
+0x0C, faceCount +0x10, m_14, m_18=-1}; `FLAG_VERTEX` 0x28 bytes
{x,y,z,m_normalX=1,m_normalY,m_normalZ,u,v,color +0x20,m_24}; `FLAG_FACE` 0x10 bytes
{3 indices, color +0x0C}. View fields used: position at view+0x18 (three
floats), m_44, m_54.

## Behaviour

- **Base (GAME_ENTITY)**: constructor zeroes m_matrix/m_104/m_value and stores
  m_18=1, m_handle=-1; Init sets m_flags=0x10 and returns 1; SetAllValues copies six
  floats to m_value; SetValue writes one slot; ProcessMessage/Execute return
  0; Realize returns 1.
- **Init**: stores api, resolves service context 2 via v50/v59, resolves
  coordinator via v42("coordinator","coordinator") and v40; sets base params
  (m_110=0, m_11C={0.05,0.02,0.05}, m_128=0, m_134=0.15), m_flags=0x51,
  m_lastCoord=-1, m_segments=10, m_timer=100, m_19C=g_waveBase; allocates
  mesh (33 vertices, 40 faces), fills the 3-column vertex grid and the
  4-case face/UV table; sets m_174=-1.
- **RebuildMesh** (command Q): sets 0.15/0.006/0.45 params and segments 30;
  frees old faces/vertices, allocates 60 faces / 62 vertices, preserves
  faces[0].color, fills the 2-column grid and 2-case face/UV table.
- **Realize**: stopped returns 0; accumulates delta in m_timeAccum; thresholds
  500/150/80 for states 1/2/3; when accumulated > threshold and base
  m_matrix[13] > 0 calls `Render(time, arg)` and resets m_timeAccum, else
  stops when m_matrix[13] < -0.5; if mesh->faceCount returns 1 after setting
  render states 22=1, 28=1, texture m_id, 22=3 (else 0).
- **Render**: `v75(v73(viewIndex))` view; distance² from view pos to
  m_matrix[12..14]; LOD t = view.m_54 * view.m_44 * 0.5 / dist²; state
  1/2/3 transitions and countdown; coordinator GetFloat(1)-1.5708,
  GetFloat(0)*13.0 into g_waveBase, GetInt(1) change check, GetVec3(2)/GetFloat(2)
  weighted colour with 0.3/0.5/0.2 weights, clamp >1, GetVec3(1), pack
  RGB (x<<16|y<<8|z) into all vertex colours; 100-frame ready timer; phase
  advance and UpdateWave; mode 2 path (3 orthonormal vectors, wave1/2/3,
  2 vertices per row for 31 rows); mode 0/1 path (3 vertices per row for
  11 rows, vertical wave, side waves, FLAG_AddVectors for the last
  vertex row); stores x/y/z floats per vertex.
- **UpdateWave**: accumulates delta in m_188; inactive: rand()<0x2FF starts
  a 3000 ms wave with target rand()*0.00042735042735-7+g_waveBase clamped
  to 1..20; active: v >= 3000 clears, else sine ramp from m_194 to m_198.
- **ProcessMessage**: type 13; packed payload at +0x11; K copies payload
  word to every face colour; L stores payload dword to m_18C; O sets
  0.1/0.06/0.3 params and mode 1; Q sets mode 2 and RebuildMesh; Z gets
  the parent ship entity v40(m_refId), scales m_17C/m_180/m_134 by
  pow(ship->m_boundsBY * 4.0, 1.0), where +0x120 is the ship
  GAME_ENTITY::m_boundsB.y (0.8 on the last two); others return 0.
- **Vector helpers**: 3310 = 4-double constructor, 3390/33d0 = point
  (w=1) / direction (w=0) constructors, 3350 = copy/assignment (folded),
  32b0 = fastcall AddVectors out=a+b,w=1.

## Data annotations and section match

`g_waveBase` at `0x1000b030` (initial 13.0f) is annotated GLOBAL and MATCH.
Both `"coordinator"` literals at `0x1000b034` and `0x1000b040` are annotated
STRING. The module `.data` block `0x1000b030..0x1000b04c` (float + two
12-byte strings) is byte-identical to the reference and in the same order.
Full `.data` size is equal (`0x1060`). `.rdata` size is equal (`0xaaa`), all
reference literals and the three vtables are present, and `reccmp-vtable`
reports 100% for all three tables; the `.rdata` literal-pool order differs
from the reference because our source emits the float/double literals in a
slightly different order (e.g. 0.5/-0.5 and 0.8/0.1 groups are permuted);
datacmp only compares the annotated global/strings, so this is a layout
diagnostic, not a data-value difference. Vtable addresses are identical by
reference address and entries match after symbol resolution.

## Toolchain and flags

`toolchain_fingerprint --target FLAG --ours accepted/FLAG.dll`: reference 7
Rich entries, module objects `0x0b/8447` x2; with VS6 SP3 (`C2` 12.00.8447,
RTM `VC98\LIB`), `/ML`, `/GX-`, two TUs and the flags added to the FLAG row
of `tools/recon/targets.json` (`/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`,
which keeps duplicate string literals and avoids `/GF` pooling) the verdict
is **COMPILER-MATCH**, no ref-only or ours-only entries. `/Ob2` was tried
and broke the folded Entity stub survivor names/rows, so `/Ob1` is the
matching setting.

## Residues (no missing call, branch, arm or handler)

All remaining rows are compiler-level differences: the same statements,
calls, fields, branches and arithmetic operations are present in both
bodies, and the instruction counts are close. Where the difference is a
frame-size/stack-slot or register-role choice it cannot be steered by
changing the source without dummy variables or non-idiomatic hacks, which
the style guide forbids.

1. **`FLAG::Init` 89.43**. All 4 face cases, 33 vertex and 40 face
   iterations, field defaults, coordinator/service setup and both
   allocations are present; the vertex loop, post-loop setup, face loop
   and switch body now match instruction-for-instruction. The direct
   `vertices[vertexIndex].field` form reproduces the reference vertex-loop
   schedule (the local `FLAG_VERTEX *vertex` alias changed c2 tuple order),
   and the outer cast `(double)(1.0 / (double)m_segments)` reproduces the
   reference post-loop `fstp`/`fdivr` ordering (same expression shape as
   `FLAG::RebuildMesh`). The remaining difference is confined to the first
   field-init scheduling window: `unk_110`/`unk_128` are `CVECTOR` fields
   zeroed by local `CVECTOR` block temporaries; the reference schedules
   the two zero-vector copies through one shared 12-byte stack temporary,
   interleaving the two destinations per component (`A.x`, `B.x`, `A.y`,
   `B.y`, `B.z`, `A.z`) and using `ebp`/`edx` for the copies, while VC6
   lowers our source to the same 261-instruction multiset sequentially
   with different scratch registers/stack-slot order. Source variants for
   the zero-vector construction, local/alias forms, constant propagation,
   statement order and compiler front-end/option combinations did not
   change that register-allocation tie; no statement, call, field update
   or handler is missing, and the jump-table address offset follows from
   the same one-byte body difference. Constant `0x3ee66667` for `m_134` is
   0.45000002f (reference exact bits; `0.45f` rounds to `0x3ee66666`).
2. **`FLAG::Render` 52.48** (ours `0x1900` bytes, 1541 instructions
   against ref 1626). This is the large cloth animation and its source shape
   is the biggest residue. Every coordinator call (same virtual offsets),
   UpdateWave call, view fetch, LOD threshold, render-state path, both mode
   branches, all vector constructions and all helper call types
   (3310/3390/33d0/3350/32b0) are present. Reference-matched expression shape
   was recovered for the coordinator colour average/scale (x,y,z term order
   and separate scale/add), the amplitude branches (direct `m_waveValue`),
   mode-2 wave-period ordering and signed phase comparison, `segmentDistance`
   reuse in wave amplitudes, vector length summation order, and the
   double-precision `0.1` / `(double)vertexIndex` wave terms. The helper call
   profile now matches the reference sequences: mode-2 scaling/adding uses
   inline nested `FLAG_ScaleVec` temporaries instead of persistent offsetA/B
   assignments, mode-2/1 direction scaling is likewise nested in the point
   additions, `upRaw` uses a direct `FLAG_VEC4(...)` temporary and `upCross`
   a direct `FLAG_DIRECTION(...)` temporary, while the four dead
   offsetA/offsetB constructor calls remain (the reference emits them). The
   only call-count difference is one tail-merged operator= in the mode-0/1
   vertex-zero `edgePoint2` assignment. Remaining differences are compiler
   register / stack-slot / x87 scheduling residues (frame `0x634` vs ref
   `0x5ec`, stack-colour reuse across branches, operand stack offsets, and
   the missing reference x87 preload/cleanup sequences for the double-vector
   lengths). No statement, call, branch or field update is missing; the
   remaining rows are compiler tie-breaks.
## Missed-method audit

- `blindspots.py --module FLAG`: 232 reference procedures, 39 annotated at
  start (24 module + 15 library), 0 interior-only, `gap-unexplained: 0` (0
  with non-padding bytes), 190 blind CRT procedures (23,505 bytes), Ghidra
  142 procedures / 140 same-start / 0 Ghidra-only / 92 IDA-only. The three
  coverage gaps are documented in the catalogue comments:
  `0x10001179..0x100011e0` (padding + the catalogued FLAG scalar deleting
  destructor at 0x10001180), `0x100036af..0x10003703` (padding + the
  ProcessMessage jump table 0x100036b0 and case byte table 0x100036c8), and
  `0x1000409c..0x100040b1` (CRT library region before fFYTOX at 0x100040a0).
- `structure_audit.py --module FLAG`: 666 starts, 167 IDA starts reached
  and confirmed, outside-IDA starts **0 strong** (the JSON
  `structure_only_outside` lists two weak CRT-region starts, `0x1000497b`
  and `0x1000870f`; blindspots reports 3 outside-IDA starts, 0 strong),
  5460 unexplained bytes / 52 spans over the whole image. Span classes over
  the whole image: padding 2643 B/31, data 54 B/2, code 2024 B/4,
  unclassified 739 B/15; every code/unclassified span is in the CRT range
  >= 0x100037c0. Inside the module range `0x10001000..0x100036e0` there are
  no spans and no strong structure-only start; all 24 module starts are
  catalogued.

## Gotchas / review notes

- **Two TUs and order matter**: `a_core.cpp` must sort before `b_math.cpp`
  (`build.ps1` links `Get-ChildItem *.obj` order). If reordered, ICF picks
  different survivor names for the folded Entity stubs and vtable rows drop;
  re-point the catalogue or restore the order.
- **`FLAG_AddVectors` exact match**: the reference 88-byte body reproduces
  byte-for-byte only with the P6 scheduler (`/G6`) and without `/Ow` on its
  translation unit: the local four-double coordinate array forces the 8-byte
  aligned `push ebp / and esp,-8 / sub esp,0x20` frame, `/Ow-` keeps the
  memory-order dependency that places the two `w = 1.0` stores after the y
  addition, and `/G6` emits the reference's `fld z / mov edx / fadd z /
  mov ecx` interleave. `a_core.cpp` keeps the module's default flags; the
  `b_math.cpp` per-file `/G6 /Ow-` row in `tools/recon/targets.json` leaves
  all other rows unchanged and retains Rich **COMPILER-MATCH** (2 module
  objects).
- **`FLAG_VEC4` copy constructor vs operator=**: both out-of-line bodies are
  identical and ICF folds them to the `operator=` symbol at 0x10003350.
  Do not remove the copy constructor: inline helpers returning `FLAG_VEC4`
  by value rely on it for the reference's copy-call pattern, and
  `FLAG_POINT`/`FLAG_DIRECTION` constructors rely on the base layout.
- **`m_segments` is unsigned (`dword`) and face/vertex counters are
  `unsigned short`**: this is what makes VC6 emit the reference's
  `and 0xFFFF` / `fild qword` / `cmp dx,N` conversions.
- **`m_134 = 0.45000002f`** in `RebuildMesh` is deliberate: the reference
  immediate is `0x3ee66667`, which is not what `0.45f` compiles to in VC6.
- **`RebuildMesh` expression casts set the VC6 c2 schedule**: the exact
  reference order of the three x87/integer pairs (`fdiv st(1)` after
  `[edi+0x14]`, `fstp`/`fdivr` before `mov edx,[esp+0x1c]`, `fstp [esp+0x10]`
  after `sub esi,ebx`) is reproduced by writing `segmentStep`/`invSegments`
  with an outer `(double)(...)` cast around the quotient
  (`(double)(m_length / (double)m_segments)` and
  `(double)(1.0 / m_segments)`) and using implicit double-to-float
  assignments for `uCoord`/`nextUCoord`/vertex fields. The explicit cast
  tuples change c2's list-scheduler ties without changing the final 148
  instructions; reordering or removing them regresses the row to 97.30%.
- **The switch byte table `0x100036c8` is data, not a function**; the
  catalogue comment records its role, and `ref_inventory --check-catalogue`
  reports no missing module body.
- **No changes to `plan.md` / `docs/INDEX.md`** (left for the lead after
  review). Files changed for this target are confined to FLAG's source,
  catalogue, `notes/flag.md` and the FLAG row of `tools/recon/targets.json`.

- The view/color/zero local vectors and the base `unk_110`/`unk_128` fields
  use the original common `CVECTOR` (`COMMON_H/cvector.h`); `FLAG_VEC4` and
  `FLAG_POINT` remain the 32-byte four-double types.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_core.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (FLAG)

- Tree state: branch `main`, HEAD `fa18cd7f`; unstaged batch S-2 edits (SM-03).
- Scanner: `python tools\recon\style_rules_scan.py --module FLAG --include-exempt --json %TEMP%\opencode\style-audit-after-s2.json`
- Summary: before candidate=13 (r6 9, r7 2, r1 2) -> after candidate=3 (r6 3); fixed 10, retained documented exceptions 3. Final global scan candidate 468; FLAG candidate 3.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 raw pointer | 2 | 2 | fixed 2 | `a_core.cpp:772,786` `*(word/float *)payload` -> `*reinterpret_cast<word/float *>(payload)`; `FLAG::ProcessMessage` stays 100.00% |
| 2-5 | 0 | 0 | - | - |
| 6 names | 9 | 9 | fixed 6, exceptions 3 (`w`, `u`/`v`) | `FLAG.h:109-111` `FLAG_FACE::i0/i1/i2` -> `vertexIndexA/B/C` (`a_core.cpp:168-203,283-296`); `a_core.cpp:529-542` `wave1/wave2/wave3` -> `sway/verticalMotion/twistDeltaValue` (buckets 7/8/9 preserved; `FLAG::Render` residue/diff unchanged); `FLAG.h:21` `FLAG_VEC4::w`, `:101-102` `FLAG_VERTEX::u/v` conventional exceptions 8.1/8.37 |
| 7 byte-walking | 2 | 2 | fixed 2 | `a_core.cpp:553,665` `outVertex += FLAG_FURLED_VERTEX_COLUMNS` / `FLAG_INITIAL_VERTEX_COLUMNS` (same 2/3-vertex steps) |
| 8 magic/capacity | 0 | 0 | - | - |

- Retained exceptions (documented in 8.37):
  - `FLAG.h:21` `FLAG_VEC4::w` conventional fourth homogeneous vector component (8.1/8.37).
  - `FLAG.h:101-102` `FLAG_VERTEX::u/v` conventional D3D texture coordinates (8.1/8.3/8.37).
- Original-engine bug references: #192-#195 preserved; GOG patches: none.
- Cross-module checks: `FLAG.h` included only by FLAG sources; `coordinator.h` unchanged; only FLAG rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x8622` bytes on both sides.
  - reccmp --nolib: 24/24 implemented, Accuracy/Progress 97.58% (equal baseline; pre-existing Init 89.43% and Render 52.48% residues/diffs unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing Init/Render residues unchanged; no open questions.

## Original bug fixes (2027-01-02)

- #192: destructor skips cleanup when m_handle is non-positive, so failed Init with sentinel -1 is safe.
- #193: faces/vertices allocated with new[] are released with delete[] in destructor and RebuildMesh.
- #195: checked mesh/faces/vertices new results in Init, cleaning up prior allocations and leaving m_handle unset on failure.
- #244: `GAME_VECTOR_COMPONENT_COUNT` (3) and `GAME_ENTITY_VALUE_COUNT` (6) constants added; all `GAME_ENTITY::SetValue` implementations reject out-of-range indices returning 0; `ENGINE_API_OBJECT::SetValue` bounds camera params.
- `ProcessMessage` validates declared packet payload length before reading the `K` word and `L` float (#194).
