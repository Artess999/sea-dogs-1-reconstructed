#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "camera.h"
#include "ABORDAGE_LOADER.h"
#include "idf_test_writer.h"
#include "message_cursor.h"

class AbordageTestService : public FakeService
{
public:
    virtual long LoadTextureResource(dword) { return 1; }
};

class AbordageTestApi2D : public API2D
{
public:
    AbordageTestApi2D()
    {
        nextHandle = 10;
        createCount = 0;
        releaseCount = 0;
    }
    virtual dword CreateSprite(RECT *)
    {
        ++createCount;
        return (dword)(nextHandle++);
    }
    virtual dword ReleaseSprite(dword)
    {
        ++releaseCount;
        return 1;
    }
    int nextHandle;
    int createCount;
    int releaseCount;
};

class AbordageTestApi : public FakeVapi
{
public:
    AbordageTestApi()
    {
        service = 0;
        nodeApi = 0;
        sound = 0;
        coreInterface = 0;
        camera = 0;
        entity1 = 0;
        entity2 = 0;
        entity1Id = 0;
        entity2Id = 1;
    }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return service;
        if (interfaceType == 1)
            return nodeApi;
        if (interfaceType == 3)
            return sound;
        return 0;
    }
    virtual void *GetCoreInterface(long) { return coreInterface; }
    virtual dword GetEntity(dword handle)
    {
        if (handle == entity1Id && entity1)
            return (dword)entity1;
        if (handle == entity2Id && entity2)
            return (dword)entity2;
        return 0;
    }
    virtual long FindEntityByName(const char *, const char *) { return -1; }
    virtual long Send_Message(long, long, long, char *, ...) { return 0; }
    virtual dword Send_Command(long, long, long, char *, ...) { return 0; }
    virtual void SetupCursor(long, void *) {}
    virtual long GetCameraSlotByIndex(long) { return 0; }
    virtual void *GetCamera(dword) { return camera; }
    virtual long UpdateCamera(long, const void *) { return 0; }
    virtual long ChangeMode(const void *, long) { return 0; }
    virtual void GetScreenSize(void *size)
    {
        long *values = (long *)size;
        values[0] = 800;
        values[1] = 600;
    }

    AbordageTestService *service;
    AbordageTestApi2D *nodeApi;
    SOUND_API *sound;
    void *coreInterface;
    ENGINE_CAMERA_RECORD *camera;
    GAME_ENTITY *entity1;
    GAME_ENTITY *entity2;
    dword entity1Id;
    dword entity2Id;
};

class AbordageTestDummyCore : public FakeVapi
{
};

static void ensureWorldDirs(const char *workDir)
{
    CreateDirectoryA(workDir, 0);
    char resourceDir[MAX_PATH];
    sprintf(resourceDir, "%s\\RESOURCE", workDir);
    CreateDirectoryA(resourceDir, 0);
    char worldsDir[MAX_PATH];
    sprintf(worldsDir, "%s\\WORLDS", resourceDir);
    CreateDirectoryA(worldsDir, 0);
}

SD1_TEST(abordage_loader_idf_bounds_and_cache)
{
    const char *path = "sd1_source\\BUILD\\behavior_group2\\group2_abordage.idf";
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
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    SD1_CHECK(idf.FindField(-1, "name") == 0);
    idf.Close();

    SD1_CHECK_INT(idf.Open("Z:\\group2_missing_abordage.idf"), 0);
    SD1_CHECK_INT((int)idf.m_hFile, 0);
    idf.Close();
    DeleteFileA(path);
}

SD1_TEST(abordage_loader_init_rejects_missing_services)
{
    AbordageTestApi api;
    AbordageTestService service;
    AbordageTestApi2D nodeApi;
    AbordageTestDummyCore core;
    api.coreInterface = &core;
    api.service = 0;
    api.nodeApi = &nodeApi;
    ABORDAGE_LOADER *loader = new ABORDAGE_LOADER;
    SD1_CHECK_INT(loader->Init(&api), 0);
    api.service = &service;
    api.nodeApi = 0;
    SD1_CHECK_INT(loader->Init(&api), 0);
    delete loader;
}

