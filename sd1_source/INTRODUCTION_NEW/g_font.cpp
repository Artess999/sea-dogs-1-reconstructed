#include <windows.h>
#include "game_data.h"
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"

// ---------------------------------------------------------------------------
// API2D wrapper (0x838 bytes).
// ---------------------------------------------------------------------------
INTRO_API2D_WRAPPER::INTRO_API2D_WRAPPER(VAPI *api, dword cookie)
{
    g_wrapperApi = (dword)api;
    m_api = api;
    g_wrapperApi2d = (dword)m_api->GetService(m_api->GetLayerId(), 1);
    g_wrapperSound = (dword)m_api->GetService(m_api->GetLayerId(), 3);
    g_serviceApi = (dword)m_api->GetCoreInterface((dword)-1);
    m_curWidget = -1;
    m_widgetCount = 0;
    unk_82C = 0;
    unk_830 = 0;
    unk_08 = 0;
    unk_824 = 0;
    unk_828 = 0;
    m_cookie = (void *)cookie;
}

INTRO_TEXTBOX *INTRO_API2D_WRAPPER::CreateText(dword controlId, RECT *rect, const char *fontName, INTRO_FONT *font,
                                               int fontSize, dword surface, INTRO_NOTIFY callback, void *user)
{
    INTRO_TEXTBOX *w = new INTRO_TEXTBOX;
    if (!w)
        return 0;
    w->m_font = font;
    if (!w->Setup(controlId, rect, fontName, fontSize, surface, callback, user))
    {
        w->~INTRO_TEXTBOX();
        operator delete(w);
        return 0;
    }
    int idx = m_widgetCount;
    m_widgets[idx] = w;
    INTRO_TEXTBOX *slot = m_widgets[idx];
    m_widgetCount = idx + 1;
    slot->m_type = 2;
    return w;
}

// ---------------------------------------------------------------------------
// Font manager (0x9FD6C bytes).
// ---------------------------------------------------------------------------
INTRO_FONT::INTRO_FONT(VAPI *api, API2D *)
{
    RECT r;
    r.left = 0;
    r.top = 0;
    r.right = 5;
    r.bottom = 5;
    m_api = api;
    m_api2d = (API2D *)api->GetService(api->GetLayerId(), 1);
    if (m_api && m_api2d)
    {
        m_path = new INTRO_PATH(g_strFontsIni, g_strResourceIni, g_emptyLang);
        m_fontCount = 0;
        m_scale = 1.0f;
        m_surface = m_api2d->CreateSprite(&r);
        m_hdc = m_api2d->GetSpriteDC(m_surface);
        SetMapMode(m_hdc, 1);
        unk_18 = 0x74;
        unk_1C = 0x45;
        unk_20 = 0x16;
        m_hasAvg = 0;
    }
    else
    {
        OutputDebugStringA(g_strErrorNewfontApiApi2dNull);
    }
}

INTRO_FONT::~INTRO_FONT()
{
    int i;
    if (m_fontCount > 0)
    {
        for (i = 0; i < m_fontCount; ++i)
            DeleteObject(m_fonts[i].font);
    }
    m_api2d->ReleaseSpriteDC(m_surface, m_hdc);
    m_api2d->ReleaseSprite(m_surface);
    if (m_path)
    {
        delete m_path;
    }
    m_fontCount = 0;
}

