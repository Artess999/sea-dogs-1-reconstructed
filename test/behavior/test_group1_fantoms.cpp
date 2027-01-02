#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "fake_api.h"
#include "idf_test_writer.h"
#include "group1_test_helpers.h"
#include "FANTOMS/FANTOMS.h"

class FantomsVapi : public FakeVapi
{
public:
    FantomsVapi() : m_config(0) {}

    ENGINE_CONFIG *m_config;

    virtual void *GetGameConfig() { return m_config; }
    virtual long FindEntityByName(const char *, const char *) { return -1; }
    virtual long __cdecl Send_Message(long, long, long, char *, ...) { return 0; }
};

SD1_TEST(fantoms_get_ship_name_checks_nation_bounds)
{
    FANTOMS *fantoms = new FANTOMS;
    memset(fantoms->m_data.m_nameCounts, 0, sizeof(fantoms->m_data.m_nameCounts));
    fantoms->m_data.m_nameCounts[0] = 1;
    strcpy(fantoms->m_data.m_names[0][0].name, "Mary the greates Lassy of West-end");
    fantoms->m_data.m_names[0][0].used = 0;
    char buffer[FANTOMS_CHECK_NAME_CAPACITY];
    memset(buffer, 0x5A, sizeof(buffer));
    SD1_CHECK_INT(fantoms->GetShipName(0, buffer), 1);
    SD1_CHECK(strlen(buffer) <= FANTOMS_CHECK_NAME_CAPACITY - 1);
    SD1_CHECK_STR(buffer, "Mary the greates Lassy of West-end");

    strcpy(buffer, "sentinel");
    SD1_CHECK(fantoms->GetShipName(-1, buffer) != 0);
    SD1_CHECK_INT(buffer[0], 0);
    strcpy(buffer, "sentinel");
    SD1_CHECK(fantoms->GetShipName(FANTOMS_NATION_LIMIT, buffer) != 0);
    SD1_CHECK_INT(buffer[0], 0);
    delete fantoms;
}

