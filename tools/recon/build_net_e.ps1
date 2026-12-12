# build_net_e.ps1 - build net.dll from the E: source mirror.
#
# ref net.dll records source paths as e:\drive_v2\... . E: is exFAT, so a
# directory junction cannot be created there; instead this script keeps a
# synced source mirror at e:\drive_v2. The project directory is mirrored as
# lowercase "net" so the compiler records e:\drive_v2\net\... (ref casing).
# The resulting net.dll and net.map are copied back into the normal D: build
# root, where compare.py and the rest of the tooling expect them.

[CmdletBinding()]
param(
    [string]$RepoRoot,
    [string]$BuildRoot = 'd:\work\k3\drive_v2',
    [string]$NetBuildRoot = 'e:\drive_v2',
    [string]$Configuration = 'Release|Win32',
    [string]$PdbPathMap,
    [string]$HeaderVariantDir,
    [string]$HeaderVariantMap,
    [switch]$SkipSync
)

$ErrorActionPreference = 'Stop'

if (-not $RepoRoot) {
    $RepoRoot = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
}
$src = Join-Path $RepoRoot 'k3_source'
if (-not (Test-Path $src)) { throw "source tree not found: $src" }
if (-not (Test-Path $BuildRoot)) { throw "build root not found: $BuildRoot" }
if (-not $PdbPathMap) { $PdbPathMap = Join-Path $PSScriptRoot 'ref_pdb_paths.json' }
if (-not (Test-Path $PdbPathMap)) { throw "PDB path map not found: $PdbPathMap" }
# Header variants are the same files build_all swaps for the canonical modules;
# net needs attributes_exact_layout.h like the other 2007 targets.
if (-not $HeaderVariantDir) { $HeaderVariantDir = Join-Path $RepoRoot 'tools\recon\header_variants' }
if (-not $HeaderVariantMap) { $HeaderVariantMap = Join-Path $HeaderVariantDir 'variants.json' }
# Fail instead of silently rebuilding with the canonical header: net's row set
# depends on the attributes.h variant (see variants.json).
if (-not (Test-Path $HeaderVariantDir)) { throw "header variant dir not found: $HeaderVariantDir" }
if (-not (Test-Path $HeaderVariantMap)) { throw "header variant map not found: $HeaderVariantMap" }
$buildAll = Join-Path $src 'tools\build_all.ps1'
if (-not (Test-Path $buildAll)) { throw "build script not found: $buildAll" }

function Invoke-Robocopy {
    param(
        [string]$From,
        [string]$To,
        [string[]]$ExcludeDirs = @(),
        [string[]]$ExcludeFiles = @()
    )
    $cmdArgs = @(
        'robocopy', $From, $To, '/E', '/R:1', '/W:1',
        '/NFL', '/NDL', '/NJH', '/NJS', '/NP'
    )
    if ($ExcludeDirs.Count -gt 0) { $cmdArgs += '/XD'; $cmdArgs += $ExcludeDirs }
    if ($ExcludeFiles.Count -gt 0) { $cmdArgs += '/XF'; $cmdArgs += $ExcludeFiles }
    & cmd /c ($cmdArgs -join ' ') | Out-Null
    $code = $LASTEXITCODE
    if ($code -gt 7) { throw "robocopy failed ($code): $From -> $To" }
}

$artifactFiles = @(
    '*.obj', '*.pdb', '*.dll', '*.map', '*.pch', '*.idb', '*.ilk',
    '*.res', '*.lib', '*.exp', '*.ncb', '*.suo', '*.user'
)

