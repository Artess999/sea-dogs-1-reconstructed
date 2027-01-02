#include "test_framework.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "PLANE.h"
#include "message_cursor.h"

class Group6PlaneSound : public SOUND_API
{
public:
    virtual ~Group6PlaneSound() {}
    virtual long PlaySoundByName(const char *, dword, dword) { return 0; }
    virtual long SetSoundParam(dword, dword, dword) { return 0; }
    virtual void ControlSound(dword, void *) {}
    virtual void PlayMusic(char *, dword) {}
    virtual void SetSoundParams(CVECTOR, CVECTOR) {}
    virtual void ControlMusic(dword) {}
    virtual float GetMusicProgress(dword) { return 0.0f; }
    virtual void ReleaseSound(dword) {}
    virtual void SetMasterVolume(float) {}
    virtual dword IsMusicEnabled() { return 0; }
    virtual dword IsSoundEnabled() { return 0; }
    virtual dword IsSoundPlayingById(dword) { return 0; }
    virtual dword IsSoundPlaying(char *) { return 0; }
};

class Group6PlaneVapi : public FakeVapi
{
public:
    Group6PlaneVapi()
    {
        m_entityA = 0;
        m_entityB = 0;
        m_lastSendMessage = 0;
        m_lastArg1 = 0;
        m_lastArg2 = 0;
        m_sendCount = 0;
    }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return &m_service;
        if (interfaceType == 3)
            return &m_sound;
        return 0;
    }
    virtual long GetEntityCount() { return 0; }
    virtual void *GetEntityByIndex(dword) { return 0; }
    virtual dword GetEntity(dword handle)
    {
        if (handle == 1)
            return (dword)m_entityA;
        if (handle == 2)
            return (dword)m_entityB;
        return 0;
    }
    virtual long __cdecl Send_Message(long message, long, long, char *fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        m_lastSendMessage = message;
        if (fmt && fmt[0] == 'l' && fmt[1] == 'l')
        {
            m_lastArg1 = va_arg(args, long);
            m_lastArg2 = va_arg(args, long);
        }
        va_end(args);
        ++m_sendCount;
        return 1;
    }

    FakeService m_service;
    Group6PlaneSound m_sound;
    PLANE_ENTITY *m_entityA;
    PLANE_ENTITY *m_entityB;
    long m_lastSendMessage;
    long m_lastArg1;
    long m_lastArg2;
    int m_sendCount;
};

static dword planeNameHash(const char *name)
{
    dword hash = 0;
    int i = 0;
    while (name[i])
    {
        hash += (signed char)name[i];
        hash += hash << i;
        ++i;
    }
    return hash;
}

static void writeCannonsIdf(const char *path)
{
    FILE *stream = fopen(path, "wb");
    if (!stream)
        return;
    dword header0 = 0;
    int recordCount = 1;
    dword header2 = 0;
    fwrite(&header0, sizeof(header0), 1, stream);
    fwrite(&recordCount, sizeof(recordCount), 1, stream);
    fwrite(&header2, sizeof(header2), 1, stream);
    dword fieldCount = 4;
    fwrite(&fieldCount, sizeof(fieldCount), 1, stream);
    IDF_FIELD fields[4];
    memset(fields, 0, sizeof(fields));
    fields[0].id = planeNameHash("Demi-culverins");
    strcpy(fields[0].name, "name");
    strcpy(fields[0].value, "Demi-culverins");
    strcpy(fields[1].name, "reloadtime");
    strcpy(fields[1].value, "45");
    strcpy(fields[2].name, "firerange");
    strcpy(fields[2].value, "100");
    strcpy(fields[3].name, "damage");
    strcpy(fields[3].value, "10");
    fwrite(fields, sizeof(IDF_FIELD), 4, stream);
    fclose(stream);
}

static void writeGoodsIdf(const char *path)
{
    FILE *stream = fopen(path, "wb");
    if (!stream)
        return;
    dword header0 = 0;
    int recordCount = 0;
    dword header2 = 0;
    fwrite(&header0, sizeof(header0), 1, stream);
    fwrite(&recordCount, sizeof(recordCount), 1, stream);
    fwrite(&header2, sizeof(header2), 1, stream);
    fclose(stream);
}

SD1_TEST(plane_init_parses_reloadtime_and_initializes_defaults)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group6_plane_dir";
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(testDirectory, 0);
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));
    CreateDirectoryA("resource", 0);
    CreateDirectoryA("resource\\worlds", 0);
    writeCannonsIdf("resource\\worlds\\Cannons.idf");
    writeGoodsIdf("resource\\worlds\\goods.idf");

    Group6PlaneVapi api;
    PLANE *plane = new PLANE;
    memset(plane->m_cannons, 0xAA, sizeof(plane->m_cannons));
    memset(plane->m_ammo, 0xAA, sizeof(plane->m_ammo));
    SD1_CHECK_INT(plane->Init(&api), 1);
    SD1_CHECK_INT(plane->m_cannons[0].m_id, 0);
    SD1_CHECK_INT(plane->m_cannons[0].m_reloadTime, 45);
    SD1_CHECK_INT((int)plane->m_cannons[0].m_fireRange, 100);
    SD1_CHECK_INT(plane->m_cannons[0].m_damage, 10);
    SD1_CHECK_STR(plane->m_cannons[0].m_name, "Demi-culverins");
    SD1_CHECK_INT(plane->m_cannons[1].m_id, -1);
    SD1_CHECK_INT(plane->m_ammo[0].m_id, -1);
    SD1_CHECK_STR(plane->m_ammo[0].m_name, "Cannonballs");
    SD1_CHECK_INT(plane->m_ammo[0].m_rangeMod == 0.0f, 1);
    SD1_CHECK_INT(plane->m_command.m_state, PLANE_COMMAND_STATE_NONE);
    delete plane;

    DeleteFileA("resource\\worlds\\Cannons.idf");
    DeleteFileA("resource\\worlds\\goods.idf");
    SetCurrentDirectoryA(originalDirectory);
}

