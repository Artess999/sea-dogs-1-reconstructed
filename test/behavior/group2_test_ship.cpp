#include "test_framework.h"
#include <windows.h>
#include <new.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "SHIP.h"
#include "idf_test_writer.h"
#include "message_cursor.h"

struct ShipAllocHeader
{
    dword m_magic;
    dword m_size;
};

static const dword SHIP_ALLOC_MAGIC = 0x13572468u;
static const dword SHIP_ALLOC_TRAILER = 0xA5A5A5A5u;
static bool g_shipAllocCanaryOk = true;

void *operator new(size_t size)
{
    ShipAllocHeader *header = (ShipAllocHeader *)malloc(sizeof(ShipAllocHeader) + size + sizeof(dword));
    if (!header)
        return 0;
    header->m_magic = SHIP_ALLOC_MAGIC;
    header->m_size = (dword)size;
    byte *data = (byte *)(header + 1);
    memset(data, 0xCC, size);
    *(dword *)(data + size) = SHIP_ALLOC_TRAILER;
    return data;
}

void *operator new[](size_t size)
{
    return operator new(size);
}

void operator delete(void *pointer)
{
    if (!pointer)
        return;
    ShipAllocHeader *header = ((ShipAllocHeader *)pointer) - 1;
    if (header->m_magic != SHIP_ALLOC_MAGIC)
    {
        g_shipAllocCanaryOk = false;
        return;
    }
    byte *data = (byte *)pointer;
    if (*(dword *)(data + header->m_size) != SHIP_ALLOC_TRAILER)
        g_shipAllocCanaryOk = false;
    header->m_magic = 0;
    free(header);
}

void operator delete[](void *pointer)
{
    operator delete(pointer);
}

class ShipTestService : public FakeService
{
public:
    virtual long LoadTextureResource(dword) { return 1; }
};

class ShipTestSound : public SOUND_API
{
};

class ShipTestApi : public FakeVapi
{
public:
    ShipTestApi()
    {
        service = 0;
        sound = 0;
    }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return service;
        if (interfaceType == 3)
            return sound;
        return 0;
    }
    virtual long Send_Message(long, long, long, char *, ...) { return 0; }
    virtual dword DeleteEntity(dword) { return 0; }
    ShipTestService *service;
    ShipTestSound *sound;
};

static void buildShipDamageMessage(char *buffer, dword sourceEntityId, dword hitKind, dword command)
{
    memset(buffer, 0, 128);
    dword *words = (dword *)buffer;
    words[0] = 0;
    words[1] = MSG_ENGINE_DAMAGE;
    words[2] = 0;
    words[3] = command;
    words[4] = 0;
    float hitPos[3] = {1.0f, 2.0f, 3.0f};
    memcpy(buffer + 20, hitPos, sizeof(hitPos));
    words[8] = 0;
    words[9] = 0;
    words[10] = 0;
    float direction[3] = {0.0f, 0.0f, 1.0f};
    memcpy(buffer + 44, direction, sizeof(direction));
    words[14] = hitKind;
    words[15] = sourceEntityId;
    float damageFactor = 1.0f;
    memcpy(buffer + 64, &damageFactor, sizeof(damageFactor));
}

