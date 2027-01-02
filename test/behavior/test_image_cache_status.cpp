#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "STATUS/STATUS.h"
#include "fake_api2d.h"

extern API2D *g_api2dGlobal;
extern int g_surfaceCount;
extern char g_cacheNames[UI_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];

SD1_TEST(load_cached_image_clamps_long_key_and_preserves_short_key)
{
    FakeApi2D api;
    g_api2dGlobal = &api;
    g_surfaceCount = 0;
    memset(g_cacheNames, 0, sizeof(g_cacheNames));
    memset(g_cacheNames[1], 'Q', UI_SURFACE_PATH_CAPACITY);

    char longName[201];
    for (int i = 0; i < 200; ++i)
        longName[i] = (char)('a' + i % 26);
    longName[200] = 0;

    SD1_CHECK(LoadCachedImage(longName, "") >= 0);
    SD1_CHECK_INT(g_surfaceCount, 1);
    SD1_CHECK_INT((int)strlen(g_cacheNames[0]), UI_SURFACE_PATH_CAPACITY - 1);
    SD1_CHECK_INT((unsigned char)g_cacheNames[0][UI_SURFACE_PATH_CAPACITY - 1], 0);
    SD1_CHECK_INT((unsigned char)g_cacheNames[1][0], (unsigned char)'Q');

    g_surfaceCount = 0;
    SD1_CHECK(LoadCachedImage("short.tga", "") >= 0);
    SD1_CHECK_STR(g_cacheNames[0], "short.tga");
}
