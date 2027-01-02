# zombi - reconstruction record

Status: **IN PROGRESS** (2026-12-18). First pass done: **42 / 42** module
bodies implemented and matched (`Implemented == function_count`), `datacmp`
**2 variables / 0 issues**, `verexp` empty, all **5 vtables 100%**, and the PE
missed-method audit is clean in the module code range. **37 / 42** function rows
are raw exact (100.00%) including all Entity/base/IDF/ctor/dtor/export bodies;
5 rows remain compiler codegen/layout residues (source-shape/FPU/register and
stack-slot tie-breaks, listed below). All reference calls, switch arms, fields,
strings, event formats and data bytes are present. Overall reccmp accuracy is
now **99.06%**.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.06%**, Progress **99.06%**, Implemented **100.00% (42 / 42)** |
| exact rows | **37 / 42** raw 100%; **5 / 5** vtables at 100.00%; 5 open rows listed below |
| `reccmp-datacmp --all --verbose` | **2 variables, 0 issues**: `g_months[12]` (`0x1000d030`), `g_deadOne` (`0x1000d0cc`); 108 `STRING` markers cover the module literal block |
| `reccmp-verexp` | empty (exit 0) |
| `reccmp-vtable` | **5 tables, 100%**: `GAME_ENTITY` `0x1000c0c0`, `Entity` `0x1000c0ec`, `IDF` `0x1000c110`, `ZOMBI` `0x1000c120`, `ZOMBI_CORE` `0x1000c14c` |
| `.text` | ref virtual **`0xaadc`**, accepted/analysis **`0xaa48`**; analysis parity `.text 0xaa48` on both sides |
| `.rdata` | ref **`0xb0e`**, accepted **`0xb0e`** (analysis **`0xb1e`** with debug directory); module vtables at the reference addresses/order and 100% by symbol; the compiler literal constant pool at `0x1000c178..0x1000c240` differs in emission order/placement (see Residues / open review items) |
| `.data` | ref **`0x25b8`**, accepted/analysis **`0x2598`**; module initialized block **`0x1000d030..0x1000d477` (`0x448` bytes) preserves the reference layout**, including month pointer table/names, dead `int = 1` at `0x1000d0cc`, all 108 `STRING`-annotated literals in reference order and the 12 `"%s"` fscanf literals; remaining `0x20` delta is CRT closure |
| `.reloc` | ref **`0xac6`**, accepted/analysis **`0xa62`** |
| toolchain | VS6 **SP3** (`C2` 12.00.**8447**, `CL` 12.00.8168, `C1`/`C1XX` 12.00.8472, `LINK` 6.00.8447) + RTM `VC98\LIB`, `/ML`; 4 module objects `0x0b/8447` match ref; RTM CRT `0xa1fe8` 8168; Rich **LIB-DIFF** (ref 8 entries / ours 7; ref-only `0x0c1c7b` product 12 build 7291 x1; count diffs `0x10000` 49/48, `0xa1fe8` 77/74; module objects 4/4 match) |
| target row | `tools/recon/targets.json`: `cflags` `["/Od","/Og","/Oi","/Ot","/Oy","/Ob1","/Gs","/Gy","/Ow"]`; `/Ob2` was tested and rejected: it inlined `IDF::ReadHeader`, `ZOMBI::IsFacing` and `ZOMBI::~ZOMBI` and dropped the corresponding rows/vtable slots (Implemented < 42/42); `/Ob1` keeps all 42 bodies and matches the reference dtor/ReadHeader/IsFacing boundaries |
| source layout | four TUs matching the four module objects: `a_base.cpp` (month `.data` globals + `g_deadOne`, `GAME_ENTITY`), `b_idf.cpp` (`IDF`, `CalcDistance` `__stdcall`, `CreateEntity`), `c_logic.cpp` (`ZOMBI` ctor/dtor, `Init`, `ProcessMessage` overloads, `f2`), `d_ai.cpp` (`Execute`, `CheckPathPoint`, `ScanZombies`, `ScanMen`, `IsFacing`, `AvoidCollisions`, `SelectPathPoint`, `UpdateAI`, `Realize`, `SetRingActions`, `AddTrajectoryPoint`, `LoadActions`, `LoadSounds`) |
| analysis parity | `.text 0xaa48 bytes on both sides` (`python tools\reccmp\build_debug_vc6.py --target zombi`) |
| structure audit | module range `0x10001000..0x10004fc0`: **no `code`/`unclassified`/`strong` spans**; `structure_only_strong: []`; `structure_only_outside` has only 3 weak starts: `0x10003e10` (Execute switch-table base), `0x10006b01` and `0x10009558` (CRT); every span in the module range is absent/padding/data; all 35 unexplained spans are CRT at `>= 0x10008947` |
| `blindspots` | 204 inventory procedures: 203 annotated at start, 1 documented-unannotated (`0x10003e1c`, the Execute case-index data table documented in the catalogue header); **blind: 0**, `gap-unexplained: 2 (0 with non-padding bytes)` (CRT padding), Ghidra 180 / 176 same-start / 28 IDA-only / 0 Ghidra-only; 3 outside-IDA starts, **0 strong** |
| annotations lint | `annotations_lint.py reccmp\annotations\zombi.cpp --strict` clean (exit 0) |

