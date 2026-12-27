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
    RECT src;
    RECT dst;
    int surface = g_bgSurface;
    int dy = g_bgOffsetY;
    int dx = g_bgOffsetX;
    if (surface >= 0)
    {
        g_blitApi2d->GetSpriteRect(surface, &src);
        dst = src;
        OffsetRect(&dst, dx, dy);
        MapClipScreenRects(&src, &dst);
        g_blitApi2d->DrawSpriteBlend(0, g_currentSurface, surface, &dst, &src, 0);
    }
}

char *__fastcall MapFindToken(const char *text, const char *token)
{
    int found;
    const char *savedText, *tokenBase;
    if (text == 0 || token == 0)
        return 0;
    tokenBase = token;
    if (strlen(text) == 0)
        return 0;
    int textLength = strlen(text);
    int tokenLength = strlen(token);
    for (int i = 0; i < textLength; i++)
    {
        found = 0;
        savedText = text;
        if (*text == *token)
        {
            found = 1;
            for (int j = 0; j < tokenLength; j++)
                if (*text++ != *token++)
                {
                    found = 0;
                    break;
                }
            if (!found)
            {
                token = tokenBase;
                text = savedText;
            }
        }
        if (found)
            break;
        text++;
    }
    if (found)
    {
        while (*text == ' ')
            text++;
        return (char *)text;
    }
    return 0;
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
    MapSplitToken(name, base, g_imageNameDelimiter);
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
    int screenWidth = (int)(g_screenBaseWidth * g_scaleX + g_screenRoundBias);
    int screenHeight = (int)(g_screenBaseHeight * g_scaleY + g_screenRoundBias);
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
        RECT dst = *rect;
        int left = dst.left;
        int top = dst.top;
        dst.right -= left;
        dst.left = 0;
        dst.top = 0;
        dst.bottom -= top;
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
UI_MANAGER::UI_MANAGER()
{
    m_count = 0;
    m_active = -1;
    m_pressed = -1;
    m_redrawAll = 0;
}

UI_MANAGER::~UI_MANAGER()
{
}

void UI_MANAGER::Add(void *windowPtr)
{
    MAP_WINDOW_BASE *widget = (MAP_WINDOW_BASE *)windowPtr;
    if (!widget)
        return;
    int i;
    for (i = 0; i < m_count; ++i)
    {
        if (m_widgets[i] == widget)
        {
            for (int j = i - 1; j >= 0; --j)
                m_widgets[j + 1] = m_widgets[j];
            m_widgets[0] = widget;
            m_active = 0;
            m_pressed = 0;
            return;
        }
    }
    for (int j = m_count - 1; j >= 0; --j)
        m_widgets[j + 1] = m_widgets[j];
    int old = m_count;
    m_widgets[0] = widget;
    m_count = old + 1;
    widget->Start();
    m_active = 0;
    m_pressed = 0;
}

int UI_MANAGER::Remove(void *windowPtr)
{
    MAP_WINDOW_BASE *widget = (MAP_WINDOW_BASE *)windowPtr;
    if (widget && widget->Stop())
    {
        for (int i = 0; i < m_count; ++i)
        {
            if (m_widgets[i] == widget)
            {
                m_active = 0;
                m_pressed = 0;
                for (int j = i; j < m_count; ++j)
                    m_widgets[j] = m_widgets[j + 1];
                m_count = m_count - 1;
                break;
            }
        }
    }
    int result = m_count;
    if (result > 0)
    {
        int i = 0;
        do
        {
            ((MAP_WINDOW_BASE *)m_widgets[i])->m_refresh = 1;
            ++i;
        } while (--result);
    }
    return result;
}

int UI_MANAGER::Update()
{
    if (m_count <= 0)
        return 1;
    POINT pt;
    MapGetCursor(&pt);
    for (int i = 0; i < m_count; ++i)
    {
        RECT rc = ((MAP_WINDOW_BASE *)m_widgets[i])->m_screenRect;
        OffsetRect(&rc, ((MAP_WINDOW_BASE *)m_widgets[i])->m_offsetX, ((MAP_WINDOW_BASE *)m_widgets[i])->m_offsetY);
        if (PtInRect(&rc, pt))
        {
            if (i >= 0)
                ((MAP_WINDOW_BASE *)m_widgets[i])->ProcessMessage(0xF, 0, 0);
            break;
        }
    }
    for (int j = m_count - 1; j >= 0; --j)
    {
        if (m_redrawAll)
            ((MAP_WINDOW_BASE *)m_widgets[j])->m_redraw = 1;
        ((MAP_WINDOW_BASE *)m_widgets[j])->Realize();
    }
    m_redrawAll = 0;
    return 1;
}

int UI_MANAGER::MouseMove(int delta)
{
    if (m_count <= 0)
        return 1;
    POINT pt;
    MapGetCursor(&pt);
    int target = 0;
    for (;;)
    {
        if (target >= m_count)
        {
            target = -1;
            break;
        }
        RECT rc = ((MAP_WINDOW_BASE *)m_widgets[target])->m_screenRect;
        OffsetRect(&rc, ((MAP_WINDOW_BASE *)m_widgets[target])->m_offsetX,
                   ((MAP_WINDOW_BASE *)m_widgets[target])->m_offsetY);
        if (PtInRect(&rc, pt) || ((MAP_WINDOW_BASE *)m_widgets[target])->m_modal)
            break;
        ++target;
    }
    if (m_active >= 0)
        target = m_active;
    if (m_active < 0 && m_pressed >= 0)
        target = m_pressed;
    if (target >= 0)
        ((MAP_WINDOW_BASE *)m_widgets[target])->Execute(delta);
    return 1;
}

int UI_MANAGER::Notify(void *message)
{
    int widgetCount = m_count;
    for (int i = widgetCount - 1; i >= 0; --i)
        ((MAP_WINDOW_BASE *)m_widgets[i])->ProcessMessage((LPBYTE)message);
    return 1;
}

void UI_MANAGER::BringToFront(int index)
{
    if (index < 0)
        return;
    if (index >= m_count)
        return;
    if (((MAP_WINDOW_BASE *)m_widgets[0])->m_modal)
        return;
    MAP_WINDOW_BASE *target = (MAP_WINDOW_BASE *)m_widgets[index];
    if (!target->unk_054)
        return;
    for (int i = 0; i < m_count; ++i)
    {
        if (m_widgets[i] == target)
        {
            for (int j = i - 1; j >= 0; --j)
                m_widgets[j + 1] = m_widgets[j];
            m_widgets[0] = target;
            return;
        }
    }
    m_active = 0;
    m_pressed = 0;
}

int UI_MANAGER::Dispatch(int event, int wParam, int lParam)
{
    if (m_count <= 0)
        return 1;
    if (event == WM_LBUTTONDOWN)
        m_pressed = -1;
    POINT pt;
    MapGetCursor(&pt);
    int index = 0;
    int hit;
    if (m_count > 0)
    {
        for (;;)
        {
            if (index >= m_count)
            {
                index = -1;
                break;
            }
            MAP_WINDOW_BASE *w = (MAP_WINDOW_BASE *)m_widgets[index];
            RECT rc = w->m_screenRect;
            OffsetRect(&rc, w->m_offsetX, w->m_offsetY);
            if (PtInRect(&rc, pt) || ((MAP_WINDOW_BASE *)m_widgets[index])->m_modal)
                break;
            ++index;
        }
        hit = index;
    }
    else
    {
        hit = -1;
    }
    if (m_active >= 0)
        hit = m_active;
    if (m_active < 0 && m_pressed >= 0 && event != WM_MOUSEMOVE)
        hit = m_pressed;
    if (((MAP_WINDOW_BASE *)m_widgets[0])->m_modal && hit != 0)
        return 1;
    if (hit >= 0)
    {
        ((MAP_WINDOW_BASE *)m_widgets[hit])->ProcessMessage(event, wParam, lParam);
    }
    switch (event)
    {
        case WM_LBUTTONDOWN:
        {
            MapGetCursor(&pt);
            index = 0;
            for (;;)
            {
                if (index >= m_count)
                {
                    index = -1;
                    break;
                }
                MAP_WINDOW_BASE *w = (MAP_WINDOW_BASE *)m_widgets[index];
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, w->m_offsetX, w->m_offsetY);
                if (PtInRect(&rc, pt) || ((MAP_WINDOW_BASE *)m_widgets[index])->m_modal)
                    break;
                ++index;
            }
            BringToFront(index);
            MapGetCursor(&pt);
            index = 0;
            for (;;)
            {
                if (index >= m_count)
                {
                    index = -1;
                    break;
                }
                MAP_WINDOW_BASE *w = (MAP_WINDOW_BASE *)m_widgets[index];
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, w->m_offsetX, w->m_offsetY);
                if (PtInRect(&rc, pt) || ((MAP_WINDOW_BASE *)m_widgets[index])->m_modal)
                    break;
                ++index;
            }
            m_active = index;
            break;
        }
        case WM_LBUTTONUP:
        {
            m_pressed = m_active;
            m_active = -1;
            break;
        }
    }
    return 1;
}
