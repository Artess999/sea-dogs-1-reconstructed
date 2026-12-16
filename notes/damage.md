# DAMAGE - first pass record

Status: **IN PROGRESS** (2026-12-16). First pass done: **25/25** catalogued
module bodies implemented and matched (`Implemented == function_count`);
`datacmp` **14 variables / 0 issues**; `verexp` empty; all **3 vtables 100%**;
PE structural audit clean in the module code range. Seventeen function rows are
exact; eight rows are open codegen/source-form residues (register allocation,
stack-slot colouring, operand order, address-mode folding and the original
raw-cursor/redundant-copy forms), with every reference call, branch, field,
FPU operation and handler present.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **88.89%**, Progress **88.89%**, Implemented **100.00% (25 / 25)** |
| exact rows | **17 / 25** function rows at 1.0 + **3 / 3** vtables at 100.00%; 8 open rows listed below |
| `reccmp-datacmp --all --verbose` | **14 variables, 0 issues**: 12 exception strings + `g_holeTf` + `g_log` |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **3 tables, 100%**: `DAMAGE_BASE` `0x100080b0`, `Entity` `0x100080dc`, `DAMAGE` `0x10008358` |
| `.text` | ref **`0x6f0a`**, accepted/analysis **`0x6e3a`** (-`0xd0`; analysis parity `.text 0x6e3a bytes on both sides`) |
| `.rdata` | ref **`0x11bf`**, accepted **`0x11bf`** (analysis **`0x11df`**, +`0x20` debug-directory shift) |
| `.data` | ref **`0xda0`**, accepted/analysis **`0xda0`**; module `hole.tf` at `0x1000a030` matches bytes, module initialized string/constant block in `.rdata` matches ref bytes at the same addresses; `g_log` BSS is at `0x1000a810` vs ref `0x1000a820` (`0x10` CRT/BSS closure shift) and matches by name |
| `.reloc` | ref **`0x8bc`**, ours **`0x8b4`** |
| toolchain | VS6 **SP3** (`C2` 12.00.8447, module objects `0x0b/8447` x2) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich **`COMPILER-MATCH`** (all 7 entries identical, 0 ref-only/ours-only) |
| target row | `tools/recon/targets.json`: `libs` `[]`, cflags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; `/GX-` default emits the reference SEH/catch funclets with the expected C4530 warning (same pattern as FORT) |
| analysis parity | `.text 0x6e3a bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target DAMAGE`) |
| structure audit | module range `0x10001000..0x10002ea0` (first module `FUNCTION` to first `LIBRARY`): **0** spans; all 33 audit spans are CRT/library above the module range (`padding=315B/23s`, `data=93B/3s`, `code=27B/1s`, `unclassified=26B/6s`); `structure_only_strong` empty, one weak outside (`0x10007738`); `blindspots`: `gap-unexplained: 1 (0 with non-padding bytes)`, 0 strong outside-IDA, Ghidra 178 procedures / 153 same-start / 33 IDA-only / 0 Ghidra-only |
| catalogue | `ref_inventory --check-catalogue`: **25 module bodies, marked, no missing body**; annotation has **25 FUNCTION**, **9 LIBRARY**, **14 GLOBAL**, **3 VTABLE** markers; `annotations_lint.py` clean |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target DAMAGE`: **211** bodies, **25
module**, **150 library**, **36 unknown**; export `0x10001150` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`.

All 25 inventory module bodies are catalogued `FUNCTION` with our PDB symbol
names. The 36 unknown entries are EH plumbing, not separate game bodies: 24
interior catch funclets (`52`/`25` bytes, Ghidra-only) of the twelve
try/catch methods, and 12 ten-byte `SEH_...` thunks at `0x10007e50..0x10007f00`
above the module code range. The catalogue also has 9 `LIBRARY` boundary/EH
markers (`??3`, `__fpmath`, `__cfltcvt_init`, `??2`, `_rand`,
`__CxxThrowException@8`, `__ftol`, `__CRT_INIT@12`,
`__DllMainCRTStartup@12` at ref `0x1000344f`, which IDA inventory names
`DllEntryPoint`).

