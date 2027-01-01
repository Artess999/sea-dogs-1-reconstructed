param([switch]$SkipBuild)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$out = Join-Path $root 'sd1_source\BUILD\integration'
New-Item -ItemType Directory -Force -Path $out | Out-Null

if (-not $SkipBuild) {
    foreach ($target in @('WS_PROGRESS', 'WS_SLIDER', 'WS_HMENU', 'WS_VCHECK', 'WS_VRADIO')) {
        Remove-Item Env:\SD1_TC -ErrorAction SilentlyContinue
        & pwsh -NoProfile -File (Join-Path $root 'tools\recon\build.ps1') -Target $target | Out-Null
        if ($LASTEXITCODE -ne 0) { throw "build failed for $target" }
    }
}

$cmd = "call `"$root\sd1_source\TOOLCHAIN\setenv.cmd`" >nul && cd /d `"$root`" && cl /nologo /ML /W3 /O2 /GX- /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /I`"$root\sd1_source\COMMON_H`" /I`"$root\sd1_source`" /I`"$root\test\integration`" /Fo`"$out\\`" /Fe`"$out\widget_integration_tests.exe`" test\integration\test_widgets.cpp test\integration\fake_api_stubs.cpp && `"$out\widget_integration_tests.exe`""
$previous = $ErrorActionPreference
$ErrorActionPreference = 'Continue'
cmd /c $cmd
$code = $LASTEXITCODE
$ErrorActionPreference = $previous
if ($code -ne 0) { throw "integration tests failed with exit code $code" }
