#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "MENU_font.h"
#include "MENU_path.h"

// ---------------------------------------------------------------------------
// Font manager (0x9FD6C bytes): 196 entries of 0xD0C bytes plus the 0x3C-byte
// tail that holds glyphs 251..255 of the last entry and the font count.
// ---------------------------------------------------------------------------

MenuFont::MenuFont(VAPI * api, API2D *)
{
    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = 5;
    rc.bottom = 5;

    m_api = api;
    m_api2d = reinterpret_cast<API2D *>(api->v59(api->v50(), 1));
    if (m_api && m_api2d)
    {
        m_path = new MenuPath(aFontsIni, aResourceIni_1,
                              (const char *)byte_1001F848);
        m_tail.fontCount = 0;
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

MenuFont::~MenuFont()
{
    for (int i = 0; i < m_tail.fontCount; ++i)
        DeleteObject(m_fonts[i].font);
    m_api2d->v12(m_surface, m_hdc);
    m_api2d->v08(m_surface);
    if (m_path)
        delete m_path;
    m_tail.fontCount = 0;
}

int MenuFont::GetFont(char * faceName, int size)
{
    float scale = m_scale;
    float userScale = 1.0f;
    if (!faceName)
        return -1;

    int charset = 0;
    int cWeight = 400;
    char pszFaceName[256];
    strcpy(pszFaceName, faceName);

    MENU_GAME_INFO * info = reinterpret_cast<MENU_GAME_INFO *>(m_api->v31());
    if (info)
    {
        sscanf(m_path->GetKey(info->language, faceName), aFDDS,
               &userScale, &cWeight, &charset, pszFaceName);
    }

    int height = (int)((double)size * (double)scale * (double)userScale);
    int index = 0;
    int count = m_tail.fontCount;
    if (count > 0)
    {
        for (; index < count; ++index)
        {
            if (m_fonts[index].height == height &&
                _strcmpi(faceName, m_fonts[index].faceName) == 0)
                return index;
        }
    }

    MENU_FONT_ENTRY * entry = &m_fonts[index];
    entry->font = CreateFontA(2 * height, 0, 0, 0, cWeight, 0, 0, 0,
                              charset != 0 ? 204 : 1, 2, 0, 1, 2,
                              pszFaceName);
    entry->height = height;
    strcpy(entry->faceName, faceName);
    entry->bold = 0;
    if (!_strcmpi(_strlwr(entry->faceName), String2))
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

int MenuFont::GetFontId(const char * faceName, int size)
{
    return GetFont((char *)faceName, size);
}

int * MenuFont::MeasureFont(int fontId, const char * str,
                            int * outWidth, int * outHeight)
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

int * MenuFont::MeasureText(char * faceName, int size, int,
                            const char * chars,
                            int * outWidth, int * outHeight)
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

void MenuFont::BlendSurfaces(int a2, int a3)
{
    dword * src = reinterpret_cast<dword *>(m_api2d->v11(a3));
    dword_1001F808 = m_api2d->v07(a3, 0);
    WORD * dst = reinterpret_cast<WORD *>(m_api2d->v11(a2));
    dword_1001F810 = m_api2d->v07(a2, 0);
    dword_1001F844 = 0;
    if (m_api2d->v14())
    {
        byte_1001F83C = 11;
        dword_1001F80C = 0x3F003F;
        if (m_hasAvg)
            dword_1001F844 = ((dword)m_avgB >> 3) +
                8 * (((dword)m_avgG & 0x1FFFFFFC) +
                     32 * ((dword)m_avgR & 0xFFFFF8));
        else
            dword_1001F844 = 0;
    }
    else
    {
        byte_1001F83C = 10;
        dword_1001F80C = 0x1F001F;
        if (m_hasAvg)
            dword_1001F844 = ((dword)m_avgB >> 3) +
                4 * (((dword)m_avgG & 0x3FFFFFF8) +
                     32 * ((dword)m_avgR & 0x1FFFFF8));
        else
            dword_1001F844 = 0;
    }

    RECT info;
    m_api2d->v07(a2, &info);
    dword_1001F814 = info.right;
    dword_1001F834 = info.bottom;
    dword_1001F840 = 0;

    dword srcPitch = dword_1001F808 / sizeof(dword);
    dword dstPitch = dword_1001F810 / sizeof(WORD);
    dword * srcRow = src;
    WORD * dstRow = dst;
    do
    {
        dword * row = srcRow;
        WORD * drow = dstRow;
        dword_1001F838 = 0;
        do
        {
            dword p0 = row[0];
            dword p1 = row[srcPitch];
            dword value = p1 | p0;
            if (value)
            {
                dword v20 = p0;
                if ((v20 & 0xFFFF0000) == 0)
                    v20 |= ((dword)(unsigned short)dword_1001F844) << 16;
                if ((v20 & 0xFFFF) == 0)
                    v20 |= (dword)(unsigned short)dword_1001F844;
                dword v21 = p1;
                if ((v21 & 0xFFFF0000) == 0)
                    v21 |= ((dword)(unsigned short)dword_1001F844) << 16;
                if ((v21 & 0xFFFF) == 0)
                    v21 |= (dword)(unsigned short)dword_1001F844;
                dword_1001F804 = v20;
                dword_1001F82C = v21;

                unsigned int lo = (dword_1001F804 & 0x1F001F) +
                                  (dword_1001F82C & 0x1F001F);
                unsigned int ch = ((lo & 0xFF) + ((lo >> 16) & 0xFF)) >> 2;
                unsigned int sh =
                    ((dword_1001F804 >> byte_1001F83C) & 0x1F001F) +
                    ((dword_1001F82C >> byte_1001F83C) & 0x1F001F);
                unsigned int bl = ((sh & 0xFF) + ((sh >> 16) & 0xFF)) >> 2;
                value = (bl << byte_1001F83C) | ch;
                unsigned int gs =
                    ((dword_1001F804 >> 5) & dword_1001F80C) +
                    ((dword_1001F82C >> 5) & dword_1001F80C);
                unsigned int gv = ((gs + (gs >> 16)) >> 2) & dword_1001F80C;
                value |= gv << 5;
            }
            ++row;
            *drow++ = (WORD)value;
            ++dword_1001F838;
        }
        while (dword_1001F814 > dword_1001F838);
        dstRow += dstPitch;
        ++dword_1001F840;
        srcRow += srcPitch * 2;
    }
    while (dword_1001F834 > dword_1001F840);

    m_api2d->v09(a2, dst);
    m_api2d->v09(a3, src);
}

void MenuFont::ClipBlit(int surface, RECT * a3, RECT * a4)
{
    if (surface < 0)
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
    double v11 = (double)v9 / (double)(v19 - v18);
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

// ---------------------------------------------------------------------------
// Text drawing (0x10010FB0).
// ---------------------------------------------------------------------------
LONG __cdecl MenuDrawText(MenuFont * font, char * face, int size,
                          int surface, int x, int y, int flags, int flags2,
                          COLORREF color, const char * fmt, ...)
{
    LONG result;
    int fontId;
    int v12;
    HDC hdc;
    int v14;
    int v15;
    int v16;
    int v17;
    int h;
    HGDIOBJ oldFont;
    RECT v20;
    RECT rc;
    RECT v22;
    int v23;
    int v24;
    int v25;
    int w;
    int hgt;
    int v27;
    int v29;
    RECT v30;
    RECT v31;
    RECT unusedRect;
    char chText[2048];
    va_list va;

    va_start(va, fmt);
    v16 = 0;
    h = 0;
    vsprintf(chText, fmt, va);
    result = font->GetFont(face, size);
    fontId = result;
    if (result >= 0)
    {
        font->MeasureFont(fontId, chText, &w, &hgt);
        result = w;
        v20.left = 0;
        v20.right = w;
        v20.top = 0;
        v20.bottom = hgt;
        if (w > 0 && hgt > 0)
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
                        OffsetRect(&rc,
                                   (LONG)(x - v20.right * flt_1001A19C), 0);
                        v16 = 1;
                    }
                    v27 = flags & 4;
                    if (v27 != 0)
                    {
                        OffsetRect(&rc, 0,
                                   (LONG)(y - v20.bottom * flt_1001A19C));
                        h = 1;
                    }
                    v23 = flags & 2;
                    if (v23 != 0)
                    {
                        OffsetRect(&rc, x - v20.right, 0);
                        v16 = 1;
                    }
                    v29 = flags & 8;
                    if (v29 != 0)
                    {
                        OffsetRect(&rc, 0, y - v20.bottom);
                        h = 1;
                    }
                    if (!v16)
                        OffsetRect(&rc, x, 0);
                    if (!h)
                        OffsetRect(&rc, 0, y);
                    font->m_api2d->v05(0, v12, surface, &v22, &rc, 0);
                    hdc = font->m_api2d->v13(v12);
                    SetBkMode(hdc, 1);
                    SetTextColor(hdc, color);
                    oldFont = SelectObject(hdc, font->m_fonts[fontId].font);
                    DrawTextA(hdc, chText, strlen(chText), &v22,
                              ((flags2 & 1) == 0) | 4);
                    SelectObject(hdc, oldFont);
                    font->m_api2d->v12(v12, hdc);
                    v14 = v24;
                    font->BlendSurfaces(v24, v12);
                    font->m_api2d->v07(v14, &unusedRect);
                    v15 = y;
                    v17 = x;
                    if (v25)
                        v17 = (LONG)(x - v20.right * flt_1001A19C);
                    if (v27)
                        v15 = (LONG)(y - v20.bottom * flt_1001A19C);
                    if (v23)
                        v17 -= v20.right;
                    if (v29)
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
                    return (LONG)font->m_api2d->v08(v12);
                }
            }
        }
    }
    return result;
}