## Inventory and catalogue

`python tools\recon\ref_inventory.py --target zombi`: **207 bodies, 18 module,
181 library, 8 unknown**; export `0x10001660` is
`?CreateEntity@@YAPAVEntity@@PAD@Z`.

The inventory's reachability walk undercounts this module because IDA's vtable
detector started the ZOMBI table at `0x1000c124` (skipping the slot-0 scalar
deleting destructor at `0x1000c120`), and because IDA named the slot-5 stub at
`0x10002130` `_DllMain@12_0` (CRT signature collision), which cascaded the
library/unknown sweep over the remaining AI bodies. The true module code range
is `0x10001000..0x10004fbf` and contains **42** bodies:

- the 18 inventory `module` rows (`0x10001000..0x10001660`);
- the 8 inventory `unknown` rows: `0x10001270` IDF Close, `0x100015c0`
  FindField, `0x10001630` `CalcDistance` (`__stdcall`), `0x10001680` ZOMBI
  dtor, `0x100016a0` scalar dtor, `0x100016c0` ZOMBI ctor, `0x100016f0` Init,
  `0x10001930` ProcessMessage;
- the 15 module bodies the inventory sweep put in `library`:
  `0x10002130` ProcessMessage(3) stub, `0x10002140`, `0x100022e0`, `0x10002480`, `0x10002620`,
  `0x100026b0`, `0x10002e60`, `0x10002fa0`, `0x100032e0`, `0x10003e80`,
  `0x10003f10`, `0x100042f0`, `0x10004300`, `0x10004df0`, `0x10004e40`;
- the extra split body `0x100011d0` `IDF::Open` (IDA merged it with the
  tail-jump destructor `0x100011c0`).

`0x10003e1c` is the 91-byte case-index data table following the Execute jump
table; it is not a body and is documented in the catalogue header (not marked).
The catalogue has **42 FUNCTION**, **166 LIBRARY**, **2 GLOBAL**, **108 STRING**
and **5 VTABLE** markers. `ref_inventory --check-catalogue` reports module
bodies 18, marked 208, no missing module body; the review list is the expected
unknown/overlapping IDA rows and the 15 misclassified library rows. Two library
markers use the real PDB names `_fopen` (`0x1000522f`), `_fscanf`
(`0x100051f9`), `_srand` (`0x10005147`) and `__fsopen` (`0x1000520f`) where
IDA left `sub_` names, so call operands align.

### Function map

