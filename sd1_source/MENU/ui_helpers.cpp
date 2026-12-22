// MENU.dll 2D helpers and UI window manager (reference 0x10011840..0x10012A50).
#include "MENU_helpers.h"
#include "api2d.h"

// 0x10011850
int __fastcall InitMenuHelpers(API2D *api2d)
{
    g_helperApi2d = api2d;
    for (int i = 0; i < 0x400; ++i)
        g_trackedSurfaces[i] = (dword)-1234;
    return -1234;
}

// 0x10011870
void __fastcall SetHelperSurface(dword surface)
{
    g_helperTargetSurface = surface;
}

// 0x10011880
void __stdcall SetHelperScale(float sx, float sy)
{
    g_helperScaleX = sx;
    g_helperScaleY = sy;
}

// 0x100118A0
int __fastcall MenuFileExists(const char *name)
{
    FILE *f = fopen(name, g_strR);
    if (!f)
        return 0;
    fclose(f);
    return 1;
}

// 0x100118D0
void DrawDraggedImage()
{
    if ((int)g_draggedSurface >= 0)
    {
        RECT src;
        RECT dst;
        int dx = (int)g_dragOffsetX;
        int offsetY = (int)g_dragOffsetY;
        g_helperApi2d->GetSpriteRect(g_draggedSurface, &src);
        dst = src;
        OffsetRect(&dst, dx, offsetY);
        ClipRectToScreen(&src, &dst);
        g_helperApi2d->DrawSpriteBlend(0, g_helperTargetSurface, g_draggedSurface, &dst, &src, 0);
    }
}

// 0x10011960
BOOL __fastcall GetMenuCursorPos(POINT *pt)
{
    return GetCursorPos(pt);
}

// 0x10011970
int __fastcall LoadSuffixedImage(const char *name, const char *suffix, const char *prefix)
{
    char base[256];
    char buffer[256];

    CopyToken(name, base, (const char *)&g_assetDelimiter);
    sprintf(buffer, g_strFormatStr2, base, suffix);
    return LoadImageCached(buffer, prefix);
}

// 0x10011A10
void FreeMenuHelpers()
{
    int count = (int)g_trackedSurfaceCount;
    if (count > 0)
    {
        for (int i = 0; i < (int)g_trackedSurfaceCount; ++i)
        {
            if ((int)g_trackedSurfaces[i] >= 0)
                g_helperApi2d->ReleaseSprite(g_trackedSurfaces[i]);
        }
    }
    if ((int)g_draggedSurface >= 0)
        g_helperApi2d->ReleaseSprite(g_draggedSurface);
    g_trackedSurfaceCount = 0;
}

// 0x10011A70
int __fastcall CreateTrackedSurface(RECT *rect)
{
    int result = (int)g_helperApi2d->CreateSprite(rect);
    if (result >= 0)
    {
        dword index = g_trackedSurfaceCount;
        g_trackedSurfaces[index] = (dword)result;
        g_trackedSurfaceCount = index + 1;
    }
    return result;
}

// 0x10011AA0
int __fastcall LoadImageUncached(const char *name, const char *prefix)
{
    char path[256];
    memcpy(path, &g_pathPrefixWordA, 2);
    memset(path + 2, 0, 0xFD);
    strcat(path, prefix);
    strcat(path, name);
    if (!strlen(path))
        return -1;
    return (int)g_helperApi2d->LoadSprite(path);
}

// 0x10011B50
int __fastcall LoadImageCached(const char *name, const char *prefix)
{
    char path[256];
    memcpy(path, &g_pathPrefixWordB, 2);
    memset(path + 2, 0, 0xFD);
    strcat(path, prefix);
    strcat(path, name);
    if (!strlen(path))
        return -1;

    if ((int)g_trackedSurfaceCount > 0)
    {
        for (int i = 0; i < (int)g_trackedSurfaceCount; ++i)
        {
            if (FindLayoutToken(g_surfacePathCache[i], path))
                return (int)g_trackedSurfaces[i];
        }
    }

    int result = (int)g_helperApi2d->LoadSprite(path);
    if (result < 0)
        return -1234;
    dword index = g_trackedSurfaceCount;
    g_trackedSurfaces[index] = (dword)result;
    strcpy(g_surfacePathCache[index], path);
    g_trackedSurfaceCount = index + 1;
    return result;
}

