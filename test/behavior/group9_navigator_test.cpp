#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "fake_api2d.h"
#include "camera.h"
#include "engine_views.h"
#include "idf_test_writer.h"
#include "group1_test_helpers.h"
#include "NAVIGATOR/NAVIGATOR_data.h"
#include "NAVIGATOR/NAVIGATOR.h"

class Group9NavService : public FakeService
{
public:
    int m_drawCount;
    dword m_lastTexture;
    Group9NavService() : m_drawCount(0), m_lastTexture(0) {}

    virtual long LoadTexture(dword, dword) { return 0; }
    virtual long GetTextureInfo(dword, dword a, dword b, dword) { return 0; }
    virtual void DrawProjectedTriangles(dword, dword textureId)
    {
        ++m_drawCount;
        m_lastTexture = textureId;
    }
};

class Group9NavApi : public FakeVapi
{
public:
    Group9NavService *m_service;
    ENGINE_CAMERA_RECORD m_camera;
    Group9NavApi() : m_service(0)
    {
        memset(&m_camera, 0, sizeof(m_camera));
    }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return m_service;
        return 0;
    }
    virtual long GetCameraSlotByIndex(long) { return 0; }
    virtual void *GetCamera(dword) { return &m_camera; }
    virtual void *GetCoreInterface(long) { return this; }
    virtual long FindEntityByName(const char *, const char *) { return -1; }
    virtual void GetScreenSize(void *size)
    {
        int *values = (int *)size;
        values[0] = 1024;
        values[1] = 768;
    }
    virtual void SetFontClipRect(RECT_F, dword) {}
    virtual void SetFontCacheClipRect(const void *) {}
    virtual long SetWatcher(long, long, long) { return 0; }
    virtual long __cdecl Send_Message(long, long, long, char *, ...) { return 0; }
    virtual dword __cdecl Send_Command(long, long, long, char *, ...) { return 0; }
};

SD1_TEST(group9_navigator_destructor_survives_uninitialized_object)
{
    NAVIGATOR *navigator = new NAVIGATOR;
    delete navigator;
    navigator = new NAVIGATOR;
    SD1_CHECK_INT(navigator->Init(0), 0);
    delete navigator;
    Group9NavApi api;
    navigator = new NAVIGATOR;
    SD1_CHECK_INT(navigator->Init(&api), 0);
    delete navigator;
}

SD1_TEST(group9_navigator_process_message_guards_controls_and_ship)
{
    Group9NavApi api;
    Group9NavService service;
    api.m_service = &service;
    NAVIGATOR *navigator = new NAVIGATOR;
    navigator->m_api = &api;
    navigator->m_dispatch = &api;
    navigator->m_renderService = &service;
    navigator->m_ui.m_interfaceActive = 1;
    KEY_TABLE *oldTable = g_keyTable;
    g_keyTable = 0;
    SD1_CHECK_INT(navigator->ProcessMessage(WM_KEYDOWN, 'A', 0), 1);
    SD1_CHECK_INT(navigator->ProcessMessage(WM_KEYUP, 'A', 0), 1);

    KEY_TABLE *table = (KEY_TABLE *)calloc(1, sizeof(KEY_TABLE));
    table->m_entries[18].m_type = 0;
    table->m_entries[18].m_primaryKey = 'T';
    g_keyTable = table;
    navigator->m_ui.m_currentShip = 0;
    navigator->m_map.m_mapMode = 7;
    SD1_CHECK_INT(navigator->ProcessMessage(WM_KEYDOWN, 'T', 0), 1);
    SD1_CHECK_INT(navigator->m_map.m_mapMode, 0);
    free(table);
    g_keyTable = oldTable;
    delete navigator;
}

SD1_TEST(group9_navigator_realize_flushes_texture_alpha_when_hud_hidden)
{
    Group9NavApi api;
    Group9NavService service;
    api.m_service = &service;
    NAVIGATOR *navigator = new NAVIGATOR;
    memset(&navigator->m_ui, 0, sizeof(navigator->m_ui));
    memset(&navigator->m_map, 0, sizeof(navigator->m_map));
    navigator->m_api = &api;
    navigator->m_dispatch = &api;
    navigator->m_renderService = &service;
    navigator->m_map.m_mapTextureId = INVALID_TEXTURE;
    navigator->m_map.m_font = INVALID_FONT;
    navigator->m_ui.m_currentShip = (PLAYER *)calloc(1, sizeof(PLAYER));
    navigator->m_ui.m_hideInterface = 1;
    navigator->m_map.m_compassGearTextureA = 777;
    navigator->m_map.m_mapMode = 0;
    int before = service.m_drawCount;
    SD1_CHECK_INT(navigator->Realize(16, 0), 0);
    SD1_CHECK_INT(service.m_drawCount, before + 2);
    SD1_CHECK_INT(service.m_lastTexture, 777);
    free(navigator->m_ui.m_currentShip);
    navigator->m_ui.m_currentShip = 0;
    delete navigator;
}

