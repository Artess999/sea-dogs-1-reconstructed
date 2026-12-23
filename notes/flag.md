# FLAG - cloth flag entity

Status: **IN PROGRESS**. **24/24** module bodies
implemented and matched (`Implemented == function_count`), `datacmp` 1 variable
/ 0 issues, `verexp` empty, all three vtables 100%, Rich **COMPILER-MATCH**
(7/7 entries identical), and the PE audit is clean in the module range
(`gap-unexplained: 0`, no strong structure-only start, no code/unclassified
span). Twenty function rows and all three vtables are exact 100%;
`FLAG::RebuildMesh` is effective at raw 97.30% (scheduling-only residue). The
three open rows are compiler register / stack-slot / scheduling / source-shape
residues listed below; every call, branch, field update, handler and mesh
loop is present in our source and has a counterpart in the reference.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **95.25%**, Progress **95.25%**, Implemented **24 / 24** (`function_count` 24) |
| exact function rows | **20 / 24** at 100.00%: `FLAG_BASE::FLAG_BASE`, `Entity::Realize`, `Entity::Init`, `Entity::ProcessMessage` (both overloads), `Entity::scalar deleting destructor`, `FLAG_BASE::Init`, `FLAG_BASE::SetAllValues`, `FLAG_BASE::SetValue`, `FLAG_BASE::ProcessMessage`, `FLAG_BASE::Realize`, `CreateEntity`, `FLAG::scalar deleting destructor`, `FLAG::Realize`, `FLAG_AddVectors`, `FLAG_VEC4::FLAG_VEC4`, `FLAG_VEC4::operator=`, `FLAG_POINT::FLAG_POINT`, `FLAG_DIRECTION::FLAG_DIRECTION`, `FLAG::UpdateWave` |
| effective function rows | **21 / 24**: the 20 exact rows plus `FLAG::RebuildMesh` (effective `100.00%*`, raw 97.30 — 4 scheduling-only instructions) |
| open function rows | `FLAG::Init` 87.55, `FLAG::Render` 43.41, `FLAG::ProcessMessage` 55.12 |
| `reccmp-datacmp --all --verbose` | **1 variable, 0 issues** (`g_waveBase` at `0x1000b030` = 13.0 MATCH) |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%** (`FLAG_BASE` `0x1000a0a0`, `Entity` `0x1000a0cc`, `FLAG` `0x1000a0f0`; IDA merged the three adjacent tables into one 31-slot listing) |
| `build_debug_vc6.py` | `.text 0x8692 bytes on both sides` |
| `.text` | ref `0x86d2`, accepted/analysis **`0x8692`** (-0x40) |
| `.rdata` | ref `0xaaa`, accepted **`0xaaa`**, analysis `0xaca` (literal-pool order differs, see below) |
| `.data` | ref `0x1060`, accepted/analysis **`0x1060`**; module block `0x1000b030..0x1000b04c` byte-identical to ref |
| `.reloc` | ref `0x7e6`, accepted/analysis **`0x7dc`** (-0xa) |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, 2 TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`, with `b_math.cpp` file flags `/G6 /Ow-` |
| Rich | **`COMPILER-MATCH`**: all 7 entries and counts identical (module objects `0x0b/8447` x2, CRT objects `0x0a/8168` x49, `0x0b/8168` x3, etc.) |

## Inventory and catalogue

`ref_inventory`: 234 bodies, **24 module**, 209 library, **1 unknown** (the
24-byte range `0x100036c8` is actually the 16-byte ProcessMessage case table
plus padding, not a body). Export `0x10001150` (`?CreateEntity@@YAPAVEntity@@XZ`,
no arguments). Two translation units (`0x0b/8447` x2): `a_core.cpp` holds the
entity base, FLAG methods, FLAG_VEC4 helpers, UpdateWave and ProcessMessage;
`b_math.cpp` holds only `FLAG_AddVectors` so it can carry the per-file
`/G6 /Ow-` flags that reproduce that function's reference P6 scheduler
sequence byte-for-byte. Alphabetical file names keep object order stable
because `build.ps1` links objects in directory order.

| ref address | size | body | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 69 | `FLAG_BASE::FLAG_BASE` (shared 0x158 base) | `??0FLAG_BASE@@QAE@XZ` | 100 |
| 0x10001050 | 5 | folded `ret 8` / return-0 stub | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x10001060 | 8 | folded `ret 4` / return-1 stub | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001070 | 5 | folded `ret 4` / return-0 stub | `?LoadState@Entity@@UAEKK@Z` | 100 |
| 0x10001080 | 5 | folded `ret 0C` / return-0 stub | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001090 | 32 | Entity/FLAG_BASE scalar deleting destructor (ICF survivor) | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100010b0 | 15 | `FLAG_BASE::Init` (m_flags = 0x10) | `?Init@FLAG_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | 68 | `FLAG_BASE::Set6` (six floats to +0x140) | `?Set6@FLAG_BASE@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | 23 | `FLAG_BASE::SetValue` (+0x140 + index*4) | `?SetValue@FLAG_BASE@@UAEKKM@Z` | 100 |
| 0x10001130 | 5 | `FLAG_BASE::Realize` / `ProcessMessage` folded | `?Realize@FLAG_BASE@@UAEKK@Z` | 100 |
| 0x10001140 | 8 | `FLAG_BASE::f4` (return 1) | `?f4@FLAG_BASE@@UAEKKK@Z` | 100 |
| 0x10001150 | 41 | `CreateEntity`: `new 0x1B0`, base ctor, FLAG vtable | `?CreateEntity@@YAPAVEntity@@XZ` | 100 |
| 0x10001180 | 81 | `FLAG` scalar deleting destructor (frees mesh faces/vertices/mesh) | `??_GFLAG@@UAEPAXI@Z` | 100 |
| 0x100011e0 | 1024 | `FLAG::Init` - service/coordinator, field defaults, 33 verts / 40 faces | `?Init@FLAG@@UAEKPAX@Z` | 87.55 |
| 0x100015f0 | 528 | `FLAG::RebuildMesh` - Q-mode 62 verts / 60 faces | `?RebuildMesh@FLAG@@QAEXXZ` | 97.30 (effective) |
| 0x10001800 | 234 | `FLAG::Realize` - delta accumulation, LOD thresholds, render states | `?Realize@FLAG@@UAEJKJ@Z` | 100 |
| 0x100018f0 | 6586 | `FLAG::Render` - 3x11 / 2x31 vertex wave animation | `?Render@FLAG@@QAEHKK@Z` | 43.41 |
| 0x100032b0 | 88 | `FLAG_AddVectors` (w=1 sum into out) | `?FLAG_AddVectors@@YIAAUFLAG_VEC4@@AAU1@ABU1@1@Z` | 100 |
| 0x10003310 | 60 | `FLAG_VEC4::FLAG_VEC4(x,y,z,w)` | `??0FLAG_VEC4@@QAE@NNNN@Z` | 100 |
| 0x10003350 | 55 | `FLAG_VEC4::operator=` (copy ctor folded here) | `??4FLAG_VEC4@@QAEAAU0@ABU0@@Z` | 100 |
| 0x10003390 | 60 | `FLAG_POINT::FLAG_POINT(x,y,z)` (w=1) | `??0FLAG_POINT@@QAE@NNN@Z` | 100 |
| 0x100033d0 | 54 | `FLAG_DIRECTION::FLAG_DIRECTION(x,y,z)` (w=0) | `??0FLAG_DIRECTION@@QAE@NNN@Z` | 100 |
| 0x10003410 | 283 | `FLAG::UpdateWave` (rand target 1..20, 3000 ms sine ramp) | `?UpdateWave@FLAG@@QAEXK@Z` | 100 |
| 0x10003530 | 383 | `FLAG::ProcessMessage` (type 13, commands K/L/O/Q/Z) | `?ProcessMessage@FLAG@@UAEKPAUMESSAGE@@@Z` | 55.81 |

`ref_inventory --check-catalogue`: 24 module bodies, marked 24, no missing
body; review-only extras are 15 LIBRARY CRT markers used to resolve call
targets (`??2`, `??3`, `_rand`, `__ftol`, `__CIpow`, `_pow`, `_free`,
`_malloc`, `__heap_alloc`, `__nh_malloc`, `_memset`, `__CRT_INIT`,
`__DllMainCRTStartup`, `__cfltcvt_init`, `__fpmath`). The `0x100036c8`
unknown range is documented in the catalogue comment as the ProcessMessage
case table (no body).

The catalogue uses the PDB survivor names (ICF):
- `??_GEntity@@UAEPAXI@Z` at 0x10001090 (shared with `??_EEntity`).
- folded Entity stubs: `?f4@Entity` (ref 0x10001050, ret 8),
  `?Init@Entity` (ref 0x10001060, ret 4 return 1),
  `?LoadState@Entity` (ref 0x10001070, ret 4 return 0),
  `?f5@Entity` (ref 0x10001080, ret 0C).
- `??_GFLAG@@UAEPAXI@Z` at ref 0x10001180 (shared with `??_EFlag`).
- `?Realize@FLAG_BASE@@UAEKK@Z` at ref 0x10001130 holds the folded
  Realize/ProcessMessage base body.
- `FLAG_VEC4` copy constructor is ICF-folded into `operator=`; the inline
  vector helpers in `FLAG.h` (`FLAG_ScaleVec`, `FLAG_AddVec`, `FLAG_SubVec`,
  `FLAG_NegVec`, `FLAG_CrossVec`, `FLAG_PointSum`, `FLAG_DirScale`,
  `FLAG_DirCross`, `FLAG_DirNeg`) return by value so the calls to the
  constructor / copy ctor / assignment match the reference call pattern.
  Changing the TU order renames the folded Entity stubs again; re-check the
  catalogue if the files are reordered.

## Object layout (0x1B0)

`FLAG_BASE : Entity` is the shared 0x158-byte base:
`m_id` +0x004, `m_08` +0x008, `m_flags` +0x00C, `m_handle`/`m_mesh` union
+0x010 (base ctor stores -1; `FLAG::Init` stores the `FLAG_MESH *`),
`m_14` +0x014, `m_18` +0x018, unk_20 +0x020 (id used by command Z),
`m_matrix[16]` float +0x084..+0x0C3 (FLAG uses [12..14] at +0x0B4..+0x0BC),
`m_104[3]` float +0x104..+0x10F (`m_104[1]` at +0x108 is the base angle),
`m_110[3]` +0x110, `m_11C[3]` +0x11C, `m_128[3]` +0x128, `m_134` +0x134,
`m_138` +0x138, `m_13C` +0x13C, `m_value[6]` +0x140..+0x157.

`FLAG : FLAG_BASE` adds: `m_service` +0x158 (`v59(v50(2))`),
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
{x,y,z,m_0C=1,m_10,m_14,u,v,color +0x20,m_24}; `FLAG_FACE` 0x10 bytes
{3 indices, color +0x0C}. View fields used: position at view+0x18 (three
floats), m_44, m_54.

## Behaviour

- **Base (FLAG_BASE)**: constructor zeroes m_matrix/m_104/m_value and stores
  m_18=1, m_handle=-1; Init sets m_flags=0x10 and returns 1; Set6 copies six
  floats to m_value; SetValue writes one slot; Realize/ProcessMessage return
  0; f4 returns 1.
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
  entity v40(unk_20), scales m_17C/m_180/m_134 by pow(ent+0x120*4,1.0)
  (0.8 on the last two); others return 0.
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

All four remaining rows are compiler-level differences: the same statements,
calls, fields, branches and arithmetic operations are present in both
bodies, and the instruction counts are close. Where the difference is a
frame-size/stack-slot or register-role choice it cannot be steered by
changing the source without dummy variables or non-idiomatic hacks, which
the style guide forbids.

1. **`FLAG::Init` 87.55**. All 4 face cases, 33 vertex and 40 face
   iterations, field defaults, coordinator/service setup and both
   allocations are present; the face loop and switch body now match
   instruction-for-instruction. `unk_110`/`unk_128` are `CVECTOR` fields
   zeroed by local `CVECTOR` block temporaries; the remaining difference is
   that the reference schedules two zero-vector copies through one shared
   12-byte stack temporary, interleaving the two destinations per
   component (`A.x`, `B.x`, `A.y`, `B.y`, `B.z`, `A.z`) and pushing `ebp`
   at the first zero load, while VC6 lowers our two source scopes
   sequentially (same 261-instruction count, different scratch registers
   and stack-slot order). The same scheduling state leaves the
   vertex-loop `y` multiply block after the four constant field stores,
   moves the faces-pointer/rowIndex reloads before `fdivr`, and shifts
   the jump-table entries by 4 bytes; no statement, call, field update or
   handler is missing. Constant `0x3ee66667` for `m_134` is 0.45000002f
   (reference exact bits; `0.45f` rounds to `0x3ee66666`).
2. **`FLAG::RebuildMesh` 97.30, effective** (148 instructions on both sides;
   reccmp reports `100.00%*` and the row is out of the effective queue).
   Functional and structural identity is complete: the Q-mode face loop uses
   the two-case `switch (faceColumn)`, the vertex loop writes
   `vertices[vertexIndex]` directly (no local vertex pointer), `oldColor` is
   taken from the saved `oldFaces` before the delete, and the face-loop
   prelude computes `vertexBase`/`uCoord`/`nextUCoord` before storing
   `face->color`. The remaining difference is scheduler ordering only:
   - reference `fdiv st(1)` is at 0x1000168c before the mesh field stores /
     `add esp` / loop-register clears; ours emits the same `fdiv` at
     0x100016b8 after them;
   - reference `fstp st(0)` + `fdivr qword [1.0]` are at 0x10001714/1716
     before `mov edx,[esp+0x1c]` + `xor ebp,ebp`; ours emits them after
     those two setup instructions;
   - the `nextUCoord` spill `fstp dword ptr [esp+0x10]` is one instruction
     after `sub esi,ebx` in the reference and before it in ours (0x10001760
     vs 0x1000176e).
   Every call, branch, field update, offset and immediate matches; the four
   moved instructions are VC6 `/Od /Og` list-scheduler tie-breaks (same
   priority graph, no missing operation), and source-order/declaration/flag
   permutations do not change them without non-idiomatic tricks.
3. **`FLAG::Render` 43.41** (ours `0x1970` / 1594 instructions against ref
   `0x19c0` / 1632). This is the large cloth animation and its source shape
   is the biggest residue. Every coordinator call (same six virtual
   offsets), UpdateWave call, view fetch, LOD threshold, render-state path,
   both mode branches, all 8 prelude vector constructions and all 8 helper
   call types (3310/3390/33d0/3350/32b0) are present, and the reference's
   constructor / assignment call counts are matched by inline helpers
   returning by value. Remaining differences:
   - frame `0x624` vs ref `0x5ec` (56 bytes more local scratch from our
     helper-return temporaries; reference stack-colours them more tightly);
   - prologue/epilogue register roles (reference reserves `ebx` as the zero
     register; ours reloads/moves zero and spills mesh/view temporaries in
     different slots);
   - the coordinator colour block and wave arithmetic have the same
     expressions and constants but different x87 instruction scheduling and
     stack-slot selection (e.g. reference loads/copies `pos` through
     `[esp+10..18]`, our copy uses the same structure but different
     downstream slots);
   - the view->pos/`m_matrix[12..14]` and colour-clamp/coordinator blocks
     therefore diff on operand registers and some stack offsets; no
     statement, call or field update is missing (the 38-instruction net
     difference is code-size/frame materialisation).
4. **`FLAG::ProcessMessage` 55.12** (ours `0x1b0` / 124 instructions
   against ref `0x17f` / 102). All five commands (Z, K, L, O, Q) are present
   in the same jump-table order with the same payload offsets and pow/scale
   arithmetic. Residue:
   - reference copies the message head to four stack slots and immediately
     pops the temporary `edi` save before dispatch, and keeps the command
     byte in a stack temporary; our compiler keeps `edi` saved for the
     range check and uses a register, so the dispatch/prologue and every
     case epilogue differ by push/pop edi and 1-2-byte offsets.
   - `K` uses the typed packed word at +0x11 and loops over faceCount in the
     same way, but the reference advances a payload pointer (`inc eax`) and
     reloads it in `L`, which we express with packed-struct field reads;
     this adds the `mov eax,[ecx+0x11]` vs `mov eax,[eax]` difference.
   - the Q block is shorter because our compiler shares/relocates the
     epilogue differently (reference Q returns without `pop edi`, ours emits
     the full epilogue); Z now matches the `__CIpow`/`fld st(0)` scaling
     sequence after making the factor a float.
   Every case, call and field write is present; this is register/spill and
   source-cursor-shape codegen, not missing logic.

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
- **The switch byte table `0x100036c8` is data, not a function**; the
  catalogue comment records its role, and `ref_inventory --check-catalogue`
  reports no missing module body.
- **No changes to `plan.md` / `docs/INDEX.md`** (left for the lead after
  review). No files outside FLAG, its catalogue, `notes/FLAG.md` and the
  FLAG row of `tools/recon/targets.json` were modified.

- The view/color/zero local vectors and the base `unk_110`/`unk_128` fields
  use the original common `CVECTOR` (`COMMON_H/cvector.h`); `FLAG_VEC4` and
  `FLAG_POINT` remain the 32-byte four-double types.
