param([string]$Filter = '')
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$out = Join-Path $root 'sd1_source\BUILD\behavior'
New-Item -ItemType Directory -Force -Path $out | Out-Null

$targets = @(
    @{
        Name = 'ws_slider'
        Sources = 'test\behavior\group5_test_ws_slider.cpp test\behavior\group5_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\WS_SLIDER\WS_SLIDER.cpp sd1_source\WS_SLIDER\RECT_F.cpp'
        Includes = '/I"sd1_source\WS_SLIDER"'
    }
    @{
        Name = 'model'
        Sources = 'test\behavior\group5_test_model.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\MODEL\MODEL.cpp'
        Includes = '/I"sd1_source\MODEL"'
    }
    @{
        Name = 'fire'
        Sources = 'test\behavior\group5_test_fire.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\FIRE\FIRE.cpp'
        Includes = '/I"sd1_source\FIRE"'
    }
    @{
        Name = 'shelf'
        Sources = 'test\behavior\group5_test_shelf.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\SHELF\SHELF.cpp'
        Includes = '/I"sd1_source\SHELF"'
    }
    @{
        Name = 'damage'
        Sources = 'test\behavior\group5_test_damage.cpp test\behavior\group5_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\DAMAGE\a_base.cpp sd1_source\DAMAGE\b_damage.cpp'
        Includes = '/I"sd1_source\DAMAGE"'
    }
    @{
        Name = 'sun'
        Sources = 'test\behavior\group5_test_sun.cpp test\behavior\group5_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\SUN\SUN.cpp'
        Includes = '/I"sd1_source\SUN"'
    }
    @{
        Name = 'cinemasun'
        Sources = 'test\behavior\group5_test_cinemasun.cpp test\behavior\group5_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\CinemaSun\CINEMASUN.cpp'
        Includes = ''
    }
    @{
        Name = 'camera_follow'
        Sources = 'test\behavior\group5_test_camera_follow.cpp test\behavior\group5_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\CAMERA_FOLLOW\a_base.cpp sd1_source\CAMERA_FOLLOW\b_camera.cpp sd1_source\CAMERA_FOLLOW\c_move.cpp sd1_source\CAMERA_FOLLOW\d_trace.cpp'
        Includes = '/I"sd1_source\CAMERA_FOLLOW" /D_USER32_'
    }
    @{
        Name = 'character_editor'
        Sources = 'test\behavior\group5_test_character_editor.cpp test\behavior\group5_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\CHARACTER_EDITOR\CHARACTER_EDITOR.cpp sd1_source\CHARACTER_EDITOR\entity_data.cpp sd1_source\CHARACTER_EDITOR\idf.cpp sd1_source\CHARACTER_EDITOR\data.cpp sd1_source\CHARACTER_EDITOR\rect.cpp'
        Includes = '/I"sd1_source\CHARACTER_EDITOR"'
    }
    @{
        Name = 'tools_shipeditor'
        Sources = 'test\behavior\group5_test_tools_shipeditor.cpp test\behavior\group5_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\TOOLS_SHIPEDITOR\a_data.cpp sd1_source\TOOLS_SHIPEDITOR\b_idf.cpp sd1_source\TOOLS_SHIPEDITOR\c_world.cpp sd1_source\TOOLS_SHIPEDITOR\d_state.cpp sd1_source\TOOLS_SHIPEDITOR\e_widgets.cpp sd1_source\TOOLS_SHIPEDITOR\f_main.cpp'
        Includes = '/I"sd1_source\TOOLS_SHIPEDITOR"'
    }
    @{
        Name = 'tools_tactic'
        Sources = 'test\behavior\group5_test_tools_tactic.cpp test\behavior\group5_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\TOOLS_TACTIC\a_data.cpp sd1_source\TOOLS_TACTIC\b_ui.cpp sd1_source\TOOLS_TACTIC\c_idf.cpp sd1_source\TOOLS_TACTIC\d_entity.cpp sd1_source\TOOLS_TACTIC\e_draw.cpp'
        Includes = '/I"sd1_source\TOOLS_TACTIC"'
    }
    @{
        Name = 'twn_fontoms'
        Sources = 'test\behavior\group5_test_twn_fontoms.cpp test\behavior\group5_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\twn_fontoms\a_base.cpp sd1_source\twn_fontoms\c_twn.cpp sd1_source\twn_fontoms\d_data.cpp'
        Includes = ''
    }
    @{
        Name = 'tacticlogic'
        Sources = 'test\behavior\group5_test_tacticlogic.cpp test\behavior\group5_stubs.cpp test\integration\fake_api_stubs.cpp test\behavior\fake_api2d_stubs.cpp test\unit\test_main.cpp sd1_source\tacticlogic\data.cpp sd1_source\tacticlogic\idf.cpp sd1_source\tacticlogic\ship.cpp sd1_source\tacticlogic\tacticlogic.cpp sd1_source\tacticlogic\widgets.cpp'
        Includes = '/I"sd1_source\tacticlogic"'
    }
    @{
        Name = 'demologic'
        Sources = 'test\behavior\group5_test_demologic.cpp test\behavior\group5_stubs.cpp test\integration\fake_api_stubs.cpp test\unit\test_main.cpp sd1_source\DemoLogic\DEMOLOGIC.cpp sd1_source\DemoLogic\SHIP.cpp'
        Includes = '/I"sd1_source\DemoLogic"'
    }
)

$failed = @()
foreach ($target in $targets) {
    if ($Filter -ne '' -and $target.Name -notlike "*$Filter*") { continue }
    $exe = Join-Path $out ("group5_" + $target.Name + ".exe")
    $cmd = "call `"$root\sd1_source\TOOLCHAIN\setenv.cmd`" >nul && cd /d `"$root`" && cl /nologo /ML /W3 /O2 /GX- /Gy /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /I`"$root\sd1_source\COMMON_H`" /I`"$root\sd1_source`" /I`"$root\test\unit`" /I`"$root\test\integration`" $($target.Includes) /Fo`"$out\\`" /Fe`"$exe`" $($target.Sources) /link /OPT:REF /INCREMENTAL:NO user32.lib gdi32.lib winmm.lib && `"$exe`""
    Write-Host "=== TEST $($target.Name) ==="
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    cmd /c $cmd
    $code = $LASTEXITCODE
    $ErrorActionPreference = $previous
    if ($code -ne 0) {
        Write-Host "=== FAILED $($target.Name) exit=$code ==="
        $failed += $target.Name
    }
}
if ($failed.Count -gt 0) { throw "behavior tests failed: $($failed -join ', ')" }
