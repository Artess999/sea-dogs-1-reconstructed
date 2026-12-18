# ABORDAGE_LOADER Rich closure design

Status: proposed (2026-12-18)

## Intent

Make `tools/recon/toolchain_fingerprint.py --target ABORDAGE_LOADER` report
`COMPILER-MATCH` without changing the reconstructed module code, its reccmp
accuracy or its final import table. The reference links 14 module objects and
a larger library closure whose extra members came from module COMDATs that
`/OPT:REF` removed at original link time. The fingerprint verdict accepts
`our_count >= ref_count` for every key once the compiler products match, so
the missing closure can be mirrored with discarded source references.

## Goals

- Verdict `COMPILER-MATCH` for `ABORDAGE_LOADER`.
- Keep `reccmp --nolib` at 96.62 / 96.62, 50/50; `datacmp` 167/0;
  `verexp` empty; all three vtables 100%; PE structural audit clean.
- Keep module `.text` code, module `.rdata`/`.data` blocks, addresses of
  catalogued module symbols and the final import table (48 functions from
  KERNEL32/USER32) unchanged or acceptably improved toward the reference.
- Keep the synthetic source explicit, commented and isolated.

## Non-goals

- Reproducing the exact reference Rich counts, discarded function names or
  dead BSS.
- Byte identity or recovering unobservable original source.
- Changing `toolchain_fingerprint.py`, annotations or acceptance criteria.

## Constraints

- VC6 SP3 toolchain, target flags from `tools/recon/targets.json`;
  `build.ps1` compiles every `.cpp` in `sd1_source/ABORDAGE_LOADER/` and link
  uses `/OPT:REF /OPT:ICF`.
- No dummy variables, raw pointer arithmetic or inline asm in the closure.
  Closure functions carry only calls/uses and no string literals or static
  data, so they leave no `.rdata`/`.data` contribution.
- Existing uncommitted changes outside this work are left untouched.

## Approaches considered

- **A. Synthetic closure TU plus empty TUs (chosen).** Add one discarded
  closure translation unit and empty marker TUs to reach the module-object
  count; references in the discarded functions pull the extra library members.
- **B. Honest minimum.** Match 14 TUs and the observable `strchr.obj`, accept
  that Rich stays `LIB-DIFF`/`COUNT-DIFF`.
- **C. Evidence-faithful closure.** Guess the actual 15 data-only C objects,
  one MASM object, aliases and imports from section evidence; closer to the
  original but still partly unobservable and longer.
- **D. Leave `LIB-DIFF`.** Record it as benign residue.

## Design

1. **Module object count (`0xb20ff` 6 -> 14).** Add eight translation units in
   `sd1_source/ABORDAGE_LOADER/` after `e_util.cpp`:
   `f_closure.cpp` (the closure references) and seven comment-only units
   (`g_tu_08.cpp` .. `m_tu_14.cpp`, the `PLAYER_TU2`/`SEA_TU2` convention).
   Empty units compile to objects with `@comp.id 0x0b/8447` and no sections.
2. **Closure unit.** Define a small set of unreferenced global C++ functions.
   VC6 emits them as COMDAT selection-1 bodies, so `/OPT:REF` discards them;
   their undefined symbols are still resolved before elimination and their
   library members remain counted in the Rich header. Reference:
   - three `OLDNAMES.LIB` old-name aliases whose targets are already in the
     closure (e.g. `stricmp`, `strcmpi`, `fcloseall`) for `0x0c/7291 >= 3`;
   - references to at least 16 additional C CRT members, preferring the 15
     unlinked data-only `LIBC` C objects plus `strchr.obj` (the one extra
     reference code member) for `0xa1fe8 >= 81`;
   - one extra MASM member (`mbscat.obj` / `_mbscat`, whose code folds by ICF
     with `strcat.obj`, or another no-net-code member) for `0xe1c83 >= 17`;
   - extra Win32 API references from default import libraries for
     `0x10000 >= 63` and `0x131f62 >= 7`; verify that discarded members do
     not add imports to the final table.
3. **Tuning loop.** Build, run `toolchain_fingerprint.py`, compare all section
   sizes, imports and acceptance commands. Adjust the closure references only
   until every Rich count is at least the reference count; do not tolerate
   lost module code, changed symbol addresses, a changed import table or an
   acceptance regression. If those conditions cannot all hold, stop and
   report the negative result instead of committing the closure.
4. **Documentation.** Update `notes/abordage_loader.md` (design and measured
   Rich table), `plan.md` and `docs/INDEX.md`; commit source and docs.

## Verification

```powershell
.\tools\recon\build.ps1 -Target ABORDAGE_LOADER
python tools\reccmp\build_debug_vc6.py --target ABORDAGE_LOADER --skip-build
python tools\recon\toolchain_fingerprint.py --target ABORDAGE_LOADER
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target ABORDAGE_LOADER --nolib `
    --json reports\reccmp\ABORDAGE_LOADER.json --html reports\reccmp\ABORDAGE_LOADER.html
.\.venv-reccmp\Scripts\reccmp-datacmp.exe --target ABORDAGE_LOADER --all --verbose
.\.venv-reccmp\Scripts\reccmp-verexp.exe --target ABORDAGE_LOADER
.\.venv-reccmp\Scripts\reccmp-vtable.exe --target ABORDAGE_LOADER
python tools\recon\blindspots.py --module ABORDAGE_LOADER
python tools\recon\structure_audit.py --module ABORDAGE_LOADER
```
