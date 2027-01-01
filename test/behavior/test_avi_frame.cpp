#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "VideoCamera.h"

static VIDEO_AVI *createFrameWriter(int width, int height, int stride, unsigned char *buffer)
{
    VIDEO_AVI *avi = (VIDEO_AVI *)calloc(1, sizeof(VIDEO_AVI));
    avi->m_open = 1;
    avi->m_bih.biWidth = width;
    avi->m_bih.biHeight = height;
    avi->m_bih.biBitCount = 24;
    avi->m_stride = stride;
    avi->m_buffer = buffer;
    return avi;
}

static void fillSourceRows(unsigned char *source, int width, int height, int pitch)
{
    int value = 1;
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            source[y * pitch + x * 2 + 0] = (unsigned char)((value * 17 + x * 3) & 0xFF);
            source[y * pitch + x * 2 + 1] = (unsigned char)((value * 29 + y * 5) & 0xFF);
        }
    }
}

static void checkFormats1And2()
{
    const int width = 3;
    const int height = 2;
    const int srcPitch = 8;
    const int dstPitch = 10;
    unsigned char source[height * srcPitch];
    unsigned char output[height * dstPitch];
    memset(source, 0, sizeof(source));
    fillSourceRows(source, width, height, srcPitch);
    VIDEO_AVI *avi = createFrameWriter(width, height, dstPitch, output);
    avi->m_buffer = output;

    for (int format = 1; format <= 2; ++format)
    {
        memset(output, 0xCC, sizeof(output));
        avi->Frame((unsigned int *)source, srcPitch, format);
        for (int row = 0; row < height; ++row)
        {
            int dstRow = height - 1 - row;
            for (int x = 0; x < width; ++x)
            {
                word pixel = (word)(source[row * srcPitch + x * 2] | (source[row * srcPitch + x * 2 + 1] << 8));
                unsigned char blue;
                unsigned char green;
                unsigned char red;
                if (format == 1)
                {
                    blue = (unsigned char)((pixel & 0x001F) << 3);
                    green = (unsigned char)(((pixel >> 5) & 0x001F) << 3);
                    red = (unsigned char)(((pixel >> 10) & 0x001F) << 3);
                }
                else
                {
                    blue = (unsigned char)((pixel & 0x001F) << 3);
                    green = (unsigned char)(((pixel >> 5) & 0x003F) << 2);
                    red = (unsigned char)(((pixel >> 11) & 0x001F) << 3);
                }
                int offset = dstRow * dstPitch + x * 3;
                SD1_CHECK_INT(output[offset + 0], blue);
                SD1_CHECK_INT(output[offset + 1], green);
                SD1_CHECK_INT(output[offset + 2], red);
            }
            SD1_CHECK_INT(output[dstRow * dstPitch + width * 3], 0xCC);
            SD1_CHECK_INT(output[dstRow * dstPitch + dstPitch - 1], 0xCC);
        }
    }
    free(avi);
}

static void checkFormat3()
{
    const int width = 3;
    const int height = 2;
    const int srcPitch = 12;
    const int dstPitch = width * 3 + 4;
    unsigned char source[height * srcPitch];
    unsigned char output[height * dstPitch];
    for (int i = 0; i < height * srcPitch; ++i)
        source[i] = (unsigned char)(i * 7 + 3);
    VIDEO_AVI *avi = createFrameWriter(width, height, dstPitch, output);
    memset(output, 0xCC, sizeof(output));
    avi->Frame((unsigned int *)source, srcPitch, 3);
    for (int row = 0; row < height; ++row)
    {
        int dstRow = height - 1 - row;
        for (int x = 0; x < width * 3; ++x)
            SD1_CHECK_INT(output[dstRow * dstPitch + x], source[row * srcPitch + x]);
        SD1_CHECK_INT(output[dstRow * dstPitch + width * 3], 0xCC);
    }
    free(avi);
}

static void checkFormat4()
{
    const int width = 3;
    const int height = 2;
    const int srcPitch = 12;
    const int dstPitch = width * 4 + 4;
    unsigned char source[height * srcPitch];
    unsigned char output[height * dstPitch];
    for (int i = 0; i < height * srcPitch; ++i)
        source[i] = (unsigned char)(i * 7 + 3);
    VIDEO_AVI *avi = createFrameWriter(width, height, dstPitch, output);
    memset(output, 0xCC, sizeof(output));
    avi->Frame((unsigned int *)source, srcPitch, 4);
    for (int row = 0; row < height; ++row)
    {
        int dstRow = height - 1 - row;
        for (int x = 0; x < width; ++x)
        {
            int srcOffset = row * srcPitch + x * 3;
            int dstOffset = dstRow * dstPitch + x * 4;
            SD1_CHECK_INT(output[dstOffset + 0], source[srcOffset + 0]);
            SD1_CHECK_INT(output[dstOffset + 1], source[srcOffset + 1]);
            SD1_CHECK_INT(output[dstOffset + 2], source[srcOffset + 2]);
            SD1_CHECK_INT(output[dstOffset + 3], 0xCC);
        }
        SD1_CHECK_INT(output[dstRow * dstPitch + width * 4], 0xCC);
    }
    free(avi);
}

SD1_TEST(avi_frame_converts_555_and_565_to_bgr24)
{
    checkFormats1And2();
}

SD1_TEST(avi_frame_copies_24_bit_rows)
{
    checkFormat3();
}

SD1_TEST(avi_frame_expands_24_bit_rows_to_32_bit_stride)
{
    checkFormat4();
}

SD1_TEST(avi_frame_ignores_unknown_format_and_closed_writer)
{
    const int width = 2;
    const int height = 1;
    const int pitch = 8;
    unsigned char source[pitch];
    unsigned char output[pitch];
    memset(source, 0x55, sizeof(source));
    memset(output, 0xCC, sizeof(output));
    VIDEO_AVI *avi = createFrameWriter(width, height, pitch, output);
    avi->Frame((unsigned int *)source, pitch, 9);
    for (int i = 0; i < pitch; ++i)
        SD1_CHECK_INT(output[i], 0xCC);
    avi->m_open = 0;
    avi->Frame((unsigned int *)source, pitch, 1);
    for (int j = 0; j < pitch; ++j)
        SD1_CHECK_INT(output[j], 0xCC);
    free(avi);
}