SD1_TEST(abordage_loader_node_list_is_bounded)
{
    AbordageTestApi2D nodeApi;
    InitNodes(&nodeApi);
    for (int index = 0; index < 1024; ++index)
    {
        long handle = AllocateNode(0);
        SD1_CHECK(handle >= 0);
    }
    long overflow = AllocateNode(0);
    SD1_CHECK_INT(overflow, -1);
    SD1_CHECK_INT(nodeApi.releaseCount, 1);
    ReleaseNodes();
    SD1_CHECK_INT(nodeApi.releaseCount, 1025);
    InitNodes(0);
    SD1_CHECK_INT(AllocateNode(0), -1);
    ReleaseNodes();
}

SD1_TEST(abordage_loader_world_loads_are_capacity_bounded)
{
    char originalDir[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDir), originalDir);
    const char *workDir = "sd1_source\\BUILD\\behavior_group2\\abordagework";
    ensureWorldDirs(workDir);
    SetCurrentDirectoryA(workDir);

    Sd1IdfRecord ships[70];
    memset(ships, 0, sizeof(ships));
    for (int index = 0; index < 70; ++index)
    {
        ships[index].fieldCount = 1;
        ships[index].names[0] = "class";
        ships[index].values[0] = "1";
    }
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\ships.idf", ships, 70), 1);

    Sd1IdfRecord officers[16];
    memset(officers, 0, sizeof(officers));
    for (int officerIndex = 0; officerIndex < 16; ++officerIndex)
    {
        officers[officerIndex].fieldCount = 1;
        officers[officerIndex].names[0] = "name";
        officers[officerIndex].values[0] = "officer";
    }
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\officer.idf", officers, 16), 1);

    WORLD_DATA world;
    SD1_CHECK_INT(world.LoadShips(), WORLD_SHIP_CAPACITY);
    SD1_CHECK_INT(world.m_shipCount, WORLD_SHIP_CAPACITY);
    SD1_CHECK_INT(world.LoadOfficers(), WORLD_OFFICER_CAPACITY);
    SD1_CHECK_INT(world.m_officerCount, WORLD_OFFICER_CAPACITY);

    DeleteFileA("RESOURCE\\WORLDS\\ships.idf");
    DeleteFileA("RESOURCE\\WORLDS\\officer.idf");
    SetCurrentDirectoryA(originalDir);
}

SD1_TEST(abordage_loader_execute_and_realize_guard_cameras_and_entities)
{
    AbordageTestApi api;
    AbordageTestService service;
    api.service = &service;
    api.camera = 0;

    ABORDAGE_LOADER *loader = new ABORDAGE_LOADER;
    loader->m_world.api = &api;
    loader->m_world.active = 0;
    loader->m_world.fadeState = 1;
    loader->m_world.fadeTimer = 0.0f;
    loader->m_world.lastTick = GetTickCount();
    SD1_CHECK_INT(loader->Execute(0), 0);
    delete loader;

    char entityA[sizeof(GAME_ENTITY)];
    char entityB[sizeof(GAME_ENTITY)];
    memset(entityA, 0, sizeof(entityA));
    memset(entityB, 0, sizeof(entityB));

    ABORDAGE_LOADER *realizeLoader = new ABORDAGE_LOADER;
    realizeLoader->m_world.api = &api;
    realizeLoader->m_world.service = &service;
    api.camera = 0;
    SD1_CHECK_INT(realizeLoader->Realize(0, 0), 1);

    api.entity1 = (GAME_ENTITY *)entityA;
    api.entity2 = (GAME_ENTITY *)entityB;
    api.entity1Id = 3;
    api.entity2Id = 4;
    char message[64];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_ENGINE_SET_DATA;
    cursor->payload.word.firstWord = 3;
    cursor->payload.word.secondWord = 4;
    realizeLoader->m_world.api = &api;
    SD1_CHECK_INT(realizeLoader->ProcessMessage((LPBYTE)message), 1);
    SD1_CHECK(realizeLoader->m_world.travelDuration > 0.0f);
    SD1_CHECK(realizeLoader->m_world.entity1 != 0);
    SD1_CHECK(realizeLoader->m_world.entity2 != 0);

    ENGINE_CAMERA_RECORD camera;
    memset(&camera, 0, sizeof(camera));
    api.camera = &camera;
    realizeLoader->m_world.fadeState = 0;
    realizeLoader->m_world.travelDuration = 1.0f;
    realizeLoader->m_world.lastTick = GetTickCount();
    SD1_CHECK_INT(realizeLoader->Execute(0), 1);

    api.entity1 = 0;
    api.entity2 = 0;
    SD1_CHECK_INT(realizeLoader->ProcessMessage((LPBYTE)message), 1);
    SD1_CHECK(realizeLoader->m_world.entity1 == 0);
    SD1_CHECK(realizeLoader->m_world.shipData1 == 0);
    delete realizeLoader;
}

