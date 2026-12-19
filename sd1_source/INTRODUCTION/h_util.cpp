#include <windows.h>
#include <string.h>
#include "INTRODUCTION.h"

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

int __fastcall LoadCachedImage(const char *name, const char *prefix)
{
    char key[255];
    memcpy(key, &g_cacheTag, sizeof(g_cacheTag));
    memset(&key[2], 0, sizeof(key) - 2);
    strcat(key, prefix);
    strcat(key, name);
    if (!strlen(key))
        return -1;

    for (int i = 0; i < (int)g_surfaceCount; ++i)
    {
        if (FindMarker(g_cacheNames[i], key))
            return (int)g_surfaces[i];
    }

    int handle = g_api2dGlobal->v03(key);
    if (handle < 0)
        return -1234;
    int index = (int)g_surfaceCount;
    g_surfaces[index] = (dword)handle;
    strcpy(g_cacheNames[index], key);
    g_surfaceCount = (dword)(index + 1);
    return handle;
}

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

int __fastcall BlitImage(dword surface, int image, RECT *rect, int dx, int dy,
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
