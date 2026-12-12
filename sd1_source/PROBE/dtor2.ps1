$ErrorActionPreference = 'Stop'
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$tc = Join-Path $here '..\TOOLCHAIN\setenv.cmd'
$out = Join-Path $here '..\BUILD\\PROBE\\dtor2'
New-Item -ItemType Directory -Force -Path $out | Out-Null
$cmd = "call `"$tc`" >nul && cd /d `"$here`" && " +
    "cl /nologo /MT /W3 /O2 /GX /Zi /c /Fo`"$out\\`" /Fd`"$out\\c.pdb`" dtor2.cpp && " +
    "link /nologo /dll /machine:I386 /incremental:no /FIXED:NO /DEBUG /OPT:REF /OPT:ICF " +
    "/PDB:`"$out\\dtor2.pdb`" /OUT:`"$out\\dtor2.dll`" `"$out\\dtor2.obj`" " +
    "kernel32.lib user32.lib"
cmd /c $cmd
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
Write-Host "built $out\dtor2.dll"