if (-not $SkipSync) {
    Write-Host "== sync source mirror: $src -> $NetBuildRoot" -ForegroundColor Cyan
    Invoke-Robocopy -From $src -To $NetBuildRoot `
        -ExcludeDirs @(
            'TOOLCHAIN', 'BUILD', 'Release', 'Debug', 'ref', 'reports',
            '.git', '__pycache__', '.pytest_cache', '.superpowers', 'NET'
        ) `
        -ExcludeFiles $artifactFiles
    # Lowercase project directory, so __FILE__ keeps the ref casing.
    Invoke-Robocopy -From (Join-Path $src 'NET') -To (Join-Path $NetBuildRoot 'net') `
        -ExcludeDirs @('Release', 'Debug') -ExcludeFiles $artifactFiles
    # The main sync excludes every NET directory; net includes this header tree.
    Invoke-Robocopy -From (Join-Path $src 'ENGINE\PROGRAM\NET') `
        -To (Join-Path $NetBuildRoot 'ENGINE\PROGRAM\NET')
}

$project = Join-Path $NetBuildRoot 'net\NET.vcproj'
if (-not (Test-Path $project)) {
    throw "net project not found after sync: $project"
}

Write-Host "== build net ($NetBuildRoot)" -ForegroundColor Cyan
# The E: mirror is a deliberately foreign build root (`__FILE__` must read
# e:\drive_v2\net\...), and the mirror excludes TOOLCHAIN, so the toolchain is
# taken from the canonical root.
$toolchain = Join-Path $BuildRoot 'TOOLCHAIN'
$buildArgs = @{
    BuildRoot = $NetBuildRoot
    AllowForeignRoot = $true
    ToolchainRoot = $toolchain
    Project = 'net'
    Configuration = $Configuration
    Rebuild = $true
    Map = $true
    PdbPathMap = $PdbPathMap
}
$buildArgs.HeaderVariantDir = $HeaderVariantDir
$buildArgs.HeaderVariantMap = $HeaderVariantMap
& $buildAll @buildArgs
if ($LASTEXITCODE -ne 0) { throw "net build failed (exit $LASTEXITCODE)" }

# Copy-back is deliberately limited to the DLL/map/PDB.  The .obj files are
# NOT synced: the caller must copy $NetBuildRoot\net\Release\*.obj (and
# link.rsp) into $BuildRoot\NET\Release before running
# tools/reccmp/build_debug.py --module net, or relink on E:.  Otherwise the
# analysis link replays the stale D: objects and reccmp measures the previous
# image (it can report 0 diffs for a real source change).
$srcDll = Join-Path $NetBuildRoot 'ENGINE\modules\net.dll'
if (-not (Test-Path $srcDll)) { throw "net.dll not produced: $srcDll" }
$dstDll = Join-Path $BuildRoot 'ENGINE\modules\net.dll'
$dstMap = Join-Path $BuildRoot 'NET\Release\net.map'
$dstPdb = Join-Path $BuildRoot 'NET\Release\net.pdb'
New-Item -ItemType Directory -Force -Path (Split-Path -Parent $dstDll) | Out-Null
New-Item -ItemType Directory -Force -Path (Split-Path -Parent $dstMap) | Out-Null
Copy-Item -LiteralPath $srcDll -Destination $dstDll -Force
$srcMap = Join-Path $NetBuildRoot 'net\Release\net.map'
if (Test-Path $srcMap) { Copy-Item -LiteralPath $srcMap -Destination $dstMap -Force }
$srcPdb = Join-Path $NetBuildRoot 'net\Release\net.pdb'
if (Test-Path $srcPdb) { Copy-Item -LiteralPath $srcPdb -Destination $dstPdb -Force }

$bytes = [IO.File]::ReadAllBytes($dstDll)
$text = [Text.Encoding]::GetEncoding(28591).GetString($bytes)
$dCount = ([regex]::Matches($text, [regex]::Escape('d:\work\k3\drive_v2'))).Count
$eCount = ([regex]::Matches($text, [regex]::Escape('e:\drive_v2'))).Count
Write-Host ("== net: e: paths={0}, d: paths={1}" -f $eCount, $dCount)
if ($dCount -gt 0) {
    Write-Warning "net.dll still contains d:\work\k3\drive_v2 paths ($dCount)"
}
Write-Host "== copied $dstDll"
