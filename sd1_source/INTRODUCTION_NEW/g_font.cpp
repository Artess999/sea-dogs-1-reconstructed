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
    g_ptr418 = (dword)api;
    m_api = api;
    g_ptr41c = (dword)m_api->v59(m_api->v50(), 1);
    g_ptr420 = (dword)m_api->v59(m_api->v50(), 3);
    g_ptr414 = (dword)m_api->v60((dword)-1);
    m_curWidget = -1;
    m_widgetCount = 0;
    unk_82C = 0;
    unk_830 = 0;
    unk_08 = 0;
    unk_824 = 0;
    unk_828 = 0;
    m_cookie = (void *)cookie;
}

INTRO_TEXTBOX *INTRO_API2D_WRAPPER::CreateText(dword a2, RECT *rect,
                                               const char *fontName,
                                               INTRO_FONT *font, int fontSize,
                                               dword surface,
                                               INTRO_NOTIFY callback, void *user)
{
    INTRO_TEXTBOX *w = new INTRO_TEXTBOX;
    if (!w)
        return 0;
    w->m_font = font;
    if (!w->Setup(a2, rect, fontName, fontSize, surface, callback, user))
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
    m_api2d = (API2D *)api->v59(api->v50(), 1);
    if (m_api && m_api2d)
    {
        m_path = new INTRO_PATH(aFontsIni, aResourceIni, g_emptyLang);
        m_fontCount = 0;
        m_scale = 1.0f;
        m_surface = m_api2d->v02(&r);
        m_hdc = m_api2d->v13(m_surface);
        SetMapMode(m_hdc, 1);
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

INTRO_FONT::~INTRO_FONT()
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
    {
        delete m_path;
    }
    m_fontCount = 0;
}

int INTRO_FONT::GetFont(char *faceName, int size)
{
    float v17 = m_scale;
    float v22 = 1.0f;
    if (!faceName)
        return -1;

    int v21 = 0;
    int cWeight = 400;
    char pszFaceName[256];
    strcpy(pszFaceName, faceName);

    GAME_INFO *info = (GAME_INFO *)m_api->v31();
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
        INTRO_FONT_ENTRY *fe = m_fonts;
        for (; v9 < m_fontCount; ++v9, ++fe)
        {
            if (fe->height == v8 && _strcmpi(faceName, fe->faceName) == 0)
                return v9;
        }
        v18 = v9;
    }

    INTRO_FONT_ENTRY *v11 = &m_fonts[v9];
    v11->font = CreateFontA(2 * v8, 0, 0, 0, cWeight, 0, 0, 0,
                            v21 != 0 ? 204 : 1, 2, 0, 1, 2, pszFaceName);
    v11->height = v8;
    strcpy(v11->faceName, faceName);
    v11->bold = 0;
    char *v12 = _strlwr(v11->faceName);
    if (!_strcmpi(v12, String2))
        v11->bold = 1;

    HGDIOBJ v13 = SelectObject(m_hdc, v11->font);
    int v20 = 0;
    HGDIOBJ h = v13;
    char String[2];
    String[1] = 0;
    SIZE psizl;
    INTRO_GLYPH *v14 = v11->glyphs;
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

int INTRO_FONT::FitFont(char *faceName, int size)
{
    return GetFont(faceName, size);
}

int INTRO_FONT::GetFontId(const char *faceName, int size)
{
    return GetFont((char *)faceName, size);
}

void INTRO_FONT::Measure(const char *str, int size, int, const char *sample,
                         int *outHalf, int *outHeight)
{
    int fontId = GetFont((char *)str, size);
    int v5 = 0;
    if (m_fonts[fontId].bold)
        v5 = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(sample); ++i)
    {
        v5 += abs(m_fonts[fontId].glyphs[(unsigned char)sample[i]].cx);
    }
    if (outHalf)
        *outHalf = v5 >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
}

