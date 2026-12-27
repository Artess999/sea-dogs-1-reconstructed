# Known binary patches in the GOG Sea Dogs 1 reference binaries

> **Status: REFERENCE (2026-12-26).** Catalogue of post-build binary patches
> present in the GOG-distributed Sea Dogs 1 reference executables
> (`ref/ENGINE.exe` + `ref/MODULES/*.dll`, 105 PE files). These are known
> exceptions where `ref/` differs from a clean compiler build of the original
> source; our reconstruction preserves the GOG functional behavior without byte
> patches.

## Scope and audit method

The audit covered all 105 reference PEs: `ref/ENGINE.exe` and the 104 DLLs in
`ref/MODULES/`, which are byte-identical (hash-verified) to the GOG backup copy
under `C:\Program Files (x86)\1C\Sea Dogs\backup`. Method:

- All IDA ASM dumps under `ref/rea/ida/<T>/asm/` were scanned
  (20,789 function dumps, complete entry-point coverage).
- Code-patch forms searched: runs of `0x90` NOPs in function bodies, and
  conditional branches after `cmp`/`test` rewritten to unconditional `jmp`
  (flag-setting instruction followed by an unconditional jump).
- Remaining NOP runs were adjudicated as alignment/data padding or switch
  tables, not patches.
- No other executable or DLL contains a matching code patch; only
  `CORE.dll` imports `GetDriveTypeA`/`GetLogicalDriveStringsA`.

## Known exception: `CORE.dll` - `LCORE::UpdateLoadingScreen`

`ref/MODULES/CORE.dll` (SHA-256 `7c34e8c9...`) contains three binary patches in
`LCORE::UpdateLoadingScreen` (`0x1000c810`), all in the CD-check path:

| Address | Original bytes | Patched bytes | Effect |
|---|---|---|---|
| `0x1000c84b` | `0F 8E BD 00 00 00` (`jle 0x1000c90e`, near conditional jump; next instruction at `0x1000c851`, relative `+0xbd`) | `90 90 90 90 90 90` | Six NOPs remove the early `return 0` when `GetLogicalDriveStringsA` returns length `<= 0`. |
| `0x1000c857` | `75 11` (`jne 0x1000c86a`, after `test al, al`) | `EB 11` | Forces the first drive-string entry into the drive-processing body. |
| `0x1000c8ed` | `75 2C` (`jne 0x1000c91b`, after `cmp esi, -1`) | `EB 2C` | Unconditional jump to the success block after `CreateFileA("...seadogs.dat")` - the no-CD bypass. The success path runs `SetFrameFlags(4)`, sets `m_cdPresent = 1`, `CloseHandle(h)` and returns `1` even when the handle is `INVALID_HANDLE_VALUE`. |

### How our source handles them

`sd1_source/CORE/i_save.cpp` matches the GOG functional behavior: for
`GetDriveTypeA(...) == 3` (`DRIVE_FIXED`) the success block runs regardless of
the `CreateFileA` handle, so any fixed drive counts as a valid CD even when
`seadogs.dat` is absent. The source keeps the pre-patch loop/buffer shape and
handle-test codegen (`if (h != INVALID_HANDLE_VALUE || driveBuf[pos] != 0)`;
`DRIVE_FIXED` implies a non-empty drive root), which reproduces the GOG patch's
unconditional success path without byte patches. The other two GOG patches only
skip loop guards that are no-ops for normal non-empty Windows drive strings; the
source intentionally keeps those safe guards and does not reproduce the dead
guard bypasses. The source uses `GetDriveTypeA(...) == 3` as in the GOG image.

Matching impact: the `LCORE::UpdateLoadingScreen` row stands at 88.57%
(`0x1000c810`); the residue is the reference's patched conditional bytes,
NOP run and unreachable dead blocks plus the extra guard instructions and
branch-displacement shifts. The clean source cannot emit the patched NOPs or
forced jumps. Recorded in `notes/core.md`:

- `notes/core.md` section "LCORE::UpdateLoadingScreen GOG no-CD behavior
  (2026-12-26)" (`0x1000c810`, full evidence and measurements);
- `notes/core.md` section "Per-row residues below 70% (all implemented and
  matched 1:1)" (`0x1000c810` row).

## No other binary patches

No other binary patches were found in the GOG `ENGINE.exe` or any of the other
104 DLLs. The three `CORE.dll` entries above are the complete set of known
binary-patch exceptions in the reference set.

## Limitations

- This audit detects code branch/NOP patch forms (NOP runs and flag-setting
  instructions followed by unconditional `jmp`). Other mutation forms (e.g.
  changed immediates or data-only changes) cannot be proven without an unpatched
  reference.
- `GetDriveTypeA(...) == 3` is present in the GOG image and our source matches
  it; we have no pre-patch reference image to compare against.
- The first two `CORE.dll` patches skip guards rather than changing the result
  on normal Windows systems; they are documented as known exceptions even
  though our source does not reproduce them literally.
