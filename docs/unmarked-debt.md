# Unmarked debt

> **Status: ACTIVE (2026-12-12).** Every real reference function carries a
> `FUNCTION`/`LIBRARY`/`STUB` marker. A marker with no recompiled counterpart
> is **debt** to reconstruct, never a reason to hide the row: it shows as an
> unimplemented row and lowers `Implemented`/`Progress` honestly.

## Current debt

| target | address | body | why not emitted |
|---|---|---|---|
| `WS_VCHECK` | `0x10001000` | `RECT_F::Floor` — floors the four floats of a rect | only `ProcessMessage` calls it; the stub does not, so the linker drops the body. It returns once the `0x387` case is implemented. |

## How a row enters this list

1. The offline inventory (`tools/recon/ref_inventory.py`) names a reference
   body.
2. The catalogue cannot give it a recompiled counterpart (e.g. an inline-only
   accessor).
3. The marker stays, and the row is recorded here with its address, its body
   and why our build does not emit it.

`reccmp-datacmp` is not a substitute for this list: data is not a function.