Two virtual slots have different names in our reconstructed `entity.h`:
reference slot 3 is the body whose catch string is
`long DAMAGE::Execute(DWORD DeltaTime)` and reference slot 4 is the body whose
catch string is `long DAMAGE::Realize(DWORD DeltaTime, long vp_ind)`. They are
implemented as the overrides `DAMAGE::Realize` (slot 3) and `DAMAGE::f4`
(slot 4); the catch string literals are byte-identical to the reference.

| ref address | body | catalogue symbol | row |
|---|---|---:|---:|
| 0x10001000 | `DAMAGE_BASE` ctor (zero matrix/104/value, `m_18=1`, `m_handle=-1`) | `??0DAMAGE_BASE@@QAE@XZ` | 100 |
| 0x10001050 | folded Entity `ret 4` stub | `?Execute@Entity@@UAEKK@Z` | 100 |
| 0x10001060 | folded Entity `xor eax,eax; ret 8` stub | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001070 | shared Entity/DAMAGE_BASE scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001090 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x100010a0 | folded Entity `ret 0Ch` stub | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100010b0 | base `Init`: `m_flags=0x10; return 1` | `?Init@DAMAGE_BASE@@UAEKPAX@Z` | 100 |
| 0x100010c0 | base `Set6`: six dwords into `m_value` | `?Set6@DAMAGE_BASE@@UAEKMMMMMM@Z` | 100 |
| 0x10001110 | base `SetValue`: `m_value[index]=value` | `?SetValue@DAMAGE_BASE@@UAEKKM@Z` | 100 |
| 0x10001130 | folded base `ProcessMessage`/`Realize` `ret 4` stub | `?ProcessMessage@DAMAGE_BASE@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001140 | base `f4`: `mov eax,1; ret 8` | `?f4@DAMAGE_BASE@@UAEKKK@Z` | 100 |
| 0x10001150 | export `CreateEntity`: `srand(GetTickCount()); new DAMAGE` + field init | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 97.22 |
| 0x100011e0 | `DAMAGE::Init`: log, context 2/3 services, flags `0x51`, `hole.tf`, 16 sets, ramp | `?Init@DAMAGE@@UAEKPAX@Z` | 100 |
| 0x10001370 | `DAMAGE::ProcessMessage`: type 14 restore loop / type 25 stain | `?ProcessMessage@DAMAGE@@UAEKPAUMESSAGE@@@Z` | 49.65 |
| 0x10001570 | slot3 `Execute`: per-stain elapsed/FreeStain loop | `?Realize@DAMAGE@@UAEKK@Z` | 100 |
| 0x10001660 | slot4 `Realize`: service state, distance ramp, vertex colour/fade, submit | `?f4@DAMAGE@@UAEKKK@Z` | 71.32 |
| 0x10001b70 | `CodeDamageState` static `__fastcall` | `?CodeDamageState@DAMAGE@@SIKHMM@Z` | 100 |
| 0x10001cc0 | `DecodeDamageState` static `__fastcall` | `?DecodeDamageState@DAMAGE@@SI_NKAAHAAM1@Z` | 100 |
| 0x10001db0 | `SetStain`: segment search, query, CopyVertex x3, UV/random, state/owner | `?SetStain@DAMAGE@@QAEXJJJMMM@Z` | 60.34 |
| 0x10002400 | `FreeStain`: min-group compaction, state clear/counters | `?FreeStain@DAMAGE@@QAEXI@Z` | 74.59 |
| 0x100025b0 | `FindFreeStain`: free search / full oldest-stain reuse | `?FindFreeStain@DAMAGE@@QAEHXZ` | 82.95 |
| 0x10002710 | `RestoreStain`: Decode, segment search, CopyVertex x3, random, UV, state | `?RestoreStain@DAMAGE@@QAEXJK@Z` | 58.56 |
| 0x10002b00 | `MoveByNormal`: cross product, normalize *1e-4, add to 3 vertices | `?MoveByNormal@DAMAGE@@QAEXI@Z` | 24.91 |
| 0x10002dc0 | `CopyVertex`: copy position/uv/normals, init colour pair | `?CopyVertex@DAMAGE@@QAEXAAUTSET_VERTEX@@AAUVertex3DF@@@Z` | 100 |
| 0x10002f09 | CRT `_srand` (called from CreateEntity) | `_srand` | 100 |

## Source and data layout

Two translation units match the reference Rich `0x0b/8447` x2 module objects:
`a_base.cpp` (`DAMAGE_BASE` ctor, `Init`, `Realize`, `f4`, `ProcessMessage`,
`SetValue`, `Set6`) and `b_damage.cpp` (module strings/data, `CreateEntity`,
all `DAMAGE` methods, `CodeDamageState`, `DecodeDamageState`, the inline
`ScaleColor` helper used by `f4`). `DAMAGE.h` is the local object/interface
header; no `COMMON_H` header was changed.

Key layouts:

- `DAMAGE_BASE : Entity` (0x158 bytes): `+0x004 id, +0x00c flags, +0x010 handle,
  +0x018=1, +0x020 owner/command id, +0x050 DAMAGE_OWNER*, +0x084 matrix[16],
  +0x104[3], +0x134 synced state, +0x140 value[6]`.
- `DAMAGE : DAMAGE_BASE` (0xB48 bytes): `+0x158 DAMAGE_API*, +0x15c/+0x160
  DAMAGE_SERVICE* (context 2/3), +0x164 target entity, +0x168 render info
  (type 2, vertex/set pointers, counts), +0x184 TSET_VERTEX[48] (0x28 stride),
  +0x904 DAMAGE_SET[16] (v0=3i, v1=3i+1, v2=3i+2, texture),
  +0xA04 ramp byte*, +0xA08 DAMAGE_STAIN[16] (0x14 stride: elapsed, duration,
  invDuration, state, group)`.
- `TSET_VERTEX` 0x28: x,y,z, nx,ny,nz, u,v, color, color2. `Vertex3DF` 0x28:
  x,y,z, u,v, unk_14/18, nx,ny,nz. `DAMAGE_SET` 0x10; `DAMAGE_STAIN` 0x14;
  `DAMAGE_OWNER` states[16] at +0x780; `DAMAGE_ENTITY` fields at +0x10/+0x134/
  +0x140/+0x148; `DAMAGE_VIEW` +0x18/+0x20; `DAMAGE_QUERY` 0x7C with result at
  +0x64; `DAMAGE_GEOMETRY_VTABLE` query at +0x58 (`__stdcall`).
- `DAMAGE_API` local vtable layout: slots +0x30 (`v12` log), +0xA0 (`v40`
  entity), +0xC8 (`v50` context id), +0xEC (`v59` service), +0x124 (`v73`),
  +0x12C (`v75`), +0x158 (`v86`).
- `DAMAGE_SERVICE`: +0x18 texture load, +0x1C model object, +0x34 submit
  render info, +0x54 segment lookup, +0x6C render state, +0x74 ramp owner,
  +0x8C matrix.

Module data:

- Twelve exception strings in `.rdata` at `0x10008100..0x10008358` (reference
  order) are global `const char[]` objects in `b_damage.cpp` and annotated
  `GLOBAL`; they match `datacmp` and the accepted `.rdata` bytes are identical
  to the reference at the same addresses.
- `hole.tf` at `0x1000a030` is a global `char[8]` and matches.
- `g_log` (BSS pointer) matches by name; its address differs by `0x10` due to
  CRT/BSS closure placement.
- The 15 floats at `0x10008384..0x100083bc` are **compiler literal-pool
  constants** from the source literals (`0.001f`, `0.0f`, ...), not named
  source globals: IDA/globals does not list them as module symbols and the
  reference code loads them as `flt_...`. They are emitted by our compiler at
  the same relative `.rdata` addresses and their bytes are identical; they are
  deliberately not `GLOBAL`-annotated because inventing named globals in
  source changes VC6's x87 operand order (global const loads before the other
  operand) and would lower function matching while duplicating the constant
  pool. `datacmp` therefore verifies the 14 real named module variables.
- Vtables: `DAMAGE_BASE` and `Entity` are emitted by `a_base.cpp`, `DAMAGE` by
  `b_damage.cpp`; accepted `.rdata` has the same 3-table layout (`0x100080b0`,
  `0x100080dc`, `0x10008358`) and all vtable rows are 100%.

## Residues (codegen/source-form, all statements present)

1. **`CreateEntity` 97.22.** Only instruction-order difference: reference emits
   `push edi` before the `DAMAGE_BASE` ctor call, ours after it; same allocation,
   ctor call, field initialization (`m_164`, stains, value, render info) and
   return paths.
2. **`DAMAGE::ProcessMessage` 49.65.** Reference's original signature is
   `ProcessMessage(BYTE* pData)` and advances a byte pointer through the
   payload, spilling the cursor after every 4-byte read (~20 extra
   `add esi,4`/`mov [ebp-2C],esi` instructions), and assigns `this` to `edi`
   with the payload cursor in `esi`; ours uses the clean typed
   `DAMAGE_PAYLOAD` struct (same offsets +0x10..+0x20), with `this` in `esi` and
   the payload pointer in `edi`, plus permuted stack slots/frame `0x48` vs
   `0x44`. Every branch (`type != 14`, `type == 25 && rand() <= 2000`,
   `command == m_20`, non-negative sobj/trg, `geoID != -1`, 16-iteration
   `RestoreStain` loop), call (`v40`, `SetStain`, `RestoreStain`), and field
   offset matches. Raw byte-pointer arithmetic is forbidden by the matching
   style rules, so the cursor spills cannot be reproduced without dummy state.
3. **`DAMAGE::f4` (reference slot4 Realize) 71.32.** Reference body 1294 B,
   ours 0x52C main+EH. Same sequence of service state calls (`s27` 22/28/14/3/
   15/27/21/19/20, `s35` matrix), `v73/v75/v86/v40` calls, distance ramp and 48
   colour writes, active-stain fade (clamp to [0,1], unrolled 3-vertex RGB
   scaling via the inline `ScaleColor`), and closing `s13`/`s27` calls. All
   remaining differences are stack-slot numbering/register roles in the
   unrolled scalar temporaries and loop index slots (reference frame `0xA4`
   vs ours slightly larger due to separate temps for three inlined
   `ScaleColor` blocks).
4. **`DAMAGE::SetStain` 60.34.** Frame/stack-slot ordering differs (reference
   keeps several pointer/geometry slots at `0x24/0xD0/0xDC/0x30/0xB4/0xD4`,
   ours remaps them); remaining differences are register allocation, local
   declaration order, address-mode folding of `m_vertices[base+k]` versus the
   reference pointer plus constant displacement, and operand materialization in
   the FPU math. All `FindFreeStain`, `s21` segment loop/post-loop checks,
   `s07`/query `__stdcall` call, `CodeDamageState` checks, three `CopyVertex`
   calls, random duration/elapsed/inverse, matrix transform, Gram-Schmidt
   UV/projection math, `MoveByNormal`, state/owner save and counter updates
   are present.
5. **`DAMAGE::FreeStain` 74.59.** Same 88-instruction logic (reference 419 B,
   ours 416 B): active-test, 16-slot min-group scan, three 40-byte `rep movsd`
   vertex copies, group update, state/owner clear and count decrements. Only
   register allocation differs: reference keeps parameter in `esi` and loop
   index in `edx` and spills indices to `[ebp-0x14]/[ebp-0x18]`, ours has
   `edx`/`esi` swapped and index slots `[ebp-0x18]/[ebp-0x14]`.
6. **`DAMAGE::FindFreeStain` 82.95.** Exact 338-byte size both sides. Free
   branch loop uses `eax`/`edx`, full branch uses `edx`/`edi`; only stack-slot
   permutation (`free index` `[ebp-0x14]` vs `[ebp-0x20]`, full best/loop
   `[ebp-0x1c]/[ebp-0x20]` vs `[ebp-0x14]/[ebp-0x1c]`) and final
   `jne`/`je` return-branch layout differ. All state tests, group assignment,
   max-elapsed scan (strict `>`), and `0.6 * duration <= elapsed` check match.
7. **`DAMAGE::RestoreStain` 58.56.** Frame/stack-slot ordering and register
   allocation differ from the reference's 5 pre-loop zeroed locals and
   pointer-based vertex offsets; control flow and all operations match:
   `DecodeDamageState`, `total > trg` segment loop and `m_0C - total + trg`
   index calculation, `FindFreeStain`, 3 `CopyVertex` calls, two random
   duration/elapsed formula and inverse, Gram-Schmidt/progress formulas,
   `MoveByNormal`, state write and counter increments. No missing call,
   branch or field.
8. **`DAMAGE::MoveByNormal` 24.91.** Reference main body is 333 B and contains
   ~55 extra instructions that copy the 3-float local vectors A, B and N
   through multiple stack temporaries (`mov esi,[ebp-..]; mov [ebp-..],esi`
   chains: A copied to three slots, B to three, cross product to two, plus
   pointer-slot spills). Those are value-copy temporaries of the original
   vector expression/inlined helper form, with no arithmetic effect. Our
   clean scalar/array version performs the identical A/B subtraction, cross
   product, sqrt/normalize and `1e-4` scale, then the unrolled 3-vertex
   additions; all constants, fields and operations are present. Reproducing
   the redundant copies would require dummy locals, which the style rules
   forbid; remaining differences are register/scheduling/stack-slot coloring.
9. **`DAMAGE_BASE`/Entity stubs, `Init`, slot3 Execute, `CodeDamageState`,
   `DecodeDamageState`, `CopyVertex`, `_srand` and vtables**: all exact
   (100.00%). Note `CreateEntity` is rounded `100.00%*` in the console while
   the JSON raw value is 0.9722 (one instruction scheduling pair).

### Diagnostics outside acceptance

- `.text` is `0x6e3a` vs ref `0x6f0a` (-`0xd0`); the difference is the
  redundant `MoveByNormal` copy block, the `ProcessMessage` cursor spills and
  the remaining frame/stack-slot differences.
- `.rdata` accepted size equals ref (`0x11bf`) and module strings/constants/
  vtable layout matches at the same addresses; only code-pointer values in the
  vtables differ because our functions are at slightly different addresses.
- `.data` virtual size equals ref (`0xda0`); module `hole.tf` bytes match,
  `g_log` address is `0x10` below ref due to CRT/BSS closure.
- `.reloc` `0x8b4` vs `0x8bc`.
- Rich table is `COMPILER-MATCH` (7/7 entries identical).

## Audit

`blindspots --module DAMAGE`: 186 reference procedures, 34 annotated at start,
0 interior-only, 0 documented-unannotated, 152 blind (all CRT/library at/after
`0x10002ea0`), `gap-unexplained: 1` (**0 with non-padding bytes**),
outside-IDA 1 (**0 strong**), Ghidra 178 procedures / 153 same-start / 33
IDA-only / 0 Ghidra-only. `structure_audit --module DAMAGE`: module range
`0x10001000..0x10002ea0` contains **0** span classes; `structure_only_strong`
empty; one weak structure-only start at `0x10007738` (CRT, outside module
range). All structural spans are padding/data/unclassified/code in CRT/library
code or EH metadata above the module range. `annotations_lint.py` clean;
`ref_inventory --check-catalogue` reports the 25 module bodies all marked and
no missing body; review list is exactly the 9 library markers above.

## Review questions for the lead

- ProcessMessage and MoveByNormal are the two rows where the residue is a
  source-representation difference (typed struct vs original raw byte cursor;
  clean vector math vs original redundant value copies) rather than pure
  register/slot allocation. Both follow the style rules (no raw pointer
  arithmetic, no dummy variables). If exact byte/assembly closure is desired
  later, those two functions need an accepted exception to the style rules.
- The 15 float constants in `.rdata` are emitted as literal-pool constants
  and left unannotated as `GLOBAL` to keep the codegen matching; `datacmp`
  therefore reports 14 named variables, all 0 issues, while accepted `.rdata`
  bytes for those constants match the reference exactly. Flag if the lead
  prefers them annotated as named globals instead (that would change the
  table count to 29 but lower codegen matching due VC6 x87 operand ordering).
- `g_log` is at `0x1000a810` vs reference `0x1000a820` (`0x10` CRT/BSS
  placement); it matches by name/bytes. No `plan.md` or `docs/INDEX.md` edits
  were made in this session.
