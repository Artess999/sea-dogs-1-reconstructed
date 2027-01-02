#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <new.h>
#include "TOWN/TOWN.h"
#include "TOWN/shipyard.h"
#include "TOWN/trade.h"
#include "TOWN/trade_internal.h"
#include "fake_api2d.h"
#include "fake_api.h"
#include "idf_test_writer.h"

static int WriteGoodsIdf(const char *path)
{
    const char *names[7] = {"name", "filename", "class", "type", "params", "weight", "price"};
    const char *values[7] = {"Item0", "item0", "0", "0", "1,2,3,4,5", "1", "100"};
    FILE *stream = fopen(path, "wb");
    if (!stream)
        return 0;
    dword header0 = 0;
    dword header2 = 0;
    int recordCount = 1;
    fwrite(&header0, sizeof(header0), 1, stream);
    fwrite(&recordCount, sizeof(recordCount), 1, stream);
    fwrite(&header2, sizeof(header2), 1, stream);
    dword fieldCount = 7;
    fwrite(&fieldCount, sizeof(fieldCount), 1, stream);
    for (int i = 0; i < 7; ++i)
    {
        IDF_FIELD field;
        memset(&field, 0, sizeof(field));
        field.id = (dword)(i + 1);
        strcpy(field.name, names[i]);
        strcpy(field.value, values[i]);
        fwrite(&field, sizeof(field), 1, stream);
    }
    fclose(stream);
    return 1;
}

static int DrawTextWithCanary(const char *longText)
{
    volatile int guardBefore = 0x11223344;
    FONT *font = (FONT *)calloc(1, sizeof(FONT));
    TWN_DrawText(font, 0, 10, 0, 0, 0, 0, 0, 0, "%s", longText);
    free(font);
    return guardBefore == 0x11223344;
}

SD1_TEST(group8_town_draw_text_bounds_output)
{
    char longText[3000];
    memset(longText, 'A', sizeof(longText) - 1);
    longText[sizeof(longText) - 1] = 0;
    SD1_CHECK_INT(DrawTextWithCanary(longText), 1);
}

SD1_TEST(group8_town_switch_screen_returns_on_unhandled_paths)
{
    int savedActive = g_activeScreen;
    g_activeScreen = -1;
    SD1_CHECK_INT(TWN_SwitchScreen(-1), 0);
    SD1_CHECK_INT(TWN_SwitchScreen(4), 0);
    g_activeScreen = savedActive;
}

SD1_TEST(group8_town_select_goods_row_returns_value)
{
    TWN_TRADE *trade = (TWN_TRADE *)calloc(1, sizeof(TWN_TRADE));
    trade->m_tradeMode = 0;
    SD1_CHECK_INT(trade->SelectGoodsRow(0), 0);
    trade->m_tradeMode = 1;
    SD1_CHECK_INT(trade->SelectGoodsRow(0), 1);
    trade->m_tradeMode = -1;
    trade->m_editDesc = (CEdit *)calloc(1, sizeof(CEdit));
    trade->m_editChars = (CEdit *)calloc(1, sizeof(CEdit));
    SD1_CHECK_INT(trade->SelectGoodsRow(0), 1);
    free(trade->m_editDesc);
    free(trade->m_editChars);
    free(trade);
}

SD1_TEST(group8_town_shipyard_rig_percent_clamps_to_damage_capacity)
{
    PLAYER *ship = (PLAYER *)calloc(1, sizeof(PLAYER));
    TWN_SHIPYARD *yard = (TWN_SHIPYARD *)calloc(1, sizeof(TWN_SHIPYARD));
    PLAYER *savedSelected = g_selectedShip;
    g_selectedShip = ship;
    ship->m_rig.m_maxRig = PLAYER_RIG_DAMAGE_COUNT + 4;
    for (int i = 0; i < PLAYER_RIG_DAMAGE_COUNT; ++i)
        ship->m_rig.m_rigDamage[i] = 0x7FFFFFFF;
    float percent = yard->GetRigPercent();
    SD1_CHECK_NEAR(percent, 0.0f, 0.001f);
    for (int j = 0; j < PLAYER_RIG_DAMAGE_COUNT; ++j)
        ship->m_rig.m_rigDamage[j] = 0;
    percent = yard->GetRigPercent();
    SD1_CHECK_NEAR(percent, 100.0f, 0.001f);
    g_selectedShip = savedSelected;
    free(yard);
    free(ship);
}

