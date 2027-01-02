param([string]$Only = '')
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$out = Join-Path $root 'sd1_source\BUILD\behavior'
New-Item -ItemType Directory -Force -Path $out | Out-Null

$targets = @(
    @{
        Name = 'ballistic'
        Sources = 'test\behavior\test_group1_ballistic.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\BALLISTIC\a_base.cpp sd1_source\BALLISTIC\b_trail.cpp sd1_source\BALLISTIC\c_ballistic.cpp sd1_source\BALLISTIC\d_cloud.cpp'
    }
    @{
        Name = 'canclouds'
        Sources = 'test\behavior\test_group1_canclouds.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\CANCLOUDS\CANCLOUDS.cpp'
    }
    @{
        Name = 'touch'
        Sources = 'test\behavior\test_group1_touch.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\TOUCH\TOUCH.cpp'
    }
    @{
        Name = 'coordinator'
        Sources = 'test\behavior\test_group1_coordinator.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\coordinator\coordinator.cpp'
    }
    @{
        Name = 'exp_piece'
        Sources = 'test\behavior\test_group1_exp_piece.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\exp_piece\BASE.cpp sd1_source\exp_piece\exp_piece.cpp'
    }
    @{
        Name = 'fish'
        Sources = 'test\behavior\test_group1_fish.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\Fish\a_fish_unit.cpp sd1_source\Fish\b_fish.cpp sd1_source\Fish\c_fish_group.cpp'
    }
    @{
        Name = 'fireplace2'
        Sources = 'test\behavior\test_group1_fireplace2.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group1_sound_stubs.cpp sd1_source\FirePlace2\FIREPLACE2.cpp'
    }
    @{
        Name = 'fort'
        Sources = 'test\behavior\test_group1_fort.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\FORT\a_base.cpp sd1_source\FORT\b_fort.cpp sd1_source\FORT\c_target.cpp'
    }
    @{
        Name = 'cannon'
        Sources = 'test\behavior\test_group1_cannon.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\CANNON\0_data.cpp sd1_source\CANNON\a_idf.cpp sd1_source\CANNON\b_world.cpp sd1_source\CANNON\c_cannon.cpp sd1_source\CANNON\d_actions.cpp sd1_source\CANNON\e_fire.cpp'
    }
    @{
        Name = 'fantoms'
        Sources = 'test\behavior\test_group1_fantoms.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\FANTOMS\a_fantoms.cpp sd1_source\FANTOMS\b_idf.cpp sd1_source\FANTOMS\c_ship.cpp sd1_source\FANTOMS\d_data.cpp sd1_source\FANTOMS\e_data2.cpp'
    }
    @{
        Name = 'navigator'
        Sources = 'test\behavior\test_group1_navigator.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\fake_api2d_stubs.cpp sd1_source\NAVIGATOR\0_data.cpp sd1_source\NAVIGATOR\a_base.cpp sd1_source\NAVIGATOR\b_idf.cpp sd1_source\NAVIGATOR\c_world.cpp sd1_source\NAVIGATOR\d_map.cpp sd1_source\NAVIGATOR\e_entity.cpp sd1_source\NAVIGATOR\g_helpers.cpp sd1_source\NAVIGATOR\h_mapui.cpp sd1_source\NAVIGATOR\h_mapui_reducemip.cpp sd1_source\NAVIGATOR\i_clock.cpp sd1_source\NAVIGATOR\j_process.cpp sd1_source\NAVIGATOR\z_misc.cpp sd1_source\NAVIGATOR\zz_ui.cpp'
    }
    @{
        Name = 'skiptime'
        Sources = 'test\behavior\test_group1_skiptime.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\behavior\group1_sound_stubs.cpp sd1_source\SKIP_TIME\a_data.cpp sd1_source\SKIP_TIME\b_idf.cpp sd1_source\SKIP_TIME\b_zero.cpp sd1_source\SKIP_TIME\c_world.cpp sd1_source\SKIP_TIME\d_main.cpp sd1_source\SKIP_TIME\e_const.cpp'
    }
)

$failed = @()
foreach ($target in $targets) {
    if ($Only -ne '' -and $target.Name -ne $Only) { continue }
    $exe = Join-Path $out ("group1_" + $target.Name + ".exe")
    $includes = '/I"' + (Join-Path $root 'test\integration') + '" /I"' + (Join-Path $root 'test\behavior') + '"'
    $cmd = "call `"$root\sd1_source\TOOLCHAIN\setenv.cmd`" >nul && cd /d `"$root`" && cl /nologo /ML /W3 /O2 /GX- /Gy /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /I`"$root\sd1_source\COMMON_H`" /I`"$root\sd1_source`" /I`"$root\test\unit`" $includes /Fo`"$out\\`" /Fe`"$exe`" $($target.Sources) /link /OPT:REF /INCREMENTAL:NO user32.lib gdi32.lib && `"$exe`""
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    cmd /c $cmd
    $code = $LASTEXITCODE
    $ErrorActionPreference = $previous
    if ($code -ne 0) {
        Write-Host "FAILED group1 behavior test: $($target.Name) (exit $code)"
        $failed += $target.Name
    }
}
if ($failed.Count -gt 0) { throw "group1 behavior tests failed: $($failed -join ', ')" }
