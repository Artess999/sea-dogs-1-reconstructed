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