SD1_TEST(plane_init_initializes_cannons_and_ammo_when_idf_files_missing)
{
    Group6PlaneVapi api;
    PLANE *plane = new PLANE;
    memset(plane->m_cannons, 0xAA, sizeof(plane->m_cannons));
    memset(plane->m_ammo, 0xAA, sizeof(plane->m_ammo));
    plane->m_command.m_state = 12345;
    SD1_CHECK_INT(plane->Init(&api), 1);
    SD1_CHECK_INT(plane->m_cannons[0].m_id, -1);
    SD1_CHECK_INT(plane->m_cannons[0].m_reloadTime, 0);
    SD1_CHECK_INT(plane->m_cannons[0].m_damage, 0);
    SD1_CHECK_STR(plane->m_cannons[0].m_name, "Demi-culverins");
    SD1_CHECK_INT(plane->m_ammo[0].m_id, -1);
    SD1_CHECK_STR(plane->m_ammo[0].m_name, "Cannonballs");
    SD1_CHECK_INT(plane->m_command.m_state, PLANE_COMMAND_STATE_NONE);
    delete plane;
}

SD1_TEST(plane_choose_ship_order_rejects_index_equal_to_count)
{
    Group6PlaneVapi api;
    PLANE *plane = new PLANE;
    SD1_CHECK_INT(plane->Init(&api), 1);
    plane->m_count = 1;
    plane->m_records[0].m_id = 1;
    plane->m_records[1].m_order = 123;
    plane->m_records[1].m_orderArg = 456;
    plane->ChooseShipOrder(1);
    SD1_CHECK_INT(plane->m_records[1].m_order, 123);
    SD1_CHECK_INT(plane->m_records[1].m_orderArg, 456);
    delete plane;
}

SD1_TEST(plane_is_hostile_handles_null_current_ship)
{
    Group6PlaneVapi api;
    PLANE *plane = new PLANE;
    SD1_CHECK_INT(plane->Init(&api), 1);
    PLANE_ENTITY *entityA = (PLANE_ENTITY *)calloc(1, sizeof(PLANE_ENTITY));
    PLANE_ENTITY *entityB = (PLANE_ENTITY *)calloc(1, sizeof(PLANE_ENTITY));
    PLAYER *shipA = (PLAYER *)calloc(1, sizeof(PLAYER));
    PLAYER *shipB = (PLAYER *)calloc(1, sizeof(PLAYER));
    entityA->m_owner = shipA;
    entityB->m_owner = shipB;
    shipA->m_profile.m_nation = 1;
    shipB->m_profile.m_nation = 2;
    shipB->m_state |= 2;
    api.m_entityA = entityA;
    api.m_entityB = entityB;
    plane->m_currentShip = 0;
    plane->m_sideFlags = 0;
    SD1_CHECK_INT(plane->IsHostile(1, 2), 1);
    free(entityA);
    free(entityB);
    free(shipA);
    free(shipB);
    delete plane;
}

SD1_TEST(plane_update_ship_effects_regroups_to_current_ship)
{
    Group6PlaneVapi api;
    PLANE *plane = new PLANE;
    SD1_CHECK_INT(plane->Init(&api), 1);
    PLANE_ENTITY *entity = (PLANE_ENTITY *)calloc(1, sizeof(PLANE_ENTITY));
    entity->m_state.m_flags = 2;
    entity->m_state.m_navTarget.x = 1.0f;
    api.m_entityA = entity;
    plane->m_currentId = 777;
    plane->m_count = 1;
    memset(&plane->m_records[0], 0, sizeof(PLANE_RECORD));
    plane->m_records[0].m_id = 1;
    plane->m_records[0].m_ship = 0;
    plane->m_records[0].m_order = -1;
    plane->m_records[0].m_orderArg = -1;
    plane->UpdateShipEffects();
    SD1_CHECK_INT(plane->m_records[0].m_order, SHIP_ORDER_REGROUP);
    SD1_CHECK_INT(plane->m_records[0].m_orderArg, 777);
    SD1_CHECK_INT(api.m_lastSendMessage, MSG_PLANE_SHIP_ORDER);
    SD1_CHECK_INT(api.m_lastArg1, SHIP_ORDER_REGROUP);
    SD1_CHECK_INT(api.m_lastArg2, 777);
    free(entity);
    delete plane;
}
