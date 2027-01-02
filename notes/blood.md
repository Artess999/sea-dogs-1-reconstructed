# Blood — blood splat entity

Status: **IN PROGRESS** (2026-12-26). First pass done: **19/19** module bodies
implemented and matched, `datacmp` 1 variable / 0 issues, `verexp` empty, all
three vtables 100, PE audit clean in the module range. Seventeen function rows
are effective-matched; the two open rows (`BLOOD::Spawn` 90.95 and
`BLOOD_ITEM::Update` 92.42) are compiler scheduling / x87-operand tie-breaks,
with no statement, call or handler missing. `BLOOD_ITEM::Spawn` is 100.00% raw.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.13%**, Progress **99.13%**, Implemented 19/19 |
| `datacmp --all` | 1 variable, 0 issues (`s_texture = -1`) |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | ref `0x4e1c`, ours `0x4e22` (0x6 long) |
| `.rdata` | ref `0x87e`, accepted `0x87e` (equal) |
| `.data` | ref `0xd38`, ours `0xd38` (equal) |
| `.reloc` | ref `0x57a`, ours `0x57a` (equal) |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **two** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`, target flag `/Ow`; `LIB-DIFF` (ref-only MASM object `0x0c/7291`, see Residues) |
| analysis parity | `build_debug_vc6.py --skip-build`: `.text` `0x4e22` on both accepted and analysis |

## Inventory

`ref_inventory`: 131 bodies, **18 module**, 113 library, **0 unknown**; export
`0x10001000` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). IDA follows the tail `jmp`
from `CreateEntity` into the inlined constructor, so the inventory reports
`0x10001000` as one 55-byte body; the reference is two functions, like the
MARKER constructor gotcha:

- `0x10001000` `CreateEntity` (32 bytes): `new 0x94`, null check, tail
  `jmp 0x10001020`;
- `0x10001020` `BLOOD::BLOOD` (23 bytes): `Entity` vptr, BLOOD vptr,
  `m_items = 0`, `m_count = 0`.

The catalogue marks both (`0x10001020` separately), hence 19 rows against the
inventory's 18 module bodies. Two translation units: `BLOOD.cpp` links first
(function order and `.data` layout) and `BLOOD_ITEM.cpp` second, giving the two
`0x0b/8447` module objects.

| ref address | body | catalogue symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity`: `new BLOOD`, tail `jmp` ctor | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001020 | `BLOOD::BLOOD` (inlined into CreateEntity in IDA) | `??0BLOOD@@QAE@XZ` | 100 |
| 0x10001040 | Entity `ProcessMessage(dword, dword, dword)` (`xor eax,eax; ret 0Ch`, slot 5) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001050 | folded `xor eax,eax; ret 8` (slots 4/8) | `?CreateState@Entity@@UAEKKK@Z` (`Entity::Realize`) | 100 |
| 0x10001060 | BLOOD scalar deleting destructor | `??_EBLOOD@@UAEPAXI@Z` | 100 |
| 0x10001080 | `BLOOD::~BLOOD` (101 B) | `??1BLOOD@@UAE@XZ` | 100 |
| 0x100010f0 | Entity `Init` (`mov eax,1; ret 4`, slot 1) | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001100 | folded `xor eax,eax; ret 4` (slots 2/6/7) | `?f2@Entity@@UAEKK@Z` (`Entity::ProcessMessage(unsigned long)`) | 100 |
| 0x10001110 | Entity scalar deleting destructor (IDA misnames facet) | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001130 | `BLOOD::Init` (74 B) | `?Init@BLOOD@@UAEHPAX@Z` | 100 |
| 0x10001180 | `BLOOD::Execute` — `xor eax,eax; ret 4` | `?Execute@BLOOD@@UAEJK@Z` | 100 |
| 0x10001190 | `BLOOD::Realize` (69 B), per-item update/draw loop | `?Realize@BLOOD@@UAEJKJ@Z` | 100 |
| 0x100011e0 | `BLOOD::ProcessMessage` (186 B), spawn/free-slot search | `?ProcessMessage@BLOOD@@UAEJPAE@Z` | 100 |
| 0x100012a0 | `BLOOD::Spawn` (796 B), finds `"sab2"` frames and builds matrix | `?Spawn@BLOOD@@AAEKKK@Z` | 90.95 |
| 0x100015c0 | `BLOOD_ITEM::BLOOD_ITEM` (13 B) | `??0BLOOD_ITEM@@QAE@XZ` | 100 |
| 0x100015d0 | BLOOD_ITEM scalar deleting destructor (30 B) | `??_GBLOOD_ITEM@@UAEPAXI@Z` | 100 |
| 0x100015f0 | `BLOOD_ITEM::~BLOOD_ITEM` (7 B, vptr only) | `??1BLOOD_ITEM@@UAE@XZ` | 100 |
| 0x10001600 | `BLOOD_ITEM::Spawn` (338 B), fills 32 vertices/velocities | `?Spawn@BLOOD_ITEM@@QAEXPAM0PAUGeometryGroup@@@Z` | 100 |
| 0x10001760 | `BLOOD_ITEM::Update` (378 B), fall/blend/draw | `?Update@BLOOD_ITEM@@QAEXPAVSERVICE@@K@Z` | 92.42 |