SD1_TEST(group8_town_generate_goods_caps_station_lists)
{
    char savedDir[MAX_PATH];
    GetCurrentDirectoryA(MAX_PATH, savedDir);
    const char *workDir = "sd1_source\\BUILD\\behavior\\group8_trade_work";
    CreateDirectoryA(workDir, 0);
    SetCurrentDirectoryA(workDir);
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\IMAGES", 0);
    CreateDirectoryA("RESOURCE\\IMAGES\\GOODS", 0);
    CreateDirectoryA("RESOURCE\\IMAGES\\GOODS\\ISLANDS", 0);
    CreateDirectoryA("RESOURCE\\WORLDS", 0);
    const char *gstPath = "RESOURCE\\IMAGES\\GOODS\\ISLANDS\\TestIsle.gst";
    FILE *gst = fopen(gstPath, "w");
    SD1_CHECK(gst != 0);
    if (gst)
    {
        for (int i = 0; i < 100; ++i)
            fprintf(gst, "+Item0\n");
        fclose(gst);
    }
    SD1_CHECK_INT(WriteGoodsIdf("RESOURCE\\WORLDS\\goods.idf"), 1);

    PLAYER *player = (PLAYER *)calloc(1, sizeof(PLAYER));
    PLAYER *savedPlayer = g_playerShip;
    PLAYER *savedSelected = g_selectedShip;
    g_playerShip = player;
    g_selectedShip = player;
    strcpy(player->m_profile.m_location.m_name, "TestIsle");
    ENGINE_CONFIG *config = (ENGINE_CONFIG *)calloc(1, sizeof(ENGINE_CONFIG));
    strcpy(config->language, "English");
    ENGINE_CONFIG *savedConfig = g_gameInfo;
    g_gameInfo = config;
    WORLD_DATA *savedWorld = g_worldData;
    WORLD_DATA *world = (WORLD_DATA *)calloc(1, sizeof(WORLD_DATA));
    g_worldData = world;
    TWN_REGION_ENTRY *savedRegion = g_regionEntry;
    TWN_REGION_ENTRY *region = (TWN_REGION_ENTRY *)calloc(1, sizeof(TWN_REGION_ENTRY));
    g_regionEntry = region;
    FakeApi2D api2d;
    API2D *savedRenderer = g_renderer;
    g_renderer = &api2d;
    dword savedTrackedCount = g_trackedSurfaceCount;
    g_trackedSurfaceCount = 0;
    int savedGold = 0;
    int *savedGoldPtr = g_goldPtr;
    g_goldPtr = &savedGold;
    TWN_TRADE *trade = (TWN_TRADE *)calloc(1, sizeof(TWN_TRADE));
    trade->GenerateGoods(0, 2020, 10, 10);
    SD1_CHECK_INT(trade->m_goodsCount, 1);
    SD1_CHECK_INT(trade->m_goods[0].m_state, 1);
    free(trade);
    g_goldPtr = savedGoldPtr;
    g_trackedSurfaceCount = savedTrackedCount;
    g_renderer = savedRenderer;
    g_regionEntry = savedRegion;
    free(region);
    g_worldData = savedWorld;
    free(world);
    g_gameInfo = savedConfig;
    free(config);
    g_playerShip = savedPlayer;
    g_selectedShip = savedSelected;
    free(player);
    DeleteFileA(gstPath);
    DeleteFileA("RESOURCE\\WORLDS\\goods.idf");
    RemoveDirectoryA("RESOURCE\\IMAGES\\GOODS\\ISLANDS");
    RemoveDirectoryA("RESOURCE\\IMAGES\\GOODS");
    RemoveDirectoryA("RESOURCE\\IMAGES");
    RemoveDirectoryA("RESOURCE\\WORLDS");
    RemoveDirectoryA("RESOURCE");
    SetCurrentDirectoryA(savedDir);
    RemoveDirectoryA(workDir);
}

