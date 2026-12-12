# verify.ps1 - проверка реконструкции: чистая сборка всех целей и сравнение с ref.
#
# Собирает ENGINE.exe и поставляемые модули из эталонного пути (по умолчанию
# d:\work\k3\drive_v2), прогоняет compare.py, формирует reports/final.csv и reports/final.md и сверяет score
# с tools/recon/accepted.json:
#   * модуль, которого нет в accepted.json, обязан совпасть на 100% и иметь
#     0 отличий PE-заголовка;
#   * модуль из accepted.json не должен опуститься ниже своего min_score;
#   * в отчёте должно быть столько целей, сколько в ref (частичный отчёт — провал).
# Любое нарушение -> exit code 1.
#
# Примеры:
#   pwsh -File tools/recon/verify.ps1                 # полная сборка с нуля + проверка
#   pwsh -File tools/recon/verify.ps1 -SkipBuild      # только сравнить уже собранное
#   pwsh -File tools/recon/verify.ps1 -Project sea_ai # один проект -> reports\sea_ai.csv/.md

[CmdletBinding()]
param(
    [string]$BuildRoot = 'd:\work\k3\drive_v2',
    [string]$RepoRoot,
    [string]$RefRoot,
    [string]$Project = '*',
    [string]$Configuration = 'Release|Win32',
    [switch]$Clean,
    [switch]$SkipBuild,
    [switch]$SkipTests,
    [switch]$NoMap,
    [string]$PdbPathMap,
    [string]$Accepted,
    [string]$Csv,
    [string]$Md,
    [string]$NetBuildRoot = 'e:\drive_v2',
    [switch]$SkipNet,
    [switch]$AllowForeignRoot,
    [string]$HeaderVariantDir,
    [string]$HeaderVariantMap
)

$ErrorActionPreference = 'Stop'

#: The one canonical build root. Its spelling is compiled into __FILE__/PDB
#: strings, so a different path is not an equivalent build unless opted in.
$CanonicalBuildRoot = 'd:\work\k3\drive_v2'

if (-not $RepoRoot) {
    $RepoRoot = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
}
$RepoRoot = [IO.Path]::GetFullPath($RepoRoot)
if (-not $RefRoot) { $RefRoot = Join-Path $RepoRoot 'ref' }
if (-not $Accepted) { $Accepted = Join-Path $PSScriptRoot 'accepted.json' }
if (-not $PdbPathMap) { $PdbPathMap = Join-Path $PSScriptRoot 'ref_pdb_paths.json' }
# Отчёт по одной цели (-Project) не должен затирать полный reports/final.csv:
# по умолчанию он пишется в reports\<Project>.csv и reports\<Project>.md.
if (-not $Csv) {
    $Csv = if ($Project -ne '*') { Join-Path $RepoRoot "reports\$Project.csv" } else { Join-Path $RepoRoot 'reports\final.csv' }
}
if (-not $Md) {
    $Md = if ($Project -ne '*') { Join-Path $RepoRoot "reports\$Project.md" } else { Join-Path $RepoRoot 'reports\final.md' }
}

