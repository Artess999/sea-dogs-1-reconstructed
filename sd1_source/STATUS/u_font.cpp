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
void __fastcall RegisterApi2D(API2D * api2d)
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
            g_api2dGlobal->v08(g_surfaces[i]);
    }
    if ((int)g_surfaceDefault >= 0)
        g_api2dGlobal->v08(g_surfaceDefault);
    g_surfaceCount = 0;
}

// 0x10012C60
dword __fastcall CreateSurface(RECT * rect)
{
    dword result = g_api2dGlobal->v02(rect);
    if ((int)result >= 0)
        g_surfaces[g_surfaceCount++] = result;
    return result;
}

// 0x10012C90
int __fastcall LoadTextureName(const char * name, const char * prefix)
{
    char buffer[256];
    buffer[0] = g_texturePrefixA[0];
    buffer[1] = g_texturePrefixA[1];
    memset(buffer + 2, 0, 0xFC);
    strcat(buffer, prefix);
    strcat(buffer, name);
    if (strlen(buffer))
        return g_api2dGlobal->v03(buffer);
    return -1;
}

// 0x10012D40
int __fastcall LoadCachedImage(const char * name, const char * prefix)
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
    int handle = g_api2dGlobal->v03(key);
    if (handle < 0)
        return -1234;
    int index = g_surfaceCount;
    g_surfaces[index] = (dword)handle;
    strcpy(g_cacheNames[index], key);
    g_surfaceCount = index + 1;
    return handle;
}

// 0x10012F40
void __fastcall ClipScreenRects(RECT * src, RECT * dst)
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
        src->right = (int)((double)srcRight -
                           (double)(left + width - screenWidth) * scaleX);
    }
    if (top + height > screenHeight)
    {
        dst->bottom = screenHeight;
        src->bottom = (int)((double)srcBottom -
                            (double)(top + height - screenHeight) * scaleY);
    }
}

// 0x10013090
void __fastcall ClipRects(RECT * a1, RECT * a2, RECT * a3)
{
    int v5, v6, v7, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21;
    float v22, v8;

    v14 = a3->right;
    v15 = a3->bottom;
    v17 = a3->left;
    v5 = a2->left;
    v16 = a2->top;
    v6 = a2->right - a2->left;
    v7 = a2->bottom - a2->top;
    v12 = a3->top;
    v20 = a1->right;
    v18 = a1->left;
    v21 = a1->bottom;
    v13 = a2->left;
    v19 = a1->top;
    v22 = (float)v6 / (float)(v20 - a1->left);
    v8 = (float)v7 / (float)(v21 - v19);
    if (v22 != 0.0f)
        v22 = 1.0f / v22;
    if (v8 != 0.0f)
        v8 = 1.0f / v8;
    if (v5 < v17)
    {
        a2->left = v17;
        a1->left = (long)((double)v18 - (double)(v5 - v17) * v22);
        v5 = v13;
    }
    if (v16 < v12)
    {
        a2->top = v12;
        v5 = v13;
        a1->top = (long)((double)v19 - (double)(v16 - v12) * v8);
    }
    if (v6 + v5 > v14)
    {
        a2->right = v14;
        a1->right = (long)((double)v20 - (double)(v5 + v6 - v14) * v22);
    }
    if (v16 + v7 > v15)
    {
        a2->bottom = v15;
        a1->bottom = (long)((double)v21 - (double)(v16 + v7 - v15) * v8);
    }
}

// 0x10013210
int __fastcall DrawImageRect(int image, int dx, int dy, int flag)
{
    RECT src;
    RECT dst;
    if (image >= 0)
    {
        g_api2dGlobal->v07(image, &src);
        dst = src;
        OffsetRect(&dst, dx, dy);
        ClipScreenRects(&src, &dst);
        return (int)g_api2dGlobal->v05(0, g_currentSurface, image, &dst, &src,
                                       flag);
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
        g_api2dGlobal->v07(image, &src);
        dst = src;
        OffsetRect(&dst, dx, dy);
        ClipScreenRects(&src, &dst);
        return (int)g_api2dGlobal->v05(0, surface, image, &dst, &src, flag);
    }
    return 0;
}

// 0x10013330
int __fastcall BlitImageRect(int surface, int image, RECT * dst, int flag)
{
    RECT src;
    if (surface >= -2 && image >= 0)
    {
        g_api2dGlobal->v07(image, &src);
        ClipScreenRects(&src, dst);
        return (int)g_api2dGlobal->v05(0, surface, image, dst, &src, flag);
    }
    return 0;
}

// 0x10013390
int __fastcall BlitImage(dword surface, int image, RECT * rect, int dx, int dy,
                         int flag)
{
    int result = 0;
    if ((int)surface >= -2 && image >= 0)
    {
        RECT src;
        g_api2dGlobal->v07((dword)image, &src);
        OffsetRect(rect, dx, dy);
        ClipScreenRects(&src, rect);
        result = (int)g_api2dGlobal->v05(0, surface, (dword)image, rect, &src,
                                         (dword)flag);
    }
    return result;
}

