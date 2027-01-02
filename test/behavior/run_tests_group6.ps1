$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$out = Join-Path $root 'sd1_source\BUILD\behavior'
New-Item -ItemType Directory -Force -Path $out | Out-Null

$targets = @(
    @{
        Name = 'dt_path'
        Sources = 'test\behavior\group6_dt_path.cpp test\unit\test_main.cpp sd1_source\DIALOG_TERMINAL\b_path.cpp'
        Includes = '/I"sd1_source\DIALOG_TERMINAL"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'intro_path'
        Sources = 'test\behavior\group6_intro_path.cpp test\unit\test_main.cpp sd1_source\INTRODUCTION_NEW\f_path.cpp'
        Includes = '/I"sd1_source\INTRODUCTION_NEW"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'dt'
        Sources = 'test\behavior\group6_dt.cpp test\integration\fake_api_stubs.cpp test\behavior\group6_common_stubs.cpp test\unit\test_main.cpp sd1_source\DIALOG_TERMINAL\a_main.cpp sd1_source\DIALOG_TERMINAL\b_path.cpp sd1_source\DIALOG_TERMINAL\c_text.cpp sd1_source\DIALOG_TERMINAL\d_idf.cpp sd1_source\DIALOG_TERMINAL\e_quad.cpp sd1_source\DIALOG_TERMINAL\f_link.cpp'
        Includes = '/I"sd1_source\DIALOG_TERMINAL" /I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'quest'
        Sources = 'test\behavior\group6_quest.cpp test\integration\fake_api_stubs.cpp test\behavior\group6_common_stubs.cpp test\unit\test_main.cpp sd1_source\QUEST_EDITOR\QUEST_EDITOR.cpp sd1_source\QUEST_EDITOR\quest_ui.cpp sd1_source\QUEST_EDITOR\quest_file.cpp sd1_source\QUEST_EDITOR\quest_idf.cpp sd1_source\QUEST_EDITOR\data.cpp sd1_source\QUEST_EDITOR\data2.cpp'
        Includes = '/I"sd1_source\QUEST_EDITOR" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'action'
        Sources = 'test\behavior\group6_action.cpp test\integration\fake_api_stubs.cpp test\behavior\group6_common_stubs.cpp test\unit\test_main.cpp sd1_source\ACTION_EDITOR\ACTION_EDITOR.cpp sd1_source\ACTION_EDITOR\action_field.cpp sd1_source\ACTION_EDITOR\action_idf.cpp sd1_source\ACTION_EDITOR\action_quest.cpp sd1_source\ACTION_EDITOR\0_data.cpp sd1_source\ACTION_EDITOR\0a_menu.cpp'
        Includes = '/I"sd1_source\ACTION_EDITOR" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'item'
        Sources = 'test\behavior\group6_item.cpp test\integration\fake_api_stubs.cpp test\behavior\group6_common_stubs.cpp test\unit\test_main.cpp sd1_source\ITEM\ITEM.cpp sd1_source\ITEM\BASE.cpp'
        Includes = '/I"sd1_source\ITEM" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'shader'
        Sources = 'test\behavior\group6_shader.cpp test\integration\fake_api_stubs.cpp test\behavior\group6_common_stubs.cpp test\unit\test_main.cpp sd1_source\SHADER\SHADER.cpp sd1_source\SHADER\BASE.cpp'
        Includes = '/I"sd1_source\SHADER" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'makelight'
        Sources = 'test\behavior\group6_makelight.cpp test\integration\fake_api_stubs.cpp test\behavior\group6_common_stubs.cpp test\unit\test_main.cpp sd1_source\Make_Light\Make_Light.cpp sd1_source\Make_Light\BASE.cpp'
        Includes = '/I"sd1_source\Make_Light" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'smoke'
        Sources = 'test\behavior\group6_smoke.cpp test\integration\fake_api_stubs.cpp test\behavior\group6_common_stubs.cpp test\unit\test_main.cpp sd1_source\Smoke\a_base.cpp sd1_source\Smoke\b_fire.cpp sd1_source\Smoke\c_smoke.cpp sd1_source\Smoke\d_container.cpp'
        Includes = '/I"sd1_source\Smoke" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'ws_progress'
        Sources = 'test\behavior\group6_ws_progress.cpp test\integration\fake_api_stubs.cpp test\behavior\group6_common_stubs.cpp test\unit\test_main.cpp sd1_source\WS_PROGRESS\WS_PROGRESS.cpp sd1_source\WS_PROGRESS\RECT_F.cpp'
        Includes = '/I"sd1_source\WS_PROGRESS" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'plane'
        Sources = 'test\behavior\group6_plane.cpp test\integration\fake_api_stubs.cpp test\behavior\group6_common_stubs.cpp test\unit\test_main.cpp sd1_source\PLANE\a_base.cpp sd1_source\PLANE\b_data_early.cpp sd1_source\PLANE\c_plane.cpp sd1_source\PLANE\d_data_late.cpp'
        Includes = '/I"sd1_source\PLANE" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'cinema'
        Sources = 'test\behavior\group6_cinema.cpp test\integration\fake_api_stubs.cpp test\behavior\group6_common_stubs.cpp test\unit\test_main.cpp sd1_source\Cinema\CINEMA.cpp'
        Includes = '/I"sd1_source\Cinema" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'dialog_editor'
        Sources = 'test\behavior\group6_dialog_editor.cpp test\integration\fake_api_stubs.cpp test\behavior\group6_common_stubs.cpp test\unit\test_main.cpp sd1_source\DIALOG_EDITOR\DIALOG_EDITOR.cpp sd1_source\DIALOG_EDITOR\DIALOG_EDITOR_TU2.cpp'
        Includes = '/I"sd1_source\DIALOG_EDITOR" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'explosion'
        Sources = 'test\behavior\group6_explosion.cpp test\integration\fake_api_stubs.cpp test\behavior\group6_common_stubs.cpp test\unit\test_main.cpp sd1_source\EXPLOSION_X\a_base.cpp sd1_source\EXPLOSION_X\b_group.cpp sd1_source\EXPLOSION_X\c_explosion_x.cpp sd1_source\EXPLOSION_X\d_item.cpp sd1_source\EXPLOSION_X\e_manager.cpp sd1_source\EXPLOSION_X\f_registry.cpp sd1_source\EXPLOSION_X\g_spark.cpp'
        Includes = '/I"sd1_source\EXPLOSION_X" /I"test\integration"'
        Libs = 'user32.lib'
    }
)

foreach ($target in $targets) {
    $exe = Join-Path $out ("behavior_group6_" + $target.Name + ".exe")
    $cmd = "call `"$root\sd1_source\TOOLCHAIN\setenv.cmd`" >nul && cd /d `"$root`" && cl /nologo /ML /W3 /O2 /GX- /Gy /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /I`"$root\sd1_source\COMMON_H`" /I`"$root\sd1_source`" /I`"$root\test\unit`" $($target.Includes) /Fo`"$out\\`" /Fe`"$exe`" $($target.Sources) /link /OPT:REF /INCREMENTAL:NO $($target.Libs) && `"$exe`""
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    cmd /c $cmd
    $code = $LASTEXITCODE
    $ErrorActionPreference = $previous
    if ($code -ne 0) { throw "group6 behavior test failed: $($target.Name) (exit $code)" }
}