| ref address | body | catalogue symbol / row name | row |
|---|---|---:|
| 0x10001000 | `GAME_ENTITY` ctor | `??0GAME_ENTITY@@QAE@XZ` (`GAME_ENTITY::GAME_ENTITY`) | 100 |
| 0x10001050 | Entity `Init` (`mov eax,1; ret 4`) | `?Init@Entity@@UAEHPAX@Z` (`Entity::Init`) | 100 |
| 0x10001060 | folded Entity `ProcessMessage(LPBYTE)` | `?ProcessMessage@Entity@@UAEJPAE@Z` (`Entity::ProcessMessage(unsigned char *)`) | 100 |
| 0x10001070 | folded Entity `ret 8` zero | `?Realize@Entity@@UAEJKJ@Z` (`Entity::Realize`) | 100 |
| 0x10001080 | folded Entity `ret 0Ch` zero | `?ProcessMessage@Entity@@UAEJKKK@Z` (`Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)`) | 100 |
| 0x10001090 | shared Entity scalar deleting destructor | `??_EGAME_ENTITY@@UAEPAXI@Z` (`Entity::\`scalar deleting destructor'`) | 100 |
| 0x100010b0 | base `Init`: `m_flags=0x10; ret 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` (`GAME_ENTITY::Init`) | 100 |
| 0x100010c0 | base `ProcessMessage(LPBYTE)` | `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z` (`GAME_ENTITY::ProcessMessage`) | 100 |
| 0x100010d0 | base `SetAllValues` six dwords into `m_value` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` (`GAME_ENTITY::SetAllValues`) | 100 |
| 0x10001120 | base `SetValue` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` (`GAME_ENTITY::SetValue`) | 100 |
| 0x10001140 | base `Realize` (`mov eax,1; ret 8`) | `?Realize@GAME_ENTITY@@UAEJKJ@Z` (`GAME_ENTITY::Realize`) | 100 |
| 0x10001150 | `IDF` ctor | `??0IDF@@QAE@XZ` | 100 |
| 0x100011a0 | `IDF` scalar deleting destructor | `??_GIDF@@UAEPAXI@Z` | 100 |
| 0x100011c0 | `IDF::~IDF` | `??1IDF@@UAE@XZ` | 100 |
| 0x100011d0 | `IDF::Open` | `?Open@IDF@@UAEHPBD@Z` | 100 |
| 0x10001270 | `IDF::Close` | `?Close@IDF@@QAEXXZ` | 100 |
| 0x100012d0 | `IDF::LoadIndex` | `?LoadIndex@IDF@@QAEHXZ` | 100 |
| 0x100013a0 | `IDF::ReadHeader` | `?ReadHeader@IDF@@QAEHXZ` | 100 |
| 0x100013e0 | `IDF::LoadRecord` | `?LoadRecord@IDF@@QAEHH@Z` | 100 |
| 0x100015c0 | `IDF::FindField` | `?FindField@IDF@@QAEPBDHPBD@Z` | 100 |
| 0x10001630 | `CalcDistance` (`__stdcall` 4 floats) | `?CalcDistance@@YGMMMMM@Z` | 100 |
| 0x10001660 | export `CreateEntity` (`new ZOMBI`, `0x23d14`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001680 | `ZOMBI::~ZOMBI` | `??1ZOMBI@@UAE@XZ` | 100 |
| 0x100016a0 | `ZOMBI` scalar deleting destructor | `??_GZOMBI@@UAEPAXI@Z` | 100 |
| 0x100016c0 | `ZOMBI::ZOMBI` | `??0ZOMBI@@QAE@XZ` | 100 |
| 0x100016f0 | `ZOMBI::Init` | `?Init@ZOMBI@@UAEHPAX@Z` | 97.71 |
| 0x10001930 | `ZOMBI::ProcessMessage(unsigned char *)` | `?ProcessMessage@ZOMBI@@UAEJPAE@Z` | 98.49 |
| 0x10002130 | `ZOMBI::ProcessMessage(dword, dword, dword)` (`mov eax,1; ret 0xC`) | `?ProcessMessage@ZOMBI@@UAEJKKK@Z` | 100 |
| 0x10002140 | `CheckPathPoint` | `?CheckPathPoint@ZOMBI@@QAEHXZ` | 100 |
| 0x100022e0 | `ScanZombies` | `?ScanZombies@ZOMBI@@QAEHXZ` | 100 |
| 0x10002480 | `ScanMen` | `?ScanMen@ZOMBI@@QAEHXZ` | 100 |
| 0x10002620 | `IsFacing` | `?IsFacing@ZOMBI@@QAEHH@Z` | 100 |
| 0x100026b0 | `AvoidCollisions` | `?AvoidCollisions@ZOMBI@@QAEHXZ` | 67.27 |
| 0x10002e60 | `SelectPathPoint` | `?SelectPathPoint@ZOMBI@@QAEHXZ` | 100 |
| 0x10002fa0 | `UpdateAI` | `?UpdateAI@ZOMBI@@QAEXK@Z` | 100 |
| 0x100032e0 | `Execute` (slot 3, per-frame update) | `?Execute@ZOMBI@@UAEJK@Z` | 98.93 |
| 0x10003e80 | `SetRingActions` | `?SetRingActions@ZOMBI@@QAEXHHHH@Z` | 100 |
| 0x10003f10 | `Realize` (slot 4, render/collision hook) | `?Realize@ZOMBI@@UAEJKJ@Z` | 100 |
| 0x100042f0 | `f2` (slot 2, `ret 1; ret 4` stub) | `?f2@ZOMBI@@UAEKK@Z` | 100 |
| 0x10004300 | `LoadActions` | `?LoadActions@ZOMBI@@QAEXPBD@Z` | 98.16 |
| 0x10004df0 | `AddTrajectoryPoint` | `?AddTrajectoryPoint@ZOMBI@@QAEXMM@Z` | 100 |
| 0x10004e40 | `LoadSounds` | `?LoadSounds@ZOMBI@@QAEXPBD@Z` | 100 |

## Object and layout notes

- `GAME_ENTITY : Entity` (size `0x158`): `m_id +4`, `m_08 +8`, `m_flags +C`,
  `m_handle +10`, `m_14/+18`, `m_40 +40`, `m_7C +7C`, `m_matrix[16] +84`,
  `unk_104[3] +104`, `m_value[6] +140..157`.
- `ZOMBI_CORE : GAME_ENTITY` adds cached model fields `m_158 +158`, `m_15C`,
  `m_160`, `m_164`, `unk_168`.
- `IDF` is identical in layout to the shared filename-record class (ctor
  `+1094/+1098/+109C/+221A0/+221A4/+222B0/+222B4`, 32 x 132-byte fields at
  `+14`, cache ids/blocks, `MAX_PATH` filename at `+221AC`, handle at `+221A0`).
- `ZOMBI : ZOMBI_CORE`, total size **`0x23D14`** (`new` size in `CreateEntity`),
  embeds `IDF` at `+16C` (`0x222C0` bytes); `m_api +22450`,
  `m_meshService +22454`, `m_modelId +2245C`, `m_22460 +22460`, `m_actionEnd
  +22468`, `m_frame +22474`, `m_model +2247C`, `m_sab1[2] +22494`, `m_sab2[2]
  +2249C`, counts `+224A4/+224A8`, `m_soundService +224AC`, 39 action records
  (40-byte stride: name[24], start +18, end +1C, speed +24) at `+224C8`,
  ring[17] `+22C98`, `m_currentIndex +22CDC`, direction factor `m_22D4C
  +22D4C`, control flags `+22D6C..+22D74`, screen output `+22D8C`, name buffer
  `+22E60[0x3C]`, two 100 x 12-byte point arrays at `+22E9C/+2334C`, counts
  `+237FC/+23800`, AI state `+23804..+23824`, path `+23828[0x3C]`, AI flags
  `+23864/+23868/+2386C`, NPC type `+23878`, nearby id `+2387C`, sound buffers
  `+23898/+238E8` and `m_sndNames[12][0x50]` at `+23938`, timers `+23CF8`,
  `+23CFC`, `+23D00`, `+23D04`, `+23D08`, direction `+23D0C/+23D10`.
- `ZOMBI::m_model` is the shared `GAME_ENTITY *` view: `m_id +4`, `m_flags +C`,
  `m_handle +10`, `m_matrix.m30..m32 +B4` (spawn/landing anchor),
  `m_boundsA/m_boundsB/unk_128 +110/+11C/+128`, `m_radius +134`, `m_pos
  +140/+144/+148`, `m_dir.y +150`; the `v75` view is the canonical
  `ENGINE_CAMERA_RECORD` with position `m_vecA` (`x/y/z +18/+1C/+20`) and angle
  `m_vecB.y` (`+28`); `LAND_SECTOR::m_primaryModelId` (`+0x5228`) is a dword trace id.
- `ZOMBI::ScanZombies` / `ScanMen` close at 100% when the forward distance
  temporary is materialized in memory through a `const float &` binding and
  `lateralOffset` stays in x87; this reproduces the reference `fstp`/`fld`
  order and both `fabs(lateralOffset) < 0.25` branch blocks exactly.
- `ZOMBI::Realize` uses `CVECTOR` locals for the point vectors and constructs
  `basePoint` through `CVECTOR(m_model->m_matrix.m30, const, m_model->m_matrix.m32)`, which
  gives the reference `fld`/`fstp` staging slots and frame order. The nested
  `GetCamera(GetCameraSlotByIndex(viewIndex))` call caches the VAPI vtable in
  `edi`; `FindEntityByName` and `GetEntity` remain separate statements. The
  timer branch uses `m_collisionTimer -= delta` so the store precedes the
  sign test exactly as in the reference.

## Residues (compiler codegen/layout, all statements present)

Every reference call target, field offset, branch, switch arm and literal is
present in each residual row; the remaining differences are VC6 scheduling,
register allocation, FPU stack order and stack-slot/declaration-layout
tie-breaks under `/Od /Og /O1-style /Ob1`:

1. **`ZOMBI::Init` 97.71**: same initialization list and identical field
   values. The reference function keeps the conservative alias schedule
   (`/Ow` does not apply), so `c_logic.cpp` primes `#pragma optimize("w", off)`
   before the includes, leaves `ZOMBI::Init` under it, and restores
   `#pragma optimize("w", on)` before `ZOMBI::ProcessMessage`. That keeps the
   early `m_pointCount = 0` store (our `/Ow` build eliminated it) and matches
   the `m_frame`/`m_actionEnd`/`m_accumulatedTime` load-store order through the
   local `actionEnd`, the `m_actionRing` `rep stosd`, and the tail
   `m_23CF8` store after the return register. Three of 131 reference
   instructions remain scheduled differently: `m_flags`/`m_categoryFlags` stores are
   emitted before the `GetScreenSize` call setup in ours, while the reference
   places them between the vtable load and the call; and the loop fill-value
   `mov eax, ebp` is emitted just before `rep stosd` in ours, while the
   reference emits it right after the `m_actionEnd` store. All statements,
   calls, fields and values are present. Compiler-source recheck
   (`c2/alias/alias_collect_field_classes.c`): secondary field classes cap the
   overlap bit at `0x1f`, so this function's 67 `[esi+off]` fields saturate into
   shared bit-31 alias chains; that chain keeps the two flag stores before the
   `GetScreenSize` call setup (including its vtable load) and keeps the loop
   fill copy late. `#pragma optimize("w", on)` matches the call region
   (`load/lea/push/push/vtable/store/store/call`) but yields a 130-instruction
   body: `/Ow` DSE removes `m_pointCount = 0` and the scheduler hoists `fild`,
   `lea edi` and the fill copy ahead of the pure zero stores. Loop forms/types,
   declaration placement, comma/pointer/base-helper flag forms and `/Oa`,
   `/Os`, `/G6`, `/Ob`, `/Op` variants were measured; none reproduces all 131
   reference instructions, so the conservative build remains the best form.
2. **`ZOMBI::ProcessMessage` 98.49**: all 8 message types (3, `0x7E9`, `0xBD2`,
   `0x2381`, `0x238C`, `0x2396`, `0x2397`, `0x2398`) and every call/field/string
   present. The row matches the reference instruction-for-instruction except
   two layout details: VC6 folds the filename `++separatorIndex` into the
   `lea edi, [ecx + ebp + 0x23829]` displacement in our build, while the
   reference emits a separate `inc ecx` followed by `lea ...[0x23828]`; this
   makes our body one byte shorter, so the six forward branch displacements
   from the switch dispatch differ by one; the compiler also schedules the
   string push and `m_voiceType` store before that `lea` instead of after
   `inc ecx`. All register roles, epilogues,
   payload slots (`0x22D48` dword/float union), `GetBounds` arguments, memset
   zeroing of `unk_128`, the points loop and the `0x22E1C` temporary NUL now
   match the reference. The `.data` literal block and strings are byte-identical.
   Compiler-source check (`D:\msvc6-research\MSVC6-decomp\c2\regalloc\fold_increment_into_address.c`
   and `mark_register_pressure_splits.c`): the pass recognizes only a
   single-use address operand whose preceding tuple is `inc`/`dec`/`add`, so
   the `separatorIndex` post-increment is folded as soon as it has one
   address use; forcing a second use (guard or duplicated-arm branch) keeps
   the `inc ecx` but leaves a dead `cmp` instruction, and every alternate
   pointer/pointer-difference/copy expression is canonicalized back to the
   same `lea ...0x23829`.
3. **`ZOMBI::AvoidCollisions` 67.27**: rewritten with function-scope clean
   locals and no branch-local declarations: all probe vectors are built from
   `start[0]`/`start[2]` and `m_model->m_dir.y`, the five `v32` calls/arguments
   and signs were verified against ref (`start,p3`, `start,p4`, `p2,p1`,
   `start,p5`, `start,p6`), and the three result branches/timer logic match.
   The right-slide guard is the positive `if (rightHit <= 1.0f &&
   frontRightHit <= 1.0f)` form; this keeps `rightSideBlocked` in its
   reference stack slot and raised the row 66.73 -> 67.27 (frame `0x7c` ->
   `0x80`). Residual is stack-slot placement and x87 scheduling: ref frame
   `0xa4` has 37 referenced 4-byte slots (`0x10..0xb0`: centerPos/probes,
   targetPair, hit/flags and dedicated `xComponent`/`xVector`/`frontProbeX`/
   `leftZDirection`/`rightZDirection` homes) plus unreferenced slots at
   `0x30`/`0x3c`/`0x94`/`0x98`; ours is `0x80` because VC6 globally forwards/
   fuses the single-use temp values and colors them into dead hit/flag slots
   (`xVector` into `centerHit`, etc.), so `pack_stack_slots` stays at the
   `0x80` boundary and never runs the `>0x80` density sort. Compiler-source
   recheck (`c2/frame/pack_stack_slots.c`, `sort_stack_slots_by_density.c`,
   `c2/driver/compile_functions.c`): stack layout runs before
   `schedule_instructions`/`late_stack_temp_forwarding`, so the extra reference
   spills are upstream IR/liveness differences, not a layout-only tie-break.
   Removing `/Od` (effective `/O2`), toggling `/Oa`/`/Ow`/`/Oi`/`/Ot`/`/Os`/
   `/Ox`/`/Op`/`/Ob`/`/G5`/`/G6`, `#pragma optimize` letters
   (`a`/`w`/`s`/`i`/`t`/`g`), array declaration order, block-local/shared
   scopes, explicit float casts, `const float &` bindings, double temp types,
   and slide-statement permutations all keep the `0x80` frame (or regress the
   match); only prohibited artificial `volatile` forces the extra homes (and
   still stops at 67.86). All reference arguments/fields/branches and float
   literals are present, so this remains the largest compiler codegen residue
   in the target.
4. **`ZOMBI::Execute` 98.93**: every call, field, literal, branch and switch
   arm is present and the whole body now matches the reference instruction for
   instruction, including the tracking/point-target nested `else` chain with
   shared `m_model->m_dir.y` updates, the `fwd`/`side` `const float &fwd` spill
   order, the action-ring `!= 1` / `> 1` / `<= 3` test, and the state-cache
   tail order (`m_value[0..4]`, then `m_cachedX`/`m_cachedZ`/`m_cachedAngle`).
   Residual is a single VC6 callee-saved register-allocation tie-break in the
   prologue: the reference keeps the elapsed-time temporary in `ebp` and pushes
   `ebp` before the prologue body (popping it after the final `div`), while our
   build colours that short temporary `edi` and defers the `ebp` push to loop
   entry; all stack slots, store orders and the rest of the body match.
   Statement/declaration permutations, local hoisting/inlining, renaming,
   `const`/type/expression variants and compiler flags were tested; the
   remaining difference is register choice and push/pop placement only. The
   linked jump and case-index tables after the body belong to Execute's voice
   switch.
5. **`ZOMBI::LoadActions` 98.16**: all IDF opens/FindField lookups (same
   literal order and duplicate `"anim_file"`), `traktir_man.idf`/`null` flag,
   action-name table and 4 `sscanf` per record present. The inner candidate
   loop now matches the reference's control-flow shape (`while (1)` with
   `matched = true; break` on the name match, sentinel break, then
   `if (!matched) { ++recordIndex; continue; }`), so the whole body, call
   schedule, loop rotation and `this` reload match; only the two callee-saved
   register roles remain swapped: the allocator colours `actionIndex` in `edi`
   and `candidateName` in `ebp` instead of the reference's `ebp`/`edi`.
   `short actionIndex` flips the colour order but adds `movsx eax, bp`; 32-bit
   types, declaration/scope/name/init/update/cast/index-expression variants,
   temporary copies/aliases, and pragma/flag toggles either keep the swap or
   change the instruction stream. Functional identity is complete. The emitted
   `.data` literal block is byte-identical.
