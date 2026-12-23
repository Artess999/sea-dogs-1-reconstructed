// Font manager and text drawing.
#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "MAP.h"

static dword g_blendSrcPitch = 0;
static dword g_blendDstPitch = 0;
static dword g_blendAverage = 0;
static byte g_blendShift = 0;
static dword g_blendMask = 0;
static dword g_blendWidth = 0;
static dword g_blendHeight = 0;
static dword g_blendRow = 0;
static dword g_blendCol = 0;
static dword g_blendP0 = 0;
static dword g_blendP1 = 0;

// ---------------------------------------------------------------------------
// Font manager (0x9FD6C bytes).
// ---------------------------------------------------------------------------
MAP_FONT::MAP_FONT(VAPI *api, API2D *)
{
    RECT rc = {0, 0, 5, 5};
    m_api = api;
    m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    if (m_api && m_api2d)
    {
        m_path = new MAP_PATH(g_fontsIniFilename, g_iniResourceDir, g_fontLang);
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
        OutputDebugStringA(g_fontInitErrorMessage);
    }
}

MAP_FONT::~MAP_FONT()
{
    for (int i = 0; i < m_tail.fontCount; ++i)
        DeleteObject(m_fonts[i].font);
    m_api2d->ReleaseSpriteDC(m_surface, m_hdc);
    m_api2d->ReleaseSprite(m_surface);
    delete m_path;
    m_tail.fontCount = 0;
}

int MAP_FONT::GetFont(char *faceName, int size)
{
    float fontScale = 1.0f;
    float scale = m_scale;
    if (!faceName)
        return -1;

    int charsetFlag = 0;
    int cWeight = 400;
    char pszFaceName[256];
    strcpy(pszFaceName, faceName);

    MAP_GAME_INFO *info = reinterpret_cast<MAP_GAME_INFO *>(m_api->GetGameConfig());
    if (info)
    {
        sscanf(m_path->GetKey(info->name, faceName), g_fontConfigFormat, &fontScale, &cWeight, &charsetFlag,
               pszFaceName);
    }

    int height = (int)(size * scale * fontScale);
    int index = 0;
    if (m_tail.fontCount > 0)
    {
        for (; index < m_tail.fontCount; ++index)
        {
            if (m_fonts[index].height == height && _strcmpi(faceName, m_fonts[index].faceName) == 0)
                return index;
        }
    }

    MAP_FONT_ENTRY *entry = &m_fonts[index];
    entry->font =
        CreateFontA(2 * height, 0, 0, 0, cWeight, 0, 0, 0, charsetFlag != 0 ? 204 : 1, 2, 0, 1, 2, pszFaceName);
    entry->height = height;
    strcpy(entry->faceName, faceName);
    entry->bold = 0;
    if (!_strcmpi(_strlwr(entry->faceName), g_boldFontName))
        entry->bold = 1;

    HGDIOBJ oldFont = SelectObject(m_hdc, entry->font);
    char letter[2];
    letter[1] = 0;
    SIZE sz;
    for (int ch = 0; ch < 256; ++ch)
    {
        letter[0] = (char)ch;
        GetTextExtentPoint32A(m_hdc, letter, 1, &sz);
        m_fonts[index].glyphs[ch].cx = sz.cx;
        if (m_fonts[index].glyphs[ch].cx <= 0)
            m_fonts[index].glyphs[ch].cx = 5;
    }
    m_fonts[index].glyphs[10].cx = 0;
    m_fonts[index].glyphs[13].cx = 0;
    SelectObject(m_hdc, oldFont);
    m_tail.fontCount = m_tail.fontCount + 1;
    return index;
}

int MAP_FONT::GetFontId(const char *faceName, int size)
{
    return GetFont((char *)faceName, size);
}

int *MAP_FONT::MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight)
{
    int width = 0;
    if (m_fonts[fontId].bold)
        width = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(str); ++i)
    {
        unsigned char ch = (unsigned char)str[i];
        int cx = m_fonts[fontId].glyphs[ch].cx;
        width += abs(cx);
    }
    if (outWidth)
        *outWidth = width >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
    return outHeight;
}

int *MAP_FONT::MeasureText(char *faceName, int size, int flags, const char *chars, int *outWidth, int *outHeight)
{
    int fontId = GetFont(faceName, size);
    int width = 0;
    if (m_fonts[fontId].bold)
        width = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(chars); ++i)
    {
        unsigned char ch = (unsigned char)chars[i];
        int cx = m_fonts[fontId].glyphs[ch].cx;
        width += abs(cx);
    }
    if (outWidth)
        *outWidth = width >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
    return outHeight;
}