int INTRO_FONT::GetFont(char *faceName, int size)
{
    float scale = m_scale;
    float sizeMultiplier = 1.0f;
    if (!faceName)
        return -1;

    int russianCharset = 0;
    int cWeight = 400;
    char pszFaceName[256];
    strcpy(pszFaceName, faceName);

    GAME_INFO *info = (GAME_INFO *)m_api->GetGameConfig();
    if (info)
    {
        sscanf(m_path->GetString(info->m_language, faceName), g_strFormatFontSpec, &sizeMultiplier, &cWeight,
               &russianCharset, pszFaceName);
    }

    int pixelHeight = (int)((double)size * scale * sizeMultiplier);
    int fontIndex = 0;
    int newFontIndex = 0;
    if (m_fontCount > 0)
    {
        INTRO_FONT_ENTRY *fe = m_fonts;
        for (; fontIndex < m_fontCount; ++fontIndex, ++fe)
        {
            if (fe->height == pixelHeight && _strcmpi(faceName, fe->faceName) == 0)
                return fontIndex;
        }
        newFontIndex = fontIndex;
    }

    INTRO_FONT_ENTRY *entry = &m_fonts[fontIndex];
    entry->font =
        CreateFontA(2 * pixelHeight, 0, 0, 0, cWeight, 0, 0, 0, russianCharset != 0 ? 204 : 1, 2, 0, 1, 2, pszFaceName);
    entry->height = pixelHeight;
    strcpy(entry->faceName, faceName);
    entry->bold = 0;
    char *lowerFaceName = _strlwr(entry->faceName);
    if (!_strcmpi(lowerFaceName, g_strBoldFontName))
        entry->bold = 1;

    HGDIOBJ oldFont = SelectObject(m_hdc, entry->font);
    int charCode = 0;
    HGDIOBJ previousFont = oldFont;
    char glyphText[2];
    glyphText[1] = 0;
    SIZE textSize;
    INTRO_GLYPH *glyph = entry->glyphs;
    do
    {
        glyphText[0] = (char)charCode;
        GetTextExtentPoint32A(m_hdc, glyphText, 1, &textSize);
        BOOL zeroWidth = (textSize.cx == 0);
        glyph->cx = textSize.cx;
        if (zeroWidth)
            glyph->cx = 5;
        ++glyph;
        ++charCode;
    } while (charCode < 256);
    entry->glyphs[10].cx = 0;
    entry->glyphs[13].cx = 0;
    SelectObject(m_hdc, previousFont);
    ++m_fontCount;
    return newFontIndex;
}

int INTRO_FONT::FitFont(char *faceName, int size)
{
    return GetFont(faceName, size);
}

int INTRO_FONT::GetFontId(const char *faceName, int size)
{
    return GetFont((char *)faceName, size);
}

void INTRO_FONT::Measure(const char *str, int size, int flags, const char *sample, int *outHalf, int *outHeight)
{
    int fontId = GetFont((char *)str, size);
    int totalWidth = 0;
    if (m_fonts[fontId].bold)
        totalWidth = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(sample); ++i)
    {
        totalWidth += abs(m_fonts[fontId].glyphs[(unsigned char)sample[i]].cx);
    }
    if (outHalf)
        *outHalf = totalWidth >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
}

void INTRO_FONT::MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight)
{
    int totalWidth = 0;
    if (m_fonts[fontId].bold)
        totalWidth = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(str); ++i)
    {
        totalWidth += abs(m_fonts[fontId].glyphs[(unsigned char)str[i]].cx);
    }
    if (outWidth)
        *outWidth = totalWidth >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
}