SD1_TEST(group8_town_shipyard_apply_repair_clamps_rig_rows)
{
    PLAYER *ship = (PLAYER *)calloc(1, sizeof(PLAYER));
    PLAYER *player = (PLAYER *)calloc(1, sizeof(PLAYER));
    PLAYER *savedPlayer = g_playerShip;
    PLAYER *savedSelected = g_selectedShip;
    g_playerShip = player;
    g_selectedShip = ship;
    ship->m_rig.m_maxRig = PLAYER_RIG_DAMAGE_COUNT + 4;
    for (int i = 0; i < PLAYER_RIG_DAMAGE_COUNT; ++i)
        ship->m_rig.m_rigDamage[i] = 1;
    for (int j = 0; j < 4; ++j)
        ship->m_block.m_stats[j] = 0x7FFFFFFF;
    int savedGoldValue = 1000;
    int *savedGoldPtr = g_goldPtr;
    g_goldPtr = &savedGoldValue;
    int savedShipIndex = g_shipIndex;
    g_shipIndex = -1;
    WORLD_DATA *savedWorld = g_worldData;
    WORLD_DATA *world = (WORLD_DATA *)calloc(1, sizeof(WORLD_DATA));
    g_worldData = world;
    TWN_SHIPYARD *yard = (TWN_SHIPYARD *)calloc(1, sizeof(TWN_SHIPYARD));
    yard->m_editHullSum = (CEdit *)calloc(1, sizeof(CEdit));
    yard->m_editRigSum = (CEdit *)calloc(1, sizeof(CEdit));
    yard->m_editHull = (CEdit *)calloc(1, sizeof(CEdit));
    yard->m_editRig = (CEdit *)calloc(1, sizeof(CEdit));
    yard->m_editSumma = (CEdit *)calloc(1, sizeof(CEdit));
    yard->m_editDamages = (CEdit *)calloc(1, sizeof(CEdit));
    yard->m_editHelp2 = (CEdit *)calloc(1, sizeof(CEdit));
    yard->m_hullBase = 100;
    yard->m_hullTarget = 100;
    yard->m_rigBase = 0;
    yard->m_rigTarget = 100;
    yard->ApplyRepair();
    SD1_CHECK_INT(ship->m_block.m_stats[0], 0x7FFFFFFF);
    SD1_CHECK_INT(ship->m_block.m_stats[1], 0x7FFFFFFF);
    SD1_CHECK_INT(ship->m_block.m_stats[2], 0x7FFFFFFF);
    SD1_CHECK_INT(ship->m_block.m_stats[3], 0x7FFFFFFF);
    free(yard->m_editHullSum);
    free(yard->m_editRigSum);
    free(yard->m_editHull);
    free(yard->m_editRig);
    free(yard->m_editSumma);
    free(yard->m_editDamages);
    free(yard->m_editHelp2);
    free(yard);
    g_worldData = savedWorld;
    free(world);
    g_shipIndex = savedShipIndex;
    g_goldPtr = savedGoldPtr;
    g_playerShip = savedPlayer;
    g_selectedShip = savedSelected;
    free(ship);
    free(player);
}

