#include "test_framework.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "message_cursor.h"
#include "TOOLS_SHIPEDITOR.h"
#include "idf_test_writer.h"

class Group5ShipService : public FakeService
{
public:
    virtual long LoadTextureResource(dword) { return 1; }
};

class Group5ShipApi : public FakeVapi
{
public:
    Group5ShipApi()
    {
        service = 0;
        memset(editText, 0, sizeof(editText));
        memset(captureText, 0, sizeof(captureText));
        sendCount = 0;
        spinValue = 0;
        shipTypeSpinValue = 0;
        editHandle = 0;
        shipTypeSpinHandle = 0;
    }

    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType) { return interfaceType == 2 ? service : 0; }
    virtual long CreateEntityDefault(const char *, long, long) { return 500; }
    virtual long SetWatcher(long, long, long) { return 0; }
    virtual long GetCursorState(void *) { return 0; }
    virtual dword __cdecl Send_Command(long, long, long, char *, ...) { return 0; }
    virtual long __cdecl Send_Message(long message, long destination, long, char *fmt, ...)
    {
        ++sendCount;
        va_list args;
        va_start(args, fmt);
        if (message == MSG_XWINDOWS_GET_TEXT)
        {
            va_end(args);
            if ((long)destination == editHandle)
                return (long)editText;
            return 0;
        }
        if (message == MSG_XWINDOWS_GET_VALUE)
        {
            va_end(args);
            if ((long)destination == shipTypeSpinHandle)
                return shipTypeSpinValue;
            return spinValue;
        }
        if (message == MSG_XWINDOWS_SET_STRING && fmt && fmt[0] == 's')
        {
            va_arg(args, int);
            const char *text = va_arg(args, const char *);
            if (text)
            {
                strncpy(captureText, text, sizeof(captureText) - 1);
                captureText[sizeof(captureText) - 1] = 0;
            }
        }
        va_end(args);
        return 0;
    }

    Group5ShipService *service;
    char editText[512];
    char captureText[1024];
    int sendCount;
    int spinValue;
    int shipTypeSpinValue;
    long editHandle;
    long shipTypeSpinHandle;
};

static char g_shipOldDirectory[MAX_PATH];
static const char *g_shipTempDirectory = "C:\\Users\\Artem\\AppData\\Local\\Temp\\g5ship";

static void enterShipDirectory()
{
    GetCurrentDirectoryA(sizeof(g_shipOldDirectory), g_shipOldDirectory);
    CreateDirectoryA(g_shipTempDirectory, 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5ship\\resource", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5ship\\resource\\worlds", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5ship\\RESOURCE", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5ship\\RESOURCE\\WORLDS", 0);
    CreateDirectoryA("C:\\Users\\Artem\\AppData\\Local\\Temp\\g5ship\\RESOURCE\\SHIPS", 0);
    SetCurrentDirectoryA(g_shipTempDirectory);
}

static void leaveShipDirectory()
{
    SetCurrentDirectoryA(g_shipOldDirectory);
}

