#ifndef CINTERFACE
#define CINTERFACE
#endif
#include <windows.h>
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
#include "g05_gdi.h"

char g_textFormatBuffer[ENGINE_TEXT_FORMAT_BUFFER_CAPACITY];

struct FontRGBPixel
{
    byte m_red;
    byte m_green;
    byte m_blue;
};

ENGINE_RENDER_CACHE::ENGINE_RENDER_CACHE()
{
    m_loaded = 0;
    m_pixelData = 0;
    m_currentHandle = -1;
    m_targetLayer = -2;

    memset(m_entries, 0, sizeof(m_entries));
    for (int i = 0; i < (int)(ENGINE_RENDER_CACHE_COLOR_COUNT); ++i)
        m_entries[i].SetHandle(-1);
    m_colorCount = 0;
}

ENGINE_RENDER_CACHE::~ENGINE_RENDER_CACHE()
{
    for (int i = 0; i < m_colorCount; ++i)
        lpContext->ReleaseSprite(m_entries[i].GetHandle());
}

int ENGINE_RENDER_CACHE::Load(const void *fontData)
{
    const byte *byteCursor = (const byte *)fontData;
    if (!byteCursor)
        return 0;

    memcpy(m_header, byteCursor, sizeof(m_header));
    m_lineHeight = m_header[4];
    memset(m_glyphRects, 0, sizeof(m_glyphRects));

    const byte *glyphData = byteCursor + sizeof(m_header);
    const RECT *rectData = reinterpret_cast<const RECT *>(glyphData + m_header[0]);
    int i;
    for (i = 0; i < m_header[0]; ++i)
    {
        m_glyphRects[glyphData[i]] = rectData[i];
    }

    m_pixelData = byteCursor + sizeof(m_header) + m_header[0] * (sizeof(byte) + sizeof(RECT));
    m_maxComponent = 0;

    int pixelCount = m_header[2] * m_header[3];
    const FontRGBPixel *pixels = (const FontRGBPixel *)m_pixelData;
    for (i = 0; i < pixelCount; ++i)
    {
        if (m_maxComponent < pixels[i].m_red)
            m_maxComponent = pixels[i].m_red;
        if (m_maxComponent < pixels[i].m_green)
            m_maxComponent = pixels[i].m_green;
        if (m_maxComponent < pixels[i].m_blue)
            m_maxComponent = pixels[i].m_blue;
    }

    if (m_maxComponent == 0)
        return 0;

    if (AddColor(255, 255, 255, 1, 1, 1) < 0)
        return 0;
    if (AddColor(100, 200, 255, 1, 1, 1) < 0)
        return 0;

    m_loaded = 1;
    return 1;
}

