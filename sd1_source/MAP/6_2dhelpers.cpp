// 2D / file helpers and UI manager.
#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <string.h>
#include "MAP.h"

void __fastcall MapRegisterApi2D(API2D *api2d)
{
    g_blitApi2d = api2d;
    for (int i = 0; i < 0x400; ++i)
        g_surfaceHandles[i] = -1234;
}

void __fastcall MapSetCurrentSurface(dword surface)
{
    g_currentSurface = surface;
}

void __stdcall MapSetScale(float scaleX, float scaleY)
{
    g_scaleX = scaleX;
    g_scaleY = scaleY;
}

int __fastcall MapFileExists(const char *name)
{
    FILE *f = fopen(name, g_readMode);
    if (f)
    {
        fclose(f);
        return 1;
    }
    return 0;
}

void MapBlitBackground()
{
    if (g_bgSurface >= 0)
    {
        RECT src;
        RECT dst;
        g_blitApi2d->GetSpriteRect(g_bgSurface, &src);
        dst = src;
        OffsetRect(&dst, g_bgOffsetX, g_bgOffsetY);
        MapClipScreenRects(&src, &dst);
        g_blitApi2d->DrawSpriteBlend(0, g_currentSurface, g_bgSurface, &dst, &src, 0);
    }
}

char *__fastcall MapFindToken(const char *text, const char *token)
{
    if (!text || !token)
        return 0;
    if (!strlen(text))
        return 0;
    const char *search = text;
    const char *tokenBase = token;
    unsigned int textSize = (unsigned int)strlen(text) + 1;
    int scanLimit = (int)textSize - 1;
    int tokenLength = (int)strlen(token);
    bool matched = false;
    for (int scanned = 0; scanned < scanLimit; ++scanned, ++search)
    {
        const char *start = search;
        token = tokenBase;
        if (*search == *token)
        {
            int matchedChars = 0;
            bool stop = false;
            while (matchedChars < tokenLength)
            {
                char tokenChar = *token;
                char textChar = *search;
                ++token;
                ++search;
                if (textChar != tokenChar)
                {
                    stop = true;
                    break;
                }
                ++matchedChars;
            }
            if (!stop && matchedChars >= tokenLength)
            {
                matched = true;
                break;
            }
            token = tokenBase;
            search = start;
        }
    }
    if (!matched)
        return 0;
    while (*search == ' ')
        ++search;
    return (char *)search;
}

char *__fastcall MapSplitToken(const char *source, char *out, const char *delim)
{
    if (!source || !out || !delim)
        return 0;
    char *dst = out;
    int remaining = (int)strlen(source);
    while (remaining-- != 0)
    {
        if (*source == *delim)
            break;
        *dst++ = *source++;
    }
    *dst = 0;
    return remaining > 0 ? (char *)(source + 1) : (char *)source;
}

void __fastcall MapReadFile(const char *name, void *buf, size_t size)
{
    memset(buf, 0, size);
    FILE *f = fopen(name, g_readBinaryMode);
    if (f)
    {
        fread(buf, size, 1, f);
        fclose(f);
    }
}

int __fastcall MapLoadImageVariant(const char *name, const char *suffix, const char *prefix)
{
    char base[256];
    char buffer[256];
    if (name)
    {
        const char *src = name;
        char *dst = base;
        unsigned int length = (unsigned int)strlen(name) + 1;
        int remaining = (int)length - 2;
        char delim = g_imageNameDelimiter[0];
        if (length != 1)
        {
            do
            {
                char ch = *src;
                if (ch == delim)
                    break;
                *dst++ = ch;
                ++src;
            } while (remaining--);
        }
        *dst = 0;
    }
    else
    {
        base[0] = 0;
    }
    sprintf(buffer, g_imageVariantNameFormat, base, suffix);
    return MapLoadImage(buffer, prefix);
}

void __fastcall MapReleaseSurfaces()
{
    for (int i = 0; i < g_surfaceCount; ++i)
    {
        if (g_surfaceHandles[i] >= 0)
            g_blitApi2d->ReleaseSprite(g_surfaceHandles[i]);
    }
    if (g_bgSurface >= 0)
        g_blitApi2d->ReleaseSprite(g_bgSurface);
    g_surfaceCount = 0;
}

int __fastcall MapCreateSurface(RECT *rc)
{
    int result = (int)g_blitApi2d->CreateSprite(rc);
    if (result >= 0)
    {
        int index = g_surfaceCount;
        g_surfaceHandles[index] = result;
        g_surfaceCount = index + 1;
    }
    return result;
}

