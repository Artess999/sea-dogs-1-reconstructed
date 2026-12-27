#include "engine_config.h"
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
    memcpy(buffer, &g_texturePrefixA, 2);
    memset(buffer + 2, 0, 0xFD);
    strcat(buffer, prefix);
    strcat(buffer, name);
    if (!strlen(buffer))
        return -1;
    return g_api2dGlobal->LoadSprite(buffer);
}

// 0x10012D40
int __fastcall LoadCachedImage(const char *name, const char *prefix)
{
    char key[256];
    memcpy(key, &g_texturePrefixB, 2);
    memset(key + 2, 0, 0xFD);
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
    g_surfaces[g_surfaceCount] = (dword)handle;
    strcpy(g_cacheNames[g_surfaceCount], key);
    g_surfaceCount++;
    return handle;
}

// 0x10012F40
void __fastcall ClipScreenRects(RECT *src, RECT *dst)
{
    int screenWidth = (int)(g_screenBaseWidth * g_scaleX + g_screenRoundingBias);
    int screenHeight = (int)(g_screenBaseHeight * g_scaleY + g_screenRoundingBias);
    int dstLeft = dst->left;
    int dstTop = dst->top;
    int width = dst->right - dst->left;
    int height = dst->bottom - dst->top;
    float scaleX = (float)width / (float)(src->right - src->left);
    float scaleY = (float)height / (float)(src->bottom - src->top);

    if (dstLeft < 0)
    {
        dst->left = 0;
        src->left = (int)((float)src->left - (float)dstLeft * scaleX);
    }
    if (dstTop < 0)
    {
        dst->top = 0;
        src->top = (int)((float)src->top - (float)dstTop * scaleY);
    }
    if (width + dstLeft > screenWidth)
    {
        dst->right = screenWidth;
        src->right = (int)((float)src->right - (float)(dstLeft + width - screenWidth) * scaleX);
    }
    if (dstTop + height > screenHeight)
    {
        dst->bottom = screenHeight;
        src->bottom = (int)((float)src->bottom - (float)(dstTop + height - screenHeight) * scaleY);
    }
}