SD1_TEST(group9_navigator_world_loaders_preserve_fraction_and_bounds)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("navigator_group9", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("RESOURCE\\WORLDS");

    Sd1IdfRecord cannon[1];
    memset(cannon, 0, sizeof(cannon));
    cannon[0].fieldCount = 4;
    cannon[0].names[0] = "name";
    cannon[0].values[0] = "TestGun";
    cannon[0].names[1] = "firerange";
    cannon[0].values[1] = "12.5";
    cannon[0].names[2] = "params";
    cannon[0].values[2] = "1,2";
    cannon[0].names[3] = "filename";
    cannon[0].values[3] = "testgun";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\cannons.idf", cannon, 1));
    WORLD_DATA *data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadCannons(), 1);
    SD1_CHECK_NEAR(data->m_cannons[0].m_firerange, 12.5f, 0.0001f);
    SD1_CHECK_INT(data->m_cannons[0].m_params[0], 1);
    SD1_CHECK_INT(data->m_cannons[0].m_params[1], 2);
    SD1_CHECK_INT(data->m_cannons[0].m_params[2], 0);
    SD1_CHECK_INT(data->m_cannons[0].m_params[4], 0);
    SD1_CHECK_INT(data->m_cannons[0].unk_54, 0);
    delete data;

    static Sd1IdfRecord manyCannons[WORLD_CANNON_CAPACITY + 8];
    memset(manyCannons, 0, sizeof(manyCannons));
    for (int i = 0; i < (int)(WORLD_CANNON_CAPACITY + 8); ++i)
    {
        manyCannons[i].fieldCount = 1;
        manyCannons[i].names[0] = "name";
        manyCannons[i].values[0] = "Gun";
    }
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\cannons.idf", manyCannons, WORLD_CANNON_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadCannons(), WORLD_CANNON_CAPACITY);
    SD1_CHECK_INT(data->m_cannonCount, WORLD_CANNON_CAPACITY);
    SD1_CHECK_INT(data->m_nations[0].m_name[0], 0);
    delete data;

    Sd1IdfRecord nation[1];
    memset(nation, 0, sizeof(nation));
    nation[0].fieldCount = 2;
    nation[0].names[0] = "name";
    nation[0].values[0] = "Eng";
    nation[0].names[1] = "text";
    nation[0].values[1] = "England";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\nations.idf", nation, 1));
    data = new WORLD_DATA;
    strcpy(data->m_nations[0].m_filename, "stale");
    SD1_CHECK_INT(data->LoadNations(), 1);
    SD1_CHECK_INT(data->m_nations[0].m_filename[0], 0);
    delete data;

    Sd1IdfRecord island[1];
    memset(island, 0, sizeof(island));
    island[0].fieldCount = 2;
    island[0].names[0] = "name";
    island[0].values[0] = "Island";
    island[0].names[1] = "map_cell";
    island[0].values[1] = "10,20,30";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\islands_x.idf", island, 1));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadIslands(), 1);
    SD1_CHECK_INT(data->m_islands[0].m_mapCell, 10);
    SD1_CHECK_INT(data->m_islands[0].unk_114, 20);
    SD1_CHECK_INT(data->m_islands[0].unk_118, 30);
    delete data;
}

SD1_TEST(group9_navigator_game_entity_set_value_is_bounded)
{
    NAVIGATOR *navigator = new NAVIGATOR;
    navigator->m_api = 0;
    navigator->m_dispatch = 0;
    navigator->m_renderService = 0;
    navigator->m_soundService = 0;
    navigator->m_api2d = 0;
    navigator->m_map.m_mapTextureId = INVALID_TEXTURE;
    navigator->m_map.m_font = INVALID_FONT;
    for (int i = 0; i < GAME_ENTITY_VALUE_COUNT; ++i)
        navigator->m_value[i] = 1.0f;
    SD1_CHECK_INT(navigator->SetValue(GAME_ENTITY_VALUE_COUNT, 9.0f), 0);
    for (int j = 0; j < GAME_ENTITY_VALUE_COUNT; ++j)
        SD1_CHECK_NEAR(navigator->m_value[j], 1.0f, 0.0001f);
    SD1_CHECK_INT(navigator->SetValue(0, 3.0f), 1);
    SD1_CHECK_NEAR(navigator->m_value[0], 3.0f, 0.0001f);
    delete navigator;
}
