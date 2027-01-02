$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$out = Join-Path $root 'sd1_source\BUILD\behavior'
New-Item -ItemType Directory -Force -Path $out | Out-Null

$targets = @(
    @{
        Name = 'group7_engine'
        Sources = 'test\behavior\group7_test_engine.cpp test\behavior\group7_engine_stubs.cpp test\unit\test_main.cpp sd1_source\ENGINE\a_idf.cpp sd1_source\ENGINE\g05_bfont.cpp sd1_source\ENGINE\g05_font.cpp sd1_source\ENGINE\g11_skin.cpp sd1_source\ENGINE\g12_math.cpp'
        Includes = ''
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'group7_fire2'
        Sources = 'test\behavior\group7_test_fire2.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\FIRE2\FIRE2.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'group7_spyglass'
        Sources = 'test\behavior\group7_test_spyglass.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\SPYGLASS\BASE.cpp sd1_source\SPYGLASS\SPYGLASS.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'group7_ransack'
        Sources = 'test\behavior\group7_test_ransack.cpp test\behavior\group7_ransack_test_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\RANSACK\0_data.cpp sd1_source\RANSACK\0_globals.cpp sd1_source\RANSACK\a_idf.cpp sd1_source\RANSACK\b_data.cpp sd1_source\RANSACK\b_fill.cpp sd1_source\RANSACK\b_layout.cpp sd1_source\RANSACK\c_control.cpp sd1_source\RANSACK\c_widget.cpp sd1_source\RANSACK\c_win.cpp sd1_source\RANSACK\d_path.cpp sd1_source\RANSACK\e_2d.cpp sd1_source\RANSACK\e_editbox.cpp sd1_source\RANSACK\f_font.cpp sd1_source\RANSACK\g_uifw.cpp sd1_source\RANSACK\i_entity.cpp sd1_source\RANSACK\j_ship.cpp sd1_source\RANSACK\k_select.cpp sd1_source\RANSACK\k_trans.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'group7_status'
        Sources = 'test\behavior\group7_test_status.cpp test\behavior\group7_status_test_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\STATUS\0_data.cpp sd1_source\STATUS\0_globals.cpp sd1_source\STATUS\a_idf.cpp sd1_source\STATUS\c_logbook.cpp sd1_source\STATUS\i_create.cpp sd1_source\STATUS\p_player.cpp sd1_source\STATUS\s_chest.cpp sd1_source\STATUS\s_goods.cpp sd1_source\STATUS\s_ship.cpp sd1_source\STATUS\s_status.cpp sd1_source\STATUS\s_stuff.cpp sd1_source\STATUS\u_control.cpp sd1_source\STATUS\u_font.cpp sd1_source\STATUS\u_misc.cpp sd1_source\STATUS\u_path.cpp sd1_source\STATUS\u_ui.cpp sd1_source\STATUS\z_late.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib winmm.lib'
    }
    @{
        Name = 'group7_menu'
        Sources = 'test\behavior\group7_test_menu.cpp test\behavior\group7_ransack_test_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\MENU\0_constants.cpp sd1_source\MENU\0_globals.cpp sd1_source\MENU\0_strings.cpp sd1_source\MENU\data_controls.cpp sd1_source\MENU\data_entity.cpp sd1_source\MENU\data_helpers.cpp sd1_source\MENU\data_loadmain.cpp sd1_source\MENU\data_menu_ui.cpp sd1_source\MENU\data_options.cpp sd1_source\MENU\data_path2d.cpp sd1_source\MENU\data_savegame.cpp sd1_source\MENU\entity.cpp sd1_source\MENU\font_text.cpp sd1_source\MENU\menu_idf.cpp sd1_source\MENU\menu_rect.cpp sd1_source\MENU\menu_ui.cpp sd1_source\MENU\path_2d.cpp sd1_source\MENU\path_2d_widgets.cpp sd1_source\MENU\ui_control_base.cpp sd1_source\MENU\ui_controls.cpp sd1_source\MENU\ui_helpers.cpp sd1_source\MENU\ui_manager.cpp sd1_source\MENU\window_base.cpp sd1_source\MENU\window_controls.cpp sd1_source\MENU\window_credits.cpp sd1_source\MENU\window_loadgame.cpp sd1_source\MENU\window_mainmenu.cpp sd1_source\MENU\window_messagebox.cpp sd1_source\MENU\window_options.cpp sd1_source\MENU\window_savegame.cpp sd1_source\MENU\world.cpp'
        Includes = '/I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib gdi32.lib winmm.lib'
    }
)

foreach ($target in $targets) {
    $exe = Join-Path $out ("group7_" + $target.Name.Substring(7) + ".exe")
    $cmd = "call `"$root\sd1_source\TOOLCHAIN\setenv.cmd`" >nul && cd /d `"$root`" && cl /nologo /ML /W3 /O2 /GX- /Gy /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /I`"$root\sd1_source\COMMON_H`" /I`"$root\sd1_source`" /I`"$root\test\unit`" $($target.Includes) /Fo`"$out\\`" /Fe`"$exe`" $($target.Sources) /link /OPT:REF /INCREMENTAL:NO $($target.Libs) && `"$exe`""
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    cmd /c $cmd
    $code = $LASTEXITCODE
    $ErrorActionPreference = $previous
    if ($code -ne 0) { throw "behavior test failed: $($target.Name) (exit $code)" }
}
