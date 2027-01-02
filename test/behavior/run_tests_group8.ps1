$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$out = Join-Path $root 'sd1_source\BUILD\behavior'
New-Item -ItemType Directory -Force -Path $out | Out-Null

$targets = @(
    @{
        Name = 'core'
        Sources = 'test\behavior\group8_core_test.cpp test\behavior\group8_core_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\CORE\0_data.cpp sd1_source\CORE\a_action.cpp sd1_source\CORE\c_idf.cpp sd1_source\CORE\d_player.cpp sd1_source\CORE\e_dialog.cpp sd1_source\CORE\f_lcore.cpp sd1_source\CORE\g_lcore.cpp sd1_source\CORE\h_lcore.cpp sd1_source\CORE\i_save.cpp sd1_source\CORE\z_action_tokens.cpp sd1_source\CORE\z_globals.cpp sd1_source\CORE\zz_globals.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'map'
        Sources = 'test\behavior\group8_map_test.cpp test\behavior\group8_core_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\MAP\0_data.cpp sd1_source\MAP\0_globals.cpp sd1_source\MAP\1_control.cpp sd1_source\MAP\10_cmainmap1.cpp sd1_source\MAP\10_cmainmap2.cpp sd1_source\MAP\10_cmainmap3.cpp sd1_source\MAP\10_cmainmap4.cpp sd1_source\MAP\10_cmainmap4a_gogogo.cpp sd1_source\MAP\10_cmainmap5.cpp sd1_source\MAP\10_cmainmap6.cpp sd1_source\MAP\10_cmainmap7.cpp sd1_source\MAP\1a_control_ctor.cpp sd1_source\MAP\2_path.cpp sd1_source\MAP\3_2d.cpp sd1_source\MAP\4_font.cpp sd1_source\MAP\5_scroll.cpp sd1_source\MAP\6_2dhelpers.cpp sd1_source\MAP\7_uifw.cpp sd1_source\MAP\7a_uifw_fill.cpp sd1_source\MAP\8_idf_world.cpp sd1_source\MAP\8b_worlddata.cpp sd1_source\MAP\9_mapentity.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'town'
        Sources = 'test\behavior\group8_town_test.cpp test\behavior\group8_core_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\TOWN\a_idf.cpp sd1_source\TOWN\b_data.cpp sd1_source\TOWN\b_fill.cpp sd1_source\TOWN\b_layout.cpp sd1_source\TOWN\c_control.cpp sd1_source\TOWN\c_widget.cpp sd1_source\TOWN\c_win.cpp sd1_source\TOWN\d_path.cpp sd1_source\TOWN\e_2d.cpp sd1_source\TOWN\e_editbox.cpp sd1_source\TOWN\f_font.cpp sd1_source\TOWN\g_uifw.cpp sd1_source\TOWN\ship.cpp sd1_source\TOWN\shipyard.cpp sd1_source\TOWN\TOWN.cpp sd1_source\TOWN\trade_callbacks.cpp sd1_source\TOWN\trade.cpp sd1_source\TOWN\z_extra.cpp sd1_source\TOWN\z_globals.cpp sd1_source\TOWN\z_strings.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib winmm.lib'
    }
    @{
        Name = 'sea'
        Sources = 'test\behavior\group8_sea_test.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\sea\SEA.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'intro'
        Sources = 'test\behavior\group8_intro_test.cpp test\behavior\group8_core_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\INTRODUCTION\0_data.cpp sd1_source\INTRODUCTION\a_intro.cpp sd1_source\INTRODUCTION\b_idf.cpp sd1_source\INTRODUCTION\c_loader.cpp sd1_source\INTRODUCTION\d_element.cpp sd1_source\INTRODUCTION\e_textbox.cpp sd1_source\INTRODUCTION\f_path.cpp sd1_source\INTRODUCTION\g_font.cpp sd1_source\INTRODUCTION\h_util.cpp sd1_source\INTRODUCTION\i_drawtext.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
)

foreach ($target in $targets) {
    $exe = Join-Path $out ("group8_" + $target.Name + ".exe")
    $cmd = "call `"$root\sd1_source\TOOLCHAIN\setenv.cmd`" >nul && cd /d `"$root`" && cl /nologo /ML /W3 /O2 /GX- /Gy /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /I`"$root\sd1_source\COMMON_H`" /I`"$root\sd1_source`" /I`"$root\test\unit`" $($target.Includes) /Fo`"$out\\`" /Fe`"$exe`" $($target.Sources) /link /OPT:REF /INCREMENTAL:NO $($target.Libs) && `"$exe`""
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    cmd /c $cmd
    $code = $LASTEXITCODE
    $ErrorActionPreference = $previous
    if ($code -ne 0) { throw "group8 test failed: $($target.Name) (exit $code)" }
}
