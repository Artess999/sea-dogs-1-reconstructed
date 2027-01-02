#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "fake_api2d.h"
#include "pixel_convert.h"
#include "MENU/MENU_helpers.h"

typedef BOOL (__stdcall *GetProcessHandleCountFn)(HANDLE, PDWORD);

static void runSurfaceSaveTest(dword flipped, bool converted)
{
    word sourcePixels[8] = {0x1234, 0xABCD, 0xFFFF, 0xDEAD, 0x0000, 0x7FFF, 0x5555, 0xBEEF};
    FakeApi2D api;
    api.flipped = flipped;
    api.lockFails = 0;
    api.surfaces[0].pixels = (byte *)sourcePixels;
    api.surfaces[0].pitch = 8;
    api.surfaces[0].rect.left = 0;
    api.surfaces[0].rect.top = 0;
    api.surfaces[0].rect.right = 3;
    api.surfaces[0].rect.bottom = 2;
    g_helperApi2d = &api;

    const char *path = "sd1_source\\BUILD\\behavior\\tga_behavior.tga";
    remove(path);
    SaveSurfaceAsTga(0, path);

    FILE *stream = fopen(path, "rb");
    SD1_CHECK(stream != 0);
    if (!stream)
        return;
    MENU_TGA_HEADER header;
    SD1_CHECK_INT(fread(&header, sizeof(header), 1, stream), 1);
    SD1_CHECK_INT(header.imageType, 2);
    SD1_CHECK_INT(header.width, 3);
    SD1_CHECK_INT(header.height, 2);
    SD1_CHECK_INT(header.pixelDepth, 16);
    word rowWords[6];
    SD1_CHECK_INT(fread(rowWords, sizeof(rowWords), 1, stream), 1);
    fclose(stream);
    remove(path);

    word expected[6];
    if (converted)
    {
        word convertedWords[6] = {
            ConvertRgb565ToRgb555(0x0000), ConvertRgb565ToRgb555(0x7FFF), ConvertRgb565ToRgb555(0x5555),
            ConvertRgb565ToRgb555(0x1234), ConvertRgb565ToRgb555(0xABCD), ConvertRgb565ToRgb555(0xFFFF)};
        for (int i = 0; i < 6; ++i)
            expected[i] = convertedWords[i];
    }
    else
    {
        word rawWords[6] = {0x0000, 0x7FFF, 0x5555, 0x1234, 0xABCD, 0xFFFF};
        for (int i = 0; i < 6; ++i)
            expected[i] = rawWords[i];
    }
    for (int i = 0; i < 6; ++i)
        SD1_CHECK_INT(rowWords[i], expected[i]);
}

SD1_TEST(save_surface_as_tga_copies_unflipped_rows_bottom_up)
{
    runSurfaceSaveTest(0, false);
}

SD1_TEST(save_surface_as_tga_converts_flipped_rows_bottom_up)
{
    runSurfaceSaveTest(1, true);
}

SD1_TEST(load_image_cached_clamps_long_path_and_preserves_short_path)
{
    FakeApi2D api;
    g_helperApi2d = &api;
    g_trackedSurfaceCount = 0;
    memset(g_surfacePathCache, 0, sizeof(g_surfacePathCache));
    memset(g_surfacePathCache[1], 'Q', UI_SURFACE_PATH_CAPACITY);

    char longName[201];
    for (int i = 0; i < 200; ++i)
        longName[i] = (char)('a' + i % 26);
    longName[200] = 0;

    SD1_CHECK(LoadImageCached(longName, "") >= 0);
    SD1_CHECK_INT(g_trackedSurfaceCount, 1);
    SD1_CHECK_INT((int)strlen(g_surfacePathCache[0]), UI_SURFACE_PATH_CAPACITY - 1);
    SD1_CHECK_INT((unsigned char)g_surfacePathCache[0][UI_SURFACE_PATH_CAPACITY - 1], 0);
    SD1_CHECK_INT((unsigned char)g_surfacePathCache[1][0], (unsigned char)'Q');

    g_trackedSurfaceCount = 0;
    SD1_CHECK(LoadImageCached("short.tga", "") >= 0);
    SD1_CHECK_STR(g_surfacePathCache[0], "short.tga");
}

SD1_TEST(save_surface_as_tga_closes_file_on_lock_failure)
{
    word sourcePixels[8] = {0};
    FakeApi2D api;
    api.flipped = 0;
    api.lockFails = 1;
    api.surfaces[0].pixels = (byte *)sourcePixels;
    api.surfaces[0].pitch = 8;
    api.surfaces[0].rect.right = 3;
    api.surfaces[0].rect.bottom = 2;
    g_helperApi2d = &api;
    const char *path = "sd1_source\\BUILD\\behavior\\tga_lock_fail.tga";
    GetProcessHandleCountFn getHandleCount = (GetProcessHandleCountFn)GetProcAddress(
        GetModuleHandleA("kernel32.dll"), "GetProcessHandleCount");
    DWORD before = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &before);
    for (int i = 0; i < 20; ++i)
        SaveSurfaceAsTga(0, path);
    DWORD after = 0;
    if (getHandleCount)
        getHandleCount(GetCurrentProcess(), &after);
    if (getHandleCount)
        SD1_CHECK(after - before < 5);
    remove(path);
}
