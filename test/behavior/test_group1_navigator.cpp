#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "fake_api.h"
#include "game_codes.h"
#include "message_cursor.h"
#include "layer_data.h"
#include "ship_entity.h"
#include "idf_test_writer.h"
#include "group1_test_helpers.h"
#include "NAVIGATOR/NAVIGATOR_data.h"
#include "NAVIGATOR/NAVIGATOR.h"

static const int NAV_TEST_TEXTURE_BUFFER_BYTES = 174720;

class NavigatorService : public FakeService
{
public:
    NavigatorService()
        : m_loadTextureResult(0), m_textureIdToWrite(-1), m_setTextureId(false), m_traceFraction(999.0f),
          m_textureWidth(16), m_textureHeight(16), m_textureMipCount(1)
    {
        memset(&m_layer, 0, sizeof(m_layer));
        memset(m_textureBuffer, 0, sizeof(m_textureBuffer));
    }

    long m_loadTextureResult;
    long m_textureIdToWrite;
    bool m_setTextureId;
    float m_traceFraction;
    LAYER_DATA m_layer;
    byte m_textureBuffer[NAV_TEST_TEXTURE_BUFFER_BYTES];
    int m_textureWidth;
    int m_textureHeight;
    int m_textureMipCount;

    virtual long LoadTexture(dword, dword outIndex)
    {
        if (m_setTextureId && outIndex)
            *(long *)outIndex = m_textureIdToWrite;
        return m_loadTextureResult;
    }

    virtual long GetTextureInfo(dword, dword outA, dword outB, dword outC)
    {
        if (outA)
            *(int *)outA = m_textureWidth;
        if (outB)
            *(int *)outB = m_textureHeight;
        if (outC)
            *(int *)outC = m_textureMipCount;
        return (long)m_textureBuffer;
    }

    virtual void *GetLayerData() { return &m_layer; }
    virtual float TraceModel(dword, dword, dword, dword, dword, dword, dword, dword) { return m_traceFraction; }
};

class NavigatorVapi : public FakeVapi
{
public:
    NavigatorVapi()
        : m_service(0), m_entityCount(0), m_chainCalls(0), m_getEntityCalls(0), m_lastGetEntity(0),
          m_cameraSlotResult(0), m_resourceHandle(5), m_serviceType2(0), m_fallbackValue(0)
    {
        memset(m_entityIds, 0, sizeof(m_entityIds));
        memset(m_entityValues, 0, sizeof(m_entityValues));
    }

    NavigatorService *m_service;
    dword m_entityIds[256];
    dword m_entityValues[256];
    int m_entityCount;
    int m_chainCalls;
    int m_getEntityCalls;
    dword m_lastGetEntity;
    long m_cameraSlotResult;
    long m_resourceHandle;
    dword m_serviceType2;
    dword m_fallbackValue;

    void SetEntity(dword id, dword value)
    {
        for (int i = 0; i < m_entityCount; ++i)
        {
            if (m_entityIds[i] == id)
            {
                m_entityValues[i] = value;
                return;
            }
        }
        if (m_entityCount < 256)
        {
            m_entityIds[m_entityCount] = id;
            m_entityValues[m_entityCount] = value;
            ++m_entityCount;
        }
    }

    virtual dword GetEntity(dword handle)
    {
        ++m_getEntityCalls;
        m_lastGetEntity = handle;
        for (int i = m_entityCount - 1; i >= 0; --i)
        {
            if (m_entityIds[i] == handle)
                return m_entityValues[i];
        }
        return m_fallbackValue;
    }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long type) { return type == 2 ? (void *)m_service : (void *)m_serviceType2; }
    virtual long GetCameraSlotByIndex(long) { return m_cameraSlotResult; }
    virtual long FindEntityByName(const char *, const char *) { return -1; }
    virtual long FindResourceHandle(const char *, const char *) { return m_resourceHandle; }
    virtual long __cdecl Send_Message(long, long, long, char *, ...) { return 0; }
    virtual void *__cdecl Send_Event_For_Reply(long, long, long, char *, ...) { return 0; }
    virtual dword __cdecl Send_Command(long, long, long, char *, ...) { return 0; }
    virtual long SetChainField(long, long, long, long)
    {
        ++m_chainCalls;
        return 1;
    }
    virtual void *GetCoreInterface(long) { return this; }
};

