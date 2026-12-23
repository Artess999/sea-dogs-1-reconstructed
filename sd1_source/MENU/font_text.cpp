#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "MENU_font.h"
#include "MENU_path.h"
#include "MENU_2d.h"

// ---------------------------------------------------------------------------
// Font manager (0x9FD6C bytes): 196 entries of 0xD0C bytes plus the 0x3C-byte
// tail that holds glyphs 251..255 of the last entry and the font count.
// ---------------------------------------------------------------------------

MenuFont::MenuFont(VAPI *api, API2D *)
{
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = 5;
    rc.bottom = 5;

    m_api = api;
    m_api2d = reinterpret_cast<API2D *>(m_api->GetService(m_api->GetLayerId(), 1));
    if (m_api && m_api2d)
    {
        m_path = new MenuPath(g_strFontsIni, g_strResourceIni_3, (const char *)g_fontLanguage);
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

MenuFont::~MenuFont()
{
    for (int i = 0; i < m_tail.fontCount; ++i)
        DeleteObject(m_fonts[i].font);
    m_api2d->ReleaseSpriteDC(m_surface, m_hdc);
    m_api2d->ReleaseSprite(m_surface);
    MenuPath *path = m_path;
    if (path)
    {
        MenuEmptyCallback(path);
        operator delete(path);
    }
    m_tail.fontCount = 0;
}

int MenuFont::GetFont(char *faceName, int size)
{
    float scale = m_scale;
    float userScale = 1.0f;
    if (!faceName)
        return -1;

    int charset = 0;
    int cWeight = 400;
    char pszFaceName[256];
    strcpy(pszFaceName, faceName);

    ENGINE_CONFIG *info = reinterpret_cast<ENGINE_CONFIG *>(m_api->GetGameConfig());
    if (info)
    {
        sscanf(m_path->GetKey(info->language, faceName), g_strFormatFontSpec, &userScale, &cWeight, &charset,
               pszFaceName);
    }

    int height = (int)((double)size * (double)scale * (double)userScale);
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

    MENU_FONT_ENTRY *entry = &m_fonts[index];
    entry->font = CreateFontA(2 * height, 0, 0, 0, cWeight, 0, 0, 0, charset != 0 ? 204 : 1, 2, 0, 1, 2, pszFaceName);
    entry->height = height;
    strcpy(entry->faceName, faceName);
    entry->bold = 0;
    if (!_strcmpi(_strlwr(entry->faceName), g_strBoldFontName))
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
        if (cx == 0)
            cx = 5;
        if (ch < 251)
            entry->glyphs[ch].cx = cx;
        else if (index < 195)
            m_fonts[index + 1].wrap[ch - 251].cx = cx;
        else
            m_tail.wrap[ch - 251].cx = cx;
    }
    entry->glyphs[10].cx = 0;
    entry->glyphs[13].cx = 0;
    SelectObject(m_hdc, oldFont);
    m_tail.fontCount = count + 1;
    return index;
}

int MenuFont::GetFontId(const char *faceName, int size)
{
    return GetFont((char *)faceName, size);
}

int *MenuFont::MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight)
{
    int width = 0;
    if (m_fonts[fontId].bold)
        width = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(str); ++i)
    {
        unsigned char c = (unsigned char)str[i];
        width += abs(m_fonts[fontId].glyphs[c].cx);
    }
    if (outWidth)
        *outWidth = width >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
    return outHeight;
}

int *MenuFont::MeasureText(char *faceName, int size, int, const char *chars, int *outWidth, int *outHeight)
{
    int fontId = GetFont(faceName, size);
    int width = 0;
    if (m_fonts[fontId].bold)
        width = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(chars); ++i)
    {
        unsigned char c = (unsigned char)chars[i];
        width += abs(m_fonts[fontId].glyphs[c].cx);
    }
    if (outWidth)
        *outWidth = width >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
    return outHeight;
}