SD1_TEST(abordage_loader_resolve_ini_is_bounded_and_format_is_safe)
{
    char originalDir[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDir), originalDir);
    const char *workDir = "sd1_source\\BUILD\\behavior_group2\\abordageformat";
    CreateDirectoryA(workDir, 0);
    char resourceDir[MAX_PATH];
    sprintf(resourceDir, "%s\\RESOURCE", workDir);
    CreateDirectoryA(resourceDir, 0);
    char textsDir[MAX_PATH];
    sprintf(textsDir, "%s\\TEXTS", resourceDir);
    CreateDirectoryA(textsDir, 0);
    char langDir[MAX_PATH];
    sprintf(langDir, "%s\\g2", textsDir);
    CreateDirectoryA(langDir, 0);
    char iniDir[MAX_PATH];
    sprintf(iniDir, "%s\\INI", langDir);
    CreateDirectoryA(iniDir, 0);
    SetCurrentDirectoryA(workDir);

    FILE *ini = fopen("RESOURCE\\TEXTS\\g2\\INI\\interface.ini", "wb");
    if (ini)
    {
        fprintf(ini, "[main]\r\nexp_point_for_abordage=%%s%%d\r\nlong_text_to_inflate_buffer=");
        for (int index = 0; index < 400; ++index)
            fputc('X', ini);
        fprintf(ini, "\r\n");
        fclose(ini);
    }

    LOCALIZED_PATH path("", "", "g2");
    char guarded[600];
    memset(guarded, 0x5A, sizeof(guarded));
    strcpy(guarded, "#long_text_to_inflate_buffer#");
    path.ResolveIni(guarded);
    SD1_CHECK_INT((int)strlen(guarded), 255);
    SD1_CHECK_INT(guarded[255], 0);
    SD1_CHECK_INT(guarded[256], 0x5A);
    SD1_CHECK_INT(guarded[599], 0x5A);

    AbordageTestApi api;
    AbordageTestService service;
    AbordageTestDummyCore core;
    api.service = &service;
    api.coreInterface = &core;
    ABORDAGE_LOADER *loader = new ABORDAGE_LOADER;
    loader->m_world.api = &api;
    loader->m_world.service = &service;
    loader->m_world.extra = &core;
    loader->m_world.path = new LOCALIZED_PATH("", "", "g2");
    loader->m_world.fadeTimer = 2000.0f;
    loader->m_world.fadeState = -1;
    api.camera = 0;

    char shipBytes[sizeof(PLAYER)];
    memset(shipBytes, 0, sizeof(shipBytes));
    PLAYER *shipA = (PLAYER *)shipBytes;
    PLAYER *shipB = (PLAYER *)shipBytes;
    shipA->m_block.m_stats[6] = 1;
    shipA->m_ship.m_crewCur = 10;
    shipA->m_ship.m_hullMax = 100;
    loader->m_world.shipData1 = shipA;
    loader->m_world.shipData2 = shipB;
    char entityBytes[sizeof(GAME_ENTITY)];
    memset(entityBytes, 0, sizeof(entityBytes));
    loader->m_world.entity2 = (GAME_ENTITY *)entityBytes;
    SD1_CHECK_INT(loader->Realize(0, 0), 1);
    SD1_CHECK_INT(loader->m_world.active, 1);

    delete loader;
    DeleteFileA("RESOURCE\\TEXTS\\g2\\INI\\interface.ini");
    SetCurrentDirectoryA(originalDir);
}
