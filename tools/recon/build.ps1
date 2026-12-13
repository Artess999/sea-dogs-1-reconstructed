param(
    [Parameter(Mandatory = $true)][string]$Target,
    [ValidateSet('both', 'accepted', 'analysis')][string]$Phase = 'both'
)
$ErrorActionPreference = 'Stop'

$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$tablePath = Join-Path $root 'tools\recon\targets.json'
if (-not (Test-Path $tablePath)) { throw "missing $tablePath; run tools\recon\bootstrap_targets.py" }
$data = Get-Content $tablePath -Raw | ConvertFrom-Json
$prop = $data.PSObject.Properties[$Target]
if (-not $prop) { throw "unknown target $Target" }
$t = $prop.Value

$src = Join-Path $root "sd1_source\$Target"
if (-not (Test-Path $src)) { throw "no source directory $src" }
$sources = @(Get-ChildItem $src -Filter *.cpp | ForEach-Object { $_.Name })
if ($sources.Count -eq 0) { throw "no .cpp sources in $src" }

$build = Join-Path $root "sd1_source\BUILD\$Target"
$objAcc = Join-Path $build 'obj'
$objAna = Join-Path $build 'obj_debug'
$accOut = Join-Path $build "accepted\$($t.filename)"
$anaOut = Join-Path $build "analysis\$($t.filename)"
$accPdb = Join-Path $build "accepted\$($t.filename -replace '\.(dll|exe)$', '.pdb')"
$anaPdb = Join-Path $build "analysis\$($t.filename -replace '\.(dll|exe)$', '.pdb')"
$log = Join-Path $build 'build.log'

foreach ($d in @($objAcc, $objAna, (Split-Path $accOut -Parent), (Split-Path $anaOut -Parent))) {
    New-Item -ItemType Directory -Force -Path $d | Out-Null
}
Set-Content -Path $log -Value "target $Target ($($t.kind)) phase=$Phase" -Encoding ascii

$defines = (($t.defines | ForEach-Object { "/D $_" }) -join ' ')
$cflags = ((@('/ML', '/W3', '/O2', '/GX-', '/FD', '/nologo', '/c', "/I`"$root\sd1_source\COMMON_H`"", "/I`"$root\sd1_source`"") + @($t.cflags)) | Where-Object { $_ }) -join ' '
$libs = ((@('kernel32.lib', 'user32.lib', 'gdi32.lib', 'winspool.lib', 'comdlg32.lib',
        'advapi32.lib', 'shell32.lib', 'ole32.lib', 'oleaut32.lib', 'uuid.lib',
        'odbc32.lib', 'odbccp32.lib') + @($t.libs)) | Where-Object { $_ }) -join ' '
$subsystem = if ($t.kind -eq 'dll') { '/dll' } else { '/subsystem:windows' }
$ldflags = ((@('/nologo', '/machine:I386', '/incremental:no', '/FIXED:NO', '/OPT:REF', '/OPT:ICF') + @($t.ldflags)) | Where-Object { $_ }) -join ' '

function Run-Cmd([string]$body, [string]$label) {
    Write-Host "== $Target $label"
    $cmd = "call `"$root\sd1_source\TOOLCHAIN\setenv.cmd`" >nul && cd /d `"$root`" && $body"
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    cmd /c $cmd 2>&1 | Tee-Object -FilePath $log -Append
    $code = $LASTEXITCODE
    $ErrorActionPreference = $previous
    if ($code -ne 0) { throw "$label failed with exit code $code (see $log)" }
}

function Compile([string]$objDir, [string]$pdbName, [bool]$debug) {
    $files = ($sources -join ' ')
    $extra = if ($debug) { '/Zi' } else { '' }
    Run-Cmd "cd /d `"$src`" && cl $cflags $extra $defines /Fo`"$objDir\\`" /Fd`"$pdbName`" $files" "compile ($objDir)"
}

function Link-Output([string]$objDir, [string]$out, [string]$pdb, [bool]$debug) {
    $objs = (Get-ChildItem $objDir -Filter *.obj | ForEach-Object { "`"$($_.FullName)`"" }) -join ' '
    if (-not $objs) { throw "no objects in $objDir" }
    $extra = if ($debug) { "/DEBUG /PDB:`"$pdb`" /OPT:REF /OPT:ICF" } else { '' }
    Run-Cmd "link $ldflags $subsystem $extra /OUT:`"$out`" $objs $libs" "link ($out)"
}

if ($Phase -in @('both', 'accepted')) {
    Compile $objAcc (Join-Path $build 'accepted\vc60.pdb') $false
    Link-Output $objAcc $accOut $accPdb $false
}
if ($Phase -in @('both', 'analysis')) {
    Compile $objAna (Join-Path $build 'analysis\vc60.pdb') $true
    Link-Output $objAna $anaOut $anaPdb $true
}
Write-Host "built $Target"
