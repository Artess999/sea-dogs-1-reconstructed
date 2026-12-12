$ErrorActionPreference = 'Stop'
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$tc = Join-Path $here '..\TOOLCHAIN\setenv.cmd'
$out = Join-Path $here '..\BUILD\PROBE'
New-Item -ItemType Directory -Force -Path $out | Out-Null

$cmd = "call `"$tc`" >nul && cd /d `"$here`" && " +
    "cl /nologo /MT /W3 /O2 /GX /YX /Zi /FD /c /Fo`"$out\\`" /Fd`"$out\\compile.pdb`" probe.cpp && " +
    "link /nologo /dll /machine:I386 /incremental:no /FIXED:NO /DEBUG " +
    "/PDB:`"$out\\probe.pdb`" /OUT:`"$out\\probe.dll`" `"$out\\probe.obj`" " +
    "kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib " +
    "shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib"

cmd /c $cmd
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
Write-Host "built $out\probe.dll"
