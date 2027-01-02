#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "fake_api.h"
#include "game_entity.h"
#include "message_cursor.h"
#include "DEMOLOGIC.h"

static size_t g_failAllocSize = 0;

void *operator new(size_t size)
{
    if (g_failAllocSize != 0 && size == g_failAllocSize)
    {
        g_failAllocSize = 0;
        return 0;
    }
    return malloc(size ? size : 1);
}

void *operator new[](size_t size)
{
    return operator new(size);
}

void operator delete(void *pointer)
{
    free(pointer);
}

void operator delete[](void *pointer)
{
    free(pointer);
}

static long __stdcall Group5FakeShipExecute(dword)
{
    return 1;
}

static void initializeFakeShip(void *memory)
{
    static void *vtable[16];
    for (int i = 0; i < 16; ++i)
        vtable[i] = (void *)Group5FakeShipExecute;
    memset(memory, 0, 0x800);
    *(void **)memory = vtable;
}

class Group5DemoService : public FakeService
{
public:
    virtual float GetBounds(dword, float *, float *) { return 1.0f; }
    virtual void SetGamma(float) {}
};

class Group5DemoApi : public FakeVapi
{
public:
    Group5DemoApi()
    {
        service = 0;
        nextShipHandle = 1000;
        findTouch = -1;
        touchEntity = 0;
        fakeShip = 0;
        shipEntityBudget = 0;
        createCount = 0;
        sendCount = 0;
    }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType) { return interfaceType == 2 ? service : 0; }
    virtual void GetScreenSize(void *screenSize)
    {
        long *size = (long *)screenSize;
        size[0] = 800;
        size[1] = 600;
    }
    virtual long AddCamera(const void *) { return 1; }
    virtual void SetGamma(float) {}
    virtual long SetWatcher(long, long, long) { return 0; }
    virtual long FindEntityByName(const char *name, const char *)
    {
        if (strcmp(name, "touch") == 0)
            return findTouch;
        return -1;
    }
    virtual long CreateEntityDefault(const char *name, long, long)
    {
        ++createCount;
        if (strcmp(name, "Ship") == 0)
            return nextShipHandle++;
        return 100 + createCount;
    }
    virtual dword GetEntity(dword handle)
    {
        if (findTouch >= 0 && (long)handle == findTouch)
            return (dword)touchEntity;
        if (handle >= 1000 && handle < 2000 && shipEntityBudget > 0)
        {
            --shipEntityBudget;
            return (dword)fakeShip;
        }
        return 0;
    }
    virtual long LoadResourceByName(long, const char *) { return 0; }
    virtual dword __cdecl Send_Command(long, long, long, char *, ...) { return 0; }
    virtual long __cdecl Send_Message(long, long, long, char *, ...)
    {
        ++sendCount;
        return 0;
    }

    Group5DemoService *service;
    long nextShipHandle;
    long findTouch;
    GAME_ENTITY *touchEntity;
    void *fakeShip;
    int shipEntityBudget;
    int createCount;
    int sendCount;
};

static char g_demoOldDirectory[MAX_PATH];
static const char *g_demoTempDirectory = "sd1_source\\BUILD\\behavior\\group5_demo_work";

static void enterDemoDirectory()
{
    GetCurrentDirectoryA(sizeof(g_demoOldDirectory), g_demoOldDirectory);
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(g_demoTempDirectory, 0);
    CreateDirectoryA("sd1_source\\BUILD\\behavior\\group5_demo_work\\Resource", 0);
    CreateDirectoryA("sd1_source\\BUILD\\behavior\\group5_demo_work\\Resource\\Desc", 0);
    SetCurrentDirectoryA(g_demoTempDirectory);
}

static void leaveDemoDirectory()
{
    SetCurrentDirectoryA(g_demoOldDirectory);
}

static void writeDemoFile(const char *fileName, int shipRecords)
{
    char path[256];
    sprintf(path, "Resource\\Desc\\%s", fileName);
    FILE *file = fopen(path, "wb");
    if (!file)
        return;
    dword version = 1;
    dword marker = 0;
    dword marker2 = 0;
    char pad[4];
    memset(pad, 0, sizeof(pad));
    int recordCount = shipRecords;
    fwrite(&version, sizeof(version), 1, file);
    fwrite(&marker, sizeof(marker), 1, file);
    fwrite(&marker2, sizeof(marker2), 1, file);
    fwrite(pad, 1, sizeof(pad), file);
    fwrite(&recordCount, sizeof(recordCount), 1, file);
    for (int i = 0; i < shipRecords; ++i)
    {
        DEMOLOGIC_RECORD record;
        memset(&record, 0, sizeof(record));
        record.type = DEMO_RECORD_SHIP;
        memset(record.name, 'A', sizeof(record.name) - 1);
        record.name[sizeof(record.name) - 1] = 0;
        record.values[0] = 1.0f;
        fwrite(&record, sizeof(record), 1, file);
    }
    fclose(file);
}

SD1_TEST(demologic_init_checks_api_and_service)
{
    DEMOLOGIC *demo = new DEMOLOGIC;
    SD1_CHECK_INT(demo->Init(0), 0);
    delete demo;

    Group5DemoApi api;
    api.service = 0;
    demo = new DEMOLOGIC;
    SD1_CHECK_INT(demo->Init(&api), 0);
    delete demo;
}

