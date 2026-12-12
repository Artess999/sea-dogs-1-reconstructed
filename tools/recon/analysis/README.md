# Deviation-inspection tools

Helper scripts for the case where reccmp reports a difference and it is not
obvious where or why. They all work on files produced beforehand and never
modify the source tree. Use them to investigate a function; function acceptance
is reccmp alone and data acceptance is `reccmp-datacmp` (see
[`docs/TOOLS.md`](../../../docs/TOOLS.md)).

## Preparation

`dump.py` reads `.text` by PE section (the raw offset need not be `0x1000`:
`ref/Modules/XINTERFACE.dll` uses `0x200`). The dump lists RVA, mnemonic and
operands; the module base is `0x10000000` for DLLs, and for `ENGINE.exe`
RVA = VA - `0x400000`:

```powershell
python tools/recon/analysis/dump.py ref/Modules/sea_ai.dll %TEMP%\sea_ref.asm
python tools/recon/analysis/dump.py k3_source/ENGINE/modules/sea_ai.dll %TEMP%\sea_our.asm
```

Modules must be built with `-Map` (`k3_source\tools\build_all.ps1 ... -Map`):
the map at `k3_source\<Module>\Release\<MODULE>.map` gives the
address -> function -> `.obj` binding.

`.text` bounds come from `pefile` (as in `dump.py`); in the examples below
`LIMIT` is the RVA of the end of `.text` (for example `2403a` for `sea_ai`).

## Which script for what

| Script | Purpose |
|---|---|
| `dump.py <pe> <out.asm>` | disassemble `.text` into `RVA  mnemonic  operands` text |
| `drift.py <ref.asm> <our.asm> [limit]` | where the layout "shift" changes: pairs of identical 16-instruction windows and the address delta |
| `datadiff.py <ref.asm> <our.asm> <limit>` | aligned instruction diff that keeps absolute data addresses |
| `funcs.py <map> <ref.asm> <our.asm> <limit>` | per map function: how many blocks differ, and which |
| `objorder.py <map> <ref.asm> <our.asm> <limit>` | order of `.obj` contributions in the ref image (by first matching function) |
| `objsec.py <obj>` | COFF object sections in link order, with their symbols |
| `mapsym.py <map> <obj>` | one `.obj`'s symbols in address order |
| `ldiff.py <ref.asm> <our.asm> <lo> <hi>` | line diff of the disassembly in an address range |
| `fdiff2.py <Module>` | our functions with no ref counterpart (relative branches normalised) |
| `fdiff3.py <Module>` | our functions whose whole normalised instruction sequence is absent from ref `.text` |
| `fdiff4.py <Module> [limit]` | rank our functions by the number of genuinely differing instructions |
| `refalign.py <Module> <our_start> <our_size>` | find the ref function that contains our function and the alignment delta |
| `adiff.py <Module> <ref_rva> <our_rva> [count]` | aligned instruction diff of one function |
| `ndiff.py <Module> <ref_rva> <our_rva> <size>` | first normalised byte difference in a function |
| `pdiff2.py <Module> <ref_start> <ref_size> <our_start> <our_size>` | function diff that normalises **all** hex constants (including short jumps and string addresses), leaving real differences |
| `text_pairs.py --module <M>` | explain a low positional `code_score` by function-pair coverage (`reports/layout/<Module>.csv`) and the bytes that agree inside those pairs |

`fdiff2.py`, `adiff.py` and `ndiff.py` read `ref/Modules/<Module>.dll` and
`k3_source/ENGINE/modules/<Module>.dll` relative to the current directory, so run
them from the repository root.

### Ghidra for "lost" functions

`net.dll` (and other Release modules) sometimes lack function bounds for virtual
methods: neither IDA nor Ghidra creates a function when only a vtable references
it. `ghidra/DecompAt.java` creates a function at an address and decompiles it:

```powershell
New-Item -ItemType Directory -Force $env:TEMP\ghproj | Out-Null
& 'C:\Users\Artem\ghidra_12.1.4_PUBLIC\support\analyzeHeadless.bat' `
  "$env:TEMP\ghproj" netproj `
  -import $env:TEMP\net.dll -scriptPath tools\recon\analysis\ghidra `
  -postScript DecompAt.java "$env:TEMP\net_decomp.txt" `
  0x1002ac30 0x10027860 -deleteProject
```

Ghidra's provider cannot open targets on `E:` (`Win32 87`), so copy the `.dll`
to NTFS (`%TEMP%`) first. The script accepts several addresses and writes all
decompilations to one file.

## Typical order

1. `reccmp-reccmp --target <M> --nolib --verbose <addr>` - the score and the
   diff for the row (or find the address in `reports/reccmp/<M>.json`).
2. `dump.py` for ref and our build, then `drift.py` - decide whether the
   difference is replaced code or a layout shift.
3. `funcs.py` - if the differences are local, they bind to functions and `.obj`
   files immediately.
4. `objorder.py` / `objsec.py` / `mapsym.py` - if COMDAT/ICF or link order is
   suspected.
5. `adiff.py` / `ndiff.py` - if one function body differs.

A 16-byte shift barely affects the score (the comparison works in 16-byte
blocks), while a 4/12/36-byte shift breaks alignment to the end of the section
and can drop `.text` parity to 60-90%.