Vtables: **0x10006098** `BLOOD` (9 slots), **0x100060bc** `Entity` (9 slots),
**0x100060e0** `BLOOD_ITEM` (1 slot, scalar deleting destructor). All three
tables 100. The catalogue uses the PDB folded-body survivors: 0x10001040
`?ProcessMessage@Entity@@UAEJKKK@Z`, 0x10001050 `?CreateState@Entity@@UAEKKK@Z`
(report `Entity::Realize`), 0x100010f0 `?Init@Entity@@UAEHPAX@Z`, 0x10001100
`?f2@Entity@@UAEKK@Z` (report `Entity::ProcessMessage(unsigned long)`); the
BLOOD scalar deleting destructor resolves as `??_EBLOOD` (not `??_GBLOOD`;
reccmp logs a failed match for the latter).

## Object layouts

**`BLOOD` — 0x94 bytes.**
```
+0x000  vptr (BLOOD vtable)
+0x004  m_id             unused
+0x008  m_serviceId      unused
+0x00C  m_flags          set to 1 by Init
+0x010  m_pad10[0x74]    +0x010 .. +0x083
+0x084  VAPI * m_api
+0x088  SERVICE * m_service      v59(v50(2))
+0x08C  BLOOD_ITEM ** m_items    realloc-grown pointer list
+0x090  dword m_count
```

**`BLOOD_ITEM` — 0x588 bytes.**
```
+0x000  vptr (BLOOD_ITEM one-slot vtable)
+0x004  byte m_04        1 = free/unspawned, 0 = live
+0x005  SPRITE_TRAIL_VERTEX m_vertex[32]   stride 0x20 (packed, alignment 1)
+0x408  float m_vel[32][3]          stride 0x0C
```
The vertex record is 0x20 bytes: `m_00` (0), `x,y,z`, `u` (0.005f), `m_14`
(0), `color` (initial 0xFFFFFF), `m_1C` (0). Putting `#pragma pack(1)` on the
vertex type is what places the array at +5; normal 4-byte alignment would place
it at +8. Velocities then realign to +0x408, ending exactly at 0x588.

Engine frame/target layouts:
- `BLOOD_FRAME` (SERVICE::v21 result): GeometryGroup prefix at `+0x00..+0x23`
  (`m_count`, `m_unk_04`, `m_frameBase`, `m_keyOffset`, `m_radius`,
  `m_centerX/Y/Z`, `m_flags`), name at +0x24, 15-float affine matrix at
  +0x54 (`matrix[0..14]`, row stride 4; last-row w implicit 1).
- `BLOOD_NODE` (VAPI::v40 target): texture/frame id at +0x10, 15-float affine
  matrix at +0x84.
