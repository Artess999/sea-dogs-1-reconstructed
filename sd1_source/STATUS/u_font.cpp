#include <windows.h>
#include "game_data.h"
#include "api2d.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include "STATUS.h"

// ---------------------------------------------------------------------------
// Surface / API registration helpers.
// ---------------------------------------------------------------------------
// 0x10012B20
void __fastcall RegisterApi2D(API2D *api2d)
{
    g_api2dGlobal = api2d;
    for (int i = 0; i < 0x400; ++i)
        g_surfaces[i] = 0xFFFFFB2E;
}

// 0x10012B40
void __fastcall SetCurrentSurface(dword surface)
{
    g_currentSurface = surface;
}

// 0x10012B50
void __stdcall SetRenderScale(float sx, float sy)
{
    g_scaleX = sx;
    g_scaleY = sy;
}

// 0x10012BF0
BOOL __fastcall GetCursorPoint(LPPOINT pt)
{
    return GetCursorPos(pt);
}

// 0x10012C00
void __fastcall ReleaseSurfaces()
{
    for (int i = 0; i < g_surfaceCount; ++i)
    {
        if ((int)g_surfaces[i] >= 0)
            g_api2dGlobal->ReleaseSprite(g_surfaces[i]);
    }
    if ((int)g_surfaceDefault >= 0)
        g_api2dGlobal->ReleaseSprite(g_surfaceDefault);
    g_surfaceCount = 0;
}

// 0x10012C60
dword __fastcall CreateSurface(RECT *rect)
{
    dword result = g_api2dGlobal->CreateSprite(rect);
    if ((int)result >= 0)
        g_surfaces[g_surfaceCount++] = result;
    return result;
}

// 0x10012C90
int __fastcall LoadTextureName(const char *name, const char *prefix)
{
    char buffer[256];
    buffer[0] = g_texturePrefixA[0];
    buffer[1] = g_texturePrefixA[1];
    memset(buffer + 2, 0, 0xFC);
    strcat(buffer, prefix);
    strcat(buffer, name);
    if (strlen(buffer))
        return g_api2dGlobal->LoadSprite(buffer);
    return -1;
}

// 0x10012D40
int __fastcall LoadCachedImage(const char *name, const char *prefix)
{
    char key[256];
    key[0] = g_texturePrefixB[0];
    key[1] = g_texturePrefixB[1];
    memset(key + 2, 0, sizeof(key) - 2);
    strcat(key, prefix);
    strcat(key, name);
    if (!strlen(key))
        return -1;

    for (int i = 0; i < g_surfaceCount; ++i)
    {
        if (FindMarker(g_cacheNames[i], key))
            return (int)g_surfaces[i];
    }
    int handle = g_api2dGlobal->LoadSprite(key);
    if (handle < 0)
        return -1234;
    int index = g_surfaceCount;
    g_surfaces[index] = (dword)handle;
    strcpy(g_cacheNames[index], key);
    g_surfaceCount = index + 1;
    return handle;
}

// 0x10012F40
void __fastcall ClipScreenRects(RECT *src, RECT *dst)
{
    int screenWidth = (int)(g_scaleX * 800.0f + 0.3f);
    int screenHeight = (int)(g_scaleY * 600.0f + 0.3f);
    int top = dst->top;
    int left = dst->left;
    int width = dst->right - left;
    int height = dst->bottom - top;
    int srcRight = src->right;
    double scaleX = (double)width / (double)(srcRight - src->left);
    int srcLeft = src->left;
    int srcBottom = src->bottom;
    int origLeft = dst->left;
    int srcTop = src->top;
    float scaleY = (float)((double)height / (double)(srcBottom - srcTop));

    if (dst->left < 0)
    {
        dst->left = 0;
        src->left = (int)((double)srcLeft - (double)origLeft * scaleX);
        left = origLeft;
    }
    if (top < 0)
    {
        dst->top = 0;
        src->top = (int)((double)srcTop - (double)top * scaleY);
    }
    if (width + left > screenWidth)
    {
        dst->right = screenWidth;
        src->right = (int)((double)srcRight - (double)(left + width - screenWidth) * scaleX);
    }
    if (top + height > screenHeight)
    {
        dst->bottom = screenHeight;
        src->bottom = (int)((double)srcBottom - (double)(top + height - screenHeight) * scaleY);
    }
}

