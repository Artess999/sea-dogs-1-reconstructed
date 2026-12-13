# Snapshot the local reccmp checkout's patches into tools/reccmp/patches.
#
# `D:\reccmp` is used editable and carries the local patches as *uncommitted*
# changes on upstream master, so the checkout is the only copy of them.  This
# script writes that working tree (tracked modifications plus untracked files)
# to `patches/reccmp-local-full.patch`, and `-Check` proves the snapshot still
# reproduces the checkout byte for byte.
#
#   .\tools\reccmp\snapshot_local_patch.ps1            # write the snapshot
#   .\tools\reccmp\snapshot_local_patch.ps1 -Check     # verify only, write nothing
#
# Run this after every upstream sync or patch edit, in the same commit as the
# README row that describes the patch.
param(
    [string]$ReccmpRoot = 'D:\reccmp',
    [string]$Out = (Join-Path $PSScriptRoot 'patches\reccmp-local-full.patch'),
    [switch]$Check
)

$ErrorActionPreference = 'Stop'

function Invoke-Git([string[]]$GitArgs) {
    # Windows PowerShell turns a native command's stderr into an ErrorRecord, so
    # keep "Stop" out of the way and decide on the exit code instead.
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    try {
        $out = & git -C $ReccmpRoot @GitArgs 2>&1
        $code = $LASTEXITCODE
    } finally {
        $ErrorActionPreference = $previous
    }
    if ($code -ne 0) {
        throw "git $($GitArgs -join ' ') failed: $out"
    }
    return $out
}

function Get-PatchFiles([string]$Path) {
    # Patch paths are ASCII here; read as UTF-8 so a hunk's content never matters.
    return @(Get-Content -Path $Path -Encoding UTF8 |
        Where-Object { $_ -like 'diff --git *' } |
        ForEach-Object { ($_ -split ' ')[2] -replace '^a/', '' })
}

if (-not (Test-Path (Join-Path $ReccmpRoot 'reccmp'))) {
    throw "reccmp checkout not found at $ReccmpRoot (pass -ReccmpRoot)"
}

# Untracked files are part of the patch (new modules, tests, assets), so stage
# them intent-to-add for the duration of the diff and drop the entries again:
# the working tree is untouched, the checkout stays "patches as uncommitted".
$untracked = @(Invoke-Git @('ls-files', '--others', '--exclude-standard'))
if ($untracked.Count -gt 0) {
    Invoke-Git (@('add', '-N', '--') + $untracked) | Out-Null
}

try {
    if ($Check) {
        # Compare the head of the checkout, not a fresh snapshot, with the file.
        $head = ((Invoke-Git @('rev-parse', 'HEAD')) -join '').Trim()
    } else {
        $dir = Split-Path -Parent $Out
        if (-not (Test-Path $dir)) {
            New-Item -ItemType Directory -Path $dir | Out-Null
        }
        # `--output` writes the diff's bytes as git produced them; capturing the
        # text through PowerShell would re-encode the non-ASCII hunk content.
        Invoke-Git @('diff', "--output=$Out") | Out-Null
    }
    # The live change set, independent of what the snapshot happens to contain.
    $live = @(Invoke-Git @('diff', '--name-only')) | Sort-Object
} finally {
    if ($untracked.Count -gt 0) {
        Invoke-Git (@('reset', '--quiet', '--') + $untracked) | Out-Null
    }
}

if ($live.Count -eq 0) {
    throw "no local changes in $ReccmpRoot; the snapshot would be empty"
}

if ($Check) {
    if (-not (Test-Path $Out)) {
        throw "snapshot $Out not found"
    }
    $snapshot = @(Get-PatchFiles $Out) | Sort-Object
    if (($snapshot -join "`n") -ne ($live -join "`n")) {
        throw "snapshot file list differs from the checkout"
    }
    $tree = Join-Path ([System.IO.Path]::GetTempPath()) ("reccmp-snapshot-" + [guid]::NewGuid())
    Invoke-Git @('worktree', 'add', '--detach', $tree, $head) | Out-Null
    try {
        & git -C $tree apply --whitespace=nowarn $Out
        if ($LASTEXITCODE -ne 0) {
            throw "snapshot does not apply to $head"
        }
        $bad = @($live | Where-Object {
            (Get-FileHash (Join-Path $ReccmpRoot $_) -Algorithm SHA256).Hash -ne
            (Get-FileHash (Join-Path $tree $_) -Algorithm SHA256).Hash
        })
        if ($bad.Count -gt 0) {
            throw "snapshot content differs: $($bad -join ', ')"
        }
        "snapshot OK: $($live.Count) files reproduce $ReccmpRoot at $head"
    } finally {
        & git -C $ReccmpRoot worktree remove --force $tree 2>&1 | Out-Null
    }
} else {
    "wrote $Out ($($live.Count) files, $((Get-Item $Out).Length) bytes)"
}