static PLAYER *makePlayer()
{
    return (PLAYER *)calloc(1, sizeof(PLAYER));
}

static SHIP *makeShip()
{
    return (SHIP *)calloc(1, sizeof(SHIP));
}

static NAVIGATOR *makeNavigator(NavigatorVapi &api, NavigatorService &service)
{
    NAVIGATOR *navigator = new NAVIGATOR;
    memset(&navigator->m_ui, 0, sizeof(navigator->m_ui));
    memset(&navigator->m_map, 0, sizeof(navigator->m_map));
    navigator->m_api = &api;
    navigator->m_dispatch = &api;
    navigator->m_renderService = &service;
    navigator->m_soundService = 0;
    navigator->m_map.m_mapTextureId = INVALID_TEXTURE;
    navigator->m_map.m_font = 0;
    navigator->m_map.m_currentIndex = -1;
    navigator->m_map.m_fortId = 0;
    navigator->m_map.m_fortCannonId = 0;
    navigator->m_map.m_fortEventTimer = 100000;
    navigator->m_map.m_mapMode = 1;
    navigator->m_map.m_showCompass = 1;
    navigator->m_map.m_trackTargets = 1;
    navigator->m_map.m_coordinator = 0;
    navigator->m_world.m_targetScanTimer = 100000;
    navigator->m_world.m_targetsUpdateTimer = 0;
    navigator->m_world.m_islandEntityId = -1;
    navigator->m_world.m_mapPath[0] = 0;
    strcpy(navigator->m_world.m_mapPath, "ocean");
    strcpy(navigator->m_world.m_mapName, "ocean");
    return navigator;
}

SD1_TEST(navigator_draw_map_returns_zero_on_normal_path)
{
    NavigatorVapi api;
    NavigatorService service;
    api.m_service = &service;
    NAVIGATOR *navigator = makeNavigator(api, service);
    navigator->m_map.m_currentIndex = -1;
    navigator->m_map.m_targetCount = 0;
    SD1_CHECK_INT(navigator->DrawMap(), 0);
    delete navigator;
}

SD1_TEST(navigator_at_target_guards_row_start_and_last_cell)
{
    byte backing[8];
    memset(backing, 0, sizeof(backing));
    byte *grid = &backing[1];
    NAVIGATOR_MAP map;
    map.InitMap(grid, 4, 1);
    backing[0] = 9;
    grid[0] = 7;
    grid[1] = 0;
    grid[2] = 0;
    grid[3] = 0;
    map.AtTarget(5, 9, 7);
    SD1_CHECK_INT(grid[0], 7);

    memset(backing, 0, sizeof(backing));
    grid[0] = 9;
    grid[1] = 7;
    grid[2] = 0;
    grid[3] = 9;
    backing[5] = 9;
    map.InitMap(grid, 4, 1);
    map.AtTarget(5, 9, 7);
    SD1_CHECK_INT(grid[1], 5);
    SD1_CHECK_INT(grid[3], 9);
}

