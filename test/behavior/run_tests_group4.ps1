param([string]$Only = '')
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$out = Join-Path $root 'sd1_source\BUILD\behavior'
New-Item -ItemType Directory -Force -Path $out | Out-Null

$targets = @(
    @{
        Name = 'explosion'
        Sources = 'test\behavior\group4_test_explosion.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\EXPLOSION\EXPLOSION.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'fire1'
        Sources = 'test\behavior\group4_test_fire1.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\FIRE1\FIRE1.cpp sd1_source\FIRE1\FIRE1_TU2.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'fakel2'
        Sources = 'test\behavior\group4_test_fakel2.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\Fakel2\FAKEL2.cpp sd1_source\Fakel2\FAKEL2_TU2.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'lightning'
        Sources = 'test\behavior\group4_test_lightning.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\Lightning\a_base.cpp sd1_source\Lightning\b_lightning.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'rain'
        Sources = 'test\behavior\group4_test_rain.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\Rain\a_base.cpp sd1_source\Rain\b_rain.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'message_terminal'
        Sources = 'test\behavior\group4_test_message_terminal.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\MESSAGE_TERMINAL\MESSAGE_TERMINAL.cpp sd1_source\MESSAGE_TERMINAL\MT_PANEL.cpp sd1_source\MESSAGE_TERMINAL\MT_KEYS.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'man'
        Sources = 'test\behavior\group4_test_man.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\MAN\a_base.cpp sd1_source\MAN\b_idf.cpp sd1_source\MAN\c_man.cpp sd1_source\MAN\d_logic.cpp sd1_source\MAN\e_data.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'zombi'
        Sources = 'test\behavior\group4_test_zombi.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\zombi\a_base.cpp sd1_source\zombi\b_idf.cpp sd1_source\zombi\c_logic.cpp sd1_source\zombi\d_ai.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'drunkard'
        Sources = 'test\behavior\group4_test_drunkard.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\drunkard\a_base.cpp sd1_source\drunkard\b_drunkard.cpp sd1_source\drunkard\c_load.cpp sd1_source\drunkard\d_file.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'land_sector'
        Sources = 'test\behavior\group4_test_land_sector.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\land_sector\a_path.cpp sd1_source\land_sector\b_idf.cpp sd1_source\land_sector\c_entity.cpp sd1_source\land_sector\d_loaders.cpp sd1_source\land_sector\d_strings.cpp sd1_source\land_sector\e_ehnames.cpp sd1_source\land_sector\z_state.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'island'
        Sources = 'test\behavior\group4_test_island.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\ISLAND\a_base.cpp sd1_source\ISLAND\b_path.cpp sd1_source\ISLAND\c_island.cpp sd1_source\ISLAND\d_idf.cpp sd1_source\ISLAND\e_fort.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib winmm.lib'
    }
    @{
        Name = 'cam_twn'
        Sources = 'test\behavior\group4_test_cam_twn.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\cam_twn\a_base.cpp sd1_source\cam_twn\b_cam_twn.cpp sd1_source\cam_twn\c_controls.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'fort_cannon'
        Sources = 'test\behavior\group4_test_fort_cannon.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\FORT_CANNON\a_base.cpp sd1_source\FORT_CANNON\b_cannon.cpp sd1_source\FORT_CANNON\c_path.cpp sd1_source\FORT_CANNON\d_gun.cpp sd1_source\FORT_CANNON\e_fort.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'squad'
        Sources = 'test\behavior\group4_test_squad.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\SQUAD_CONTROL\0_data.cpp sd1_source\SQUAD_CONTROL\a_helpers.cpp sd1_source\SQUAD_CONTROL\b_quad.cpp sd1_source\SQUAD_CONTROL\b2_quad_draw.cpp sd1_source\SQUAD_CONTROL\c_icon.cpp sd1_source\SQUAD_CONTROL\d_shipinfo.cpp sd1_source\SQUAD_CONTROL\e_action.cpp sd1_source\SQUAD_CONTROL\e_entity.cpp sd1_source\SQUAD_CONTROL\f_shipdata.cpp sd1_source\SQUAD_CONTROL\g_path.cpp sd1_source\SQUAD_CONTROL\g2_path2.cpp sd1_source\SQUAD_CONTROL\h_idf.cpp sd1_source\SQUAD_CONTROL\h_idg_header.cpp sd1_source\SQUAD_CONTROL\i_system.cpp sd1_source\SQUAD_CONTROL\i2_system_names.cpp sd1_source\SQUAD_CONTROL\k1_helpers.cpp sd1_source\SQUAD_CONTROL\k2_helpers.cpp sd1_source\SQUAD_CONTROL\k4_helpers.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
)

$selectedNames = @()
if ($Only) { $selectedNames = $Only.Split(',') }
foreach ($target in $targets) {
    if ($selectedNames.Count -gt 0 -and ($selectedNames -notcontains $target.Name)) { continue }
    $exe = Join-Path $out ("group4_" + $target.Name + ".exe")
    $cmd = "call `"$root\sd1_source\TOOLCHAIN\setenv.cmd`" >nul && cd /d `"$root`" && cl /nologo /ML /W3 /O2 /GX- /Gy /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /I`"$root\sd1_source\COMMON_H`" /I`"$root\sd1_source`" /I`"$root\test\unit`" $($target.Includes) /Fo`"$out\\`" /Fe`"$exe`" $($target.Sources) /link /OPT:REF /INCREMENTAL:NO $($target.Libs) && `"$exe`""
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    cmd /c $cmd
    $code = $LASTEXITCODE
    $ErrorActionPreference = $previous
    if ($code -ne 0) { throw "group4 behavior test failed: $($target.Name) (exit $code)" }
}
