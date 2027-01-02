#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "fake_api2d.h"
#include "idf_test_writer.h"
#include "MAP/MAP.h"

class MapTestApi2D : public FakeApi2D
{
public:
    int m_drawCount;
    int m_lastDrawImage;
    int m_loadCounter;
    RECT m_fixedRect;

    MapTestApi2D()
    {
        m_drawCount = 0;
        m_lastDrawImage = -1;
        m_loadCounter = 0;
        memset(&m_fixedRect, 0, sizeof(m_fixedRect));
    }

    virtual dword LoadSprite(const char *)
    {
        ++m_loadCounter;
        return (dword)(100 + m_loadCounter);
    }

    virtual dword GetSpriteRect(dword surface, RECT *rect)
    {
        if (surface < 8 && surfaces[surface].rect.right != 0)
        {
            if (rect)
                *rect = surfaces[surface].rect;
            return surfaces[surface].pitch;
        }
        if (rect)
            *rect = m_fixedRect;
        return 0;
    }

    virtual dword DrawSpriteBlend(dword, dword, dword image, RECT *, RECT *, dword)
    {
        ++m_drawCount;
        m_lastDrawImage = (int)image;
        return 0;
    }
};

static char g_group8MapSavedDir[MAX_PATH];

static void EnterMapWorkDir(const char *name)
{
    GetCurrentDirectoryA(MAX_PATH, g_group8MapSavedDir);
    char path[MAX_PATH];
    sprintf(path, "sd1_source\\BUILD\\behavior\\%s", name);
    CreateDirectoryA(path, 0);
    SetCurrentDirectoryA(path);
}

static void LeaveMapWorkDir(const char *name)
{
    SetCurrentDirectoryA(g_group8MapSavedDir);
    char path[MAX_PATH];
    sprintf(path, "sd1_source\\BUILD\\behavior\\%s", name);
    RemoveDirectoryA(path);
}

SD1_TEST(group8_map_idf_guards_and_cache_current_record)
{
    const char *path = "sd1_source\\BUILD\\behavior\\group8_map_idf.idf";
    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 2;
    records[0].names[0] = "name";
    records[0].values[0] = "Alpha";
    records[0].names[1] = "nation";
    records[0].values[1] = "1";
    records[1].fieldCount = 2;
    records[1].names[0] = "name";
    records[1].values[0] = "Beta";
    records[1].names[1] = "nation";
    records[1].values[1] = "2";
    SD1_CHECK_INT(Sd1WriteIdfFile(path, records, 2), 1);

    IDF idf;
    SD1_CHECK_INT(idf.Open("sd1_source\\BUILD\\behavior\\group8_map_missing.idf"), 0);
    SD1_CHECK(idf.m_hFile == 0);
    idf.Close();

    SD1_CHECK_INT(idf.Open(path), 1);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    SD1_CHECK_INT(idf.LoadRecord(2), 0);
    idf.m_cacheCount = 0;
    idf.m_cacheNext = 0;
    idf.m_cacheEnabled = 0;
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    idf.m_cacheEnabled = 1;
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_STR(idf.FindField(0, "name"), "Alpha");
    SD1_CHECK_STR(idf.FindField(1, "name"), "Beta");
    idf.Close();

    typedef BOOL(__stdcall * GetProcessHandleCountFn)(HANDLE, PDWORD);
    GetProcessHandleCountFn getHandleCount =
        (GetProcessHandleCountFn)GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount");
    DWORD before = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &before);
    for (int i = 0; i < 20; ++i)
        SD1_CHECK_INT(idf.Open(path), 1);
    DWORD after = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &after);
    if (getHandleCount)
        SD1_CHECK((int)(after - before) < 5);
    idf.Close();
    SD1_CHECK(idf.m_hFile == 0);
    DeleteFileA(path);
}

SD1_TEST(group8_map_get_point_scales_y_with_scale_y)
{
    EnterMapWorkDir("group8_map_path_work");
    char iniPath[MAX_PATH];
    GetCurrentDirectoryA(MAX_PATH, iniPath);
    strcat(iniPath, "\\test.ini");
    WritePrivateProfileStringA("Section", "point", "10,20", iniPath);
    LOCALIZED_PATH path("test.ini", 0, 0);
    int out[2];
    out[0] = 0;
    out[1] = 0;
    path.GetPoint("Section", "point", out, 2.0f, 4.0f);
    SD1_CHECK_INT(out[0], 20);
    SD1_CHECK_INT(out[1], 80);
    DeleteFileA(iniPath);
    LeaveMapWorkDir("group8_map_path_work");
}

