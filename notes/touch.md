# TOUCH — pilot record

Status: **CLOSED** (2026-12-22). 9/9 module functions are implemented and
matched; `reccmp --nolib` reads Accuracy **100.00%**, Progress **100.00%**,
Implemented **9/9**. Both vtables are 100%, `datacmp --all` is 0 issues,
`verexp` is empty, the toolchain is `COMPILER-MATCH` with the identical Rich
set, and the PE structural audit finds no missed module body
(`gap-unexplained` 0, 0 strong outside-IDA starts).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented **9/9**; 8 rows raw exact, `TOUCH::Execute` raw matching 98.36% (effective True) |
| `datacmp --all` | 0 issues (`Variables: 5`) |
| `verexp` | empty |
| analysis vs accepted `.text` | `0x4322` bytes on both sides |
| toolchain | VS6 SP3 (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472) + RTM `VC98\LIB`, `/ML`; **Rich identical including counts** (38 / 1 / 39 / 3 / 1 / 9 / 3), `COMPILER-MATCH`, no ref-only/ours-only |
| structural audit | `blindspots`: `gap-unexplained` 0, 1 outside-IDA and 0 strong; `structure_audit`: no code/unclassified span inside the module range, remaining spans are CRT |

## Inventory

`python tools/recon/ref_inventory.py --target TOUCH --check-catalogue
reccmp/annotations/TOUCH.cpp`: 117 bodies, **9 module**, 108 library, 0 unknown,
and no module body missing a marker. The module set is the export, the derived
overrides and the shared `Entity` base bodies in the two adjacent vtables at
`0x10006098` (TOUCH, 9 slots) and `0x100060bc` (Entity, 9 slots).

| ref address | report name | row |
|---|---|---|
| 0x10001000 | `CreateEntity` | 100 |
| 0x10001020 | `Entity::CreateState` (shared `ret 8`, returns 0) | 100 |
| 0x10001030 | `Entity::ProcessMessage(unsigned long, unsigned long, unsigned long)` (`ret 0C`, returns 0) | 100 |
| 0x10001040 | `TOUCH::Init` | 100 |
| 0x100010d0 | `Entity::\`scalar deleting destructor'` (slot 0, shared) | 100 |
| 0x100010f0 | `Entity::Init` | 100 |
| 0x10001100 | `Entity::ProcessMessage(unsigned long)` (`ret 4`, returns 0) | 100 |
| 0x10001110 | `TOUCH::ProcessMessage` | 100 |
| 0x100011f0 | `TOUCH::Execute` | 98.36 raw / 100 effective |

## Contract facts proved by TOUCH

- **Analysis builds must compile with `/Zi`.** Without it the VC6 PDB carries
  only publics, reccmp falls back to decorated names and the report is
  unreadable. With `/Zi` the PDB has `S_GPROC32` friendly names and the report
  shows `TOUCH::ProcessMessage`. `build.ps1 -Phase analysis` adds `/Zi`; the
  accepted build does not.
- Object: vptr at 0, size **0x490**; `api` at +0x488, service at +0x48C,
  list count at +0x484, item array at +0x84, field at +4.
- `Entity` has **9 virtual slots**; slot 0 is the virtual scalar deleting
  destructor (`COMMON_H/entity.h`, plan decision 9), shared by the TOUCH and
  Entity vtables. Empty base bodies fold under ICF; the catalogue names them by
  the symbols our PDB actually has (folded-name rule).
- `TOUCH` overrides only Init, Execute and ProcessMessage; the other slots are
  the base bodies (shared addresses in the reference).
- The v1 message is a `MESSAGE_HEAD` (id/type/source/command) followed by the
  reserved dword and the per-message `argument` at +0x14 (`COMMON_H/message.h`).
  The local `MESSAGE_HEAD msg = message->head;` copy is what produces the
  reference frame and eager field loads.
- **Do not define a custom `DllMain`.** The reference uses the CRT's default
  `DllMain`, which imports `DisableThreadLibraryCalls`. A custom `DllMain`
  replaces that object and loses one Rich entry.
- Engine `api` slots used: **0x94, 0xA0, 0xC8, 0xEC, 0x100**. The result of
  0xEC is the object whose slot 0x94 is called from Execute.
- `TOUCH::Execute`: `(float)delta * 0.001f` must use the **unsigned**
  conversion (`fild qword`); a signed cast gives `fild dword`.
  The six-word state copy (`m_pos`/`m_ang` to `m_value`) is lowered as
  load/store pairs only when written through typed pointers
  (`float *dst = scene->m_value; const float *src = &scene->m_pos.x;` with
  `dst[i] = src[i]`). Direct field assignments let VC6 pipeline the loads,
  and `memcpy`/`CVECTOR` struct assignment change the sequence further and
  lower the row (88.52 / 54.96 / 35.29 respectively). The reference schedules
  the `m_service` load (`[esi+0x48c]`) one instruction before the final store
  (`[eax+0x154]`); our build places it immediately after that store. That is
  a pure scheduler tie-break: no instruction is missing and functional
  behaviour is identical, giving raw matching 98.36% / effective 100.00%
  (reccmp prints `100.00%*`).

## Residue

None outstanding. The only raw diff is the single scheduler tie-break in
`TOUCH::Execute` described above (reference `mov ecx,[esi+0x48c]` before the
last `mov [eax+0x154],edx`; ours after), which the effective metric accepts
at 100.00%.

## History (details in git)

- `TOUCH::ProcessMessage` exact: `0x10` frame with two dead stores (`id` at
  `[esp+8]`, `source` at `[esp+0x10]`), eager loads of `id/type/source/command`
  before the type test, and a truncated `push edi` on the non-null path; the
  positive guard `if (type == 0x15) { switch ... } return 1;` with `break;`
  in the search loop reproduces it.
- `.text` size `0x4322` confirmed by keeping `CreateEntity` first in
  `TOUCH.cpp` so the CRT pull order (and inter-body `0xCC` padding) matches the
  reference. Do not define a custom `DllMain`.
- Earlier `.rdata`/`.data`/`.reloc` and Rich-set resolution is in git history;
  the current measured acceptance numbers are the table above.
