param([string]$Only = '')
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$out = Join-Path $root 'sd1_source\BUILD\behavior_group2'
New-Item -ItemType Directory -Force -Path $out | Out-Null

$targets = @(
    @{
        Name = 'blood'
        Sources = 'test\behavior\group2_test_blood.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\Blood\BLOOD_ITEM.cpp'
        Includes = '/I"sd1_source\Blood" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'linker'
        Sources = 'test\behavior\group2_test_linker.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\Linker\Linker.cpp'
        Includes = '/I"sd1_source\Linker" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'shadow'
        Sources = 'test\behavior\group2_test_shadow.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\Shadow\Shadow.cpp'
        Includes = '/I"sd1_source\Shadow" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'fire_candle2'
        Sources = 'test\behavior\group2_test_fire_candle2.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\Fire_Candle2\Fire_Candle2.cpp'
        Includes = '/I"sd1_source\Fire_Candle2" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'tornado'
        Sources = 'test\behavior\group2_test_tornado.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\Tornado\BASE.cpp sd1_source\Tornado\PARTICLE.cpp sd1_source\Tornado\SMOKE.cpp sd1_source\Tornado\TORNADO.cpp'
        Includes = '/I"sd1_source\Tornado" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'marker'
        Sources = 'test\behavior\group2_test_marker.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\Marker\Marker.cpp sd1_source\Marker\Marker_Element.cpp'
        Includes = '/I"sd1_source\Marker" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'l_flare'
        Sources = 'test\behavior\group2_test_lflare.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\l_flare\BASE.cpp sd1_source\l_flare\L_FLARE.cpp'
        Includes = '/I"sd1_source\l_flare" /I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'fountain'
        Sources = 'test\behavior\group2_test_fountain.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\FOUNTAIN\a_particle.cpp sd1_source\FOUNTAIN\b_mesh.cpp sd1_source\FOUNTAIN\c_fountain.cpp'
        Includes = '/I"sd1_source\FOUNTAIN" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'tools_launcher'
        Sources = 'test\behavior\group2_test_tools_launcher.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\TOOLS_LAUNCHER\TOOLS_LAUNCHER.cpp'
        Includes = '/I"sd1_source\TOOLS_LAUNCHER" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'animal'
        Sources = 'test\behavior\group2_test_animal.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\animal\ANIMAL.cpp'
        Includes = '/I"sd1_source\animal" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'fakels_group'
        Sources = 'test\behavior\group2_test_fakels_group.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\Fakels_Group\Fakels_Group.cpp'
        Includes = '/I"sd1_source\Fakels_Group" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'watertrail'
        Sources = 'test\behavior\group2_test_watertrail.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\WaterTrail\a_base.cpp sd1_source\WaterTrail\b_core.cpp sd1_source\WaterTrail\c_points.cpp sd1_source\WaterTrail\d_helpers.cpp sd1_source\WaterTrail\e_entity.cpp'
        Includes = '/I"sd1_source\WaterTrail" /I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'address_maker'
        Sources = 'test\behavior\group2_test_address_maker.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\ADDRESS_MAKER\a_address_maker.cpp sd1_source\ADDRESS_MAKER\b_rect.cpp sd1_source\ADDRESS_MAKER\c_idf.cpp'
        Includes = '/I"sd1_source\ADDRESS_MAKER" /I"test\integration"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'sail'
        Sources = 'test\behavior\group2_test_sail.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\SAIL\0_data.cpp sd1_source\SAIL\a_sail.cpp sd1_source\SAIL\b_mesh.cpp sd1_source\SAIL\c0_noise.cpp sd1_source\SAIL\c1_noiseIndex.cpp sd1_source\SAIL\c2_colorScale.cpp sd1_source\SAIL\c4_colorScaleLod1.cpp sd1_source\SAIL\c5_scaleReadyLod1.cpp'
        Includes = '/I"sd1_source\SAIL" /I"test\integration"'
        Libs = 'user32.lib gdi32.lib'
    }
    @{
        Name = 'abordage_loader'
        Sources = 'test\behavior\group2_test_abordage_loader.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp test\behavior\fake_api2d_stubs.cpp sd1_source\ABORDAGE_LOADER\a_main.cpp sd1_source\ABORDAGE_LOADER\b_0_consts.cpp sd1_source\ABORDAGE_LOADER\b_0_norm.cpp sd1_source\ABORDAGE_LOADER\b_1_calc.cpp sd1_source\ABORDAGE_LOADER\b_2_init.cpp sd1_source\ABORDAGE_LOADER\b_3_execute.cpp sd1_source\ABORDAGE_LOADER\b_4_realize.cpp sd1_source\ABORDAGE_LOADER\b_5_message.cpp sd1_source\ABORDAGE_LOADER\b_const.cpp sd1_source\ABORDAGE_LOADER\b_idf.cpp sd1_source\ABORDAGE_LOADER\c_world.cpp sd1_source\ABORDAGE_LOADER\d_path.cpp sd1_source\ABORDAGE_LOADER\e_util.cpp'
        Includes = '/I"sd1_source\ABORDAGE_LOADER" /I"test\integration" /I"test\behavior"'
        Libs = 'user32.lib'
    }
    @{
        Name = 'boarding'
        Sources = 'test\behavior\group2_test_boarding.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\Boarding\0_data.cpp sd1_source\Boarding\a_base.cpp sd1_source\Boarding\b_actor.cpp sd1_source\Boarding\c_player.cpp sd1_source\Boarding\d_fighter.cpp sd1_source\Boarding\e_boarding.cpp sd1_source\Boarding\e_init.cpp sd1_source\Boarding\f_loading.cpp sd1_source\Boarding\g_idf.cpp sd1_source\Boarding\h_hud.cpp sd1_source\Boarding\j_player.cpp'
        Includes = '/I"sd1_source\Boarding" /I"test\integration"'
        Libs = 'user32.lib gdi32.lib winmm.lib'
    }
    @{
        Name = 'ship'
        Sources = 'test\behavior\group2_test_ship.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\SHIP\0_data.cpp sd1_source\SHIP\a_base.cpp sd1_source\SHIP\a_core.cpp sd1_source\SHIP\b_physics.cpp sd1_source\SHIP\c_ship.cpp sd1_source\SHIP\e_giants.cpp sd1_source\SHIP\e_giants_nav.cpp sd1_source\SHIP\z_process.cpp sd1_source\SHIP\z_vec.cpp'
        Includes = '/I"sd1_source\SHIP" /I"test\integration"'
        Libs = 'user32.lib gdi32.lib winmm.lib'
    }
    @{
        Name = 'nsea'
        Sources = 'test\behavior\group2_test_nsea.cpp test\unit\test_main.cpp test\integration\fake_api_stubs.cpp sd1_source\nsea\a_base.cpp sd1_source\nsea\b_nsea.cpp sd1_source\nsea\c_noise.cpp'
        Includes = '/I"sd1_source\nsea" /I"test\integration"'
        Libs = 'user32.lib'
    }
)

$selectedTargets = @($targets | Where-Object { $Only -eq '' -or (($Only -split ',') -contains $_.Name) })
$failed = @()
foreach ($target in $selectedTargets) {
    $exe = Join-Path $out ("group2_" + $target.Name + ".exe")
    $sources = "test\behavior\group2_sound_stubs.cpp " + $target.Sources
    $cmd = "call `"$root\sd1_source\TOOLCHAIN\setenv.cmd`" >nul && cd /d `"$root`" && cl /nologo /ML /W3 /O2 /GX- /Gy /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /I`"$root\sd1_source\COMMON_H`" /I`"$root\sd1_source`" /I`"$root\test\unit`" $($target.Includes) /Fo`"$out\\`" /Fe`"$exe`" $sources /link /OPT:REF /INCREMENTAL:NO $($target.Libs) && `"$exe`""
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    cmd /c $cmd
    $code = $LASTEXITCODE
    $ErrorActionPreference = $previous
    if ($code -ne 0) {
        Write-Output "GROUP2_TEST_FAILED $($target.Name) exit=$code"
        $failed += $target.Name
    }
}
if ($failed.Count -ne 0) {
    throw "behavior tests failed: $($failed -join ', ')"
}
