param(
    [string[]]$Target,
    [ValidateSet('accepted', 'both')][string]$Phase = 'accepted',
    [switch]$Clean,
    [switch]$SkipExisting
)
# Build targets in order and stage accepted outputs into
# sd1_source/BUILD/game/{ENGINE.exe,MODULES/*.dll}.
$ErrorActionPreference = 'Stop'

$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$tablePath = Join-Path $root 'tools\recon\targets.json'
if (-not (Test-Path $tablePath)) { throw "missing $tablePath; run tools\recon\bootstrap_targets.py" }
$data = Get-Content $tablePath -Raw | ConvertFrom-Json

$names = if ($Target -and $Target.Count -gt 0) {
    $Target
} else {
    @($data.PSObject.Properties | ForEach-Object { $_.Name })
}

foreach ($name in $names) {
    if (-not $data.PSObject.Properties[$name]) { throw "unknown target $name" }
}

$gameRoot = Join-Path $root 'sd1_source\BUILD\game'
if ($Clean -and (Test-Path $gameRoot)) {
    Remove-Item -LiteralPath $gameRoot -Recurse -Force
}

$buildScript = Join-Path $PSScriptRoot 'build.ps1'
$failed = @()
foreach ($name in $names) {
    $t = $data.PSObject.Properties[$name].Value
    $stageOut = if ($t.kind -eq 'exe') {
        Join-Path $gameRoot $t.filename
    } else {
        Join-Path $gameRoot "MODULES\$($t.filename)"
    }
    $accepted = Join-Path $root "sd1_source\BUILD\$name\accepted\$($t.filename)"
    if ($SkipExisting -and (Test-Path $accepted) -and (Test-Path $stageOut)) {
        Write-Host "== $name stage up to date"
        continue
    }
    Write-Host "== $name ($($names.Count) targets)"
    try {
        & $buildScript -Target $name -Phase $Phase
    } catch {
        Write-Host "FAILED $name : $_"
        $failed += $name
    }
}

if ($failed.Count -gt 0) {
    throw "build failed for $($failed.Count) target(s): $($failed -join ', ')"
}
Write-Host "built and staged $($names.Count) target(s) into $gameRoot"