6. **Open review item - `.rdata` compiler literal pool**: compiler probes show
    the reference really uses double constants (`fmul ds:dbl_...`), not
    promoted `float` literals: VC6 emits `00 00 00 c0 cc cc d4 3f` for
    `0.325f` promoted to double, while ref has `00 00 00 cc cc cc d4 3f`
    (`0.32499999925494194`); likewise ref uses `000000989999d13f` for
    `0.2749999985098839` and `00000014ae47d93f` for `0.39499999955296516`;
    Execute's ref float constant is `0x38d1b718` (`0.00010000000474974513f`)
    rather than `0.0001f` (`0x38d1b717`). Replacing them with `0.325f`/etc
    changed the pool bytes and dropped AvoidCollisions from 60.28 to 58.87, so
    the exact double literals were retained to preserve ref bytes. Accepted
    `.rdata` virtual size is `0xb0e`, matching ref; remaining difference is
    constant emission order/placement (`1.5f` earlier at `0x1000c11c` in ref
    and pool slice `0x1000c178..0x1000c240` 200 bytes vs ours
    `0x1000c170..0x1000c240` 208 bytes with a different `1.0f`/zero order).
    This does not affect `datacmp` (symbol-based) or the 5 vtable matches (100%
    by symbol). `.data` residual `0x20` bytes is CRT closure (Rich `LIB-DIFF`:
    ref-only product 12 build 7291 math object, CRT counts 77/74 and 49/48).