// 0x10013400
int __fastcall BlitRect(int a1, int a2, RECT * a3, dword, dword, dword a6)
{
    int result = 0;
    RECT src;
    RECT dst;
    RECT bounds;
    if (a1 >= -2 && a2 >= 0)
    {
        src = *a3;
        dst = *a3;
        g_api2dGlobal->v07(a1, &bounds);
        ClipRects(&src, &dst, &bounds);
        result = (int)g_api2dGlobal->v05(0, a1, a2, &dst, &src, a6);
    }
    return result;
}

// 0x100134A0
void __fastcall DrawImageRaw(int surface, int image, RECT * src, RECT * dst,
                             int flag)
{
    if (surface >= -2 && image >= 0)
    {
        ClipScreenRects(src, dst);
        g_api2dGlobal->v05(0, surface, image, dst, src, flag);
    }
}

// ---------------------------------------------------------------------------
// STATUS_FONT (0x9FD6C bytes)
// ---------------------------------------------------------------------------
// 0x10011E90
STATUS_FONT::STATUS_FONT(VAPI * api, API2D * api2d)
{
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = 5;
    rc.bottom = 5;

    m_api = api;
    m_api2d = (API2D *)api->v59(api->v50(), 1);
    if (m_api && m_api2d)
    {
        m_path = new STATUS_PATH(aFontsIni, aResourceIni, g_emptyLanguage);
        m_fontCount = 0;
        m_scale = 1.0f;
        m_surface = m_api2d->v02(&rc);
        m_hdc = m_api2d->v13(m_surface);
        SetMapMode(m_hdc, MM_TEXT);
        m_18 = 0x74;
        m_1C = 0x45;
        m_20 = 0x16;
        m_hasAvg = 0;
    }
    else
    {
        OutputDebugStringA(aErrorNewfontAp);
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
    m_api2d->v12(m_surface, m_hdc);
    m_api2d->v08(m_surface);
    if (m_path)
        delete m_path;
    m_fontCount = 0;
}

// 0x10012020
int STATUS_FONT::GetFont(char * faceName, int size)
{
    float v17 = m_scale;
    float v22 = 1.0f;
    if (!faceName)
        return -1;

    int v21 = 0;
    int cWeight = 400;
    char pszFaceName[256];
    strcpy(pszFaceName, faceName);

    GAME_INFO * info = (GAME_INFO *)m_api->v31();
    if (info)
    {
        sscanf(m_path->GetString(info->m_name, faceName), aFDDS, &v22, &cWeight,
               &v21, pszFaceName);
    }

    int v8 = (int)((double)size * v17 * v22);
    int v9 = 0;
    int v18 = 0;
    if (m_fontCount > 0)
    {
        STATUS_FONT_ENTRY * fe = m_fonts;
        for (; v9 < m_fontCount; ++v9, ++fe)
        {
            if (fe->height == v8 && _strcmpi(faceName, fe->faceName) == 0)
                return v9;
        }
        v18 = v9;
    }

    STATUS_FONT_ENTRY * v11 = &m_fonts[v9];
    v11->font = CreateFontA(2 * v8, 0, 0, 0, cWeight, 0, 0, 0,
                            v21 != 0 ? 204 : 1, 2, 0, 1, 2, pszFaceName);
    v11->height = v8;
    strcpy(v11->faceName, faceName);
    v11->bold = 0;
    char * v12 = _strlwr(v11->faceName);
    if (!_strcmpi(v12, String2))
        v11->bold = 1;

    HGDIOBJ v13 = SelectObject(m_hdc, v11->font);
    int v20 = 0;
    HGDIOBJ h = v13;
    char String[2];
    String[1] = 0;
    SIZE psizl;
    STATUS_GLYPH * v14 = v11->glyphs;
    do
    {
        String[0] = (char)v20;
        GetTextExtentPoint32A(m_hdc, String, 1, &psizl);
        BOOL v15 = (psizl.cx == 0);
        v14->cx = psizl.cx;
        if (v15)
            v14->cx = 5;
        ++v14;
        ++v20;
    }
    while (v20 < 256);
    v11->glyphs[10].cx = 0;
    v11->glyphs[13].cx = 0;
    SelectObject(m_hdc, h);
    ++m_fontCount;
    return v18;
}

// 0x10012740
int STATUS_FONT::GetFontId(const char * faceName, int size)
{
    return GetFont((char *)faceName, size);
}

// 0x10012680
void STATUS_FONT::Measure(const char * str, int size, int, const char * sample,
                          int * outHalf, int * outHeight)
{
    int fontId = GetFont((char *)str, size);
    int v5 = 0;
    if (m_fonts[fontId].bold)
        v5 = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(sample); ++i)
        v5 += abs(m_fonts[fontId].glyphs[(unsigned char)sample[i]].cx);
    if (outHalf)
        *outHalf = v5 >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
}

