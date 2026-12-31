#include <windows.h>
#include "api2d.h"
#include <string.h>
#include "INTRODUCTION.h"

void __fastcall RegisterApi2D(API2D *api2d)
{
    g_api2dGlobal = api2d;
    for (int i = 0; i < (int)(sizeof(g_surfaces) / sizeof(g_surfaces[0])); ++i)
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

BOOL __fastcall GetCursorPoint(LPPOINT point)
{
    return GetCursorPos(point);
}

void ReleaseSurfaces()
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

dword __fastcall CreateManagedSurface(RECT *rect)
{
    dword surfaceIndex = g_api2dGlobal->CreateSprite(rect);
    if ((int)surfaceIndex >= 0)
    {
        g_surfaces[g_surfaceCount++] = surfaceIndex;
    }
    return surfaceIndex;
}

void __fastcall ClipRects(RECT *srcRect, RECT *dstRect, RECT *clipRect)
{
    int dstLeft, dstWidth, dstHeight, clipTop, clipRight, clipBottom, dstTop, clipLeft, srcLeft, srcTop, srcRight,
        srcBottom;
    float srcScaleX, srcScaleY;

    clipRight = clipRect->right;
    clipBottom = clipRect->bottom;
    clipLeft = clipRect->left;
    clipTop = clipRect->top;
    dstLeft = dstRect->left;
    dstTop = dstRect->top;
    dstWidth = dstRect->right - dstLeft;
    dstHeight = dstRect->bottom - dstTop;
    srcRight = srcRect->right;
    srcLeft = srcRect->left;
    srcScaleX = (float)dstWidth / (float)(srcRight - srcLeft);
    srcBottom = srcRect->bottom;
    srcTop = srcRect->top;
    srcScaleY = (float)dstHeight / (float)(srcBottom - srcTop);
    if (srcScaleX != 0.0f)
        srcScaleX = 1.0f / srcScaleX;
    if (srcScaleY != 0.0f)
        srcScaleY = 1.0f / srcScaleY;
    if (dstLeft < clipLeft)
    {
        dstRect->left = clipLeft;
        srcRect->left = (long)(srcLeft - (dstLeft - clipLeft) * srcScaleX);
    }
    if (dstTop < clipTop)
    {
        dstRect->top = clipTop;
        srcRect->top = (long)(srcTop - (dstTop - clipTop) * srcScaleY);
    }
    if (dstWidth + dstLeft > clipRight)
    {
        dstRect->right = clipRight;
        srcRect->right = (long)(srcRight - (dstLeft + dstWidth - clipRight) * srcScaleX);
    }
    if (dstTop + dstHeight > clipBottom)
    {
        dstRect->bottom = clipBottom;
        srcRect->bottom = (long)(srcBottom - (dstTop + dstHeight - clipBottom) * srcScaleY);
    }
}

int __fastcall BlitSurface(int destSurface, int srcImage, RECT *clipRect, int dx, int dy, int flags)
{
    RECT srcRect;
    RECT dstRect;
    if (destSurface >= -2 && srcImage >= 0)
    {
        g_api2dGlobal->GetSpriteRect(srcImage, &srcRect);
        dstRect = srcRect;
        OffsetRect(&dstRect, dx, dy);
        ClipRects(&srcRect, &dstRect, clipRect);
        return (int)g_api2dGlobal->DrawSpriteBlend(0, destSurface, srcImage, &dstRect, &srcRect, flags);
    }
}

int __fastcall BlitRect(int destSurface, int srcSurface, RECT *rect, dword, dword, dword flags)
{
    RECT srcRect;
    RECT dstRect;
    RECT surfaceBounds;
    if (destSurface >= -2 && srcSurface >= 0)
    {
        srcRect = *rect;
        dstRect = *rect;
        g_api2dGlobal->GetSpriteRect(destSurface, &surfaceBounds);
        ClipRects(&srcRect, &dstRect, &surfaceBounds);
        return (int)g_api2dGlobal->DrawSpriteBlend(0, destSurface, srcSurface, &dstRect, &srcRect, flags);
    }
}

int __fastcall LoadCachedImage(const char *name, const char *prefix)
{
    char key[255];
    memcpy(key, &g_cacheTag, sizeof(g_cacheTag));
    memset(&key[2], 0, sizeof(key) - sizeof(g_cacheTag));
    strcat(key, prefix);
    strcat(key, name);
    if (!strlen(key))
        return -1;

    for (int i = 0; i < g_surfaceCount; ++i)
    {
        if (FindMarker(g_cacheNames[i], key))
            return (int)g_surfaces[i];
    }

    int handle = (int)g_api2dGlobal->LoadSprite(key);
    if (handle < 0)
        return -1234;
    g_surfaces[g_surfaceCount] = (dword)handle;
    strcpy(g_cacheNames[g_surfaceCount], key);
    g_surfaceCount++;
    return handle;
}

void __fastcall ClipScreenRects(RECT *src, RECT *dst)
{
    int screenWidth = (int)(g_scaleX * 800.0f + 0.3f);
    int screenHeight = (int)(g_scaleY * 600.0f + 0.3f);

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
    if (height + dstTop > screenHeight)
    {
        dst->bottom = screenHeight;
        src->bottom = (int)((float)src->bottom - (float)(dstTop + height - screenHeight) * scaleY);
    }
}

int __fastcall BlitImage(dword surface, int image, RECT *rect, int dx, int dy, int blendFlags)
{
    if ((int)surface >= -2 && image >= 0)
    {
        RECT src;
        g_api2dGlobal->GetSpriteRect((dword)image, &src);
        OffsetRect(rect, dx, dy);
        ClipScreenRects(&src, rect);
        return (int)g_api2dGlobal->DrawSpriteBlend(0, surface, (dword)image, rect, &src, (dword)blendFlags);
    }
}
