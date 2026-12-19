#include <windows.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"

void __fastcall RegisterApi2D(INTRO_API2D *api2d)
{
    g_api2dGlobal = api2d;
    for (int i = 0; i < 0x400; ++i)
        g_surfaces[i] = 0xFFFFFB2E;
}

void __fastcall SetCurrentSurface(dword surface)
{
    g_curSurface = surface;
}

void __stdcall SetRenderScale(float sx, float sy)
{
    g_scaleX = sx;
    g_scaleY = sy;
}

BOOL __fastcall GetCursorPoint(LPPOINT pt)
{
    return GetCursorPos(pt);
}

void ReleaseSurfaces()
{
    for (int i = 0; i < (int)g_surfaceCount; ++i)
    {
        if ((int)g_surfaces[i] >= 0)
            g_api2dGlobal->v08(g_surfaces[i]);
    }
    if ((int)g_surfaceDefault >= 0)
        g_api2dGlobal->v08(g_surfaceDefault);
    g_surfaceCount = 0;
}

dword __fastcall CreateManagedSurface(RECT *rect)
{
    dword result = g_api2dGlobal->v02(rect);
    if ((int)result >= 0)
    {
        g_surfaces[g_surfaceCount++] = result;
    }
    return result;
}

void __fastcall ClipRects(RECT *a1, RECT *a2, RECT *a3)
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

int __fastcall BlitSurface(int a1, int a2, RECT *a3, int a4, int dy, int a6)
{
    int result = 0;
    RECT v9;
    RECT rc;
    if (a1 >= -2 && a2 >= 0)
    {
        g_api2dGlobal->v07(a2, &v9);
        rc = v9;
        OffsetRect(&rc, a4, dy);
        ClipRects(&v9, &rc, a3);
        result = (int)g_api2dGlobal->v05(0, a1, a2, &rc, &v9, a6);
    }
    return result;
}

int __fastcall BlitRect(int a1, int a2, RECT *a3, dword, dword, dword a6)
{
    int result = 0;
    RECT v12;
    RECT v13;
    RECT v14;
    if (a1 >= -2 && a2 >= 0)
    {
        v12 = *a3;
        v13 = *a3;
        g_api2dGlobal->v07(a1, &v14);
        ClipRects(&v12, &v13, &v14);
        result = (int)g_api2dGlobal->v05(0, a1, a2, &v13, &v12, a6);
    }
    return result;
}

dword __cdecl SetTimeValue(dword value)
{
    g_timeValue = value;
    return value;
}
