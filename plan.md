# Sea Dogs 1 reconstruction plan

> **Status: ACTIVE (2026-12-12).** Goal of record. It never overrides the
> reports: the reccmp JSON in `reports/reccmp/` is always newer than any prose
> here.

## Goal and acceptance

`sd1_source` reproduces the 104 DLLs in `ref/MODULES/` and `ref/ENGINE.exe`
function by function, measured by reccmp. A target is closed when:

- `reccmp-reccmp --target <T> --nolib` reads `Accuracy 100.00%`,
  `Progress 100.00%` and `Implemented == function_count`;
- `reccmp-datacmp --target <T> --all --verbose` reports 0 issues;
- `reccmp-verexp --target <T>` is empty (DLLs; the EXE has no exports);
- `reccmp-vtable --target <T>` matches every catalogued table (documented
  exceptions only);
- every real reference function carries a `FUNCTION`/`LIBRARY`/`STUB` marker;
  an unmatched marker is debt, not a reason to hide a row;
- `reports/reccmp/<T>.json` and `.html` are current, and
  `reports/reccmp/index.html` lists the target.

A target with **no module body at all** (`PLAYER`) cannot satisfy the first
bullet: `--nolib` removes the whole reference `.text` and the report reads
`0 / 0`. It is closed by decision 10 instead, on structural evidence.

Byte identity, function order and `.rdata` layout are not goals. They remain
diagnostics (`binequiv`, `order`, `funcover`).

## Where things live

| Question | Document |
|---|---|
| Which document is authoritative? | `docs/INDEX.md` |
| What are the numbers now? | `reports/reccmp/*.json`; `python tools/recon/project_totals.py` |
| What does a tool decide? | `docs/TOOLS.md` |
| What is still unmatched? | `docs/unmarked-debt.md` |
| Why was a form chosen? | the commit; round logs live in git history |
| Design and plan | `docs/superpowers/specs/`, `docs/superpowers/plans/` |

## Work queue

**First pass: no manual routing, one checkpoint per module.** Until every target
has had its first pass, the next module is the first row of this table -
top-down, nobody picks inside a pass. The end of a pass is not a pick either:
it is a checkpoint - the work stops, the numbers are reported, and the user
says what happens next (rule 12). After the table is empty the initial coverage
is done and rule 1 takes over: the user names the module.

The table lists the modules that have **not had their first pass**.
`reports/reccmp/` only shows what has already been built, so the order comes
from the reference: **increasing module-code volume**, the smallest UI control
first and `ENGINE.exe` last, so every round starts on the cheapest remaining
target. It is generated, never hand-sorted:

```powershell
python tools\recon\ref_weight.py --md --open
```

A module's own translation units are linked first and the VC6 CRT members after
them, so its own code is the prefix of `.text` up to the first CRT body. The
estimate is exact for five of the seven catalogued modules, +14 bytes for `TOUCH`
and +32 for `WS_BUTTON` (`--check` prints the comparison). At roughly 150-250
bytes per module function the order is also the order of function count. `units`
is the module object count from the Rich header (`*` = the RTM back end,
`0x0b/8168` minus three C++ CRT objects). `.data` is listed because a few modules
carry large static tables or embedded assets (`MAP` 375 KB, `WaterTrail` 309 KB,
`TOOLS_SHIPEDITOR` 229 KB, `TARGET` 218 KB): that is `datacmp`/`GLOBAL` work
without code.

`state` is `open` before the first pass and `partial` while one is under way
(a report exists and `Implemented < function_count`). A module that has had its
first pass is not in this table: its residue and closure live in
`reports/reccmp/index.html` and `notes/<target>.md`.

Priority inside a module: the largest effective deficits first, then markers and
data needed by the diff, then everything else. An unmatched marker is debt.

