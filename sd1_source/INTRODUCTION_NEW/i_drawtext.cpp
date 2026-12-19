#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"

long __cdecl IntroDrawText(INTRO_FONT *font, char *face, int size, int surface,
                           int x, int y, char flags, char flags2,
                           COLORREF color, char *fmt, ...)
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
    int v23;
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
                    return (long)font->m_api2d->v08(v12);
                }
            }
        }
    }
    return result;
}
