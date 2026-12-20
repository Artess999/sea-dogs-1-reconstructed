#include <windows.h>
#include "api2d.h"
#include <string.h>
#include "INTRODUCTION_NEW.h"

void __fastcall RegisterApi2D(API2D *api2d)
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
            g_api2dGlobal->ReleaseSprite(g_surfaces[i]);
    }
    if ((int)g_surfaceDefault >= 0)
        g_api2dGlobal->ReleaseSprite(g_surfaceDefault);
    g_surfaceCount = 0;
}

dword __fastcall CreateManagedSurface(RECT *rect)
{
    dword result = g_api2dGlobal->CreateSprite(rect);
    if ((int)result >= 0)
    {
        g_surfaces[g_surfaceCount++] = result;
    }
    return result;
}

void __fastcall ClipRects(RECT *srcRect, RECT *dstRect, RECT *clipRect)
{
    int dstLeft, dstWidth, dstHeight, clipTop, origDstLeft, clipRight, clipBottom, dstTop, clipLeft, srcLeft, srcTop,
        srcRight, srcBottom;
    float srcScaleX, srcScaleY;

    clipRight = clipRect->right;
    clipBottom = clipRect->bottom;
    clipLeft = clipRect->left;
    dstLeft = dstRect->left;
    dstTop = dstRect->top;
    dstWidth = dstRect->right - dstRect->left;
    dstHeight = dstRect->bottom - dstRect->top;
    clipTop = clipRect->top;
    srcRight = srcRect->right;
    srcLeft = srcRect->left;
    srcBottom = srcRect->bottom;
    origDstLeft = dstRect->left;
    srcTop = srcRect->top;
    srcScaleX = (float)dstWidth / (float)(srcRight - srcRect->left);
    srcScaleY = (float)dstHeight / (float)(srcBottom - srcTop);
    if (srcScaleX != 0.0f)
        srcScaleX = 1.0f / srcScaleX;
    if (srcScaleY != 0.0f)
        srcScaleY = 1.0f / srcScaleY;
    if (dstLeft < clipLeft)
    {
        dstRect->left = clipLeft;
        srcRect->left = (long)((double)srcLeft - (double)(dstLeft - clipLeft) * srcScaleX);
        dstLeft = origDstLeft;
    }
    if (dstTop < clipTop)
    {
        dstRect->top = clipTop;
        dstLeft = origDstLeft;
        srcRect->top = (long)((double)srcTop - (double)(dstTop - clipTop) * srcScaleY);
    }
    if (dstWidth + dstLeft > clipRight)
    {
        dstRect->right = clipRight;
        srcRect->right = (long)((double)srcRight - (double)(dstLeft + dstWidth - clipRight) * srcScaleX);
    }
    if (dstTop + dstHeight > clipBottom)
    {
        dstRect->bottom = clipBottom;
        srcRect->bottom = (long)((double)srcBottom - (double)(dstTop + dstHeight - clipBottom) * srcScaleY);
    }
}

int __fastcall BlitSurface(int destSurface, int srcImage, RECT *clipRect, int dx, int dy, int flags)
{
    int result = 0;
    RECT srcRect;
    RECT dstRect;
    if (destSurface >= -2 && srcImage >= 0)
    {
        g_api2dGlobal->GetSpriteRect(srcImage, &srcRect);
        dstRect = srcRect;
        OffsetRect(&dstRect, dx, dy);
        ClipRects(&srcRect, &dstRect, clipRect);
        result = (int)g_api2dGlobal->DrawSpriteBlend(0, destSurface, srcImage, &dstRect, &srcRect, flags);
    }
    return result;
}

int __fastcall BlitRect(int destSurface, int srcSurface, RECT *rect, dword dx, dword dy, dword flags)
{
    int result = 0;
    RECT srcRect;
    RECT dstRect;
    RECT surfaceBounds;
    if (destSurface >= -2 && srcSurface >= 0)
    {
        srcRect = *rect;
        dstRect = *rect;
        g_api2dGlobal->GetSpriteRect(destSurface, &surfaceBounds);
        ClipRects(&srcRect, &dstRect, &surfaceBounds);
        result = (int)g_api2dGlobal->DrawSpriteBlend(0, destSurface, srcSurface, &dstRect, &srcRect, flags);
    }
    return result;
}
