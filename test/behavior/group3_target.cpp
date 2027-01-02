#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "group3_mocks.h"
#include "engine_config.h"
#include "camera.h"
#include "TARGET.h"
#include "idf_test_writer.h"

PLAYER::PLAYER()
{
}

GAME_DATE::GAME_DATE()
{
}

static Group3Service g_service;
static Group3Vapi g_mockApi;
static ENGINE_CONFIG g_config;
static ENGINE_CAMERA_RECORD g_camera;
static GAME_ENTITY g_cameraEntity;
static GAME_ENTITY g_hitEntity;
static TARGET_SYSTEMDATA g_systemData;
static char g_goodsNameTable[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];

static dword g_traceHitId;
static float g_traceResult;

static float TraceModelHook(dword start, dword end, dword objectIdOut, dword groupOut, dword triangleOut,
                            dword normalOut, dword flags, dword idList)
{
    if (objectIdOut)
        *reinterpret_cast<dword *>(objectIdOut) = g_traceHitId;
    return g_traceResult;
}

static void *GetEntityHook(dword handle)
{
    if (handle == 50)
        return &g_cameraEntity;
    if (handle == g_traceHitId)
        return &g_hitEntity;
    return 0;
}

static void setupBaseApi()
{
    g_mockApi.m_services[2] = &g_service;
    g_mockApi.m_services[1] = 0;
    g_mockApi.m_font = 0;
    g_mockApi.m_camera = &g_camera;
    g_mockApi.m_gameConfig = &g_config;
    g_mockApi.m_cameraSlot = 0;
    g_mockApi.m_getEntityHook = GetEntityHook;
    g_mockApi.m_findEntityHook = 0;
    g_mockApi.m_findResourceHook = 0;
    g_mockApi.ResetMessages();
    g_service.m_texture = 1000;
    g_service.m_traceModelHook = TraceModelHook;
    g_service.m_contextSlotHook = 0;
    g_service.m_trackHook = 0;
    g_service.m_textureDescHook = 0;
    memset(&g_camera, 0, sizeof(g_camera));
    memset(&g_config, 0, sizeof(g_config));
    strcpy(g_config.language, "English");
    memset(g_cameraEntity.m_matrix.m, 0, sizeof(g_cameraEntity.m_matrix.m));
    memset(&g_systemData.m_profile, 0, sizeof(g_systemData.m_profile));
    memset(&g_systemData.m_ship, 0, sizeof(g_systemData.m_ship));
    memset(&g_systemData.m_rig, 0, sizeof(g_systemData.m_rig));
    memset(&g_systemData.m_block, 0, sizeof(g_systemData.m_block));
    g_systemData.m_goodsNames = g_goodsNameTable;
    memset(g_goodsNameTable, 0, sizeof(g_goodsNameTable));
    strcpy(g_goodsNameTable[0], "x");
    strcpy(g_goodsNameTable[1], "Cannonballs");
}

SD1_TEST(group3_target_init_rejects_missing_config)
{
    setupBaseApi();
    g_mockApi.m_gameConfig = 0;
    TARGET *target = new TARGET;
    SD1_CHECK_INT(target->Init(&g_mockApi), 0);
    delete target;
}

SD1_TEST(group3_target_init_skips_goods_record_without_filename)
{
    setupBaseApi();
    char tempPath[MAX_PATH];
    char workPath[MAX_PATH];
    char resourcePath[MAX_PATH];
    char worldsPath[MAX_PATH];
    char goodsPath[MAX_PATH];
    char originalPath[MAX_PATH];
    GetTempPathA(sizeof(tempPath), tempPath);
    sprintf(workPath, "%ssd1_group3_target_%lu", tempPath, (unsigned long)GetCurrentProcessId());
    sprintf(resourcePath, "%s\\resource", workPath);
    sprintf(worldsPath, "%s\\worlds", resourcePath);
    sprintf(goodsPath, "%s\\goods.idf", worldsPath);
    CreateDirectoryA(workPath, 0);
    CreateDirectoryA(resourcePath, 0);
    CreateDirectoryA(worldsPath, 0);
    Sd1IdfRecord record;
    memset(&record, 0, sizeof(record));
    record.fieldCount = 1;
    record.names[0] = "name";
    record.values[0] = "missing_filename";
    SD1_CHECK(Sd1WriteIdfFile(goodsPath, &record, 1) != 0);
    GetCurrentDirectoryA(sizeof(originalPath), originalPath);
    SD1_CHECK(SetCurrentDirectoryA(workPath) != 0);

    TARGET *target = new TARGET;
    BOOL result = target->Init(&g_mockApi);
    delete target;

    SetCurrentDirectoryA(originalPath);
    DeleteFileA(goodsPath);
    RemoveDirectoryA(worldsPath);
    RemoveDirectoryA(resourcePath);
    RemoveDirectoryA(workPath);
    SD1_CHECK_INT(result, 1);
}