SD1_TEST(group8_town_shipyard_update_cost_handles_no_ship_index)
{
    WORLD_DATA *savedWorld = g_worldData;
    WORLD_DATA *world = (WORLD_DATA *)calloc(1, sizeof(WORLD_DATA));
    world->m_shipCount = 0;
    GAME_SHIP *staleShip = &world->m_ships[0] - 1;
    memset(staleShip, 0, sizeof(GAME_SHIP));
    staleShip->m_sellprice = 5000;
    staleShip->m_buyprice = 6000;
    staleShip->m_capacity = 999;
    g_worldData = world;
    int savedShipIndex = g_shipIndex;
    g_shipIndex = -1;
    dword savedRegionFlags = g_regionFlags;
    g_regionFlags = 0;
    TWN_SHIPYARD *yard = (TWN_SHIPYARD *)calloc(1, sizeof(TWN_SHIPYARD));
    yard->m_editHullSum = (CEdit *)calloc(1, sizeof(CEdit));
    yard->m_editRigSum = (CEdit *)calloc(1, sizeof(CEdit));
    yard->m_editHull = (CEdit *)calloc(1, sizeof(CEdit));
    yard->m_editRig = (CEdit *)calloc(1, sizeof(CEdit));
    yard->UpdateCost();
    SD1_CHECK_INT(yard->m_shipValue, 0);
    SD1_CHECK_INT(yard->m_hullRepairAllCost, 0);
    SD1_CHECK_INT(yard->m_rigRepairAllCost, 0);
    free(yard->m_editHullSum);
    free(yard->m_editRigSum);
    free(yard->m_editHull);
    free(yard->m_editRig);
    free(yard);
    g_shipIndex = savedShipIndex;
    g_regionFlags = savedRegionFlags;
    g_worldData = savedWorld;
    free(world);
}

SD1_TEST(group8_town_loaders_close_handle_and_cap_at_capacity)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group8_town_loader_dir";
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(testDirectory, 0);
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\WORLDS", 0);

    static Sd1IdfRecord cannons[WORLD_CANNON_CAPACITY + 1];
    memset(cannons, 0, sizeof(cannons));
    for (int cannonIndex = 0; cannonIndex < (int)(WORLD_CANNON_CAPACITY + 1); ++cannonIndex)
    {
        cannons[cannonIndex].fieldCount = 1;
        cannons[cannonIndex].names[0] = "name";
        cannons[cannonIndex].values[0] = "Gun";
    }
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\cannons.idf", cannons, WORLD_CANNON_CAPACITY), 1);
    WORLD_DATA *data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadCannons(), WORLD_CANNON_CAPACITY);
    SD1_CHECK_INT(data->m_cannonCount, WORLD_CANNON_CAPACITY);
    SD1_CHECK(data->m_idf.m_hFile == 0);
    delete data;

    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\cannons.idf", cannons, WORLD_CANNON_CAPACITY + 1), 1);
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadCannons(), WORLD_CANNON_CAPACITY);
    SD1_CHECK_INT(data->m_cannonCount, WORLD_CANNON_CAPACITY);
    SD1_CHECK(data->m_idf.m_hFile == 0);
    delete data;

    static Sd1IdfRecord nations[WORLD_NATION_CAPACITY + 1];
    memset(nations, 0, sizeof(nations));
    for (int nationIndex = 0; nationIndex < (int)(WORLD_NATION_CAPACITY + 1); ++nationIndex)
    {
        nations[nationIndex].fieldCount = 1;
        nations[nationIndex].names[0] = "name";
        nations[nationIndex].values[0] = "Eng";
    }
    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\nations.idf", nations, WORLD_NATION_CAPACITY), 1);
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadNations(), WORLD_NATION_CAPACITY);
    SD1_CHECK_INT(data->m_nationCount, WORLD_NATION_CAPACITY);
    SD1_CHECK(data->m_idf.m_hFile == 0);
    delete data;

    SD1_CHECK_INT(Sd1WriteIdfFile("RESOURCE\\WORLDS\\nations.idf", nations, WORLD_NATION_CAPACITY + 1), 1);
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadNations(), WORLD_NATION_CAPACITY);
    SD1_CHECK_INT(data->m_nationCount, WORLD_NATION_CAPACITY);
    SD1_CHECK(data->m_idf.m_hFile == 0);
    delete data;

    DeleteFileA("RESOURCE\\WORLDS\\cannons.idf");
    DeleteFileA("RESOURCE\\WORLDS\\nations.idf");
    SetCurrentDirectoryA(originalDirectory);
}