// 0x10013090
void __fastcall ClipRects(RECT *src, RECT *dst, RECT *bounds)
{
    int dstLeft, dstWidth, dstHeight, boundsTop, savedDstLeft, boundsRight, boundsBottom, dstTop, boundsLeft, srcLeft,
        srcTop, srcRight, srcBottom;
    float xScale, yScale;

    boundsRight = bounds->right;
    boundsBottom = bounds->bottom;
    boundsLeft = bounds->left;
    dstLeft = dst->left;
    dstTop = dst->top;
    dstWidth = dst->right - dst->left;
    dstHeight = dst->bottom - dst->top;
    boundsTop = bounds->top;
    srcRight = src->right;
    srcLeft = src->left;
    srcBottom = src->bottom;
    savedDstLeft = dst->left;
    srcTop = src->top;
    xScale = (float)dstWidth / (float)(srcRight - src->left);
    yScale = (float)dstHeight / (float)(srcBottom - srcTop);
    if (xScale != 0.0f)
        xScale = 1.0f / xScale;
    if (yScale != 0.0f)
        yScale = 1.0f / yScale;
    if (dstLeft < boundsLeft)
    {
        dst->left = boundsLeft;
        src->left = (long)((double)srcLeft - (double)(dstLeft - boundsLeft) * xScale);
        dstLeft = savedDstLeft;
    }
    if (dstTop < boundsTop)
    {
        dst->top = boundsTop;
        dstLeft = savedDstLeft;
        src->top = (long)((double)srcTop - (double)(dstTop - boundsTop) * yScale);
    }
    if (dstWidth + dstLeft > boundsRight)
    {
        dst->right = boundsRight;
        src->right = (long)((double)srcRight - (double)(dstLeft + dstWidth - boundsRight) * xScale);
    }
    if (dstTop + dstHeight > boundsBottom)
    {
        dst->bottom = boundsBottom;
        src->bottom = (long)((double)srcBottom - (double)(dstTop + dstHeight - boundsBottom) * yScale);
    }
}

// 0x10013210
int __fastcall DrawImageRect(int image, int dx, int dy, int flag)
{
    RECT src;
    RECT dst;
    if (image >= 0)
    {
        g_api2dGlobal->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, dx, dy);
        ClipScreenRects(&src, &dst);
        return (int)g_api2dGlobal->DrawSpriteBlend(0, g_currentSurface, image, &dst, &src, flag);
    }
    return 0;
}

// 0x100132A0
int __fastcall BlitImageAuto(int surface, int image, int dx, int dy, int flag)
{
    RECT src;
    RECT dst;
    if (surface >= -2 && image >= 0)
    {
        g_api2dGlobal->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, dx, dy);
        ClipScreenRects(&src, &dst);
        return (int)g_api2dGlobal->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
    return 0;
}

// 0x10013330
int __fastcall BlitImageRect(int surface, int image, RECT *dst, int flag)
{
    RECT src;
    if (surface >= -2 && image >= 0)
    {
        g_api2dGlobal->GetSpriteRect(image, &src);
        ClipScreenRects(&src, dst);
        return (int)g_api2dGlobal->DrawSpriteBlend(0, surface, image, dst, &src, flag);
    }
    return 0;
}

// 0x10013390
int __fastcall BlitImage(dword surface, int image, RECT *rect, int dx, int dy, int flag)
{
    int result = 0;
    if ((int)surface >= -2 && image >= 0)
    {
        RECT src;
        g_api2dGlobal->GetSpriteRect((dword)image, &src);
        OffsetRect(rect, dx, dy);
        ClipScreenRects(&src, rect);
        result = (int)g_api2dGlobal->DrawSpriteBlend(0, surface, (dword)image, rect, &src, (dword)flag);
    }
    return result;
}

// 0x10013400
int __fastcall BlitRect(int surface, int image, RECT *rect, dword, dword, dword flag)
{
    int result = 0;
    RECT src;
    RECT dst;
    RECT bounds;
    if (surface >= -2 && image >= 0)
    {
        src = *rect;
        dst = *rect;
        g_api2dGlobal->GetSpriteRect(surface, &bounds);
        ClipRects(&src, &dst, &bounds);
        result = (int)g_api2dGlobal->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
    return result;
}

// 0x100134A0
void __fastcall DrawImageRaw(int surface, int image, RECT *src, RECT *dst, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        ClipScreenRects(src, dst);
        g_api2dGlobal->DrawSpriteBlend(0, surface, image, dst, src, flag);
    }
}

// ---------------------------------------------------------------------------
// STATUS_FONT (0x9FD6C bytes)
// ---------------------------------------------------------------------------
// 0x10011E90
STATUS_FONT::STATUS_FONT(VAPI *api, API2D *api2d)
{
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = 5;
    rc.bottom = 5;

    m_api = api;
    m_api2d = (API2D *)api->GetService(api->GetLayerId(), 1);
    if (m_api && m_api2d)
    {
        m_path = new STATUS_PATH(g_strFontsIni, g_strResourceIniDir, g_emptyLanguage);
        m_fontCount = 0;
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
        OutputDebugStringA(g_strErrorNewFontNoApi);
    }
}

