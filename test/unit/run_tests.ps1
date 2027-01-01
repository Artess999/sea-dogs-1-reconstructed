$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$out = Join-Path $root 'sd1_source\BUILD\unit'
New-Item -ItemType Directory -Force -Path $out | Out-Null
$sources = @(
    'test\unit\test_main.cpp',
    'test\unit\test_helpers.cpp',
    'test\unit\test_engine_error.cpp',
    'test\unit\test_engine_layout.cpp',
    'test\unit\test_skip_time_layout.cpp',
    'test\unit\test_r016_helpers.cpp',
    'sd1_source\ENGINE\g02_error.cpp'
) -join ' '
$cmd = "call `"$root\sd1_source\TOOLCHAIN\setenv.cmd`" >nul && cd /d `"$root`" && cl /nologo /ML /W3 /O2 /GX- /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /I`"$root\sd1_source\COMMON_H`" /I`"$root\sd1_source`" /Fo`"$out\\`" /Fe`"$out\sd1_unit_tests.exe`" $sources && `"$out\sd1_unit_tests.exe`""
$previous = $ErrorActionPreference
$ErrorActionPreference = 'Continue'
cmd /c $cmd
$code = $LASTEXITCODE
$ErrorActionPreference = $previous
if ($code -ne 0) { throw "unit tests failed with exit code $code" }
