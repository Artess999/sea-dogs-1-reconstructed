#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "fake_api2d.h"
#include "engine_config.h"
#include "ui_globals.h"
#include "idf_test_writer.h"
#include "group1_test_helpers.h"
#include "MAP/MAP.h"

class Group9MapFontApi2D : public FakeApi2D
{
public:
    HDC m_dc;
    Group9MapFontApi2D() : m_dc(CreateCompatibleDC(0)) {}
    ~Group9MapFontApi2D()
    {
        if (m_dc)
            DeleteDC(m_dc);
    }
    virtual HDC GetSpriteDC(dword) { return m_dc; }
};

class Group9MapFontApi : public FakeVapi
{
public:
    API2D *m_api2d;
    Group9MapFontApi() : m_api2d(0) {}
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 1)
            return m_api2d;
        return 0;
    }
};

SD1_TEST(group9_map_font_ctor_destructor_and_glyph_bounds)
{
    FONT *font = new FONT(0, 0);
    SD1_CHECK_INT(font->m_surface, -1);
    SD1_CHECK(font->m_hdc == 0);
    SD1_CHECK_INT(font->unk_18, 0);
    SD1_CHECK_INT(font->unk_1C, 0);
    SD1_CHECK_INT(font->unk_20, 0);
    SD1_CHECK_INT(font->GetFont((char *)"Group9MapFace", 10), INVALID_FONT);
    font->BlendSurfaces(0, 0);
    RECT sourceRect = {0, 0, 1, 1};
    RECT destRect = {0, 0, 1, 1};
    font->ClipBlit(0, &sourceRect, &destRect);
    delete font;

    Group9MapFontApi api;
    Group9MapFontApi2D api2d;
    api.m_api2d = &api2d;
    FONT *active = new FONT(&api, &api2d);
    active->m_tail.m_fontCount = 0;
    active->m_scale = 1.0f;
    active->m_fonts[0].unk_D08 = 0x12345678;
    for (int spillCode = FONT_GLYPH_COUNT; spillCode < FONT_CHAR_COUNT; ++spillCode)
        active->SetGlyphWidth(0, spillCode, 0x7BADu);
    int fontId = active->GetFont((char *)"Group9MapFace", 10);
    SD1_CHECK_INT(fontId, 0);
    SD1_CHECK_INT(active->m_fonts[0].unk_D08, 0x12345678);
    int expectedWidth = 0;
    for (int code = FONT_GLYPH_COUNT; code < FONT_CHAR_COUNT; ++code)
    {
        unsigned int glyphWidth = active->GetGlyphWidth(fontId, code);
        SD1_CHECK(glyphWidth > 0);
        SD1_CHECK(glyphWidth != 0x7BADu);
        expectedWidth += (int)glyphWidth;
    }
    int spillWidth = -1;
    active->MeasureFont(fontId, "\xFB\xFC\xFD\xFE\xFF", &spillWidth, 0);
    SD1_CHECK_INT(spillWidth, expectedWidth >> 1);
    SD1_CHECK_INT(active->MeasureFont(-1, "text", 0, 0), 0);
    for (int i = 0; i < FONT_CAPACITY; ++i)
    {
        active->m_fonts[i].height = 0;
        active->m_fonts[i].faceName[0] = 0;
    }
    active->m_tail.m_fontCount = FONT_CAPACITY;
    SD1_CHECK_INT(active->GetFont((char *)"AnotherFace", 10), INVALID_FONT);
    active->m_tail.m_fontCount = 0;
    delete active;
}

SD1_TEST(group9_map_load_anchors_is_bounded)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("map_group9", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("RESOURCE\\INI");
    const char *iniPath = "RESOURCE\\INI\\mapparam.ini";
    WritePrivateProfileStringA("Anchors", "numanchors", "500", iniPath);
    char key[32];
    for (int i = 0; i < MAP_ANCHOR_CAPACITY; ++i)
    {
        sprintf(key, "anchor%d", i);
        WritePrivateProfileStringA("Anchors", key, "1,\"2.0,3.0\"", iniPath);
    }
    ENGINE_CONFIG config;
    memset(&config, 0, sizeof(config));
    strcpy(config.language, "English");
    ENGINE_CONFIG *oldConfig = g_gameInfo;
    g_gameInfo = &config;
    CMainMap *map = (CMainMap *)calloc(1, sizeof(CMainMap));
    map->LoadAnchors();
    SD1_CHECK_INT(map->m_anchorCount, MAP_ANCHOR_CAPACITY);
    free(map);
    g_gameInfo = oldConfig;
}