## Audit evidence

- `python tools\recon\blindspots.py --module zombi`: `annotated: 203 at start`,
  `documented-unannotated: 1`, `blind: 0 procedures, 0 bytes`,
  `gap-unexplained: 2 (0 with non-padding bytes)`, Ghidra 180 / 176 same-start
  / 28 IDA-only / 0 Ghidra-only, 3 outside-IDA starts with **0 strong**.
- `python tools\recon\structure_audit.py --module zombi`: module range
  `0x10001000..0x10004fc0`; `structure_only_strong: []`; no span in the module
  range; all unexplained spans are CRT at `>= 0x10008947` (35 spans,
  `padding=1431B/23s`, `data=68B/3s`, `code=27B/1s` at CRT
  `0x1000b2b9`, `unclassified=39B/8s`). Weak outside starts `0x10003e10`
  (Execute switch table), `0x10006b01`, `0x10009558` (CRT).
- `ref_inventory.py --check-catalogue reccmp\annotations\zombi.cpp`: 207
  inventory bodies, 18 module, 181 library, 8 unknown, marked 207; no missing
  module body; review rows are the expected IDA overlaps and misclassified
  module/library rows described above.
- `annotations_lint.py reccmp\annotations\zombi.cpp --strict`: clean.
- Data: `datacmp --all --verbose` 2 variables / 0 issues; `.data` module
  block `0x1000d030..0x1000d477` byte-identical; `verexp` empty;
  `reccmp-vtable` 5/5 100%; Rich `/Ob1` module objects 4/4 match
  `0x0b/8447`, `LIB-DIFF` is the ref-only math library entry and CRT counts.