$BuildRoot = [IO.Path]::GetFullPath($BuildRoot)
if (-not (Test-Path $BuildRoot)) { throw "build root not found: $BuildRoot" }
# Эталонный путь важен буквально: от него зависят __FILE__ и пути PDB в .rdata.
# Сборка из другого каталога даёт ложные расхождения по всему .rdata.
$canonicalFull = [IO.Path]::GetFullPath($CanonicalBuildRoot).TrimEnd('\')
if ($BuildRoot.TrimEnd('\') -ine $canonicalFull) {
    if (-not $AllowForeignRoot) {
        throw "build root drift: build from $CanonicalBuildRoot (got $BuildRoot); pass -AllowForeignRoot to build elsewhere"
    }
    Write-Warning "foreign build root (opt-in): $BuildRoot; the canonical root is $CanonicalBuildRoot"
}
if (-not (Test-Path $RefRoot)) { throw "ref root not found: $RefRoot" }
if (-not (Test-Path $Accepted)) { throw "accepted.json not found: $Accepted" }

$python = Get-Command python -ErrorAction SilentlyContinue
if (-not $python) { throw 'python not found in PATH' }

if (-not $SkipTests) {
    Write-Host '== tests' -ForegroundColor Cyan
    & $python.Source '-m' 'pytest' (Join-Path $PSScriptRoot 'tests') '-q'
    if ($LASTEXITCODE -ne 0) { throw "tests failed (exit $LASTEXITCODE); pytest is required — use -SkipTests to skip" }
}

if ($SkipBuild) {
    Write-Warning "SkipBuild: сравниваются уже собранные артефакты в $BuildRoot; они могут быть старше текущих исходников"
}

if (-not $SkipBuild) {
    $builder = Join-Path $BuildRoot 'tools\build_all.ps1'
    if (-not (Test-Path $builder)) { throw "build script not found: $builder" }
    $buildArgs = @{
        BuildRoot     = $BuildRoot
        Project       = $Project
        Configuration = $Configuration
        Rebuild       = $true
    }
    if (-not $NoMap) { $buildArgs['Map'] = $true }
    # /PDB: каждой цели задаётся строкой из ref: регистр пути в эталоне разный
    # (d:\Work\K3\Drive_v2\...), и без подстановки строка RSDS в .rdata не совпадает.
    if (Test-Path $PdbPathMap) { $buildArgs['PdbPathMap'] = $PdbPathMap }
    else { Write-Warning "pdb path map not found: $PdbPathMap" }
    if ($HeaderVariantDir -and $HeaderVariantMap) {
        $buildArgs['HeaderVariantDir'] = $HeaderVariantDir
        $buildArgs['HeaderVariantMap'] = $HeaderVariantMap
    }

    if ($AllowForeignRoot) { $buildArgs['AllowForeignRoot'] = $true }

    if ($Clean) {
        Write-Host "== clean intermediate directories ($BuildRoot)" -ForegroundColor Cyan
        Get-ChildItem $BuildRoot -Directory -ErrorAction SilentlyContinue |
            Where-Object { $_.Name -notin @('TOOLCHAIN', 'res', 'BUILD', 'tools') } |
            ForEach-Object {
                foreach ($sub in @('Release', 'Debug')) {
                    $p = Join-Path $_.FullName $sub
                    if (Test-Path $p) { Remove-Item -Recurse -Force $p }
                }
            }
    }

    Write-Host "== build ($BuildRoot, $Configuration)" -ForegroundColor Cyan
    & $builder @buildArgs
    if ($LASTEXITCODE -ne 0) { throw "build failed (exit $LASTEXITCODE)" }

    # SEA_OPERATOR в ref — единственная Debug-сборка: собираем её отдельно.
    if ($Project -eq '*' -and $Configuration -like 'Release*') {
        $debugArgs = @{
            BuildRoot     = $BuildRoot
            Project       = 'SEA_OPERATOR'
            Configuration = 'Debug|Win32'
            Rebuild       = $true
        }
        if (-not $NoMap) { $debugArgs['Map'] = $true }
        if (Test-Path $PdbPathMap) { $debugArgs['PdbPathMap'] = $PdbPathMap }
        if ($AllowForeignRoot) { $debugArgs['AllowForeignRoot'] = $true }
        if ($HeaderVariantDir -and $HeaderVariantMap) {
            $debugArgs['HeaderVariantDir'] = $HeaderVariantDir
            $debugArgs['HeaderVariantMap'] = $HeaderVariantMap
        }
        Write-Host '== build SEA_OPERATOR (Debug|Win32)' -ForegroundColor Cyan
        & $builder @debugArgs
        if ($LASTEXITCODE -ne 0) { throw "SEA_OPERATOR debug build failed (exit $LASTEXITCODE)" }
    }

    # net is compiled from the E: source mirror: ref records e:\drive_v2 paths,
    # and E: is exFAT, so a directory junction cannot be used there.
    if (-not $SkipNet -and ($Project -eq '*' -or $Project -ieq 'net')) {
        $netScript = Join-Path $PSScriptRoot 'build_net_e.ps1'
        $buildRootFull = ([IO.Path]::GetFullPath($BuildRoot)).TrimEnd('\')
        $netRootFull = ([IO.Path]::GetFullPath($NetBuildRoot)).TrimEnd('\')
        if ($buildRootFull -ieq $netRootFull) {
            Write-Host "== net already built from $BuildRoot" -ForegroundColor Cyan
        }
        elseif (Test-Path $netScript) {
            Write-Host "== build net from E: mirror ($NetBuildRoot)" -ForegroundColor Cyan
            & $netScript -RepoRoot $RepoRoot -BuildRoot $BuildRoot `
                -NetBuildRoot $NetBuildRoot -Configuration $Configuration `
                -PdbPathMap $PdbPathMap
            if ($LASTEXITCODE -ne 0) { throw "net E: build failed (exit $LASTEXITCODE)" }
        }
        else {
            Write-Warning "net E: build script not found: $netScript"
        }
    }
}

Write-Host '== preflight (build root / __FILE__ literals)' -ForegroundColor Cyan
$preflightArgs = @(
    (Join-Path $PSScriptRoot 'preflight.py'),
    '--ref', $RefRoot,
    '--ours', $BuildRoot
)
if ($Project -eq '*' -or $Project -match '[*?]') { $preflightArgs += '--all' } else { $preflightArgs += @('--only', $Project) }
& $python.Source @preflightArgs
if ($LASTEXITCODE -ne 0) { throw "preflight failed (exit $LASTEXITCODE): build root drift" }

Write-Host '== compare' -ForegroundColor Cyan
$compareArgs = @(
    (Join-Path $PSScriptRoot 'compare.py'),
    '--ref', $RefRoot,
    '--ours', $BuildRoot,
    '--rules', (Join-Path $PSScriptRoot 'rules.json'),
    '--out', $Csv
)
if ($Project -ne '*') { $compareArgs += @('--module', $Project) }
& $python.Source @compareArgs
if ($LASTEXITCODE -ne 0) { throw "compare failed (exit $LASTEXITCODE)" }

Write-Host '== report' -ForegroundColor Cyan
& $python.Source (Join-Path $PSScriptRoot 'report.py') '--in' $Csv '--out' $Md
if ($LASTEXITCODE -ne 0) { throw "report failed (exit $LASTEXITCODE)" }

# --- проверка по accepted.json -------------------------------------------------
# Логика вынесена в gate.py (её покрывают тесты): гейт видит цели из ref, которые
# не собраны, лишние цели, просадку score, расхождение PE-заголовка и частичный
# отчёт (--expect: число целей из ref; для -Project ожидается ровно одна).
Write-Host '== gate' -ForegroundColor Cyan
if ($Project -eq '*') {
    $expect = @(Get-ChildItem (Join-Path $RefRoot 'Modules') -Filter *.dll -File -ErrorAction SilentlyContinue).Count
    if (Test-Path (Join-Path $RefRoot 'ENGINE.exe')) { $expect++ }
} else {
    $expect = 1
}
& $python.Source (Join-Path $PSScriptRoot 'gate.py') '--csv' $Csv '--accepted' $Accepted '--expect' $expect
exit $LASTEXITCODE

