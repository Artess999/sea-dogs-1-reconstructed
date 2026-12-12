# reccmp row-ledger baselines

One compact JSON per module and scope, written only by:

```bat
python tools\recon\regress.py --module <Target> --set-baseline
```

The files are `<Target>.nolib.json` and `<Target>.full.json`.  Schema 2 keeps
`module`, `target`, `scope`, `head`, `created`, `score_formula`, `build`,
`rows`, `function_count` and `score`.  Each row is
`[name, matching, recomp_present, effective, type]`; diff hunks are never
stored.

## Policy

- Record a baseline only from the canonical analysis build of the current
  tree.  A baseline is the reference for the next round, not a fixed target
  that can be reached by editing the JSON.
- `--set-baseline` refuses to overwrite a baseline with a higher score, or one
  whose gate would fail, unless `--force` is given.  Resolve the cause or pass
  `--allow-rename` for an intended rename; do not use `--force` to hide a down
  row.
- Never hand-edit a baseline.  Re-record it with `--set-baseline`, which also
  refreshes the analysis-build identity.
- `--check-json` is an offline comparison and writes nothing.  Its scope is
  `nolib` unless `--scope full` is given; a compact baseline's `scope` field is
  checked against that choice.

## Stub/library

No current `reports/reccmp/*.json` row has `stub: true`.  reccmp excludes a stub
from the accuracy numerator but still counts it in `function_count`; the score
formula here follows that.  `library` only drives `--nolib` filtering and does
not enter Progress (the full scope keeps those rows).  Baseline rows therefore
store the facts that vary per row: raw matching, `effective` and entity type.

## Relink-drift caveat

The analysis relink is not byte-stable across machines: the documented drift
is up to about 0.008 on a single row (`BI_BuffLineNode::Update` 0.983806 vs
0.991903 for the same source).  That is six orders above the 1e-9 gate, so a
baseline taken from one relink can show a `DOWN` on another.  Each baseline
records the analysis binary path, size, mtime and sha256, the reference image
sha256 when reachable, and the reccmp version.  A gate against a different
analysis build prints a `WARN`; `--allow-relink` downgrades that warning to
`INFO`.  The gate itself is unchanged: a different relink is a diagnostic, not
permission to widen the epsilon.