- The zombie hit/trajectory/filter point vectors use the original common
  `CVECTOR` (`COMMON_H/cvector.h`).

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **2** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 2

Changed rows: `0x10008f6e` ___crtGetStringTypeA, `0x1000aa7e` ___crtLCMapStringA.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: zombi: acc 99.06->98.67 (d=-0.39) rows=47->47 fc=42->42 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x10001930 match ZOMBI::ProcessMessage(unsigned char *):0.9849->ZOMBI::ProcessMessage(unsigned char *):0.8196

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **99.06%**, Progress **99.06%**, Implemented **42/42**; rows vs `baseline-batchG`: no score regression.
- `ZOMBI::ProcessMessage` uses the fully typed cursor API (`SetPosition`, `PeekWord`, `SkipWords`, `PeekBytes`, `SkipBytes`) and matches the reference at 0.984916. Root cause of the earlier 0.819615 drop: `message_cursor.h` was parsed while `#pragma optimize("w", off)` was active, so its inline methods inherited the w-off state; moving `#include "message_cursor.h"` after the existing `#pragma optimize("w", on)` immediately before `ProcessMessage` restores the reference codegen for the typed API while keeping all earlier w-off functions (including `Init`) at baseline.

## Array-offset cleanup H1 (2026-12-30)

- `ZOMBI::LoadActions` (A12): removed `candidateName` +40 cursor; compares
  `actionNames[actionIndex]` directly with `_strcmpi`.