SD1_TEST(ship_idf_bounds_and_cache)
{
    const char *path = "sd1_source\\BUILD\\behavior_group2\\group2_ship.idf";
    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "name";
    records[0].values[0] = "first";
    records[1].fieldCount = 1;
    records[1].names[0] = "name";
    records[1].values[0] = "second";
    SD1_CHECK_INT(Sd1WriteIdfFile(path, records, 2), 1);

    IDF idf;
    SD1_CHECK_INT(idf.Open(path), 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    idf.Close();
    SD1_CHECK_INT(idf.Open("Z:\\group2_missing_ship.idf"), 0);
    SD1_CHECK_INT((int)idf.m_hFile, 0);
    idf.Close();
    DeleteFileA(path);
}

SD1_TEST(ship_constructor_and_init_guard_state)
{
    void *storage = malloc(sizeof(SHIP));
    memset(storage, 0x7F, sizeof(SHIP));
    SHIP *ship = new (storage) SHIP;
    SD1_CHECK_INT(ship->m_soundHandle, -1);
    SD1_CHECK_INT(ship->m_sinkSoundHandle, -1);
    SD1_CHECK_INT(ship->m_watertrailHandle, -1);
    SD1_CHECK_INT(ship->m_damageHandle, -1);
    SD1_CHECK_INT(ship->m_smokeHandle, -1);
    SD1_CHECK_INT(ship->m_alphablenderHandle, -1);
    SD1_CHECK_INT(ship->m_entries == 0, 1);
    SD1_CHECK_INT(ship->m_waypoints == 0, 1);
    ship->~SHIP();
    free(storage);

    SHIP direct;
    SD1_CHECK_INT(direct.SHIP::Init(0), 0);
}

SD1_TEST(ship_damage_message_guards_missing_owner_and_entries)
{
    ShipTestApi api;
    ShipTestService service;
    ShipTestSound sound;
    api.service = &service;
    api.sound = &sound;

    char playerStorage[sizeof(PLAYER)];
    memset(playerStorage, 0, sizeof(playerStorage));
    PLAYER *player = (PLAYER *)playerStorage;
    player->m_ship.m_hullCur = 100;
    player->m_ship.m_hullMax = 100;
    player->m_ship.m_hullRatio = 1.0f;
    player->m_ship.m_crewCur = 20;
    player->m_ship.m_crewMax = 100;

    SHIP *ship = new SHIP;
    ship->m_api = &api;
    ship->m_soundService = &sound;
    ship->m_owner = player;
    ship->m_modelId = -50;
    ship->m_entryCount = 0;
    ship->m_entries = 0;
    char message[128];
    buildShipDamageMessage(message, 99, 99, 0);
    SD1_CHECK_INT(ship->SHIP::ProcessMessage((BYTE *)message), 0);
    SD1_CHECK_INT(player->m_ship.m_crewCur, 20);
    SD1_CHECK_INT(player->m_ship.m_hullCur, 100);

    ship->m_modelId = 0;
    buildShipDamageMessage(message, 99, 99, 0);
    SD1_CHECK_INT(ship->SHIP::ProcessMessage((BYTE *)message), 0);
    SD1_CHECK_INT(player->m_ship.m_crewCur, 20);
    SD1_CHECK_INT(player->m_ship.m_hullCur, 100);
    delete ship;
}

SD1_TEST(ship_load_def_closes_handle_and_clears_count)
{
    char originalDir[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDir), originalDir);
    const char *workDir = "sd1_source\\BUILD\\behavior_group2\\shipwork";
    CreateDirectoryA(workDir, 0);
    char resourceDir[MAX_PATH];
    sprintf(resourceDir, "%s\\RESOURCE", workDir);
    CreateDirectoryA(resourceDir, 0);
    char descDir[MAX_PATH];
    sprintf(descDir, "%s\\DESC", resourceDir);
    CreateDirectoryA(descDir, 0);
    SetCurrentDirectoryA(workDir);

    FILE *empty = fopen("RESOURCE\\DESC\\group2shipempty.def", "wb");
    if (empty)
        fclose(empty);
    FILE *truncated = fopen("RESOURCE\\DESC\\group2shiptrunc.def", "wb");
    if (truncated)
    {
        dword entryCount = 3;
        fwrite(&entryCount, sizeof(entryCount), 1, truncated);
        fclose(truncated);
    }

    ShipTestApi api;
    char playerStorage[sizeof(PLAYER)];
    memset(playerStorage, 0, sizeof(playerStorage));
    PLAYER *player = (PLAYER *)playerStorage;
    SHIP *ship = new SHIP;
    ship->m_api = &api;
    ship->m_owner = player;
    strcpy(player->m_ship.m_model, "group2shipempty");
    ship->m_entryCount = 5;
    SD1_CHECK_INT(ship->LoadDef(), 0);
    SD1_CHECK_INT(ship->m_entryCount, 0);
    SD1_CHECK(ship->m_entries == 0);

    strcpy(player->m_ship.m_model, "group2shiptrunc");
    ship->m_entryCount = 5;
    SD1_CHECK_INT(ship->LoadDef(), 0);
    SD1_CHECK_INT(ship->m_entryCount, 0);
    SD1_CHECK(ship->m_entries == 0);
    delete ship;

    DeleteFileA("RESOURCE\\DESC\\group2shipempty.def");
    DeleteFileA("RESOURCE\\DESC\\group2shiptrunc.def");
    SetCurrentDirectoryA(originalDir);
}

SD1_TEST(ship_fire_ranges_skip_uninitialized_tier)
{
    char originalDir[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDir), originalDir);
    const char *workDir = "sd1_source\\BUILD\\behavior_group2\\shipfire";
    CreateDirectoryA(workDir, 0);
    char resourceDir[MAX_PATH];
    sprintf(resourceDir, "%s\\resource", workDir);
    CreateDirectoryA(resourceDir, 0);
    char worldsDir[MAX_PATH];
    sprintf(worldsDir, "%s\\worlds", resourceDir);
    CreateDirectoryA(worldsDir, 0);
    SetCurrentDirectoryA(workDir);

    Sd1IdfRecord records[7];
    memset(records, 0, sizeof(records));
    for (int rangeRecord = 0; rangeRecord < 3; ++rangeRecord)
    {
        records[rangeRecord].fieldCount = 1;
        records[rangeRecord].names[0] = "firerange";
        records[rangeRecord].values[0] = rangeRecord == 0 ? "100" : (rangeRecord == 1 ? "200" : "300");
    }
    for (int modRecord = 3; modRecord < 7; ++modRecord)
    {
        records[modRecord].fieldCount = 1;
        records[modRecord].names[0] = "firerange_modificator";
        records[modRecord].values[0] = "1.0";
    }
    SD1_CHECK_INT(Sd1WriteIdfFile("resource\\worlds\\goods.idf", records, 7), 1);

    ShipTestApi api;
    SHIP *ship = new SHIP;
    ship->m_api = &api;
    ship->m_owner = 0;
    g_avoidRangeNeedsInit = 1;
    for (int initRange = 0; initRange < (int)(SHIP_FIRE_RANGE_TIER_COUNT); ++initRange)
    {
        for (int initModifier = 0; initModifier < (int)(SHIP_FIRE_RANGE_TIER_COUNT); ++initModifier)
            g_avoidRangeTable[initRange][initModifier] = 123.0f;
    }
    char message[64];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_ENGINE_SET_DATA;
    float speed = 1.0f;
    memcpy(&cursor->payload.word.firstWord, &speed, sizeof(speed));
    SD1_CHECK_INT(ship->SHIP::ProcessMessage((BYTE *)message), 1);
    SD1_CHECK_INT(g_avoidRangeNeedsInit, 0);
    for (int checkRange = 0; checkRange < 3; ++checkRange)
    {
        for (int checkModifier = 0; checkModifier < (int)(SHIP_FIRE_RANGE_TIER_COUNT); ++checkModifier)
        {
            float value = g_avoidRangeTable[checkRange][checkModifier];
            SD1_CHECK(value == value && value > 0.0f);
        }
    }
    for (int checkRow3 = 0; checkRow3 < (int)(SHIP_FIRE_RANGE_TIER_COUNT); ++checkRow3)
        SD1_CHECK_NEAR(g_avoidRangeTable[3][checkRow3], 0.0f, 0.0001f);
    delete ship;
    DeleteFileA("resource\\worlds\\goods.idf");
    SetCurrentDirectoryA(originalDir);
}