// 0x10013090
void __fastcall ClipRects(RECT *src, RECT *dst, RECT *bounds)
{
    int dstLeft, dstWidth, dstHeight, boundsTop, boundsRight, boundsBottom, dstTop, boundsLeft, srcLeft, srcTop,
        srcRight, srcBottom;
    float xScale, yScale;

    boundsRight = bounds->right;
    boundsBottom = bounds->bottom;
    boundsLeft = bounds->left;
    boundsTop = bounds->top;
    dstLeft = dst->left;
    dstTop = dst->top;
    dstWidth = dst->right - dstLeft;
    dstHeight = dst->bottom - dstTop;
    srcRight = src->right;
    srcLeft = src->left;
    xScale = (float)dstWidth / (srcRight - srcLeft);
    srcBottom = src->bottom;
    srcTop = src->top;
    yScale = (float)dstHeight / (srcBottom - srcTop);

    if (xScale != g_zeroFloat)
        xScale = g_oneFloat / xScale;
    if (yScale != g_zeroFloat)
        yScale = g_oneFloat / yScale;
    if (dstLeft < boundsLeft)
    {
        dst->left = boundsLeft;
        src->left = (long)(srcLeft - (dstLeft - boundsLeft) * xScale);
    }
    if (dstTop < boundsTop)
    {
        dst->top = boundsTop;
        src->top = (long)(srcTop - (dstTop - boundsTop) * yScale);
    }
    if (dstWidth + dstLeft > boundsRight)
    {
        dst->right = boundsRight;
        src->right = (long)(srcRight - (dstLeft + dstWidth - boundsRight) * xScale);
    }
    if (dstTop + dstHeight > boundsBottom)
    {
        dst->bottom = boundsBottom;
        src->bottom = (long)(srcBottom - (dstTop + dstHeight - boundsBottom) * yScale);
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
}

// 0x10013390
int __fastcall BlitImage(dword surface, int image, RECT *rect, int dx, int dy, int flag)
{
    if ((int)surface >= -2 && image >= 0)
    {
        RECT src;
        g_api2dGlobal->GetSpriteRect((dword)image, &src);
        OffsetRect(rect, dx, dy);
        ClipScreenRects(&src, rect);
        return (int)g_api2dGlobal->DrawSpriteBlend(0, surface, (dword)image, rect, &src, (dword)flag);
    }
}

// 0x10013400
int __fastcall BlitRect(int surface, int image, RECT *rect, dword, dword, dword flag)
{
    RECT src;
    RECT dst;
    RECT bounds;
    if (surface >= -2 && image >= 0)
    {
        src = *rect;
        dst = *rect;
        g_api2dGlobal->GetSpriteRect(surface, &bounds);
        ClipRects(&src, &dst, &bounds);
        return (int)g_api2dGlobal->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
}

// 0x100134A0
void __fastcall DrawImageRaw(int surface, int image, RECT *dst, RECT *src, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        ClipScreenRects(src, dst);
        g_api2dGlobal->DrawSpriteBlend(0, surface, image, dst, src, flag);
    }
}

// ---------------------------------------------------------------------------
// FONT (0x9FD6C bytes)
// ---------------------------------------------------------------------------
// 0x10011E90
FONT::FONT(VAPI *api, API2D *api2d)
{
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = 5;
    rc.bottom = 5;

    m_api = api;
    m_api2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    if (m_api && m_api2d)
    {
        m_path = new LOCALIZED_PATH(g_strFontsIni, g_strResourceIniDir, g_emptyLanguage);
        m_tail.m_fontCount = 0;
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
FONT::~FONT()
{
    int i;
    for (i = 0; i < m_tail.m_fontCount; ++i)
        DeleteObject(m_fonts[i].font);
    m_api2d->ReleaseSpriteDC(m_surface, m_hdc);
    m_api2d->ReleaseSprite(m_surface);
    LOCALIZED_PATH *path = (LOCALIZED_PATH *)m_path;
    if (path)
        delete path;
    m_tail.m_fontCount = 0;
}

// 0x10012020
int FONT::GetFont(char *faceName, int size)
{
    float configScale = 1.0f;
    float scale = m_scale;
    if (!faceName)
        return -1;

    int charSet = 0;
    int cWeight = 400;
    char pszFaceName[256];
    strcpy(pszFaceName, faceName);

    ENGINE_CONFIG *info = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (info)
    {
        sscanf(((LOCALIZED_PATH *)m_path)->GetString(info->language, faceName), g_strFormatFontConfig, &configScale,
               &cWeight, &charSet, pszFaceName);
    }

    float fontHeight = (float)size;
    fontHeight *= scale;
    fontHeight *= configScale;
    int pixelHeight = (int)fontHeight;
    int fontIndex = 0;
    if (m_tail.m_fontCount > 0)
    {
        for (; fontIndex < m_tail.m_fontCount; ++fontIndex)
        {
            if (m_fonts[fontIndex].height == pixelHeight && _strcmpi(faceName, m_fonts[fontIndex].faceName) == 0)
                return fontIndex;
        }
    }

    m_fonts[fontIndex].font =
        CreateFontA(2 * pixelHeight, 0, 0, 0, cWeight, 0, 0, 0, charSet != 0 ? 204 : 1, 2, 0, 1, 2, pszFaceName);
    m_fonts[fontIndex].height = pixelHeight;
    strcpy(m_fonts[fontIndex].faceName, faceName);
    m_fonts[fontIndex].bold = 0;
    if (!_strcmpi(_strlwr(m_fonts[fontIndex].faceName), g_strAppNameSeaDogs))
        m_fonts[fontIndex].bold = 1;

    HGDIOBJ oldFont = SelectObject(m_hdc, m_fonts[fontIndex].font);
    int charCode = 0;
    char charString[2];
    charString[1] = 0;
    SIZE psizl;
    FONT_GLYPH *glyph = m_fonts[fontIndex].glyphs;
    do
    {
        charString[0] = (char)charCode;
        GetTextExtentPoint32A(m_hdc, charString, 1, &psizl);
        glyph->cx = psizl.cx;
        if (!(psizl.cx > 0U))
            glyph->cx = 5;
        ++glyph;
        ++charCode;
    } while (charCode < 256);
    m_fonts[fontIndex].glyphs[10].cx = 0;
    m_fonts[fontIndex].glyphs[13].cx = 0;
    SelectObject(m_hdc, oldFont);
    ++m_tail.m_fontCount;
    return fontIndex;
}

// 0x10012740
int FONT::GetFontId(const char *faceName, int size)
{
    return GetFont((char *)faceName, size);
}

// 0x10012680
int *FONT::MeasureText(char *faceName, int size, int flags, const char *chars, int *outWidth, int *outHeight)
{
    int fontId = GetFont(faceName, size);
    int totalWidth = 0;
    if (m_fonts[fontId].bold)
        totalWidth = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(chars); ++i)
        totalWidth += abs(m_fonts[fontId].glyphs[(unsigned char)chars[i]].cx);
    if (outWidth)
        *outWidth = totalWidth >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
    return outHeight;
}

// 0x10011AB0
void FONT::BlendSurfaces(int destSurface, int sourceSurface)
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
        if (!m_hasAvg)
            g_blendAvg = 0;
        else
            g_blendAvg = ((dword)m_avgB >> 3) + 8 * ((m_avgG & 0x1FFFFFFC) + 32 * (m_avgR & 0xFFFFF8));
    }
    else
    {
        g_blendShift = 10;
        g_blendColorKey = 0x1F001F;
        if (!m_hasAvg)
            g_blendAvg = 0;
        else
            g_blendAvg = ((dword)m_avgB >> 3) + 4 * ((m_avgG & 0x3FFFFFF8) + 32 * (m_avgR & 0x1FFFFF8));
    }

    RECT dstBounds;
    m_api2d->GetSpriteRect(destSurface, &dstBounds);
    g_blendWidth = dstBounds.right;
    g_blendHeight = dstBounds.bottom;
    // The reference pixel loop is hand-written assembly (identical to the
    // INTRODUCTION/MENU/TOWN/RANSACK/MAP BlendSurfaces bodies); the __asm
    // block reproduces its EBP frame, register allocation and instruction
    // stream exactly.
    __asm
        {
        mov g_blendRow, 0
        mov esi, srcPixels
        mov edi, dstPixels
        mov edx, g_blendSrcPitch
    blend_outer:
        push edi
        push esi
        mov dword ptr g_blendCol, 0
    blend_inner:
        mov eax, dword ptr [esi]
        mov ebx, dword ptr [esi+edx]
        mov ecx, eax
        or ecx, ebx
        jz blend_skip
        xor ecx, ecx
        test eax, 0FFFF0000h
        setz cl
        neg cx
        and ecx, g_blendAvg
        shl ecx, 10h
        or eax, ecx
        xor ecx, ecx
        test eax, 0FFFFh
        setz cl
        neg cx
        and ecx, g_blendAvg
        or eax, ecx
        xor ecx, ecx
        test ebx, 0FFFF0000h
        setz cl
        neg cx
        and ecx, g_blendAvg
        shl ecx, 10h
        or ebx, ecx
        xor ecx, ecx
        test ebx, 0FFFFh
        setz cl
        neg cx
        and ecx, g_blendAvg
        or ebx, ecx
        mov g_blendPixA, eax
        mov g_blendPixB, ebx
        and eax, 1F001Fh
        and ebx, 1F001Fh
        xor ecx, ecx
        add eax, ebx
        mov ch, al
        shr eax, 10h
        add ch, al
        shr ch, 2
        mov cl, g_blendShift
        mov eax, g_blendPixA
        mov ebx, g_blendPixB
        shr eax, cl
        shr ebx, cl
        and eax, 1F001Fh
        and ebx, 1F001Fh
        add eax, ebx
        mov bl, al
        shr eax, 10h
        add bl, al
        xor bh, bh
        shr bl, 2
        shl ebx, cl
        mov cl, ch
        xor ch, ch
        or ecx, ebx
        mov eax, g_blendPixA
        mov ebx, g_blendPixB
        shr eax, 5
        shr ebx, 5
        and eax, g_blendColorKey
        and ebx, g_blendColorKey
        add eax, ebx
        mov ebx, eax
        shr eax, 10h
        add ebx, eax
        shr ebx, 2
        and ebx, g_blendColorKey
        shl ebx, 5
        or ecx, ebx
    blend_skip:
        add esi, 4
        mov word ptr [edi], cx
        mov eax, g_blendWidth
        add edi, 2
        inc g_blendCol
        cmp eax, g_blendCol
        ja blend_inner
        pop esi
        pop edi
        add esi, edx
        add edi, g_blendDstPitch
        inc g_blendRow
        mov eax, g_blendHeight
        add esi, edx
        cmp eax, g_blendRow
        ja blend_outer
        }
    m_api2d->UnlockSprite(destSurface, dstPixels);
    m_api2d->UnlockSprite(sourceSurface, srcPixels);
}

