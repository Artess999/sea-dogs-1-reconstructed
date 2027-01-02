# coordinator — world/weather coordinator

Status: **CLOSED** (closed 2026-12-17; `Execute` closed to raw 100 on 2026-12-26).
24/24 module bodies implemented and matched, `reccmp --nolib` reads Accuracy
**100.00%**, Progress **100.00%**, Implemented **24/24** (raw sum 24.000000; every
function 100.00%). `datacmp` 0 issues (10 variables), `verexp` empty, both
vtables 100, PE audit clean in the module range (`gap-unexplained` 1 with 0
non-padding bytes, 0 strong structure-only starts), and the Rich set is
`COMPILER-MATCH`. The target row carries `/Ow`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 24/24 (raw sum 24.000000, all functions 100.00%) |
| `datacmp --all` | 10 variables, 0 issues (9 cheat string arrays + `g_cheats`) |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | `0x6952` on both sides |
| `.rdata` | `0xa74` on both sides |
| `.data` | `0x1080` on both sides |
| `.reloc` | ref `0x72e`, ours `0x72a` |
| toolchain | VS6 **SP3** (`0x0b/8447` module object, **one** TU) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts, `COMPILER-MATCH`, no ref-only/ours-only |

The nine `static const char` cheat arrays (`g_cheatNeedInThis` ..
`g_cheatDenegDay`, `0x100080a0..0x1000811c`) stay `GLOBAL` arrays. Converting
any of them to inline literals moves the encoded bytes into the literal pool
and breaks `datacmp` on `g_cheatTable` `0x10009030`: the table entry at
`0x10009058` becomes an unknown pointer / `Could not decode string from
recomp` (even converting only `g_cheatTeleport` fails with 1 datacmp issue).
The vtables also shift recomp addresses (Entity vftable
`0x1000818c -> 0x10008180`, COORDINATOR vftable
`0x10008144 -> 0x10008138`; all nine: `0x10008104`/`0x100080bc`, .rdata
`0xa74 -> 0x9f4`). All nine arrays are kept as residue; all 10 `GLOBAL`
markers match (`datacmp` 10 variables / 0 issues).

## Inventory

The dump's `ref_inventory` reports 227 bodies, **1 module**, 208 library, 18
unknown: IDA merged `CreateEntity`, the four Entity stubs, both destructors and
the constructor into one 370-byte span (the export `0x10001000..0x10001172`),
and its `vtables.json` splits the single 18-slot `COORDINATOR` table at
`0x10008150`/`0x10008170` (missing the destructor slot at `0x1000814c` and the
Entity base table at `0x10008128`). The catalogue marks the real bodies from the
disassembly. The module's own code is `0x10001000..0x10001962`; `0x10001970` is
`??2` (`operator new`).

