#include "test_framework.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "tacticlogic.h"
#include "idf_test_writer.h"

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

class Group5TacticLogicApi : public FakeVapi
{
public:
    Group5TacticLogicApi()
    {
        createEntityResult = 0;
        captureHasLose = 0;
        lastWorldStateHandle = -1;
        lastWorldStateMode = 0;
        lastWorldStateValue = 0;
        gameConfig = 0;
    }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long) { return 0; }
    virtual void *GetCoreInterface(long) { return 0; }
    virtual void *GetGameConfig() { return gameConfig; }
    virtual long CreateEntityDefault(const char *, long, long) { return createEntityResult; }
    virtual long FindEntityByName(const char *, const char *) { return -1; }
    virtual dword GetEntity(dword) { return 0; }
    virtual void SetWorldState(long mode, long handle, long value)
    {
        lastWorldStateMode = mode;
        lastWorldStateHandle = handle;
        lastWorldStateValue = value;
    }
    virtual long SetWatcher(long, long, long) { return 0; }
    virtual dword __cdecl Send_Command(long, long, long, char *, ...) { return 0; }
    virtual long __cdecl Send_Message(long message, long, long, char *fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        if (message == MSG_XWINDOWS_SET_STRING && fmt && fmt[0] == 's')
        {
            va_arg(args, int);
            const char *text = va_arg(args, const char *);
            if (text && strcmp(text, "You have lost the battle!") == 0)
                captureHasLose = 1;
        }
        va_end(args);
        return 0;
    }

    long createEntityResult;
    int captureHasLose;
    long lastWorldStateHandle;
    long lastWorldStateMode;
    long lastWorldStateValue;
    void *gameConfig;
};

static char g_tacticLogicOldDirectory[MAX_PATH];
static const char *g_tacticLogicTempDirectory = "C:\\Users\\Artem\\AppData\\Local\\Temp\\g5tl";

static void enterTacticLogicDirectory()
{
    GetCurrentDirectoryA(sizeof(g_tacticLogicOldDirectory), g_tacticLogicOldDirectory);
    CreateDirectoryA(g_tacticLogicTempDirectory, 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5tl\\resource", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5tl\\resource\\worlds", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5tl\\RESOURCE", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5tl\\RESOURCE\\SHIPS", 0);
    SetCurrentDirectoryA(g_tacticLogicTempDirectory);
}

static void leaveTacticLogicDirectory()
{
    SetCurrentDirectoryA(g_tacticLogicOldDirectory);
}

SD1_TEST(tacticlogic_constructor_initializes_services_and_contexts)
{
    TACTICLOGIC *logic = new TACTICLOGIC;
    SD1_CHECK(logic->m_overlayService == 0);
    SD1_CHECK_INT(logic->m_worldStateHandle, 0);
    SD1_CHECK_INT(logic->m_playerContext, 0);
    delete logic;
}

SD1_TEST(tacticlogic_start_battle_handles_missing_config)
{
    Group5TacticLogicApi api;
    SERVICE service;
    api.createEntityResult = -1;
    TACTICLOGIC *logic = new TACTICLOGIC;
    g_api = &api;
    logic->m_uiApi = &api;
    logic->m_overlayService = &service;
    logic->m_id = 1;
    memset(&logic->m_result, 0, sizeof(logic->m_result));
    char oceanName[256];
    SD1_CHECK_INT(logic->StartBattle("missing", oceanName), 0);
    SD1_CHECK_STR(oceanName, "ocean");
    SD1_CHECK_INT(api.lastWorldStateHandle, 0);
    SD1_CHECK_INT(api.lastWorldStateMode, -1);
    SD1_CHECK_INT(api.lastWorldStateValue, 200);
    delete logic;
}

SD1_TEST(tacticlogic_show_result_clamps_invalid_index)
{
    Group5TacticLogicApi api;
    api.createEntityResult = 300;
    TACTICLOGIC *logic = new TACTICLOGIC;
    g_api = &api;
    logic->m_uiApi = &api;
    logic->m_id = 1;
    g_resultShown = 0;
    SD1_CHECK_INT(logic->ShowResult(99), 300);
    SD1_CHECK_INT(g_resultShown, 1);
    SD1_CHECK_INT(api.captureHasLose, 1);
    delete logic;
}