// 0x10011CA0
const char *__fastcall CopyToken(const char *text, char *out, const char *delim)
{
    if (!text || !out || !delim)
        return 0;

    const char *src = text;
    char *dst = out;
    int count = (int)strlen(text);
    while (count--)
    {
        char c = *src;
        if (c == *delim)
            break;
        *dst++ = c;
        ++src;
    }
    *dst = 0;
    if (count > 0)
        return src + 1;
    return src;
}

// 0x10011D00
void __fastcall ClipRectToScreen(RECT *src, RECT *dst)
{
    int screenWidth = (int)(g_virtualScreenWidth * g_helperScaleX + g_screenRoundBias);
    int screenHeight = (int)(g_virtualScreenHeight * g_helperScaleY + g_screenRoundBias);
    int dstTop = dst->top;
    int dstLeft = dst->left;
    int width = dst->right - dst->left;
    int height = dst->bottom - dst->top;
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
        dstLeft = origLeft;
    }
    if (dstTop < 0)
    {
        dst->top = 0;
        src->top = (int)((double)srcTop - (double)dstTop * scaleY);
        dstLeft = origLeft;
    }
    if (width + dstLeft > screenWidth)
    {
        dst->right = screenWidth;
        src->right = (int)((double)srcRight - (double)(dstLeft + width - screenWidth) * scaleX);
    }
    if (dstTop + height > screenHeight)
    {
        dst->bottom = screenHeight;
        src->bottom = (int)((double)srcBottom - (double)(dstTop + height - screenHeight) * scaleY);
    }
}

// 0x10011E50
void __fastcall ClipRectToBounds(RECT *src, RECT *dst, RECT *bounds)
{
    int boundsRight = bounds->right;
    int boundsBottom = bounds->bottom;
    int boundsLeft = bounds->left;
    int dstLeft = dst->left;
    int dstTop = dst->top;
    int width = dst->right - dst->left;
    int height = dst->bottom - dst->top;
    int boundsTop = bounds->top;
    int srcRight = src->right;
    int srcLeft = src->left;
    int srcBottom = src->bottom;
    int origLeft = dst->left;
    int srcTop = src->top;
    float scaleX = (float)((double)width / (double)(srcRight - src->left));
    double scaleY = (double)height / (double)(srcBottom - srcTop);

    if (scaleX != g_zeroFloat)
        scaleX = g_oneFloat / scaleX;
    if (scaleY != g_zeroFloat)
        scaleY = g_oneFloat / scaleY;

    if (dstLeft < boundsLeft)
    {
        dst->left = boundsLeft;
        src->left = (int)((double)srcLeft - (double)(dstLeft - boundsLeft) * scaleX);
        dstLeft = origLeft;
    }
    if (dstTop < boundsTop)
    {
        dst->top = boundsTop;
        dstLeft = origLeft;
        src->top = (int)((double)srcTop - (double)(dstTop - boundsTop) * scaleY);
    }
    if (width + dstLeft > boundsRight)
    {
        dst->right = boundsRight;
        src->right = (int)((double)srcRight - (double)(dstLeft + width - boundsRight) * scaleX);
    }
    if (dstTop + height > boundsBottom)
    {
        dst->bottom = boundsBottom;
        src->bottom = (int)((double)srcBottom - (double)(dstTop + height - boundsBottom) * scaleY);
    }
}

