$ErrorActionPreference = 'Stop'
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$root = Resolve-Path (Join-Path $here '..\..')
$tc = Join-Path $here '..\TOOLCHAIN\setenv.cmd'
$out = Join-Path $here '..\BUILD\PROBE\pm'
New-Item -ItemType Directory -Force -Path $out | Out-Null
$cmd = "call `"$tc`" >nul && cd /d `"$here`" && " +
    "cl /nologo /ML /W3 /O2 /GX- /Zi /c " +
    "/I`"$root\sd1_source\COMMON_H`" /I`"$root\sd1_source`" " +
    "/DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS " +
    "/Fo`"$out\\`" /Fd`"$out\\pm.pdb`" pm.cpp"
cmd /c $cmd
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
Write-Host "built $out\pm.obj"