SD1_TEST(group8_map_show_island_cell_uses_sprite_dimensions)
{
    MapTestApi2D api;
    dword sourcePixels[8];
    for (int i = 0; i < 8; ++i)
        sourcePixels[i] = 0x10223344u;
    dword destPixels[16 * 16];
    memset(destPixels, 0, sizeof(destPixels));
    api.surfaces[1].pixels = (byte *)sourcePixels;
    api.surfaces[1].rect.left = 0;
    api.surfaces[1].rect.top = 0;
    api.surfaces[1].rect.right = 4;
    api.surfaces[1].rect.bottom = 2;
    api.surfaces[2].pixels = (byte *)destPixels;
    api.surfaces[2].rect.left = 0;
    api.surfaces[2].rect.top = 0;
    api.surfaces[2].rect.right = 16;
    api.surfaces[2].rect.bottom = 16;
    g_api2d = &api;
    CMainMap *map = (CMainMap *)calloc(1, sizeof(CMainMap));
    map->m_mapOpenImage = 2;
    map->m_mapCloseRect.left = 0;
    map->m_mapCloseRect.top = 0;
    map->m_mapCloseRect.right = 16;
    map->m_mapCloseRect.bottom = 16;
    SD1_CHECK_INT(map->ShowIslandCell(2, 1, 1, 1), 1);
    SD1_CHECK_INT((int)(destPixels[0 * 16 + 3] >> 24), 0x10);
    SD1_CHECK_INT((int)(destPixels[1 * 16 + 3] >> 24), 0x10);
    SD1_CHECK_INT((int)(destPixels[3 * 16 + 0] >> 24), 0);
    free(map);
    g_api2d = 0;
}

SD1_TEST(group8_map_show_cell_uses_sprite_dimensions)
{
    MapTestApi2D api;
    dword sourcePixels[8];
    for (int i = 0; i < 8; ++i)
        sourcePixels[i] = 0x10223344u;
    dword destPixels[16 * 16];
    memset(destPixels, 0, sizeof(destPixels));
    api.surfaces[1].pixels = (byte *)sourcePixels;
    api.surfaces[1].rect.left = 0;
    api.surfaces[1].rect.top = 0;
    api.surfaces[1].rect.right = 4;
    api.surfaces[1].rect.bottom = 2;
    api.surfaces[2].pixels = (byte *)destPixels;
    api.surfaces[2].rect.left = 0;
    api.surfaces[2].rect.top = 0;
    api.surfaces[2].rect.right = 16;
    api.surfaces[2].rect.bottom = 16;
    g_mapCellWidth = 1;
    g_mapCellHeight = 1;
    g_api2d = &api;
    CMainMap *map = (CMainMap *)calloc(1, sizeof(CMainMap));
    map->m_mapOpenImage = 2;
    map->m_mapCloseRect.left = 0;
    map->m_mapCloseRect.top = 0;
    map->m_mapCloseRect.right = 16;
    map->m_mapCloseRect.bottom = 16;
    SD1_CHECK_INT(map->ShowCell(2, 0, 1, 1), 1);
    SD1_CHECK_INT((int)(destPixels[1 * 16 + 4] >> 24), 0x10);
    SD1_CHECK_INT((int)(destPixels[0 * 16 + 4] >> 24), 0x10);
    SD1_CHECK_INT((int)(destPixels[3 * 16 + 1] >> 24), 0);
    free(map);
    g_api2d = 0;
}

SD1_TEST(group8_map_load_flags_sets_default_missing_and_draw_guards_zero)
{
    MapTestApi2D api;
    api.m_fixedRect.left = 0;
    api.m_fixedRect.top = 0;
    api.m_fixedRect.right = 32;
    api.m_fixedRect.bottom = 32;
    g_blitApi2d = &api;
    g_api2d = &api;
    g_surfaceCount = 0;
    memset(g_surfaceNames, 0, sizeof(g_surfaceNames));
    memset(g_flagCounts, 0, sizeof(g_flagCounts));
    memset(g_flagTextures, 0, sizeof(g_flagTextures));
    memset(g_flagMissing, 0, sizeof(g_flagMissing));
    CMainMap *map = (CMainMap *)calloc(1, sizeof(CMainMap));
    map->LoadFlags();
    for (int i = 0; i < MAP_FLAG_TYPE_COUNT; ++i)
        SD1_CHECK_INT(g_flagMissing[i], MAP_FLAG_FRAME_COUNT);

    g_flagMissing[0] = 0;
    g_flagMissing[1] = MAP_FLAG_FRAME_COUNT;
    g_flagCounts[1] = 0x400;
    g_flagTextures[1][4] = 7;
    map->m_islandCount = 2;
    map->m_islands[0].active = 1;
    map->m_islands[0].nation = 0;
    map->m_islands[0].flagX = 1;
    map->m_islands[0].flagY = 1;
    map->m_islands[1].active = 1;
    map->m_islands[1].nation = 1;
    map->m_islands[1].flagX = 2;
    map->m_islands[1].flagY = 2;
    map->m_mapRect.left = 0;
    map->m_mapRect.top = 0;
    map->m_mapRect.right = 32;
    map->m_mapRect.bottom = 32;
    map->m_mapCloseImage = 3;
    g_flagTextures[0][0] = 5;
    api.m_drawCount = 0;
    api.m_lastDrawImage = -1;
    map->DrawIslandsFlags();
    SD1_CHECK_INT(api.m_drawCount, 2);
    SD1_CHECK_INT(api.m_lastDrawImage, 7);
    free(map);
    g_blitApi2d = 0;
    g_api2d = 0;
}
