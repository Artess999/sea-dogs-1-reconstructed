# Unmarked debt

> **Status: ACTIVE (2026-12-23).** Every real reference function carries a
> `FUNCTION`/`LIBRARY`/`STUB` marker. A marker with no recompiled counterpart
> is **debt** to reconstruct, never a reason to hide the row: it shows as an
> unimplemented row and lowers `Implemented`/`Progress` honestly.

## Current debt

None. Verified on 2026-12-23:

- **Reccmp reports:** every function row in all 105 current reports has a
  recompiled counterpart; `PLAYER` has no module body and is closed structurally
  under decision 11.
- **Catalogue coverage:** `ref_inventory.py --check-catalogue` reports no
  missing module marker in any of the 105 targets.
- **Marker audit:** `marker_audit.py` sees 10,354 code markers, 10,260 on IDA
  procedure starts and 94 inside IDA procedure bodies (IDA-merged or
  unsplit adjacent bodies); 0 data-side markers are in the wrong section.
- **Function-presence audit:** `blindspots.py --all` covers 20,669 IDA
  procedures with 0 Ghidra-only starts and 0 strong structure-only starts;
  `structure_audit.py --all` reports 249 outside-IDA starts, all weak
  (0 strong), and no strong missed module body. Blind rows are unmarked
  CRT/library bodies or non-code fragments, not missing game functions.

Run the presence checks with system Python (it has `pefile` and `capstone`):

```powershell
python tools\recon\ref_inventory.py --target <T> --check-catalogue reccmp\annotations\<T>.cpp
python tools\recon\marker_audit.py
python tools\recon\blindspots.py --all
python tools\recon\structure_audit.py --all --json reports\reccmp\structure-audit.json
```

## How a row enters this list

1. The offline inventory (`tools/recon/ref_inventory.py`) names a reference
   body.
2. The catalogue cannot give it a recompiled counterpart (e.g. an inline-only
   accessor).
3. The marker stays, and the row is recorded here with its address, its body
   and why our build does not emit it.

`reccmp-datacmp` is not a substitute for this list: data is not a function.
