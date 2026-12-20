param([string]$Dir="C:\Program Files (x86)\1C\Sea Dogs",[string]$Out="$env:TEMP\opencode\townspin",[int]$Wait=2500,[int]$Frames=6,[int]$IntervalMs=500,[bool]$Copy=$true)
Get-Process ENGINE -ErrorAction SilentlyContinue | Stop-Process -Force
Start-Sleep -Milliseconds 200
if($Copy){
  $stage=Join-Path (Split-Path -Parent $PSScriptRoot) 'sd1_source\BUILD\game'
  if(-not (Test-Path $stage)){ throw "missing staged build: $stage" }
  $modules=Join-Path $Dir 'MODULES'
  New-Item -ItemType Directory -Force -Path $modules | Out-Null
  Copy-Item -LiteralPath (Join-Path $stage 'ENGINE.exe') -Destination (Join-Path $Dir 'ENGINE.exe') -Force
  Copy-Item -Path (Join-Path $stage 'MODULES\*') -Destination $modules -Force
  Write-Host "copied staged build to $Dir"
}
Add-Type -AssemblyName System.Drawing
New-Item -ItemType Directory -Force -Path $Out | Out-Null
Remove-Item (Join-Path $Out '*.png') -ErrorAction SilentlyContinue
Add-Type @"
using System;
using System.Runtime.InteropServices;
public static class W32sp {
  [DllImport("user32.dll")] public static extern bool SetCursorPos(int X, int Y);
  [DllImport("user32.dll")] public static extern void mouse_event(uint flags, uint dx, uint dy, uint data, UIntPtr extra);
  [DllImport("user32.dll")] public static extern void keybd_event(byte bVk, byte bScan, uint dwFlags, UIntPtr dwExtraInfo);
  [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr hWnd);
}
"@
$p=Start-Process -FilePath (Join-Path $Dir 'ENGINE.exe') -WorkingDirectory $Dir -PassThru
# Skip the boot logo videos with Esc while the window comes up.
$sw=[System.Diagnostics.Stopwatch]::StartNew()
$nextEsc=500
while($sw.ElapsedMilliseconds -lt $Wait){
  Start-Sleep -Milliseconds 100
  if($p.HasExited){ break }
  $p.Refresh()
  if($p.MainWindowHandle -ne 0 -and $sw.ElapsedMilliseconds -ge $nextEsc){
    [void][W32sp]::SetForegroundWindow($p.MainWindowHandle)
    [W32sp]::keybd_event(0x1B,0,0,[UIntPtr]::Zero); Start-Sleep -Milliseconds 40
    [W32sp]::keybd_event(0x1B,0,2,[UIntPtr]::Zero)
    $nextEsc += 150
  }
}
$p.Refresh()
if($p.MainWindowHandle -ne 0){ [void][W32sp]::SetForegroundWindow($p.MainWindowHandle) }
Start-Sleep -Milliseconds 250
[void][W32sp]::SetCursorPos(575,185); Start-Sleep -Milliseconds 200
[W32sp]::mouse_event(2,0,0,0,[UIntPtr]::Zero); Start-Sleep -Milliseconds 80
[W32sp]::mouse_event(4,0,0,0,[UIntPtr]::Zero)
Start-Sleep -Milliseconds 1500
[W32sp]::keybd_event(0x1B,0,0,[UIntPtr]::Zero); Start-Sleep -Milliseconds 80
[W32sp]::keybd_event(0x1B,0,2,[UIntPtr]::Zero)
Start-Sleep -Milliseconds 3200
for($i=1;$i -le $Frames;$i++){
  $bmp=New-Object System.Drawing.Bitmap 1280,720
  $g=[System.Drawing.Graphics]::FromImage($bmp)
  $g.CopyFromScreen(0,0,0,0,$bmp.Size)
  $bmp.Save((Join-Path $Out ("f{0:d2}.png" -f $i)),[System.Drawing.Imaging.ImageFormat]::Png)
  $g.Dispose(); $bmp.Dispose()
  Start-Sleep -Milliseconds $IntervalMs
}
$p.Refresh(); "alive=$(-not $p.HasExited) responding=$($p.Responding)"
Get-Process ENGINE -ErrorAction SilentlyContinue | Stop-Process -Force
