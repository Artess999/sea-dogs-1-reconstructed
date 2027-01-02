$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$out = Join-Path $root 'sd1_source\BUILD\behavior'
New-Item -ItemType Directory -Force -Path $out | Out-Null

$targets = @(
    @{
        Name = 'avi_frame'
        Sources = 'test\behavior\test_avi_frame.cpp test\unit\test_main.cpp sd1_source\VideoCamera\d_avi.cpp'
        Includes = '/I"sd1_source\VideoCamera"'
        Libs = 'vfw32.lib user32.lib gdi32.lib'
    }
    @{
        Name = 'engine_light'
        Sources = 'test\behavior\test_engine_light.cpp test\unit\test_main.cpp sd1_source\ENGINE\g10_light.cpp'
        Includes = ''
        Libs = ''
    }
    @{
        Name = 'engine_render'
        Sources = 'test\behavior\test_engine_render.cpp test\unit\test_main.cpp sd1_source\ENGINE\g11_skin.cpp sd1_source\ENGINE\g12_math.cpp'
        Includes = ''
        Libs = ''
    }
    @{
        Name = 'font_MENU'
        Sources = 'test\behavior\test_font_blend.cpp test\behavior\fake_api2d_stubs.cpp test\unit\test_main.cpp test\behavior\font_stub_MENU.cpp sd1_source\MENU\font_text.cpp'
        Includes = '/I"sd1_source\MENU"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'font_TOWN'
        Sources = 'test\behavior\test_font_blend.cpp test\behavior\fake_api2d_stubs.cpp test\unit\test_main.cpp test\behavior\font_stub_TOWN.cpp sd1_source\TOWN\f_font.cpp'
        Includes = '/I"sd1_source\TOWN"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'font_MAP'
        Sources = 'test\behavior\test_font_blend.cpp test\behavior\fake_api2d_stubs.cpp test\unit\test_main.cpp test\behavior\font_stub_MAP.cpp sd1_source\MAP\4_font.cpp'
        Includes = '/I"sd1_source\MAP"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'font_RANSACK'
        Sources = 'test\behavior\test_font_blend.cpp test\behavior\fake_api2d_stubs.cpp test\unit\test_main.cpp test\behavior\font_stub_RANSACK.cpp sd1_source\RANSACK\f_font.cpp'
        Includes = '/I"sd1_source\RANSACK"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'font_STATUS'
        Sources = 'test\behavior\test_font_blend.cpp test\behavior\fake_api2d_stubs.cpp test\unit\test_main.cpp test\behavior\font_stub_STATUS.cpp sd1_source\STATUS\u_font.cpp'
        Includes = '/I"sd1_source\STATUS"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'font_INTRODUCTION'
        Sources = 'test\behavior\test_font_blend.cpp test\behavior\fake_api2d_stubs.cpp test\unit\test_main.cpp test\behavior\font_stub_INTRODUCTION.cpp sd1_source\INTRODUCTION\g_font.cpp'
        Includes = '/I"sd1_source\INTRODUCTION"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'font_INTRODUCTION_NEW'
        Sources = 'test\behavior\test_font_blend.cpp test\behavior\fake_api2d_stubs.cpp test\unit\test_main.cpp test\behavior\font_stub_INTRODUCTION.cpp sd1_source\INTRODUCTION_NEW\g_font.cpp'
        Includes = '/I"sd1_source\INTRODUCTION_NEW"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'menu_tga'
        Sources = 'test\behavior\test_menu_tga.cpp test\behavior\fake_api2d_stubs.cpp test\unit\test_main.cpp test\behavior\tga_stub.cpp sd1_source\MENU\ui_helpers.cpp'
        Includes = '/I"sd1_source\MENU"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'engine_tga'
        Sources = 'test\behavior\test_engine_tga.cpp test\unit\test_main.cpp'
        Includes = ''
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'sea_realize'
        Sources = 'test\behavior\test_sea_realize.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\sea\SEA.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'sea_cos_table'
        Sources = 'test\behavior\test_sea_cos_table.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'core_record_handle'
        Sources = 'test\behavior\test_core_record_handle.cpp test\unit\test_main.cpp sd1_source\CORE\d_player.cpp'
        Includes = ''
        Libs = 'user32.lib'
    }
    @{
        Name = 'image_cache_status'
        Sources = 'test\behavior\test_image_cache_status.cpp test\behavior\fake_api2d_stubs.cpp test\behavior\font_stub_STATUS.cpp test\unit\test_main.cpp sd1_source\STATUS\u_font.cpp'
        Includes = '/I"sd1_source\STATUS"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'image_cache_path'
        Sources = 'test\behavior\test_image_cache_path.cpp test\unit\test_main.cpp'
        Includes = ''
        Libs = 'user32.lib'
    }
    @{
        Name = 'engine_texture_cache'
        Sources = 'test\behavior\test_engine_texture_cache.cpp test\unit\test_main.cpp'
        Includes = ''
        Libs = 'user32.lib'
    }
    @{
        Name = 'engine_geometry'
        Sources = 'test\behavior\test_engine_geometry.cpp test\unit\test_main.cpp'
        Includes = ''
        Libs = ''
    }
    @{
        Name = 'skip_time_world'
        Sources = 'test\behavior\test_skip_time_world.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\SKIP_TIME\d_main.cpp sd1_source\SKIP_TIME\c_world.cpp sd1_source\SKIP_TIME\b_idf.cpp sd1_source\SKIP_TIME\a_data.cpp sd1_source\SKIP_TIME\b_zero.cpp sd1_source\SKIP_TIME\e_const.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'player_serialize'
        Sources = 'test\behavior\test_player_serialize.cpp test\unit\test_main.cpp sd1_source\CHARACTER_EDITOR\entity_data.cpp'
        Includes = '/I"sd1_source\CHARACTER_EDITOR"'
        Libs = ''
    }
    @{
        Name = 'intro_path'
        Sources = 'test\behavior\test_intro_path.cpp test\unit\test_main.cpp sd1_source\INTRODUCTION\f_path.cpp'
        Includes = '/I"sd1_source\INTRODUCTION"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'status_path'
        Sources = 'test\behavior\test_status_path.cpp test\unit\test_main.cpp sd1_source\STATUS\u_path.cpp'
        Includes = '/I"sd1_source\STATUS"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'alphablender_remove'
        Sources = 'test\behavior\test_alphablender_remove.cpp test\unit\test_main.cpp sd1_source\AlphaBlender\c_item.cpp'
        Includes = '/I"sd1_source\AlphaBlender"'
        Libs = ''
    }
    @{
        Name = 'engine_trace_log'
        Sources = 'test\behavior\test_engine_trace_log.cpp test\behavior\engine_trace_log_stubs.cpp test\unit\test_main.cpp sd1_source\ENGINE\g03_util.cpp'
        Includes = ''
        Libs = 'user32.lib'
    }
    @{
        Name = 'core_key_table'
        Sources = 'test\behavior\test_core_key_table.cpp test\behavior\core_key_table_stubs.cpp test\unit\test_main.cpp sd1_source\CORE\a_action.cpp'
        Includes = '/I"sd1_source\CORE"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'man_actions'
        Sources = 'test\behavior\test_man_actions.cpp test\unit\test_main.cpp sd1_source\MAN\a_base.cpp sd1_source\MAN\b_idf.cpp sd1_source\MAN\c_man.cpp sd1_source\MAN\d_logic.cpp sd1_source\MAN\e_data.cpp'
        Includes = ''
        Libs = 'user32.lib'
    }
    @{
        Name = 'zombi_actions'
        Sources = 'test\behavior\test_zombi_actions.cpp test\unit\test_main.cpp sd1_source\zombi\a_base.cpp sd1_source\zombi\b_idf.cpp sd1_source\zombi\c_logic.cpp sd1_source\zombi\d_ai.cpp'
        Includes = ''
        Libs = 'user32.lib'
    }
    @{
        Name = 'twn_actions'
        Sources = 'test\behavior\test_twn_actions.cpp test\unit\test_main.cpp sd1_source\twn_fontoms\a_base.cpp sd1_source\twn_fontoms\c_twn.cpp sd1_source\twn_fontoms\d_data.cpp'
        Includes = ''
        Libs = 'user32.lib'
    }
    @{
        Name = 'watertrail_core'
        Sources = 'test\behavior\test_watertrail_core.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\WaterTrail\a_base.cpp sd1_source\WaterTrail\b_core.cpp sd1_source\WaterTrail\c_points.cpp sd1_source\WaterTrail\d_helpers.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'rain_init'
        Sources = 'test\behavior\test_rain_init.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\Rain\a_base.cpp sd1_source\Rain\b_rain.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'island_context'
        Sources = 'test\behavior\test_island_context.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\ISLAND\a_base.cpp sd1_source\ISLAND\b_path.cpp sd1_source\ISLAND\c_island.cpp sd1_source\ISLAND\d_idf.cpp sd1_source\ISLAND\e_fort.cpp'
        Includes = '/I"test\integration"'
        Libs = 'user32.lib gdi32.lib winmm.lib'
    }
)

foreach ($target in $targets) {
    $exe = Join-Path $out ("behavior_" + $target.Name + ".exe")
    $cmd = "call `"$root\sd1_source\TOOLCHAIN\setenv.cmd`" >nul && cd /d `"$root`" && cl /nologo /ML /W3 /O2 /GX- /Gy /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /I`"$root\sd1_source\COMMON_H`" /I`"$root\sd1_source`" /I`"$root\test\unit`" $($target.Includes) /Fo`"$out\\`" /Fe`"$exe`" $($target.Sources) /link /OPT:REF /INCREMENTAL:NO $($target.Libs) && `"$exe`""
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    cmd /c $cmd
    $code = $LASTEXITCODE
    $ErrorActionPreference = $previous
    if ($code -ne 0) { throw "behavior test failed: $($target.Name) (exit $code)" }
}

foreach ($group in 1..9) {
    $runner = Join-Path $PSScriptRoot ("run_tests_group$group.ps1")
    Write-Host "=== behavior group $group ==="
    & $runner
}