int ENGINE_RENDER_CACHE::AddColor(unsigned char red, unsigned char green, unsigned char blue, unsigned char fallbackRed,
                                  unsigned char fallbackGreen, unsigned char fallbackBlue)
{
    if (m_colorCount >= ENGINE_RENDER_CACHE_COLOR_COUNT)
        return -1;

    int size[4];
    size[0] = 0;
    size[1] = 0;
    size[2] = m_header[2];
    size[3] = m_header[3];

    char *error = lpContext->CreateSprite(&m_currentHandle, (const RECT *)size);
    if (error)
        return -1;
    if (m_currentHandle < 0)
        return -1;

    DDSURFACEDESC2 *caps = lpContext->GetTextureDesc(-1);

    float maxTo31 = 31.0f / (float)m_maxComponent;
    float redScale = (float)red * 0.003921568859368563f;
    float greenScale = (float)green * 0.003921568859368563f;
    float blueScale = (float)blue * 0.003921568859368563f;
    float fallbackRedScale = (float)fallbackRed;
    float maxComponent = fallbackRedScale;
    float fallbackGreenScale = (float)fallbackGreen;
    if (fallbackGreenScale > maxComponent)
        maxComponent = fallbackGreenScale;

    float fallbackBlueScale = (float)fallbackBlue;
    if (maxComponent < fallbackBlueScale)
        maxComponent = fallbackBlueScale;

    float fallbackScale;
    if (maxComponent >= 31.0f)
        fallbackScale = 31.0f / maxComponent;
    else
        fallbackScale = 1.0f;

    byte *bits = (byte *)lpContext->SpriteLock(m_currentHandle);
    if (!bits)
        return -1;

    const byte *srcPixel = (const byte *)m_pixelData;
    int pitch = lpContext->GetSpriteLineSize(m_currentHandle) >> 1;
    byte *destRow = bits;

    if (caps->ddpfPixelFormat.dwRGBBitCount == 16)
    {
        switch (caps->ddpfPixelFormat.dwGBitMask)
        {
            case 0x3E0:
            {
                int rowStride = pitch * 2;
                int srcStride = sizeof(FontRGBPixel) * m_header[2];
                for (int y = 0; y < m_header[3]; ++y)
                {
                    word *dest = (word *)destRow;
                    const FontRGBPixel *sourcePixel = (const FontRGBPixel *)srcPixel;
                    for (int x = 0; x < m_header[2]; ++x)
                    {
                        int redValue = (int)((float)sourcePixel->m_red * redScale * maxTo31);
                        int greenValue = (int)((float)sourcePixel->m_green * greenScale * maxTo31);
                        int blueValue = (int)((float)sourcePixel->m_blue * blueScale * maxTo31);
                        word packedColor = (word)((((redValue << 5) | greenValue) << 5) | blueValue);
                        if (packedColor == 0)
                        {
                            int fallbackRedValue = (int)(fallbackRedScale * fallbackScale);
                            int fallbackGreenValue = (int)(fallbackGreenScale * fallbackScale);
                            int fallbackBlueValue = (int)(fallbackBlueScale * fallbackScale);
                            packedColor =
                                (word)((((fallbackRedValue << 5) | fallbackGreenValue) << 5) | fallbackBlueValue);
                        }
                        ++sourcePixel;
                        *dest++ = packedColor;
                    }
                    destRow += rowStride;
                    srcPixel += srcStride;
                }
            }
            break;

            case 0x7E0:
            {
                int rowStride = pitch * 2;
                int srcStride = sizeof(FontRGBPixel) * m_header[2];
                for (int y = 0; y < m_header[3]; ++y)
                {
                    word *dest = (word *)destRow;
                    const FontRGBPixel *sourcePixel = (const FontRGBPixel *)srcPixel;
                    for (int x = 0; x < m_header[2]; ++x)
                    {
                        int redValue = (int)((float)sourcePixel->m_red * redScale * maxTo31);
                        int greenValue = (int)((float)sourcePixel->m_green * greenScale * maxTo31);
                        int blueValue = (int)((float)sourcePixel->m_blue * blueScale * maxTo31);
                        word packedColor = (word)((((redValue << 5) | greenValue) << 6) | blueValue);
                        if (packedColor == 0)
                        {
                            int fallbackRedValue = (int)(fallbackRedScale * fallbackScale);
                            int fallbackGreenValue = (int)(fallbackGreenScale * fallbackScale);
                            int fallbackBlueValue = (int)(fallbackBlueScale * fallbackScale);
                            packedColor =
                                (word)((((fallbackRedValue << 5) | fallbackGreenValue) << 6) | fallbackBlueValue);
                        }
                        ++sourcePixel;
                        *dest++ = packedColor;
                    }
                    destRow += rowStride;
                    srcPixel += srcStride;
                }
            }
            break;
        }
    }

    lpContext->UnlockSprite(m_currentHandle, (int)bits);

    m_entries[m_colorCount].m_bytes[0] = red;
    m_entries[m_colorCount].m_bytes[1] = green;
    m_entries[m_colorCount].m_bytes[2] = blue;
    m_entries[m_colorCount].m_bytes[3] = fallbackRed;
    m_entries[m_colorCount].m_bytes[4] = fallbackGreen;
    m_entries[m_colorCount].m_bytes[5] = fallbackBlue;
    m_entries[m_colorCount].m_handle = m_currentHandle;

    int index = m_colorCount;
    m_colorCount = index + 1;
    lpContext->SetSpriteSystemLocked(m_currentHandle, 1);
    return index;
}