void MAP_FONT::BlendSurfaces(int destSurface, int srcSurface)
{
    dword *src = (dword *)m_api2d->LockSprite(srcSurface);
    g_blendSrcPitch = m_api2d->GetSpriteRect(srcSurface, 0);
    WORD *dst = (WORD *)m_api2d->LockSprite(destSurface);
    g_blendDstPitch = m_api2d->GetSpriteRect(destSurface, 0);
    g_blendAverage = 0;
    if (m_api2d->IsScreenFlipped())
    {
        g_blendShift = 11;
        g_blendMask = 0x3F003F;
        if (m_hasAvg)
            g_blendAverage =
                ((dword)m_avgB >> 3) + 8 * (((dword)m_avgG & 0x1FFFFFFC) + 32 * ((dword)m_avgR & 0xFFFFF8));
        else
            g_blendAverage = 0;
    }
    else
    {
        g_blendShift = 10;
        g_blendMask = 0x1F001F;
        if (m_hasAvg)
            g_blendAverage =
                ((dword)m_avgB >> 3) + 4 * (((dword)m_avgG & 0x3FFFFFF8) + 32 * ((dword)m_avgR & 0x1FFFFF8));
        else
            g_blendAverage = 0;
    }

    RECT info;
    m_api2d->GetSpriteRect(destSurface, &info);
    g_blendWidth = info.right;
    g_blendHeight = info.bottom;
    g_blendRow = 0;

    dword srcPitch = g_blendSrcPitch / sizeof(dword);
    dword dstPitch = g_blendDstPitch / sizeof(WORD);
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
                dword color0 = pixel0;
                if ((color0 & 0xFFFF0000) == 0)
                    color0 |= (WordToDword(g_blendAverage)) << 16;
                if ((color0 & 0xFFFF) == 0)
                    color0 |= WordToDword(g_blendAverage);
                dword color1 = pixel1;
                if ((color1 & 0xFFFF0000) == 0)
                    color1 |= (WordToDword(g_blendAverage)) << 16;
                if ((color1 & 0xFFFF) == 0)
                    color1 |= WordToDword(g_blendAverage);
                g_blendP0 = color0;
                g_blendP1 = color1;

                unsigned int lowColorSum = (g_blendP0 & 0x1F001F) + (g_blendP1 & 0x1F001F);
                unsigned int lowColorAvg = ((lowColorSum & 0xFF) + ((lowColorSum >> 16) & 0xFF)) >> 2;
                unsigned int highColorSum =
                    ((g_blendP0 >> g_blendShift) & 0x1F001F) + ((g_blendP1 >> g_blendShift) & 0x1F001F);
                unsigned int highColorAvg = ((highColorSum & 0xFF) + ((highColorSum >> 16) & 0xFF)) >> 2;
                value = (highColorAvg << g_blendShift) | lowColorAvg;
                unsigned int greenSum = ((g_blendP0 >> 5) & g_blendMask) + ((g_blendP1 >> 5) & g_blendMask);
                unsigned int greenAvg = ((greenSum + (greenSum >> 16)) >> 2) & g_blendMask;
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
    m_api2d->UnlockSprite(srcSurface, src);
}

void MAP_FONT::ClipBlit(int surface, RECT *sourceRect, RECT *destRect)
{
    if (surface < 0)
        return;
    RECT bounds;
    m_api2d->GetSpriteRect(surface, &bounds);
    int destLeft = destRect->left;
    int destTop = destRect->top;
    int destWidth = destRect->right - destRect->left;
    int destHeight = destRect->bottom - destRect->top;
    int sourceRight = sourceRect->right;
    int sourceLeft = sourceRect->left;
    float scaleX = (float)destWidth / (float)(sourceRight - sourceLeft);
    int sourceTop = sourceRect->top;
    int sourceBottom = sourceRect->bottom;
    float scaleY = (float)destHeight / (float)(sourceBottom - sourceTop);
    if (destLeft < 0)
    {
        destRect->left = 0;
        sourceRect->left = (long)(sourceLeft - destLeft * scaleX);
    }
    if (destTop < 0)
    {
        destRect->top = 0;
        sourceRect->top = (long)(sourceTop - destTop * scaleY);
    }
    if (destWidth + destLeft > bounds.right)
    {
        destRect->right = bounds.right;
        sourceRect->right = (long)(sourceRight - (destLeft + destWidth - bounds.right) * scaleX);
    }
    if (destTop + destHeight > bounds.bottom)
    {
        destRect->bottom = bounds.bottom;
        sourceRect->bottom = (long)(sourceBottom - (destTop + destHeight - bounds.bottom) * scaleY);
    }
}