// 0x10011FD0
void __fastcall DrawSurfaceAt(int surface, int x, int y, int flag)
{
    if (surface >= 0)
    {
        RECT src;
        RECT dst;
        g_helperApi2d->GetSpriteRect(surface, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        ClipRectToScreen(&src, &dst);
        g_helperApi2d->DrawSpriteBlend(0, g_helperTargetSurface, surface, &dst, &src, flag);
    }
}

// 0x10012060
void __fastcall DrawImageAt(int surface, int image, int x, int y, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        g_helperApi2d->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        ClipRectToScreen(&src, &dst);
        g_helperApi2d->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
}

// 0x100120F0
void __fastcall DrawImageClipped(int surface, int image, RECT *bounds, int x, int y, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        g_helperApi2d->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        ClipRectToBounds(&src, &dst, bounds);
        g_helperApi2d->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
}

// 0x10012180
void __fastcall DrawImageRect(int surface, int image, RECT *rect, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        g_helperApi2d->GetSpriteRect(image, &src);
        ClipRectToScreen(&src, rect);
        g_helperApi2d->DrawSpriteBlend(0, surface, image, rect, &src, flag);
    }
}

// 0x100121E0
void __fastcall DrawImageRectOffset(int surface, int image, RECT *rect, int x, int y, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        g_helperApi2d->GetSpriteRect(image, &src);
        OffsetRect(rect, x, y);
        g_helperApi2d->DrawSpriteBlend(0, surface, image, rect, &src, flag);
    }
}

// 0x10012240
void __fastcall DrawImageClippedToSurface(int surface, int image, RECT *rect, int, int, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        RECT bounds;
        src = *rect;
        dst = *rect;
        g_helperApi2d->GetSpriteRect(surface, &bounds);
        ClipRectToBounds(&src, &dst, &bounds);
        g_helperApi2d->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
}

// 0x100122E0
void __fastcall BlitClipped(int surface, int image, RECT *dst, RECT *src, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        ClipRectToScreen(src, dst);
        g_helperApi2d->DrawSpriteBlend(0, surface, image, dst, src, flag);
    }
}

// 0x10012320
void __fastcall SaveSurfaceAsTga(int surface, const char *filename)
{
    if (surface < 0)
        return;

    RECT rect;
    g_helperApi2d->GetSpriteRect(surface, &rect);
    g_tgaHeader.width = (word)rect.right;
    g_tgaHeader.height = (word)rect.bottom;

    FILE *stream = fopen(filename, g_strWB_2);
    if (!stream)
        return;

    fwrite(&g_tgaHeader, 0x12, 1, stream);
    g_helperApi2d->UnlockSprite(surface, 0);
    void *locked = g_helperApi2d->LockSprite(surface);
    if (!locked)
        return;

    dword pitch = g_helperApi2d->GetSpriteRect(surface, 0);
    word *pixels = (word *)locked;
    word *row = pixels + ((rect.bottom * pitch) >> 1);
    int rowIndex = 0;
    if (rect.bottom > 0)
    {
        int rowWords = (int)(pitch >> 1);
        while (1)
        {
            row -= rowWords;
            word *src = row;
            if (QueryDisplayMode)
            {
                word *s = src;
                word *d = g_tgaRowBuffer;
                dword count = pitch >> 1;
                do
                {
                    word pixel = *s;
                    *d = (word)(((pixel >> 1) & 0x7FE0) | (pixel & 0x1F));
                    ++s;
                    ++d;
                    --count;
                } while (count);
            }
            else
            {
                memcpy(g_tgaRowBuffer, src, pitch);
            }
            fwrite(g_tgaRowBuffer, 2, rect.right, stream);
            ++rowIndex;
            if (rowIndex >= rect.bottom)
                break;
        }
    }
    g_helperApi2d->UnlockSprite(surface, row);
    fclose(stream);
}

// 0x10012490
int __fastcall QueryDisplayMode(API2D *api2d)
{
    return (int)api2d->IsScreenFlipped();
}
