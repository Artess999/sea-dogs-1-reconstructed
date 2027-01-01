#include "test_framework.h"
#include <windows.h>
#include <float.h>
#include <math.h>
#include "pixel_convert.h"
#include "pixel_blend.h"
#include "font_blend.h"
#include "byte_ops.h"
#include "math_utils.h"
#include "float_control.h"
#include "timing.h"
#include "debug_break.h"

SD1_TEST(rgb565_to_rgb555_matches_channel_conversion)
{
    for (unsigned int pixel = 0; pixel <= 0xFFFF; ++pixel)
    {
        unsigned int red5 = (pixel >> 11) & 0x1F;
        unsigned int green6 = (pixel >> 5) & 0x3F;
        unsigned int blue5 = pixel & 0x1F;
        unsigned int expected = (red5 << 10) | ((green6 >> 1) << 5) | blue5;
        if (ConvertRgb565ToRgb555((word)pixel) != (word)expected)
        {
            SD1_CHECK_INT(ConvertRgb565ToRgb555((word)pixel), expected);
            break;
        }
    }
    SD1_CHECK_INT(ConvertRgb565ToRgb555((word)0x0000), 0x0000);
    SD1_CHECK_INT(ConvertRgb565ToRgb555((word)0xFFFF), 0x7FFF);
    SD1_CHECK_INT(ConvertRgb565ToRgb555((word)0xF800), 0x7C00);
}

static word testBlendPixel(word topLeft, word topRight, word bottomLeft, word bottomRight, word fillColor, bool rgb565)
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
    unsigned int blueSum = (topLeft & 0x1F) + (topRight & 0x1F) + (bottomLeft & 0x1F) + (bottomRight & 0x1F);
    unsigned int greenMask = rgb565 ? 0x3F : 0x1F;
    unsigned int greenSum = ((topLeft >> 5) & greenMask) + ((topRight >> 5) & greenMask)
                            + ((bottomLeft >> 5) & greenMask) + ((bottomRight >> 5) & greenMask);
    unsigned int redShift = rgb565 ? 11 : 10;
    unsigned int redSum = ((topLeft >> redShift) & 0x1F) + ((topRight >> redShift) & 0x1F)
                          + ((bottomLeft >> redShift) & 0x1F) + ((bottomRight >> redShift) & 0x1F);
    return (word)(((redSum >> 2) << redShift) | ((greenSum >> 2) << 5) | (blueSum >> 2));
}

SD1_TEST(font_blend_pixel_averages_and_substitutes_empty_pixels)
{
    const word fillColor = 0x520B;
    SD1_CHECK_INT(BlendFontPixel2x2(0, 0, 0, 0, fillColor, false), 0);
    SD1_CHECK_INT(BlendFontPixel2x2(0, 0, 0, 0x001F, fillColor, false),
                  testBlendPixel(0, 0, 0, 0x001F, fillColor, false));
    SD1_CHECK_INT(BlendFontPixel2x2(0x001F, 0x001F, 0x001F, 0x001F, fillColor, false), 0x001F);
    SD1_CHECK_INT(BlendFontPixel2x2(0x001F, 0x001F, 0x001F, 0x001F, fillColor, true),
                  testBlendPixel(0x001F, 0x001F, 0x001F, 0x001F, fillColor, true));
    SD1_CHECK_INT(BlendFontPixel2x2(0x7FFF, 0, 0, 0, fillColor, false), testBlendPixel(0x7FFF, 0, 0, 0, fillColor, false));
    SD1_CHECK_INT(BlendFontPixel2x2(0, 0x7FFF, 0, 0, fillColor, true), testBlendPixel(0, 0x7FFF, 0, 0, fillColor, true));
    SD1_CHECK_INT(BlendFontPixel2x2(0x1234, 0, 0x2345, 0, fillColor, false),
                  testBlendPixel(0x1234, 0, 0x2345, 0, fillColor, false));
    SD1_CHECK_INT(BlendFontPixel2x2(0xFFFF, 0x7FFF, 0x03E0, 0x001F, 0xFFFF, true),
                  testBlendPixel(0xFFFF, 0x7FFF, 0x03E0, 0x001F, 0xFFFF, true));
}

SD1_TEST(rotate_right_byte_matches_x86_ror)
{
    for (unsigned int count = 0; count < 11; ++count)
    {
        unsigned int shift = count & 7;
        for (unsigned int value = 0; value < 256; ++value)
        {
            unsigned int expected = shift == 0 ? value : ((value >> shift) | (value << (8 - shift))) & 0xFF;
            if (RotateRightByte((byte)value, (byte)count) != (byte)expected)
            {
                SD1_CHECK_INT(RotateRightByte((byte)value, (byte)count), expected);
                return;
            }
        }
    }
    SD1_CHECK(RotateRightByte(0x81, 1) == 0xC0);
    SD1_CHECK(RotateRightByte(0x81, 2) == 0x60);
}