int __fastcall MapLoadImage(const char *name, const char *prefix)
{
    char path[255];
    word prefixWord;
    memcpy(&prefixWord, g_imagePrefix, sizeof(prefixWord));
    memcpy(path, &prefixWord, sizeof(prefixWord));
    memset(path + 2, 0, sizeof(path) - 2);
    strcat(path, prefix);
    strcat(path, name);
    if (!strlen(path))
        return -1;
    for (int i = 0; i < g_surfaceCount; ++i)
    {
        if (MapFindToken(g_surfaceNames[i], path))
            return g_surfaceHandles[i];
    }
    int result = (int)g_blitApi2d->LoadSprite(path);
    if (result < 0)
        return -1234;
    g_surfaceHandles[g_surfaceCount] = result;
    strcpy(g_surfaceNames[g_surfaceCount], path);
    g_surfaceCount = g_surfaceCount + 1;
    return result;
}

void __fastcall MapClipScreenRects(RECT *src, RECT *dst)
{
    int screenWidth = (int)(g_scaleX * g_screenBaseWidth + g_screenRoundBias);
    int screenHeight = (int)(g_scaleY * g_screenBaseHeight + g_screenRoundBias);
    int dstLeft = dst->left;
    int dstTop = dst->top;
    int width = dst->right - dstLeft;
    int height = dst->bottom - dstTop;
    int srcRight = src->right;
    float scaleX = (float)width / (float)(srcRight - src->left);
    int srcLeft = src->left;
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
    if (height + dstTop > screenHeight)
    {
        dst->bottom = screenHeight;
        src->bottom = (int)((float)srcBottom - (float)(dstTop + height - screenHeight) * scaleY);
    }
}

void __fastcall MapClipRects(RECT *src, RECT *dst, RECT *bounds)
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

void __fastcall MapBlit(int image, int x, int y, int flag)
{
    if (image >= 0)
    {
        RECT src;
        RECT dst;
        g_blitApi2d->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        MapClipScreenRects(&src, &dst);
        g_blitApi2d->DrawSpriteBlend(0, g_currentSurface, image, &dst, &src, flag);
    }
}

void __fastcall MapBlitImage(int surface, int image, int x, int y, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        g_blitApi2d->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        MapClipScreenRects(&src, &dst);
        g_blitApi2d->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
}

void __fastcall MapBlitImageRaw(int surface, int image, int x, int y, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        g_blitApi2d->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        g_blitApi2d->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
}

void __fastcall MapBlitClipped(int surface, int image, RECT *bounds, int dx, int dy, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        g_blitApi2d->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, dx, dy);
        MapClipRects(&src, &dst, bounds);
        g_blitApi2d->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
}

void __fastcall MapBlitRect(int surface, int image, RECT *rect, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        g_blitApi2d->GetSpriteRect(image, &src);
        MapClipScreenRects(&src, rect);
        g_blitApi2d->DrawSpriteBlend(0, surface, image, rect, &src, flag);
    }
}

void __fastcall MapBlitRectAt(int surface, int image, RECT *rect, int dx, int dy, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT dst;
        dst.right = rect->right - rect->left;
        dst.left = 0;
        dst.top = 0;
        dst.bottom = rect->bottom - rect->top;
        OffsetRect(&dst, dx, dy);
        MapClipScreenRects(rect, &dst);
        g_blitApi2d->DrawSpriteBlend(0, surface, image, &dst, rect, flag);
    }
}

void __fastcall MapBlitScaled(int surface, int image, RECT *rect, int, int, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src = *rect;
        RECT dst = *rect;
        RECT bounds;
        g_blitApi2d->GetSpriteRect(surface, &bounds);
        MapClipRects(&src, &dst, &bounds);
        g_blitApi2d->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
}

void __fastcall MapBlitRects(int surface, int image, RECT *dst, RECT *src, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        MapClipScreenRects(src, dst);
        g_blitApi2d->DrawSpriteBlend(0, surface, image, dst, src, flag);
    }
}

// ---------------------------------------------------------------------------
// UI manager.
// ---------------------------------------------------------------------------
MAP_UI_MANAGER::MAP_UI_MANAGER()
{
    count = 0;
    active = -1;
    pressed = -1;
    m_redrawAll = 0;
}

MAP_UI_MANAGER::~MAP_UI_MANAGER()
{
}

void MAP_UI_MANAGER::UiAdd(void *windowPtr)
{
    MAP_WINDOW_BASE *widget = (MAP_WINDOW_BASE *)windowPtr;
    if (!widget)
        return;
    int i;
    for (i = 0; i < count; ++i)
    {
        if (widgets[i] == widget)
        {
            for (int j = i - 1; j >= 0; --j)
                widgets[j + 1] = widgets[j];
            widgets[0] = widget;
            active = 0;
            pressed = 0;
            return;
        }
    }
    for (int j = count - 1; j >= 0; --j)
        widgets[j + 1] = widgets[j];
    int old = count;
    widgets[0] = widget;
    count = old + 1;
    widget->Start();
    active = 0;
    pressed = 0;
}

