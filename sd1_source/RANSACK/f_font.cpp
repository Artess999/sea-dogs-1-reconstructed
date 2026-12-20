#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "RANSACK_2d.h"
#include "RANSACK_path.h"

// ---------------------------------------------------------------------------
// Font manager (0x9FD6C bytes).
// ---------------------------------------------------------------------------
RansackFont::RansackFont(VAPI *api, API2D *)
{
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = 5;
    rc.bottom = 5;

    m_api = api;
    m_api2d = reinterpret_cast<API2D *>(api->GetService(api->GetLayerId(), 1));
    if (m_api && m_api2d)
    {
        m_path = new RansackPath(g_strFontsIni, g_strResourceIni, g_fontLanguage);
        m_tail.fontCount = 0;
        m_scale = 1.0f;
        m_surface = m_api2d->CreateSprite(&rc);
        m_hdc = m_api2d->GetSpriteDC(m_surface);
        SetMapMode(m_hdc, MM_TEXT);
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

RansackFont::~RansackFont()
{
    for (int i = 0; i < m_tail.fontCount; ++i)
        DeleteObject(m_fonts[i].font);
    m_api2d->ReleaseSpriteDC(m_surface, m_hdc);
    m_api2d->ReleaseSprite(m_surface);
    if (m_path)
        delete m_path;
    m_tail.fontCount = 0;
}

int RansackFont::GetFont(char *faceName, int size)
{
    float fontScale = m_scale;
    float configScale = 1.0f;
    if (!faceName)
        return -1;

    int charsetFlag = 0;
    int cWeight = 400;
    char pszFaceName[256];
    strcpy(pszFaceName, faceName);

    RANSACK_GAME_INFO *info = reinterpret_cast<RANSACK_GAME_INFO *>(m_api->GetGameConfig());
    if (info)
    {
        sscanf(m_path->GetKey(info->m_name, faceName), g_strFormatFontSpec, &configScale, &cWeight, &charsetFlag,
               pszFaceName);
    }

    int height = (int)((double)size * (double)fontScale * (double)configScale);
    int index = 0;
    int count = m_tail.fontCount;
    if (count > 0)
    {
        for (; index < count; ++index)
        {
            if (m_fonts[index].height == height && _strcmpi(faceName, m_fonts[index].faceName) == 0)
                return index;
        }
    }

    RANSACK_FONT_ENTRY *entry = &m_fonts[index];
    entry->font =
        CreateFontA(2 * height, 0, 0, 0, cWeight, 0, 0, 0, charsetFlag != 0 ? 204 : 1, 2, 0, 1, 2, pszFaceName);
    entry->height = height;
    strcpy(entry->faceName, faceName);
    entry->bold = 0;
    char *lower = _strlwr(entry->faceName);
    if (!_strcmpi(lower, g_strBoldFontName))
        entry->bold = 1;

    HGDIOBJ oldFont = SelectObject(m_hdc, entry->font);
    char letter[2];
    letter[1] = 0;
    SIZE sz;
    for (int ch = 0; ch < 256; ++ch)
    {
        letter[0] = (char)ch;
        GetTextExtentPoint32A(m_hdc, letter, 1, &sz);
        int cx = sz.cx;
        if (cx <= 0)
            cx = 5;
        if (ch < 251)
            m_fonts[index].glyphs[ch].cx = cx;
        else if (index < 195)
            m_fonts[index + 1].wrap[ch - 251].cx = cx;
        else
            m_tail.wrap[ch - 251].cx = cx;
    }
    m_fonts[index].glyphs[10].cx = 0;
    m_fonts[index].glyphs[13].cx = 0;
    SelectObject(m_hdc, oldFont);
    m_tail.fontCount = count + 1;
    return index;
}

int RansackFont::GetFontId(const char *faceName, int size)
{
    return GetFont((char *)faceName, size);
}

int *RansackFont::MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight)
{
    int width = 0;
    if (m_fonts[fontId].bold)
        width = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(str); ++i)
    {
        unsigned char c = (unsigned char)str[i];
        int cx = m_fonts[fontId].glyphs[c].cx;
        width += abs(cx);
    }
    if (outWidth)
        *outWidth = width >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
    return outHeight;
}

int *RansackFont::MeasureText(char *faceName, int size, int, const char *chars, int *outWidth, int *outHeight)
{
    int fontId = GetFont(faceName, size);
    int width = 0;
    if (m_fonts[fontId].bold)
        width = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(chars); ++i)
    {
        unsigned char c = (unsigned char)chars[i];
        int cx = m_fonts[fontId].glyphs[c].cx;
        width += abs(cx);
    }
    if (outWidth)
        *outWidth = width >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
    return outHeight;
}