// 0x10012760
void STATUS_FONT::MeasureFont(int fontId, const char * str, int * outWidth,
                              int * outHeight)
{
    int v5 = 0;
    if (m_fonts[fontId].bold)
        v5 = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(str); ++i)
        v5 += abs(m_fonts[fontId].glyphs[(unsigned char)str[i]].cx);
    if (outWidth)
        *outWidth = v5 >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
}

// 0x10011AB0
void STATUS_FONT::BlendSurfaces(int a2, int a3)
{
    dword * v32 = (dword *)m_api2d->v11(a3);
    g_blendSrcPitch = m_api2d->v07(a3, 0);
    WORD * v33 = (WORD *)m_api2d->v11(a2);
    g_blendDstPitch = m_api2d->v07(a2, 0);
    g_blendAvg = 0;
    if (m_api2d->v14())
    {
        g_blendShift = 11;
        g_blendColorKey = 0x3F003F;
        if (m_hasAvg)
            g_blendAvg = (m_avgB >> 3) +
                8 * ((m_avgG & 0x1FFFFFFC) + 32 * (m_avgR & 0xFFFFF8));
        else
            g_blendAvg = 0;
    }
    else
    {
        g_blendShift = 10;
        g_blendColorKey = 0x1F001F;
        if (m_hasAvg)
            g_blendAvg = (m_avgB >> 3) +
                4 * ((m_avgG & 0x3FFFFFF8) + 32 * (m_avgR & 0x1FFFFF8));
        else
            g_blendAvg = 0;
    }

    RECT info;
    m_api2d->v07(a2, &info);
    g_blendWidth = info.right;
    g_blendHeight = info.bottom;
    g_blendRow = 0;
    dword * src = v32;
    WORD * dst = v33;
    dword srcPitch = g_blendSrcPitch / sizeof(dword);
    dword dstPitch = g_blendDstPitch / sizeof(WORD);
    do
    {
        dword * row = src;
        WORD * drow = dst;
        g_blendCol = 0;
        do
        {
            dword p0 = row[0];
            dword * rowNext = row + srcPitch;
            dword p1 = *rowNext;
            dword v19 = p1 | p0;
            if (v19)
            {
                dword v20 = ((unsigned __int16)((p0 & 0xFFFF0000) == 0 ? g_blendAvg : 0) << 16) | p0;
                dword v21 = ((unsigned __int16)((p1 & 0xFFFF0000) == 0 ? g_blendAvg : 0) << 16) | p1;
                v20 = (unsigned __int16)((v20 & 0xFFFF) == 0 ? g_blendAvg : 0) | v20;
                v21 = (unsigned __int16)((v21 & 0xFFFF) == 0 ? g_blendAvg : 0) | v21;
                g_blendPixA = v20;
                g_blendPixB = v21;
                unsigned int lo = (g_blendPixA & 0x1F001F) + (g_blendPixB & 0x1F001F);
                unsigned int ch = ((lo & 0xFF) + ((lo >> 16) & 0xFF)) >> 2;
                unsigned int sh = ((g_blendPixA >> g_blendShift) & 0x1F001F) +
                                  ((g_blendPixB >> g_blendShift) & 0x1F001F);
                unsigned int bl = ((sh & 0xFF) + ((sh >> 16) & 0xFF)) >> 2;
                v19 = (bl << g_blendShift) | ch;
                unsigned int gs = ((g_blendPixA >> 5) & g_blendColorKey) +
                                  ((g_blendPixB >> 5) & g_blendColorKey);
                unsigned int gv = ((gs + (gs >> 16)) >> 2) & g_blendColorKey;
                v19 |= gv << 5;
            }
            ++row;
            *drow++ = (WORD)v19;
            ++g_blendCol;
        }
        while (g_blendWidth > (int)g_blendCol);
        dst += dstPitch;
        ++g_blendRow;
        src += srcPitch * 2;
    }
    while (g_blendHeight > (int)g_blendRow);

    m_api2d->v09(a2, v33);
    m_api2d->v09(a3, v32);
}

