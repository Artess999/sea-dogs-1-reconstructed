#include <windows.h>
#include "api2d.h"
#include <string.h>
#include "INTRODUCTION.h"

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

    int handle = g_api2dGlobal->LoadSprite(key);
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
        src->right = (int)((double)srcRight - (double)(left + width - screenWidth) * scaleX);
    }
    if (top + height > screenHeight)
    {
        dst->bottom = screenHeight;
        src->bottom = (int)((double)srcBottom - (double)(top + height - screenHeight) * scaleY);
    }
}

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
