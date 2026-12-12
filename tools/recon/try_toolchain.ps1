param(
    [Parameter(Mandatory = $true)][string]$SourceDir,
    [string]$Target = 'TOUCH'
)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$bin = Join-Path $root 'sd1_source\TOOLCHAIN\VC98\BIN'
$backup = Join-Path $bin '_candidate_backup'
New-Item -ItemType Directory -Force -Path $backup | Out-Null

$files = @('c1.dll', 'c1xx.dll', 'c2.dll')
foreach ($f in $files) {
    if (-not (Test-Path (Join-Path $backup $f))) {
        Copy-Item (Join-Path $bin $f) (Join-Path $backup $f) -Force
    }
    Copy-Item (Join-Path $SourceDir $f) (Join-Path $bin $f) -Force
}

try {
    foreach ($f in $files) {
        $v = (Get-Item (Join-Path $bin $f)).VersionInfo.FileVersion
        Write-Host "$f $v"
    }
    powershell -ExecutionPolicy Bypass -File (Join-Path $root 'tools\recon\build.ps1') -Target $Target -Phase analysis
    python tools\recon\toolchain_fingerprint.py --target $Target --ours (Join-Path $root "sd1_source\BUILD\$Target\analysis\$Target.dll")
    & (Join-Path $root '.venv-reccmp\Scripts\reccmp-reccmp.exe') --target $Target --nolib
} finally {
    foreach ($f in $files) {
        Copy-Item (Join-Path $backup $f) (Join-Path $bin $f) -Force
    }
}