| ref address | body | catalogue symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity` — `new COORDINATOR` (0x338) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001020 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001030 | folded `ret 8`, returns 0 (Realize/CreateState) | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001040 | folded `ret 4`, returns 0 (Execute/Realize/ProcessMessage/LoadState) | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x10001050 | `ret 0C`, returns 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001060 | Entity scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001080 | COORDINATOR scalar deleting destructor (cleanup + delete) | `??_GCOORDINATOR@@UAEPAXI@Z` | 100 |
| 0x100010e0 | `COORDINATOR::COORDINATOR` (0x338 object) | `??0COORDINATOR@@QAE@XZ` | 100 |
| 0x10001180 | `Init(api)` | `?Init@COORDINATOR@@UAEHPAX@Z` | 100 |
| 0x10001200 | `f2(delta)` — returns 1 | `?f2@COORDINATOR@@UAEKK@Z` | 100 |
| 0x10001210 | `Execute(delta)` - palette/texture + node update (425 B) | `?Execute@COORDINATOR@@UAEJK@Z` | 100 |
| 0x100013c0 | `ProcessMessage(pData)` — type 0xBD2 weather event (97 B) | `?ProcessMessage@COORDINATOR@@UAEJPAE@Z` | 100 |
| 0x10001430 | `ProcessMessage(msg, wparam, lparam)` - keyboard cheat parser (385 B) | `?ProcessMessage@COORDINATOR@@UAEJKKK@Z` | 100 |
| 0x100015c0 | `Realize(delta, mode)` — return 0 | `?Realize@COORDINATOR@@UAEJKJ@Z` | 100 |
| 0x100015d0 | `GetValue(type, index, out)` | `?GetValue@COORDINATOR@@UAEKKHPAK@Z` | 100 |
| 0x10001640 | `SetValue(type, index, in)` | `?SetValue@COORDINATOR@@UAEKKHPAK@Z` | 100 |
| 0x100016b0 | `GetFloat(index)` | `?GetFloat@COORDINATOR@@UAEMH@Z` | 100 |
| 0x100016d0 | `SetFloat(index, value)` | `?SetFloat@COORDINATOR@@UAEKHM@Z` | 100 |
| 0x10001710 | `GetInt(index)` | `?GetInt@COORDINATOR@@UAEKH@Z` | 100 |
| 0x10001730 | `SetInt(index, value)` | `?SetInt@COORDINATOR@@UAEKHK@Z` | 100 |
| 0x10001770 | `GetVec3(index, out)` | `?GetVec3@COORDINATOR@@UAEKHPAUCVECTOR@@@Z` | 100 |
| 0x100017b0 | `SetVec3(index, in)` | `?SetVec3@COORDINATOR@@UAEKHPBUCVECTOR@@@Z` | 100 |
| 0x10001810 | `GetData()` — returns `&m_ints` | `?GetData@COORDINATOR@@UAEPAKXZ` | 100 |
| 0x10001820 | `UpdateWeather()` — rain/l_flare/tornado/lightning (323 B) | `?UpdateWeather@COORDINATOR@@QAEXXZ` | 100 |

The second translation unit is not present: Rich has one `0x0b/8447` module
object.

Vtables: reference `Entity` at `0x10008128` (9 slots) and `COORDINATOR` at
`0x1000814c` (18 slots: the 9 Entity slots plus 9 appended virtual accessors at
offsets `0x24..0x44`). Our link puts the COORDINATOR table first and Entity
second (normal for a single class), but the VTABLE markers map by class name and
both rows are 100. `COORDINATOR` slot 0 destructor at `0x1000814c`; slots
`0x24` `GetValue`, `0x28` `SetValue`, `0x2c` `GetFloat`, `0x30` `SetFloat`,
`0x34` `GetInt`, `0x38` `SetInt`, `0x3c` `GetVec3`, `0x40` `SetVec3`, `0x44`
`GetData`.

## Object layout (0x338)

```
+0x000  vptr
+0x004  m_04                 entity id (uninitialised in ctor, used by v62 events)
+0x008  m_08
+0x00C  m_0C                 set to 1 by Init
+0x010  m_pad10[0x74]        +0x010 .. +0x083
+0x084  byte m_dirty         palette/node rebuild flag
+0x088  VAPI * m_api
+0x08C  SERVICE * m_service  context 2 (renderer), v59(v50(2))
+0x090  dword m_ints[32]     +0x090 .. +0x10F, zeroed by ctor
+0x110  float m_floats[32]   +0x110 .. +0x18F, zeroed; [0]=1.0f, [5]=9.8f
+0x190  CVECTOR m_vecs[32]      +0x190 .. +0x30F, zeroed (12 bytes each)
+0x310  byte * m_texbuf      new byte[0x10000] (64K palette bytes)
+0x314  long m_314           mesh-node handle (v38/v39/v40), init -1
+0x318  long m_318           "rain" child entity handle, init -1
+0x31C  long m_31C           "l_flare" child entity handle, init -1
+0x320  long m_320           "tornado" child entity handle, init -1
+0x324  long m_324           "lightning" child entity handle, init -1
+0x328  char * m_328         active cheat pointer, ctor 0
+0x32C  long m_32C           cheat timeout (ms), ctor 0
+0x330  long m_330           active cheat table index, ctor -1
+0x334  dword m_334          matched cheat character count
```

`m_ints[11]` (object `+0xBC`) is the 4-bit weather-enable mask; `m_ints[13]`
(object `+0xC4`) is the cheat-toggle bit mask. `m_ints[2]` (`+0x98`) is stored in
the state record; `m_ints[0]` (`+0x90`) is the palette clamp. `m_floats[2]`
(`+0x118`), `m_floats[3]` (`+0x11C`, palette exponent), `m_floats[4]` (`+0x120`,
node `+0x30`), `m_vecs[0]` (`+0x190` colour), `m_vecs[1]` (`+0x19C` position),
`m_vecs[2]` (`+0x1A8` state vector).

## Interface slots this module proves

| offset | slot | use |
|---|---|---|
| VAPI 0xC8 | v50 | context kind (`2` = renderer) |
| VAPI 0xEC | v59 | context object → `SERVICE *` |
| VAPI 0x8C | v35 | create child entity `v35(name, flags, 0)` |
| VAPI 0x94 | v37 | release child entity handle |
| VAPI 0xB8 | event | `cdecl(iface, cmd, target, id, fmt, ...)`; cmd `0x0E` with `(m_api, 14, m_320, 0, 0)` |
| VAPI 0xF8 | v62 | `v62(1, m_04, 0)` on Init, `v62(0, m_04, 0)` in destructor |
| SERVICE 0x74 | v29 | renderer state/palette descriptor pointer |
| SERVICE 0x78 | v30 | commit renderer state |
| SERVICE 0x98 | v38 | allocate the module's mesh-node handle |
| SERVICE 0x9C | v39 | release the mesh-node handle |
| SERVICE 0xA0 | v40 | resolve the mesh-node handle to a node pointer |
| USER32 | `GetAsyncKeyState` | `GetAsyncKeyState(VK_CONTROL=0x11) < 0` cheat modifier |

## Behaviour

- **Constructor**: sets vptr; clears `m_32C=0`, `m_328=0`, `m_330=-1`; zeroes
  the three 32-entry arrays (`memset` / `rep stosd`); sets `m_floats[0]=1.0f`,
  `m_floats[5]=9.8f`; `m_texbuf = new byte[0x10000]`; sets all five handles
  `m_314..m_324 = -1`.
- **Destructor** (inline, so only the scalar deleting destructor body exists):
  `m_service->v39(m_314)`, `m_api->v62(0, m_04, 0)`, `delete[] m_texbuf`, then
  the compiler's delete-if-flag epilogue and the Entity vptr store.
- **`Init(api)`**: stores `m_api = api`, returns 0 if null; creates
  `m_service = m_api->v59(m_api->v50(2))` (both calls through `m_api`),
  returns 0 if null; sets `m_0C=1`, `m_dirty=0`; `m_314 = m_service->v38()`;
  notifies `m_api->v62(1, m_04, 0)`; returns 1.
- **`f2(delta)`**: returns 1 (ignores delta).
- **`Execute(delta)`**:
  - Cheat timer: if `m_328`, then when `m_32C > 0` decrement it, otherwise
    `m_32C=0; m_328=0; m_330=-1`.
  - If `m_dirty`: takes `state = m_service->v29()`, caches
    `buffer = m_texbuf`, `v = 255.0`, computes
    `k = pow(2.71828, -m_floats[3] * 0.00390625)` (one fchs + multiply by
    `0.00390625`), writes `state+0=0`, `+4=buffer`, `+0x1C=m_ints[2]`,
    `+8=256.0f`.
    Fills 65536 bytes: `v *= k; c = 255 - (long)v; if (c > m_ints[0]) c =
    m_ints[0]; buffer[i] = (byte)(255 - c)`. Then writes `state+0x0C =
    m_floats[2]`, `state+0x10 = m_vecs[2]`, calls `m_service->v30()` to commit.
    If `m_314 >= 0`: `node = m_service->v40(m_314)`, sets `node->m_kind=1`,
    `node->m_34=0`, `node->pos = m_vecs[1] * 300.0f`, `node->m_30 =
    m_floats[4]`, `node->colour = m_vecs[0]`. Clears `m_dirty` and returns 1.
- **`ProcessMessage(message)`**: null → 0; copies the 16-byte head; for
  `head.type == 0xBD2` calls `UpdateWeather()`, then if `m_320 != -1` sends event
  `0x0E` through `m_api->vtable[0xB8]` as `(m_api, 14, m_320, 0, 0)`; returns 0
  for all other types and for both branches.
- **`ProcessMessage(msg, wparam, lparam)`**: keyboard handler; only `msg == 0x100` acts.
  - `wparam == 0x5A` ('Z'): if Ctrl is down, arms/restarts a 1000 ms window by
    setting `m_328=0; m_330=-1; m_32C=1000`; returns 0.
  - Otherwise, if `m_32C > 0`: if Ctrl is down, clears `m_328`, `m_330=-1`,
    `m_32C=0` and returns 0; else if there is no active pointer (`m_328 == 0`),
    sets `m_330=0; m_334=1` and scans the 10-entry `g_cheats` table (9 pointers +
    null) for an entry whose first byte is `wparam ^ 0x31`; on a hit stores
    `entry+1` in `m_328` and returns 0, on exhaustion resets `m_330=-1`,
    `m_32C=0` and returns 0.
  - With an active pointer, matches `*p == wparam ^ (0x31 - 0x69*m_334)`; on a
    hit advances `m_328`/`m_334` and refreshes `m_32C=1000`. Then tests
    `(*m_328 ^ (0x31 - 0x69*m_334)) == 0`: when the encoded terminator matches,
    toggles bit `1 << m_330` in `m_ints[13]` via the virtual `GetInt(13)` /
    `SetInt(13, ...)` slots (`vtable+0x34` / `+0x38`) and resets
    `m_328=0; m_330=-1; m_32C=0`. Always returns 0.
  - Decoded phrase table (bit index order): `I NEED IN THIS`, `GET ME MAGIC`,
    `FIRE FROM CAMERA`, `HAVE LIVE`, `TELEPORT`, `NOW I FLYING`, `MAKE SC`,
    `EXPU MNE`, `DENEG DAY`. The raw XOR-encoded bytes (including the encoded
    NUL byte) live in `.rdata` at `0x100080a0..0x10008127`; the pointer table
    `char *g_cheats[10]` lives in `.data` at `0x10009030` and ends with null.
  - If `m_32C <= 0`, only `m_328=0` is done.
- **`Realize(delta, mode)`**: returns 0 (separate out-of-line body, not folded
  with Entity's stub under ICF).
- **`GetValue(type,index,out)` / `SetValue(type,index,in)`**: signed bounds
  `index < 0 || index >= 0x20`; null pointer check; type 0 = one dword at
  `m_ints[index]`, type 1 = one dword view at `m_floats[index]` (offset 0x110),
  type 2 = 12 bytes copied from/to `m_ints[index]` (three consecutive dwords,
  offset 0x90, not `m_vecs`). Returns 1 on success, 0 otherwise. Case 2 is
  written as `memcpy` so VC6 emits the reference inline `lea ecx,[ecx+edx*4+0x90]`
  + three `mov` sequence and keeps `out` in `eax`/`index` in `edx`.
- **`GetFloat(index)`**: out of range returns `0.0f`; else `m_floats[index]`.
- **`SetFloat(index,value)`**: out of range → 0; stores into `m_floats[index]`;
  sets `m_dirty=1` for index 2, 3 or 4; returns 1.
- **`GetInt(index)`**: out of range → 0; else `m_ints[index]`.
- **`SetInt(index,value)`**: out of range → 0; stores into `m_ints[index]`;
  sets `m_dirty=1` for index 2 or 0; for index 11 calls `UpdateWeather()`;
  returns 1.
- **`GetVec3(index,out)`**: out of range → 0; copies 12 bytes from
  `m_vecs[index]` to `out`; returns 1.
- **`SetVec3(index,in)`**: out of range → 0; copies 12 bytes from `in` to
  `m_vecs[index]`; sets `m_dirty=1` for index 0, 1 or 2; returns 1.
- **`GetData()`**: returns `m_ints`.
- **`UpdateWeather()`**: tests `m_ints[11] & 1/2/4/8` for rain/l_flare/tornado/
  lightning; if enabled and the corresponding handle (`m_318`/`m_31C`/`m_320`/
  `m_324`) is -1, creates it with
  `m_api->v35("rain", 0x40, 0)`, `v35("l_flare", 0x200, 0)`,
  `v35("tornado", 0x2D, 0)`, `v35("lightning", 0x3F, 0)`; if disabled and the
  handle is not -1, releases it with `m_api->v37(handle)`; sets the handle to -1
  in all disabled cases.

## Residues

1. **`Execute` exact (2026-12-26):** the method reached raw 100.00 by quoting
   the reference store order for the two state fields: `state+0x1C = m_ints[2]`
   is written before `state+0x08 = 256.0f`, matching `[edi+1Ch]` then
   `[edi+8]` in the reference body. No residue remains.
2. **`ProcessMessage(msg, wparam, lparam)` exact (2026-12-17):** the method went 87.45 -> 100.00 by restoring the
   cleanup-label source shape: `char * p;`, the Ctrl-fail branch does
   `m_328 = 0; goto fail;`, and `fail:` is the shared failure suffix
   (`m_330 = -1; m_32C = 0; return 0;`) reached from the cheat-search guard
   `if (m_328 == 0)`. That makes VC6 place the fail block after the search loop
   and before the success path, with `jge` skip layout for the Ctrl branch and
   `if (m_328 == 0)` guard form, eliminating the duplicated tail and matching
   every instruction and branch offset; `.text` is now `0x6952` on both sides.
   The goto is the standard C cleanup/error-exit pattern allowed by the style
   guide.
3. **`Init` exact (2026-12-17):** `Init` went 96.10 -> 100.00 by using
   `m_api` as the receiver of both `v59` and its nested `v50` call
   (`m_service = (SERVICE *)m_api->v59(m_api->v50(2));`). The reference calls
   `v50` through `edi` (the vtable loaded from `api`) and then `v59` through the
   same `edi`; our previous source used `(VAPI *)api` for the inner call and
   `(VAPI *)m_api` for the outer, which made VC6 emit an extra `mov eax, edi`
   before the first call. With both receivers through `m_api`, the prologue,
   calls, flag stores (between `v38` vtable load and call) and `v62` tail match
   instruction-for-instruction.
4. **Folded base-stub names.** The catalogue uses `?Init@Entity@@UAEHPAX@Z` for
   the `mov eax,1; ret 4` body at `0x10001020`, `?Realize@Entity@@UAEJKJ@Z`
   for the ret-8 folded pair at `0x10001030`, `?ProcessMessage@Entity@@UAEJPAE@Z`
   for the ret-4 folded group at `0x10001040`, and
   `?ProcessMessage@Entity@@UAEJKKK@Z` for the ret-0C folded body at
   `0x10001050`; these are the ICF survivors of this link. If the link order or
   object changes, re-check the PDB survivor names before trusting the rows.
   `??_G` is used for both deleting destructors (both names exist at the address).
5. **Inventory quirk, not missing code.** `ref_inventory` sees 1 module body
   (the merged 370-byte CreateEntity span) and 18 unknown bodies, and its
   `vtables.json` lists `0x10008150` + `0x10008170` rather than the single
   `0x1000814c` table. The catalogue covers all 24 real bodies; `blindspots`
   reports `gap-unexplained: 1` with **0 non-padding bytes**, outside-IDA starts
   0 strong, and `structure_audit` has no span of class `code`/`unclassified`
   and no strong structure-only start in the module range
   `0x10001000..0x10001963` (all such spans are in the CRT range at/above
   `0x10001a29`).
6. **Section sizes.** `.text` (`0x6952`), `.rdata` (`0xa74`), `.data` (`0x1080`)
   and the Rich set and counts are identical to the reference; `.reloc` is
   `0x72a` against `0x72e`.

- The coordinator vector store and GetVec3/SetVec3 contract use the original
  common `CVECTOR` (`COMMON_H/cvector.h`); annotated symbols carry `UCVECTOR`.

## ProcessMessage queue recheck (2026-12-24)

REA IDA `0x10001430` (`sub_10001430`, 385 bytes) confirms the keyboard cheat
parser described above: `WM_KEYDOWN` (`0x100`), `'Z'`/`VK_CONTROL` arming,
the 1000 ms timeout, the encoded `g_cheatTable` scan and the `GetInt(0x0D)` /
`SetInt(0x0D, ...)` toggle. The canonical symbol is
`?ProcessMessage@COORDINATOR@@UAEJKKK@Z` (Entity virtual slot 5 overload), not
the old `f5` placeholder; no reference DLL string names the method.

A fresh VS6 SP3 build (Rich `COMPILER-MATCH`) reports
`COORDINATOR::ProcessMessage(unsigned long, unsigned long, unsigned long)
(0x10001430) is 100.00% similar to the original`, Accuracy **100.00%**,
Progress **100.00%**, Implemented **24 / 24**, datacmp 10 variables / 0
issues, vtables 2/2 100%, `verexp` empty, accepted/analysis `.text` parity
`0x6952` bytes, blindspots `gap-unexplained: 1` with 0 non-padding bytes.
`method_queue.py refresh` drops the row from the queue.

The full `COORDINATOR : Entity` declaration and `COORDINATOR_FLOAT` live in
`COMMON_H/coordinator.h`; `coordinator/coordinator.h` keeps the owner-local
`COORDINATOR_STATE`. Consumer modules include `coordinator.h` and use
`COORDINATOR *`.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `coordinator.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (coordinator)