// 0x10011D50
void FONT::ClipBlit(int surface, RECT *srcRect, RECT *dstRect)
{
    if ((int)surface < 0)
        return;

    RECT bounds;
    m_api2d->GetSpriteRect(surface, &bounds);
    int dstLeft = dstRect->left;
    int dstTop = dstRect->top;
    int dstWidth = dstRect->right - dstRect->left;
    int dstHeight = dstRect->bottom - dstRect->top;
    int srcRight = srcRect->right;
    int srcLeft = srcRect->left;
    float scaleX = (float)dstWidth / (float)(srcRight - srcLeft);
    int srcBottom = srcRect->bottom;
    int srcTop = srcRect->top;
    float scaleY = (float)dstHeight / (float)(srcBottom - srcTop);
    if (dstLeft < 0)
    {
        dstRect->left = 0;
        srcRect->left = (long)(srcLeft - dstLeft * scaleX);
    }
    if (dstTop < 0)
    {
        dstRect->top = 0;
        srcRect->top = (long)(srcTop - dstTop * scaleY);
    }
    if (dstWidth + dstLeft > bounds.right)
    {
        dstRect->right = bounds.right;
        srcRect->right = (long)(srcRight - (dstLeft + dstWidth - bounds.right) * scaleX);
    }
    if (dstTop + dstHeight > bounds.bottom)
    {
        dstRect->bottom = bounds.bottom;
        srcRect->bottom = (long)(srcBottom - (dstTop + dstHeight - bounds.bottom) * scaleY);
    }
}