SD1_TEST(tacticlogic_load_names_caps_capacity)
{
    enterTacticLogicDirectory();
    static Sd1IdfRecord goodsRecords[140];
    static Sd1IdfRecord itemRecords[130];
    memset(goodsRecords, 0, sizeof(goodsRecords));
    memset(itemRecords, 0, sizeof(itemRecords));
    static char goodsNames[140][16];
    static char itemNames[130][16];
    for (int i = 0; i < 140; ++i)
    {
        sprintf(goodsNames[i], "good%d", i);
        goodsRecords[i].fieldCount = 1;
        goodsRecords[i].names[0] = "name";
        goodsRecords[i].values[0] = goodsNames[i];
    }
    for (int itemIndex = 0; itemIndex < 130; ++itemIndex)
    {
        sprintf(itemNames[itemIndex], "item%d", itemIndex);
        itemRecords[itemIndex].fieldCount = 1;
        itemRecords[itemIndex].names[0] = "name";
        itemRecords[itemIndex].values[0] = itemNames[itemIndex];
    }
    SD1_CHECK_INT(Sd1WriteIdfFile("resource\\worlds\\goods.idf", goodsRecords, 140), 1);
    SD1_CHECK_INT(Sd1WriteIdfFile("resource\\worlds\\items.idf", itemRecords, 130), 1);

    TACTICLOGIC *logic = new TACTICLOGIC;
    SD1_CHECK_INT(logic->LoadNames(), 1);
    SD1_CHECK_INT(logic->m_goodsCount, PLAYER_GOODS_CAPACITY);
    SD1_CHECK_INT(logic->m_itemsCount, PLAYER_GOODS_CAPACITY);
    SD1_CHECK_STR(g_goods[127], "good127");
    SD1_CHECK_STR(g_items[127], "item127");
    delete logic;
    leaveTacticLogicDirectory();
}

SD1_TEST(tacticlogic_load_ships_links_leader_and_resets_counts)
{
    enterTacticLogicDirectory();
    const char *shipNames[3] = {"a.shp", "b.shp", "e.shp"};
    for (int i = 0; i < 3; ++i)
    {
        char path[256];
        sprintf(path, "RESOURCE\\SHIPS\\%s", shipNames[i]);
        FILE *file = fopen(path, "wb");
        if (file)
        {
            PLAYER empty;
            fwrite(&empty.m_profile.m_rankNum, sizeof(empty.m_profile.m_rankNum), 1, file);
            fwrite(&empty.m_ship, sizeof(empty.m_ship), 1, file);
            fwrite(&empty.m_shipSkills, sizeof(empty.m_shipSkills), 1, file);
            fclose(file);
        }
    }

    Group5TacticLogicApi api;
    TACTICLOGIC *logic = new TACTICLOGIC;
    g_api = &api;
    logic->m_id = 1;
    logic->m_seaSectorId = 5;
    memset(&logic->m_result, 0, sizeof(logic->m_result));
    strcpy(logic->m_result.m_shipNamesA[0], "a.shp");
    strcpy(logic->m_result.m_shipNamesA[1], "b.shp");
    strcpy(logic->m_result.m_shipNamesB[0], "e.shp");

    SD1_CHECK_INT(logic->LoadShips(), 1);
    SD1_CHECK(logic->m_playerCount == 2);
    SD1_CHECK(logic->m_enemyCount == 1);
    SD1_CHECK(g_allShips[0] != 0);
    SD1_CHECK(g_allShips[1] != 0);
    SD1_CHECK(g_allShips[0]->m_children[0] == g_allShips[0]);
    SD1_CHECK(g_allShips[1]->m_parent == g_allShips[0]);
    SD1_CHECK(g_allShips[8] != 0);
    SD1_CHECK(g_allShips[8]->m_parent == 0);

    SD1_CHECK_INT(logic->LoadShips(), 1);
    SD1_CHECK(logic->m_playerCount == 2);
    SD1_CHECK(logic->m_enemyCount == 1);
    SD1_CHECK(g_allShips[0] != 0);
    SD1_CHECK(g_allShips[1] != 0);
    SD1_CHECK(g_allShips[1]->m_parent == g_allShips[0]);

    g_failAllocSize = sizeof(PLAYER);
    SD1_CHECK_INT(logic->LoadShips(), 0);
    g_failAllocSize = 0;
    SD1_CHECK(g_allShips[0] == 0);
    delete logic;
    leaveTacticLogicDirectory();
}
