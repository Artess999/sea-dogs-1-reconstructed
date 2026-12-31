#include "MENU_helpers.h"
#include "api2d.h"

int __fastcall InitMenuHelpers(API2D *api2d)
{
    g_helperApi2d = api2d;
    for (int i = 0; i < (int)(sizeof(g_trackedSurfaces) / sizeof(g_trackedSurfaces[0])); ++i)
        g_trackedSurfaces[i] = (dword)-1234;
    return -1234;
}

void __fastcall SetHelperSurface(dword surface)
{
    g_helperTargetSurface = surface;
}

void __stdcall SetHelperScale(float sx, float sy)
{
    g_helperScaleX = sx;
    g_helperScaleY = sy;
}

int __fastcall MenuFileExists(const char *name)
{
    FILE *file = fopen(name, "r");
    if (file)
    {
        fclose(file);
        return 1;
    }
    return 0;
}

void DrawDraggedImage()
{
    RECT src;
    RECT dst;
    int surface = g_draggedSurface;
    int offsetY = (int)g_dragOffsetY;
    int dx = (int)g_dragOffsetX;
    if ((int)surface >= 0)
    {
        g_helperApi2d->GetSpriteRect(surface, &src);
        dst = src;
        OffsetRect(&dst, dx, offsetY);
        ClipRectToScreen(&src, &dst);
        g_helperApi2d->DrawSpriteBlend(0, g_helperTargetSurface, surface, &dst, &src, 0);
    }
}

BOOL __fastcall GetMenuCursorPos(POINT *point)
{
    return GetCursorPos(point);
}

int __fastcall LoadSuffixedImage(const char *name, const char *suffix, const char *prefix)
{
    char base[256];
    char buffer[256];

    CopyToken(name, base, &g_assetDelimiter);
    sprintf(buffer, "%s%s", base, suffix);
    return LoadImageCached(buffer, prefix);
}

void FreeMenuHelpers()
{
    for (int i = 0; i < (int)g_trackedSurfaceCount; ++i)
    {
        if ((int)g_trackedSurfaces[i] >= 0)
            g_helperApi2d->ReleaseSprite(g_trackedSurfaces[i]);
    }
    if (g_draggedSurface >= 0)
        g_helperApi2d->ReleaseSprite(g_draggedSurface);
    g_trackedSurfaceCount = 0;
}

int __fastcall CreateTrackedSurface(RECT *rect)
{
    int surfaceIndex = (int)g_helperApi2d->CreateSprite(rect);
    if (surfaceIndex >= 0)
    {
        dword index = g_trackedSurfaceCount;
        g_trackedSurfaces[index] = (dword)surfaceIndex;
        g_trackedSurfaceCount = index + 1;
    }
    return surfaceIndex;
}

int __fastcall LoadImageUncached(const char *name, const char *prefix)
{
    char path[256];
    memcpy(path, &g_pathPrefixWordA, sizeof(g_pathPrefixWordA));
    memset(path + sizeof(g_pathPrefixWordA), 0, sizeof(path) - sizeof(g_pathPrefixWordA) - 1);
    strcat(path, prefix);
    strcat(path, name);
    if (!strlen(path))
        return -1;
    return (int)g_helperApi2d->LoadSprite(path);
}

int __fastcall LoadImageCached(const char *name, const char *prefix)
{
    char path[256];
    memcpy(path, &g_pathPrefixWordB, sizeof(g_pathPrefixWordB));
    memset(path + sizeof(g_pathPrefixWordB), 0, sizeof(path) - sizeof(g_pathPrefixWordB) - 1);
    strcat(path, prefix);
    strcat(path, name);
    if (!strlen(path))
        return -1;

    for (int i = 0; i < (int)g_trackedSurfaceCount; ++i)
    {
        if (FindLayoutToken(g_surfacePathCache[i], path))
            return (int)g_trackedSurfaces[i];
    }

    int imageIndex = (int)g_helperApi2d->LoadSprite(path);
    if (imageIndex < 0)
        return -1234;
    g_trackedSurfaces[g_trackedSurfaceCount] = (dword)imageIndex;
    strcpy(g_surfacePathCache[g_trackedSurfaceCount], path);
    g_trackedSurfaceCount++;
    return imageIndex;
}

const char *__fastcall CopyToken(const char *text, char *out, const char *delim)
{
    const char *src = text;
    if (!src || !out || !delim)
        return 0;

    char *dst = out;
    int count = (int)strlen(src);
    while (count--)
    {
        char ch = *src;
        if (ch == *delim)
            break;
        *dst++ = ch;
        ++src;
    }
    *dst = 0;
    return count > 0 ? src + 1 : src;
}

void __fastcall ClipRectToScreen(RECT *src, RECT *dst)
{
    int screenWidth = (int)(g_virtualScreenWidth * g_helperScaleX + g_screenRoundBias);
    int screenHeight = (int)(g_virtualScreenHeight * g_helperScaleY + g_screenRoundBias);
    int dstLeft = dst->left;
    int dstTop = dst->top;
    int width = dst->right - dst->left;
    int height = dst->bottom - dst->top;
    int srcRight = src->right;
    int srcLeft = src->left;
    float scaleX = (float)width / (float)(srcRight - srcLeft);
    int srcBottom = src->bottom;
    int srcTop = src->top;
    float scaleY = (float)height / (float)(srcBottom - srcTop);
    if (dstLeft < 0)
    {
        dst->left = 0;
        src->left = (int)((float)srcLeft - (float)dstLeft * scaleX);
    }
    if (dstTop < 0)
    {
        dst->top = 0;
        src->top = (int)((float)srcTop - (float)dstTop * scaleY);
    }
    if (width + dstLeft > screenWidth)
    {
        dst->right = screenWidth;
        src->right = (int)((float)srcRight - (float)(dstLeft + width - screenWidth) * scaleX);
    }
    if (dstTop + height > screenHeight)
    {
        dst->bottom = screenHeight;
        src->bottom = (int)((float)srcBottom - (float)(dstTop + height - screenHeight) * scaleY);
    }
}