- Build: zombi analysis rebuilt; reccmp --nolib all rows unchanged vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `b_idf.cpp`, `c_logic.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.
- I6 UM-02: `ZOMBI::LoadActions` (`0x10004300`, `0x10004cd3`) clears `0x15E` dwords = 0x578 = 35 of 39 `ZOMBI_ACTION` records; verified reference partial clear, preserved and recorded as original bug #55 in `docs/original-engine-bugs.md`.

## Style-rule audit (zombi)

- Tree state: branch `main`, HEAD `fa18cd7f`; unstaged batch S-2 edits (SM-03).
- Scanner: `python tools\recon\style_rules_scan.py --module zombi --include-exempt --json %TEMP%\opencode\style-audit-after-s2.json`
- Summary: before candidate=14 (r6 12, r8 2) -> after candidate=3 (r6 2, r8 1); fixed 11, retained documented exceptions 3. Final global scan candidate 468; zombi candidate 3.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5, 7 | 0 | 0 | - | - |
| 6 names | 12 | 12 | fixed 10, exceptions 2 (`f2` declaration/definition) | `ZOMBI.h:37-38` `ZOMBI_VALUE::w/f` -> `dwordValue/floatValue` (`c_logic.cpp:293-295` updated); `ZOMBI.h:218`/`b_idf.cpp:158-161` `CalcDistance` `x1/y1/x2/y2` -> `startX/startY/endX/endY`; `ZOMBI.h:67`/`d_ai.cpp:12` `f2` virtual slot exceptions 8.1/8.36 |
| 8 magic/capacity | 2 | 2 | fixed 1, exception 1 (bug #55 `0x578`) | `ZOMBI.h:32` `ZOMBI_ACTION_COUNT 39`; `:113` `m_actions[ZOMBI_ACTION_COUNT]`; `d_ai.cpp:998` `memset(m_actions,0,0x578)` preserved original bug #55 (`docs/original-engine-bugs.md`, `ref/rea/ida/zombi/asm/10004300.asm`) |

- Retained exceptions (documented in 8.36):
  - `ZOMBI.h:67`/`d_ai.cpp:12` `f2` virtual-slot PDB/catalogue/vtable identity `?f2@ZOMBI@@UAEKK@Z` (8.1/8.36).
  - `d_ai.cpp:998` `memset(m_actions, 0, 0x578)` preserved original-engine bug #55.
- Original-engine bug references: #55 (`ZOMBI::LoadActions` clears 35 of 39 records),
  #500 (IDF leaks/cache/negative index) and #501 (Init/LoadActions uninit/limits)
  preserved; GOG patches: none.
- Cross-module checks: `ZOMBI.h` included only by zombi sources; only zombi rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0xaa48` bytes on both sides.
  - reccmp --nolib: 42/42 implemented, Accuracy/Progress 99.06% (equal baseline; pre-existing Init/ProcessMessage/AvoidCollisions/Execute/LoadActions residues unchanged); canonical rows/names/matching/recomp/diffs match baseline (only pre-existing S-1 sea/WaterTrail baseline drift).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 5/5 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: pre-existing five residues unchanged; no open questions.

