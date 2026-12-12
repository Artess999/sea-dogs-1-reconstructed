#requires -Version 5.1
<#
.SYNOPSIS
  Full offline REA dump via dump.py (IDA + Ghidra, atomic publish).

.DESCRIPTION
  Thin wrapper over tools/rea-dump/dump.py, which runs the headless IDA and/or
  Ghidra analysers, assembles the contract trees and publishes them atomically
  under ref/rea/<provider>/<Module>/.

  The old `rea` CLI / node / recover.py pipeline is replaced by this wrapper;
  it maps the legacy parameters onto dump.py and forwards the rest.

.PARAMETER Provider
  ida, ghidra or both (default both).

.PARAMETER Only
  Module stem (e.g. SCRIPT_LIBRIARY). Omit for all targets.

.PARAMETER Max
  Limit to the first N targets (smoke test). 0 = all.

.PARAMETER Repo
  Repository root (default: the repository containing this script).
#>
param(
    [ValidateSet('ida', 'ghidra', 'both')]
    [string]$Provider = 'both',
    [string]$Only = "",
    [int]$Max = 0,
    [string]$Repo = "",
    [switch]$Force,
    [switch]$Exact,
    [switch]$Strict,
    [int]$Jobs = 0
)

$ErrorActionPreference = "Stop"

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
