# MODEL - first round record

Status: **CLOSED** (2026-12-22). 15 module functions, all implemented and
matched; `reccmp --nolib` Accuracy **100.00%** / Progress **100.00%**,
Implemented 15/15. All 15 rows are raw 100. `datacmp` 0 issues; `verexp` empty;
all three vtables 100; `.text`/`.rdata`/`.data`/`.reloc` equal the reference;
Rich identical including counts (`COMPILER-MATCH`); audit clean. Target flag
`/Ow`.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 15/15 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | `0x4382` on both sides |
| `.rdata` / `.data` / `.reloc` | identical (`0x88e` / `0xd00` / `0x558`) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flag `/Ow`; Rich identical including counts (39 / 1 / 45 / 3 / **2** / 9 / 3) |
| structure audit | `gap-unexplained` 0, 0 strong structure-only starts; every span in the module range is a body, the only `code` span is `__local_unwind2` in the CRT |

## Inventory

`python tools/recon/ref_inventory.py --target MODEL`: 123 bodies, **15 module**,
108 library, **0 unknown**; export `0x10001130`. IDA 123 / Ghidra 102,
crosscheck ok (22 IDA-only).

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `GAME_ENTITY` constructor (69 B) | `??0GAME_ENTITY@@QAE@XZ` | 100 |
| 0x10001050 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001060 | `ret 8`, returns 0 (folded Entity Realize) | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001070 | `ret 4`, returns 0 (folded Entity ProcessMessage) | `?Execute@Entity@@UAEJK@Z` | 100 |
| 0x10001080 | `ret 0Ch` (folded Entity ProcessMessage) | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001090 | `m_flags = 0x10; return 1` | `?Init@GAME_ENTITY@@UAEHPAX@Z` | 100 |
| 0x100010a0 | six dwords into `+0x140` | `?SetAllValues@GAME_ENTITY@@UAEKMMMMMM@Z` | 100 |
| 0x100010f0 | `m_pos[index] = value` | `?SetValue@GAME_ENTITY@@UAEKKM@Z` | 100 |
| 0x10001110 | `ret 4`, returns 0 (folded) | `?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z` | 100 |
| 0x10001120 | `mov eax,1; ret 8` | `?Realize@GAME_ENTITY@@UAEJKJ@Z` | 100 |
| 0x10001130 | `CreateEntity` (`new 0x160`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001160 | deleting destructor (32 B) | `??_EGAME_ENTITY@@UAEPAXI@Z` | 100 |
| 0x10001180 | `Init` (79 B) | `?Init@MODEL@@UAEHPAX@Z` | 100 |
| 0x100011d0 | `ProcessMessage` (347 B) | `?ProcessMessage@MODEL@@UAEJPAE@Z` | 100 |
| 0x10001330 | `m_api = state; return 0` | `?CreateState@MODEL@@UAEKKK@Z` | 100 |

Report display rows are `GAME_ENTITY::GAME_ENTITY` (0x10001000),
`Entity::Init` (0x10001050), `Entity::Realize` (0x10001060),
`Entity::ProcessMessage(unsigned long)` (0x10001070), `Entity::ProcessMessage
(unsigned long, unsigned long, unsigned long)` (0x10001080),
`GAME_ENTITY::Init`/`SetAllValues`/`SetValue`/`ProcessMessage`/`Realize`
(0x10001090..0x10001120), `CreateEntity` (0x10001130), `MODEL::`scalar
deleting destructor'` (0x10001160), `MODEL::Init` (0x10001180),
`MODEL::ProcessMessage` (0x100011d0) and `MODEL::CreateState` (0x10001330).

Vtables: **0x10006098** `GAME_ENTITY` (11 slots), **0x100060c4** `Entity`
(9 slots), **0x100060e8** `MODEL` (11 slots). The factory constructs
`GAME_ENTITY` out of line (`0x10001000`), then overwrites the vptr with the
`MODEL` table, so the class chain is `Entity` (9 slots) <- `GAME_ENTITY` (adds
`SetValue` and `SetAllValues`) <- `MODEL` (overrides `Init`, `ProcessMessage`,
`CreateState`). `GAME_ENTITY::GAME_ENTITY` stores only its own vptr: VC6 drops the
`Entity` vptr store because the derived constructor overwrites it immediately.

## Contract facts

- **Object 0x160.** `+0x04` id (message source), `+0x08`, `+0x0C` flags
  (`0x02` attached, `0x10` base init, `0x18` |=), `+0x10` handle (`-1`),
  `+0x14`, `+0x18` = 1, `+0x34` level/index, `+0x84` zeroed `0x40`,
  `+0x104` zeroed `0x0C`, `+0x110`/`+0x11C`/`+0x128` three float[3],
  `+0x134` float, `+0x140`/`+0x14C` two float[3] (the `SetAllValues`/`SetValue`
  store), `+0x158` `VAPI *` (written by `Init` and by `CreateState`), `+0x15C`
  service.
- **`Init`** is `m_api = api; if (!api) return 0; m_service =
  api->GetService(api->GetLayerId(), 2); if (!m_service) return 0; m_flags |=
  0x18; return 1`.
  The first call goes through the parameter, the second re-loads the member, so
  the source must store the parameter before the second call (the compiler does
  not CSE them). `LoadResourceByName`/`ReleaseGeometryRecord` in `vapi.h` and
  `GetBounds` in `service.h` got their real signatures here.
- **Message types** are `0x1A` and `0x1B` (checked on `head.type`, +0x04), not
  commands: `0x1A` releases the previous handle, takes a new one with
  `LoadResourceByName(1, (const char *)cursor.words)`, stores
  `GetBounds(m_handle, m_boundsB, m_boundsA)` into `+0x134` and zeroes `+0x128`;
  a negative handle returns `-1`. `0x1B` copies the message's two float[3]
  blocks `+0x14`/`+0x24` into `+0x140`/`+0x14C`. Any other type forwards the
  message to `GetEntity(m_linkId)` with `head.source = head.command = m_id`
  (loaded once).
- **Two module objects, one source.** `.text`, `.rdata` and `.data` are exactly
  reproduced by `MODEL.cpp` plus the shared headers; the second `0x0b/8447`
  object therefore contributes no code and no data (`MODEL_TU2.cpp` holds that
  empty object: the Rich table and the section sizes both require it).
- **No `RECT_F` here.** Unlike the WS_* modules, MODEL has no rectangle body in
  `.text`, so the second unit is not `RECT_F.cpp` (adding it grows `.rdata` and
  `.data` and breaks the section parity).

## Residues

None. `ProcessMessage` is raw 100 (2026-12-22) with the typed
`MODEL_MESSAGE_CURSOR` union and target flag `/Ow`; `Init` uses both helpers
through `m_api`, matching the reference `edi` vtable call. `GetBounds` uses the
shared `(dword handle, float *outA, float *outB)` signature directly, so the
`0x1A` success block keeps `m_handle` in `eax` and schedules the two bound
pointers in the reference order.

## The ProcessMessage shape

The reference body uses a **typed cursor declared before the head copy and
mutating**:

```c
MODEL_MESSAGE_CURSOR cursor = { &((MESSAGE_CURSOR *)pData)->payload.word.word0 }; // message + 0x10
MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

switch (head.type) {
case 0x1A:
    cursor.words += 2;           // &pos.y, scheduled before the handle test
    ...
    LoadResourceByName(1, (const char *)cursor.words);
case 0x1B:
    cursor.words += 1;           // points at pos.x
    m_pos.x = cursor.floats[0];
    m_pos.y = cursor.floats[1];
    m_pos.z = cursor.floats[2];
    cursor.words += 4;           // points at dir.x
    m_dir.x = cursor.floats[0];
    ...
}
```

Facts that make the match:

- **Cursor, not cast.** The typed cursor (`dword *words` / `float *floats`)
  forces VC6 to keep `message + 0x10` in `edi`; the struct-pointer form
  rematerialises offsets and drops `ebx`/`edi`, costing 30 points.
- **Increment placement.** The first `cursor.words += 1` must precede the
  `m_pos` reads and `cursor.words += 4` follow them; otherwise VC6 folds both
  into one `add edi,0x14` instead of the reference's `add edi,4` +
  `add edi,0x10`. The same applies to `cursor.words += 2` in case `0x1A`: it
  must precede the handle check so `add edi,8` is scheduled before the
  `test/jl`, not just before the `v06` push.
- **Guard clauses, not nesting.** `if (m_linkId < 0) return 0;`, then the
  body, then `if (!targetEntity) return 0;` reproduces the `jge`-over-the-return
  layout.
- **Target flag `/Ow`** aligns the schedule (`head.source`/`head.command`
  stores and the shared epilogues); without it the same body falls to 0.91.

With the cursor and `/Ow` the register allocation is identical (`message` in
`ebx`, payload in `edi`) and all 347 bytes match.

## ICF naming

The catalogue uses the folded/public names exposed by our analysis PDB:
`?Execute@Entity@@UAEJK@Z` at `0x10001070` (report row
`Entity::ProcessMessage(unsigned long)`), `?Realize@Entity@@UAEJKJ@Z` at
`0x10001060`, `?ProcessMessage@Entity@@UAEJKKK@Z` at `0x10001080`,
`?ProcessMessage@GAME_ENTITY@@UAEJPAE@Z` at `0x10001110` (report row
`GAME_ENTITY::ProcessMessage`) and `??_EGAME_ENTITY@@UAEPAXI@Z` at
`0x10001160` (report row `MODEL::`scalar deleting destructor'`). A rebuild can
pick another public name for a folded body, so re-check `dumpbin`-visible
publics (or the report rows) after any source change that reorders COMDATs.

- All vectors use the original common `CVECTOR` (`COMMON_H/cvector.h`);
  `SetAllValues` takes float parameters with direct `x/y/z` stores and
  `SetValue` indexes `v[3]`.

## Batch G message cursor / codegen cleanup (2026-12-30)

Reccmp --nolib: MODEL: acc 100.00->99.74 (d=-0.26) rows=18->18 fc=15->15 changed=1
Changed rows (compiler scheduling / register / stack-frame tie-breaks from the typed cursor or field API; bodies verified functionally identical):
- 0x100011d0 match MODEL::ProcessMessage:1.0000->MODEL::ProcessMessage:0.9609

## Batch G regression closure (2026-12-30)

Reccmp --nolib: Accuracy **100.00%**, Progress **100.00%**, Implemented **15/15**; rows vs `baseline-batchG`: no score regression.
- `MODEL::ProcessMessage` restored by the typed cursor pointer/index forms; row matches baseline.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `MODEL.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Original bug fixes (2027-01-02)

- #41: verified target list setup never reads an unwritten slot; regression test captures QueryCollision filter for state bit 0 clear and set.
- #152: Initialize `m_flags` in the module's GAME_ENTITY constructor so `MODEL::Init` `m_flags |= 0x18` starts from zero instead of heap garbage.
- `GAME_ENTITY::SetValue` bounds component index before writing `m_pos`/`m_value` (#244).
