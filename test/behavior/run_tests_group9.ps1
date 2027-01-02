param([string]$Only = '')
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$out = Join-Path $root 'sd1_source\BUILD\behavior'
New-Item -ItemType Directory -Force -Path $out | Out-Null

$targets = @(
    @{
        Name = 'intro_old'
        Sources = 'test\behavior\group9_intro_test.cpp test\behavior\group8_core_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\INTRODUCTION\0_data.cpp sd1_source\INTRODUCTION\a_intro.cpp sd1_source\INTRODUCTION\b_idf.cpp sd1_source\INTRODUCTION\c_loader.cpp sd1_source\INTRODUCTION\d_element.cpp sd1_source\INTRODUCTION\e_textbox.cpp sd1_source\INTRODUCTION\f_path.cpp sd1_source\INTRODUCTION\g_font.cpp sd1_source\INTRODUCTION\h_util.cpp sd1_source\INTRODUCTION\i_drawtext.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'intro_new'
        Sources = 'test\behavior\group9_intro_test.cpp test\behavior\group8_core_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\INTRODUCTION_NEW\0_data.cpp sd1_source\INTRODUCTION_NEW\a_intro.cpp sd1_source\INTRODUCTION_NEW\b_idf.cpp sd1_source\INTRODUCTION_NEW\c_loader.cpp sd1_source\INTRODUCTION_NEW\d_element.cpp sd1_source\INTRODUCTION_NEW\e_textbox.cpp sd1_source\INTRODUCTION_NEW\f_path.cpp sd1_source\INTRODUCTION_NEW\g_font.cpp sd1_source\INTRODUCTION_NEW\h_util.cpp sd1_source\INTRODUCTION_NEW\i_drawtext.cpp'
        Includes = '/I"test\integration" /I"test\behavior" /DGROUP9_INTRO_NEW'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'status'
        Sources = 'test\behavior\group9_status_test.cpp test\behavior\group7_status_test_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\STATUS\0_data.cpp sd1_source\STATUS\0_globals.cpp sd1_source\STATUS\a_idf.cpp sd1_source\STATUS\c_logbook.cpp sd1_source\STATUS\i_create.cpp sd1_source\STATUS\p_player.cpp sd1_source\STATUS\s_chest.cpp sd1_source\STATUS\s_goods.cpp sd1_source\STATUS\s_ship.cpp sd1_source\STATUS\s_status.cpp sd1_source\STATUS\s_stuff.cpp sd1_source\STATUS\u_control.cpp sd1_source\STATUS\u_font.cpp sd1_source\STATUS\u_misc.cpp sd1_source\STATUS\u_path.cpp sd1_source\STATUS\u_ui.cpp sd1_source\STATUS\z_late.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib winmm.lib'
    }
    @{
        Name = 'flag'
        Sources = 'test\behavior\group9_flag_test.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\FLAG\a_core.cpp sd1_source\FLAG\b_math.cpp'
        Includes = '/I"test\integration" /I"test\behavior" /I"sd1_source\FLAG"'
        Libs = 'user32.lib gdi32.lib winmm.lib'
    }
    @{
        Name = 'fountain'
        Sources = 'test\behavior\group9_fountain_test.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\FOUNTAIN\a_particle.cpp sd1_source\FOUNTAIN\b_mesh.cpp sd1_source\FOUNTAIN\c_fountain.cpp'
        Includes = '/I"test\integration" /I"test\behavior" /I"sd1_source\FOUNTAIN"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'navigator'
        Sources = 'test\behavior\group9_navigator_test.cpp test\behavior\group9_test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\fake_api2d_stubs.cpp sd1_source\NAVIGATOR\0_data.cpp sd1_source\NAVIGATOR\a_base.cpp sd1_source\NAVIGATOR\b_idf.cpp sd1_source\NAVIGATOR\c_world.cpp sd1_source\NAVIGATOR\d_map.cpp sd1_source\NAVIGATOR\e_entity.cpp sd1_source\NAVIGATOR\g_helpers.cpp sd1_source\NAVIGATOR\h_mapui.cpp sd1_source\NAVIGATOR\h_mapui_reducemip.cpp sd1_source\NAVIGATOR\i_clock.cpp sd1_source\NAVIGATOR\j_process.cpp sd1_source\NAVIGATOR\z_misc.cpp sd1_source\NAVIGATOR\zz_ui.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'fantoms'
        Sources = 'test\behavior\group9_fantoms_test.cpp test\behavior\group9_test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\FANTOMS\a_fantoms.cpp sd1_source\FANTOMS\b_idf.cpp sd1_source\FANTOMS\c_ship.cpp sd1_source\FANTOMS\d_data.cpp sd1_source\FANTOMS\e_data2.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'skiptime'
        Sources = 'test\behavior\group9_skiptime_test.cpp test\behavior\group9_test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\behavior\group1_sound_stubs.cpp sd1_source\SKIP_TIME\a_data.cpp sd1_source\SKIP_TIME\b_idf.cpp sd1_source\SKIP_TIME\b_zero.cpp sd1_source\SKIP_TIME\c_world.cpp sd1_source\SKIP_TIME\d_main.cpp sd1_source\SKIP_TIME\e_const.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'cannon'
        Sources = 'test\behavior\group9_cannon_test.cpp test\behavior\group9_test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\CANNON\0_data.cpp sd1_source\CANNON\a_idf.cpp sd1_source\CANNON\b_world.cpp sd1_source\CANNON\c_cannon.cpp sd1_source\CANNON\d_actions.cpp sd1_source\CANNON\e_fire.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'rain'
        Sources = 'test\behavior\group9_rain_test.cpp test\behavior\group9_test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\group4_common_stubs.cpp sd1_source\Rain\a_base.cpp sd1_source\Rain\b_rain.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'sea'
        Sources = 'test\behavior\group9_sea_test.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\sea\SEA.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'coordinator'
        Sources = 'test\behavior\group9_coordinator_test.cpp test\behavior\group9_test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\coordinator\coordinator.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'abordage'
        Sources = 'test\behavior\group9_abordage_test.cpp test\behavior\group9_test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\fake_api2d_stubs.cpp sd1_source\ABORDAGE_LOADER\a_main.cpp sd1_source\ABORDAGE_LOADER\b_0_consts.cpp sd1_source\ABORDAGE_LOADER\b_0_norm.cpp sd1_source\ABORDAGE_LOADER\b_1_calc.cpp sd1_source\ABORDAGE_LOADER\b_2_init.cpp sd1_source\ABORDAGE_LOADER\b_3_execute.cpp sd1_source\ABORDAGE_LOADER\b_4_realize.cpp sd1_source\ABORDAGE_LOADER\b_5_message.cpp sd1_source\ABORDAGE_LOADER\b_const.cpp sd1_source\ABORDAGE_LOADER\b_idf.cpp sd1_source\ABORDAGE_LOADER\c_world.cpp sd1_source\ABORDAGE_LOADER\d_path.cpp sd1_source\ABORDAGE_LOADER\e_util.cpp'
        Includes = '/I"sd1_source\ABORDAGE_LOADER" /I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'target'
        Sources = 'test\behavior\group9_target_test.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\TARGET\a_base.cpp sd1_source\TARGET\b_path.cpp sd1_source\TARGET\c_idf.cpp sd1_source\TARGET\d_strings.cpp sd1_source\TARGET\e_loaders.cpp sd1_source\TARGET\f_target.cpp sd1_source\TARGET\g_ui.cpp sd1_source\TARGET\h_misc.cpp'
        Includes = '/I"sd1_source\TARGET" /I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'fakel'
        Sources = 'test\behavior\group9_fakel_test.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\Fakel\Fakel.cpp'
        Includes = '/I"sd1_source\Fakel" /I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'cinema'
        Sources = 'test\behavior\group9_cinema_test.cpp test\integration\fake_api_stubs.cpp test\behavior\group6_common_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\Cinema\CINEMA.cpp'
        Includes = '/I"sd1_source\Cinema" /I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'core'
        Sources = 'test\behavior\group9_core_test.cpp test\behavior\group8_core_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\CORE\0_data.cpp sd1_source\CORE\a_action.cpp sd1_source\CORE\c_idf.cpp sd1_source\CORE\d_player.cpp sd1_source\CORE\e_dialog.cpp sd1_source\CORE\f_lcore.cpp sd1_source\CORE\g_lcore.cpp sd1_source\CORE\h_lcore.cpp sd1_source\CORE\i_save.cpp sd1_source\CORE\z_action_tokens.cpp sd1_source\CORE\z_globals.cpp sd1_source\CORE\zz_globals.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'map'
        Sources = 'test\behavior\group9_map_test.cpp test\behavior\group8_core_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\MAP\0_data.cpp sd1_source\MAP\0_globals.cpp sd1_source\MAP\1_control.cpp sd1_source\MAP\10_cmainmap1.cpp sd1_source\MAP\10_cmainmap2.cpp sd1_source\MAP\10_cmainmap3.cpp sd1_source\MAP\10_cmainmap4.cpp sd1_source\MAP\10_cmainmap4a_gogogo.cpp sd1_source\MAP\10_cmainmap5.cpp sd1_source\MAP\10_cmainmap6.cpp sd1_source\MAP\10_cmainmap7.cpp sd1_source\MAP\1a_control_ctor.cpp sd1_source\MAP\2_path.cpp sd1_source\MAP\3_2d.cpp sd1_source\MAP\4_font.cpp sd1_source\MAP\5_scroll.cpp sd1_source\MAP\6_2dhelpers.cpp sd1_source\MAP\7_uifw.cpp sd1_source\MAP\7a_uifw_fill.cpp sd1_source\MAP\8_idf_world.cpp sd1_source\MAP\8b_worlddata.cpp sd1_source\MAP\9_mapentity.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'seasector'
        Sources = 'test\behavior\group9_seasector_test.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\sea_sector\SEA_SECTOR.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'island'
        Sources = 'test\behavior\group9_island_test.cpp test\behavior\group4_common_stubs.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\ISLAND\a_base.cpp sd1_source\ISLAND\b_path.cpp sd1_source\ISLAND\c_island.cpp sd1_source\ISLAND\d_idf.cpp sd1_source\ISLAND\e_fort.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib winmm.lib'
    }
    @{
        Name = 'ransack_world'
        Sources = 'test\behavior\group9_ransack_data_test.cpp test\behavior\group9_test_main.cpp sd1_source\RANSACK\0_data.cpp sd1_source\RANSACK\a_idf.cpp sd1_source\RANSACK\b_data.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'idf_ransack'
        Sources = 'test\behavior\group9_idf_test.cpp test\behavior\group9_test_main.cpp sd1_source\RANSACK\a_idf.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'idf_tacticlogic'
        Sources = 'test\behavior\group9_idf_test.cpp test\behavior\group9_test_main.cpp sd1_source\tacticlogic\idf.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'idf_target'
        Sources = 'test\behavior\group9_idf_test.cpp test\behavior\group9_test_main.cpp sd1_source\TARGET\c_idf.cpp'
        Includes = '/I"sd1_source\TARGET" /I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'ws_vcheck'
        Sources = 'test\behavior\group9_ws_child_test.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\WS_VCHECK\RECT_F.cpp sd1_source\WS_VCHECK\WS_VCHECK.cpp'
        Includes = '/I"test\integration" /I"test\behavior" /I"sd1_source\WS_VCHECK" /DGROUP9_WS_VCHECK'
        Libs = 'user32.lib gdi32.lib winmm.lib'
    }
    @{
        Name = 'ws_vmenu'
        Sources = 'test\behavior\group9_ws_child_test.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\WS_VMENU\RECT_F.cpp sd1_source\WS_VMENU\WS_VMENU.cpp'
        Includes = '/I"test\integration" /I"test\behavior" /I"sd1_source\WS_VMENU" /DGROUP9_WS_VMENU'
        Libs = 'user32.lib gdi32.lib winmm.lib'
    }
    @{
        Name = 'ws_vradio'
        Sources = 'test\behavior\group9_ws_child_test.cpp test\behavior\group3_mocks.cpp test\integration\fake_api_stubs.cpp test\behavior\group9_test_main.cpp sd1_source\WS_VRADIO\RECT_F.cpp sd1_source\WS_VRADIO\WS_VRADIO.cpp'
        Includes = '/I"test\integration" /I"test\behavior" /I"sd1_source\WS_VRADIO" /DGROUP9_WS_VRADIO'
        Libs = 'user32.lib gdi32.lib winmm.lib'
    }
)

$selectedNames = @()
if ($Only -ne '') { $selectedNames = $Only.Split(',') }
$failed = @()
foreach ($target in $targets) {
    if ($selectedNames.Count -gt 0 -and ($selectedNames -notcontains $target.Name)) { continue }
    $exe = Join-Path $out ("group9_" + $target.Name + ".exe")
    $cmd = "call `"$root\sd1_source\TOOLCHAIN\setenv.cmd`" >nul && cd /d `"$root`" && cl /nologo /ML /W3 /O2 /GX- /Gy /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /I`"$root\sd1_source\COMMON_H`" /I`"$root\sd1_source`" /I`"$root\test\unit`" $($target.Includes) /Fo`"$out\\`" /Fe`"$exe`" $($target.Sources) /link /OPT:REF /INCREMENTAL:NO $($target.Libs) && `"$exe`""
    Write-Host "building group9_$($target.Name)"
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    cmd /c $cmd
    $code = $LASTEXITCODE
    $ErrorActionPreference = $previous
    if ($code -ne 0) {
        Write-Host "FAILED group9 behavior test: $($target.Name) (exit $code)"
        $failed += $target.Name
    }
}
if ($failed.Count -gt 0) { throw "group9 behavior tests failed: $($failed -join ', ')" }
