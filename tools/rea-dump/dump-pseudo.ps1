#requires -Version 5.1
<#
.SYNOPSIS
  Deprecated alias for a full dump.

.DESCRIPTION
  A pseudocode-only tree would violate the complete-contract rule, so this
  script now runs a full dump through dump.py. It accepts the same parameters
  as dump-all.ps1 (plus the legacy -TempRoot, accepted but unused) and forwards
  the mapped values to dump.py.

.PARAMETER Provider
  ida, ghidra or both (default both).

.PARAMETER Only
  Module stem (e.g. SCRIPT_LIBRIARY). Omit for all targets.

.PARAMETER Max
  Limit to the first N targets (smoke test). 0 = all.

.PARAMETER Repo
  Repository root (default: the repository containing this script).

.PARAMETER TempRoot
  Legacy NTFS working directory; unused (dump.py uses the system temp dir).
#>
param(
    [ValidateSet('ida', 'ghidra', 'both')]
    [string]$Provider = 'both',
    [string]$Only = "",
    [int]$Max = 0,
    [string]$Repo = "",
    [string]$TempRoot = "",
    [switch]$Force,
    [switch]$Exact,
    [switch]$Strict,
    [int]$Jobs = 0
)

$ErrorActionPreference = "Stop"

Write-Host "dump-pseudo.ps1 is deprecated; running a full dump"

$pyArgs = @((Join-Path $PSScriptRoot "dump.py"), "--provider", $Provider)
if ($Only) { $pyArgs += @("--only", $Only) }
if ($Max -gt 0) { $pyArgs += @("--max-modules", ([string]$Max)) }
if ($Repo) { $pyArgs += @("--ref-root", (Join-Path $Repo "ref")) }
if ($Force) { $pyArgs += "--force" }
if ($Exact) { $pyArgs += "--exact" }
if ($Strict) { $pyArgs += "--strict" }
if ($Jobs -gt 0) { $pyArgs += @("--jobs", ([string]$Jobs)) }

& python @pyArgs
exit $LASTEXITCODE
