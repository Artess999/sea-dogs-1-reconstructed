# Sea Dogs 1 reconstruction

A source reconstruction of the shipped **Sea Dogs 1** binaries: 104 DLL modules
in `ref/MODULES/` and `ref/ENGINE.exe`. The tree builds with Visual C++ 6 and is
measured function by function with [reccmp](https://github.com/isledecomp/reccmp).

The goal is reccmp closure per target, not byte identity:

```powershell
# build the accepted + analysis outputs of one target
.\tools\recon\build.ps1 -Target TOUCH

# build all accepted targets into the game-ready overlay
.\tools\recon\build_all.ps1

# measure it
.\.venv-reccmp\Scripts\reccmp-reccmp.exe --target TOUCH --nolib `
    --json reports\reccmp\TOUCH.json --html reports\reccmp\TOUCH.html

# refresh the report set and index.html
python tools\reccmp\update_html.py TOUCH
```

- `plan.md` — the goal of record, rules, queue, decisions, residues.
- `docs/INDEX.md` — the documentation map and the current ledger.
- `docs/TOOLS.md` — which tool decides what.
- `docs/superpowers/specs/` — design documents.
- `docs/superpowers/plans/` — implementation plans.

`ref/`, `sd1_source/TOOLCHAIN/` and build outputs are local and not committed.
The PotC 1.03 tree (`D:\sea-dogs-sources\potc_103_reconstruction`) is a
read-only hint library, never a base.