SD1_TEST(group9_map_world_loaders_are_bounded)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("map_world_group9", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("RESOURCE\\WORLDS");

    Sd1IdfRecord cannons[1];
    memset(cannons, 0, sizeof(cannons));
    cannons[0].fieldCount = 4;
    cannons[0].names[0] = "name";
    cannons[0].values[0] = "Gun";
    cannons[0].names[1] = "firerange";
    cannons[0].values[1] = "12.5";
    cannons[0].names[2] = "params";
    cannons[0].values[2] = "1,2";
    cannons[0].names[3] = "filename";
    cannons[0].values[3] = "gun";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\cannons.idf", cannons, 1));
    WORLD_DATA *data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadCannons(), 1);
    SD1_CHECK_NEAR(data->m_cannons[0].m_firerange, 12.5f, 0.0001f);
    SD1_CHECK_INT(data->m_cannons[0].m_params[4], 0);
    SD1_CHECK_INT(data->m_cannons[0].unk_54, 0);
    delete data;

    static Sd1IdfRecord manyCannons[WORLD_CANNON_CAPACITY + 8];
    memset(manyCannons, 0, sizeof(manyCannons));
    for (int i = 0; i < (int)(WORLD_CANNON_CAPACITY + 8); ++i)
    {
        manyCannons[i].fieldCount = 1;
        manyCannons[i].names[0] = "name";
        manyCannons[i].values[0] = "Gun";
    }
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\cannons.idf", manyCannons, WORLD_CANNON_CAPACITY + 8));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadCannons(), WORLD_CANNON_CAPACITY);
    SD1_CHECK_INT(data->m_cannonCount, WORLD_CANNON_CAPACITY);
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
    SD1_CHECK_INT(data->m_nations[0].m_filename[0], 0);
    delete data;

    Sd1IdfRecord island[1];
    memset(island, 0, sizeof(island));
    island[0].fieldCount = 2;
    island[0].names[0] = "name";
    island[0].values[0] = "Island";
    island[0].names[1] = "map_cell";
    island[0].values[1] = "10,20,30";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\islands_x.idf", island, 1));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadIslands(), 1);
    SD1_CHECK_INT(data->m_islands[0].m_mapCell, 10);
    SD1_CHECK_INT(data->m_islands[0].unk_114, 20);
    SD1_CHECK_INT(data->m_islands[0].unk_118, 30);
    delete data;
}

SD1_TEST(group9_map_world_loaders_close_idf_at_capacity)
{
    char tempDir[MAX_PATH];
    Group1MakeTempDir("map_world_capacity", tempDir, sizeof(tempDir));
    Group1Cwd cwd;
    cwd.ChangeTo(tempDir);
    Group1EnsureDir("RESOURCE\\WORLDS");

    static Sd1IdfRecord nations[WORLD_NATION_CAPACITY + 1];
    memset(nations, 0, sizeof(nations));
    for (int nationIndex = 0; nationIndex < (int)(WORLD_NATION_CAPACITY + 1); ++nationIndex)
    {
        nations[nationIndex].fieldCount = 1;
        nations[nationIndex].names[0] = "name";
        nations[nationIndex].values[0] = "Eng";
    }
    Sd1IdfRecord island[1];
    memset(island, 0, sizeof(island));
    island[0].fieldCount = 1;
    island[0].names[0] = "name";
    island[0].values[0] = "Island";
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\islands_x.idf", island, 1));
    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\nations.idf", nations, WORLD_NATION_CAPACITY));

    WORLD_DATA *data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadNations(), WORLD_NATION_CAPACITY);
    SD1_CHECK_INT(data->m_nationCount, WORLD_NATION_CAPACITY);
    SD1_CHECK(data->m_idf.m_hFile == 0);
    SD1_CHECK_INT(data->LoadIslands(), 1);
    SD1_CHECK_INT(data->m_islandCount, 1);
    SD1_CHECK(data->m_idf.m_hFile == 0);
    delete data;

    SD1_CHECK(Sd1WriteIdfFile("RESOURCE\\WORLDS\\nations.idf", nations, WORLD_NATION_CAPACITY + 1));
    data = new WORLD_DATA;
    SD1_CHECK_INT(data->LoadNations(), WORLD_NATION_CAPACITY);
    SD1_CHECK_INT(data->m_nationCount, WORLD_NATION_CAPACITY);
    SD1_CHECK(data->m_idf.m_hFile == 0);
    delete data;
}
