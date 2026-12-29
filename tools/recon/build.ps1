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
$resources = @(Get-ChildItem $src -Filter *.rc | Sort-Object Name)

$build = Join-Path $root "sd1_source\BUILD\$Target"
$resDir = Join-Path $build 'res'
$objAcc = Join-Path $build 'obj'
$objAna = Join-Path $build 'obj_debug'
$accOut = Join-Path $build "accepted\$($t.filename)"
$anaOut = Join-Path $build "analysis\$($t.filename)"
$accPdb = Join-Path $build "accepted\$($t.filename -replace '\.(dll|exe)$', '.pdb')"
$anaPdb = Join-Path $build "analysis\$($t.filename -replace '\.(dll|exe)$', '.pdb')"
$log = Join-Path $build 'build.log'

# Game-ready overlay: sd1_source/BUILD/game/ENGINE.exe + MODULES/*.dll.
# The per-target accepted/analysis directories stay unchanged for reccmp.
$gameRoot = Join-Path $root 'sd1_source\BUILD\game'
if ($t.kind -eq 'exe') {
    $stageOut = Join-Path $gameRoot $t.filename
} else {
    $stageOut = Join-Path $gameRoot "MODULES\$($t.filename)"
}

foreach ($d in @($objAcc, $objAna, $resDir, (Split-Path $accOut -Parent), (Split-Path $anaOut -Parent), (Split-Path $stageOut -Parent))) {
    New-Item -ItemType Directory -Force -Path $d | Out-Null
}
Set-Content -Path $log -Value "target $Target ($($t.kind)) phase=$Phase" -Encoding ascii

$defines = (($t.defines | ForEach-Object { "/D $_" }) -join ' ')
$cflags = ((@('/ML', '/W3', '/O2', '/GX-', '/FD', '/nologo', '/c', "/I`"$root\sd1_source\COMMON_H`"", "/I`"$root\sd1_source`"") + @($t.cflags)) | Where-Object { $_ }) -join ' '
$libs = ((@('kernel32.lib', 'user32.lib', 'gdi32.lib', 'winspool.lib', 'comdlg32.lib',
        'advapi32.lib', 'shell32.lib', 'ole32.lib', 'oleaut32.lib', 'uuid.lib',
        'odbc32.lib', 'odbccp32.lib') + @($t.libs)) | Where-Object { $_ }) -join ' '
$subsystem = if ($t.kind -eq 'dll') { '/dll' } else { '/subsystem:windows' }
$fixedFlag = if ($t.kind -eq 'exe') { '/FIXED' } else { '/FIXED:NO' }
$ldflags = ((@('/nologo', '/machine:I386', '/incremental:no', $fixedFlag, '/OPT:REF', '/OPT:ICF') + @($t.ldflags)) | Where-Object { $_ }) -join ' '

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

function Find-Rc {
    $cmd = Get-Command rc.exe -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
    $roots = @()
    if (${env:ProgramFiles(x86)}) { $roots += (Join-Path ${env:ProgramFiles(x86)} 'Windows Kits\10\bin') }
    $roots += 'C:\Program Files (x86)\Windows Kits\10\bin'
    foreach ($rootDir in ($roots | Where-Object { $_ -and (Test-Path $_) })) {
        $candidate = Get-ChildItem $rootDir -Directory -ErrorAction SilentlyContinue |
            Sort-Object Name -Descending |
            ForEach-Object { Join-Path $_.FullName 'x86\rc.exe' } |
            Where-Object { Test-Path $_ } | Select-Object -First 1
        if ($candidate) { return $candidate }
    }
    throw "rc.exe not found (install the Windows SDK or put rc.exe on PATH)"
}

$resObjs = @()
if ($resources.Count -gt 0) {
    $rcExe = Find-Rc
    foreach ($resource in $resources) {
        $stem = $resource.BaseName
        $resFile = Join-Path $resDir "$stem.res"
        $resObj = Join-Path $resDir "$stem.res.obj"
        Run-Cmd "cd /d `"$src`" && `"$rcExe`" /nologo /fo `"$resFile`" `"$($resource.FullName)`" && cvtres /nologo /machine:ix86 /out:`"$resObj`" `"$resFile`"" "resource ($stem)"
        $resObjs += $resObj
    }
}

function Compile([string]$objDir, [string]$pdbName, [bool]$debug) {
    $files = ($sources -join ' ')
    $extra = if ($debug) { '/Zi' } else { '' }
    $fileCflags = $t.file_cflags
    if ($fileCflags) {
        $flaggedNames = @($fileCflags.PSObject.Properties.Name)
        $flagged = @($sources | Where-Object { $flaggedNames -contains $_ })
        $plain = @($sources | Where-Object { $flaggedNames -notcontains $_ })
        if ($plain.Count -gt 0) {
            Run-Cmd "cd /d `"$src`" && cl $cflags $extra $defines /Fo`"$objDir\\`" /Fd`"$pdbName`" $($plain -join ' ')" "compile ($objDir)"
        }
        foreach ($source in $flagged) {
            $fc = ((@($cflags) + @($fileCflags.$source)) | Where-Object { $_ }) -join ' '
            Run-Cmd "cd /d `"$src`" && cl $fc $extra $defines /Fo`"$objDir\\`" /Fd`"$pdbName`" $source" "compile ($objDir / $source)"
        }
        return
    }
    Run-Cmd "cd /d `"$src`" && cl $cflags $extra $defines /Fo`"$objDir\\`" /Fd`"$pdbName`" $files" "compile ($objDir)"
}

function Link-Output([string]$objDir, [string]$out, [string]$pdb, [bool]$debug) {
    $objs = (Get-ChildItem $objDir -Filter *.obj | ForEach-Object { "`"$($_.FullName)`"" }) -join ' '
    if (-not $objs) { throw "no objects in $objDir" }
    $resArgs = (($resObjs | ForEach-Object { "`"$_`"" }) -join ' ')
    $extra = if ($debug) { "/DEBUG /PDB:`"$pdb`" /OPT:REF" } else { '' }
    Run-Cmd "link $ldflags $subsystem $extra /OUT:`"$out`" $objs $resArgs $libs" "link ($out)"
}

if ($Phase -in @('both', 'accepted')) {
    Compile $objAcc (Join-Path $build 'accepted\vc60.pdb') $false
    Link-Output $objAcc $accOut $accPdb $false
    Copy-Item -LiteralPath $accOut -Destination $stageOut -Force
    Write-Host "staged $stageOut"
}
if ($Phase -in @('both', 'analysis')) {
    Compile $objAna (Join-Path $build 'analysis\vc60.pdb') $true
    Link-Output $objAna $anaOut $anaPdb $true
}
Write-Host "built $Target"