| # | target | own code B | .text B | .data B | units | state |
|---:|---|---:|---:|---:|---:|---|
| 1 | `Blood` | 6384 | 20480 | 4096 | 2 | open |
| 2 | `ADDRESS_MAKER` | 7760 | 20480 | 4096 | 3 | open |
| 3 | `PLAYER` | 8128 | 20480 | 4096 | 2 | open |
| 4 | `WS_SPIN` | 8352 | 20480 | 4096 | 2 | open |
| 5 | `FOUNTAIN` | 8800 | 24576 | 6008 | 3 | open |
| 6 | `MODULE_LOADER` | 8928 | 20480 | 4096 | 1 | open |
| 7 | `Binokular` | 8944 | 20480 | 4096 | 1 | open |
| 8 | `Fakel` | 9216 | 20480 | 4096 | 2 | open |
| 9 | `ITEM` | 9312 | 20480 | 4096 | 2 | open |
| 10 | `Fish` | 9392 | 20480 | 4096 | 3 | open |
| 11 | `Shadow` | 9408 | 20480 | 4096 | 1 | open |
| 12 | `Make_Light` | 9456 | 20480 | 4096 | 2 | open |
| 13 | `Fire2` | 9552 | 20480 | 4096 | 2 | open |
| 14 | `Marker` | 9600 | 20480 | 4096 | 2 | open |
| 15 | `animal` | 9680 | 20480 | 4096 | 2 | open |
| 16 | `EXPLOSION` | 9808 | 20480 | 4096 | 1 | open |
| 17 | `Fly` | 9824 | 20480 | 4096 | 2 | open |
| 18 | `Fire_Candle2` | 9840 | 20480 | 4096 | 2 | open |
| 19 | `Fakel2` | 9888 | 20480 | 4096 | 2 | open |
| 20 | `TOOLS_LAUNCHER` | 9952 | 20480 | 4096 | 1 | open |
| 21 | `SHADER` | 9968 | 20480 | 4096 | 2 | open |
| 22 | `CinemaSun` | 10064 | 24576 | 4096 | 1 | open |
| 23 | `EXPLOSION_X` | 10144 | 24576 | 4096 | 7 | open |
| 24 | `CANCLOUDS` | 10208 | 20480 | 4096 | 1 | open |
| 25 | `Fakels_Group` | 10240 | 20480 | 4096 | 2 | open |
| 26 | `BALLISTIC` | 10368 | 24576 | 4096 | 5 | open |
| 27 | `ABORDAGE_LOADER` | 10384 | 36864 | 151256 | 14 | open |
| 28 | `FIRE1` | 10512 | 20480 | 4096 | 2 | open |
| 29 | `FirePlace2` | 10560 | 20480 | 4096 | 2 | open |
| 30 | `DIALOG_EDITOR` | 10576 | 20480 | 7704 | 2 | open |
| 31 | `SPYGLASS` | 10736 | 20480 | 4096 | 2 | open |
| 32 | `exp_piece` | 10976 | 20480 | 4096 | 2 | open |
| 33 | `l_flare` | 11280 | 20480 | 4096 | 2 | open |
| 34 | `WS_SLIDER` | 11808 | 24576 | 4096 | 2 | open |
| 35 | `cam_twn` | 11920 | 32768 | 8800 | 3 | open |
| 36 | `twn_fontoms` | 12144 | 32768 | 9112 | 3 | open |
| 37 | `AlphaBlender` | 12336 | 28672 | 4096 | 4 | open |
| 38 | `DemoLogic` | 12432 | 32768 | 9208 | 3 | open |
| 39 | `Lightning` | 12864 | 24576 | 4096 | 2 | open |
| 40 | `coordinator` | 13024 | 28672 | 4224 | 1 | open |
| 41 | `ISLAND` | 13024 | 32768 | 9240 | 5 | open |
| 42 | `Rain` | 13024 | 24576 | 272192 | 2 | open |
| 43 | `shelf` | 13088 | 24576 | 4096 | 1 | open |
| 44 | `sky` | 13552 | 28672 | 4160 | 1 | open |
| 45 | `drunkard` | 13744 | 32768 | 9240 | 4 | open |
| 46 | `sea_sector` | 14096 | 28672 | 9080 | 3 | open |
| 47 | `tacticlogic` | 14368 | 36864 | 21560 | 5 | open |
| 48 | `Tornado` | 14720 | 32768 | 4224 | 4 | open |
| 49 | `WS_LIST` | 14848 | 28672 | 4096 | 2 | open |
| 50 | `PLANE` | 15136 | 36864 | 9400 | 4 | open |
| 51 | `FORT_CANNON` | 15728 | 36864 | 9528 | 5 | open |
| 52 | `FORT` | 16000 | 28672 | 4096 | 3 | open |
| 53 | `FALL` | 16032 | 32768 | 4192 | 2 | open |
| 54 | `SKIP_TIME` | 16400 | 36864 | 10680 | 4 | open |
| 55 | `DIALOG_TERMINAL` | 16896 | 45056 | 10328 | 5 | open |
| 56 | `Smoke` | 17040 | 28672 | 4096 | 4 | open |
| 57 | `WSPOPUP` | 17040 | 36864 | 150552 | 7 | open |
| 58 | `SUN` | 17808 | 36864 | 9376 | 1 | open |
| 59 | `CHARACTER_EDITOR` | 18512 | 32768 | 8408 | 5 | open |
| 60 | `nsea` | 19483 | 36864 | 4096 | 3 | open |
| 61 | `DAMAGE` | 19632 | 28672 | 4096 | 2 | open |
| 62 | `ACTION_EDITOR` | 19952 | 32768 | 8192 | 5 | open |
| 63 | `XWINDOWS` | 20080 | 32768 | 4096 | 4 | open |
| 64 | `MAN` | 20080 | 45056 | 9624 | 5 | open |
| 65 | `Cinema` | 20400 | 45056 | 9676 | 1 | open |
| 66 | `FLAG` | 20560 | 36864 | 4192 | 2 | open |
| 67 | `zombi` | 21072 | 45056 | 9656 | 4 | open |
| 68 | `sea` | 22368 | 36864 | 8544 | 3 | open |
| 69 | `WaterTrail` | 22416 | 36864 | 316000 | 5 | open |
| 70 | `QUEST_EDITOR` | 22592 | 36864 | 8312 | 5 | open |
| 71 | `INTRODUCTION_NEW` | 22592 | 49152 | 151896 | 14 | open |
| 72 | `TOOLS_TACTIC` | 22672 | 49152 | 12760 | 5 | open |
| 73 | `INTRODUCTION` | 23200 | 49152 | 151896 | 14 | open |
| 74 | `TOOLS_SHIPEDITOR` | 23472 | 57344 | 234488 | 6 | open |
| 75 | `VideoCamera` | 23744 | 36864 | 9056 | 4 | open |
| 76 | `TARGET` | 24704 | 49152 | 222936 | 8 | open |
| 77 | `FANTOMS` | 25136 | 45056 | 10680 | 5 | open |
| 78 | `CAMERA_FOLLOW` | 25440 | 45056 | 9464 | 4 | open |
| 79 | `SQUAD_CONTROL` | 26544 | 53248 | 11480 | 11 | open |
| 80 | `land_sector` | 26656 | 53248 | 10552 | 5 | open |
| 81 | `Boarding` | 34304 | 57344 | 10424 | 11 | open |
| 82 | `SAIL` | 37696 | 61440 | 25912 | 8 | open |
| 83 | `CANNON` | 37904 | 65536 | 10968 | 7 | open |
| 84 | `NAVIGATOR` | 52816 | 77824 | 16536 | 13* | open |
| 85 | `RANSACK` | 58048 | 90112 | 163288 | 18* | open |
| 86 | `CORE` | 66864 | 90112 | 98200 | 9 | open |
| 87 | `TOWN` | 70288 | 102400 | 164536 | 19 | open |
| 88 | `MAP` | 70608 | 106496 | 374664 | 17 | open |
| 89 | `SHIP` | 70624 | 106496 | 12152 | 9 | open |
| 90 | `MENU` | 72720 | 102400 | 165144 | 23 | open |
| 91 | `STATUS` | 77888 | 114688 | 167096 | 20 | open |
| 92 | `ENGINE` | 172256 | 196608 | 5711956 | 41* | open |