void RansackFont::BlendSurfaces(int destSurface, int sourceSurface)
{
    dword *src = (dword *)m_api2d->LockSprite(sourceSurface);
    g_srcPitch = m_api2d->GetSpriteRect(sourceSurface, 0);
    WORD *dst = (WORD *)m_api2d->LockSprite(destSurface);
    g_dstPitch = m_api2d->GetSpriteRect(destSurface, 0);
    g_blendFillColor = 0;
    if (m_api2d->IsScreenFlipped())
    {
        g_blendShift[0] = 11;
        g_blendGreenMask = 0x3F003F;
        if (m_hasAvg)
            g_blendFillColor =
                ((dword)m_avgB >> 3) + 8 * (((dword)m_avgG & 0x1FFFFFFC) + 32 * ((dword)m_avgR & 0xFFFFF8));
        else
            g_blendFillColor = 0;
    }
    else
    {
        g_blendShift[0] = 10;
        g_blendGreenMask = 0x1F001F;
        if (m_hasAvg)
            g_blendFillColor =
                ((dword)m_avgB >> 3) + 4 * (((dword)m_avgG & 0x3FFFFFF8) + 32 * ((dword)m_avgR & 0x1FFFFF8));
        else
            g_blendFillColor = 0;
    }

    RECT info;
    m_api2d->GetSpriteRect(destSurface, &info);
    g_blendWidth = info.right;
    g_blendHeight = info.bottom;
    g_blendRow = 0;

    dword srcPitch = g_srcPitch / sizeof(dword);
    dword dstPitch = g_dstPitch / sizeof(WORD);
    dword *srcRow = src;
    WORD *dstRow = dst;
    do
    {
        dword *row = srcRow;
        WORD *drow = dstRow;
        g_blendCol = 0;
        do
        {
            dword pixel0 = row[0];
            dword pixel1 = row[srcPitch];
            dword value = pixel1 | pixel0;
            if (value)
            {
                dword fillPixel0 = pixel0;
                if ((fillPixel0 & 0xFFFF0000) == 0)
                    fillPixel0 |= (WordToDword(g_blendFillColor)) << 16;
                if ((fillPixel0 & 0xFFFF) == 0)
                    fillPixel0 |= WordToDword(g_blendFillColor);
                dword fillPixel1 = pixel1;
                if ((fillPixel1 & 0xFFFF0000) == 0)
                    fillPixel1 |= (WordToDword(g_blendFillColor)) << 16;
                if ((fillPixel1 & 0xFFFF) == 0)
                    fillPixel1 |= WordToDword(g_blendFillColor);
                g_blendPixel0 = fillPixel0;
                g_blendPixel1 = fillPixel1;

                unsigned int channelSum = (g_blendPixel0 & 0x1F001F) + (g_blendPixel1 & 0x1F001F);
                unsigned int channelAvg = ((channelSum & 0xFF) + ((channelSum >> 16) & 0xFF)) >> 2;
                unsigned int shiftedSum =
                    ((g_blendPixel0 >> g_blendShift[0]) & 0x1F001F) + ((g_blendPixel1 >> g_blendShift[0]) & 0x1F001F);
                unsigned int shiftedAvg = ((shiftedSum & 0xFF) + ((shiftedSum >> 16) & 0xFF)) >> 2;
                value = (shiftedAvg << g_blendShift[0]) | channelAvg;
                unsigned int greenSum =
                    ((g_blendPixel0 >> 5) & g_blendGreenMask) + ((g_blendPixel1 >> 5) & g_blendGreenMask);
                unsigned int greenAvg = ((greenSum + (greenSum >> 16)) >> 2) & g_blendGreenMask;
                value |= greenAvg << 5;
            }
            ++row;
            *drow++ = (WORD)value;
            ++g_blendCol;
        } while (g_blendWidth > g_blendCol);
        dstRow += dstPitch;
        ++g_blendRow;
        srcRow += srcPitch * 2;
    } while (g_blendHeight > g_blendRow);

    m_api2d->UnlockSprite(destSurface, dst);
    m_api2d->UnlockSprite(sourceSurface, src);
}

void RansackFont::ClipBlit(int surface, RECT *srcRect, RECT *dstRect)
{
    if (surface < 0)
        return;
    RECT bounds;
    m_api2d->GetSpriteRect(surface, &bounds);
    int dstBottom = dstRect->bottom;
    int dstLeft = dstRect->left;
    int dstWidth = dstRect->right - dstRect->left;
    int dstTop = dstRect->top;
    int dstHeight = dstBottom - dstTop;
    int srcRight = srcRect->right;
    int srcLeft = srcRect->left;
    double scaleX = (double)dstWidth / (double)(srcRight - srcLeft);
    int srcBottom = srcRect->bottom;
    int originalDstLeft = dstLeft;
    int srcTop = srcRect->top;
    float scaleY = (float)dstHeight / (float)(srcBottom - srcTop);
    if (dstLeft < 0)
    {
        dstRect->left = 0;
        long clippedSrcLeft = (long)((double)srcLeft - (double)dstLeft * scaleX);
        dstLeft = originalDstLeft;
        srcRect->left = clippedSrcLeft;
    }
    if (dstTop < 0)
    {
        dstRect->top = 0;
        long clippedSrcTop = (long)((double)srcTop - (double)dstTop * scaleY);
        dstLeft = originalDstLeft;
        srcRect->top = clippedSrcTop;
    }
    if (dstWidth + dstLeft > bounds.right)
    {
        int rightOffset = dstWidth - bounds.right;
        dstRect->right = bounds.right;
        srcRect->right = (long)((double)srcRight - (double)(dstLeft + rightOffset) * scaleX);
    }
    if (dstTop + dstHeight > bounds.bottom)
    {
        int bottomOffset = dstHeight - bounds.bottom;
        dstRect->bottom = bounds.bottom;
        srcRect->bottom = (long)((double)srcBottom - (double)(dstTop + bottomOffset) * scaleY);
    }
}

