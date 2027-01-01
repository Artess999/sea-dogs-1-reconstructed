# Unmarked debt

> **Status: ACTIVE (2027-01-01).** Every real reference function carries a
> `FUNCTION`/`LIBRARY`/`STUB` marker. A marker with no recompiled counterpart
> is **debt** to reconstruct, never a reason to hide the row: it shows as an
> unimplemented row and lowers `Implemented`/`Progress` honestly.

## Current debt

None. Verified on 2027-01-01:

- **Reccmp reports:** every function row in all 105 current reports has a
  recompiled counterpart; `PLAYER` has no module body and is closed structurally
  under decision 11.
- **Catalogue coverage:** `ref_inventory.py --check-catalogue` reports no
  missing module marker in any of the 105 targets (all 105 exit 0, 0 failures).
- **Marker audit:** `marker_audit.py` sees 10,368 code markers, 10,266 on IDA
  procedure starts and 102 inside IDA procedure bodies (IDA-merged or
  unsplit adjacent bodies); 0 data-side markers are in the wrong section.
- **Function-presence audit:** `blindspots.py --all` covers 20,669 IDA
  procedures with 0 Ghidra-only starts (17,174 Ghidra procedures: 16,553
  `same_start`, 3,748 IDA-only) and 0 strong structure-only starts; 10,246
  blind procedures in 85 modules are unmarked CRT/library bodies or non-code
  fragments, not missing game functions (94 literal gap rows, 0 with
  non-padding bytes). `structure_audit.py --all` reports 249 outside-IDA
  starts, all weak (0 strong), and no strong missed module body.

## Full-report library coverage

The full reports contain only reference bodies whose names or addresses exist
in our analysis PDB; reference-only CRT bodies are omitted by link closure
(toolchain verdict `LIB-DIFF`, ref-only Rich entry `0xc1c7b`). They are not
module debt and stay catalogued as `LIBRARY` for reference coverage. Current
verified counts (2027-01-01):

- **TOWN:** 35 of 178 `LIBRARY` markers (`0x10012172..0x10019440`) have no
  name or address row in `TOWN_full.json` (353 function rows = 210 module +
  143 library, 10 vtables); canonical `--nolib` remains 210/210.
- **MAP:** 54 of 217 `LIBRARY` markers (`0x10011a72..0x10019ce0`) have no
  name or address row in `MAP_full.json` (361 function rows = 198 module +
  163 library, 9 vtables); canonical `--nolib` remains 198/198. The CRT entry
  `0x100128dc` is a `LIBRARY` marker and is excluded from `--nolib` (`MAP`
  `function_count` 198).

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
