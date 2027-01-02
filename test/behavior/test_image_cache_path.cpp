#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "ui_globals.h"

SD1_TEST(surface_path_cache_copy_clamps_long_path_and_preserves_short_path)
{
    char rows[2][UI_SURFACE_PATH_CAPACITY];
    memset(rows, 0, sizeof(rows));
    memset(rows[1], 'Q', UI_SURFACE_PATH_CAPACITY);

    char longPath[201];
    for (int i = 0; i < 200; ++i)
        longPath[i] = (char)('a' + i % 26);
    longPath[200] = 0;

    CopySurfacePath(rows[0], longPath);
    SD1_CHECK_INT((int)strlen(rows[0]), UI_SURFACE_PATH_CAPACITY - 1);
    SD1_CHECK_INT((unsigned char)rows[0][UI_SURFACE_PATH_CAPACITY - 1], 0);
    SD1_CHECK_INT((unsigned char)rows[1][0], (unsigned char)'Q');

    memset(rows[0], 'Z', sizeof(rows[0]));
    CopySurfacePath(rows[0], "short.tga");
    SD1_CHECK_STR(rows[0], "short.tga");
    SD1_CHECK_INT((unsigned char)rows[0][UI_SURFACE_PATH_CAPACITY - 1], 0);
}