SD1_TEST(group3_target_realize_handles_unknown_ship_and_missing_hit_entity)
{
    setupBaseApi();
    TARGET *target = new TARGET;
    target->m_api = &g_mockApi;
    target->m_service = &g_service;
    target->m_flags = 0;
    memset(target->m_textBuffers, 0, sizeof(target->m_textBuffers));
    memset(target->m_goodsNames, 0, sizeof(target->m_goodsNames));
    target->m_goodsCount = 0;
    target->m_cameraEntityId = 50;
    target->m_items = &g_systemData;
    target->m_showFlag = 1;
    target->m_scrollSpeed = 0.0f;
    target->m_stateA = 0;
    target->m_stateB = 0;
    target->m_panelTimer = 0;
    target->m_handle = 0;
    target->m_superiorIdx = 3;
    target->m_fineIdx = 2;
    target->m_goodIdx = 1;
    target->m_ordinaryIdx = 0;
    target->m_path = new LOCALIZED_PATH("", "", "");

    g_hitEntity.m_owner = 0;
    g_traceHitId = 60;
    g_traceResult = 0.5f;
    memset(target->m_textBuffers, 0, sizeof(target->m_textBuffers));
    SD1_CHECK_INT(target->Realize(0, 0), 0);

    g_hitEntity.m_owner = &g_systemData;
    g_systemData.m_profile.m_nation = 0;
    g_systemData.m_profile.m_items[0] = 0;
    g_systemData.m_profile.m_items[1] = 0;
    g_systemData.m_profile.m_items[2] = 0;
    g_systemData.m_profile.m_items[3] = 0;
    strcpy(g_systemData.m_ship.m_model, "unknown_model");
    strcpy(g_systemData.m_ship.m_shipName, "Test");
    strcpy(g_systemData.m_ship.m_ammoName, "Cannonballs");
    g_systemData.m_ship.m_shipClass = 1;
    g_systemData.m_ship.m_hullRatio = 0.5f;
    g_systemData.m_ship.m_crewCur = 10;
    g_systemData.m_rig.m_rigRatio = 1.0f;
    g_targetData.m_shipCount = 0;
    strcpy(target->m_fmtFortGarrison, "G%d");
    strcpy(target->m_fmtFortCannons, "C%d");
    strcpy(target->m_fmtFortDestruct, "D%d");
    strcpy(target->m_fmtFortLocation, "L%s");
    strcpy(target->m_fmtShipSkills, "S%d%d%d");
    strcpy(target->m_fmtShipDamage, "D%s%d%d");
    strcpy(target->m_fmtShipCrew, "C%d%.0f");
    strcpy(target->m_fmtShipRealShip, "T=%s N=%s S=%s C=%d K=%d");
    strcpy(target->m_fmtShipBoat, "T=%s N=%s");
    SD1_CHECK_INT(target->Realize(0, 0), 0);
    SD1_CHECK(strstr(target->m_textBuffers[0], "N= S=Test C=1 K=0") != 0);

    g_mockApi.m_camera = 0;
    target->UpdateGeometry();
    g_mockApi.m_camera = &g_camera;
    delete target;
}

static int Group3WriteManyWorldRecords(const char *path, const char *fieldName, int recordCount)
{
    static Sd1IdfRecord records[WORLD_ITEM_CAPACITY + 8];
    memset(records, 0, sizeof(records));
    for (int i = 0; i < recordCount; ++i)
    {
        records[i].fieldCount = 1;
        records[i].names[0] = fieldName;
        records[i].values[0] = "1";
    }
    return Sd1WriteIdfFile(path, records, recordCount);
}