SD1_TEST(ship_update_sails_closes_idf_and_guards_missing_owner)
{
    char originalDir[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDir), originalDir);
    const char *workDir = "sd1_source\\BUILD\\behavior_group2\\shipsails";
    CreateDirectoryA(workDir, 0);
    char resourceDir[MAX_PATH];
    sprintf(resourceDir, "%s\\resource", workDir);
    CreateDirectoryA(resourceDir, 0);
    char worldsDir[MAX_PATH];
    sprintf(worldsDir, "%s\\worlds", resourceDir);
    CreateDirectoryA(worldsDir, 0);
    SetCurrentDirectoryA(workDir);

    Sd1IdfRecord record;
    memset(&record, 0, sizeof(record));
    record.fieldCount = 1;
    record.names[0] = "flag";
    record.values[0] = "flag.tf";
    SD1_CHECK_INT(Sd1WriteIdfFile("resource\\worlds\\nations.idf", &record, 1), 1);

    ShipTestApi api;
    ShipTestService service;
    api.service = &service;
    char playerStorage[sizeof(PLAYER)];
    memset(playerStorage, 0, sizeof(playerStorage));
    PLAYER *player = (PLAYER *)playerStorage;
    SHIP *ship = new SHIP;
    ship->m_api = &api;
    ship->m_renderService = &service;
    ship->m_owner = 0;
    ship->m_entryCount = 0;
    ship->m_entries = 0;
    ship->UpdateSails();
    SD1_CHECK_INT((int)ship->m_idf.m_hFile, 0);

    SHIP_ENTRY entry;
    memset(&entry, 0, sizeof(entry));
    entry.m_entityId = 55;
    entry.m_type = SHIP_DEF_TYPE_SAIL;
    entry.m_subtype = SHIP_SAIL_SUBTYPE_LOWER_SAIL;
    ship->m_owner = player;
    ship->m_entryCount = 1;
    ship->m_entries = &entry;
    ship->UpdateSails();
    SD1_CHECK_INT((int)ship->m_idf.m_hFile, 0);
    ship->m_entries = 0;
    ship->m_entryCount = 0;
    delete ship;

    DeleteFileA("resource\\worlds\\nations.idf");
    SetCurrentDirectoryA(originalDir);
}

SD1_TEST(ship_waypoints_copy_only_whole_vectors)
{
    ShipTestApi api;
    SHIP *ship = new SHIP;
    ship->m_api = &api;
    ship->m_waypointCount = 0;
    ship->m_waypoints = 0;
    char message[128];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_NAVIGATOR_SET_PATH;
    dword byteSize = 13;
    memcpy(&cursor->payload.word.firstWord, &byteSize, sizeof(byteSize));
    float *payload = (float *)(message + 20);
    payload[0] = 1.0f;
    payload[1] = 2.0f;
    payload[2] = 3.0f;
    payload[3] = 4.0f;
    g_shipAllocCanaryOk = true;
    SD1_CHECK_INT(ship->SHIP::ProcessMessage((BYTE *)message), 1);
    SD1_CHECK_INT(ship->m_waypointCount, 1);
    SD1_CHECK(ship->m_waypoints != 0);
    if (ship->m_waypoints)
    {
        SD1_CHECK_NEAR(ship->m_waypoints[0].x, 1.0f, 0.0001f);
        SD1_CHECK_NEAR(ship->m_waypoints[0].y, 0.0f, 0.0001f);
        SD1_CHECK_NEAR(ship->m_waypoints[0].z, 3.0f, 0.0001f);
    }
    delete ship;
    SD1_CHECK(g_shipAllocCanaryOk);
}