// 0x10012280
#pragma inline_depth(0)

long __cdecl STATUS_DrawText(FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                             COLORREF color, char *fmt, ...)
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
    int rightAligned;
    int textSurface;
    int centerX;
    int textWidth;
    int centerY;
    int textHeight;
    int bottomAligned;
    RECT sourceRect;
    RECT destRect;
    RECT tempRect;
    char Buffer[2048];
    va_list va;

    va_start(va, fmt);
    xAligned = 0;
    yAligned = 0;
    vsprintf(Buffer, fmt, va);
    fontId = font->GetFont(face, size);
    result = fontId;
    if (fontId >= 0)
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
            canvasRect = measureRect;
            positionedRect = measureRect;
            result = canvasRect.right - canvasRect.left;
            canvasRect.left = 0;
            canvasRect.bottom = canvasRect.bottom - canvasRect.top;
            canvasRect.top = 0;
            result += result;
            canvasRect.right = result;
            canvasRect.bottom += canvasRect.bottom;
            if (result != 0)
            {
                if (canvasRect.bottom != 0)
                {
                    tempSurface = (int)font->m_api2d->CreateSprite(&canvasRect);
                    centerX = flags & 1;
                    if (flags & 1)
                    {
                        OffsetRect(&positionedRect, (long)((double)x - measureRect.right * g_half), 0);
                        xAligned = 1;
                    }
                    centerY = flags & 4;
                    if (flags & 4)
                    {
                        OffsetRect(&positionedRect, 0, (long)((double)y - measureRect.bottom * g_half));
                        yAligned = 1;
                    }
                    rightAligned = flags & 2;
                    if (flags & 2)
                    {
                        OffsetRect(&positionedRect, x - measureRect.right, 0);
                        xAligned = 1;
                    }
                    bottomAligned = flags & 8;
                    if (flags & 8)
                    {
                        OffsetRect(&positionedRect, 0, y - measureRect.bottom);
                        yAligned = 1;
                    }
                    if (!xAligned)
                        OffsetRect(&positionedRect, x, 0);
                    if (!yAligned)
                        OffsetRect(&positionedRect, 0, y);
                    font->m_api2d->DrawSpriteBlend(0, tempSurface, surface, &canvasRect, &positionedRect, 0);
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
                        drawX = (long)((double)x - measureRect.right * g_half);
                    if (centerY)
                        drawY = (long)((double)y - measureRect.bottom * g_half);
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

#pragma inline_depth()

// 0x10012760
int *FONT::MeasureFont(int fontId, const char *str, int *outWidth, int *outHeight)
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
    return outHeight;
}
