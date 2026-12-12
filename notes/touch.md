# TOUCH — pilot record

Status: **IN PROGRESS** (2026-12-12). The module is catalogued and builds; 9/9
module functions are implemented, 7 exact, one effective and two residues.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **96.83%**, Progress **96.83%**, Implemented 9/9 |
| `datacmp --all` | 0 issues |
| analysis vs accepted `.text` | 0x5a5a both |
| toolchain fingerprint | `LIB-DIFF`: compiler ids 14/19 match; CRT/SDK ids differ |

## Inventory

`python tools/recon/ref_inventory.py --target TOUCH`: 117 bodies, **9 module**,
108 library, 0 unknown. The module set is the export, the derived overrides and
the shared `Entity` base bodies in the two adjacent tables at `0x10006098`
(TOUCH, 9 slots) and `0x100060bc` (Entity, 9 slots).

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity` | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001020 | `ret 8`, returns 0 | `?f4@Entity@@UAEKKK@Z` | 100 |
| 0x10001030 | `ret 0C`, returns 0 | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x10001040 | `TOUCH::Init(api)` | `?Init@TOUCH@@UAEKPAX@Z` | 100 |
| 0x100010d0 | scalar deleting dtor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x100010f0 | `Entity::Init` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x10001100 | `ret 4`, returns 0 | `?Execute@Entity@@UAEKK@Z` | 100 |
| 0x10001110 | `TOUCH::ProcessMessage` | `?ProcessMessage@TOUCH@@UAEKPAUMESSAGE@@@Z` | 71.43 |
| 0x100011f0 | `TOUCH::Realize` | `?Realize@TOUCH@@UAEKK@Z` | 100 effective |

## Contract facts proved by TOUCH

- **Analysis builds must compile with `/Zi`.** Without it the VC6 PDB carries only
  publics, reccmp falls back to decorated names and the report is unreadable
  (`?ProcessMessage@TOUCH@@...`); with `/Zi` the PDB has `S_GPROC32` friendly
  names and the report shows `TOUCH::ProcessMessage`. `build.ps1 -Phase analysis`
  adds `/Zi`; the accepted build does not.
- Object: vptr at 0, size **0x490**; `api` at +0x488, service at +0x48C,
  list count at +0x484, item array at +0x84, field at +4.
- `Entity` has **9 virtual slots** with these argument widths:
  `ret 4` (dtor), `ret 4` (Init), `ret 4` (Execute), `ret 4` (Realize),
  `ret 8`, `ret 0C`, `ret 4`, `ret 4`, `ret 8`.
- `TOUCH` overrides only Init, Realize and ProcessMessage; the other slots are
  the base bodies (shared addresses in the reference).
- Engine `api` slots used: **0x94, 0xA0, 0xC8, 0xEC, 0x100**. The result of
  0xEC is the object whose slot 0x94 is called in Realize.
- `Realize`: `(float)dword_delta * 0.001f` must use the **unsigned** conversion
  (`fild qword`); a signed cast gives `fild dword` and lowers the row.
  The six-dword copy is load/store pairs; **volatile** destination/source
  pointers reproduce the reference order (plain statements pipeline the loads).

## Residues

1. **`TOUCH::ProcessMessage` 0.7143.** The reference spills the message `id`
   and `source` to two stack dwords before the type test (`sub esp,0x10`,
   stores at `[esp+8]`/`[esp+0x10]`) and loads `id`, `type`, `source`,
   `command` in that order; the values are never read later. Our source keeps
   only type/command, so the frame and the eager loads differ. `volatile` on
   the two locals reproduces the stores but changes the frame and reload order
   (0.6870). No witness yet for the source form that makes MSVC keep two dead
   stores.
2. **`TOUCH::vftable` 0.8889.** Slot 0 in the reference points at the **base**
   `Entity` scalar deleting destructor (`0x100010d0`, shared with the Entity
   table). Our TOUCH table points at the derived `??_GTOUCH`, which calls the
   out-of-line `??1TOUCH` before deleting. Explicit or implicit destructors
   produce the same split; `/Ob2` does not inline it. The Entity table is 100%.

   Tested and rejected: modelling slot 0 as a regular virtual
   `Entity::Delete(bool)` with a non-virtual destructor and `delete this`. The
   compiler does not emit the reference's vptr store (its body is 69.23%) and
   ICF renames the folded empty slots, dropping the vtables to 55.56/33.33.
   The virtual-destructor model is the closer one.