## Rules

1. **The user names the module - after initial coverage.** No fixed roles, no
   orchestrator/executor split; one writer per module. While the work-queue
   table below is not empty, the order is fixed: it is worked top-down, and the
   end of each module is a checkpoint (rule 12), not a pick. A `partial` module
   stays at its place, so it remains the next module until its first pass is
   done. Once the table is empty the user names the module and the priority
   order inside it applies.
2. **`ref/` is the only oracle.** PotC 1.03, K3, CoAS and Drive V3 sources are
   hints; a form from them is accepted only when `ref` reproduces.
3. **No invented file/line witnesses.** The reference has no `__FILE__` or
   `__LINE__` literals. Do not add asserts or logging that emit them; log
   strings must match the reference bytes.
4. **No cp1251 constraint.** Verified: the reference code/rdata contains no
   Cyrillic. Sources are ASCII/UTF-8.
5. **Toolchain is per module.** Check the compiler/library fingerprint at the
   start of every module. The default is VS6 SP3 (`C2` 12.00.8447) with the
   RTM `VC98\LIB` and `/ML`; `ENGINE`, `NAVIGATOR` and `RANSACK` need the RTM
   back end. Details in `AGENTS.md`; the decision is recorded below.
6. **Measure before editing.** `build.ps1` + `build_debug_vc6.py` + reccmp is
   the only source of numbers. Quote a report value only from the run that
   wrote it. The analysis compile must use `/Zi`: without it the PDB has only
   publics and the report shows decorated names instead of `TOUCH::Init`.
