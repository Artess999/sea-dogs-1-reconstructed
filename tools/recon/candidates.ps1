# candidates.ps1 - build each candidate source tree at the DMC build root and score it.
#
# The DMC ref uses d:\work\k3\drive_v2 for every target except net.  Candidate
# trees are copied to D:\cand\<name> (so the original sources stay untouched),
# the junction is repointed, and the usual build_all.ps1/compare.py pair runs.
#
# Usage:
#   pwsh -File tools/recon/candidates.ps1
#   pwsh -File tools/recon/candidates.ps1 -Names return,coas
#
# Requires: TOOLCHAIN, ref/, Python with pefile, a writable D:.

[CmdletBinding()]
param(
    [string[]]$Names = @('return', 'coas', 'coas_base', 'coas_engine'),
    [string]$RepoRoot,
    [string]$ToolchainRoot,
    [string]$PdbMap,
    [string]$WorkRoot = 'D:\cand',
    [string]$LinkPath = 'D:\work\k3\drive_v2'
)

$ErrorActionPreference = 'Stop'
if (-not $RepoRoot) { $RepoRoot = Split-Path -Parent (Split-Path -Parent $PSScriptRoot) }
if (-not $ToolchainRoot) { $ToolchainRoot = Join-Path $RepoRoot 'k3_source\TOOLCHAIN' }
if (-not $PdbMap) { $PdbMap = Join-Path $RepoRoot 'tools\recon\ref_pdb_paths.json' }

$sources = @{
    return      = 'E:\sea-dogs-sources\eddy_files\Sources\k3_source'
    coas       = 'E:\sea-dogs-sources\eddy_files\Sources\k3_source_addon'
    coas_base  = 'E:\sea-dogs-sources\eddy_files\Sources\k3_source_addon_base'
    coas_engine = 'E:\sea-dogs-sources\coas_engine'
}

function Set-Link([string]$Target) {
    if (Test-Path $LinkPath) { cmd /c rmdir $LinkPath | Out-Null }
    New-Item -ItemType Directory -Force (Split-Path -Parent $LinkPath) | Out-Null
    New-Item -ItemType Junction -Path $LinkPath -Target $Target | Out-Null
}

$reportDir = Join-Path $RepoRoot 'reports\candidates'
New-Item -ItemType Directory -Force $reportDir | Out-Null

try {
    foreach ($name in $Names) {
        if (-not $sources.ContainsKey($name)) { throw "unknown candidate: $name" }
        $src = $sources[$name]
        if (-not (Test-Path $src)) { throw "candidate source not found: $src" }
        $dst = Join-Path $WorkRoot $name
        Write-Host "== $name -> $dst" -ForegroundColor Cyan
        & robocopy $src $dst /E /XD TOOLCHAIN BUILD .git Release Debug `
            /XF *.obj *.pdb *.pch *.ilk *.idb *.ncb *.suo *.aps /NFL /NDL /NJH /NJS /NP | Out-Null
        if ($LASTEXITCODE -ge 8) { throw "robocopy failed for $name ($LASTEXITCODE)" }
        New-Item -ItemType Directory -Force (Join-Path $dst 'tools') | Out-Null
        Copy-Item (Join-Path $RepoRoot 'k3_source\tools\build_all.ps1') (Join-Path $dst 'tools\build_all.ps1') -Force
        Set-Link $dst
        Push-Location $LinkPath
        try {
            & pwsh -File tools\build_all.ps1 -All -Rebuild -Map -PdbPathMap $PdbMap -ToolchainRoot $ToolchainRoot
            & python (Join-Path $RepoRoot 'tools\recon\compare.py') --ref (Join-Path $RepoRoot 'ref') `
                --ours $LinkPath --out (Join-Path $reportDir "$name.csv")
        } finally {
            Pop-Location
        }
    }
} finally {
    Set-Link (Join-Path $RepoRoot 'k3_source')
}