int ENGINE_RENDER_CACHE::ResetColors()
{
    int colorCount = m_colorCount;
    m_targetLayer = -2;

    int i;
    for (i = 0; i < m_colorCount; ++i)
    {
        lpContext->SetSpriteSystemLocked(m_entries[i].GetHandle(), 0);
        lpContext->ReleaseSprite(m_entries[i].GetHandle());
    }

    for (i = 0; i < colorCount; ++i)
    {
        m_colorCount = i;
        AddColor(m_entries[i].m_bytes[0], m_entries[i].m_bytes[1], m_entries[i].m_bytes[2], m_entries[i].m_bytes[3],
                 m_entries[i].m_bytes[4], m_entries[i].m_bytes[5]);
    }

    return 1;
}

void ENGINE_DrawFormattedText(ENGINE_RENDER_CACHE *font, int x, int y, const char *format, ...)
{
    if (!format)
        return;

    font->m_currentHandle = font->m_entries[0].GetHandle();

    int curX = x;
    int curY = y;
    RECT rect;
    int pos = 0;
    va_list args;
    va_start(args, format);
    while (format[pos])
    {
        switch (format[pos])
        {
            case '\n':
                ++pos;
                curX = 0;
                curY += font->m_lineHeight;
                break;
            case '%':
            {
                if (!format[pos + 1])
                {
                    ++pos;
                    continue;
                }
                ++pos;
                memset(g_textFormatBuffer, 0, sizeof(g_textFormatBuffer));
                switch (format[pos])
                {
                    case 'c':
                    {
                        int color = va_arg(args, int);
                        if (color >= 0 && color < font->m_colorCount)
                            font->m_currentHandle = font->m_entries[color].GetHandle();
                        ++pos;
                        continue;
                    }
                    case 'f':
                        _gcvt(va_arg(args, double), 6, g_textFormatBuffer);
                        ++pos;
                        break;
                    case 'd':
                        _itoa(va_arg(args, int), g_textFormatBuffer, 10);
                        ++pos;
                        break;
                    case 'h':
                        _itoa(va_arg(args, int), g_textFormatBuffer, 16);
                        ++pos;
                        break;
                    case 'b':
                        _itoa(va_arg(args, int), g_textFormatBuffer, 2);
                        ++pos;
                        break;
                    case 's':
                    {
                        const char *text = va_arg(args, const char *);
                        if (text)
                        {
                            strncpy(g_textFormatBuffer, text, sizeof(g_textFormatBuffer) - 1);
                            g_textFormatBuffer[sizeof(g_textFormatBuffer) - 1] = 0;
                        }
                        ++pos;
                        break;
                    }
                    default:
                        continue;
                }

                if (g_textFormatBuffer[0])
                {
                    const char *textCursor = g_textFormatBuffer;
                    do
                    {
                        rect = font->m_glyphRects[SignedCharToInt(*textCursor)];
                        int width = rect.right - rect.left;
                        OffsetRect(&rect, curX - rect.left, curY - rect.top);
                        lpContext->DrawSpriteBlend(font->m_targetLayer, font->m_currentHandle, &rect,
                                                   &font->m_glyphRects[SignedCharToInt(*textCursor)], 1);
                        curX += width;
                        ++textCursor;
                    } while (*textCursor);
                }
                break;
            }
            default:
            {
                rect = font->m_glyphRects[SignedCharToInt(format[pos])];
                int width = rect.right - rect.left;
                OffsetRect(&rect, curX - rect.left, curY - rect.top);
                lpContext->DrawSpriteBlend(font->m_targetLayer, font->m_currentHandle, &rect,
                                           &font->m_glyphRects[SignedCharToInt(format[pos])], 1);
                curX += width;
                ++pos;
                break;
            }
        }
    }

    va_end(args);
}
