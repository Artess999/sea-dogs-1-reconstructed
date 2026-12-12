# reccmp venv: the tool is installed from the local checkout, not from PyPI.
param(
    [string]$ReccmpRoot = 'D:\reccmp',
    [string]$Venv = (Join-Path (Split-Path -Parent (Split-Path -Parent $PSScriptRoot)) '.venv-reccmp')
)

$ErrorActionPreference = 'Stop'
if (-not (Test-Path (Join-Path $ReccmpRoot 'pyproject.toml'))) {
    throw "reccmp checkout not found at $ReccmpRoot (pass -ReccmpRoot)"
}
if (-not (Test-Path $Venv)) {
    python -m venv $Venv
}
$python = Join-Path $Venv 'Scripts\python.exe'
& $python -m pip install --upgrade pip --quiet
# "editable" so edits in the checkout are picked up without reinstalling
& $python -m pip install -e $ReccmpRoot
# Optional: C-accelerated SequenceMatcher. reccmp uses it automatically when the
# import succeeds; without it the builtin difflib is used (same results, slower).
try {
    & $python -m pip install --quiet cydifflib
} catch {
    Write-Warning "cydifflib not installed; reccmp will use the builtin difflib"
}
& $python -c "import reccmp; print('reccmp from', reccmp.__file__)"