// 0x10011FA0
STATUS_FONT::~STATUS_FONT()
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
        delete m_path;
    m_fontCount = 0;
}

// 0x10012020
int STATUS_FONT::GetFont(char *faceName, int size)
{
    float scale = m_scale;
    float configScale = 1.0f;
    if (!faceName)
        return -1;

    int charSet = 0;
    int cWeight = 400;
    char pszFaceName[256];
    strcpy(pszFaceName, faceName);

    GAME_INFO *info = (GAME_INFO *)m_api->GetGameConfig();
    if (info)
    {
        sscanf(m_path->GetString(info->m_language, faceName), g_strFormatFontConfig, &configScale, &cWeight, &charSet,
               pszFaceName);
    }

    int pixelHeight = (int)((double)size * scale * configScale);
    int fontIndex = 0;
    int newFontIndex = 0;
    if (m_fontCount > 0)
    {
        STATUS_FONT_ENTRY *fe = m_fonts;
        for (; fontIndex < m_fontCount; ++fontIndex, ++fe)
        {
            if (fe->height == pixelHeight && _strcmpi(faceName, fe->faceName) == 0)
                return fontIndex;
        }
        newFontIndex = fontIndex;
    }

    STATUS_FONT_ENTRY *fontEntry = &m_fonts[fontIndex];
    fontEntry->font =
        CreateFontA(2 * pixelHeight, 0, 0, 0, cWeight, 0, 0, 0, charSet != 0 ? 204 : 1, 2, 0, 1, 2, pszFaceName);
    fontEntry->height = pixelHeight;
    strcpy(fontEntry->faceName, faceName);
    fontEntry->bold = 0;
    char *lowerName = _strlwr(fontEntry->faceName);
    if (!_strcmpi(lowerName, g_strAppNameSeaDogs))
        fontEntry->bold = 1;

    HGDIOBJ oldFont = SelectObject(m_hdc, fontEntry->font);
    int charCode = 0;
    HGDIOBJ h = oldFont;
    char charString[2];
    charString[1] = 0;
    SIZE psizl;
    STATUS_GLYPH *glyph = fontEntry->glyphs;
    do
    {
        charString[0] = (char)charCode;
        GetTextExtentPoint32A(m_hdc, charString, 1, &psizl);
        BOOL glyphEmpty = (psizl.cx == 0);
        glyph->cx = psizl.cx;
        if (glyphEmpty)
            glyph->cx = 5;
        ++glyph;
        ++charCode;
    } while (charCode < 256);
    fontEntry->glyphs[10].cx = 0;
    fontEntry->glyphs[13].cx = 0;
    SelectObject(m_hdc, h);
    ++m_fontCount;
    return newFontIndex;
}

// 0x10012740
int STATUS_FONT::GetFontId(const char *faceName, int size)
{
    return GetFont((char *)faceName, size);
}

// 0x10012680
void STATUS_FONT::Measure(const char *str, int size, int flags, const char *sample, int *outHalf, int *outHeight)
{
    int fontId = GetFont((char *)str, size);
    int totalWidth = 0;
    if (m_fonts[fontId].bold)
        totalWidth = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(sample); ++i)
        totalWidth += abs(m_fonts[fontId].glyphs[(unsigned char)sample[i]].cx);
    if (outHalf)
        *outHalf = totalWidth >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
}

// 0x10012760
void STATUS_FONT::MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight)
{
    int totalWidth = 0;
    if (m_fonts[fontId].bold)
        totalWidth = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(str); ++i)
        totalWidth += abs(m_fonts[fontId].glyphs[(unsigned char)str[i]].cx);
    if (outWidth)
        *outWidth = totalWidth >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
}

