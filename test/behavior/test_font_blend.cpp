#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "font.h"
#include "fake_api2d.h"

static FakeApi2D g_fakeApi;

static word readWord(const byte *base, dword pitch, int row, int column)
{
    const byte *address = base + row * pitch + column * 2;
    return (word)(address[0] | (address[1] << 8));
}

static void takePixelChannel(word pixel, bool rgb565, int channel, unsigned int &value, unsigned int &shift, unsigned int &mask)
{
    if (channel == 0)
    {
        value = pixel & 0x001F;
        shift = 0;
        mask = 0x001F;
    }
    else if (channel == 1)
    {
        mask = rgb565 ? 0x003F : 0x001F;
        value = (pixel >> 5) & mask;
        shift = 5;
    }
    else
    {
        value = (pixel >> (rgb565 ? 11 : 10)) & 0x001F;
        shift = rgb565 ? 11 : 10;
        mask = 0x001F;
    }
}

static word expectedBlendPixel(word topLeft, word topRight, word bottomLeft, word bottomRight, word fillColor,
                               bool rgb565)
{
    if ((topLeft | topRight | bottomLeft | bottomRight) == 0)
        return 0;
    if (topLeft == 0)
        topLeft = fillColor;
    if (topRight == 0)
        topRight = fillColor;
    if (bottomLeft == 0)
        bottomLeft = fillColor;
    if (bottomRight == 0)
        bottomRight = fillColor;
    word pixels[4];
    pixels[0] = topLeft;
    pixels[1] = topRight;
    pixels[2] = bottomLeft;
    pixels[3] = bottomRight;
    unsigned int result = 0;
    for (int channel = 0; channel < 3; ++channel)
    {
        unsigned int sum = 0;
        unsigned int shift = 0;
        unsigned int mask = 0;
        for (int i = 0; i < 4; ++i)
        {
            unsigned int value = 0;
            unsigned int channelShift = 0;
            unsigned int channelMask = 0;
            takePixelChannel(pixels[i], rgb565, channel, value, channelShift, channelMask);
            sum += value;
            shift = channelShift;
            mask = channelMask;
        }
        result |= ((sum >> 2) & mask) << shift;
    }
    return (word)result;
}

static word expectedFillColor(int avgR, int avgG, int avgB, bool rgb565)
{
    word red = (word)(avgR >> 3);
    word green = (word)((rgb565 ? (avgG >> 2) : (avgG >> 3)) & (rgb565 ? 0x3F : 0x1F));
    word blue = (word)(avgB >> 3);
    if (rgb565)
        return (word)((red << 11) | (green << 5) | blue);
    return (word)((red << 10) | (green << 5) | blue);
}