SD1_TEST(shippeditor_add_goods_clamps_ship_goods)
{
    static char goods[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
    static char items[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
    memset(goods, 0, sizeof(goods));
    memset(items, 0, sizeof(items));
    strcpy(goods[0], "good");
    PLAYER player;
    player.SetTables((void *)goods, (void *)items);
    player.m_ship.m_goods[0] = 0;
    player.m_profile.m_items[0] = -5;
    SD1_CHECK_INT(player.AddGoodsCount("good", -2), -2);
    SD1_CHECK_INT(player.m_ship.m_goods[0], 0);
    SD1_CHECK_INT(player.m_profile.m_items[0], -5);
}

SD1_TEST(shippeditor_load_name_tables_caps_and_bounds)
{
    enterShipDirectory();
    Sd1IdfRecord records[140];
    memset(records, 0, sizeof(records));
    char longName[64];
    memset(longName, 'A', sizeof(longName) - 1);
    longName[sizeof(longName) - 1] = 0;
    static char recordNames[140][16];
    for (int i = 0; i < 140; ++i)
    {
        records[i].fieldCount = 1;
        records[i].names[0] = "name";
        if (i == 127)
            records[i].values[0] = longName;
        else
        {
            sprintf(recordNames[i], "g%d", i);
            records[i].values[0] = recordNames[i];
        }
    }
    SD1_CHECK_INT(Sd1WriteIdfFile("resource\\worlds\\goods.idf", records, 140), 1);
    SD1_CHECK_INT(Sd1WriteIdfFile("resource\\worlds\\items.idf", records, 0), 1);
    strcpy(g_items[0], "KEEP");

    SHIP_EDITOR *editor = new SHIP_EDITOR;
    SD1_CHECK_INT(editor->LoadNameTables(), 1);
    char expectedName[PLAYER_GOODS_NAME_CAPACITY];
    memset(expectedName, 'A', sizeof(expectedName) - 1);
    expectedName[sizeof(expectedName) - 1] = 0;
    SD1_CHECK_STR(g_goods[127], expectedName);
    SD1_CHECK_INT(strlen(g_goods[127]), PLAYER_GOODS_NAME_CAPACITY - 1);
    SD1_CHECK_STR(g_items[0], "KEEP");
    delete editor;
    leaveShipDirectory();
}

SD1_TEST(shippeditor_load_goods_handles_missing_fields)
{
    enterShipDirectory();
    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "name";
    records[0].values[0] = "cannonball";
    records[1].fieldCount = 2;
    records[1].names[0] = "name";
    records[1].names[1] = "filename";
    records[1].values[0] = "knippel";
    records[1].values[1] = "knippel";
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\goods.idf", records, 2), 1);

    SHIP_EDITOR *editor = new SHIP_EDITOR;
    editor->LoadGoods();
    SD1_CHECK_INT(editor->m_goodsCount, 2);
    SD1_CHECK_STR(editor->m_goods[0].m_name, "cannonball");
    SD1_CHECK_INT(editor->m_goods[0].m_type, 0);
    SD1_CHECK_INT(editor->m_goods[0].m_weight, 0);
    SD1_CHECK_STR(editor->m_goods[1].m_name, "knippel");
    SD1_CHECK_INT(editor->m_goods[1].m_type, 0);
    SD1_CHECK_INT(editor->m_goods[1].m_weight, 0);
    delete editor;
    leaveShipDirectory();
}

SD1_TEST(shippeditor_update_controls_bounds_strings)
{
    enterShipDirectory();
    Group5ShipService service;
    Group5ShipApi api;
    api.service = &service;
    g_api = &api;
    g_world.m_shipCount = 1;
    memset(&g_world.m_ships[0], 0, sizeof(g_world.m_ships[0]));
    memset(g_world.m_ships[0].m_filename, 'M', sizeof(g_world.m_ships[0].m_filename) - 1);
    g_world.m_ships[0].m_filename[sizeof(g_world.m_ships[0].m_filename) - 1] = 0;
    g_world.m_ships[0].m_maxcrew = 100;
    g_world.m_ships[0].m_mincrew = 10;
    g_world.m_ships[0].m_hitpoint = 100;

    SHIP_EDITOR *editor = new SHIP_EDITOR;
    editor->m_nameEdit = 77;
    editor->m_shipTypeSpin = 78;
    editor->m_crewSpin = 79;
    editor->m_playerSkillSpin = 80;
    editor->m_cannoneerSpin = 81;
    editor->m_soldierSpin = 82;
    editor->m_sailorSpin = 83;
    editor->m_weaponSpin = 84;
    editor->m_hullSpin = 85;
    editor->m_ammoSpin1 = 86;
    editor->m_ammoSpin2 = 87;
    editor->m_ammoSpin3 = 88;
    editor->m_ammoSpin4 = 89;
    editor->m_cannon12Spin = 90;
    editor->m_cannon16Spin = 91;
    editor->m_cannon24Spin = 92;
    api.editHandle = editor->m_nameEdit;
    api.shipTypeSpinHandle = editor->m_shipTypeSpin;
    memset(api.editText, 'X', 300);
    api.editText[300] = 0;

    editor->UpdateFromControls();
    SD1_CHECK_INT(strlen(g_shipEditorState.m_ship.m_shipName), PLAYER_SHIP_NAME_CAPACITY - 1);
    SD1_CHECK_INT(strlen(g_shipEditorState.m_ship.m_model), PLAYER_SHIP_MODEL_CAPACITY - 1);

    strcpy(editor->m_currentShipName, "sentinel");
    memset(api.editText, 'Y', 300);
    api.editText[300] = 0;
    editor->SaveShip();
    SD1_CHECK_STR(editor->m_currentShipName, "sentinel");
    delete editor;
    leaveShipDirectory();
}

SD1_TEST(shippeditor_load_ship_short_read_zeroes_tail)
{
    enterShipDirectory();
    Group5ShipService service;
    Group5ShipApi api;
    api.service = &service;
    g_api = &api;
    g_world.m_shipCount = 1;
    memset(&g_world.m_ships[0], 0, sizeof(g_world.m_ships[0]));
    strcpy(g_world.m_ships[0].m_filename, "MODEL");
    g_world.m_ships[0].m_maxcrew = 100;
    g_world.m_ships[0].m_mincrew = 10;
    g_world.m_ships[0].m_hitpoint = 100;

    SHIP_EDITOR *editor = new SHIP_EDITOR;
    editor->m_nameEdit = 77;
    editor->m_shipTypeSpin = 78;
    editor->m_crewSpin = 79;
    editor->m_playerSkillSpin = 80;
    editor->m_cannoneerSpin = 81;
    editor->m_soldierSpin = 82;
    editor->m_sailorSpin = 83;
    editor->m_weaponSpin = 84;
    editor->m_hullSpin = 85;
    editor->m_ammoSpin1 = 86;
    editor->m_ammoSpin2 = 87;
    editor->m_ammoSpin3 = 88;
    editor->m_ammoSpin4 = 89;
    editor->m_cannon12Spin = 90;
    editor->m_cannon16Spin = 91;
    editor->m_cannon24Spin = 92;
    api.editHandle = editor->m_nameEdit;
    api.shipTypeSpinHandle = editor->m_shipTypeSpin;
    api.editText[0] = 0;

    FILE *file = fopen("RESOURCE\\SHIPS\\short.shp", "wb");
    SD1_CHECK(file != 0);
    if (file)
    {
        int rank = 1;
        unsigned char shipPrefix[32];
        memset(shipPrefix, 0, sizeof(shipPrefix));
        memset(shipPrefix + 4, 'A', 28);
        fwrite(&rank, sizeof(rank), 1, file);
        fwrite(shipPrefix, 1, sizeof(shipPrefix), file);
        fclose(file);
    }

    editor->LoadShip("short.shp");
    SD1_CHECK_INT(g_shipEditorState.m_ship.m_model[0], 0);
    SD1_CHECK_INT(g_shipEditorState.m_ship.m_shipName[0], 'A');
    SD1_CHECK_INT(g_shipEditorState.m_ship.m_shipName[28], 0);
    delete editor;
    DeleteFileA("RESOURCE\\SHIPS\\short.shp");
    leaveShipDirectory();
}

SD1_TEST(shippeditor_control_changed_bounds_indices_and_text)
{
    Group5ShipService service;
    Group5ShipApi api;
    api.service = &service;
    g_api = &api;
    g_world.m_shipCount = 1;
    SHIP_EDITOR *editor = new SHIP_EDITOR;
    editor->m_shipTypeSpin = 77;
    editor->m_weaponSpin = 78;
    int before = api.sendCount;
    editor->OnControlChanged(77, 5, 0);
    SD1_CHECK_INT(api.sendCount, before);
    editor->OnControlChanged(78, 99, 0);
    SD1_CHECK_INT(api.sendCount, before + 1);
    SD1_CHECK_STR(api.captureText, "");
    delete editor;
}

SD1_TEST(shippeditor_process_message_long_activate_path)
{
    Group5ShipService service;
    Group5ShipApi api;
    api.service = &service;
    g_api = &api;
    SHIP_EDITOR *editor = new SHIP_EDITOR;
    editor->m_list = 50;

    unsigned char message[600];
    memset(message, 0, sizeof(message));
    MESSAGE_CURSOR *cursor = (MESSAGE_CURSOR *)message;
    cursor->head.type = MSG_XWINDOWS_LIST_ACTIVATE;
    cursor->head.command = 50;
    char *text = (char *)&cursor->payload.word.firstWord + 3 * sizeof(dword);
    memset(text, 'Z', 400);
    text[400] = 0;
    SD1_CHECK_INT(editor->ProcessMessage((LPBYTE)message), 0);
    delete editor;
}

SD1_TEST(shippeditor_idf_failure_and_cache)
{
    const char *badPath = "sd1_source\\BUILD\\behavior\\group5_ship_bad.idf";
    FILE *bad = fopen(badPath, "wb");
    SD1_CHECK(bad != 0);
    if (bad)
    {
        dword header0 = 0;
        int recordCount = 0x7FFFFFFF;
        dword header2 = 0;
        fwrite(&header0, sizeof(header0), 1, bad);
        fwrite(&recordCount, sizeof(recordCount), 1, bad);
        fwrite(&header2, sizeof(header2), 1, bad);
        fclose(bad);
        IDF idf;
        SD1_CHECK_INT(idf.Open(badPath), 0);
        SD1_CHECK(idf.m_hFile == 0);
        SD1_CHECK(DeleteFileA(badPath) != 0);
    }

    const char *path = "sd1_source\\BUILD\\behavior\\group5_ship_ok.idf";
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
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    idf.Close();
    DeleteFileA(path);
}