SD1_TEST(fantoms_add_cargo_respects_capacity)
{
    FANTOMS *fantoms = new FANTOMS;
    memset(fantoms->m_goodsWeight, 0, sizeof(fantoms->m_goodsWeight));
    memset(fantoms->m_goodsType, 0, sizeof(fantoms->m_goodsType));
    fantoms->m_goodsWeight[0] = 10;
    fantoms->m_goodsType[0] = 2;
    fantoms->m_maxWeight = 25;
    static char goodsTable[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
    static char itemTable[PLAYER_ITEM_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
    memset(goodsTable, 0, sizeof(goodsTable));
    memset(itemTable, 0, sizeof(itemTable));
    strcpy(goodsTable[0], "Planks");
    PLAYER *ship = (PLAYER *)calloc(1, sizeof(PLAYER));
    ship->m_goodsNames = goodsTable;
    ship->m_itemNames = itemTable;
    ship->m_ship.m_goods[0] = 0;
    fantoms->AddCargo(ship, "Planks", 5);
    SD1_CHECK_INT(ship->m_ship.m_goods[0], 2);
    free(ship);
    delete fantoms;
}

SD1_TEST(fantoms_process_message_rejects_wrong_event_size)
{
    FANTOMS *fantoms = new FANTOMS;
    FantomsVapi api;
    fantoms->m_api = &api;
    fantoms->m_event.m_eventType = 777;
    struct
    {
        MESSAGE_HEAD head;
        dword owner;
        dword size;
        dword data[8];
    } message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_ENGINE_SET_DATA;
    message.size = 9999;
    memset(message.data, 0x33, sizeof(message.data));
    SD1_CHECK_INT(fantoms->ProcessMessage((LPBYTE)&message), 0);
    SD1_CHECK_INT(fantoms->m_event.m_eventType, 777);
    delete fantoms;
}

SD1_TEST(fantoms_process_message_checks_ship_and_nation_bounds)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("fantoms_event", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("RESOURCE\\TEXTS\\en\\GOODS\\NATIONS");
    FILE *stream = fopen("RESOURCE\\TEXTS\\en\\GOODS\\NATIONS\\names_England.txt", "w");
    SD1_CHECK(stream != 0);
    if (stream)
    {
        fputs("Mary the greates Lassy of West-end\n", stream);
        fclose(stream);
    }

    ENGINE_CONFIG config;
    memset(&config, 0, sizeof(config));
    strcpy(config.language, "en");
    FantomsVapi api;
    api.m_config = &config;
    FANTOMS *fantoms = new FANTOMS;
    fantoms->m_api = &api;
    strcpy(fantoms->m_data.m_nations[0].m_name, "England");
    memset(fantoms->m_data.m_ships, 0, sizeof(fantoms->m_data.m_ships));
    fantoms->m_data.m_shipCount = 1;
    fantoms->m_data.m_ships[0].m_class = 2;
    fantoms->m_data.m_ships[0].m_capacity = 1000;
    fantoms->m_data.m_ships[0].m_hitpoint = 1000;
    fantoms->m_data.m_ships[0].m_mincrew = 10;
    fantoms->m_data.m_ships[0].m_maxcrew = 50;
    memset(fantoms->m_data.m_ships[0].m_filename, 'A', sizeof(fantoms->m_data.m_ships[0].m_filename) - 1);
    fantoms->m_data.m_ships[0].m_filename[sizeof(fantoms->m_data.m_ships[0].m_filename) - 1] = 0;

    static char goodsTable[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
    static char itemTable[PLAYER_ITEM_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
    memset(goodsTable, 0, sizeof(goodsTable));
    memset(itemTable, 0, sizeof(itemTable));
    PLAYER *owner = new PLAYER;
    owner->SetTables(goodsTable, itemTable);
    owner->m_profile.m_rankNum = 1;

    struct
    {
        MESSAGE_HEAD head;
        dword owner;
        dword size;
        FANTOMS_MAP_EVENT event;
    } message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_ENGINE_SET_DATA;
    message.owner = (dword)owner;
    message.size = sizeof(FANTOMS_MAP_EVENT);
    memset(&message.event, 0xFF, sizeof(message.event));
    message.event.m_eventType = 0;
    message.event.m_nation[0] = 0;
    message.event.m_ships[0][20] = 0;
    message.event.m_ships[0][10] = 0;
    memset(fantoms->m_ships, 0, sizeof(fantoms->m_ships));
    fantoms->m_shipIndex = 0;
    SD1_CHECK_INT(fantoms->ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(fantoms->m_shipIndex, 2);
    for (int i = 0; i < 2; ++i)
    {
        SD1_CHECK(fantoms->m_ships[i] != 0);
        if (fantoms->m_ships[i])
        {
            SD1_CHECK(strlen(fantoms->m_ships[i]->m_ship.m_shipName) <= PLAYER_SHIP_NAME_CAPACITY - 1);
            SD1_CHECK(strlen(fantoms->m_ships[i]->m_ship.m_model) <= PLAYER_SHIP_MODEL_CAPACITY - 1);
            delete fantoms->m_ships[i];
            fantoms->m_ships[i] = 0;
        }
    }

    memset(&message.event, 0xFF, sizeof(message.event));
    message.event.m_eventType = 0;
    message.event.m_nation[0] = 0;
    message.event.m_ships[0][20] = 999;
    fantoms->m_shipIndex = 7;
    SD1_CHECK_INT(fantoms->ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(fantoms->m_shipIndex, 0);

    memset(&message.event, 0xFF, sizeof(message.event));
    message.event.m_eventType = 0;
    message.event.m_nation[0] = 7;
    message.event.m_ships[0][20] = 0;
    fantoms->m_shipIndex = 9;
    SD1_CHECK_INT(fantoms->ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(fantoms->m_shipIndex, 0);
    delete owner;
    delete fantoms;
}

SD1_TEST(fantoms_process_message_accepts_full_event_ship_count)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("fantoms_full_event", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("RESOURCE\\TEXTS\\en\\GOODS\\NATIONS");
    FILE *stream = fopen("RESOURCE\\TEXTS\\en\\GOODS\\NATIONS\\names_England.txt", "w");
    SD1_CHECK(stream != 0);
    if (stream)
    {
        for (int nameIndex = 0; nameIndex < 100; ++nameIndex)
            fprintf(stream, "ShipName%d\n", nameIndex);
        fclose(stream);
    }

    ENGINE_CONFIG config;
    memset(&config, 0, sizeof(config));
    strcpy(config.language, "en");
    FantomsVapi api;
    api.m_config = &config;
    FANTOMS *fantoms = new FANTOMS;
    fantoms->m_api = &api;
    strcpy(fantoms->m_data.m_nations[0].m_name, "England");
    memset(fantoms->m_data.m_ships, 0, sizeof(fantoms->m_data.m_ships));
    fantoms->m_data.m_shipCount = 1;
    fantoms->m_data.m_ships[0].m_class = 2;
    fantoms->m_data.m_ships[0].m_capacity = 1000;
    fantoms->m_data.m_ships[0].m_hitpoint = 1000;
    fantoms->m_data.m_ships[0].m_mincrew = 10;
    fantoms->m_data.m_ships[0].m_maxcrew = 50;
    memset(fantoms->m_data.m_ships[0].m_filename, 'A', sizeof(fantoms->m_data.m_ships[0].m_filename) - 1);
    fantoms->m_data.m_ships[0].m_filename[sizeof(fantoms->m_data.m_ships[0].m_filename) - 1] = 0;

    static char goodsTable[PLAYER_GOODS_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
    static char itemTable[PLAYER_ITEM_CAPACITY][PLAYER_GOODS_NAME_CAPACITY];
    memset(goodsTable, 0, sizeof(goodsTable));
    memset(itemTable, 0, sizeof(itemTable));
    PLAYER *owner = new PLAYER;
    owner->SetTables(goodsTable, itemTable);
    owner->m_profile.m_rankNum = 1;

    struct
    {
        MESSAGE_HEAD head;
        dword owner;
        dword size;
        FANTOMS_MAP_EVENT event;
    } message;
    memset(&message, 0, sizeof(message));
    message.head.type = MSG_ENGINE_SET_DATA;
    message.owner = (dword)owner;
    message.size = sizeof(FANTOMS_MAP_EVENT);
    memset(&message.event, 0xFF, sizeof(message.event));
    message.event.m_eventType = 0;
    message.event.m_nation[0] = 0;
    message.event.m_nation[1] = 0;
    for (int group = 0; group < (int)(FANTOMS_EVENT_GROUP_COUNT); ++group)
    {
        for (int slot = 0; slot < (int)(FANTOMS_EVENT_SHIP_SLOT_COUNT); ++slot)
            message.event.m_ships[group][slot] = 0;
    }
    memset(fantoms->m_ships, 0, sizeof(fantoms->m_ships));
    SD1_CHECK_INT(fantoms->ProcessMessage((LPBYTE)&message), 1);
    SD1_CHECK_INT(fantoms->m_shipIndex, FANTOMS_ACTIVE_SHIP_CAPACITY);
    for (int shipIndex = 0; shipIndex < (int)(FANTOMS_ACTIVE_SHIP_CAPACITY); ++shipIndex)
    {
        SD1_CHECK(fantoms->m_ships[shipIndex] != 0);
        if (fantoms->m_ships[shipIndex])
        {
            delete fantoms->m_ships[shipIndex];
            fantoms->m_ships[shipIndex] = 0;
        }
    }
    delete owner;
    delete fantoms;
}

SD1_TEST(fantoms_load_ship_names_reads_full_capacity)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("fantoms_names", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("RESOURCE\\TEXTS\\en\\GOODS\\NATIONS");
    FILE *stream = fopen("RESOURCE\\TEXTS\\en\\GOODS\\NATIONS\\names_England.txt", "w");
    SD1_CHECK(stream != 0);
    if (stream)
    {
        for (int i = 0; i < FANTOMS_NAME_ROWS + 60; ++i)
            fprintf(stream, "ShipName%d\n", i);
        fclose(stream);
    }
    ENGINE_CONFIG config;
    memset(&config, 0, sizeof(config));
    strcpy(config.language, "en");
    FantomsVapi api;
    api.m_config = &config;
    FANTOMS *fantoms = new FANTOMS;
    fantoms->m_api = &api;
    memset(fantoms->m_data.m_nations, 0, sizeof(fantoms->m_data.m_nations));
    strcpy(fantoms->m_data.m_nations[0].m_name, "England");
    fantoms->LoadShipNames();
    SD1_CHECK_INT(fantoms->m_data.m_nameCounts[0], FANTOMS_NAME_ROWS);
    delete fantoms;
}

SD1_TEST(fantoms_idf_open_load_cache_and_failure_cleanup)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("fantoms_idf", tempDir, sizeof(tempDir));
    char path[MAX_PATH];
    sprintf(path, "%s\\fantoms.idf", tempDir);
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
    SD1_CHECK_INT(failed.Open("missing_fantoms.idf"), 0);
    SD1_CHECK_INT((int)failed.m_hFile, 0);
    failed.Close();
}
