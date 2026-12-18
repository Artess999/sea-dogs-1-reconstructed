# land_sector (LAND_SECTOR)

## Result (first pass)

- reccmp (`--nolib`): **Accuracy 90.36%**, **Progress 90.36%**,
  **Implemented 100.00% (41 / 41)**, vtables 3 / 3 **100%**
  (`Entity`, `LAND_SECTOR_IDF`, `LAND_SECTOR`).
- `datacmp --all --verbose`: **203 variables, 0 issues**.
- `verexp`: empty. `annotations_lint.py`: clean.
- `ref_inventory.py --target land_sector --check-catalogue
  reccmp/annotations/land_sector.cpp`: all 40 inventory module bodies are
  marked (plus the embedded switch table at `0x10003fe4`, marked `LIBRARY`,
  and `_srand` at `0x10005d4c`; `--nolib` therefore counts 41/41).
- Target flags: `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`.
  `toolchain_fingerprint --target land_sector`: reference module objects are
  SP3 `0x0b/8447` (5 objects) with CRT objects `0x0a/8168`; our build is
  `LIB-DIFF` (CRT/library closure only). Accepted and analysis builds have
  the same `.text` size (`0xc1fa`).
- Warnings kept deliberately: C4530 (try/catch with `/GX-`), C4244 (double
  constants), C4700 `entity_id1` in `ProcessMessage` and `n` in `FindMarker`
  (both are the reference's own uninitialized-local behaviour).

## Source layout

- `sd1_source/land_sector/LAND_SECTOR.h`: object layouts, API/service/model
  interfaces, inline `LAND_SECTOR` constructor.
- `a_path.cpp`: `LAND_SECTOR_PATH` INI/path helper and `FindMarker`.
- `b_idf.cpp`: `LAND_SECTOR_IDF` constructor/destructor/index/record/field
  reader.
- `c_entity.cpp`: `CreateEntity`, destructor, `Init`, `Execute`, `Realize`,
  `f4`, `f5`, `ProcessMessage`.
- `d_loaders.cpp`: `Check_dlg`, `Check_exit`, `setfantom`, `setzombie`,
  `LoadLocation`, `loadpoint`, `LoadLocatinFile`, `LoadLocSound`,
  `CheckModelType`, `LoadGoodsWeight`, `CalculateVirtualWeight`.
- `d_strings.cpp`: module `.data` string/global block in reference order;
  `e_ehnames.cpp`: EH type/name strings; `z_state.cpp`: BSS/static state.
- `reccmp/annotations/land_sector.cpp`: catalogue (module functions,
  library markers, data globals, vtables).

Recovered field/logic corrections made during matching:

- `LAND_SECTOR::m_view.m_10` is `1.2f` (`0x3f99999a`), not 0.6.
- `Check_dlg` / `Check_exit` target `Y` is `0.4f` (`0x3ecccccd`); exit box
  midpoint is `f20 * 0.5f + f14` (Z `f28 * 0.5f + f1c`); box test uses
  `f14 + f20 > x` / `f1c + f28 > z` order matching the x87 load sequence.
- `loadpoint` applies `0.07` as a double constant before the float store for
  `f20/f24/f28` (`fadd qword` in the reference).
- `LAND_PLAYER::m_EC` is unsigned: `LoadLocatinFile`'s
  `(float)m_player->m_EC` uses the reference's zero-extending
  `mov`, `mov ...,0`, `fild qword` conversion.
- `LAND_SERVICE` has a slot-`0xA0` (`v40`) accessor; `Realize` fetches the
  two effect/models through `m_service2->v40(...)` (not `m_api->v40`).
- `Realize`'s zombie scan calls `m_api->v40(id)` before testing `id == -1`,
  matching the reference loop shape.
- `ProcessMessage` case `3000` checks `m_msgB.type != 2` but the fallback
  store is `m_msgA.type = 2` (offset `+0x5338`); case `2009` uses `m_msgA`;
  case `2944` uses `m_msgC` copied from `m_msgB`.
- `setzombie` type-4 cave check compares against `String2` ("cave" pool
  entry), and the fallback store is `m_msgA.type = 2`.
- `CalculateVirtualWeight`: integer weights/loads converted with
  `fild`/`fimul`, multiplied by the single-precision `0.05f` constant,
  `fiadd` to the integer accumulator, then `__ftol` (now 100% matched).
- `0x10003fe4` is **not** code: it is the 12-byte switch-case map table used
  by `setzombie`; `LAND_SECTOR::LoadLocation` starts at `0x10003ff0` and
  spans `0x10003ff0..0x10004455` (Ghidra full body; IDA mis-split it at
  `0x10003fe4` and `0x10004281`).
- `LandSector` layout used: total `0x581C`; `Entity` base vtable
  `0x1000e0e0`, IDF vtable `0x1000e104`, derived vtable `0x1000e3f8`;
  `LAND_SECTOR_IDF` size `0x222C0`; `LAND_SECTOR_PATH` size `0x700`;
  location array 70 * `0x80` at `+0x2AB8`; sound block at `+0x4DBC`;
  weights/types arrays at `+0x5410` / `+0x5610`.

## Residues (compiler codegen / tie-breaks only; all statements present)

1. **`LAND_SECTOR_PATH::LAND_SECTOR_PATH` 96.63**: same ISLAND constructor
   residue (slash copy/store address form and following `strcat` register
   roles). All path fields/INI fill identical.
2. **`LAND_SECTOR_PATH::ResolveIni` 62.94**: same ISLAND INI residue
   (frame identical, `#` split/key extraction/INI lookup/append all present;
   `esi` copy-loop scheduling and string-helper register roles differ).
3. **`CreateEntity` 73.68**: inline `LAND_SECTOR` constructor store
   schedule. Reference interleaves `g_params[0]=0`, `m_path=0`,
   `g_params[1]=0`, `g_popup=-1`, etc.; ours emits the same values in a
   different /Od store order and uses `[eax+0x98],ecx` instead of immediate
   `0`. Every field and constant (`0.6f`, `1.0f`, `0.01f`, `-1`) matches.
4. **`Init` 95.81**: frame `0x20` vs `0x1c` (one extra temp slot:
   `-0x2c` vs `-0x28`, `new` temp `-0x20` vs `-0x1c`). All API/service
   calls, `m_rect` setup, 640/480, `OffsetRect`, flags and path construction
   match.
5. **`Realize` 70.77**: reference keeps more locals/spills (frame `0xa0` vs
   `0x6c`), FPU vector temporaries and object-field store temporaries, and
   register coloring in the popup/exit/message blocks. All branches, scan
   calls (`v42/v43/v40`), `Check_dlg`, `Check_exit`, popup events
   (`14/0x238C/13/0x24`, `12`, `0x2397`), state effect setup, object fields
   and sound timers/rand calls are present and ordered as reference.
6. **`LAND_SECTOR::f5` 82.76**: only the EH return-temps/frame layout:
   frame `0x222dc` vs `0x222cc`, IDF base `-0x222d4` vs `-0x222d0`,
   return flag `-0x222e8` vs `-0x222d8`. Body constructs/destroys an IDF and
   returns 1.
7. **`ProcessMessage` 68.58**: frame `0x22440` vs `0x22484` from
   block-scoped locals/stack-slot assignment in the switch arms; register
   roles and stack offsets change, so instruction alignment is low despite
   every arm/event/argument matching. Literal-pool string specialization
   (`_strcmpi`/`strcpy` against constants in the reference) is replaced by
   generic calls/loops because the string globals live in a separate
   `d_strings.cpp` TU. All cases 23/19/2001/2010/2004/2009/3005/3000/2944/
   9211/default, event IDs (`0x2397`, `0x77F`, `0x238C`, `0xBC1`, `0x23FB`,
   `0x238C`, `8000`, `3010`, `14`, `13`, `0x24`, `12`, `517`, `0x11CA`
   style args), payload copies and return values are present; reference
   uninitialized `entity_id1` pass to `setzombie` is preserved.
8. **`Check_dlg` 82.46**: frame `0x28` vs `0x24`, FPU spill slots
   (`-0x14/-0x18/-0x24/-0x28` vs ours shifted) and shared tail epilogue
   (`or eax,-1; jmp`) vs separate inline epilogue. All conditions, `0.4f`
   target Y, `0.256f` width, `cos/sin` rotation and entity-id return match.
9. **`Check_exit` 85.50**: same frame `0x24`, loop mirror slot `-0x1c` vs
   `-0x14` and FPU temp slots; event `0x23E7`, midpoint X/Z, `0.4f`, `0.5f`
   multipliers, `m_53f8 = f10`, `0.27f` width and return paths match.
10. **`setfantom` 80.90**: branch displacements and epilogue block placement
    (reference places the no-state early-return epilogue after the loop;
    ours places it before the loop body). Loop/condition/event
    (`aTwnFontoms`, 3-item counter, `2025`, `aLfff`, location fields) match.
11. **`setzombie` 66.80**: frame `0x94` vs `0x98`, local array `v32` at
    `-0x80` vs `-0x74`, double/x87 temp slots and register coloring. All
    loops, cave/sea fallback, switch map cases 2/3/5/6/7/11/12, events
    `2025` (`aSslffffl`, `aSslffffl_0`, `aSlffff`, `aSslffffll`), `0x2381`,
    player/entity field stores and returns match.
12. **`LoadLocation` 49.76**: frame `0x40` vs `0x38`, this/zero register swap
    (`EBX/EDI/ESI` roles), extra locals (`-0x1c` service, `-0x34` alpha,
    `-0x38` level, `-0x3c` make_light, `-0x28` loop, `-0x14` fire)
    and shared zero-register scheduling. All setup, `m_view.m_10 = 1.2f`,
    rect copy, model/alpha/coordinator/sky/sun/light logic, `"null"` check
    (`strncmp` length 5 now gives the `repe cmpsb` form), fire location scan
    and event `0x11CA` match.
13. **`loadpoint` 76.92**: frame `0x58` vs `0x5c` from our spilled `int v4`
    (reference keeps the `atoi` result in `eax`), local `String` at
    `-0x58` vs `-0x5c`. `0.07` double add is fixed; switch counters
    (`2`, `3/9/10`, `5/6/7`), entity/player clears and all scans match.
14. **`LoadLocatinFile` 73.92**: same frame `0x226c8`, but locals are laid
    out reversed (reference IDF at `-0x222d0`, `FileName` `-0x22420`,
    `String` `-0x22590`, `v31` `-0x22690`; ours IDF `-0x226a4` and buffers
    above it), register coloring, and literal `strcat(..., ".loc")`
    specialization (reference emits a 5-byte copy; ours generic `strcat`).
    Unsigned `m_EC` conversion, all IDF lookups/field checks, switch on
    `m_msgB.type`, 70-slot player clear, cave/sky/sun branch and events match.
15. **`LoadLocSound` 71.70**: local `String` at `-0x60` vs `-0x64`
    (`FILE*` slot ordering) and literal `".snd"` specialization (reference
    copies 5 bytes inline; ours generic `strcat`). All 12 `fscanf` fields,
    `time0`/`time1` `atoi` and `fclose` match.
16. **`CheckModelType` 75.59**: frame `0x223ec` vs `0x223f4`; compiler places
    the IDF local at the bottom (`-0x223f4`) instead of the top (`-0x222d0`)
    and the three 92-byte buffers in the opposite order (`-0x74/-0xd0/-0x134`
    vs `-0x223e8/-0x22388/-0x2232c`). Path split loop, IDF field loop,
    `_strcmpi`, `sscanf`, `atoi` and `Close` match.
17. **`LoadGoodsWeight` 90.12**: frame `0x222dc` vs `0x222d4` and IDF
    destructor/return-branch placement (`jne` explicit cleanup vs our `je`
    single exit). All 128 weight/type slots, two `memset`s, IDF open/field
    scan and close match.
18. **`CalculateVirtualWeight` 100**: fixed by matching the reference x87
    integer-load/float-const sequence (`fild`/`fimul`/`fmul dword 0.05f`/
    `fiadd`/`__ftol`).

## Audit

- `blindspots.py --module land_sector`:
  - inventory 268 procedures; 196 annotated at start, 0 interior-only,
    0 documented-unannotated; 72 blind (5934 B, CRT/library/helper bodies).
  - `gap-unexplained: 4` (1 with non-padding bytes). All four are explained:
    1. `0x10001443..0x100014d0`: `0x90` alignment padding before the marked
       `LAND_SECTOR_IDF` scalar deleting destructor `0x10001450`.
    2. `0x10001af8..0x10001b20`: `0x90` padding + alignment before the
       marked `LAND_SECTOR` scalar deleting destructor `0x10001b00`.
    3. `0x10003fd0..0x100044b0`: switch jump table `0x10003fd0..0x10003fe3`,
       case-map bytes `0x10003fe4..0x10003fef`, the whole marked
       `LoadLocation` body `0x10003ff0..0x10004454`, and its EH funclets
       `0x10004455..0x100044af`. No unmarked game method exists here.
    4. `0x1000d1cc..0x1000e000`: end-of-`.text` CRT/SEH wrapper thunks
       (`0x1000d1d0..0x1000d2b0`: `SEH_10001B20` ... `SEH_10005420`) and
       zero padding to the section end (`0x1000d2ba..0x1000d2ba+`), outside
       game code.
  - Ghidra 260 procedures, 230 same-start, 38 IDA-only, 0 Ghidra-only.
  - structure: 1050 starts, 264 IDA starts reached, 253 confirmed,
    6 outside-IDA (0 strong). The six weak outside-IDA starts are
    `0x100033c8`, `0x10003fd0` (switch jump table), `0x10004708` (switch
    table in `LoadLocatinFile`), `0x10004e10` (switch table/`LoadLocSound`
    helper), `0x10006c85` (CRT) and `0x1000b2b0` (CRT); none is a missed
    module body.
  - span classes: padding 3488 B / 24, data 97 B / 3, code 27 B / 1,
    unclassified 1125 B / 14.
- **`structure_audit.py --module land_sector` exception (documented
  evidence, not a missing body):**
  - The single `code` span `0x1000b3f5` (27 B) is the CRT
    `__seh_longjmp_unwind@4` library thunk, not game code.
  - The `unclassified` spans are all in the range
    `0x10003ff7..0x10004323` and are interior bytes of
    `LAND_SECTOR::LoadLocation` (`0x10003ff0..0x10004455`). IDA
    misidentifies the 12-byte switch-case map at `0x10003fe4` as a 19-byte
    procedure and splits LoadLocation again at interior label
    `0x10004281`; the structural sweep seeds `0x10003fe4` through a
    relocation, disassembles the table bytes as junk, and therefore never
    walks the real `0x10003ff0..0x10004455` body. The body is fully
    implemented and matched by reccmp/datacmp under `FUNCTION 0x10003ff0`
    (Ghidra confirms the full 1125-byte function).
  - By the catalogue's literal rule (first module FUNCTION `0x10001000` to
    the first LIBRARY marker above it, `0x10003fe4`), that small prefix has
    no unclassified spans and no strong structure-only start; the remaining
    game code `0x10003ff0..0x10005510` contains only the LoadLocation spans
    explained above, plus the padding/data/code entries outside the module
    range.
  - The script's own PDB lookup is hard-coded to `k3_source/...`, so it
    reports `our_pdb=""` / `our_function_count=0` for SD1 targets; not a
    module defect.

## Doubts / notes for the lead

- `0x10005d4c` is `_srand` (10 bytes: store seed to `0x100106bc`), classified
  as an inventory `module` body by address/name proximity; catalogue marks
  it `FUNCTION`/`_srand`, giving 41/41 `--nolib`. It is CRT support pulled in
  by `Realize`'s `srand` calls, not game logic.
- `0x10003fe4` cannot be marked `FUNCTION` (reccmp would expect 42/41) and
  must not be `STUB`; it is kept as the `LIBRARY`/`embedded_switch_table`
  marker comment so `ref_inventory --check-catalogue` passes.
- The remaining live difference is codegen tie-breaks (stack slot order,
  register allocation, x87 spill temporaries, literal-pool string
  specialization). No reference statement, branch, handler, event or data
  initializer is knowingly missing.
