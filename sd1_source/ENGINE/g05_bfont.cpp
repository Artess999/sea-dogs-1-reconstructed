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

// ---------------------------------------------------------------------------
// Global format scratch buffer (0x44D5D4).  The bitmap font object itself
// (0x7C77A8) is the shared global declared extern in g05_gdi.h.
// ---------------------------------------------------------------------------
char g_textFormatBuffer[256];

// ---------------------------------------------------------------------------
// ENGINE_BITMAP_FONT
// ---------------------------------------------------------------------------

// 0x40E1D0
ENGINE_RENDER_CACHE::ENGINE_RENDER_CACHE()
{
    m_loaded = 0;
    m_pixelData = 0;
    m_currentHandle = -1;
    m_targetLayer = -2;

    memset(m_entries, 0, sizeof(m_entries));
    for (int i = 0; i < 4; ++i)
        m_entries[i].SetHandle(-1);
    m_colorCount = 0;
}

// 0x40E230
ENGINE_RENDER_CACHE::~ENGINE_RENDER_CACHE()
{
    int count = m_colorCount;
    ENGINE *g04 = ViewAs<ENGINE>(lpContext);
    for (int i = 0; i < count; ++i)
        g04->ReleaseSprite(m_entries[i].GetHandle());
}

// 0x40E260
int ENGINE_RENDER_CACHE::Load(const void *data)
{
    const byte *p = (const byte *)data;
    if (!p)
        return 0;

    memcpy(m_header, p, 0x14);
    m_lineHeight = m_header[4];
    // Original defect: zero-length fill with sizeof(m_glyphRects) as the fill
    // value. VC6 emits only the dead setup (0x40e287/0x40e28d/0x40e299) and no
    // stores; see docs/original-engine-bugs.md.
    memset(m_glyphRects, sizeof(m_glyphRects), 0);

    const byte *glyphData = p + 0x14;
    const RECT *rectData = (const RECT *)(glyphData + m_header[0]);
    int i;
    for (i = 0; i < m_header[0]; ++i)
    {
        m_glyphRects[glyphData[i]] = rectData[i];
    }

    m_pixelData = p + 0x14 + 17 * m_header[0];
    m_maxComponent = 0;

    int pixelCount = m_header[2] * m_header[3];
    const byte *pixels = (const byte *)m_pixelData;
    for (i = 0; i < pixelCount; ++i)
    {
        if (m_maxComponent < pixels[3 * i])
            m_maxComponent = pixels[3 * i];
        if (m_maxComponent < pixels[3 * i + 1])
            m_maxComponent = pixels[3 * i + 1];
        if (m_maxComponent < pixels[3 * i + 2])
            m_maxComponent = pixels[3 * i + 2];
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

// 0x40E3B0
int ENGINE_RENDER_CACHE::AddColor(unsigned char red, unsigned char green, unsigned char blue, unsigned char fallbackRed,
                                  unsigned char fallbackGreen, unsigned char fallbackBlue)
{
    if (m_colorCount >= 4)
        return -1;

    int size[4];
    size[0] = 0;
    size[1] = 0;
    size[2] = m_header[2];
    size[3] = m_header[3];

    ENGINE *g04 = ViewAs<ENGINE>(lpContext);
    ENGINE *g03 = ViewAs<ENGINE>(lpContext);
    char *error = g04->CreateSprite(&m_currentHandle, (const RECT *)size);
    if (error)
        return -1;
    if (m_currentHandle < 0)
        return -1;

    DDSURFACEDESC2 *caps = g03->GetTextureDesc(-1);
    void *bits = g04->SpriteLock(m_currentHandle);
    if (!bits)
        return -1;

    int pitch = g04->GetSpriteLineSize(m_currentHandle) >> 1;

    float maxTo31 = 31.0f / (float)m_maxComponent;
    float redScale = (float)red * 0.003921568859368563f;
    float greenScale = (float)green * 0.003921568859368563f;
    float blueScale = (float)blue * 0.003921568859368563f;
    float fallbackRedScale = (float)fallbackRed;
    float fallbackGreenScale = (float)fallbackGreen;
    float fallbackBlueScale = (float)fallbackBlue;

    float maxComponent = fallbackRedScale;
    if (fallbackGreenScale > maxComponent)
        maxComponent = fallbackGreenScale;
    if (maxComponent < fallbackBlueScale)
        maxComponent = fallbackBlueScale;

    float fallbackScale;
    if (maxComponent >= 31.0f)
        fallbackScale = 31.0f / maxComponent;
    else
        fallbackScale = 1.0f;

    int width = m_header[2];
    int height = m_header[3];
    int rowStride = pitch * 2;
    const byte *srcPixel = (const byte *)m_pixelData;
    byte *destRow = (byte *)bits;

    if (caps->ddpfPixelFormat.dwRGBBitCount == 16)
    {
        if (caps->ddpfPixelFormat.dwGBitMask == 0x3E0)
        {
            if (height > 0)
            {
                for (int y = 0; y < height; ++y)
                {
                    word *dest = (word *)destRow;
                    const byte *p = srcPixel;
                    if (width > 0)
                    {
                        for (int x = 0; x < width; ++x)
                        {
                            int redValue = (int)((float)p[0] * redScale * maxTo31);
                            int greenValue = (int)((float)p[1] * greenScale * maxTo31);
                            int blueValue = (int)((float)p[2] * blueScale * maxTo31);
                            word value = (word)((((redValue << 5) | greenValue) << 5) | blueValue);
                            if (value == 0)
                            {
                                int fallbackRedValue = (int)(fallbackRedScale * fallbackScale);
                                int fallbackGreenValue = (int)(fallbackGreenScale * fallbackScale);
                                int fallbackBlueValue = (int)(fallbackBlueScale * fallbackScale);
                                value =
                                    (word)((((fallbackRedValue << 5) | fallbackGreenValue) << 6) | fallbackBlueValue);
                            }
                            *dest++ = value;
                            p += 3;
                        }
                    }
                    srcPixel += 3 * width;
                    destRow += rowStride;
                }
            }
        }
        else if (caps->ddpfPixelFormat.dwGBitMask == 0x7E0)
        {
            if (height > 0)
            {
                for (int y = 0; y < height; ++y)
                {
                    word *dest = (word *)destRow;
                    const byte *p = srcPixel;
                    if (width > 0)
                    {
                        for (int x = 0; x < width; ++x)
                        {
                            int redValue = (int)((float)p[0] * redScale * maxTo31);
                            int greenValue = (int)((float)p[1] * greenScale * maxTo31);
                            int blueValue = (int)((float)p[2] * blueScale * maxTo31);
                            word value = (word)((((redValue << 5) | greenValue) << 6) | blueValue);
                            if (value == 0)
                            {
                                int fallbackRedValue = (int)(fallbackRedScale * fallbackScale);
                                int fallbackGreenValue = (int)(fallbackGreenScale * fallbackScale);
                                int fallbackBlueValue = (int)(fallbackBlueScale * fallbackScale);
                                value =
                                    (word)((((fallbackRedValue << 5) | fallbackGreenValue) << 6) | fallbackBlueValue);
                            }
                            *dest++ = value;
                            p += 3;
                        }
                    }
                    srcPixel += 3 * width;
                    destRow += rowStride;
                }
            }
        }
    }

    g04->UnlockSprite(m_currentHandle, (int)bits);

    int index = m_colorCount;
    ENGINE_FONT_COLOR_ENTRY *entry = &m_entries[index];
    entry->m_bytes[0] = red;
    entry->m_bytes[1] = green;
    entry->m_bytes[2] = blue;
    entry->m_bytes[3] = fallbackRed;
    entry->m_bytes[4] = fallbackGreen;
    entry->m_bytes[5] = fallbackBlue;
    entry->SetHandle(m_currentHandle);

    ++m_colorCount;
    g04->SetSpriteSystemLocked(m_currentHandle, 1);
    return index;
}

// 0x40EB90
int ENGINE_RENDER_CACHE::ResetColors()
{
    int count = m_colorCount;
    m_targetLayer = -2;

    ENGINE *g04 = ViewAs<ENGINE>(lpContext);
    int i;
    for (i = 0; i < count; ++i)
    {
        int handle = m_entries[i].GetHandle();
        g04->SetSpriteSystemLocked(handle, 0);
        g04->ReleaseSprite(handle);
    }

    for (i = 0; i < count; ++i)
    {
        byte red = m_entries[i].m_bytes[0];
        byte green = m_entries[i].m_bytes[1];
        byte blue = m_entries[i].m_bytes[2];
        byte fallbackRed = m_entries[i].m_bytes[3];
        byte fallbackGreen = m_entries[i].m_bytes[4];
        byte fallbackBlue = m_entries[i].m_bytes[5];
        m_colorCount = i;
        AddColor(red, green, blue, fallbackRed, fallbackGreen, fallbackBlue);
    }

    return 1;
}

// ---------------------------------------------------------------------------
// 0x40E860: draw formatted text with the bitmap font.
// ---------------------------------------------------------------------------
void ENGINE_DrawFormattedText(ENGINE_RENDER_CACHE *font, int x, int y, const char *format, ...)
{
    if (!format)
        return;

    font->m_currentHandle = font->m_entries[0].GetHandle();

    int curX = x;
    int curY = y;
    RECT rc;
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
                    continue;
                ++pos;
                memset(g_textFormatBuffer, 0, 0x100);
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
                        ++pos;
                        strcpy(g_textFormatBuffer, va_arg(args, const char *));
                        break;
                    default:
                        continue;
                }

                const char *p = g_textFormatBuffer;
                while (*p)
                {
                    rc = font->m_glyphRects[SignedCharToInt(*p)];
                    int width = rc.right - rc.left;
                    OffsetRect(&rc, curX - rc.left, curY - rc.top);
                    lpContext->DrawSpriteBlend(font->m_targetLayer, font->m_currentHandle, &rc,
                                               &font->m_glyphRects[SignedCharToInt(*p)], 1);
                    curX += width;
                    ++p;
                }
                break;
            }
            default:
            {
                rc = font->m_glyphRects[SignedCharToInt(format[pos])];
                int width = rc.right - rc.left;
                OffsetRect(&rc, curX - rc.left, curY - rc.top);
                lpContext->DrawSpriteBlend(font->m_targetLayer, font->m_currentHandle, &rc,
                                           &font->m_glyphRects[SignedCharToInt(format[pos])], 1);
                curX += width;
                ++pos;
                break;
            }
        }
    }

    va_end(args);
}
