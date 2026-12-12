# TOUCH — pilot record

Status: **IN PROGRESS** (2026-12-12). The module is catalogued and builds; 9/9
module functions are implemented, 8 exact, one effective (Realize), both
vtables match; `TOUCH::ProcessMessage` is 93.43 and is the only row below 100.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.27%**, Progress **99.27%**, Implemented 9/9 |
| `datacmp --all` | 0 issues |
| analysis vs accepted `.text` | 0x4312 both |
| toolchain | VS6 SP3 (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472) + RTM `VC98\LIB`, `/ML`; **Rich identical including counts** (38 / 1 / 39 / 3 / 1 / 9 / 3), `COMPILER-MATCH`, no ref-only/ours-only |

## Inventory

`python tools/recon/ref_inventory.py --target TOUCH`: 117 bodies, **9 module**,
108 library, 0 unknown. The module set is the export, the derived overrides and
the shared `Entity` base bodies in the two adjacent tables at `0x10006098`
(TOUCH, 9 slots) and `0x100060bc` (Entity, 9 slots).

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity` | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001020 | `ret 8`, returns 0 (shared by `f4`/`CreateState`) | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001030 | `ret 0C`, returns 0 | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001040 | `TOUCH::Init(api)` | `?Init@TOUCH@@UAEKPAX@Z` | 100 |
| 0x100010d0 | slot 0, `Entity::Delete` | `?Delete@Entity@@UAEKK@Z` | 100 |
| 0x100010f0 | `Entity::Init` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001100 | `ret 4`, returns 0 (shared by `Execute`/`Realize`/`ProcessMessage`/`LoadState`) | `?LoadState@Entity@@UAEKK@Z` | 100 |
| 0x10001110 | `TOUCH::ProcessMessage` | `?ProcessMessage@TOUCH@@UAEKPAUMESSAGE@@@Z` | 93.43 |
| 0x100011f0 | `TOUCH::Realize` | `?Realize@TOUCH@@UAEKK@Z` | 100 effective |

## Contract facts proved by TOUCH

- **Analysis builds must compile with `/Zi`.** Without it the VC6 PDB carries only
  publics, reccmp falls back to decorated names and the report is unreadable
  (`?ProcessMessage@TOUCH@@...`); with `/Zi` the PDB has `S_GPROC32` friendly
  names and the report shows `TOUCH::ProcessMessage`. `build.ps1 -Phase analysis`
  adds `/Zi`; the accepted build does not.
- Object: vptr at 0, size **0x490**; `api` at +0x488, service at +0x48C,
  list count at +0x484, item array at +0x84, field at +4.
- `Entity` has **9 virtual slots**; slot 0 is a regular virtual
  **`Delete(dword free)`**, not a virtual destructor:
  `Delete`, `Init`, `Execute`, `Realize`, `ret 8`, `ret 0C`, `ret 4`,
  `ret 4`, `ret 8`. The destructor is non-virtual; `Delete` calls it (the
  inlined vptr reset) and frees the object. Both the TOUCH and Entity vtables
  point slot 0 at the same body, which is why the reference has one shared
  function at `0x100010d0`.
- The empty base bodies fold under ICF: the ref `0x10001100` (`ret 4`) is
  `Entity::LoadState` in our PDB and serves Execute/Realize/ProcessMessage/
  LoadState; the ref `0x10001020` (`ret 8`) is `Entity::CreateState` and serves
  f4/CreateState. The catalogue uses the folded names.
- `TOUCH` overrides only Init, Realize and ProcessMessage; the other slots are
  the base bodies (shared addresses in the reference).
- The v1 message is a `MESSAGE_HEAD` (id/type/source/command) followed by the
  reserved dword and the per-message `argument` at +0x14 (`COMMON_H/message.h`).
  The local `MESSAGE_HEAD msg = message->head;` copy is what produces the
  reference frame and eager field loads.
- **Do not define a custom `DllMain`.** The reference uses the CRT's default
  `DllMain`, which imports `DisableThreadLibraryCalls` (36 KERNEL32 imports).
  Our own `DllMain` replaces that C object and loses one Rich object; removing
  it restores the exact object set.
- Engine `api` slots used: **0x94, 0xA0, 0xC8, 0xEC, 0x100**. The result of
  0xEC is the object whose slot 0x94 is called in Realize.
- `Realize`: `(float)dword_delta * 0.001f` must use the **unsigned** conversion
  (`fild qword`); a signed cast gives `fild dword` and lowers the row.
  The six-dword copy is load/store pairs; **volatile** destination/source
  pointers reproduce the reference order (plain statements pipeline the loads).

## Residues

1. **`TOUCH::ProcessMessage` 0.9343.** The reference has a `0x10` frame with
   two dead stores (`id` at `[esp+8]`, `source` at `[esp+0x10]`), then loads
   `id`, `type`, `source`, `command` before the type test. The natural
   `MESSAGE_HEAD msg = message->head;` copy reproduces the frame, the stores and
   the load order exactly. The only remaining difference is the **`push edi`**:
   the reference shrinks the save into the non-null path (after
   `test eax,eax; jne`); our VC6 build saves edi in the prologue and pops it on
   the null path. The body from `mov ecx,eax` onward matches.

   Toolchain witness (2026-12-13): the Rich table was read the wrong way
   round. Build **8168** entries are the **CRT objects** (no service pack
   rebuilt `VC98\LIB`); the module's own object carries **`0x0b/8447`**, the
   VS6 **SP3** back end. Building with SP3 (`C2` 12.00.8447, `C1`/`C1XX`
   12.00.8472, the rest RTM) makes the Rich **keys** identical
   (`COMPILER-MATCH`). The last C object was the CRT's default `DllMain`: our
   custom `DllMain` replaced it and imported `DisableThreadLibraryCalls`
   itself. Removing it links the CRT default and makes the **whole Rich set,
   including counts**, identical (38 / 1 / 39 / 3 / 1 / 9 / 3). The score is
   unchanged, so the hoisted `push edi` is source shape, not a compiler
   difference.

## Vtable: fixed

Slot 0 was resolved by modelling it as a regular virtual
`Entity::Delete(dword free)` with a **non-virtual** destructor:

```cpp
virtual dword Delete(dword free) {
    this->~Entity();
    if (free & 1) operator delete(this);
    return (dword)this;
}
```

Calling the destructor before the branch makes VC6 emit the reference body
(`mov [esi], vptr; test al,1; je; push; call ??3`), and the derived table
inherits it, so both tables point at `0x100010d0`. Both `vftable` rows are now
100.00%. The earlier `delete this` variant was rejected: it puts the dtor and
the vptr store inside the branch, adds a null check, and scores 69.23%.