- Tree state: branch `main`, HEAD `c5999e20`; unstaged batch S-3 edits (SM-06).
- Scanner: `python tools\recon\style_rules_scan.py --module coordinator --include-exempt --json %TEMP%\opencode\style-audit-after-s3.json`
- Summary: before candidate=3 (r6 1, r8 2) -> after candidate=1 (r6 1); fixed 2, retained documented exception 1. Final global scan candidate 432; coordinator candidate 1.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5 | 0 | 0 | - | - |
| 6 names | 1 | 1 | exception 1 | `coordinator.cpp:77` `COORDINATOR::f2` virtual slot definition; declaration already 8.1 exception |
| 7 | 0 | 0 | - | - |
| 8 magic/capacity | 2 | 2 | fixed 2 | `coordinator.cpp:13-14` `CHEAT_KEY_BASE 0x31`/`CHEAT_KEY_STEP 0x69`; uses `:205,223,232` (same asm immediates, `10001430.asm`) |

- Retained exceptions (documented in 8.55):
  - `coordinator.cpp:77` `COORDINATOR::f2` definition of virtual slot 2.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `coordinator.h`/`COMMON_H/coordinator.h` unchanged, so no external dependent target was affected; only coordinator rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x6952` bytes on both sides.
  - reccmp --nolib: 24/24 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none.

## Original bug fixes (2027-01-02)

- #290: `GetValue`/`SetValue` type 2 now copy `CVECTOR` data from/to `m_vecs[index]` rather than `m_ints[index]`.
- #291: `GetVec3` and `SetVec3` reject null output/input pointers.
- #292: `Execute` checks `GetLayerData()` and `GetLight()` results before dereferencing them.
- #293: `Init` fails if the gamma buffer allocation is null and `Execute` skips gamma generation when `m_texbuf` is null.
- constructor initializes API/service and destructor guards failed-init cleanup (#415).