7. **No byte patches.** Only source, `.dsp`/`.dsw` and build config.
8. **Data is annotated when the diff needs it**: `GLOBAL`, `STRING`, `VTABLE`.
   Target: `datacmp` 0 issues.
9. **Every real reference function is marked.** IDA may miss functions; the
   inventory's call-target scan is the guard.
10. **Reports are generated, never hand-edited.** The pre-commit hook
    regenerates the JSON+HTML for touched targets and refreshes `index.html`.
11. **Commit conventions:** `recon(<Target>): Accuracy A -> B, Progress A -> B`
    (or `+N matched`), `tools(...)`, `docs: ...`, `build(...)`.
12. **An implemented module leaves the queue, and the pass pauses.** As soon as
    a target has had its first pass (every module body implemented and matched,
    `Implemented == function_count`, `datacmp` 0, `verexp` empty, both vtables
    100), delete its row from the queue table (`--open` in the generator
    already omits it) and **stop**: report the measured numbers and the open
    rows, then ask the user how to continue - the next queue row, the residue
    of this module, or something else. The queue lists modules without a first
    pass, not open residue: closure is tracked by `reports/reccmp/index.html`,
    the per-row evidence by `notes/<target>.md`.

## Decisions

1. **Reccmp closure, not byte identity** (2026-12-12, user directive).
2. **Approach A — fresh SD1 tree; PotC is a hint library** (2026-12-12). The
   v1 module frame (`CreateEntity` + `Init(api)`) differs from PotC's VMA
   registry, so PotC modules are not a base.
3. **`ENGINE.exe` is a target** in the same queue (2026-12-12).
4. **cp1251 is dropped** after checking the binaries for Cyrillic
   (2026-12-12).
5. **Offline IDA/Ghidra base is the default; REA only on demand**
   (2026-12-12).
6. **The DMC pre-commit report hook is ported**, including `index.html`
   (2026-12-12).
7. **Pilot is `TOUCH.dll`** (2026-12-12).
8. **No `/GX`** (2026-12-13): the reference modules carry no C++ exception runtime,
   so `build.ps1` compiles with `/GX-`. With `/GX` every module linked ~1 KB of
   `?terminate`/`?_CallSETranslator`/`?__CxxUnhandledExceptionFilter` that the
   reference does not have; `WS_BUTTON`'s `.text` went `0x5a32` -> `0x4b42`
   against the reference's `0x4b32`. Note that changing the compiler flags
   reshuffles the ICF survivors on the folded `ret 4`/`ret 8` stubs, so the
   catalogues have to be re-pointed after any such change.
   **Exception (2026-12-13): `MESSAGE_TERMINAL`.** Its reference does link the
   C++ EH/RTTI runtime (`___CxxFrameHandler`, `?__CxxThrowException@8`,
   `?_CallSETranslator`, type_info, SEH prologues on every handler), so that
   target's row in `targets.json` passes `/GX` and the other 104 keep `/GX-`.
   Verified with a probe TU: `/GX` links exactly those bodies. Details in
   `notes/message_terminal.md`.
