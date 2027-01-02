# DemoLogic - demo scenario loader (`Resource\Desc\*.dem`)

Status: **IN PROGRESS** (2026-12-26). First pass done: **20/20** catalogued
module bodies implemented and matched, `datacmp` 2 variables / 0 issues
(`filebuf::openprot`, `__pRawDllMain` both MATCH), `verexp` empty, all four vtables 100%, Rich
`LIB-DIFF` (module objects match), PE audit clean in the module range. Nineteen
rows are exact; the single open row is a compiler scheduling/register tie-break
(`DEMOLOGIC::Init` 96.00). `DEMOLOGIC::Load` is now 100.00%, including its frame
layout, register roles and branch layout. Current rows use the canonical
`GAME_DATE`/`PLAYER` classes (formerly `DEMOLOGIC_INNER`/`DEMOLOGIC_SHIP`).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.80%**, Progress **99.80%**, Implemented 20/20 (1 row below 100) |
| `datacmp --all` | 2 variables, 0 issues (`filebuf::openprot`, `__pRawDllMain` MATCH) |
| `verexp` | empty |
| `vtable` | 4 tables, 100% (`0x100090c0`, `0x100090e4`, `0x10009110`, `0x10009114`) |
| `.text` | ref `0x7bf6`, accepted/analysis `0x7be6` (0x10 short) |
| `.rdata` | ref `0xd32`, analysis `0xd32`, accepted `0xd12` (0x20 debug-directory shift) |
| `.data` | ref `0x23f8`, accepted/analysis `0x2340` (0xb8 short) |
| `.reloc` | ref `0xa6e`, ours `0xa24` (0x4a short) |
| `.rsrc` | ref `0x7f8`; accepted/analysis `0x7f8` (2040 B, byte-identical) |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **3** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; `CL.EXE` **12.00.8168**, `C1`/`C1XX` **12.00.8472**, `C2` **12.00.8447**, `LINK` **6.00.8447**; target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`; Rich `LIB-DIFF` (module objects match) |
| analysis parity | `.text` `0x7be6` on both accepted and analysis builds |
| structure audit | no unexplained span in the module range `0x10001000..0x1000209f`; the first unexplained span starts at `0x10002138` (CRT). `blindspots`: `gap-unexplained` 2 (0 non-padding bytes), 0 strong structure-only starts, 1 outside-IDA start (0 strong, CRT at `0x100059b8`) |

## Inventory

`ref_inventory`: 250 bodies, **1 module** (the export), 236 library, 13 unknown.
The module's real code is the prefix `0x10001000..0x1000209f`; `0x100020a0`
is `??3` (operator delete). IDA classifies most of the module prefix as
`library` because it names the Entity folded stubs and scalar deleting
destructors after CRT symbols (`??_Gfacet@locale@std@@UAEPAXI@Z`,
`_DllMain@12`), and leaves the large bodies `sub_10001400` etc. unnamed. The
catalogue therefore marks all **20** real module bodies as `FUNCTION` and has
**20 FUNCTION**, **12 LIBRARY**, **2 GLOBAL**, **41 STRING**, **4 VTABLE**
markers (`annotations_lint --strict` clean).

| ref addr | size | body | catalogue symbol | row |
|---|---:|---|---|---:|
| 0x10001000 | 5 | folded ret-8 return-0 body (`Entity::Realize`/`CreateState`) | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001010 | 5 | folded ret-4 return-0 body (Entity base slots) | `?LoadState@Entity@@UAEKK@Z` | 100 |
| 0x10001020 | 5 | folded ret-0C return-0 body (`Entity::ProcessMessage(dword,dword,dword)`) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001030 | 32 | Entity scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001050 | 27 | `CreateEntity` - `new 0x278`, DEMOLOGIC vtable only | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001070 | 8 | `mov eax,1; ret 4` (Entity `Init` / DEMOLOGIC `f2`, ICF-folded) | `?f2@DEMOLOGIC@@UAEKK@Z` | 100 |
| 0x10001080 | 30 | DEMOLOGIC scalar deleting destructor | `??_GDEMOLOGIC@@UAEPAXI@Z` | 100 |
| 0x100010a0 | 8 | module `DllMain` (`return TRUE; ret 0Ch`) | `_DllMain@12` | 100 |
| 0x100010b0 | 392 | `DEMOLOGIC::Init` - services, view descriptor, camera handle, cleared slot tables | `?Init@DEMOLOGIC@@UAEKPAX@Z` | 96.00 |
| 0x10001240 | 222 | `DEMOLOGIC::~DEMOLOGIC` - cleanup, release coordinator/touch/sea/sky/sun | `??1DEMOLOGIC@@UAE@XZ` | 100 |
| 0x10001320 | 114+8 | `DEMOLOGIC::ProcessMessage(dword,dword,dword)` - condition `(0x100, 0x1B)` then `v60(-1)` event `"ss"` (tail return block at `0x10001392`) | `?ProcessMessage@DEMOLOGIC@@UAEJKKK@Z` | 100 |
| 0x100013a0 | 90 | `DEMOLOGIC::ProcessMessage(LPBYTE)` - type `0x0E` copies `reserved` bytes from `argument` into a 0x40 buffer and calls `Load` | `?ProcessMessage@DEMOLOGIC@@UAEJPAE@Z` | 100 |
| 0x10001400 | 2201 | `DEMOLOGIC::Load` - `.dem` file parser/loader | `?Load@DEMOLOGIC@@QAEKPBD@Z` | 100 |
| 0x10001ca0 | 336 | `DEMOLOGIC::Cleanup` - release ships/islands/models/title, free array | `?Cleanup@DEMOLOGIC@@QAEXXZ` | 100 |
| 0x10001df0 | 8 | `DEMOLOGIC::Realize` - `mov eax,1; ret 8` | `?Realize@DEMOLOGIC@@UAEJKJ@Z` | 100 |
| 0x10001e00 | 251 | `DEMOLOGIC::Execute` - accumulator/timer, touch flags, event `"ss"` | `?Execute@DEMOLOGIC@@UAEJK@Z` | 100 |
| 0x10001f00 | 131 | `GAME_DATE::GAME_DATE` - memset three 6-dword arrays, set fields | `??0GAME_DATE@@QAE@XZ` | 100 |
| 0x10001f90 | 32 | `GAME_DATE` scalar deleting destructor (1-slot vtable) | `??_GGAME_DATE@@UAEPAXI@Z` | 100 |
| 0x10001fb0 | 192 | `PLAYER::PLAYER` - construct `GAME_DATE` at `+0xB0`, zero fields | `??0PLAYER@@QAE@XZ` | 100 |
| 0x10002070 | 42 | `PLAYER` scalar deleting destructor | `??_EPLAYER@@UAEPAXI@Z` | 100 |

Three translation units (`0x0b/8447` x3): `DEMOLOGIC.cpp` (Entity stubs,
export, DllMain and DEMOLOGIC), `SHIP.cpp` (GAME_DATE + PLAYER)
and `DEMOLOGIC_TU3.cpp` (empty, keeps the module-object count at three).
The reference's two adjacent vtable pairs are merged by IDA into 18-entry /
10-entry super-tables; the real tables are:
- `0x100090c0` **Entity**, 9 slots.
- `0x100090e4` **DEMOLOGIC**, 9 slots.
- `0x10009110` **GAME_DATE**, 1 slot (scalar deleting destructor).
- `0x10009114` **PLAYER**, 9 slots.

`DEMOLOGIC` overrides Init, f2 (returns 1), Execute, Realize,
ProcessMessage(dword,dword,dword) and ProcessMessage(LPBYTE); slots 7/8 are
the folded Entity LoadState/CreateState return-0 bodies. `PLAYER` only supplies
its scalar deleting destructor and inherits Entity defaults; `GAME_DATE` has a
1-slot vtable with its scalar deleting destructor.

## Object layouts

`DEMOLOGIC` (0x278 bytes):

```
+0x000 vptr
+0x004 dword m_id             passed to v62/SetWatcher in Init
+0x00C dword m_flags          set to 1 by Init
+0x084 VAPI *m_api
+0x088 SERVICE *m_renderService    v59(v50(2)); v15(0.05f)
+0x08C dword m_camera         v35("camera_follow", 0x200, 0)
+0x090 dword unk_90           zeroed in Init/Cleanup
+0x094 void *unk_94           operator delete'd in Cleanup if set
+0x098 dword m_viewHandle     result of v68(view)
+0x09C long m_shipCount       signed
+0x0A0 PLAYER *m_ships[32]
+0x120 long m_shipIds[32]     initialised -1
+0x1A0 long m_islandCount
+0x1A4 long m_islandIds[16]   initialised -1
+0x1E4 long m_modelCount
+0x1E8 long m_modelIds[32]    initialised -1
+0x268 long m_touchPending    set by Load, consumed by Execute
+0x26C long m_elapsed         delta accumulator (signed)
+0x270 long m_duration        timer (Init default 0x4E20, Load reads it)
+0x274 long m_titleId         "title" handle, init -1
```

The view descriptor passed to `v68` is the canonical 0x61-byte
`ENGINE_CAMERA_RECORD`: `m_flags=0x0D` at `+0x00`, `m_entityA=m_camera` at
`+0x08`, `m_entityB=-1` at `+0x0C`, `m_fov=1.2f` at `+0x10`,
`m_rect.left=0` at `+0x30`, `m_rect.top=17*size[1]/100` at `+0x34`,
`m_rect.right=size[0]` at `+0x38`, `m_rect.bottom=size[1]-top` at `+0x3C`;
other fields are left unset. `size` is `long size[6]` from `v29`, with
`size[3..5]=0`.

A `.dem` record is 0x70 bytes: `dword type` at `+0x00`, `char name[0x40]` at
`+0x04`, six floats at `+0x44..+0x5B`, 12 unused bytes at `+0x5C`, a `flag`
byte at `+0x68`, 7 bytes tail padding.

`GAME_DATE` (0x78 bytes, placed at `PLAYER+0xB0`):

```
+0x00 vptr (1-slot vtable)
+0x04 dword[6] = { 60000, 60, 24, 31, 12, -1 }
+0x1C dword[6] = { 0, 1, 0, 1, 1, 0 }
+0x34 dword[6] = { 0, 0, 0, 0, 0, 0 }
+0x4C float = 1.0f
+0x50 dword = -1
+0x54 dword = 0
+0x58 dword = 0
+0x5C..0x77 uninitialised tail
```

`PLAYER` (0xA60 bytes, attached to a ship entity at `+0x50`):

```
+0x000 vptr (PLAYER)
+0x084 dword 3000
+0x088 dword 0
+0x08C zeroed 0x20 bytes
+0x0B0 GAME_DATE (0x78)
+0x128 dword 0
+0x12C zeroed 0x20 bytes
+0x178..0x4AF zeroed 0x338 bytes (Load writes the ship id at +0x1BC)
+0x4B0..0x4D3 zeroed 0x24 bytes
+0x4D4..0x7C3 zeroed 0x2F0 bytes
+0x4F8 char ship m_ship.m_model (strcpy from record)
+0x518 dword 100
+0x51C dword 100
+0x520 float 1.0f
+0x7EC..0x83B zeroed 0x50 bytes
+0x83C..0xA3B zeroed 0x200 bytes
+0xA3C dword[7] zeroed then +0xA3C = -1
+0xA58, +0xA5C = 0
+0x1CC = 1
```

## Interface slots used

| offset | slot | use |
|---|---|---|
| VAPI 0x018 | v06 | `v06(1, name)` model load in Load (returns handle) |
| VAPI 0x074 | v29 | screen size `long size[6]` in Init |
| VAPI 0x08C | v35 | create entity `(name, flags, 0)` |
| VAPI 0x094 | v37 | release handle |
| VAPI 0x0A0 | v40 | resolve handle to entity pointer |
| VAPI 0x0A8 | v42 | lookup handle by `(name, 0)` |
| VAPI 0x0B8 | event | cdecl variadic event `(api, cmd, target, id, fmt, ...)`; also called on the object from `v60(-1)` |
| VAPI 0x0C8 | v50 | context kind 2 |
| VAPI 0x0EC | v59 | context object -> `SERVICE *` |
| VAPI 0x0F0 | v60 | `v60(-1)` event interface object (used in ProcessMessage(dword,dword,dword) and Execute) |
| VAPI 0x0F8 | v62 | `v62(1, m_id, 0)` Init / `v62(0, m_camera, 0)` Load |
| VAPI 0x110 | v68 | submit view descriptor; returns `m_viewHandle` |
| VAPI 0x14C | v83 | `v83(handle)` cleanup call (vapi.h declaration updated to take one dword) |
| SERVICE 0x03C | v15 | `v15(0.05f)` in Init |
| SERVICE 0x04C | v19 | model `(handle, float *b, float *a)` returning double, stored to `+0x134` |

CRT calls used by `Load`: `ifstream` construction with
`ios::nocreate | ios::binary`, `filebuf::openprot` (read from the CRT global at
`0x1000953c`), `istream::read`, `peek`, `seekg(marker, ios::cur)`,
`ifstream::close`, `_strcmpi`, `strrchr`, `operator new/delete`. `strcpy`,
`strcat`, `strlen` and `memcpy` are inlined by VC6. `filebuf::openprot` is annotated as a `GLOBAL` at reference `0x1000953c`
(named `filebuf::openprot`, which is the PDB `S_GDATA32` friendly name) and
matches; `__pRawDllMain` is annotated at reference `0x1000c3f4` and matches.

## Behaviour

- **CreateEntity** (`0x10001050`): `operator new(0x278)`, null check, store the
  DEMOLOGIC vtable only (no constructor output).
- **DllMain** (`0x100010a0`): `return TRUE`. The reference imports **no**
  `DisableThreadLibraryCalls`, so this is a module-defined DllMain, unlike
  TOUCH's CRT default object; it sits between the scalar deleting destructor
  and Init in `.text`.
- **DEMOLOGIC::Init** (`0x100010b0`): stores api, resolves `v59(v50(2))` and
  calls `v15(0.05f)`; `v62(1, m_id, 0)`; `m_flags=1`; clears 32 `m_ships` to 0 and
  32 `m_shipIds` to -1, 16 `m_islandIds` to -1, 32 `m_modelIds` to -1; resets
  counts/timer (`m_duration=0x4E20`); creates `camera_follow` with flags 0x200;
  zeroes `unk_90/unk_94`; gets screen size via `v29(size)`, sets `size[3..5]=0`;
  fills the view descriptor and stores `m_viewHandle=v68(&view)`; returns 1.
- **Destructor** (`0x10001240`): writes DEMOLOGIC vptr, calls Cleanup, then for
  each of `"coordinator"`, `"touch"`, `"sea"`, `"sky"`, `"sun"` looks up via
  `v42(name,0)` and if handle >=0 releases via `v37`; restores Entity vptr.
- **Cleanup** (`0x10001ca0`): for each ship: resolve via `v40(id)`, if found
  clear entity `+0x50`; `v83(id)`; `v37(id)`; if `m_ships[i]` delete it
  (virtual scalar deleting dtor) and clear pointer; set id -1. Clears
  `m_shipCount`. For each island: `v83(id)`, `v37(id)`, id=-1; clears count.
  For each model: `v37(id)`, id=-1; clears count. Releases `m_titleId` if >=0
  and sets -1. `operator delete(m_94)` if set, then `m_90=0`.
- **f2** (`0x10001070`): returns 1; ICF-folded with Entity::Init (same
  6-byte body in the reference; our inline `f2` gives the PDB survivor
  `?f2@DEMOLOGIC@@UAEKK@Z` used by both tables).
- **Realize** (`0x10001df0`): returns 1 (`mov eax,1; ret 8`).
- **ProcessMessage(dword,dword,dword)** (`0x10001320`): returns 1 always; when args are `(0x100, 0x1B)`,
  gets `ev = v60(-1)` and if non-null sends event `(ev, 0xBB9, 5, 0, "ss",
  strlen("menu")+1, "menu", strlen(" ")+1, " ")`. The early return block at
  `0x10001392` is the shared tail of this body (IDA listed it as a separate
  8-byte body `_DllMain@12_0`).
- **ProcessMessage(LPBYTE)** (`0x100013a0`): copies `MESSAGE_HEAD`; if `type==0x0E`
  copies `message->reserved` bytes from `message->argument` into a 0x40-byte
  local buffer and calls `Load(buffer)`; returns 1.
- **Execute** (`0x10001e00`): `m_elapsed += delta`; if `m_touchPending` is set,
  clears it, resolves `"touch"` and sets entity `+0x18=1`, then does the same
  for every ship id in `m_shipIds[0..m_shipCount)`; if `m_elapsed > m_duration`,
  gets `ev=v60(-1)` and sends the same `(0xBB9, 5, 0, "ss", ...)` event as
  ProcessMessage(dword,dword,dword); returns 1.
- **Load** (`0x10001400`):
  - clears `m_elapsed`, calls `v62(0, m_camera, 0)`;
  - builds `"Resource\\Desc\\" + name`, checks extension with `strrchr` /
    `_strcmpi(".dem")` (returns 0 if a different extension), appends `".dem"`
    when there is no dot;
  - opens `ifstream(Str, ios::nocreate | ios::binary, filebuf::openprot)`;
    if state has bits 6, destroys stream and returns 0;
  - reads 4-byte version; only version 1 proceeds; otherwise returns 1 after
    stream destruction;
  - resolves/creates coordinator (v42 then v35 fallback), removes an existing
    touch via v42/v37, creates `"touch"` flags 5, creates `"sea"` flags 0x20
    and `"sky"` flags 4 if missing, resolves/creates `"sun"` flags 5;
  - sets touch entity `+0x18=0`; reads 4-byte marker; if 4 reads float and
    sends `(m_api, 0x0E, sunId, 0, "ffl", (double)value, 0, 0, -1)` to the
    sun handle, else `seekg(marker, cur)`;
  - resolves sun and calls `sunEntity->Realize(1, 0)`; resolves coordinator
    and calls `coordinatorEntity->Execute(1)`;
  - reads marker2; if 4 reads timer into `m_duration`, else seekg; reads and
    discards 4 bytes (`unused`); reads count;
  - for each record while `loop < count` and `peek() != -1`: reads 0x70 bytes:
    - type 1 (ship): `v35("Ship",4,0)`; if id>=0 stores in `m_shipIds[m_shipCount]`,
      resolves entity via v40, copies 6 floats to entity `+0x140..+0x154`, sets
      entity `+0x18=0`; `new PLAYER`; stores ship id in `m_profile.m_nodeHandle`,
      logic pointer in `m_ships[m_shipCount]`; strcpy name to `m_ship.m_model`;
      sets `+0x518=100`, `+0x51C=100`, `+0x520=1.0f`; attaches logic at ship
      entity `+0x50`; `double value = (flag & 1) ? 0.1f : 0.0f`; sends
      `(m_api, 0x0E, shipId, 0, "f", value)`; increments `m_shipCount`.
    - type 3 (island): `v35("island",2,0)`; stores in `m_islandIds[m_islandCount]`;
      sends `(m_api, 0x0E, islandId, 0, "s", strlen(name), name)`; resolves via
      v40 and if found copies 6 floats to `+0x140..+0x154`, increments count.
    - type 0 (model): `v35("model",3,0)`; stores in `m_modelIds[m_modelCount]`;
      resolves via v40; if found `handle = v06(1, name)`, sets model `+0x0C |=
      0x402`, `+0x10=handle`, calls `m_renderService->v19(handle, (float*)(+0x11C),
      (float*)(+0x110))` and stores double as float at `+0x134`; zeroes
      `+0x128..+0x130`; copies 6 floats to `+0x140..+0x154`; increments count.
    - type 2 (camera): sends `(m_api, 0x0E, m_camera, 0, "ffffff",` six doubles
      from `rec.f[0..5])`.
  - closes stream; resolves `"touch"` via v42/v40; repeats 40 times: for each
    ship id resolve entity, call slot 3 `Execute(50)`, copy the raw
    `SHIP_STATE::m_pos.y` bits (`+0x180`) to `GAME_ENTITY::m_bits[1]` (`+0x144`);
  - creates `"title"` flags 0x200 into `m_titleId`; sets `m_touchPending=1`; returns 1.
- **GAME_DATE ctor** (`0x10001f00`): three `rep stosd` memsets of six dwords
  (`m_time`, `m_divisors`, `m_resets`), then field stores as listed above;
  returns `this`.
- **PLAYER ctor** (`0x10001fb0`): sets Entity vptr, constructs `GAME_DATE` at
  +0xB0, sets PLAYER vptr, performs the listed `rep stosd` zeroing in the
  reference order, sets `m_nextRank=3000`, `m_profile.m_rankNum=1`,
  `m_slotBlock.m_slot=-1`.

## Flags, toolchain and string pooling

Reference `.data` has separate copies of repeated literals (`"coordinator"`,
`"touch"`, `"menu"`, `" "`, `"ss"`, `"sun"`, `"sea"`, `"sky"`, `".dem"`),
each 4-byte aligned, so `/O2`'s `/Gf` pooling saturates them. The target uses
the explicit `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` set (same as
SPYGLASS/Tornado), which disables `/Gf` while keeping the other `/O2`
optimizations. `/Ow` was added to this target's cflags; it raises
`DEMOLOGIC::Init` and `Load` and brings the module code to the reference layout. Our `.data` literal block contains the same bytes/strings but
starts with the destructor's `"coordinator"` (our source defines the
destructor before Init; the reference orders Init first in `.text`), and is
0xb8 bytes shorter overall from missing CRT closure objects.

The reference toolchain fingerprint is SP3: `CL.EXE` 12.00.8168, `C1`/`C1XX`
12.00.8472, `C2` 12.00.8447, LINK 6.00.8447, RTM `VC98\LIB`, `/ML /GX-`. Rich
has 3 module objects (`0x0b/8447` x3) matching ours; the CRT/MS format
differences are `LIB-DIFF` (`0x606c7` product 6 build 1735 x1, `0xc1c7b`
product 12 build 7291 x1, product 19 `0x131f62` 5/3, product 14 `0xe1c83`
15/14, product 1 50/49).

## Residues

1. **`DEMOLOGIC::Init` 96.00.** Every call, value, field offset and store is
   present, and the body is 100 instructions like the reference. The source
   zeros `screenSize[3..5]` with `memset(&screenSize[3], 0, 12)` and assigns
   `view.left = screenSize[3]`; the prefix through
   `mov [view+0x10],0x3f99999a` matches exactly. The remaining difference is a
   single VC6 zero-constant/temp split in the tail: the reference keeps `edi`
   for all three `screenSize[3..5]` stores and copies `mov eax,edi` for
   `view.left`; our source forwards the memset zero to `screenSize[3]` and
   `view.left` in `eax`, so `screenSize[3]` stores from `eax` later (at
   `[esp+0x18]`) while `screenSize[4]/[5]` store from `edi`, shifting two
   stores by one slot. Clean source-order, type/union, aggregate/RECT copy,
   identity-expression, split/larger memset, helper/loop and target-flag
   permutations all cap at 29/35 tail instructions (96.00%); replacing the
   `memset` with explicit zero stores or making `view.m_rect.left` a literal
   drops the row to ~90.5-90.9, while a separate `viewLeft` local compiles
   identically. The same split appears in `SEA_SECTOR::Init` (`edx`/`ecx`);
   synthetic temp arrays can reproduce the topology but not cleanly, so they
   were not used.
2. **CRT closure / Rich / sections.** `LIB-DIFF` from missing CRT/MASM
   members pulled by the statically linked iostream/ifstream closure; `.text`
   `0x7be6` accepted/analysis against `0x7bf6` (0x10 short), `.rdata` `0xd12`
   accepted / `0xd32` analysis against `0xd32`, `.data` `0x2340` against
   `0x23f8`, `.reloc` `0xa24` against `0xa6e`, `.rsrc` `0x7f8` matches
   (2040 B). The reference `.data` has 2
   extra CRT objects worth of data/relocs and the module literal block begins
   at `0x1000a040` with `"camera_follow"`; our module literals are present but
   ordered by our source definition order starting with the destructor's
   `"coordinator"`.
3. **Folded names and vtables.** `Entity::Init` and `DEMOLOGIC::f2` are
   ICF-folded at `0x10001070`; the survivor public is
   `?f2@DEMOLOGIC@@UAEKK@Z` (defining `f2` inline in the class makes
   VC6 select that COMDAT symbol). Scalar deleting destructor aliases:
   reccmp's PDB reader resolves `0x10001080` as
   `??_GDEMOLOGIC@@UAEPAXI@Z` and `0x10001f90` as
   `??_GGAME_DATE@@UAEPAXI@Z` (the opposite aliases exist at the same
   addresses in the PDB); the catalogue uses the resolvable names. The
   four VTABLE markers use the real table starts (`Entity`, `DEMOLOGIC`,
   `GAME_DATE`, `PLAYER`); IDA's merged super-tables are just adjacent tables.
4. **Custom DllMain.** The reference links a module-defined `_DllMain@12`
   that returns TRUE and has no `DisableThreadLibraryCalls` import; it is
   kept in `DEMOLOGIC.cpp`. This is the oracle-specific exception to the
   TOUCH default-DllMain gotcha, verified by `DllEntryPoint` calling
   `0x100010a0` and by the import table.

## Audit

`blindspots --module DemoLogic`: 249 reference procedures (dump), 32 annotated
at start, 0 interior-only, documented-unannotated 0, `gap-unexplained` 2
(**0 with non-padding bytes**), 0 strong structure-only starts, 1 outside-IDA
start (0 strong, CRT `0x100059b8`), Ghidra 210 / 209 same-start, 40 IDA-only,
0 Ghidra-only. `structure_audit --module DemoLogic`: no unexplained span in
the module range `0x10001000..0x1000209f`; every span in the range is
`padding` or `data`. The first unexplained span starts at `0x10002138`
(CRT); global class totals are `padding=1103B/23s`, `data=61B/3s`,
`code=27B/1s` (the single CRT code span starts at `0x10005e31`),
`unclassified=64B/8s`. `rtti_unmarked` lists CRT RTTI names
(`filebuf`, `streambuf`, `type_info`) from the statically linked iostream
library, not module RTTI. All 20 module bodies carry `FUNCTION` markers on
their real starts. `_srand` is not a module row in this target.

## Gotchas

- **The compiler emits 4 pushes for `ifstream(Str, ios::nocreate |
  ios::binary, filebuf::openprot)`**: the source 3-arg constructor call is
  preceded by an implicit codegen push of `1`; the generated call at
  `0x100014f8` matches the reference byte-for-byte (including
  `mov eax,[filebuf::openprot]`). Do not "simplify" it to a literal openmode.
- **Event trailing arguments matter.** The sun event format `"ffl"` carries
  one double plus **three** trailing dwords `0, 0, -1` (`add esp,0x28`);
  camera `"ffffff"` carries six doubles (`add esp,0x44`); ship `"f"` carries
  one double (`add esp,0x1C`); island `"s"` carries `strlen(name)` (no NUL)
  as the length; ProcessMessage(dword,dword,dword)/Execute `"ss"` carry
  `strlen(literal)+1` lengths.
- **`m_elapsed`/`m_duration` comparisons are signed** (`long`, `jle/jge`), and the
  40-round settle loop calls ship `Execute(50)` and copies
  `SHIP_STATE::m_pos.y` bits -> `GAME_ENTITY::m_bits[1]` after each call.
- **`Load` uses `v62(0, m_camera, 0)` and resets `m_elapsed=0` before path
  building**, then creates/removes `"touch"`, `"sea"`, `"sky"`, `"sun"` as
  listed; do not reorder the `touch` removal (`v42` twice then `v37`) or the
  sun/coordinator Realize/Execute calls.
- **`Load` source forms that reproduce the reference codegen**: declare
  `float sunValue` outside the `marker` else-block (the outer `if (version==1)`
  block or function scope gives the reference 10-slot frame with the round
  counter slot separate); write the `touch` cleanup as nested
  `DeleteEntity(FindEntityByName("touch", 0))` and touch-active assignment as
  a direct casted expression (locals there change the global register
  allocation); use `if (marker != 4) seekg... else ...` for both markers; and
  clear `model->unk_128` with `memset(&model->unk_128, 0, sizeof(...))` rather
  than three stores.
- **The 0x10001392 block is the shared tail of
  `DEMOLOGIC::ProcessMessage(dword,dword,dword)`**, not a separate function;
  the catalogue keeps one 0x10001320 row.
- **`vapi.h` v83 must take a dword**: Cleanup calls `v83(id)` through offset
  `0x14C`; the declaration was updated from `v83()` to `v83(dword)`, which
  changes no layout and is used only by this target.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__ftol` (`ftol.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. Current `.text` is `0x7be6` accepted/analysis vs ref
`0x7bf6` (0x10 short); the missing-member scan reports no reference code member absent from
ours; imports are unchanged.
The two missing `.rsrc` dialog resources (IDs 101, 103, 105, 106, 107, lang 1049) are now built from `sd1_source/DemoLogic/DemoLogic.rc`; `.rsrc` is byte-identical to the reference (2040 B) and the Rich `0x606c7` entry is restored. Rich verdict remains `LIB-DIFF` only for the `0xc1c7b` alias and import/LNK closure counts.

## Shared 0xA60 PLAYER and GAME_DATE canonicalization (2026-12-28)

`DEMOLOGIC_SHIP` was replaced by the canonical `COMMON_H` `PLAYER` class and
`DEMOLOGIC_INNER` by the canonical `GAME_DATE` calendar block inside `PLAYER`
(the 0x1C tail is `PLAYER_TIME_TAIL`). The module still defines
`GAME_DATE::GAME_DATE` and `PLAYER::PLAYER` locally with the same constructor,
destructor and vtable rows as the former `DEMOLOGIC_INNER`/`DEMOLOGIC_SHIP`
classes; `DEMOLOGIC.cpp` maps the ship/body fields to `PLAYER` subrecords.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `DEMOLOGIC.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Style-rule audit (DemoLogic)

- Tree state: branch `main`, HEAD `5d6164e5`; unstaged batch S-4 edits (SM-07).
- Scanner: `python tools\recon\style_rules_scan.py --module DemoLogic --include-exempt --json %TEMP%\opencode\style-audit-after-s4.json`
- Summary: before candidate=2 (r2 1, r6 1) -> after candidate=1 (r6 1); fixed 1, retained documented exception 1. Final global scan candidate 413; DemoLogic candidate 1.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1 | 0 | 0 | - | - |
| 2 dummy/volatile | 1 | 1 | fixed 1 | `DEMOLOGIC.cpp:325` removed `(void)` from the real touch-resolution call `m_api->GetEntity(m_api->FindEntityByName("touch", 0));` |
| 3-5 | 0 | 0 | - | - |
| 6 names | 1 | 1 | exception 1 | `DEMOLOGIC.h:46` inline virtual slot 2 `?f2@DEMOLOGIC@@UAEKK@Z` (`reccmp/annotations/DemoLogic.cpp:12-15`, vtable `0x100090e4`) |
| 7-8 | 0 | 0 | - | - |

- Retained exceptions (documented in 8.63): `DEMOLOGIC.h:46` `f2` virtual slot placeholder.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `DEMOLOGIC.h` unchanged and included only by DemoLogic sources; only DemoLogic rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x7be6` bytes on both sides.
  - reccmp --nolib: 20/20 implemented, Accuracy/Progress 99.80% (baseline `DEMOLOGIC::Init` 96.00 residue unchanged).
  - datacmp: 2 variables, 0 issues; verexp: empty; reccmp-vtable: 4/4 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none new.

## Original bug fixes (2027-01-02)

- #270: Check pData for null in ProcessMessage, clamp copied payload length to loadName capacity and force NUL termination before Load.
- #271: Move the ship `memcpy` inside the existing `if (ship)` guard in Load's round loop.
- #272: Validate record count/short reads, zero records before reading, force record names NUL-terminated, enforce ship/island/model capacities, and bounded-copy `record.name` into PLAYER_SHIP::m_model.
- #273: Add constructor initializing m_api/service/counts/handles; check api and GetService in Init; guard Cleanup/destructor against null m_api; check touch entity lookups in Load and Execute.
- #405: Check `new PLAYER` result before writing profile/ship fields and assigning owner; store null slot and continue safely on OOM.