void INTRO_FONT::MeasureFont(int fontId, const char *str, int *outWidth,
                             int *outHeight)
{
    int v5 = 0;
    if (m_fonts[fontId].bold)
        v5 = 2 * abs(m_fonts[fontId].glyphs[65].cx);
    for (unsigned int i = 0; i < strlen(str); ++i)
    {
        v5 += abs(m_fonts[fontId].glyphs[(unsigned char)str[i]].cx);
    }
    if (outWidth)
        *outWidth = v5 >> 1;
    if (outHeight)
        *outHeight = m_fonts[fontId].height;
}

void INTRO_FONT::BlendSurfaces(int a2, int a3)
{
    dword *v32 = (dword *)m_api2d->v11(a3);
    g_conv438 = m_api2d->v07(a3, 0);
    WORD *v33 = (WORD *)m_api2d->v11(a2);
    g_conv440 = m_api2d->v07(a2, 0);
    g_conv474 = 0;
    if (m_api2d->v14())
    {
        g_conv46c = 11;
        g_conv43c = 0x3F003F;
        if (m_hasAvg)
            g_conv474 = ((dword)m_avgB >> 3) +
                8 * ((m_avgG & 0x1FFFFFFC) + 32 * (m_avgR & 0xFFFFF8));
        else
            g_conv474 = 0;
    }
    else
    {
        g_conv46c = 10;
        g_conv43c = 0x1F001F;
        if (m_hasAvg)
            g_conv474 = ((dword)m_avgB >> 3) +
                4 * ((m_avgG & 0x3FFFFFF8) + 32 * (m_avgR & 0x1FFFFF8));
        else
            g_conv474 = 0;
    }

    RECT info;
    m_api2d->v07(a2, &info);
    g_conv444 = info.right;
    g_conv464 = info.bottom;
    g_conv470 = 0;
    dword *src = v32;
    WORD *dst = v33;
    dword srcPitch = g_conv438 / sizeof(dword);
    dword dstPitch = g_conv440 / sizeof(WORD);
    do
    {
        dword *row = src;
        WORD *drow = dst;
        g_conv468 = 0;
        do
        {
            dword p0 = row[0];
            dword *rowNext = row + srcPitch;
            dword p1 = *rowNext;
            dword v19 = p1 | p0;
            if (v19)
            {
                dword v20 = ((unsigned __int16)((p0 & 0xFFFF0000) == 0 ? g_conv474 : 0) << 16) | p0;
                dword v21 = ((unsigned __int16)((p1 & 0xFFFF0000) == 0 ? g_conv474 : 0) << 16) | p1;
                v20 = (unsigned __int16)((v20 & 0xFFFF) == 0 ? g_conv474 : 0) | v20;
                v21 = (unsigned __int16)((v21 & 0xFFFF) == 0 ? g_conv474 : 0) | v21;
                g_conv434 = v20;
                g_conv45c = v21;
                unsigned int lo = (g_conv434 & 0x1F001F) + (g_conv45c & 0x1F001F);
                unsigned int ch = ((lo & 0xFF) + ((lo >> 16) & 0xFF)) >> 2;
                unsigned int sh = ((g_conv434 >> g_conv46c) & 0x1F001F) +
                                  ((g_conv45c >> g_conv46c) & 0x1F001F);
                unsigned int bl = ((sh & 0xFF) + ((sh >> 16) & 0xFF)) >> 2;
                v19 = (bl << g_conv46c) | ch;
                unsigned int gs = ((g_conv434 >> 5) & g_conv43c) +
                                  ((g_conv45c >> 5) & g_conv43c);
                unsigned int gv = ((gs + (gs >> 16)) >> 2) & g_conv43c;
                v19 |= gv << 5;
            }
            ++row;
            *drow++ = (WORD)v19;
            ++g_conv468;
        }
        while (g_conv444 > (unsigned int)g_conv468);
        dst += dstPitch;
        ++g_conv470;
        src += srcPitch * 2;
    }
    while (g_conv464 > (unsigned int)g_conv470);

    m_api2d->v09(a2, v33);
    m_api2d->v09(a3, v32);
}

void INTRO_FONT::ClipBlit(dword surface, RECT *a3, RECT *a4)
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
