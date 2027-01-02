param([string]$Only = '')
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$out = Join-Path $root 'sd1_source\BUILD\behavior_group3'
New-Item -ItemType Directory -Force -Path $out | Out-Null

function Get-ModuleSources([string]$module)
{
    $paths = @()
    Get-ChildItem (Join-Path $root "sd1_source\$module") -Filter *.cpp | Sort-Object Name | ForEach-Object {
        $paths += "sd1_source\$module\$($_.Name)"
    }
    return ($paths -join ' ')
}

$commonLibs = 'user32.lib gdi32.lib winmm.lib'

$targets = @(
    @{
        Name = 'alphablender'
        Sources = 'test\behavior\group3_alphablender.cpp test\behavior\group3_alphablender_src.cpp sd1_source\AlphaBlender\a_base.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp'
        Includes = '/I"sd1_source\AlphaBlender"'
        Libs = $commonLibs
    }
    @{
        Name = 'binokular'
        Sources = 'test\behavior\group3_binokular.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\Binokular\BINOKULAR.cpp'
        Includes = '/I"sd1_source\Binokular"'
        Libs = $commonLibs
    }
    @{
        Name = 'fall'
        Sources = 'test\behavior\group3_fall.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\FALL\a_base.cpp sd1_source\FALL\b_fall.cpp'
        Includes = '/I"sd1_source\FALL"'
        Libs = $commonLibs
    }
    @{
        Name = 'flag'
        Sources = 'test\behavior\group3_flag.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\FLAG\a_core.cpp sd1_source\FLAG\b_math.cpp'
        Includes = '/I"sd1_source\FLAG"'
        Libs = $commonLibs
    }
    @{
        Name = 'fly'
        Sources = 'test\behavior\group3_fly.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\Fly\Fly.cpp'
        Includes = '/I"sd1_source\Fly"'
        Libs = $commonLibs
    }
    @{
        Name = 'target'
        Sources = 'test\behavior\group3_target.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'TARGET')
        Includes = '/I"sd1_source\TARGET"'
        Libs = $commonLibs
    }
    @{
        Name = 'videocamera'
        Sources = 'test\behavior\group3_videocamera.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'VideoCamera')
        Includes = '/I"sd1_source\VideoCamera"'
        Libs = 'vfw32.lib ' + $commonLibs
    }
    @{
        Name = 'wspopup'
        Sources = 'test\behavior\group3_wspopup.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'WSPOPUP')
        Includes = '/I"sd1_source\WSPOPUP"'
        Libs = $commonLibs
    }
    @{
        Name = 'ws_background'
        Sources = 'test\behavior\group3_ws_background.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'WS_BACKGROUND')
        Includes = '/I"sd1_source\WS_BACKGROUND"'
        Libs = $commonLibs
    }
    @{
        Name = 'ws_button'
        Sources = 'test\behavior\group3_ws_button.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'WS_BUTTON')
        Includes = '/I"sd1_source\WS_BUTTON"'
        Libs = $commonLibs
    }
    @{
        Name = 'ws_editstring'
        Sources = 'test\behavior\group3_ws_editstring.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'WS_EDITSTRING')
        Includes = '/I"sd1_source\WS_EDITSTRING"'
        Libs = $commonLibs
    }
    @{
        Name = 'ws_hmenu'
        Sources = 'test\behavior\group3_ws_hmenu.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'WS_HMENU')
        Includes = '/I"sd1_source\WS_HMENU"'
        Libs = $commonLibs
    }
    @{
        Name = 'ws_list'
        Sources = 'test\behavior\group3_ws_list.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'WS_LIST')
        Includes = '/I"sd1_source\WS_LIST"'
        Libs = $commonLibs
    }
    @{
        Name = 'ws_spin'
        Sources = 'test\behavior\group3_ws_spin.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'WS_SPIN')
        Includes = '/I"sd1_source\WS_SPIN"'
        Libs = $commonLibs
    }
    @{
        Name = 'ws_vcheck'
        Sources = 'test\behavior\group3_ws_vcheck.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'WS_VCHECK')
        Includes = '/I"sd1_source\WS_VCHECK"'
        Libs = $commonLibs
    }
    @{
        Name = 'ws_vmenu'
        Sources = 'test\behavior\group3_ws_vmenu.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'WS_VMENU')
        Includes = '/I"sd1_source\WS_VMENU"'
        Libs = $commonLibs
    }
    @{
        Name = 'ws_vradio'
        Sources = 'test\behavior\group3_ws_vradio.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'WS_VRADIO')
        Includes = '/I"sd1_source\WS_VRADIO"'
        Libs = $commonLibs
    }
    @{
        Name = 'xwindows'
        Sources = 'test\behavior\group3_xwindows.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'XWINDOWS')
        Includes = '/I"sd1_source\XWINDOWS"'
        Libs = $commonLibs
    }
    @{
        Name = 'sky'
        Sources = 'test\behavior\group3_sky.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp ' + (Get-ModuleSources 'sky')
        Includes = '/I"sd1_source\sky"'
        Libs = $commonLibs
    }
)

foreach ($target in $targets) {
    if ($Only -ne '' -and $target.Name -ne $Only) { continue }
    $exe = Join-Path $out ("group3_" + $target.Name + ".exe")
    $cmd = "call `"$root\sd1_source\TOOLCHAIN\setenv.cmd`" >nul && cd /d `"$root`" && cl /nologo /ML /W3 /O2 /GX- /Gy /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /I`"$root\sd1_source\COMMON_H`" /I`"$root\sd1_source`" /I`"$root\test\unit`" /I`"$root\test\integration`" /I`"$root\test\behavior`" $($target.Includes) /Fo`"$out\\`" /Fe`"$exe`" $($target.Sources) /link /OPT:REF /INCREMENTAL:NO $($target.Libs) && `"$exe`""
    Write-Host "building group3_$($target.Name)"
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    cmd /c $cmd
    $code = $LASTEXITCODE
    $ErrorActionPreference = $previous
    if ($code -ne 0) { throw "behavior test failed: group3_$($target.Name) (exit $code)" }
}