SD1_TEST(group3_target_world_loaders_preserve_values_and_capacity)
{
    char tempPath[MAX_PATH];
    char workPath[MAX_PATH];
    char resourcePath[MAX_PATH];
    char worldsPath[MAX_PATH];
    char originalPath[MAX_PATH];
    GetTempPathA(sizeof(tempPath), tempPath);
    sprintf(workPath, "%ssd1_group3_target_data_%lu", tempPath, (unsigned long)GetCurrentProcessId());
    sprintf(resourcePath, "%s\\RESOURCE", workPath);
    sprintf(worldsPath, "%s\\WORLDS", resourcePath);
    CreateDirectoryA(workPath, 0);
    CreateDirectoryA(resourcePath, 0);
    CreateDirectoryA(worldsPath, 0);
    GetCurrentDirectoryA(sizeof(originalPath), originalPath);
    SD1_CHECK(SetCurrentDirectoryA(workPath) != 0);

    Sd1IdfRecord cannons[1];
    memset(cannons, 0, sizeof(cannons));
    cannons[0].fieldCount = 4;
    cannons[0].names[0] = "name";
    cannons[0].values[0] = "TestGun";
    cannons[0].names[1] = "firerange";
    cannons[0].values[1] = "12.5";
    cannons[0].names[2] = "params";
    cannons[0].values[2] = "1,2";
    cannons[0].names[3] = "filename";
    cannons[0].values[3] = "gun";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\cannons.idf", cannons, 1));
    WORLD_DATA *data = new WORLD_DATA;
    data->m_cannons[0].m_params[2] = 7;
    data->m_cannons[0].unk_54 = 9;
    SD1_CHECK_INT(data->LoadCannons(), 1);
    SD1_CHECK_NEAR(data->m_cannons[0].m_firerange, 12.5f, 0.0001f);
    SD1_CHECK_STR(data->m_cannons[0].m_name, "TestGun");
    SD1_CHECK_STR(data->m_cannons[0].m_filename, "gun");
    SD1_CHECK_INT(data->m_cannons[0].m_params[0], 1);
    SD1_CHECK_INT(data->m_cannons[0].m_params[1], 2);
    SD1_CHECK_INT(data->m_cannons[0].m_params[2], 0);
    SD1_CHECK_INT(data->m_cannons[0].m_params[4], 0);
    SD1_CHECK_INT(data->m_cannons[0].unk_54, 0);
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
    SD1_CHECK_STR(data->m_nations[0].m_name, "Eng");
    SD1_CHECK_INT(data->m_nations[0].m_filename[0], 0);
    delete data;

    Sd1IdfRecord islands[1];
    memset(islands, 0, sizeof(islands));
    islands[0].fieldCount = 2;
    islands[0].names[0] = "name";
    islands[0].values[0] = "Island";
    islands[0].names[1] = "map_cell";
    islands[0].values[1] = "10,20,30";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\islands_x.idf", islands, 1));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadIslands(), 1);
    SD1_CHECK_INT(data->m_islands[0].m_mapCell, 10);
    SD1_CHECK_INT(data->m_islands[0].unk_114, 20);
    SD1_CHECK_INT(data->m_islands[0].unk_118, 30);
    delete data;

    SD1_CHECK(Group3WriteManyWorldRecords("RESOURCE\\WORLDS\\cannons.idf", "name", WORLD_CANNON_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadCannons(), WORLD_CANNON_CAPACITY);
    SD1_CHECK_INT(data->m_cannonCount, WORLD_CANNON_CAPACITY);
    delete data;

    SD1_CHECK(Group3WriteManyWorldRecords("RESOURCE\\WORLDS\\nations.idf", "name", WORLD_NATION_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadNations(), WORLD_NATION_CAPACITY);
    SD1_CHECK_INT(data->m_nationCount, WORLD_NATION_CAPACITY);
    delete data;

    SD1_CHECK(Group3WriteManyWorldRecords("RESOURCE\\WORLDS\\ships.idf", "class", WORLD_SHIP_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadShips(), WORLD_SHIP_CAPACITY);
    SD1_CHECK_INT(data->m_shipCount, WORLD_SHIP_CAPACITY);
    delete data;

    SD1_CHECK(Group3WriteManyWorldRecords("RESOURCE\\WORLDS\\officer.idf", "name", WORLD_OFFICER_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadOfficers(), WORLD_OFFICER_CAPACITY);
    SD1_CHECK_INT(data->m_officerCount, WORLD_OFFICER_CAPACITY);
    delete data;

    SD1_CHECK(Group3WriteManyWorldRecords("RESOURCE\\WORLDS\\items.idf", "name", WORLD_ITEM_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadItems(), WORLD_ITEM_CAPACITY);
    SD1_CHECK_INT(data->m_itemCount, WORLD_ITEM_CAPACITY);
    delete data;

    SD1_CHECK(Group3WriteManyWorldRecords("RESOURCE\\WORLDS\\skills.idf", "name", WORLD_SKILL_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadSkills(), WORLD_SKILL_CAPACITY);
    SD1_CHECK_INT(data->m_skillCount, WORLD_SKILL_CAPACITY);
    delete data;

    SD1_CHECK(Group3WriteManyWorldRecords("RESOURCE\\WORLDS\\islands_x.idf", "name", WORLD_ISLAND_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadIslands(), WORLD_ISLAND_CAPACITY);
    SD1_CHECK_INT(data->m_islandCount, WORLD_ISLAND_CAPACITY);
    delete data;

    SetCurrentDirectoryA(originalPath);
}
