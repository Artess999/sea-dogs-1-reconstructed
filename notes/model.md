# MODEL - first round record

Status: **IN PROGRESS** (2026-12-13). 15 module functions, all implemented,
Accuracy **99.50%**, Progress **99.50%**, Implemented 15/15. `datacmp` 0 issues;
`verexp` empty; all three vtables 100; Rich set identical including counts
(`COMPILER-MATCH`). Fourteen rows are exact. Residue: `ProcessMessage` 0.9255.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.50%**, Progress **99.50%**, Implemented 15/15 |
| `datacmp --all` | 0 variables, 0 issues |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | ours `0x4362`, reference `0x4382` (stub order/padding only) |
| `.rdata` / `.data` / `.reloc` | identical (`0x88e` / `0xd00` / `0x558`) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; Rich identical including counts (39 / 1 / 45 / 3 / **2** / 9 / 3) |
| structure audit | `gap-unexplained` 0, 0 strong structure-only starts; every span in the module range is a body, the only `code` span is `__local_unwind2` in the CRT |

## Inventory

`python tools/recon/ref_inventory.py --target MODEL`: 123 bodies, **15 module**,
108 library, **0 unknown**; export `0x10001130`. IDA 123 / Ghidra 102,
crosscheck ok (22 IDA-only).

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `MODEL_BASE` constructor (69 B) | `??0MODEL_BASE@@QAE@XZ` | 100 |
| 0x10001050 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001060 | `ret 8`, returns 0 (folded) | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x10001070 | `ret 4`, returns 0 (folded) | `?Realize@Entity@@UAEKK@Z` | 100 |
| 0x10001080 | `ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001090 | `m_flags = 0x10; return 1` | `?Init@MODEL_BASE@@UAEKPAX@Z` | 100 |
| 0x100010a0 | six dwords into `+0x140` | `?Set6@MODEL_BASE@@UAEKKKKKKK@Z` | 100 |
| 0x100010f0 | `m_pos[index] = value` | `?SetValue@MODEL_BASE@@UAEKKM@Z` | 100 |
| 0x10001110 | `ret 4`, returns 0 (folded) | `?ProcessMessage@MODEL_BASE@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x10001120 | `mov eax,1; ret 8` | `?f4@MODEL_BASE@@UAEKKK@Z` | 100 |
| 0x10001130 | `CreateEntity` (`new 0x160`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001160 | deleting destructor (32 B) | `??_GMODEL_BASE@@UAEPAXI@Z` | 100 |
| 0x10001180 | `Init` (79 B) | `?Init@MODEL@@UAEKPAX@Z` | 100 |
| 0x100011d0 | `ProcessMessage` (347 B) | `?ProcessMessage@MODEL@@UAEKPAUMESSAGE@@@Z` | 92.55 |
| 0x10001330 | `m_158 = state; return 0` | `?CreateState@MODEL@@UAEKKK@Z` | 100 |

Vtables: **0x10006098** `MODEL_BASE` (11 slots), **0x100060c4** `Entity`
(9 slots), **0x100060e8** `MODEL` (11 slots). The factory constructs
`MODEL_BASE` out of line (`0x10001000`), then overwrites the vptr with the
`MODEL` table, so the class chain is `Entity` (9 slots) <- `MODEL_BASE` (adds
`SetValue` and `Set6`) <- `MODEL` (overrides `Init`, `ProcessMessage`,
`CreateState`). `MODEL_BASE::MODEL_BASE` stores only its own vptr: VC6 drops the
`Entity` vptr store because the derived constructor overwrites it immediately.

## Contract facts

- **Object 0x160.** `+0x04` id (message source), `+0x08`, `+0x0C` flags
  (`0x02` attached, `0x10` base init, `0x18` |=), `+0x10` handle (`-1`),
  `+0x14`, `+0x18` = 1, `+0x34` level/index, `+0x84` zeroed `0x40`,
  `+0x104` zeroed `0x0C`, `+0x110`/`+0x11C`/`+0x128` three float[3],
  `+0x134` float, `+0x140`/`+0x14C` two float[3] (the `Set6`/`SetValue` store),
  `+0x158` `VAPI *` (written by `Init` and by `CreateState`), `+0x15C` service.
- **`Init`** is `m_api = api; if (!api) return 0; m_service =
  api->0xEC(api->0xC8(2)); if (!m_service) return 0; m_flags |= 0x18; return 1`.
  The first call goes through the parameter, the second re-loads the member, so
  the source must store the parameter before the second call (the compiler does
  not CSE them). `v06`/`v08` in `vapi.h` and `v19` in `service.h` got their real
  signatures here.
- **Message types** are `0x1A` and `0x1B` (checked on `head.type`, +0x04), not
  commands: `0x1A` releases the previous handle, takes a new one with
  `v06(1, &payload->pos.y)`, stores `v19(handle, m_11C, m_110)` into `+0x134`
  and zeroes `+0x128`; a negative handle returns `-1`. `0x1B` copies the
  message's two float[3] blocks `+0x14`/`+0x24` into `+0x140`/`+0x14C`. Any
  other type forwards the message to `v40(m_34)` with
  `head.source = head.command = m_id` (loaded once).
- **Two module objects, one source.** `.text`, `.rdata` and `.data` are exactly
  reproduced by `MODEL.cpp` plus the shared headers; the second `0x0b/8447`
  object therefore contributes no code and no data (`MODEL_TU2.cpp` holds that
  empty object: the Rich table and the section sizes both require it).
- **No `RECT_F` here.** Unlike the WS_* modules, MODEL has no rectangle body in
  `.text`, so the second unit is not `RECT_F.cpp` (adding it grows `.rdata` and
  `.data` and breaks the section parity).

## Residue

- `ProcessMessage` 0.9255. The body is the reference's; what is left is the
  schedule inside the forward branch (`mov edx,[eax]` before `push ebx`, the
  order of the `head.source`/`head.command` stores) and one reload of `m_id`.

## The ProcessMessage shape (found on Linker, confirmed here)

The reference bodies are not written with a struct pointer. The shape that
reproduces them is a **dword cursor declared before the head copy and mutating**:

```c
MESSAGE_HEAD head = message->head;
dword * values = (dword *)&message->reserved;   // message + 0x10

switch (head.type) {
case 0x1B:                       // 0x1A hands the caller &values[1]
    m_pos.x = *(float *)&values[1];
    ...
    values += 1;                 // skip to the second block
    values += 4;
    m_dir.x = *(float *)&values[0];
    ...
}
```

Two facts make or break the match, and both were measured:

- **Cursor, not cast.** `dword *values` that is incremented (`*values++`,
  `values += n`) forces VC6 to keep `message + 0x10` in a register; a struct
  pointer plus a struct copy (`*(VEC3 *)x = y`) makes the compiler rematerialize
  the offset and copy through `lea`/displacements instead. The cursor moved
  this row from 0.6080 to 0.85+ on its own.
- **Guard clauses, not nesting.** `if (m_34 < 0) return 0;` then the body, then
  `if (!target) return 0;`, reproduces the reference's `jge`-over-the-return
  block layout. `if (m_34 >= 0) { ... }` inverts the test and moved the row
  0.8525 -> 0.9255.

With the cursor in place the register allocation falls out identical: the
reference keeps `message` in `ebx` and the payload in `edi`, and so does the
build now.


## ICF naming

`0x10001070` keeps `?Realize@Entity` on the folded `Entity` ret-4 body;
`0x10001110` keeps `?ProcessMessage@MODEL_BASE`; the deleting destructor keeps a
`MODEL_BASE` name. Those three names are the ones the catalogue uses - a
rebuild can pick another public name for a folded body, so re-check
`dumpbin`-visible publics (or the report rows) after any source change that
reorders COMDATs.
