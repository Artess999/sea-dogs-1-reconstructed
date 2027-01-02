#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "MAP.h"
#include "api2d.h"
#include "font_blend.h"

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

FONT::FONT(VAPI *api, API2D *)
{
    RECT rect = {0, 0, 5, 5};
    m_api = api;
    m_api2d = 0;
    m_surface = -1;
    m_hdc = 0;
    m_path = 0;
    m_hasAvg = 0;
    m_tail.m_fontCount = 0;
    m_scale = 1.0f;
    unk_18 = 0;
    unk_1C = 0;
    unk_20 = 0;
    if (m_api)
    {
        m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    }
    if (m_api && m_api2d)
    {
        m_path = new LOCALIZED_PATH("fonts.ini", "RESOURCE\\INI\\", g_fontLang);
        m_surface = m_api2d->CreateSprite(&rect);
        m_hdc = m_api2d->GetSpriteDC(m_surface);
        SetMapMode(m_hdc, MM_TEXT);
        unk_18 = 0x74;
        unk_1C = 0x45;
        unk_20 = 0x16;
    }
    else
    {
        OutputDebugStringA("ERROR: Newfont - API || API2D == NULL\x0a");
    }
}

FONT::~FONT()
{
    for (int i = 0; i < m_tail.m_fontCount; ++i)
        DeleteObject(m_fonts[i].font);
    if (m_api2d)
    {
        m_api2d->ReleaseSpriteDC(m_surface, m_hdc);
        m_api2d->ReleaseSprite(m_surface);
    }
    delete (LOCALIZED_PATH *)m_path;
    m_tail.m_fontCount = 0;
}

int FONT::GetFont(char *faceName, int size)
{
    float fontScale = 1.0f;
    float scale = m_scale;
    if (!faceName || !m_api || !m_hdc)
    {
        return INVALID_FONT;
    }

    int charsetFlag = 0;
    int cWeight = 400;
    char pszFaceName[FONT_FACE_NAME_CAPACITY];
    strncpy(pszFaceName, faceName, FONT_FACE_NAME_CAPACITY - 1);
    pszFaceName[FONT_FACE_NAME_CAPACITY - 1] = 0;

    ENGINE_CONFIG *info = reinterpret_cast<ENGINE_CONFIG *>(m_api->GetGameConfig());
    if (info && m_path)
    {
        sscanf(
            ((LOCALIZED_PATH *)m_path)->GetKey(info->language, faceName),
            "%f,%d,%d,%255s",
            &fontScale,
            &cWeight,
            &charsetFlag,
            pszFaceName);
    }

    int height = (int)(size * scale * fontScale);
    int index = 0;
    if (m_tail.m_fontCount > 0)
    {
        for (; index < m_tail.m_fontCount; ++index)
        {
            if (m_fonts[index].height == height && _strcmpi(faceName, m_fonts[index].faceName) == 0)
                return index;
        }
    }
    if (m_tail.m_fontCount >= FONT_CAPACITY)
    {
        return INVALID_FONT;
    }

    FONT_ENTRY *entry = &m_fonts[index];
    entry->font =
        CreateFontA(2 * height, 0, 0, 0, cWeight, 0, 0, 0, charsetFlag != 0 ? 204 : 1, 2, 0, 1, 2, pszFaceName);
    entry->height = height;
    strncpy(entry->faceName, faceName, FONT_FACE_NAME_CAPACITY - 1);
    entry->faceName[FONT_FACE_NAME_CAPACITY - 1] = 0;
    entry->bold = 0;
    if (!_strcmpi(_strlwr(entry->faceName), "seadogs"))
        entry->bold = 1;

    HGDIOBJ oldFont = SelectObject(m_hdc, entry->font);
    char letter[2];
    letter[1] = 0;
    SIZE sz;
    for (int ch = 0; ch < FONT_CHAR_COUNT; ++ch)
    {
        letter[0] = (char)ch;
        GetTextExtentPoint32A(m_hdc, letter, 1, &sz);
        unsigned int glyphWidth = sz.cx;
        if (glyphWidth == 0)
        {
            glyphWidth = 5;
        }
        SetGlyphWidth(index, ch, glyphWidth);
    }
    SetGlyphWidth(index, 10, 0);
    SetGlyphWidth(index, 13, 0);
    SelectObject(m_hdc, oldFont);
    m_tail.m_fontCount = m_tail.m_fontCount + 1;
    return index;
}