- `BLOOD_ITEM::Spawn` takes the combined matrix (`r`), the frame scale pointer
  (first v21 output) and the frame pointer (unused by the body).

## Behaviour

- **CreateEntity** (`0x10001000`): `new BLOOD` (`operator new(0x94)`); the
  out-of-line constructor at 0x10001020 stores the BLOOD vtable and clears
  `m_items`/`m_count`. `CreateEntity` tail-jumps to it.
- **`BLOOD::~BLOOD`** (`0x10001080`): stores the BLOOD vtable, then if
  `m_items` is set walks `0..m_count-1`, calls the virtual scalar deleting
  destructor (`delete m_items[i]`) and clears each slot, calls
  `operator delete(m_items)`, and restores the Entity vtable (also on the null
  branch).
- **`BLOOD::Init`** (`0x10001130`): stores the api, rejects null, obtains
  `m_service = v59(v50(2))`, rejects null, sets `m_flags = 1`, returns 1.
- **`BLOOD::Execute`** (`0x10001180`) returns 0; **`BLOOD::Realize`**
  (`0x10001190`) calls `item->Update(m_service, delta)` for each item using its
  first argument as delta and returns 0.
- **`BLOOD::ProcessMessage`** (`0x100011e0`): no null check; returns 1 unless
  `head.type == 0x1000`. Scans the pointer list for the first item whose
  `m_04` is nonzero (free slot); if found repopulates that slot. Otherwise
  `realloc`s the list by one pointer, allocates `new BLOOD_ITEM` (0x588),
  stores it at `m_items[m_count]`, calls
  `Spawn(m_count++, message->head.command)`, and returns 1.
- **`BLOOD::Spawn`** (`0x100012a0`): resolves `node = v40(target)`; reads
  `id = node->m_texture`; if id >= 0 queries `count = m_service->v20(id)` and
  loops frames `i = 0..count-1`. For each frame returned by
  `m_service->v21(&scale, &unused, id, i)` whose name at +0x24 compares
  case-insensitively with `"sab2"`, builds a 4x4 row-major affine matrix
  `r = frame->matrix * node->matrix` using the 15 stored floats (last column
  is not stored; `r[3]=r[7]=r[11]=0`, `r[15]=1`), then calls
  `m_items[index]->Spawn(r, scale, frame)`. Returns the frame count (or the
  last result when an early check fails).
- **`BLOOD_ITEM::BLOOD_ITEM`**: stores its one-slot vtable and sets `m_04 = 1`.
- **`BLOOD_ITEM::~BLOOD_ITEM`**: stores the BLOOD_ITEM vtable, returns; scalar
  deleting destructor deletes when bit 0 is set.
- **`BLOOD_ITEM::Spawn`** (`0x10001600`): computes the initial point into
  `float position[3]` from the combined matrix and scale vector,
  `p = mat[0..2]*scale components + mat[12..14]` (terms in the reference's
  order). For 32 vertices it writes `m_00=0`, copies `position[0..2]` into the
  vertex x/y/z through a 3-axis loop (`float *vertexPos = &m_vertex[i].x`),
  `u=0.005f`, `m_14=0`, `color=0xFFFFFF`, `m_1C=0`; then four `rand()` calls
  give `rnd = rand()*(1.5f/32767.0f)+0.5f`,
  `vel.x = (rand()*(1.4f/32767.0f)+0.3f)*rnd*mat[8]`,
  `vel.y = (rand()*(0.6f/32767.0f)+0.7f)*mat[9]*rnd`,
  `vel.z = (rand()*(1.4f/32767.0f)+0.3f)*mat[10]*rnd`. Ends with `m_04 = 0`.
  The position array gives the reference frame layout (temp `+0x10`, `this`
  `+0x14`, position `+0x18..+0x20`) and the 3-axis copy gives the reference
  reload/store schedule (`mov ecx,[px]; mov edx,[py]; mov eax,esi; ...`).
  The local `matrixPtr`/`scalePtr` aliases and the `horizontalVelocity`
  temporary pin the commutative x87 operand order to the reference; they
  optimize into the same `edi`/`eax` registers and leave the frame unchanged.