void INTRO_FONT::BlendSurfaces(int destSurface, int srcSurface)
{
    dword *srcPixels = (dword *)m_api2d->LockSprite(srcSurface);
    g_blendSrcPitch = m_api2d->GetSpriteRect(srcSurface, 0);
    WORD *dstPixels = (WORD *)m_api2d->LockSprite(destSurface);
    g_blendDstPitch = m_api2d->GetSpriteRect(destSurface, 0);
    g_blendTransparentColor = 0;
    if (m_api2d->IsScreenFlipped())
    {
        g_blendBlueShift = 11;
        g_blendGreenMask = 0x3F003F;
        if (m_hasAvg)
            g_blendTransparentColor = ((dword)m_avgB >> 3) + 8 * ((m_avgG & 0x1FFFFFFC) + 32 * (m_avgR & 0xFFFFF8));
        else
            g_blendTransparentColor = 0;
    }
    else
    {
        g_blendBlueShift = 10;
        g_blendGreenMask = 0x1F001F;
        if (m_hasAvg)
            g_blendTransparentColor = ((dword)m_avgB >> 3) + 4 * ((m_avgG & 0x3FFFFFF8) + 32 * (m_avgR & 0x1FFFFF8));
        else
            g_blendTransparentColor = 0;
    }

    RECT dstBounds;
    m_api2d->GetSpriteRect(destSurface, &dstBounds);
    g_blendWidth = dstBounds.right;
    g_blendHeight = dstBounds.bottom;
    g_blendRow = 0;
    dword *src = srcPixels;
    WORD *dst = dstPixels;
    dword srcPitch = g_blendSrcPitch / sizeof(dword);
    dword dstPitch = g_blendDstPitch / sizeof(WORD);
    do
    {
        dword *srcRow = src;
        WORD *dstRow = dst;
        g_blendCol = 0;
        do
        {
            dword src0 = srcRow[0];
            dword *nextRow = srcRow + srcPitch;
            dword src1 = *nextRow;
            dword outPixel = src1 | src0;
            if (outPixel)
            {
                dword pixel0 =
                    ((unsigned __int16)((src0 & 0xFFFF0000) == 0 ? g_blendTransparentColor : 0) << 16) | src0;
                dword pixel1 =
                    ((unsigned __int16)((src1 & 0xFFFF0000) == 0 ? g_blendTransparentColor : 0) << 16) | src1;
                pixel0 = (unsigned __int16)((pixel0 & 0xFFFF) == 0 ? g_blendTransparentColor : 0) | pixel0;
                pixel1 = (unsigned __int16)((pixel1 & 0xFFFF) == 0 ? g_blendTransparentColor : 0) | pixel1;
                g_blendPixel0 = pixel0;
                g_blendPixel1 = pixel1;
                unsigned int lowSum = (g_blendPixel0 & 0x1F001F) + (g_blendPixel1 & 0x1F001F);
                unsigned int lowAvg = ((lowSum & 0xFF) + ((lowSum >> 16) & 0xFF)) >> 2;
                unsigned int highSum =
                    ((g_blendPixel0 >> g_blendBlueShift) & 0x1F001F) + ((g_blendPixel1 >> g_blendBlueShift) & 0x1F001F);
                unsigned int highAvg = ((highSum & 0xFF) + ((highSum >> 16) & 0xFF)) >> 2;
                outPixel = (highAvg << g_blendBlueShift) | lowAvg;
                unsigned int greenSum =
                    ((g_blendPixel0 >> 5) & g_blendGreenMask) + ((g_blendPixel1 >> 5) & g_blendGreenMask);
                unsigned int greenAvg = ((greenSum + (greenSum >> 16)) >> 2) & g_blendGreenMask;
                outPixel |= greenAvg << 5;
            }
            ++srcRow;
            *dstRow++ = (WORD)outPixel;
            ++g_blendCol;
        } while (g_blendWidth > (unsigned int)g_blendCol);
        dst += dstPitch;
        ++g_blendRow;
        src += srcPitch * 2;
    } while (g_blendHeight > (unsigned int)g_blendRow);

    m_api2d->UnlockSprite(destSurface, dstPixels);
    m_api2d->UnlockSprite(srcSurface, srcPixels);
}

void INTRO_FONT::ClipBlit(dword surface, RECT *srcRect, RECT *destRect)
{
    if ((int)surface < 0)
        return;
    RECT bounds;
    m_api2d->GetSpriteRect(surface, &bounds);
    int destBottom = destRect->bottom;
    int destLeft = destRect->left;
    int destWidth = destRect->right - destRect->left;
    int destTop = destRect->top;
    int destHeight = destBottom - destTop;
    int srcRight = srcRect->right;
    int srcLeft = srcRect->left;
    float scaleX = (float)destWidth / (float)(srcRight - srcLeft);
    int srcBottom = srcRect->bottom;
    int origDestLeft = destLeft;
    int srcTop = srcRect->top;
    float scaleY = (float)destHeight / (float)(srcBottom - srcTop);
    if (destLeft < 0)
    {
        destRect->left = 0;
        long clippedSrcLeft = (long)((double)srcLeft - (double)destLeft * scaleX);
        destLeft = origDestLeft;
        srcRect->left = clippedSrcLeft;
    }
    if (destTop < 0)
    {
        destRect->top = 0;
        long clippedSrcTop = (long)((double)srcTop - (double)destTop * scaleY);
        destLeft = origDestLeft;
        srcRect->top = clippedSrcTop;
    }
    if (destWidth + destLeft > bounds.right)
    {
        int excessWidth = destWidth - bounds.right;
        destRect->right = bounds.right;
        srcRect->right = (long)((double)srcRight - (double)(destLeft + excessWidth) * scaleX);
    }
    if (destTop + destHeight > bounds.bottom)
    {
        int excessHeight = destHeight - bounds.bottom;
        destRect->bottom = bounds.bottom;
        srcRect->bottom = (long)((double)srcBottom - (double)(destTop + excessHeight) * scaleY);
    }
}