static void runSurfaceBlendTest(bool flipped, int hasAvg)
{
    const int destWidth = 2;
    const int destHeight = 2;
    const int sourceWidthPixels = destWidth * 2;
    const int sourceHeight = destHeight * 2;
    const dword sourcePitch = sourceWidthPixels * 2 + 4;
    const dword destPitch = destWidth * 2 + 4;
    byte *source = (byte *)calloc(sourceHeight * sourcePitch, 1);
    byte *dest = (byte *)malloc(destHeight * destPitch);
    memset(dest, 0xAA, destHeight * destPitch);

    word values[4][4] = {
        {0x0000, 0x001F, 0x7FFF, 0x0000},
        {0x03E0, 0x0000, 0x0210, 0x0000},
        {0x7C00, 0x0000, 0x0000, 0x001F},
        {0x0000, 0x0000, 0x0000, 0x0000}
    };
    for (int fillRow = 0; fillRow < sourceHeight; ++fillRow)
    {
        for (int fillColumn = 0; fillColumn < sourceWidthPixels; ++fillColumn)
        {
            word value = values[fillRow][fillColumn];
            byte *address = source + fillRow * sourcePitch + fillColumn * 2;
            address[0] = (byte)(value & 0xFF);
            address[1] = (byte)(value >> 8);
        }
        for (dword fillPad = sourceWidthPixels * 2; fillPad < sourcePitch; ++fillPad)
            source[fillRow * sourcePitch + fillPad] = 0xEE;
    }

    g_fakeApi.flipped = flipped ? 1 : 0;
    g_fakeApi.surfaces[0].pixels = source;
    g_fakeApi.surfaces[0].pitch = sourcePitch;
    g_fakeApi.surfaces[0].rect.left = 0;
    g_fakeApi.surfaces[0].rect.top = 0;
    g_fakeApi.surfaces[0].rect.right = sourceWidthPixels;
    g_fakeApi.surfaces[0].rect.bottom = sourceHeight;
    g_fakeApi.surfaces[1].pixels = dest;
    g_fakeApi.surfaces[1].pitch = destPitch;
    g_fakeApi.surfaces[1].rect.left = 0;
    g_fakeApi.surfaces[1].rect.top = 0;
    g_fakeApi.surfaces[1].rect.right = destWidth;
    g_fakeApi.surfaces[1].rect.bottom = destHeight;

    FONT *font = (FONT *)calloc(1, sizeof(FONT));
    font->m_api2d = &g_fakeApi;
    font->m_hasAvg = hasAvg;
    font->m_avgR = 160;
    font->m_avgG = 129;
    font->m_avgB = 95;
    font->BlendSurfaces(1, 0);

    bool rgb565 = flipped;
    word fillColor = hasAvg ? expectedFillColor(160, 129, 95, rgb565) : 0;
    if (hasAvg)
        SD1_CHECK_INT(fillColor, rgb565 ? 0xA40B : 0x520B);
    for (int outRow = 0; outRow < destHeight; ++outRow)
    {
        for (int outColumn = 0; outColumn < destWidth; ++outColumn)
        {
            word topLeft = readWord(source, sourcePitch, outRow * 2, outColumn * 2);
            word topRight = readWord(source, sourcePitch, outRow * 2, outColumn * 2 + 1);
            word bottomLeft = readWord(source, sourcePitch, outRow * 2 + 1, outColumn * 2);
            word bottomRight = readWord(source, sourcePitch, outRow * 2 + 1, outColumn * 2 + 1);
            word expected = expectedBlendPixel(topLeft, topRight, bottomLeft, bottomRight, fillColor, rgb565);
            word actual = readWord(dest, destPitch, outRow, outColumn);
            SD1_CHECK_INT(actual, expected);
        }
        for (dword outPad = destWidth * 2; outPad < destPitch; ++outPad)
            SD1_CHECK_INT(dest[outRow * destPitch + outPad], 0xAA);
    }
    free(font);
    free(dest);
    free(source);
}

SD1_TEST(font_blend_averages_555_surface_with_average_color)
{
    runSurfaceBlendTest(false, 1);
}

SD1_TEST(font_blend_averages_565_flipped_surface_with_average_color)
{
    runSurfaceBlendTest(true, 1);
}

SD1_TEST(font_blend_uses_zero_fill_when_average_disabled)
{
    runSurfaceBlendTest(false, 0);
}

SD1_TEST(font_blend_keeps_completely_empty_quad_zero_even_with_fill_color)
{
    byte source[4 * 8];
    byte dest[4 * 8];
    memset(source, 0, sizeof(source));
    memset(dest, 0xCC, sizeof(dest));
    FakeApi2D api;
    api.flipped = 0;
    api.surfaces[0].pixels = source;
    api.surfaces[0].pitch = 8;
    api.surfaces[0].rect.right = 4;
    api.surfaces[0].rect.bottom = 2;
    api.surfaces[1].pixels = dest;
    api.surfaces[1].pitch = 8;
    api.surfaces[1].rect.right = 2;
    api.surfaces[1].rect.bottom = 1;
    FONT *font = (FONT *)calloc(1, sizeof(FONT));
    font->m_api2d = &api;
    font->m_hasAvg = 1;
    font->m_avgR = 160;
    font->m_avgG = 129;
    font->m_avgB = 95;
    font->BlendSurfaces(1, 0);
    SD1_CHECK_INT(readWord(dest, 8, 0, 0), 0);
    SD1_CHECK_INT(readWord(dest, 8, 0, 1), 0);
    SD1_CHECK_INT(dest[4], 0xCC);
    free(font);
}