- **`BLOOD_ITEM::Update`** (`0x10001760`): `void`; returns early if `m_free`
  is set. Otherwise lazily loads `"blood.tf"` through `service->LoadTextureResource`
  into the static `s_texture` (starts -1), computes
  `gravity = delta * 0.009800001f` and `step = delta * 0.001f`, and for 32
  vertices subtracts gravity from `vel.y`, adds `step * vel` to each position,
  updates `m_free &= (y < 0.0f)` (original-engine bug #506 preserved), computes
  `shade = (long)(y * (255/0.7))`, clamps to 0..255, writes
  `color = (shade<<16)|(shade<<8)|shade`. Then issues `service->SetRenderState`
  states `(0x0E,0)`, `(0x0F,0)`, `(0x1B,1)`, `(0x13,2)`, `(0x14,2)`, draws with
  `service->DrawSpriteQuads(0, s_texture, 1, 1, (dword)(sizeof(m_vertex) / sizeof(m_vertex[0])), &m_vertex[0])`, restores
  `(0x1B,0)`, and sets `(0x0E,1)`.

The module's only initialized global is `static long s_texture = -1` at
0x10007038 (`GLOBAL` marker; `datacmp` MATCH). `"sab2"` sits at 0x10007030 and
`"blood.tf"` at 0x1000703c in `.data`.

## Compiler flag: `/Ow` closes `~BLOOD` and `ProcessMessage`

The reference module was compiled with **`/Ow`** (assume no aliasing across
function calls), like the earlier flag-driven destructor fix in `WS_BUTTON`
(`/GX-`). Without it, VC6 cannot keep `m_items` in `eax` across the virtual
`delete` call inside the destructor loop: it reloads `m_items` at the top of
each iteration, which loses `eax` to the count compare and leaves `this` in
`esi` / `i` in `edi`. With `/Ow`, the compiler keeps `m_items` in `eax` across
the null branch and reloads it only after the call, naturally giving
`this = edi`, `i = esi`, and the reference's exact 101-byte body. The same
flag also closes the `ProcessMessage` `m_count++` schedule (the command load
moves ahead of the store). `targets.json` carries `"/Ow"` in Blood's `cflags`;
the rest of the module's rows are unchanged. `~BLOOD` went 31.88 -> 100 and
`ProcessMessage` 96.67 -> 100, raising Accuracy/Progress 93.35 -> **97.11**.

## Residues

1. **`BLOOD::Spawn` 90.95.** The matrix product is written as sequential
   `product = left; sum = product * right;` accumulation, which reproduces the
   reference's 12 element-term order, operand load/multiply order and
   `faddp`/`fstp` shape. Testing `targetNode` after the `GetEntity` cast and
   returning from the frame loop (`return apiResult;`) reproduces the reference
   early branch layout (`mov edi,eax; xor ebp,ebp; cmp edi,ebp; ...`) and
   shared epilogue without extra moves. Frame scan, `_strcmpi`, zero writes,
   `r[15] = 1`, matrix build and `Spawn` call are all present. What remains is
   compiler scheduling and stack-slot ordering: the reference hoists its
   argument pushes (`push esi; push edx`), call-target pointer load and zero
   stores into the middle of the row 8 computation, while ours keeps them
   later; the scalar frame slots are still cyclically permuted by 4 bytes
   (ours `apiResult` at `[P+0x10]`, `modelId` at `[P+0x14]`, `frameParam` at
   `[P+0x18]`; reference `modelId` at `[P+0x10]`, `frameParam` at `[P+0x14]`,
   `count` at `[P+0x18]`). No statement, call, handler or x87 operation is
   missing; both remaining differences are VC6 scheduler/frame-layout
   tie-breaks.
   Recheck against `D:/msvc6-research/MSVC6-decomp`: `order_stack_object` /
   `pack_stack_slots` order scalar slots by stack-operand reference count and
   encounter order before `schedule_instructions`; the scheduler splits the
   block into 0x51-tuple windows (`sched_region_end`) and schedules ready
   nodes by DAG height with tuple-index tie-breaks. Local names, declaration
   order, `long`/`dword` spellings, cast placement, loop/if forms, constant
   store placement, `register`, aliases, `static __inline` helpers and all
   tested VC6 codegen flags (`/Oa`, `/Ob2`, `/Os`, `/Op`, `/Ox`, `/G4`-`/G6`,
   `/Ow`, explicit `/O2` flag set, mixed RTM front end) leave the scalar slot
   layout unchanged or reduce the match; moving the constant stores to the
   reference's scheduled positions requires interleaving them inside x87
   terms, which changes the lowering (`fadd`/`fstp st(0)`) and drops the row to
   88.36. No clean source form found that closes either tie-break.
2. **`BLOOD_ITEM::Update` 92.42 (current report).** All velocity, fall, flag,
   shade clamp, colour and service calls are present, and the `void`
   signature/0x0C frame match the reference. The loop keeps the reference
   `fstp [ebp]` velocity store/reload, `fmul` order/operand shape, `dy`/`dz`
   spills, `position`/`velocity` induction bases (`edi = ebx+0x11` for
   `m_vertex[i].x` pointer, `ebp = ebx+0x40c` for the velocity row) and the
   `[edi-8]`/`[edi-4]`/`[edi]`/`[edi-0x14]` object accesses. The source uses
   local `velocity` and `position` pointers (array reads stay on `m_vel`) to
   pin those bases and force the reference store/reload. What remains is a
   pure VC6 tie-break: the reference executes the `vel.y -= gravity` block
   (`fld [ebp]; fsub; fstp [ebp]`) before the x-product block
   (`fld st(0); fmul [ebp-4]`), while ours emits the same two blocks in the
   opposite order; the delta-conversion temp/`gravity` and `dy`/`dz` spill
   slots are cyclically permuted (`[esp+0x14..0x18]` + spills `0x10`/`0x14`
   vs reference `[esp+0x10..0x14]` + spills `0x14`/`0x18`), and the prologue
   places `lea edi`/`fild`/`lea ebp` one slot apart. Tested clean statement
   orders (update-first vs dx-first), all array/pointer access mixes, local
   pointer/alias forms, declarations/scopes, operand parentheses/commas,
   inline helpers, and compiler flags (`/O*`, `/G3`-`/G6`, `/Ow`, `/Oa`,
   `/Op`, `/Ob*`): each trade closes only one of the two scheduling/spill
   tie-breaks and never both. No statement, call or x87 operation is missing.
3. **Sections / Rich header.** `.text` is `0x4e22` against `0x4e1c` (0x6
   longer; the CRT closure differs), while `.rdata` (`0x87e`), `.data` (`0xd38`)
   and `.reloc` (`0x57a`) match exactly. Rich is `LIB-DIFF`: module objects
   match (`0x0b/8447` x2), and the reference carries one MASM object
   (`0x0c/7291`) that our link does not pull. Dead CRT closure only; all 19
   module rows are present.

## Inventory gotchas

- **Two functions under one IDA body.** The tail `jmp` at 0x10001013 made IDA
  report `0x10001000` as one 55-byte body. The reference is `CreateEntity`
  (0x10001000, 32 bytes) plus `BLOOD::BLOOD` (0x10001020, 23 bytes); the
  catalogue marks both. With an inline header constructor our `CreateEntity`
  was 51.85 and no constructor row existed; moving the constructor out of line
  fixed both to 100 and gave 19/19.
- **Folded base names changed after the constructor split.** The PDB now keeps
  `?CreateState@Entity@@UAEKKK@Z` for the ret-8 zero stub at 0x10001050 (report
  `Entity::Realize`) and `?f2@Entity@@UAEKK@Z` for the ret-4 zero stubs at
  0x10001100 (report `Entity::ProcessMessage(unsigned long)`); the catalogue
  was re-pointed to those survivors.
- **BLOOD scalar deleting destructor symbol is `??_EBLOOD`.** Marking
  `??_GBLOOD` logs a failed match and loses the row/vtable slot; the vector
  name resolves at the folded deleting-destructor address.
- **Packed vertex array.** The reference writes the first vertex at item+5;
  `#pragma pack(1)` on the shared `SPRITE_TRAIL_VERTEX` type in
  `COMMON_H/face.h` reproduces that offset while the trailing float array
  still aligns to +0x408 and gives the 0x588 object size. This packing was
  lost when the local `BLOOD_VERTEX` was folded into the shared type and is
  now restored. Marker's +0x28 placement is unaffected (already 4-aligned).
- **`BLOOD_ITEM::Update` returns `void`.** The caller ignores the result and
  the reference body has no AL write on the work path; using `void` with
  `if (!m_free) { ... }` reproduces the reference's `mov al,[ebx+4]` test and
  epilogue without the extra `xor al,al`. The catalogue symbol is
  `?Update@BLOOD_ITEM@@QAEXPAVSERVICE@@K@Z`.
- **`s_texture` address.** Its `GLOBAL` marker at 0x10007038 is required:
  `datacmp` reports MATCH (`-1`), and the string literals sit at 0x10007030
  (`"sab2"`) and 0x1000703c (`"blood.tf"`), matching the reference `.data`
  order because `BLOOD.obj` links before `BLOOD_ITEM.obj`.

## Missed-method audit

`blindspots --module Blood`: 131 reference procedures, 29 annotated at start,
0 interior-only, 0 documented-unannotated, 102 blind, `gap-unexplained: 2`
(**0 with non-padding bytes**), Ghidra 115 same_start, 16 IDA-only, 0
Ghidra-only. `structure_audit --module Blood`: 495 starts, 127 IDA starts
reached, 127 confirmed, 1 outside-IDA start (**0 strong**, weak only at
0x10005618 outside the module), 33 unexplained spans / 751 bytes, all in the
CRT range starting at 0x1000294c. Every span inside the module range
`0x10001000..0x100018df` is padding or data; all 19 module functions carry
`FUNCTION` markers on their real starts.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `BLOOD.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (Blood)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-08).
- Scanner: `python tools\recon\style_rules_scan.py --module Blood --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=2 (r8 2) -> after candidate=0; fixed 2, retained documented exceptions 0. Final global scan candidate 413; Blood candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-7 | 0 | 0 | - | - |
| 8 magic/capacity | 2 | 2 | fixed 2 | `BLOOD_ITEM.h:10` `BLOOD_TRAIL_AXIS_COUNT 3`; `:23` `m_vel[...][BLOOD_TRAIL_AXIS_COUNT]`; `BLOOD_ITEM.cpp:20,30` local `position` and `axis` loop use it |

- Retained exceptions: none.
- Original-engine bug references: #33/#52 and #506 preserved; GOG patches: none.
- Cross-module checks: `BLOOD_ITEM.h` changed, included only by Blood sources; only Blood rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x4e22` bytes on both sides.
  - reccmp --nolib: 19/19 implemented, Accuracy/Progress 99.13% (baseline `BLOOD::Spawn` 90.95 and `BLOOD_ITEM::Update` 92.42 residues unchanged).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 3/3 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- #33: BLOOD::Spawn now returns 0 on all failure/non-positive early paths instead of leaving an undefined EAX value.
- #52: replaced unbounded `_strcmpi` on the 4-byte `GeometryGroup::m_name` with `_strnicmp(..., sizeof(group->m_name))`.
- #120: every listed ProcessMessage guards NULL pData before dereferencing it; Shadow also guards missing api, Tornado guards missing coordinator/smoke, FOUNTAIN guards missing sound service.
- #211: ProcessMessage checks realloc and new results before overwriting m_items or storing a null item.
- #506: Update tracks whether all vertices fell below ground and sets m_free to 1 only then, allowing busy slots to be reused.