SD1_TEST(navigator_select_ammo_missing_field_uses_default)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("navigator_ammo", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("resource\\worlds");
    Sd1IdfRecord records[1];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "name";
    records[0].values[0] = "Cannonballs";
    SD1_CHECK(Sd1WriteIdfFile("resource\\worlds\\goods.idf", records, 1));

    NavigatorVapi api;
    NavigatorService service;
    api.m_service = &service;
    NAVIGATOR *navigator = makeNavigator(api, service);
    PLAYER *player = makePlayer();
    static char goodsTable[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
    memset(goodsTable, 0, sizeof(goodsTable));
    strcpy(goodsTable[0], "Cannonballs");
    player->m_goodsNames = goodsTable;
    player->m_ship.m_goods[0] = 1;
    navigator->m_ui.m_currentShip = player;
    navigator->m_ui.m_ammoCounts[0] = 1;
    navigator->m_map.m_selectedAmmo = -1;
    g_fireRangeModifier = 5.0f;
    navigator->SelectAmmo("Cannonballs");
    SD1_CHECK_NEAR(g_fireRangeModifier, 1.0f, 0.0001f);
    free(player);
    delete navigator;
}

SD1_TEST(navigator_update_targets_ignores_filter_without_current_target)
{
    NavigatorVapi api;
    NavigatorService service;
    api.m_service = &service;
    NAVIGATOR *navigator = makeNavigator(api, service);
    strcpy(navigator->m_world.m_mapName, "island");
    SHIP *currentShip = makeShip();
    api.SetEntity(99, (dword)currentShip);
    navigator->m_map.m_currentId = 99;
    navigator->m_map.m_targetCount = 0;
    navigator->m_ui.m_filterEnemies = 1;
    navigator->UpdateTargets(100);
    SD1_CHECK_INT(api.m_chainCalls, 0);
    free(currentShip);
    delete navigator;
}

SD1_TEST(navigator_execute_searches_all_children_for_flagship)
{
    NavigatorVapi api;
    NavigatorService service;
    api.m_service = &service;
    api.m_resourceHandle = 0;
    NAVIGATOR *navigator = makeNavigator(api, service);
    PLAYER *player = makePlayer();
    PLAYER *targetPlayer = makePlayer();
    PLAYER *flagship = makePlayer();
    PLAYER *child = makePlayer();
    SHIP *targetShip = makeShip();
    dword marqueStates[8];
    memset(marqueStates, 0, sizeof(marqueStates));
    player->m_profile.m_nodeHandle = 1;
    player->m_shipSkills.m_viewState = 0;
    player->m_pointers.m_pMarqueStates = marqueStates;
    player->m_children[3] = child;
    targetPlayer->m_profile.m_isPlayer = PLAYER_KIND_AI;
    targetPlayer->m_profile.m_nation = 2;
    targetPlayer->m_state = 1;
    targetPlayer->m_pointers.m_flagship = child;
    targetShip->m_categoryFlags = 4;
    targetShip->m_owner = targetPlayer;
    api.SetEntity(2, (dword)targetShip);
    navigator->m_ui.m_currentShip = player;
    navigator->m_ui.m_nearestTargetDist = 0.0f;
    navigator->m_ui.m_targetMode = NAV_TARGET_MODE_NONE;
    navigator->m_map.m_currentId = 1;
    navigator->m_map.m_targetCount = 1;
    navigator->m_map.m_targets[0].id = 2;
    navigator->m_map.m_targets[0].m_eventFlags = 0;
    navigator->m_map.m_waypointCount = 0;
    navigator->Execute(16);
    SD1_CHECK_INT(marqueStates[2], 2);
    SD1_CHECK_INT(navigator->m_map.m_targets[0].m_eventFlags & 2, 2);
    free(child);
    free(flagship);
    free(targetPlayer);
    free(player);
    free(targetShip);
    delete navigator;
}

SD1_TEST(navigator_realize_skips_rotation_without_target)
{
    NavigatorVapi api;
    NavigatorService service;
    api.m_service = &service;
    NAVIGATOR *navigator = makeNavigator(api, service);
    PLAYER *player = makePlayer();
    navigator->m_ui.m_currentShip = player;
    navigator->m_ui.m_hideInterface = 0;
    navigator->m_ui.m_filterEnemies = 0;
    navigator->m_map.m_mapMode = 1;
    navigator->m_map.m_currentIndex = -1;
    navigator->m_map.m_currentId = 0;
    navigator->m_map.m_targetCount = 0;
    api.m_getEntityCalls = 0;
    navigator->Realize(16, 0);
    SD1_CHECK_INT(api.m_getEntityCalls, 1);
    free(player);
    delete navigator;
}

SD1_TEST(navigator_get_combat_ships_bounds_result)
{
    NavigatorVapi api;
    NavigatorService service;
    api.m_service = &service;
    NAVIGATOR *navigator = makeNavigator(api, service);
    SHIP *targetShip = makeShip();
    PLAYER *targetPlayer = makePlayer();
    targetPlayer->m_profile.m_isPlayer = PLAYER_KIND_AI;
    targetShip->m_owner = targetPlayer;
    api.m_fallbackValue = (dword)targetShip;
    for (int i = 0; i < NAVIGATOR_SHIP_CAPACITY + 6; ++i)
        navigator->m_map.m_targets[i].id = i + 10;
    navigator->m_map.m_targetCount = NAVIGATOR_SHIP_CAPACITY + 6;
    navigator->m_map.m_currentId = -1;
    struct
    {
        MESSAGE_HEAD head;
        dword payload[1];
    } message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_NAVIGATOR_GET_COMBAT_SHIPS;
    SD1_CHECK_INT(navigator->ProcessMessage((LPBYTE)&message) != 0, 1);
    SD1_CHECK_INT(g_combatShips.m_count, NAVIGATOR_SHIP_CAPACITY);
    SD1_CHECK_INT(g_combatShips.m_listSize, NAVIGATOR_SHIP_CAPACITY * 4);
    free(targetPlayer);
    free(targetShip);
    delete navigator;
}

SD1_TEST(navigator_update_game_handles_missing_target_and_coordinator)
{
    NavigatorVapi api;
    NavigatorService service;
    api.m_service = &service;
    NAVIGATOR *navigator = makeNavigator(api, service);
    PLAYER *player = makePlayer();
    SHIP *currentShip = makeShip();
    player->m_profile.m_nodeHandle = 1;
    player->m_shipSkills.m_viewState = 0;
    player->m_tail.m_sectorAngle = 0.0f;
    currentShip->m_boundsB.z = 1.0f;
    currentShip->m_serviceId = 0;
    api.SetEntity(1, (dword)currentShip);
    navigator->m_ui.m_currentShip = player;
    navigator->m_map.m_currentId = 1;
    navigator->m_map.m_targetCount = 1;
    navigator->m_map.m_targets[0].id = 77;
    navigator->m_map.m_coordinator = 0;
    navigator->m_map.m_fortId = 77;
    navigator->m_map.m_fortCannonId = 0;
    navigator->m_map.m_fortEventTimer = 100000;
    NAV_COMBAT_ARGS args;
    memset(&args, 0, sizeof(args));
    SD1_CHECK_INT(navigator->UpdateGame(args), 1);
    free(currentShip);
    free(player);
    delete navigator;
}

SD1_TEST(navigator_update_combat_without_coordinator)
{
    NavigatorVapi api;
    NavigatorService service;
    api.m_service = &service;
    NAVIGATOR *navigator = makeNavigator(api, service);
    struct
    {
        MESSAGE_HEAD head;
        dword payload[4];
    } message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_NAVIGATOR_UPDATE_COMBAT;
    navigator->m_map.m_coordinator = 0;
    navigator->m_ui.m_currentShip = 0;
    navigator->m_map.m_currentId = -1;
    navigator->m_map.m_targetCount = 0;
    strcpy(navigator->m_world.m_mapPath, "ocean");
    SD1_CHECK_INT(navigator->ProcessMessage((LPBYTE)&message), 0);
    delete navigator;
}

SD1_TEST(navigator_send_target_event_returns_zero_without_plane)
{
    NavigatorVapi api;
    NavigatorService service;
    api.m_service = &service;
    NAVIGATOR *navigator = makeNavigator(api, service);
    NAV_EVENT_PACKET packet;
    memset(&packet, 0, sizeof(packet));
    packet.m_message.head.id = sizeof(MESSAGE);
    SD1_CHECK_INT(navigator->SendTargetEvent(&packet, 0, 0), 0);
    delete navigator;
}

SD1_TEST(navigator_update_game_returns_one_without_current_ship)
{
    NavigatorVapi api;
    NavigatorService service;
    api.m_service = &service;
    NAVIGATOR *navigator = makeNavigator(api, service);
    navigator->m_ui.m_currentShip = 0;
    NAV_COMBAT_ARGS args;
    memset(&args, 0, sizeof(args));
    SD1_CHECK_INT(navigator->UpdateGame(args), 1);
    delete navigator;
}

SD1_TEST(navigator_init_map_texture_requires_valid_header)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("navigator_map", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("RESOURCE\\DGLMAPS");
    FILE *stream = fopen("RESOURCE\\DGLMAPS\\test.dlt", "wb");
    SD1_CHECK(stream != 0);
    if (stream)
    {
        fwrite("abc", 1, 3, stream);
        fclose(stream);
    }
    NavigatorVapi api;
    NavigatorService service;
    api.m_service = &service;
    NAVIGATOR *navigator = makeNavigator(api, service);
    strcpy(navigator->m_world.m_mapName, "test");
    service.m_setTextureId = true;
    service.m_textureIdToWrite = 7;
    SD1_CHECK_INT(navigator->InitMapTexture(0), 0);
    SD1_CHECK_INT(navigator->m_map.m_mapTextureId, 7);
    delete navigator;
}

SD1_TEST(navigator_init_map_texture_validates_header_and_capacity)
{
    struct NavMapHeader
    {
        int size;
        int width;
        int height;
        int levels;
        float scale;
    };
    char tempDir[MAX_PATH];
    Group1MakeTempDir("navigator_map_bounds", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("RESOURCE\\DGLMAPS");

    NavigatorVapi api;
    NavigatorService service;
    api.m_service = &service;
    NAVIGATOR *navigator = makeNavigator(api, service);
    strcpy(navigator->m_world.m_mapName, "bounds");
    service.m_setTextureId = true;
    service.m_textureIdToWrite = 7;

    NavMapHeader header;
    header.size = 64;
    header.width = 2;
    header.height = 2;
    header.levels = 1;
    header.scale = 0.5f;
    byte pixels[64];
    memset(pixels, 0, sizeof(pixels));
    FILE *stream = fopen("RESOURCE\\DGLMAPS\\bounds.dlt", "wb");
    SD1_CHECK(stream != 0);
    if (stream)
    {
        fwrite(&header, sizeof(header), 1, stream);
        fwrite(pixels, 1, sizeof(pixels), stream);
        fclose(stream);
    }
    SD1_CHECK_INT(navigator->InitMapTexture(0), 1);
    SD1_CHECK_INT(navigator->m_map.m_mapFileData, 64);
    SD1_CHECK_INT(navigator->m_map.m_gridWidth, 2);
    SD1_CHECK_INT(navigator->m_map.m_gridHeight, 2);
    SD1_CHECK_INT(navigator->m_map.m_gridStride, 1);
    SD1_CHECK_NEAR(navigator->m_map.m_worldToMapScale, 0.5f, 0.0001f);

    service.m_textureIdToWrite = 8;
    header.size = 513;
    header.scale = 0.5f;
    stream = fopen("RESOURCE\\DGLMAPS\\bounds.dlt", "wb");
    if (stream)
    {
        fwrite(&header, sizeof(header), 1, stream);
        fwrite(pixels, 1, sizeof(pixels), stream);
        fclose(stream);
    }
    SD1_CHECK_INT(navigator->InitMapTexture(0), 0);

    service.m_textureIdToWrite = 9;
    header.size = 64;
    header.scale = 0.0f;
    stream = fopen("RESOURCE\\DGLMAPS\\bounds.dlt", "wb");
    if (stream)
    {
        fwrite(&header, sizeof(header), 1, stream);
        fwrite(pixels, 1, sizeof(pixels), stream);
        fclose(stream);
    }
    SD1_CHECK_INT(navigator->InitMapTexture(0), 0);

    service.m_textureIdToWrite = 10;
    header.scale = 0.5f;
    header.width = 0;
    stream = fopen("RESOURCE\\DGLMAPS\\bounds.dlt", "wb");
    if (stream)
    {
        fwrite(&header, sizeof(header), 1, stream);
        fwrite(pixels, 1, sizeof(pixels), stream);
        fclose(stream);
    }
    SD1_CHECK_INT(navigator->InitMapTexture(0), 0);

    service.m_textureWidth = 256;
    service.m_textureHeight = 256;
    service.m_textureMipCount = 6;
    service.m_textureIdToWrite = 11;
    header.width = 256;
    header.height = 256;
    header.levels = 6;
    header.scale = 0.5f;
    header.size = NAV_TEST_TEXTURE_BUFFER_BYTES;
    stream = fopen("RESOURCE\\DGLMAPS\\bounds.dlt", "wb");
    if (stream)
    {
        fwrite(&header, sizeof(header), 1, stream);
        fwrite(service.m_textureBuffer, 1, sizeof(service.m_textureBuffer), stream);
        fclose(stream);
    }
    SD1_CHECK_INT(navigator->InitMapTexture(0), 1);
    SD1_CHECK_INT(navigator->m_map.m_mapFileData, NAV_TEST_TEXTURE_BUFFER_BYTES);

    service.m_textureIdToWrite = 12;
    header.size = NAV_TEST_TEXTURE_BUFFER_BYTES + 1;
    stream = fopen("RESOURCE\\DGLMAPS\\bounds.dlt", "wb");
    if (stream)
    {
        fwrite(&header, sizeof(header), 1, stream);
        fwrite(service.m_textureBuffer, 1, sizeof(service.m_textureBuffer), stream);
        fclose(stream);
    }
    SD1_CHECK_INT(navigator->InitMapTexture(0), 0);
    delete navigator;
}

SD1_TEST(navigator_idf_open_load_cache_and_failure_cleanup)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("navigator_idf", tempDir, sizeof(tempDir));
    char path[MAX_PATH];
    sprintf(path, "%s\\navigator.idf", tempDir);
    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "name";
    records[0].values[0] = "one";
    records[1].fieldCount = 1;
    records[1].names[0] = "name";
    records[1].values[0] = "two";
    SD1_CHECK(Sd1WriteIdfFile(path, records, 2));
    IDF idf;
    SD1_CHECK_INT(idf.Open(path), 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    idf.Close();
    SD1_CHECK_INT((int)idf.m_hFile, 0);
    IDF failed;
    SD1_CHECK_INT(failed.Open("missing_navigator.idf"), 0);
    SD1_CHECK_INT((int)failed.m_hFile, 0);
    failed.Close();
}

SD1_TEST(navigator_world_data_constructor_and_loaders)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("navigator_world", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("RESOURCE\\WORLDS");

    Sd1IdfRecord officers[WORLD_OFFICER_CAPACITY];
    memset(officers, 0, sizeof(officers));
    for (int i = 0; i < WORLD_OFFICER_CAPACITY; ++i)
    {
        officers[i].fieldCount = 1;
        officers[i].names[0] = "name";
        officers[i].values[0] = "Officer";
    }
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\officer.idf", officers, WORLD_OFFICER_CAPACITY));

    Sd1IdfRecord islands[1];
    memset(islands, 0, sizeof(islands));
    islands[0].fieldCount = 3;
    islands[0].names[0] = "name";
    islands[0].values[0] = "Island";
    islands[0].names[1] = "map_cell";
    islands[0].values[1] = "10,20,30";
    islands[0].names[2] = "type";
    islands[0].values[2] = "1,2,3";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\islands_x.idf", islands, 1));

    WORLD_DATA *data = new WORLD_DATA;
    SD1_CHECK_INT(data->m_skills[0].m_filename[0], 0);
    SD1_CHECK_INT(data->m_cannons[0].m_params[4], 0);
    SD1_CHECK_INT(data->m_islands[0].unk_114, 0);
    SD1_CHECK_INT(data->LoadOfficers(), WORLD_OFFICER_CAPACITY);
    SD1_CHECK_INT(data->m_officerCount, WORLD_OFFICER_CAPACITY);
    SD1_CHECK_INT(data->m_items[0].m_name[0], 0);
    SD1_CHECK_INT(data->LoadIslands(), 1);
    SD1_CHECK_INT(data->m_islands[0].m_mapCell, 10);
    SD1_CHECK_INT(data->m_islands[0].unk_114, 20);
    SD1_CHECK_INT(data->m_islands[0].unk_118, 30);
    delete data;
}

SD1_TEST(navigator_update_game_bounds_combat_lists)
{
    NavigatorVapi api;
    NavigatorService service;
    api.m_service = &service;
    api.m_resourceHandle = 5;
    api.SetEntity((dword)-1, 0);
    NAVIGATOR *navigator = makeNavigator(api, service);
    PLAYER *player = makePlayer();
    PLAYER *enemyPlayer = makePlayer();
    SHIP *currentShip = makeShip();
    SHIP *enemyShips[140];
    int i;
    for (i = 0; i < 140; ++i)
    {
        enemyShips[i] = makeShip();
        enemyShips[i]->m_owner = enemyPlayer;
        enemyShips[i]->m_serviceId = 5;
        enemyShips[i]->m_value[0] = 1000.0f;
        enemyShips[i]->m_value[2] = 1000.0f;
        enemyShips[i]->m_boundsB.z = 0.1f;
    }
    player->m_profile.m_nodeHandle = 1;
    player->m_shipSkills.m_viewState = 0;
    currentShip->m_boundsB.z = 1.0f;
    currentShip->m_serviceId = 5;
    enemyPlayer->m_profile.m_isPlayer = PLAYER_KIND_AI;
    enemyPlayer->m_profile.m_nation = 2;
    enemyPlayer->m_ship.m_shipClass = 1;
    api.SetEntity(1, (dword)currentShip);
    navigator->m_ui.m_currentShip = player;
    navigator->m_ui.m_fantomCount = 0;
    navigator->m_map.m_currentId = 1;
    navigator->m_map.m_targetCount = 140;
    navigator->m_map.m_fortId = 0;
    navigator->m_map.m_fortCannonId = 0;
    navigator->m_map.m_fortEventTimer = 100000;
    navigator->m_map.m_coordinator = 0;
    for (i = 0; i < 140; ++i)
    {
        navigator->m_map.m_targets[i].id = i + 10;
        api.SetEntity(i + 10, (dword)enemyShips[i]);
    }
    g_gridStep = 3.0f;
    NAV_COMBAT_ARGS args;
    memset(&args, 0, sizeof(args));
    SD1_CHECK_INT(navigator->UpdateGame(args), 1);
    for (i = 0; i < 140; ++i)
        free(enemyShips[i]);
    free(currentShip);
    free(enemyPlayer);
    free(player);
    delete navigator;
}

SD1_TEST(navigator_find_path3_bounds_path_array)
{
    NAVIGATOR_MAP *map = new NAVIGATOR_MAP;
    map->m_width = 0;
    map->m_height = 0;
    map->m_grid = 0;
    map->m_pathCount = NAVIGATOR_POINT_CAPACITY - 1;
    NAV_POINT start;
    start.x = 0;
    start.y = 0;
    NAV_POINT away;
    away.x = 10;
    away.y = 0;
    int outPoint[2];
    int stuckFlag = 0;
    SD1_CHECK_INT(map->FindPath3(5, start, away, 1, -1, outPoint, &stuckFlag), 1);
    SD1_CHECK_INT(map->m_pathCount, NAVIGATOR_POINT_CAPACITY);

    map->m_pathCount = NAVIGATOR_POINT_CAPACITY;
    stuckFlag = 0;
    SD1_CHECK_INT(map->FindPath3(5, start, away, 1, -1, outPoint, &stuckFlag), 0);
    SD1_CHECK_INT(stuckFlag, 1);
    SD1_CHECK_INT(map->m_pathCount, NAVIGATOR_POINT_CAPACITY);
    delete map;
}
