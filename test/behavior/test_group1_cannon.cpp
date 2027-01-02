#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <new.h>
#include "fake_api.h"
#include "message_cursor.h"
#include "game_codes.h"
#include "idf_test_writer.h"
#include "group1_test_helpers.h"
#include "CANNON/CANNON.h"

class CannonService : public FakeService
{
public:
    CannonService()
        : m_lightReturn(0), m_nextLight(1), m_traceFraction(999.0f), m_traceCount(0), m_traceId(99)
    {
        memset(&m_node, 0, sizeof(m_node));
    }

    RENDER_NODE m_node;
    RENDER_NODE *m_lightReturn;
    long m_nextLight;
    float m_traceFraction;
    int m_traceCount;
    dword m_traceId;

    virtual long AddLight() { return m_nextLight++; }
    virtual long GetLight(dword) { return (long)m_lightReturn; }
    virtual void RemoveLight(dword) {}

    virtual float TraceModel(dword, dword, dword objectIdOut, dword, dword, dword normalOut, dword, dword)
    {
        ++m_traceCount;
        if (objectIdOut)
            *(dword *)objectIdOut = m_traceId;
        if (normalOut)
        {
            float *normal = (float *)normalOut;
            normal[0] = 0.0f;
            normal[1] = 1.0f;
            normal[2] = 0.0f;
        }
        return m_traceFraction;
    }
};

class CannonVapi : public FakeVapi
{
public:
    CannonVapi() : m_service(0), m_entities(0), m_entityCount(0), m_commandCount(0), m_commandMessage(0),
                   m_commandSource(0) {}

    CannonService *m_service;
    GAME_ENTITY **m_entities;
    int m_entityCount;
    int m_commandCount;
    long m_commandMessage;
    long m_commandSource;

    virtual void *GetService(long, long type)
    {
        return type == 2 ? m_service : 0;
    }

    virtual long GetLayerId() { return 0; }

    virtual dword GetEntity(dword handle)
    {
        for (int i = 0; i < m_entityCount; ++i)
        {
            if (m_entities[i] && m_entities[i]->m_id == handle)
                return (dword)m_entities[i];
        }
        return 0;
    }

    virtual long FindEntityByName(const char *, const char *) { return -1; }
    virtual long FindResourceHandle(const char *, const char *) { return -1; }
    virtual long __cdecl Send_Message(long, long, long, char *, ...) { return 0; }
    virtual void *__cdecl Send_Event_For_Reply(long, long, long, char *, ...) { return 0; }
    virtual dword __cdecl Send_Command(long message, long destination, long source, char *, ...)
    {
        ++m_commandCount;
        m_commandMessage = message;
        m_commandSource = source;
        return 1;
    }
};

SD1_TEST(cannon_accept_state_changes_without_owner_deletes_entity)
{
    CANNON *cannon = new CANNON;
    CannonVapi api;
    CannonService service;
    api.m_service = &service;
    cannon->m_api = &api;
    cannon->m_owner = 0;
    cannon->m_id = 42;
    SD1_CHECK_INT(cannon->AcceptStateChanges(), 1);
    SD1_CHECK_INT(api.m_commandCount, 1);
    SD1_CHECK_INT(api.m_commandMessage, MSG_ENGINE_DELETE_ENTITY);
    SD1_CHECK_INT(api.m_commandSource, 42);
    delete cannon;
}