// 0x10011AB0
void STATUS_FONT::BlendSurfaces(int destSurface, int sourceSurface)
{
    dword *srcPixels = (dword *)m_api2d->LockSprite(sourceSurface);
    g_blendSrcPitch = m_api2d->GetSpriteRect(sourceSurface, 0);
    WORD *dstPixels = (WORD *)m_api2d->LockSprite(destSurface);
    g_blendDstPitch = m_api2d->GetSpriteRect(destSurface, 0);
    g_blendAvg = 0;
    if (m_api2d->IsScreenFlipped())
    {
        g_blendShift = 11;
        g_blendColorKey = 0x3F003F;
        if (m_hasAvg)
            g_blendAvg = (m_avgB >> 3) + 8 * ((m_avgG & 0x1FFFFFFC) + 32 * (m_avgR & 0xFFFFF8));
        else
            g_blendAvg = 0;
    }
    else
    {
        g_blendShift = 10;
        g_blendColorKey = 0x1F001F;
        if (m_hasAvg)
            g_blendAvg = (m_avgB >> 3) + 4 * ((m_avgG & 0x3FFFFFF8) + 32 * (m_avgR & 0x1FFFFF8));
        else
            g_blendAvg = 0;
    }

    RECT info;
    m_api2d->GetSpriteRect(destSurface, &info);
    g_blendWidth = info.right;
    g_blendHeight = info.bottom;
    g_blendRow = 0;
    dword *src = srcPixels;
    WORD *dst = dstPixels;
    dword srcPitch = g_blendSrcPitch / sizeof(dword);
    dword dstPitch = g_blendDstPitch / sizeof(WORD);
    do
    {
        dword *row = src;
        WORD *drow = dst;
        g_blendCol = 0;
        do
        {
            dword p0 = row[0];
            dword *rowNext = row + srcPitch;
            dword p1 = *rowNext;
            dword pixelValue = p1 | p0;
            if (pixelValue)
            {
                dword color0 = ((unsigned __int16)((p0 & 0xFFFF0000) == 0 ? g_blendAvg : 0) << 16) | p0;
                dword color1 = ((unsigned __int16)((p1 & 0xFFFF0000) == 0 ? g_blendAvg : 0) << 16) | p1;
                color0 = (unsigned __int16)((color0 & 0xFFFF) == 0 ? g_blendAvg : 0) | color0;
                color1 = (unsigned __int16)((color1 & 0xFFFF) == 0 ? g_blendAvg : 0) | color1;
                g_blendPixA = color0;
                g_blendPixB = color1;
                unsigned int lo = (g_blendPixA & 0x1F001F) + (g_blendPixB & 0x1F001F);
                unsigned int ch = ((lo & 0xFF) + ((lo >> 16) & 0xFF)) >> 2;
                unsigned int sh =
                    ((g_blendPixA >> g_blendShift) & 0x1F001F) + ((g_blendPixB >> g_blendShift) & 0x1F001F);
                unsigned int bl = ((sh & 0xFF) + ((sh >> 16) & 0xFF)) >> 2;
                pixelValue = (bl << g_blendShift) | ch;
                unsigned int gs = ((g_blendPixA >> 5) & g_blendColorKey) + ((g_blendPixB >> 5) & g_blendColorKey);
                unsigned int gv = ((gs + (gs >> 16)) >> 2) & g_blendColorKey;
                pixelValue |= gv << 5;
            }
            ++row;
            *drow++ = (WORD)pixelValue;
            ++g_blendCol;
        } while (g_blendWidth > (int)g_blendCol);
        dst += dstPitch;
        ++g_blendRow;
        src += srcPitch * 2;
    } while (g_blendHeight > (int)g_blendRow);

    m_api2d->UnlockSprite(destSurface, dstPixels);
    m_api2d->UnlockSprite(sourceSurface, srcPixels);
}

// 0x10011D50
void STATUS_FONT::ClipBlit(dword surface, RECT *srcRect, RECT *dstRect)
{
    if ((int)surface < 0)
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
    float scaleX = (float)dstWidth / (float)(srcRight - srcLeft);
    int srcBottom = srcRect->bottom;
    int savedDstLeft = dstLeft;
    int srcTop = srcRect->top;
    float scaleY = (float)dstHeight / (float)(srcBottom - srcTop);
    if (dstLeft < 0)
    {
        dstRect->left = 0;
        long clippedSrcLeft = (long)((double)srcLeft - (double)dstLeft * scaleX);
        dstLeft = savedDstLeft;
        srcRect->left = clippedSrcLeft;
    }
    if (dstTop < 0)
    {
        dstRect->top = 0;
        long clippedSrcTop = (long)((double)srcTop - (double)dstTop * scaleY);
        dstLeft = savedDstLeft;
        srcRect->top = clippedSrcTop;
    }
    if (dstWidth + dstLeft > bounds.right)
    {
        int excessWidth = dstWidth - bounds.right;
        dstRect->right = bounds.right;
        srcRect->right = (long)((double)srcRight - (double)(dstLeft + excessWidth) * scaleX);
    }
    if (dstTop + dstHeight > bounds.bottom)
    {
        int excessHeight = dstHeight - bounds.bottom;
        dstRect->bottom = bounds.bottom;
        srcRect->bottom = (long)((double)srcBottom - (double)(dstTop + excessHeight) * scaleY);
    }
}