## Original bug fixes in touched functions (2027-01-02)

- #55/#64: `ZOMBI::LoadActions` clears `sizeof(m_actions)` and checks the `speed` field for NULL before `sscanf`; covered by `test/behavior/test_zombi_actions.cpp`. `zombi` rebuilt clean.

## Original bug fixes (2027-01-02)

- #49: Initialize m_actionNotifyTargetId in ZOMBI constructor so the action notification guard sees 0 instead of uninitialized memory.
- #87: ZOMBI `MSG_CHARACTER_CONFIGURE` clamps `m_modelFileName`/`m_soundName` to destination capacity minus one and NUL-terminates, builds `m_actionsPath`/`m_soundFileName` with bounded copies and guards the `_fk.cff` suffix check with `strlen >= 7`; tracked with #501 (module tests: `test/behavior/group4_test_zombi.cpp`).
- #90: Build sound paths with bounded _snprintf, check fopen for NULL, and read tokens with width-limited fscanf formats derived from the sound-name capacity.
- #91: Initialize m_avoidDirection to 0 in ZOMBI constructor and Init before UpdateAI branches on it.
- #92: Use m_value[1] and m_value[2] for speech Y/Z instead of duplicating m_value[0].
- #93: Guard ZOMBI START_TALK/REFRESH m_model dereferences and DRUNKARD m_target use after failed entity lookup.
- #94: Add NULL checks after GetEntity in ZOMBI alert, ScanZombies, ScanMen, IsFacing, tracking, Realize land-sector lookup, and LAND_SECTOR Execute scan loop.
- #500: Fix zombi IDF cleanup/invalid handle/bounded filename/negative record/cache m_currentRecord and FindField LoadRecord failure guard.
- #501: Initialize m_actions/avoidDirection, validate IDF fields and loop bounds in LoadActions/LoadSounds, cap sab/m_points arrays, bound paths/payload copies, and guard modulo-by-zero m_id.
- #521: Check GetEntity results before dereferencing in LAND_SECTOR Execute scan loop and ZOMBI Realize land-sector lookup.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