void __fastcall ClipRectToBounds(RECT *src, RECT *dst, RECT *bounds)
{
    int boundsRight = bounds->right;
    int boundsBottom = bounds->bottom;
    int boundsLeft = bounds->left;
    int boundsTop = bounds->top;
    int dstLeft = dst->left;
    int dstTop = dst->top;
    int width = dst->right - dstLeft;
    int height = dst->bottom - dstTop;
    float scaleX = (float)width / (float)(src->right - src->left);
    float scaleY = (float)height / (float)(src->bottom - src->top);
    if (scaleX != g_zeroFloat)
        scaleX = g_oneFloat / scaleX;
    if (scaleY != g_zeroFloat)
        scaleY = g_oneFloat / scaleY;

    if (dstLeft < boundsLeft)
    {
        dst->left = boundsLeft;
        src->left = (int)((float)src->left - (float)(dstLeft - boundsLeft) * scaleX);
    }
    if (dstTop < boundsTop)
    {
        dst->top = boundsTop;
        src->top = (int)((float)src->top - (float)(dstTop - boundsTop) * scaleY);
    }
    if (dstLeft + width > boundsRight)
    {
        dst->right = boundsRight;
        src->right = (int)((float)src->right - (float)(dstLeft + width - boundsRight) * scaleX);
    }
    if (dstTop + height > boundsBottom)
    {
        dst->bottom = boundsBottom;
        src->bottom = (int)((float)src->bottom - (float)(dstTop + height - boundsBottom) * scaleY);
    }
}

void __fastcall DrawSurfaceAt(int surface, int x, int y, int blendFlags)
{
    if (surface >= 0)
    {
        RECT src;
        RECT dst;
        g_helperApi2d->GetSpriteRect(surface, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        ClipRectToScreen(&src, &dst);
        g_helperApi2d->DrawSpriteBlend(0, g_helperTargetSurface, surface, &dst, &src, blendFlags);
    }
}

void __fastcall DrawImageAt(int surface, int image, int x, int y, int blendFlags)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        g_helperApi2d->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        ClipRectToScreen(&src, &dst);
        g_helperApi2d->DrawSpriteBlend(0, surface, image, &dst, &src, blendFlags);
    }
}

void __fastcall DrawImageClipped(int surface, int image, RECT *bounds, int x, int y, int blendFlags)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        g_helperApi2d->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        ClipRectToBounds(&src, &dst, bounds);
        g_helperApi2d->DrawSpriteBlend(0, surface, image, &dst, &src, blendFlags);
    }
}

void __fastcall DrawImageRect(int surface, int image, RECT *rect, int blendFlags)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        g_helperApi2d->GetSpriteRect(image, &src);
        ClipRectToScreen(&src, rect);
        g_helperApi2d->DrawSpriteBlend(0, surface, image, rect, &src, blendFlags);
    }
}

void __fastcall DrawImageRectOffset(int surface, int image, RECT *rect, int x, int y, int blendFlags)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        g_helperApi2d->GetSpriteRect(image, &src);
        OffsetRect(rect, x, y);
        g_helperApi2d->DrawSpriteBlend(0, surface, image, rect, &src, blendFlags);
    }
}

void __fastcall DrawImageClippedToSurface(int surface, int image, RECT *rect, int, int, int blendFlags)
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
        g_helperApi2d->DrawSpriteBlend(0, surface, image, &dst, &src, blendFlags);
    }
}

void __fastcall BlitClipped(int surface, int image, RECT *dst, RECT *src, int blendFlags)
{
    if (surface >= -2 && image >= 0)
    {
        ClipRectToScreen(src, dst);
        g_helperApi2d->DrawSpriteBlend(0, surface, image, dst, src, blendFlags);
    }
}

void __fastcall SaveSurfaceAsTga(int surface, const char *filename)
{
    if (surface < 0)
        return;

    RECT rect;
    g_helperApi2d->GetSpriteRect(surface, &rect);
    g_tgaHeader.width = (word)rect.right;
    g_tgaHeader.height = (word)rect.bottom;

    FILE *stream = fopen(filename, "w+b");
    if (!stream)
        return;

    fwrite(&g_tgaHeader, sizeof(g_tgaHeader), 1, stream);
    g_helperApi2d->UnlockSprite(surface, 0);
    void *locked = g_helperApi2d->LockSprite(surface);
    if (!locked)
        return;

    dword pitch = g_helperApi2d->GetSpriteRect(surface, 0);
    word *row = (word *)locked + ((rect.bottom * pitch) >> 1);
    int rowIndex = 0;
    if (rect.bottom > 0)
    {
        while (1)
        {
            row -= pitch >> 1;
            if (QueryDisplayMode == 0)
            {
                memcpy(g_tgaRowBuffer, row, pitch);
            }
            else
            {
                __asm
                {
                    mov esi, row
                    mov edi, offset g_tgaRowBuffer
                    mov ecx, pitch
                    shr ecx, 1
                conv_loop1:
                    movzx eax, word ptr [esi]
                    mov ebx, eax
                    and eax, 1Fh
                    shr ebx, 1
                    and ebx, 7FE0h
                    or eax, ebx
                    mov word ptr [edi], ax
                    add esi, 2
                    add edi, 2
                    dec ecx
                    jnz conv_loop1
                }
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

int __fastcall QueryDisplayMode(API2D *api2d)
{
    return (int)api2d->IsScreenFlipped();
}
