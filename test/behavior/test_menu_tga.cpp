#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "fake_api2d.h"
#include "pixel_convert.h"
#include "MENU/MENU_helpers.h"

SD1_TEST(save_surface_as_tga_converts_rows_bottom_up)
{
    word sourcePixels[8] = {0x1234, 0xABCD, 0xFFFF, 0xDEAD, 0x0000, 0x7FFF, 0x5555, 0xBEEF};
    FakeApi2D api;
    api.flipped = 0;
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

    word expected[6] = {
        ConvertRgb565ToRgb555(0x0000), ConvertRgb565ToRgb555(0x7FFF), ConvertRgb565ToRgb555(0x5555),
        ConvertRgb565ToRgb555(0x1234), ConvertRgb565ToRgb555(0xABCD), ConvertRgb565ToRgb555(0xFFFF)};
    for (int i = 0; i < 6; ++i)
        SD1_CHECK_INT(rowWords[i], expected[i]);
}