9. **Slot 0 of the v1 frame is a virtual destructor** (2026-12-13): `entity.h` declares `virtual ~Entity()`, so VC6 puts the scalar deleting destructor in slot 0 (one entry, `??_E` folds). Five modules unchanged, `WS_BUTTON` +1.56.
9. **SD1 uses VS6 SP3 (back end 12.00.8447) + RTM `VC98\LIB` + `/ML`**
   (2026-12-13). Build 8168 in the Rich table is the **CRT**; the **module
   objects** carry `0x0b/8447`, one per translation unit (`TOUCH` 1,
   `ITEM`/`MODEL` 2, `MENU` 23). `ENGINE`, `NAVIGATOR` and `RANSACK` are the
   RTM-back-end exceptions. SP5/PP is not an SD1 baseline.
10. **An empty target is closed structurally** (2026-12-13, user directive).
   `PLAYER.dll` ships with no export directory and no module body: its own
   objects were COMDATs that the original `/OPT:REF` link dropped, so the whole
   reference `.text` is static CRT and `reccmp --nolib` has nothing to compare
   (`0 / 0`). Such a target is closed when `ref_inventory` reports **0 module, 0
   unknown** bodies, `datacmp` is 0, `verexp` is empty, `vtable` is 100%, and
   `blindspots`/`structure_audit` show no missed module body; its canonical
   report is recorded as `0 / 0`, not as an unfinished row. `PLAYER` is closed
   this way. Evidence and the byte-identity negative result: `notes/player.md`.

## Residues

Per-row evidence lives in `notes/<target>.md`; the live numbers come from
`reports/reccmp/`.

| target | open rows |
|---|---|
| `TOUCH` | `ProcessMessage` 0.9343 |
| `WS_VRADIO` | `ProcessMessage` 0.8501, `Init` 0.9527 |
| `WS_VMENU` | `ProcessMessage` 0.8555 (frame 4 low), `Init` 0.9350 |
| `WS_BACKGROUND` | `QuadBand` 0.3238 (schedule only), `QuadInit` 0.3966, `Init` 0.7960, `DrawFrame` 0.8583, `ProcessMessage` 0.9542; CRTs clean |
| `WS_BUTTON` | 96.66 / 90.61: `SetText` 0.8456, `ProcessMessage` 0.8571, `f5` 0.8929, `f4` 0.9252, `Realize` 0.9839; derived table one slot |
| `WS_VCHECK` | `Init` 0.9539, `ProcessMessage` 0.8834 |
| `WS_PROGRESS` | `ProcessMessage` 0.7447, `Init` 0.8989, `SetText` 0.9773; CRTs, data and vtables clean |
| `MODEL` | `ProcessMessage` 0.9255 (id reload/schedule in the forward branch); everything else exact, 15/15 at 99.50 |
| `Linker` | `Init` 0.9600 (store position), `ProcessMessage` 0.9111 (payload offset not hoisted), `Realize` 0.8806 (FPU term order); `.text` equals the reference, 16/16 at 99.44 |
| `FIRE` | `f4` 0.8757 (copy direction, device-state interleave), `ProcessMessage` 0.8320 (FPU rotation order, store interleave), `Realize` 0.7803 (temp copy, loop pointer base); everything else exact, 16/16 at 96.80 |
| `WS_HMENU` | `Init` 0.8980, `ProcessMessage` 0.9030, `f4` 0.9444, `f5` 0.9630, `Layout` 0.9911 |
| `WS_EDITSTRING` | `Init` 0.8542, `f4` 0.8459, `Layout` 0.8591, `ProcessMessage` 0.8862, `InsertChar` 0.8750 |
| `MESSAGE_TERMINAL` | 96.33 / 96.33, 20/20: `Init` 0.5308 (RECT-by-value argument build: allocator spills/scratches), `f4` 0.8175 (stack slots of the local arrays), `ProcessMessage` 0.9365 (frame 4 low), `f5` 0.9815 (frame 4 low); everything else exact |
| `PLAYER` | structural, not a compiler residue: 0 module bodies (108 CRT), `reccmp --nolib` 0/0; **closed by decision 10** with the closure reproduced to `.text` `0x40dc` vs `0x40ec` (order/padding) - `notes/player.md` |

## Appendix: metric definitions

- `Accuracy` — mean effective accuracy of matched functions.
- `Progress` — effective sum / `function_count`.
- `Implemented` — matched non-`STUB` functions / `function_count`.
- `LIBRARY` — third-party (CRT) entity, excluded by `--nolib`.
- `STUB` — unnameable compiler output; not compared but counted.
- `deficit` — `rows - effective sum`.