// ---------------------------------------------------------------------------
// Text drawing (0x1000D840).
// ---------------------------------------------------------------------------
long __cdecl RansackDrawText(RansackFont *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                             COLORREF color, const char *fmt, ...)
{
    LONG result;
    int fontId;
    int scratchSurface;
    HDC hdc;
    int compositeSurface;
    int drawY;
    int xAligned;
    int drawX;
    int yAligned;
    HGDIOBJ oldFont;
    RECT measuredRect;
    RECT textRect;
    RECT renderRect;
    int alignRight;
    int renderSurface;
    int centerHorizontally;
    int w;
    int hgt;
    int centerVertically;
    int alignBottom;
    RECT sourceRect;
    RECT destRect;
    RECT surfaceRect;
    char chText[2048];
    va_list va;

    va_start(va, fmt);
    xAligned = 0;
    yAligned = 0;
    vsprintf(chText, fmt, va);
    result = font->GetFont(face, size);
    fontId = result;
    if (result >= 0)
    {
        font->MeasureFont(fontId, chText, &w, &hgt);
        result = w;
        measuredRect.left = 0;
        measuredRect.right = w;
        measuredRect.top = 0;
        measuredRect.bottom = hgt;
        if (w > 0 && hgt > 0)
        {
            renderSurface = (int)font->m_api2d->CreateSprite(&measuredRect);
            textRect = measuredRect;
            result = 2 * (measuredRect.right - measuredRect.left);
            renderRect.left = 0;
            renderRect.top = 0;
            renderRect.right = result;
            renderRect.bottom = 2 * (measuredRect.bottom - measuredRect.top);
            if (result != 0)
            {
                if (renderRect.bottom != 0)
                {
                    scratchSurface = (int)font->m_api2d->CreateSprite(&renderRect);
                    centerHorizontally = flags & 1;
                    if (centerHorizontally != 0)
                    {
                        OffsetRect(&textRect, (LONG)(x - measuredRect.right * 0.5f), 0);
                        xAligned = 1;
                    }
                    centerVertically = flags & 4;
                    if (centerVertically != 0)
                    {
                        OffsetRect(&textRect, 0, (LONG)(y - measuredRect.bottom * 0.5f));
                        yAligned = 1;
                    }
                    alignRight = flags & 2;
                    if (alignRight != 0)
                    {
                        OffsetRect(&textRect, x - measuredRect.right, 0);
                        xAligned = 1;
                    }
                    alignBottom = flags & 8;
                    if (alignBottom != 0)
                    {
                        OffsetRect(&textRect, 0, y - measuredRect.bottom);
                        yAligned = 1;
                    }
                    if (!xAligned)
                        OffsetRect(&textRect, x, 0);
                    if (!yAligned)
                        OffsetRect(&textRect, 0, y);
                    font->m_api2d->DrawSpriteBlend(0, scratchSurface, surface, &renderRect, &textRect, 0);
                    hdc = font->m_api2d->GetSpriteDC(scratchSurface);
                    SetBkMode(hdc, 1);
                    SetTextColor(hdc, color);
                    oldFont = SelectObject(hdc, font->m_fonts[fontId].font);
                    DrawTextA(hdc, chText, strlen(chText), &renderRect, ((flags2 & 1) == 0) | 4);
                    SelectObject(hdc, oldFont);
                    font->m_api2d->ReleaseSpriteDC(scratchSurface, hdc);
                    compositeSurface = renderSurface;
                    font->BlendSurfaces(renderSurface, scratchSurface);
                    font->m_api2d->GetSpriteRect(compositeSurface, &surfaceRect);
                    drawY = y;
                    drawX = x;
                    if (centerHorizontally)
                        drawX = (LONG)(x - measuredRect.right * 0.5f);
                    if (centerVertically)
                        drawY = (LONG)(y - measuredRect.bottom * 0.5f);
                    if (alignRight)
                        drawX -= measuredRect.right;
                    if (alignBottom)
                        drawY -= measuredRect.bottom;
                    if (compositeSurface >= 0)
                    {
                        font->m_api2d->GetSpriteRect(compositeSurface, &sourceRect);
                        destRect = sourceRect;
                        OffsetRect(&destRect, drawX, drawY);
                        font->ClipBlit(surface, &sourceRect, &destRect);
                        font->m_api2d->DrawSpriteBlend(0, surface, compositeSurface, &destRect, &sourceRect, 1);
                    }
                    font->m_api2d->ReleaseSprite(compositeSurface);
                    return (long)font->m_api2d->ReleaseSprite(scratchSurface);
                }
            }
        }
    }
    return result;
}