void MenuFont::BlendSurfaces(int destSurface, int sourceSurface)
{
    dword *src = reinterpret_cast<dword *>(m_api2d->LockSprite(sourceSurface));
    g_srcPitch = m_api2d->GetSpriteRect(sourceSurface, 0);
    WORD *dst = reinterpret_cast<WORD *>(m_api2d->LockSprite(destSurface));
    g_dstPitch = m_api2d->GetSpriteRect(destSurface, 0);
    g_blendFillColor = 0;
    if (m_api2d->IsScreenFlipped())
    {
        g_blendShift = 11;
        g_blendGreenMask = 0x3F003F;
        if (m_hasAvg)
            g_blendFillColor =
                ((dword)m_avgB >> 3) + 8 * (((dword)m_avgG & 0x1FFFFFFC) + 32 * ((dword)m_avgR & 0xFFFFF8));
        else
            g_blendFillColor = 0;
    }
    else
    {
        g_blendShift = 10;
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
            dword raw0 = row[0];
            dword raw1 = row[srcPitch];
            dword value = raw1 | raw0;
            if (value)
            {
                dword pixel0 = raw0;
                if ((pixel0 & 0xFFFF0000) == 0)
                    pixel0 |= (WordToDword(g_blendFillColor)) << 16;
                if ((pixel0 & 0xFFFF) == 0)
                    pixel0 |= WordToDword(g_blendFillColor);
                dword pixel1 = raw1;
                if ((pixel1 & 0xFFFF0000) == 0)
                    pixel1 |= (WordToDword(g_blendFillColor)) << 16;
                if ((pixel1 & 0xFFFF) == 0)
                    pixel1 |= WordToDword(g_blendFillColor);
                g_blendPixel0 = pixel0;
                g_blendPixel1 = pixel1;

                unsigned int lo = (g_blendPixel0 & 0x1F001F) + (g_blendPixel1 & 0x1F001F);
                unsigned int ch = ((lo & 0xFF) + ((lo >> 16) & 0xFF)) >> 2;
                unsigned int sh =
                    ((g_blendPixel0 >> g_blendShift) & 0x1F001F) + ((g_blendPixel1 >> g_blendShift) & 0x1F001F);
                unsigned int bl = ((sh & 0xFF) + ((sh >> 16) & 0xFF)) >> 2;
                value = (bl << g_blendShift) | ch;
                unsigned int gs = ((g_blendPixel0 >> 5) & g_blendGreenMask) + ((g_blendPixel1 >> 5) & g_blendGreenMask);
                unsigned int gv = ((gs + (gs >> 16)) >> 2) & g_blendGreenMask;
                value |= gv << 5;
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

void MenuFont::ClipBlit(int surface, RECT *sourceRect, RECT *destRect)
{
    if (surface < 0)
        return;

    RECT bounds;
    m_api2d->GetSpriteRect(surface, &bounds);
    int destBottom = destRect->bottom;
    int destLeft = destRect->left;
    int destWidth = destRect->right - destRect->left;
    int destTop = destRect->top;
    int destHeight = destBottom - destTop;
    int srcRight = sourceRect->right;
    int srcLeft = sourceRect->left;
    double scaleX = (double)destWidth / (double)(srcRight - srcLeft);
    int srcBottom = sourceRect->bottom;
    int origDestLeft = destLeft;
    int srcTop = sourceRect->top;
    float scaleY = (float)destHeight / (float)(srcBottom - srcTop);
    if (destLeft < 0)
    {
        destRect->left = 0;
        long newSrcLeft = (long)((double)srcLeft - (double)destLeft * scaleX);
        destLeft = origDestLeft;
        sourceRect->left = newSrcLeft;
    }
    if (destTop < 0)
    {
        destRect->top = 0;
        long newSrcTop = (long)((double)srcTop - (double)destTop * scaleY);
        destLeft = origDestLeft;
        sourceRect->top = newSrcTop;
    }
    if (destWidth + destLeft > bounds.right)
    {
        int rightOverflow = destWidth - bounds.right;
        destRect->right = bounds.right;
        sourceRect->right = (long)((double)srcRight - (double)(destLeft + rightOverflow) * scaleX);
    }
    if (destTop + destHeight > bounds.bottom)
    {
        int bottomOverflow = destHeight - bounds.bottom;
        destRect->bottom = bounds.bottom;
        sourceRect->bottom = (long)((double)srcBottom - (double)(destTop + bottomOverflow) * scaleY);
    }
}

// ---------------------------------------------------------------------------
// Text drawing (0x10010FB0).
// ---------------------------------------------------------------------------
LONG __cdecl MenuDrawText(MenuFont *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                          COLORREF color, const char *fmt, ...)
{
    LONG result;
    int fontId;
    int drawSurface;
    HDC hdc;
    int compositeSurface;
    int targetY;
    int xPositioned;
    int targetX;
    int yPositioned;
    HGDIOBJ oldFont;
    RECT textRect;
    RECT rc;
    RECT scaledTextRect;
    int alignRight;
    int workSurface;
    int alignCenterX;
    int w;
    int hgt;
    int alignCenterY;
    int alignBottom;
    RECT blitSourceRect;
    RECT blitDestRect;
    RECT surfaceRect;
    char chText[2048];
    va_list va;

    va_start(va, fmt);
    xPositioned = 0;
    yPositioned = 0;
    vsprintf(chText, fmt, va);
    result = font->GetFont(face, size);
    fontId = result;
    if (result >= 0)
    {
        font->MeasureFont(fontId, chText, &w, &hgt);
        result = w;
        textRect.left = 0;
        textRect.right = w;
        textRect.top = 0;
        textRect.bottom = hgt;
        if (w > 0 && hgt > 0)
        {
            workSurface = (int)font->m_api2d->CreateSprite(&textRect);
            rc = textRect;
            result = 2 * (textRect.right - textRect.left);
            scaledTextRect.left = 0;
            scaledTextRect.top = 0;
            scaledTextRect.right = result;
            scaledTextRect.bottom = 2 * (textRect.bottom - textRect.top);
            if (result != 0)
            {
                if (scaledTextRect.bottom != 0)
                {
                    drawSurface = (int)font->m_api2d->CreateSprite(&scaledTextRect);
                    alignCenterX = flags & 1;
                    if (alignCenterX != 0)
                    {
                        OffsetRect(&rc, (LONG)(x - textRect.right * g_half), 0);
                        xPositioned = 1;
                    }
                    alignCenterY = flags & 4;
                    if (alignCenterY != 0)
                    {
                        OffsetRect(&rc, 0, (LONG)(y - textRect.bottom * g_half));
                        yPositioned = 1;
                    }
                    alignRight = flags & 2;
                    if (alignRight != 0)
                    {
                        OffsetRect(&rc, x - textRect.right, 0);
                        xPositioned = 1;
                    }
                    alignBottom = flags & 8;
                    if (alignBottom != 0)
                    {
                        OffsetRect(&rc, 0, y - textRect.bottom);
                        yPositioned = 1;
                    }
                    if (!xPositioned)
                        OffsetRect(&rc, x, 0);
                    if (!yPositioned)
                        OffsetRect(&rc, 0, y);
                    font->m_api2d->DrawSpriteBlend(0, drawSurface, surface, &scaledTextRect, &rc, 0);
                    hdc = font->m_api2d->GetSpriteDC(drawSurface);
                    SetBkMode(hdc, 1);
                    SetTextColor(hdc, color);
                    oldFont = SelectObject(hdc, font->m_fonts[fontId].font);
                    DrawTextA(hdc, chText, strlen(chText), &scaledTextRect, ((flags2 & 1) == 0) | 4);
                    SelectObject(hdc, oldFont);
                    font->m_api2d->ReleaseSpriteDC(drawSurface, hdc);
                    compositeSurface = workSurface;
                    font->BlendSurfaces(workSurface, drawSurface);
                    font->m_api2d->GetSpriteRect(compositeSurface, &surfaceRect);
                    targetY = y;
                    targetX = x;
                    if (alignCenterX)
                        targetX = (LONG)(x - textRect.right * g_half);
                    if (alignCenterY)
                        targetY = (LONG)(y - textRect.bottom * g_half);
                    if (alignRight)
                        targetX -= textRect.right;
                    if (alignBottom)
                        targetY -= textRect.bottom;
                    if (compositeSurface >= 0)
                    {
                        font->m_api2d->GetSpriteRect(compositeSurface, &blitSourceRect);
                        blitDestRect = blitSourceRect;
                        OffsetRect(&blitDestRect, targetX, targetY);
                        font->ClipBlit(surface, &blitSourceRect, &blitDestRect);
                        font->m_api2d->DrawSpriteBlend(0, surface, compositeSurface, &blitDestRect, &blitSourceRect, 1);
                    }
                    font->m_api2d->ReleaseSprite(compositeSurface);
                    return (LONG)font->m_api2d->ReleaseSprite(drawSurface);
                }
            }
        }
    }
    return result;
}