SD1_TEST(group8_town_trade_handles_no_ship_index)
{
    WORLD_DATA *savedWorld = g_worldData;
    WORLD_DATA *world = (WORLD_DATA *)calloc(1, sizeof(WORLD_DATA));
    world->m_shipCount = 1;
    GAME_SHIP *staleShip = &world->m_ships[0] - 1;
    memset(staleShip, 0, sizeof(GAME_SHIP));
    staleShip->m_capacity = 999;
    g_worldData = world;
    int savedShipIndex = g_shipIndex;
    g_shipIndex = -1;
    PLAYER *ship = (PLAYER *)calloc(1, sizeof(PLAYER));
    PLAYER *savedPlayer = g_playerShip;
    PLAYER *savedSelected = g_selectedShip;
    g_playerShip = ship;
    g_selectedShip = ship;
    TWN_REGION_ENTRY *savedRegion = g_regionEntry;
    TWN_REGION_ENTRY *region = (TWN_REGION_ENTRY *)calloc(1, sizeof(TWN_REGION_ENTRY));
    g_regionEntry = region;
    int savedGoldValue = 1000;
    int *savedGoldPtr = g_goldPtr;
    g_goldPtr = &savedGoldValue;
    API2D *savedRenderer = g_renderer;
    FakeApi2D api2d;
    g_renderer = &api2d;
    FONT *savedFont = g_townFont;
    FONT *font = (FONT *)calloc(1, sizeof(FONT));
    FakeVapi fontApi;
    font->m_api = &fontApi;
    font->m_hdc = CreateCompatibleDC(0);
    font->m_scale = 1.0f;
    font->m_tail.m_fontCount = 0;
    g_townFont = font;

    CEdit *edit = new CEdit;
    edit->m_enabled = 0;
    CButton *left = new CButton(&api2d);
    left->m_enabled = 0;
    CButton *right = new CButton(&api2d);
    right->m_enabled = 0;
    void *tradeStorage = calloc(1, sizeof(TWN_TRADE));
    TWN_TRADE *trade = new (tradeStorage) TWN_TRADE;
    trade->m_tradeMode = 0;
    trade->m_selectedRow = 0;
    trade->m_goodsCount = 1;
    trade->m_goodsCount2 = 0;
    trade->m_goods[0].m_type = 0;
    trade->m_goods[0].m_weight = 1;
    trade->m_quantity = 10;
    trade->m_unitPrice = 5;
    trade->m_editHelp = edit;
    trade->m_slotLeft.widget = left;
    trade->m_slotRight.widget = right;
    trade->m_moneyFmt[0] = 0;
    trade->ChangeQuantity(0);
    SD1_CHECK_INT(trade->m_quantity, 0);
    SD1_CHECK_INT(trade->m_totalSum, 0);

    trade->~TWN_TRADE();
    free(tradeStorage);
    delete left;
    delete right;
    delete edit;
    if (font->m_tail.m_fontCount > 0)
        DeleteObject(font->m_fonts[0].font);
    if (font->m_hdc)
        DeleteDC(font->m_hdc);
    free(font);
    g_townFont = savedFont;
    g_renderer = savedRenderer;
    g_goldPtr = savedGoldPtr;
    g_regionEntry = savedRegion;
    free(region);
    g_selectedShip = savedSelected;
    g_playerShip = savedPlayer;
    free(ship);
    g_shipIndex = savedShipIndex;
    g_worldData = savedWorld;
    free(world);
}