int MAP_UI_MANAGER::UiRemove(void *windowPtr)
{
    MAP_WINDOW_BASE *widget = (MAP_WINDOW_BASE *)windowPtr;
    if (widget && widget->Stop())
    {
        for (int i = 0; i < count; ++i)
        {
            if (widgets[i] == widget)
            {
                active = 0;
                pressed = 0;
                for (int j = i; j < count; ++j)
                    widgets[j] = widgets[j + 1];
                count = count - 1;
                break;
            }
        }
    }
    int result = count;
    if (result > 0)
    {
        int i = 0;
        do
        {
            widgets[i]->m_refresh = 1;
            ++i;
        } while (--result);
    }
    return result;
}

int MAP_UI_MANAGER::UiUpdate()
{
    if (count <= 0)
        return 1;
    POINT pt;
    MapGetCursor(&pt);
    for (int i = 0; i < count; ++i)
    {
        RECT rc = widgets[i]->m_screenRect;
        OffsetRect(&rc, widgets[i]->m_offsetX, widgets[i]->m_offsetY);
        if (PtInRect(&rc, pt))
        {
            if (i >= 0)
                widgets[i]->ProcessMessage(0xF, 0, 0);
            break;
        }
    }
    for (int j = count - 1; j >= 0; --j)
    {
        if (m_redrawAll)
            widgets[j]->m_redraw = 1;
        widgets[j]->Realize();
    }
    m_redrawAll = 0;
    return 1;
}

int MAP_UI_MANAGER::UiMouseMove(int delta)
{
    if (count <= 0)
        return 1;
    POINT pt;
    MapGetCursor(&pt);
    int target = 0;
    for (;;)
    {
        if (target >= count)
        {
            target = -1;
            break;
        }
        RECT rc = widgets[target]->m_screenRect;
        OffsetRect(&rc, widgets[target]->m_offsetX, widgets[target]->m_offsetY);
        if (PtInRect(&rc, pt) || widgets[target]->m_modal)
            break;
        ++target;
    }
    if (active >= 0)
        target = active;
    if (active < 0 && pressed >= 0)
        target = pressed;
    if (target >= 0)
        widgets[target]->Execute(delta);
    return 1;
}

int MAP_UI_MANAGER::UiNotify(void *message)
{
    int widgetCount = count;
    for (int i = widgetCount - 1; i >= 0; --i)
        widgets[i]->ProcessMessage((LPBYTE)message);
    return 1;
}

void MAP_UI_MANAGER::UiBringToFront(int index)
{
    if (index < 0)
        return;
    if (index >= count)
        return;
    if (widgets[0]->m_modal)
        return;
    MAP_WINDOW_BASE *target = widgets[index];
    if (!target->unk_054)
        return;
    for (int i = 0; i < count; ++i)
    {
        if (widgets[i] == target)
        {
            for (int j = i - 1; j >= 0; --j)
                widgets[j + 1] = widgets[j];
            widgets[0] = target;
            return;
        }
    }
    active = 0;
    pressed = 0;
}

int MAP_UI_MANAGER::UiDispatch(int event, int wParam, int lParam)
{
    if (count <= 0)
        return 1;
    if (event == WM_LBUTTONDOWN)
        pressed = -1;
    POINT pt;
    MapGetCursor(&pt);
    int index = 0;
    MAP_WINDOW_BASE **p = widgets;
    for (;;)
    {
        if (index >= count)
        {
            index = -1;
            break;
        }
        MAP_WINDOW_BASE *w = *p;
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, w->m_offsetX, w->m_offsetY);
        if (PtInRect(&rc, pt) || (*p)->m_modal)
            break;
        ++index;
        ++p;
    }
    if (active >= 0)
        index = active;
    if (active < 0 && pressed >= 0 && event != WM_MOUSEMOVE)
        index = pressed;
    if (widgets[0]->m_modal && index != 0)
        return 1;
    if (index >= 0)
        widgets[index]->ProcessMessage(event, wParam, lParam);
    switch (event)
    {
        case WM_LBUTTONUP:
        {
            pressed = active;
            active = -1;
            return 1;
        }
        case WM_LBUTTONDOWN:
        {
            MapGetCursor(&pt);
            index = 0;
            for (;;)
            {
                if (index >= count)
                {
                    index = -1;
                    break;
                }
                MAP_WINDOW_BASE *w = widgets[index];
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, w->m_offsetX, w->m_offsetY);
                if (PtInRect(&rc, pt) || widgets[index]->m_modal)
                    break;
                ++index;
            }
            UiBringToFront(index);
            MapGetCursor(&pt);
            index = 0;
            for (;;)
            {
                if (index >= count)
                {
                    index = -1;
                    break;
                }
                MAP_WINDOW_BASE *w = widgets[index];
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, w->m_offsetX, w->m_offsetY);
                if (PtInRect(&rc, pt) || widgets[index]->m_modal)
                    break;
                ++index;
            }
            active = index;
            break;
        }
    }
    return 1;
}
