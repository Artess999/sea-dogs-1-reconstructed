# get_psdk2002_libs.ps1 - ставит User32.Lib от Platform SDK July 2002 в TOOLCHAIN.
#
# Зачем: у ref в Rich-заголовке `Lighter` есть записи `0x5D/2067` - импортная библиотека,
# собранная билдом 7.10.2067. В PSDK 2003 (входит в TOOLCHAIN) все импортные библиотеки
# собраны билдом 2179, поэтому Rich-заголовок не совпадал с эталоном. В Platform SDK July 2002
# (MSDN Disc 1826, October 2002) `User32.Lib` собран 2067-м билдом - это ровно те две записи.
#
# Важно: `Kernel32.Lib` менять не нужно и нельзя. Линкер берёт его из `TOOLCHAIN\VC7\lib`
# (она идёт в LIB раньше PSDK), и там он 2179 - как у ref; подмена на 2067 ломает Rich.
#
# Скрипт берёт только один файл из CORESDK-COMMON.2.0.CAB образа MSDN Disc 1826 на
# archive.org (весь 7,8-ГБ ISO не нужен), проверяет SHA-256 и кладёт его в
# k3_source\TOOLCHAIN\PSDK\Lib (прежняя версия сохраняется как User32.Lib.2179.bak).
#
#   pwsh -File tools/recon/get_psdk2002_libs.ps1
#   pwsh -File tools/recon/get_psdk2002_libs.ps1 -Check   # только проверить, что стоит
#
# После установки Rich-заголовок `Lighter` совпадает с ref (rich=ok); на код это не влияет
# (остаются те же 171 Б из-за ICF).

[CmdletBinding()]
param(
    [string]$RepoRoot,
    [string]$Toolchain,
    [string]$CacheDir,
    [switch]$Check
)

$ErrorActionPreference = 'Stop'

if (-not $RepoRoot) { $RepoRoot = Split-Path -Parent (Split-Path -Parent $PSScriptRoot) }
if (-not $Toolchain) { $Toolchain = Join-Path $RepoRoot 'k3_source\TOOLCHAIN' }
if (-not $CacheDir) { $CacheDir = Join-Path $env:TEMP 'psdk2002' }
$libDir = Join-Path $Toolchain 'PSDK\Lib'
if (-not (Test-Path $libDir)) { throw "PSDK lib dir not found: $libDir" }

$CabUrl = 'https://archive.org/download/msdn-disc1826-october-2002-x09-06126/1_OCT02ENGPROOS.iso/ENGLISH%2FPLATSDK%2FSETUP%2FCORESDK-COMMON.2.0.CAB'
$CabSha256 = 'CFB7E53B2BA5AE7D5F800FB5B5BF8D5D0E23029412856547AA140F641EC3774E'
$CabMember = 'User32_Lib.95CE7DF8_A68D_11D2_A852_00C04FC2A854'
$Dest = Join-Path $libDir 'User32.Lib'
$Sha256 = '0E3B9285CBDC030FDD124C9F45FA522E9F8D2476BFC383C6D17257BE56000DE2'

function Get-Sha256([string]$Path) { (Get-FileHash -LiteralPath $Path -Algorithm SHA256).Hash }

if ((Test-Path $Dest) -and (Get-Sha256 $Dest) -eq $Sha256) {
    if ($Check) { Write-Host 'PSDK July 2002 User32.Lib: installed' }
    else { Write-Host 'PSDK July 2002 User32.Lib already installed' }
    exit 0
}
if ($Check) {
    Write-Host 'PSDK July 2002 User32.Lib: NOT installed (run without -Check)'
    exit 1
}

New-Item -ItemType Directory -Force -Path $CacheDir | Out-Null
$cab = Join-Path $CacheDir 'CORESDK-COMMON.2.0.CAB'
if (-not (Test-Path $cab) -or (Get-Sha256 $cab) -ne $CabSha256) {
    Write-Host "downloading $CabUrl"
    Invoke-WebRequest -Uri $CabUrl -OutFile $cab -UseBasicParsing
}
if ((Get-Sha256 $cab) -ne $CabSha256) { throw "cab SHA-256 mismatch: $cab" }

$expand = Join-Path $env:SystemRoot 'System32\expand.exe'
if (-not (Test-Path $expand)) { throw 'expand.exe not found' }
$out = Join-Path $CacheDir 'extract'
if (Test-Path $out) { Remove-Item $out -Recurse -Force }
New-Item -ItemType Directory -Force -Path $out | Out-Null
& $expand $cab -F:* $out | Out-Null
if ($LASTEXITCODE -ne 0) { throw "expand failed (exit $LASTEXITCODE)" }

$src = Join-Path $out $CabMember
if (-not (Test-Path $src)) { throw "missing in cab: $CabMember" }
if ((Get-Sha256 $src) -ne $Sha256) {
    # expand может создать короткое 8.3-имя; ищем по префиксу
    $alt = Get-ChildItem $out -Filter 'User32_Lib.*' | Select-Object -First 1
    if (-not $alt) { throw "unexpected content: $CabMember" }
    $src = $alt.FullName
    if ((Get-Sha256 $src) -ne $Sha256) { throw "unexpected content: $CabMember" }
}

if (Test-Path $Dest) {
    $bak = "$Dest.2179.bak"
    if (-not (Test-Path $bak)) { Copy-Item -LiteralPath $Dest -Destination $bak }
}
Copy-Item -LiteralPath $src -Destination $Dest -Force
Write-Host "installed $Dest"
Write-Host 'done: rebuild modules to get rich=ok (Lighter: 0x5D/2067 x2 + 0x5D/2179 x3)'