SD1_TEST(round_to_nearest_int_uses_bankers_rounding)
{
    SD1_CHECK_INT(RoundToNearestInt(0.0), 0);
    SD1_CHECK_INT(RoundToNearestInt(0.49), 0);
    SD1_CHECK_INT(RoundToNearestInt(0.5), 0);
    SD1_CHECK_INT(RoundToNearestInt(1.5), 2);
    SD1_CHECK_INT(RoundToNearestInt(2.5), 2);
    SD1_CHECK_INT(RoundToNearestInt(3.5), 4);
    SD1_CHECK_INT(RoundToNearestInt(16.5), 16);
    SD1_CHECK_INT(RoundToNearestInt(127.5), 128);
    SD1_CHECK_INT(RoundToNearestInt(63.75), 64);
    SD1_CHECK_INT(RoundToNearestInt(191.25), 191);
    SD1_CHECK_INT(RoundToNearestInt(-0.5), 0);
    SD1_CHECK_INT(RoundToNearestInt(-1.5), -2);
    SD1_CHECK_INT(RoundToNearestInt(-2.5), -2);
    SD1_CHECK_INT(RoundToNearestInt(-1.2), -1);
}

SD1_TEST(blend_source_pixel_over_rgb565_matches_reference_asm)
{
    SD1_CHECK_INT(BlendSourcePixelOverRgb565(0x00FFFFFF, 0x1234), 0x1234);
    SD1_CHECK_INT(BlendSourcePixelOverRgb565(0xFFFFFFFF, 0x0000), 0xFFDF);
    SD1_CHECK_INT(BlendSourcePixelOverRgb565(0xFF000000, 0x1234), 0x0000);
    SD1_CHECK_INT(BlendSourcePixelOverRgb565(0xFFFF0000, 0x0000), 0xF800);
    SD1_CHECK_INT(BlendSourcePixelOverRgb565(0x80FFFFFF, 0x0000), 0x7BD0);
    SD1_CHECK_INT(BlendSourcePixelOverRgb565(0x80FFFFFF, 0x1234), 0x84DA);
    SD1_CHECK_INT(BlendSourcePixelOverRgb565(0x80000000, 0x1234), 0x00CA);
    SD1_CHECK_INT(BlendSourcePixelOverRgb565(0x01FFFFFF, 0x0000), 0x0000);
    SD1_CHECK_INT(BlendSourcePixelOverRgb565(0xFEFFFFFF, 0xFFFF), 0xFFDF);
}

SD1_TEST(blend_source_pixel_over_rgb555_matches_normalized_formula)
{
    SD1_CHECK_INT(BlendSourcePixelOverRgb555(0x00FFFFFF, 0x1234), 0x1234);
    SD1_CHECK_INT(BlendSourcePixelOverRgb555(0xFFFFFFFF, 0x0000), 0x7FFF);
    SD1_CHECK_INT(BlendSourcePixelOverRgb555(0xFF000000, 0x1234), 0x0000);
    SD1_CHECK_INT(BlendSourcePixelOverRgb555(0xFFFF0000, 0x0000), 0x7C00);
    SD1_CHECK_INT(BlendSourcePixelOverRgb555(0x80FFFFFF, 0x0000), 0x3DEF);
    SD1_CHECK_INT(BlendSourcePixelOverRgb555(0x80FFFFFF, 0x1234), 0x4719);
    SD1_CHECK_INT(BlendSourcePixelOverRgb555(0x80000000, 0x1234), 0x0509);
    SD1_CHECK_INT(BlendSourcePixelOverRgb555(0x01FFFFFF, 0x0000), 0x0000);
}

SD1_TEST(float_precision_helpers_toggle_and_reset_control_word)
{
    _controlfp(_PC_64, _MCW_PC);
    SetFloatingPoint24BitPrecision();
    SD1_CHECK((_controlfp(0, 0) & _MCW_PC) == _PC_24);
    SetFloatingPoint64BitPrecision();
    SD1_CHECK((_controlfp(0, 0) & _MCW_PC) == _PC_64);

    SetFloatingPoint24BitPrecision();
    ResetFloatingPointUnit();
    SD1_CHECK((_controlfp(0, 0) & _MCW_PC) == _PC_64);
    _controlfp(_PC_64, _MCW_PC);
}

SD1_TEST(performance_counter_reads_recent_low_dword)
{
    LARGE_INTEGER before;
    LARGE_INTEGER after;
    QueryPerformanceCounter(&before);
    dword value = ReadPerformanceCounter();
    QueryPerformanceCounter(&after);
    long delta = (long)(value - (dword)before.LowPart);
    long span = (long)((dword)after.LowPart - (dword)before.LowPart);
    SD1_CHECK(delta >= 0);
    SD1_CHECK(delta <= span);
}

static int sd1DebugBreakFilter(unsigned long exceptionCode)
{
    return exceptionCode == EXCEPTION_BREAKPOINT ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH;
}

SD1_TEST(debug_break_helper_raises_breakpoint)
{
    int caught = 0;
    __try
    {
        TriggerDebugBreak();
    }
    __except (sd1DebugBreakFilter(GetExceptionCode()))
    {
        caught = 1;
    }
    SD1_CHECK_INT(caught, 1);
}