SD1_TEST(cannon_process_message_engine_event_does_not_read_past_payload)
{
    CANNON *cannon = new CANNON;
    CannonVapi api;
    CannonService service;
    api.m_service = &service;
    cannon->m_api = &api;
    cannon->m_id = 100;
    cannon->m_targetCount = 0;

    DWORD pageSize = 4096;
    unsigned char *region = (unsigned char *)VirtualAlloc(0, pageSize * 2, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    SD1_CHECK(region != 0);
    DWORD oldProtect = 0;
    VirtualProtect(region + pageSize, pageSize, PAGE_NOACCESS, &oldProtect);
    unsigned char *messageBytes = region + pageSize - 24;
    memset(messageBytes, 0, 24);
    MESSAGE_HEAD head;
    head.id = 0;
    head.type = MSG_ENGINE_EVENT;
    head.source = 0;
    head.command = ENGINE_EVENT_ENTITY_CREATED;
    memcpy(messageBytes, &head, sizeof(head));
    dword payload[2] = {0, 5};
    memcpy(messageBytes + sizeof(MESSAGE_HEAD), payload, sizeof(payload));
    SD1_CHECK_INT(cannon->ProcessMessage((LPBYTE)messageBytes), 1);
    VirtualFree(region, 0, MEM_RELEASE);
    delete cannon;
}

SD1_TEST(cannon_set_ammo_missing_record_and_field_does_not_crash)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("cannon_ammo", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);

    CANNON *cannon = new CANNON;
    CannonVapi api;
    cannon->m_api = &api;
    cannon->m_owner = 0;
    cannon->m_fireRangeMod = 3.5f;

    struct
    {
        MESSAGE_HEAD head;
        dword word;
        char name[32];
    } message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_CANNON_SET_AMMO;
    strcpy(message.name, "Knippels");
    SD1_CHECK_INT(cannon->ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_NEAR(cannon->m_fireRangeMod, 3.5f, 0.0001f);

    Group1EnsureDir("resource\\worlds");
    Sd1IdfRecord records[1];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "name";
    records[0].values[0] = "Knippels";
    SD1_CHECK(Sd1WriteIdfFile("resource\\worlds\\goods.idf", records, 1));
    SD1_CHECK_INT(cannon->ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_NEAR(cannon->m_fireRangeMod, 1.0f, 0.0001f);
    delete cannon;
}

SD1_TEST(cannon_get_first_cannon_index_and_range_checks)
{
    CANNON *cannon = new CANNON;
    cannon->m_cannonCount = 0;
    SD1_CHECK_INT(cannon->GetFirstCannonIdxFromBort(1), -1);
    SD1_CHECK_NEAR((float)cannon->GetMaximumDistance(), 0.0f, 0.0001f);
    cannon->m_cannonCount = 2;
    cannon->m_guns[0].m_bort = 1;
    cannon->m_guns[1].m_bort = 1;
    SD1_CHECK_INT(cannon->GetFirstCannonIdxFromBort(1), 0);
    SD1_CHECK_INT(cannon->GetFirstCannonIdxFromBort(2), -1);
    delete cannon;
}

SD1_TEST(cannon_calculate_angle_tolerates_missing_ship_entity)
{
    CANNON *cannon = new CANNON;
    CannonVapi api;
    PLAYER *player = (PLAYER *)calloc(1, sizeof(PLAYER));
    player->m_profile.m_nodeHandle = 77;
    cannon->m_api = &api;
    cannon->m_ship = player;
    SD1_CHECK_NEAR(cannon->CalculateAngle(1, 1.0f), -1.0f, 0.0001f);
    SD1_CHECK_NEAR(cannon->CalculateAngleForCannon(1, 1.0f), -1.0f, 0.0001f);
    cannon->m_ship = 0;
    delete cannon;
    free(player);
}

SD1_TEST(cannon_add_light_selects_slot_with_smallest_timer)
{
    CANNON *cannon = new CANNON;
    CannonService service;
    service.m_lightReturn = &service.m_node;
    int timers[4] = {100, 40, 80, 60};
    for (int i = 0; i < CANNON_LIGHT_COUNT; ++i)
    {
        cannon->m_lights[i].m_service = &service;
        cannon->m_lights[i].m_timer = timers[i];
        cannon->m_lights[i].m_posX = (float)i * 10.0f;
        cannon->m_lights[i].m_posY = 0.0f;
        cannon->m_lights[i].m_posZ = 0.0f;
        cannon->m_lights[i].m_angle = 0.0f;
    }
    cannon->m_flagship = 0;
    cannon->AddLight(100.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    SD1_CHECK_INT(cannon->m_lights[0].m_timer, 100);
    SD1_CHECK_INT(cannon->m_lights[1].m_timer, 500);
    delete cannon;
}

SD1_TEST(cannon_fire_trace_null_entity_does_not_crash)
{
    CANNON *cannon = new CANNON;
    CannonVapi api;
    CannonService service;
    api.m_service = &service;
    service.m_traceFraction = 0.5f;
    service.m_traceId = 99;

    GAME_ENTITY cameraEntity;
    GAME_ENTITY sourceEntity;
    GAME_ENTITY targetEntity;
    memset(&cameraEntity, 0, sizeof(cameraEntity));
    memset(&sourceEntity, 0, sizeof(sourceEntity));
    memset(&targetEntity, 0, sizeof(targetEntity));
    cameraEntity.m_id = 1;
    sourceEntity.m_id = 2;
    sourceEntity.m_pos.x = 0.0f;
    sourceEntity.m_pos.y = 0.0f;
    sourceEntity.m_pos.z = 0.0f;
    sourceEntity.m_dir.x = 0.0f;
    sourceEntity.m_dir.y = 0.0f;
    sourceEntity.m_dir.z = 0.0f;
    targetEntity.m_id = 3;
    targetEntity.m_pos.x = 10.0f;
    targetEntity.m_pos.y = 0.0f;
    targetEntity.m_pos.z = 0.0f;
    targetEntity.m_boundsB.y = 1.0f;

    PLAYER *shipPlayer = (PLAYER *)calloc(1, sizeof(PLAYER));
    PLAYER *targetPlayer = (PLAYER *)calloc(1, sizeof(PLAYER));
    static char goodsTable[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
    static char itemTable[PLAYER_ITEM_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
    memset(goodsTable, 0, sizeof(goodsTable));
    strcpy(goodsTable[0], "Cannonballs");
    shipPlayer->m_goodsNames = goodsTable;
    shipPlayer->m_itemNames = itemTable;
    shipPlayer->m_profile.m_isPlayer = PLAYER_KIND_HUMAN;
    shipPlayer->m_profile.m_nation = 1;
    shipPlayer->m_profile.m_nodeHandle = 2;
    shipPlayer->m_ship.m_shipClass = 1;
    strcpy(shipPlayer->m_ship.m_ammoName, "Cannonballs");
    shipPlayer->m_ship.m_goods[0] = 1;
    targetPlayer->m_profile.m_nation = 2;
    targetPlayer->m_ship.m_shipClass = 1;
    targetPlayer->m_state = 2;
    targetEntity.m_owner = targetPlayer;

    GAME_ENTITY *entities[3] = {&cameraEntity, &sourceEntity, &targetEntity};
    api.m_entities = entities;
    api.m_entityCount = 3;
    cannon->m_api = &api;
    cannon->m_renderService = &service;
    cannon->m_ship = shipPlayer;
    cannon->m_owner = shipPlayer;
    cannon->m_flagship = shipPlayer;
    cannon->m_cameraId = 1;
    cannon->m_planeId = -1;
    cannon->m_manualAim = 0;
    cannon->m_fireRangeMod = 1.0f;
    cannon->m_targetCount = 1;
    cannon->m_targets[0].id = 3;
    cannon->m_cannonCount = 1;
    cannon->m_guns[0].m_bort = 3;
    cannon->m_guns[0].m_localPosition = CVECTOR(0.0f, 1.0f, 0.0f);
    for (int i = 0; i < CANNON_BORT_COUNT; ++i)
    {
        cannon->m_borts[i].m_fireRange = 1000.0f;
        cannon->m_borts[i].m_reloadTimer = 0;
        cannon->m_borts[i].m_targetDistance = 100000.0f;
    }
    cannon->Fire();
    SD1_CHECK_INT(service.m_traceCount, 1);
    delete cannon;
    free(targetPlayer);
    free(shipPlayer);
}

SD1_TEST(cannon_fire_manual_aim_tolerates_target_without_owner)
{
    CANNON *cannon = new CANNON;
    CannonVapi api;
    CannonService service;
    api.m_service = &service;

    GAME_ENTITY cameraEntity;
    GAME_ENTITY sourceEntity;
    GAME_ENTITY targetEntity;
    memset(&cameraEntity, 0, sizeof(cameraEntity));
    memset(&sourceEntity, 0, sizeof(sourceEntity));
    memset(&targetEntity, 0, sizeof(targetEntity));
    cameraEntity.m_id = 1;
    cameraEntity.m_angles.y = 1.5f;
    sourceEntity.m_id = 2;
    sourceEntity.m_pos.x = 0.0f;
    sourceEntity.m_pos.y = 0.0f;
    sourceEntity.m_pos.z = 0.0f;
    targetEntity.m_id = 3;
    targetEntity.m_owner = 0;
    targetEntity.m_pos.x = 10.0f;

    PLAYER *shipPlayer = (PLAYER *)calloc(1, sizeof(PLAYER));
    static char goodsTable[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
    static char itemTable[PLAYER_ITEM_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
    memset(goodsTable, 0, sizeof(goodsTable));
    strcpy(goodsTable[0], "Cannonballs");
    shipPlayer->m_goodsNames = goodsTable;
    shipPlayer->m_itemNames = itemTable;
    shipPlayer->m_profile.m_isPlayer = PLAYER_KIND_HUMAN;
    shipPlayer->m_profile.m_nation = 1;
    shipPlayer->m_profile.m_nodeHandle = 2;
    shipPlayer->m_ship.m_shipClass = 1;
    strcpy(shipPlayer->m_ship.m_ammoName, "Cannonballs");
    shipPlayer->m_ship.m_goods[0] = 1;

    GAME_ENTITY *entities[3] = {&cameraEntity, &sourceEntity, &targetEntity};
    api.m_entities = entities;
    api.m_entityCount = 3;
    cannon->m_api = &api;
    cannon->m_renderService = &service;
    cannon->m_ship = shipPlayer;
    cannon->m_owner = shipPlayer;
    cannon->m_flagship = shipPlayer;
    cannon->m_cameraId = 1;
    cannon->m_planeId = -1;
    cannon->m_manualAim = 1;
    cannon->m_aimTargetId = 3;
    cannon->m_fireRangeMod = 1.0f;
    cannon->m_angles.y = 0.0f;
    for (int i = 0; i < CANNON_BORT_COUNT; ++i)
    {
        cannon->m_borts[i].m_fireRange = 1000.0f;
        cannon->m_borts[i].m_reloadTimer = 0;
        cannon->m_borts[i].m_targetDistance = 100000.0f;
    }
    cannon->Fire();
    delete cannon;
    free(shipPlayer);
}

SD1_TEST(cannon_load_weapon_types_bounds_records_and_fields)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("cannon_weapon_types", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("resource\\worlds");

    Sd1IdfRecord records[36];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 4;
    records[0].names[0] = "name";
    records[0].values[0] = "Demi-culverin";
    records[0].names[1] = "reloadtime";
    records[0].values[1] = "1.5";
    records[0].names[2] = "firerange";
    records[0].values[2] = "12.5";
    records[0].names[3] = "damage";
    records[0].values[3] = "7";
    SD1_CHECK(Sd1WriteIdfFile("resource\\worlds\\cannons.idf", records, 36));

    CANNON *cannon = new CANNON;
    memset(cannon->m_weaponTypes, 0, sizeof(cannon->m_weaponTypes));
    memset(cannon->m_borts, 0xAA, sizeof(cannon->m_borts));
    cannon->LoadWeaponTypes();
    SD1_CHECK_NEAR(cannon->m_weaponTypes[0].reloadTime, 1500.0f, 0.01f);
    SD1_CHECK_NEAR(cannon->m_weaponTypes[0].fireRange, 12.5f, 0.01f);
    SD1_CHECK_NEAR(cannon->m_weaponTypes[0].damage, 7.0f, 0.01f);
    SD1_CHECK_NEAR(cannon->m_weaponTypes[1].reloadTime, 0.0f, 0.01f);
    SD1_CHECK_INT(cannon->m_borts[0].m_reloadTime, 0xAAAAAAAA);
    delete cannon;
}

SD1_TEST(cannon_idf_open_load_cache_and_failure_cleanup)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("cannon_idf", tempDir, sizeof(tempDir));
    char path[MAX_PATH];
    sprintf(path, "%s\\cannon.idf", tempDir);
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
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    idf.Close();
    SD1_CHECK_INT((int)idf.m_hFile, 0);

    IDF failed;
    SD1_CHECK_INT(failed.Open("does_not_exist.idf"), 0);
    SD1_CHECK_INT((int)failed.m_hFile, 0);
    failed.Close();
}

SD1_TEST(cannon_destructor_safe_after_failed_init)
{
    void *memory = malloc(sizeof(CANNON));
    memset(memory, 0x55, sizeof(CANNON));
    CANNON *cannon = new (memory) CANNON;
    CannonVapi api;
    SD1_CHECK_INT(cannon->Init(&api), 0);
    cannon->~CANNON();
    free(memory);
}
