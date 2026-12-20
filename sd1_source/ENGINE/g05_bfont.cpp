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
    m_lineHeight = 0;
    m_maxComponent = 0;

    memset(m_entries, 0, sizeof(m_entries));
    for (int i = 0; i < 4; ++i)
        m_entries[i].SetHandle(-1);
    m_colorCount = 0;
}

// 0x40E230
ENGINE_RENDER_CACHE::~ENGINE_RENDER_CACHE()
{
    int count = m_colorCount;
    ENGINE_CONTEXT *g04 = ViewAs<ENGINE_CONTEXT>(lpContext);
    for (int i = 0; i < count; ++i)
        g04->ReleaseSprite(m_entries[i].GetHandle());
}

// 0x40E260
int ENGINE_RENDER_CACHE::Load(const void *data)
{
    if (!data)
        return 0;

    const byte *src = (const byte *)data;
    memcpy(m_header, src, 0x14);
    m_lineHeight = m_header[4];

    int glyphCount = m_header[0];
    int i;
    for (i = 0; i < glyphCount; ++i)
    {
        unsigned char code = src[0x14 + i];
        const byte *rectSrc = src + 0x14 + glyphCount + 16 * i;
        memcpy(&m_glyphRects[code], rectSrc, 16);
    }

    m_pixelData = src + 0x14 + 17 * glyphCount;
    m_maxComponent = 0;

    int pixelCount = m_header[2] * m_header[3];
    const byte *pixels = (const byte *)m_pixelData;
    for (i = 0; i < pixelCount; ++i)
    {
        byte c0 = pixels[3 * i];
        byte c1 = pixels[3 * i + 1];
        byte c2 = pixels[3 * i + 2];
        if (m_maxComponent < c0)
            m_maxComponent = c0;
        if (m_maxComponent < c1)
            m_maxComponent = c1;
        if (m_maxComponent < c2)
            m_maxComponent = c2;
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
int ENGINE_RENDER_CACHE::AddColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned char c,
                                  unsigned char d)
{
    if (m_colorCount >= 4)
        return -1;

    int size[4];
    size[0] = 0;
    size[1] = 0;
    size[2] = m_header[2];
    size[3] = m_header[3];

    ENGINE_CONTEXT *g04 = ViewAs<ENGINE_CONTEXT>(lpContext);
    ENGINE_CONTEXT *g03 = ViewAs<ENGINE_CONTEXT>(lpContext);
    char *error = g04->CreateSprite(&m_currentHandle, (const RECT *)size);
    if (error)
        return -1;
    if (m_currentHandle < 0)
        return -1;

    DDSURFACEDESC2 *caps = g03->GetTextureDesc(-1);
    void *bits = g04->LockSprite(m_currentHandle);
    if (!bits)
        return -1;

    int pitch = g04->GetSpriteLineSize(m_currentHandle) >> 1;

    float maxTo31 = 31.0f / (float)m_maxComponent;
    float rScale = (float)r * 0.003921568859368563f;
    float gScale = (float)g * 0.003921568859368563f;
    float bScale = (float)b * 0.003921568859368563f;
    float aScale = (float)a;
    float cScale = (float)c;
    float dScale = (float)d;

    float maxC = aScale;
    if (cScale > maxC)
        maxC = cScale;
    if (maxC < dScale)
        maxC = dScale;

    float fallbackScale;
    if (maxC >= 31.0f)
        fallbackScale = 31.0f / maxC;
    else
        fallbackScale = 1.0f;

    int width = m_header[2];
    int height = m_header[3];
    int rowStride = pitch * 2;
    const byte *srcPixel = (const byte *)m_pixelData;
    byte *destRow = (byte *)bits;

    if (caps->m_bitCount == 16)
    {
        if (caps->m_greenMask == 0x3E0)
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
                            int rr = (int)((float)p[0] * rScale * maxTo31);
                            int gg = (int)((float)p[1] * gScale * maxTo31);
                            int bb = (int)((float)p[2] * bScale * maxTo31);
                            word value = (word)((((rr << 5) | gg) << 5) | bb);
                            if (value == 0)
                            {
                                int fr = (int)(aScale * fallbackScale);
                                int fg = (int)(cScale * fallbackScale);
                                int fb = (int)(dScale * fallbackScale);
                                value = (word)((((fr << 5) | fg) << 6) | fb);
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
        else if (caps->m_greenMask == 0x7E0)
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
                            int rr = (int)((float)p[0] * rScale * maxTo31);
                            int gg = (int)((float)p[1] * gScale * maxTo31);
                            int bb = (int)((float)p[2] * bScale * maxTo31);
                            word value = (word)((((rr << 5) | gg) << 6) | bb);
                            if (value == 0)
                            {
                                int fr = (int)(aScale * fallbackScale);
                                int fg = (int)(cScale * fallbackScale);
                                int fb = (int)(dScale * fallbackScale);
                                value = (word)((((fr << 5) | fg) << 6) | fb);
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
    entry->m_bytes[0] = r;
    entry->m_bytes[1] = g;
    entry->m_bytes[2] = b;
    entry->m_bytes[3] = a;
    entry->m_bytes[4] = c;
    entry->m_bytes[5] = d;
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

    ENGINE_CONTEXT *g04 = ViewAs<ENGINE_CONTEXT>(lpContext);
    int i;
    for (i = 0; i < count; ++i)
    {
        int handle = m_entries[i].GetHandle();
        g04->SetSpriteSystemLocked(handle, 0);
        g04->ReleaseSprite(handle);
    }

    for (i = 0; i < count; ++i)
    {
        byte r = m_entries[i].m_bytes[0];
        byte g = m_entries[i].m_bytes[1];
        byte b = m_entries[i].m_bytes[2];
        byte a = m_entries[i].m_bytes[3];
        byte c = m_entries[i].m_bytes[4];
        byte d = m_entries[i].m_bytes[5];
        m_colorCount = i;
        AddColor(r, g, b, a, c, d);
    }

    return 1;
}

// ---------------------------------------------------------------------------
// 0x40E860: draw formatted text with the bitmap font.
// ---------------------------------------------------------------------------
static void ENGINE_DrawFontGlyph(ENGINE_RENDER_CACHE *font, int *x, int y, unsigned char ch)
{
    int index = (int)(signed char)ch;
    RECT *glyphRect = &font->m_glyphRects[index];
    RECT rc = *glyphRect;
    int width = rc.right - rc.left;
    OffsetRect(&rc, *x - rc.left, y - rc.top);
    lpContext->DrawSpriteBlend(font->m_targetLayer, font->m_currentHandle, &rc, glyphRect, 1);
    *x += width;
}

static void ENGINE_DrawFontString(ENGINE_RENDER_CACHE *font, int *x, int y, const char *text)
{
    while (*text)
        ENGINE_DrawFontGlyph(font, x, y, (unsigned char)*text++);
}

void ENGINE_DrawFormattedText(ENGINE_RENDER_CACHE *font, int x, int y, const char *format, ...)
{
    if (!font || !format)
        return;

    font->m_currentHandle = font->m_entries[0].GetHandle();

    va_list args;
    va_start(args, format);

    int pos = 0;
    while (format[pos])
    {
        char ch = format[pos];
        if (ch == '\n')
        {
            ++pos;
            x = 0;
            y += font->m_lineHeight;
            continue;
        }

        if (ch == '%')
        {
            if (!format[pos + 1])
                break;
            ++pos;
            memset(g_textFormatBuffer, 0, 0x100);
            bool renderBuffer = false;

            switch (format[pos])
            {
                case 'b':
                {
                    int value = va_arg(args, int);
                    _itoa(value, g_textFormatBuffer, 2);
                    ++pos;
                    renderBuffer = true;
                    break;
                }
                case 'c':
                {
                    int value = va_arg(args, int);
                    if (value >= 0 && value < font->m_colorCount)
                        font->m_currentHandle = font->m_entries[value].GetHandle();
                    ++pos;
                    break;
                }
                case 'd':
                {
                    int value = va_arg(args, int);
                    _itoa(value, g_textFormatBuffer, 10);
                    ++pos;
                    renderBuffer = true;
                    break;
                }
                case 'f':
                {
                    double value = va_arg(args, double);
                    _gcvt(value, 6, g_textFormatBuffer);
                    ++pos;
                    renderBuffer = true;
                    break;
                }
                case 'h':
                {
                    int value = va_arg(args, int);
                    _itoa(value, g_textFormatBuffer, 16);
                    ++pos;
                    renderBuffer = true;
                    break;
                }
                case 's':
                {
                    const char *s = va_arg(args, const char *);
                    if (s)
                        strcpy(g_textFormatBuffer, s);
                    ++pos;
                    renderBuffer = true;
                    break;
                }
                default:
                    break;
            }

            if (renderBuffer)
                ENGINE_DrawFontString(font, &x, y, g_textFormatBuffer);
            continue;
        }

        ENGINE_DrawFontGlyph(font, &x, y, (unsigned char)ch);
        ++pos;
    }

    va_end(args);
}