int FONT::GetFontId(const char *faceName, int size)
{
    return GetFont((char *)faceName, size);
}

int *FONT::MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight)
{
    if (fontId < 0 || fontId >= FONT_CAPACITY || fontId >= m_tail.m_fontCount || !str)
    {
        if (outWidth)
        {
            *outWidth = 0;
        }
        if (outHeight)
        {
            *outHeight = 0;
        }
        return 0;
    }
    int width = 0;
    if (m_fonts[fontId].bold)
        width = 2 * (int)GetGlyphWidth(fontId, 65);
    for (unsigned int i = 0; i < strlen(str); ++i)
    {
        unsigned char ch = (unsigned char)str[i];
        int cx = (int)GetGlyphWidth(fontId, ch);
        width += abs(cx);
    }
    if (outWidth)
        *outWidth = width >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
    return outHeight;
}

int *FONT::MeasureText(char *faceName, int size, int flags, const char *chars, int *outWidth, int *outHeight)
{
    return MeasureFont(GetFont(faceName, size), chars, outWidth, outHeight);
}

void FONT::BlendSurfaces(int destSurface, int srcSurface)
{
    if (!m_api2d)
    {
        return;
    }
    dword *srcPixels = (dword *)m_api2d->LockSprite(srcSurface);
    g_blendSrcPitch = m_api2d->GetSpriteRect(srcSurface, 0);
    WORD *dstPixels = (WORD *)m_api2d->LockSprite(destSurface);
    g_blendDstPitch = m_api2d->GetSpriteRect(destSurface, 0);
    g_blendAverage = 0;
    bool rgb565 = m_api2d->IsScreenFlipped() != 0;
    if (rgb565)
    {
        g_blendShift = 11;
        g_blendMask = 0x3F003F;
        if (!m_hasAvg)
            g_blendAverage = 0;
        else
            g_blendAverage = (m_avgB >> 3) + 8 * ((m_avgG & 0x1FFFFFFC) + 32 * (m_avgR & 0xFFFFF8));
    }
    else
    {
        g_blendShift = 10;
        g_blendMask = 0x1F001F;
        if (!m_hasAvg)
            g_blendAverage = 0;
        else
            g_blendAverage = (m_avgB >> 3) + 4 * ((m_avgG & 0x3FFFFFF8) + 32 * (m_avgR & 0x1FFFFF8));
    }

    RECT dstBounds;
    m_api2d->GetSpriteRect(destSurface, &dstBounds);
    g_blendWidth = dstBounds.right;
    g_blendHeight = dstBounds.bottom;
    dword sourcePitchWords = g_blendSrcPitch >> 1;
    dword destinationPitchWords = g_blendDstPitch >> 1;
    word *sourceWords = reinterpret_cast<word *>(srcPixels);
    word *destinationWords = reinterpret_cast<word *>(dstPixels);
    for (dword row = 0; row < g_blendHeight; ++row)
    {
        word *topRow = sourceWords + (row * 2) * sourcePitchWords;
        word *bottomRow = topRow + sourcePitchWords;
        word *destinationRow = destinationWords + row * destinationPitchWords;
        for (dword column = 0; column < g_blendWidth; ++column)
        {
            destinationRow[column] = BlendFontPixel2x2(
                topRow[column * 2],
                topRow[column * 2 + 1],
                bottomRow[column * 2],
                bottomRow[column * 2 + 1],
                (word)g_blendAverage,
                rgb565);
        }
    }
    m_api2d->UnlockSprite(destSurface, dstPixels);
    m_api2d->UnlockSprite(srcSurface, srcPixels);
}

void FONT::ClipBlit(int surface, RECT *sourceRect, RECT *destRect)
{
    if (surface < 0 || !m_api2d)
    {
        return;
    }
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

long __cdecl MapDrawText(FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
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