// 0x10012280
long __cdecl STATUS_DrawText(STATUS_FONT *font, char *face, int size, int surface, int x, int y, char flags,
                             char flags2, COLORREF color, char *fmt, ...)
{
    LONG result;
    LONG fontId;
    int tempSurface;
    HDC tempHdc;
    int blitSurface;
    int drawY;
    int xAligned;
    int drawX;
    int yAligned;
    HGDIOBJ ha;
    RECT measureRect;
    RECT positionedRect;
    RECT canvasRect;
    int textSurface;
    int centerX;
    int textWidth;
    int centerY;
    int textHeight;
    int rightAligned;
    RECT sourceRect;
    RECT destRect;
    RECT tempRect;
    char Buffer[2048];
    va_list va;

    va_start(va, fmt);
    xAligned = 0;
    yAligned = 0;
    vsprintf(Buffer, fmt, va);
    result = font->GetFont(face, size);
    fontId = result;
    if (result >= 0)
    {
        font->MeasureFont(fontId, Buffer, &textWidth, &textHeight);
        result = textWidth;
        measureRect.left = 0;
        measureRect.right = textWidth;
        measureRect.top = 0;
        measureRect.bottom = textHeight;
        if (textWidth > 0 && textHeight > 0)
        {
            textSurface = (int)font->m_api2d->CreateSprite(&measureRect);
            positionedRect = measureRect;
            result = 2 * (measureRect.right - measureRect.left);
            canvasRect.left = 0;
            canvasRect.top = 0;
            canvasRect.right = result;
            canvasRect.bottom = 2 * (measureRect.bottom - measureRect.top);
            if (result != 0)
            {
                if (canvasRect.bottom != 0)
                {
                    tempSurface = (int)font->m_api2d->CreateSprite(&canvasRect);
                    centerX = flags & 1;
                    if (centerX != 0)
                    {
                        OffsetRect(&positionedRect, (long)((double)x - (double)measureRect.right * 0.5), 0);
                        xAligned = 1;
                    }
                    centerY = flags & 4;
                    if (centerY != 0)
                    {
                        OffsetRect(&positionedRect, 0, (long)((double)y - (double)measureRect.bottom * 0.5));
                        yAligned = 1;
                    }
                    rightAligned = flags & 2;
                    if (rightAligned != 0)
                    {
                        OffsetRect(&positionedRect, x - measureRect.right, 0);
                        xAligned = 1;
                    }
                    int bottomAligned = flags & 8;
                    if (bottomAligned != 0)
                    {
                        OffsetRect(&positionedRect, 0, y - measureRect.bottom);
                        yAligned = 1;
                    }
                    if (!xAligned)
                        OffsetRect(&positionedRect, x, 0);
                    if (!yAligned)
                        OffsetRect(&positionedRect, 0, y);
                    font->m_api2d->DrawSpriteBlend(0, textSurface, surface, &canvasRect, &positionedRect, 0);
                    tempHdc = font->m_api2d->GetSpriteDC(tempSurface);
                    SetBkMode(tempHdc, 1);
                    SetTextColor(tempHdc, color);
                    ha = SelectObject(tempHdc, font->m_fonts[fontId].font);
                    DrawTextA(tempHdc, Buffer, strlen(Buffer), &canvasRect, ((flags2 & 1) ^ 1) | 4);
                    SelectObject(tempHdc, ha);
                    font->m_api2d->ReleaseSpriteDC(tempSurface, tempHdc);
                    blitSurface = textSurface;
                    font->BlendSurfaces(textSurface, tempSurface);
                    font->m_api2d->GetSpriteRect(blitSurface, &tempRect);
                    drawY = y;
                    drawX = x;
                    if (centerX)
                        drawX = (long)((double)x - (double)measureRect.right * 0.5);
                    if (centerY)
                        drawY = (long)((double)y - (double)measureRect.bottom * 0.5);
                    if (rightAligned)
                        drawX -= measureRect.right;
                    if (bottomAligned)
                        drawY -= measureRect.bottom;
                    if (blitSurface >= 0)
                    {
                        font->m_api2d->GetSpriteRect(blitSurface, &sourceRect);
                        destRect = sourceRect;
                        OffsetRect(&destRect, drawX, drawY);
                        font->ClipBlit(surface, &sourceRect, &destRect);
                        font->m_api2d->DrawSpriteBlend(0, surface, blitSurface, &destRect, &sourceRect, 1);
                    }
                    font->m_api2d->ReleaseSprite(blitSurface);
                    return (long)font->m_api2d->ReleaseSprite(tempSurface);
                }
            }
        }
    }
    return result;
}