SD1_TEST(demologic_process_message_null_and_long_name)
{
    Group5DemoService service;
    Group5DemoApi api;
    api.service = &service;
    DEMOLOGIC *demo = new DEMOLOGIC;
    demo->m_api = &api;
    SD1_CHECK_INT(demo->ProcessMessage((LPBYTE)0), 0);

    enterDemoDirectory();
    char longName[200];
    memset(longName, 'A', sizeof(longName) - 1);
    longName[sizeof(longName) - 1] = 0;
    char fileName[128];
    strncpy(fileName, longName, 63);
    fileName[63] = 0;
    strcat(fileName, ".dem");
    writeDemoFile(fileName, 0);

    unsigned char message[512];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_ENGINE_SET_DATA;
    cursor->payload.word.firstWord = (dword)strlen(longName);
    memcpy(&cursor->payload.word.secondWord, longName, strlen(longName) + 1);
    api.createCount = 0;
    SD1_CHECK_INT(demo->ProcessMessage((LPBYTE)message), 1);
    SD1_CHECK(api.createCount > 0);
    delete demo;
    leaveDemoDirectory();
}

SD1_TEST(demologic_load_short_payload_bounds_ships_and_model)
{
    enterDemoDirectory();
    writeDemoFile("many.dem", 40);
    Group5DemoService service;
    Group5DemoApi api;
    api.service = &service;
    unsigned char shipMemory[0x1000];
    initializeFakeShip(shipMemory);
    api.fakeShip = shipMemory;
    api.shipEntityBudget = 100000;

    DEMOLOGIC *demo = new DEMOLOGIC;
    demo->m_api = &api;
    demo->m_renderService = &service;
    SD1_CHECK_INT(demo->Load("many"), 1);
    SD1_CHECK_INT(demo->m_shipCount, DEMOLOGIC_SHIP_COUNT);
    SD1_CHECK(demo->m_ships[0] != 0);
    SD1_CHECK_INT(demo->m_ships[0]->m_ship.m_hullMax, 100);
    SD1_CHECK_INT(strlen(demo->m_ships[0]->m_ship.m_model), PLAYER_SHIP_MODEL_CAPACITY - 1);
    SD1_CHECK_INT(demo->m_ships[0]->m_ship.m_model[PLAYER_SHIP_MODEL_CAPACITY - 1], 0);
    delete demo;
    DeleteFileA("Resource\\Desc\\many.dem");
    leaveDemoDirectory();
}

SD1_TEST(demologic_load_null_ship_skips_round_execute)
{
    enterDemoDirectory();
    writeDemoFile("nullship.dem", 1);
    Group5DemoService service;
    Group5DemoApi api;
    api.service = &service;
    dword touchStorage[(sizeof(GAME_ENTITY) + sizeof(dword) - 1) / sizeof(dword)];
    memset(touchStorage, 0, sizeof(touchStorage));
    api.findTouch = 5;
    api.touchEntity = (GAME_ENTITY *)touchStorage;
    unsigned char shipMemory[0x1000];
    initializeFakeShip(shipMemory);
    api.fakeShip = shipMemory;
    api.shipEntityBudget = 1;

    DEMOLOGIC *demo = new DEMOLOGIC;
    demo->m_api = &api;
    demo->m_renderService = &service;
    SD1_CHECK_INT(demo->Load("nullship"), 1);
    SD1_CHECK_INT(demo->m_shipCount, 1);
    SD1_CHECK(demo->m_ships[0] != 0);
    delete demo;
    DeleteFileA("Resource\\Desc\\nullship.dem");
    leaveDemoDirectory();
}

SD1_TEST(demologic_load_and_execute_ignore_missing_touch)
{
    enterDemoDirectory();
    writeDemoFile("notouch.dem", 0);
    Group5DemoService service;
    Group5DemoApi api;
    api.service = &service;
    api.findTouch = -1;
    api.touchEntity = 0;

    DEMOLOGIC *demo = new DEMOLOGIC;
    demo->m_api = &api;
    demo->m_renderService = &service;
    SD1_CHECK_INT(demo->Load("notouch"), 1);
    SD1_CHECK_INT(demo->m_touchPending, 1);
    SD1_CHECK_INT(demo->Execute(10), 1);
    SD1_CHECK_INT(demo->m_touchPending, 0);
    delete demo;
    DeleteFileA("Resource\\Desc\\notouch.dem");
    leaveDemoDirectory();
}

SD1_TEST(demologic_load_allocation_failure_keeps_null_ship_logic)
{
    enterDemoDirectory();
    writeDemoFile("oom.dem", 1);
    Group5DemoService service;
    Group5DemoApi api;
    api.service = &service;
    unsigned char shipMemory[0x1000];
    initializeFakeShip(shipMemory);
    api.fakeShip = shipMemory;
    api.shipEntityBudget = 1000;

    DEMOLOGIC *demo = new DEMOLOGIC;
    demo->m_api = &api;
    demo->m_renderService = &service;
    g_failAllocSize = sizeof(PLAYER);
    SD1_CHECK_INT(demo->Load("oom"), 1);
    g_failAllocSize = 0;
    SD1_CHECK_INT(demo->m_shipCount, 1);
    SD1_CHECK(demo->m_ships[0] == 0);
    delete demo;
    DeleteFileA("Resource\\Desc\\oom.dem");
    leaveDemoDirectory();
}
