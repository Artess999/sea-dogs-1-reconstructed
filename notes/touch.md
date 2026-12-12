# TOUCH — pilot record

Status: **IN PROGRESS** (2026-12-12). The module is catalogued and builds; 9/9
module functions are implemented, 8 exact, one effective (Realize), both
vtables match; `TOUCH::ProcessMessage` is 93.43 and is the only row below 100.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **99.27%**, Progress **99.27%**, Implemented 9/9 |
| `datacmp --all` | 0 issues |
| analysis vs accepted `.text` | 0x4302 both |
| toolchain | VS6 RTM 12.00.8168 + RTM `VC98\LIB`, `/ML`; compiler products 0x0a/0x0b build 8168 match; one SP3 library object (`0xb20ff`) differs |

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

   Toolchain witness tried (2026-12-13): VS6 **SP4 and SP5 do not ship a
   `c2.dll`** (their CABs update only `c1`/`c1xx`); the comp.id table shows
   products 0x0a/0x0b are the C/C++ compiler, 0x0e is MASM 6.13 and 0x13 is
   LNK 5.12 library objects. The reference is build **8168** (VS6 RTM), so the
   toolchain now uses the RTM `c1/c1xx/c2` and RTM `VC98\LIB` with `/ML`. That
   makes the Rich nearly identical (one SP3 C++ object `0xb20ff` remains), but
   the hoisted `push edi` stays at 0.9343.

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