// 0x10011D50
void STATUS_FONT::ClipBlit(dword surface, RECT * a3, RECT * a4)
{
    if ((int)surface < 0)
        return;
    RECT bounds;
    m_api2d->v07(surface, &bounds);
    int v7 = a4->bottom;
    int v8 = a4->left;
    int v9 = a4->right - a4->left;
    int v26 = a4->top;
    int v10 = v7 - v26;
    int v19 = a3->right;
    int v18 = a3->left;
    float v11 = (float)v9 / (float)(v19 - v18);
    int v20 = a3->bottom;
    int v24 = v8;
    int v17 = a3->top;
    float v25 = (float)v10 / (float)(v20 - v17);
    if (v8 < 0)
    {
        a4->left = 0;
        long v12 = (long)((double)v18 - (double)v8 * v11);
        v8 = v24;
        a3->left = v12;
    }
    if (v26 < 0)
    {
        a4->top = 0;
        long v13 = (long)((double)v17 - (double)v26 * v25);
        v8 = v24;
        a3->top = v13;
    }
    if (v9 + v8 > bounds.right)
    {
        int v14 = v9 - bounds.right;
        a4->right = bounds.right;
        a3->right = (long)((double)v19 - (double)(v8 + v14) * v11);
    }
    if (v26 + v10 > bounds.bottom)
    {
        int v15 = v10 - bounds.bottom;
        a4->bottom = bounds.bottom;
        a3->bottom = (long)((double)v20 - (double)(v26 + v15) * v25);
    }
}

// 0x10012280
long __cdecl STATUS_DrawText(STATUS_FONT * font, char * face, int size,
                             int surface, int x, int y, char flags, char flags2,
                             COLORREF color, char * fmt, ...)
{
    LONG result;
    LONG fontId;
    int v12;
    HDC v13;
    int v14;
    int v15;
    int v16;
    int v17;
    int h;
    HGDIOBJ ha;
    RECT v20;
    RECT rc;
    RECT v22;
    int v24;
    int v25;
    int v26;
    int v27;
    int v28;
    int v29;
    RECT v30;
    RECT v31;
    RECT v32;
    char Buffer[2048];
    va_list va;

    va_start(va, fmt);
    v16 = 0;
    h = 0;
    vsprintf(Buffer, fmt, va);
    result = font->GetFont(face, size);
    fontId = result;
    if (result >= 0)
    {
        font->MeasureFont(fontId, Buffer, &v26, &v28);
        result = v26;
        v20.left = 0;
        v20.right = v26;
        v20.top = 0;
        v20.bottom = v28;
        if (v26 > 0 && v28 > 0)
        {
            v24 = (int)font->m_api2d->v02(&v20);
            rc = v20;
            result = 2 * (v20.right - v20.left);
            v22.left = 0;
            v22.top = 0;
            v22.right = result;
            v22.bottom = 2 * (v20.bottom - v20.top);
            if (result != 0)
            {
                if (v22.bottom != 0)
                {
                    v12 = (int)font->m_api2d->v02(&v22);
                    v25 = flags & 1;
                    if (v25 != 0)
                    {
                        OffsetRect(&rc, (long)((double)x - (double)v20.right * 0.5), 0);
                        v16 = 1;
                    }
                    v27 = flags & 4;
                    if (v27 != 0)
                    {
                        OffsetRect(&rc, 0, (long)((double)y - (double)v20.bottom * 0.5));
                        h = 1;
                    }
                    v29 = flags & 2;
                    if (v29 != 0)
                    {
                        OffsetRect(&rc, x - v20.right, 0);
                        v16 = 1;
                    }
                    int v23 = flags & 8;
                    if (v23 != 0)
                    {
                        OffsetRect(&rc, 0, y - v20.bottom);
                        h = 1;
                    }
                    if (!v16)
                        OffsetRect(&rc, x, 0);
                    if (!h)
                        OffsetRect(&rc, 0, y);
                    font->m_api2d->v05(0, v24, surface, &v22, &rc, 0);
                    v13 = font->m_api2d->v13(v12);
                    SetBkMode(v13, 1);
                    SetTextColor(v13, color);
                    ha = SelectObject(v13, font->m_fonts[fontId].font);
                    DrawTextA(v13, Buffer, strlen(Buffer), &v22,
                              ((flags2 & 1) ^ 1) | 4);
                    SelectObject(v13, ha);
                    font->m_api2d->v12(v12, v13);
                    v14 = v24;
                    font->BlendSurfaces(v24, v12);
                    font->m_api2d->v07(v14, &v32);
                    v15 = y;
                    v17 = x;
                    if (v25)
                        v17 = (long)((double)x - (double)v20.right * 0.5);
                    if (v27)
                        v15 = (long)((double)y - (double)v20.bottom * 0.5);
                    if (v29)
                        v17 -= v20.right;
                    if (v23)
                        v15 -= v20.bottom;
                    if (v14 >= 0)
                    {
                        font->m_api2d->v07(v14, &v30);
                        v31 = v30;
                        OffsetRect(&v31, v17, v15);
                        font->ClipBlit(surface, &v30, &v31);
                        font->m_api2d->v05(0, surface, v14, &v31, &v30, 1);
                    }
                    font->m_api2d->v08(v14);
                    return (long)font->m_api2d->v08(v12);
                }
            }
        }
    }
    return result;
}