// ---------------------------------------------------------------------------
// Text drawing (0x1000D840).
// ---------------------------------------------------------------------------
long __cdecl MapDrawText(MAP_FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                         COLORREF color, const char *fmt, ...)
{
    int fontId;
    int drawSurface;
    HDC hdc;
    int blendedImage;
    int drawY;
    int hasXOffset;
    int drawX;
    int hasYOffset;
    HGDIOBJ oldFont;
    RECT textRect;
    RECT placedRect;
    RECT scaledRect;
    int alignRight;
    int textSurface;
    int alignCenterX;
    int width;
    int alignCenterY;
    int hgt;
    int alignBottom;
    RECT imageRect;
    RECT targetRect;
    RECT surfaceRect;
    char formattedText[2048];
    va_list va;

    va_start(va, fmt);
    hasXOffset = 0;
    hasYOffset = 0;
    vsprintf(formattedText, fmt, va);
    fontId = font->GetFont(face, size);
    if (fontId >= 0)
    {
        font->MeasureFont(fontId, formattedText, &width, &hgt);
        textRect.left = 0;
        textRect.right = width;
        textRect.top = 0;
        textRect.bottom = hgt;
        if (width > 0 && hgt > 0)
        {
            textSurface = (int)font->m_api2d->CreateSprite(&textRect);
            scaledRect = textRect;
            placedRect = textRect;
            scaledRect.right = scaledRect.right - scaledRect.left;
            scaledRect.left = 0;
            scaledRect.bottom = scaledRect.bottom - scaledRect.top;
            scaledRect.top = 0;
            scaledRect.right += scaledRect.right;
            scaledRect.bottom += scaledRect.bottom;
            if (scaledRect.right != 0)
            {
                if (scaledRect.bottom != 0)
                {
                    drawSurface = (int)font->m_api2d->CreateSprite(&scaledRect);
                    alignCenterX = flags & 1;
                    if ((flags & 1) != 0)
                    {
                        OffsetRect(&placedRect, (LONG)(x - textRect.right * g_half), 0);
                        hasXOffset = 1;
                    }
                    alignCenterY = flags & 4;
                    if ((flags & 4) != 0)
                    {
                        OffsetRect(&placedRect, 0, (LONG)(y - textRect.bottom * g_half));
                        hasYOffset = 1;
                    }
                    alignRight = flags & 2;
                    if ((flags & 2) != 0)
                    {
                        OffsetRect(&placedRect, x - textRect.right, 0);
                        hasXOffset = 1;
                    }
                    alignBottom = flags & 8;
                    if ((flags & 8) != 0)
                    {
                        OffsetRect(&placedRect, 0, y - textRect.bottom);
                        hasYOffset = 1;
                    }
                    if (!hasXOffset)
                        OffsetRect(&placedRect, x, 0);
                    if (!hasYOffset)
                        OffsetRect(&placedRect, 0, y);
                    font->m_api2d->DrawSpriteBlend(0, drawSurface, surface, &scaledRect, &placedRect, 0);
                    hdc = font->m_api2d->GetSpriteDC(drawSurface);
                    SetBkMode(hdc, 1);
                    SetTextColor(hdc, color);
                    oldFont = SelectObject(hdc, font->m_fonts[fontId].font);
                    DrawTextA(hdc, formattedText, strlen(formattedText), &scaledRect, ((flags2 & 1) == 0) | 4);
                    SelectObject(hdc, oldFont);
                    font->m_api2d->ReleaseSpriteDC(drawSurface, hdc);
                    blendedImage = textSurface;
                    font->BlendSurfaces(textSurface, drawSurface);
                    font->m_api2d->GetSpriteRect(blendedImage, &surfaceRect);
                    drawY = y;
                    drawX = x;
                    if (alignCenterX)
                        drawX = (LONG)(x - textRect.right * g_half);
                    if (alignCenterY)
                        drawY = (LONG)(y - textRect.bottom * g_half);
                    if (alignRight)
                        drawX -= textRect.right;
                    if (alignBottom)
                        drawY -= textRect.bottom;
                    if (blendedImage >= 0)
                    {
                        font->m_api2d->GetSpriteRect(blendedImage, &imageRect);
                        targetRect = imageRect;
                        OffsetRect(&targetRect, drawX, drawY);
                        font->ClipBlit(surface, &imageRect, &targetRect);
                        font->m_api2d->DrawSpriteBlend(0, surface, blendedImage, &targetRect, &imageRect, 1);
                    }
                    font->m_api2d->ReleaseSprite(blendedImage);
                    return (long)font->m_api2d->ReleaseSprite(drawSurface);
                }
            }
        }
    }
}
