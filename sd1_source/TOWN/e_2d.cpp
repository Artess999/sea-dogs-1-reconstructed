#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TOWN.h"

// ---------------------------------------------------------------------------
// TWN_2D manager (0x838 bytes).
// ---------------------------------------------------------------------------
TWN_2D::TWN_2D(VAPI *api, void *cookie)
{
    g_twn2dApi = (dword)api;
    m_api = api;
    g_twn2dApi2d = (dword)m_api->GetService(m_api->GetLayerId(), 1);
    g_twn2dSound = (dword)m_api->GetService(m_api->GetLayerId(), 3);
    g_twn2dDispatch = (dword)m_api->GetCoreInterface((dword)-1);
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
    m_modal = 0;
    m_closeFlag = 0;
    m_viewportX = 0;
    m_viewportY = 0;
    m_cookie = cookie;
}

void TWN_2D::SetViewport(int x, int y)
{
    m_viewportX = x;
    m_viewportY = y;
}

TWN_BUTTON *TWN_2D::CreateButton(int id, RECT *rc, int state, int flags, int callback, int userData)
{
    TWN_BUTTON *w = new TWN_BUTTON(m_owner);
    if (!w)
        return 0;
    if (!w->Setup(id, rc, state, flags, callback, userData))
    {
        static_cast<TWN_CONTROL *>(w)->~TWN_CONTROL();
        operator delete(w);
        return 0;
    }
    int index = m_widgetCount;
    m_widgets[index] = w;
    TWN_CONTROL *slot = m_widgets[index];
    m_widgetCount = index + 1;
    slot->m_type = 0;
    return w;
}

TWN_TEXTPANEL *TWN_2D::CreateTextPanel(int tag, RECT *rc, TWN_FONT *font, const char *fontName, int fontSize,
                                       int surface, int callback, int user)
{
    TWN_TEXTPANEL *w = new TWN_TEXTPANEL;
    if (!w)
        return 0;
    w->m_font = font;
    if (!w->Setup(tag, rc, fontName, fontSize, surface, callback, user))
    {
        static_cast<TWN_CONTROL *>(w)->~TWN_CONTROL();
        operator delete(w);
        return 0;
    }
    int index = m_widgetCount;
    m_widgets[index] = w;
    TWN_CONTROL *slot = m_widgets[index];
    m_widgetCount = index + 1;
    slot->m_type = 2;
    return w;
}

TWN_EDITBOX *TWN_2D::CreateEditBox(int id, RECT *rc, int pageSize, int callback, int userData)
{
    TWN_EDITBOX *w = new TWN_EDITBOX;
    if (!w)
        return 0;
    w->m_flags |= 0x10;
    if (!w->Setup(id, rc, pageSize, callback, userData))
    {
        w->Reset();
        operator delete(w);
        return 0;
    }
    int index = m_widgetCount;
    m_widgets[index] = w;
    TWN_CONTROL *slot = m_widgets[index];
    m_widgetCount = index + 1;
    slot->m_type = 1;
    return w;
}

void TWN_2D::AttachEditBoxButtons(TWN_EDITBOX *edit, RECT *rc1, RECT *rc2, int state, int extraFlags)
{
    if (!edit)
        return;

    int count = m_widgetCount;
    int i;
    for (i = 0; i < count; ++i)
    {
        if (m_widgets[i] == edit)
            break;
    }
    if (i == count)
        return;

    int flags = extraFlags | 0x10;

    TWN_BUTTON *up = new TWN_BUTTON(m_owner);
    if (up)
    {
        if (!up->Setup(0, rc1, state, flags, (int)TWN_NoopCallback, (int)edit))
        {
            static_cast<TWN_CONTROL *>(up)->~TWN_CONTROL();
            operator delete(up);
            up = 0;
        }
        else
        {
            m_widgets[m_widgetCount] = up;
            TWN_CONTROL *slot = m_widgets[m_widgetCount];
            ++m_widgetCount;
            slot->m_type = 0;
        }
    }
    edit->m_scrollUp = up;
    up->SetSize(60);

    TWN_BUTTON *down = new TWN_BUTTON(m_owner);
    if (down)
    {
        if (!down->Setup(1, rc2, state, flags, (int)TWN_NoopCallback, (int)edit))
        {
            static_cast<TWN_CONTROL *>(down)->~TWN_CONTROL();
            operator delete(down);
            down = 0;
        }
        else
        {
            m_widgets[m_widgetCount] = down;
            TWN_CONTROL *slot = m_widgets[m_widgetCount];
            ++m_widgetCount;
            slot->m_type = 0;
        }
    }
    edit->m_scrollDown = down;
    down->SetSize(60);
}

int TWN_2D::Reset()
{
    int result = m_modal;
    if (result)
    {
        m_closeFlag = 1;
        return result;
    }
    if (m_callback)
        m_callback(this, 0);
    int count = m_widgetCount;
    for (int i = 0; i < count; ++i)
    {
        m_widgets[i]->m_result = 0;
        m_widgets[i]->Update();
        count = m_widgetCount;
    }
    m_closeFlag = 0;
    return count;
}

int TWN_2D::SetModal(int mode)
{
    POINT pt;
    pt.x = 3000;
    pt.y = 3000;
    if (mode == 0 && m_modal == 1)
    {
        m_modal = 0;
        if (m_callback)
            m_callback(this, 0);
        if (m_modal)
        {
            m_closeFlag = 1;
        }
        else
        {
            if (m_callback)
                m_callback(this, 0);
            int count = m_widgetCount;
            for (int i = 0; i < count; ++i)
            {
                m_widgets[i]->m_result = 0;
                m_widgets[i]->Update();
                count = m_widgetCount;
            }
            m_closeFlag = 0;
        }
    }
    m_modal = mode;
    return ProcessEvent(&pt, 512, 3000, 3000);
}

int TWN_2D::ProcessEvent(POINT *pt, int event, int wParam, int lParam)
{
    if (m_widgetCount <= 0)
        return 1;
    if (m_modal)
        return 1;

    POINT p;
    p.x = pt->x - m_viewportX;
    p.y = pt->y - m_viewportY;

    if (m_closeFlag)
    {
        if (m_callback)
            m_callback(this, 0);
        for (int i = 0; i < m_widgetCount; ++i)
        {
            m_widgets[i]->m_result = 0;
            m_widgets[i]->Update();
        }
        m_closeFlag = 0;
    }

    if (event > 0x200)
    {
        if (event == 0x201)
        {
            m_mouseDown = 1;
            for (int i = 0; i < m_widgetCount; ++i)
            {
                if (m_widgets[i]->Process(&p, 513, wParam, lParam))
                {
                    if (m_active >= 0 && m_active != i)
                        m_widgets[m_active]->OnEvent();
                    m_active = i;
                    if (m_widgets[i]->m_type != 2)
                        break;
                }
            }
        }
        else if (event == 0x202)
        {
            m_mouseDown = 0;
            if (m_active >= 0)
            {
                m_widgets[m_active]->Process(&p, 514, wParam, lParam);
                if (m_widgets[m_active]->m_type != 2)
                    m_active = -1;
            }
            else
            {
                for (int i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->Process(&p, 514, wParam, lParam);
            }
        }
        else if (event == 0x204)
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->Process(&p, 516, wParam, lParam);
        }
        else if (m_active >= 0)
        {
            m_widgets[m_active]->Process(&p, event, wParam, lParam);
        }
    }
    else if (event == 512)
    {
        if (m_moveX != p.x || m_moveY != p.y)
        {
            if (m_active < 0 || m_widgets[m_active]->m_type == 2)
            {
                for (int i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->Process(&p, 512, wParam, lParam);
            }
            else
            {
                m_widgets[m_active]->Process(&p, 512, wParam, lParam);
            }
            m_moveX = p.x;
            m_moveY = p.y;
        }
    }
    else if (event > 0x102)
    {
        if (event == 0x113)
        {
            if (m_active >= 0 && (m_widgets[m_active]->m_flags & 0x10))
                m_widgets[m_active]->Process(&p, 0x113, wParam, lParam);
        }
        else if (m_active >= 0)
        {
            m_widgets[m_active]->Process(&p, event, wParam, lParam);
        }
    }
    else if (event == 0x102)
    {
        if (m_active >= 0)
            m_widgets[m_active]->Process(&p, 0x102, wParam, lParam);
    }
    else if (event == 0x0F)
    {
        for (int i = 0; i < m_widgetCount; ++i)
            m_widgets[i]->Process(&p, 15, wParam, lParam);
    }
    else if (event == 0x100)
    {
        if (m_active >= 0)
            m_widgets[m_active]->Process(&p, 0x100, wParam, lParam);
        if (wParam == 9)
        {
            int count = m_widgetCount;
            if (count >= 0)
            {
                for (int step = 0; step <= count; ++step)
                {
                    int next = m_active + step + 1;
                    if (next >= count)
                        next -= count;
                    TWN_CONTROL *w = m_widgets[next];
                    if (w->m_type == 2 && w->m_inputActive != 0)
                    {
                        if (m_active >= 0)
                            m_widgets[m_active]->OnEvent();
                        m_active = next;
                        break;
                    }
                }
            }
        }
    }
    else if (m_active >= 0)
    {
        m_widgets[m_active]->Process(&p, event, wParam, lParam);
    }

    m_drawX = p.x;
    m_drawY = p.y;
    return 1;
}

// ---------------------------------------------------------------------------
// 2D / file helpers.
// ---------------------------------------------------------------------------
int __fastcall TWN_RegisterApi2D(API2D *api2d)
{
    g_renderer = api2d;
    for (int i = 0; i < 0x400; ++i)
        g_trackedSurfaces[i] = (dword)-1234;
    return -1234;
}

void __fastcall TWN_SetCurrentSurface(dword surface)
{
    g_currentSurface = surface;
}

void __stdcall TWN_SetScale(float sx, float sy)
{
    g_scaleX = sx;
    g_scaleY = sy;
}

int __fastcall TWN_FileExists(const char *name)
{
    FILE *f = fopen(name, g_strReadMode2);
    if (f)
    {
        fclose(f);
        return 1;
    }
    return 0;
}

int TWN_BlitBackground()
{
    RECT src;
    RECT dst;
    if ((int)g_draggedSurface >= 0)
    {
        int dx = (int)g_dragOffsetX;
        int yoff = (int)g_dragOffsetY;
        g_renderer->GetSpriteRect(g_draggedSurface, &src);
        dst = src;
        OffsetRect(&dst, dx, yoff);
        TWN_ClipScreenRects(&src, &dst);
        return (int)g_renderer->DrawSpriteBlend(0, g_currentSurface, g_draggedSurface, &dst, &src, 0);
    }
    return (int)g_draggedSurface;
}

void __fastcall TWN_ScaleRect(RECT *rc)
{
    rc->left = (int)(rc->left * g_scaleX);
    rc->right = (int)(rc->right * g_scaleX);
    rc->top = (int)(rc->top * g_scaleY);
    rc->bottom = (int)(rc->bottom * g_scaleY);
}

int __fastcall TWN_LoadImageVariant(const char *name, const char *suffix, const char *prefix)
{
    char base[256];
    char buffer[256];
    if (name)
    {
        const char *src = name;
        char *dst = base;
        unsigned int length = (unsigned int)strlen(name) + 1;
        int remaining = (int)length - 2;
        char delim = g_assetDelimiter;
        if (length != 1)
        {
            do
            {
                char c = *src;
                if (c == delim)
                    break;
                *dst++ = c;
                ++src;
            } while (remaining--);
        }
        *dst = 0;
    }
    else
    {
        base[0] = 0;
    }
    sprintf(buffer, g_strFormatStr2, base, suffix);
    return TWN_LoadImage(buffer, prefix);
}

void TWN_ReleaseSurfaces()
{
    for (int i = 0; i < (int)g_trackedSurfaceCount; ++i)
    {
        if ((int)g_trackedSurfaces[i] >= 0)
            g_renderer->ReleaseSprite(g_trackedSurfaces[i]);
    }
    if ((int)g_draggedSurface >= 0)
        g_renderer->ReleaseSprite(g_draggedSurface);
    g_trackedSurfaceCount = 0;
}

int __fastcall TWN_CreateSurface(RECT *rc)
{
    int result = (int)g_renderer->CreateSprite(rc);
    if (result >= 0)
    {
        dword index = g_trackedSurfaceCount;
        g_trackedSurfaces[index] = (dword)result;
        g_trackedSurfaceCount = index + 1;
    }
    return result;
}

int __fastcall TWN_CreateImage(const char *name, const char *prefix)
{
    char path[256];
    memcpy(path, &g_pathPrefixWordA, 2);
    memset(path + 2, 0, 0xFD);
    strcat(path, prefix);
    strcat(path, name);
    if (!strlen(path))
        return -1;
    return (int)g_renderer->LoadSprite(path);
}

int __fastcall TWN_LoadImage(const char *name, const char *prefix)
{
    char path[256];
    memcpy(path, &g_pathPrefixWordB, 2);
    memset(path + 2, 0, 0xFD);
    strcat(path, prefix);
    strcat(path, name);
    if (!strlen(path))
        return -1;

    for (int i = 0; i < (int)g_trackedSurfaceCount; ++i)
    {
        if (TWN_FindToken(g_surfacePathCache[i], path))
            return (int)g_trackedSurfaces[i];
    }

    int result = (int)g_renderer->LoadSprite(path);
    if (result < 0)
        return -1234;
    dword index = g_trackedSurfaceCount;
    g_trackedSurfaces[index] = (dword)result;
    strcpy(g_surfacePathCache[index], path);
    g_trackedSurfaceCount = index + 1;
    return result;
}

void __fastcall TWN_ReadFile(const char *name, void *buf, size_t size)
{
    memset(buf, 0, size);
    FILE *f = fopen(name, g_strReadBinaryMode);
    if (f)
    {
        fread(buf, size, 1, f);
        fclose(f);
    }
}

const char *__fastcall TWN_SplitToken(const char *s, char *out, const char *delim)
{
    if (!s || !out || !delim)
        return 0;
    char *dst = out;
    int remaining = (int)strlen(s) - 1;
    if (remaining >= 0)
    {
        char d = *delim;
        do
        {
            if (*s == d)
                break;
            *dst++ = *s++;
        } while (remaining-- != 0);
    }
    *dst = 0;
    const char *result = s + 1;
    if (remaining <= 0)
        return s;
    return result;
}

void __fastcall TWN_ClipScreenRects(RECT *src, RECT *dst)
{
    int screenWidth = (int)(g_scaleX * 800.0f + 0.3f);
    int screenHeight = (int)(g_scaleY * 600.0f + 0.3f);

    int top = dst->top;
    int left = dst->left;
    int width = dst->right - left;
    int height = dst->bottom - top;

    int srcRight = src->right;
    double scaleX = (double)width / (srcRight - src->left);
    int srcLeft = src->left;
    int srcBottom = src->bottom;
    int origLeft = dst->left;
    int srcTop = src->top;
    float scaleY = (float)((double)height / (srcBottom - srcTop));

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

void __fastcall TWN_ClipRects(RECT *src, RECT *dst, RECT *bounds)
{
    int boundsRight = bounds->right;
    int boundsBottom = bounds->bottom;
    int boundsLeft = bounds->left;
    int dstLeft = dst->left;
    int dstTop = dst->top;
    int dstWidth = dst->right - dst->left;
    int dstHeight = dst->bottom - dst->top;
    int boundsTop = bounds->top;
    int srcRight = src->right;
    int srcLeft = src->left;
    int srcBottom = src->bottom;
    int originalDstLeft = dst->left;
    int srcTop = src->top;
    float sourceScaleX = (float)((double)dstWidth / (srcRight - src->left));
    double sourceScaleY = (double)dstHeight / (srcBottom - srcTop);
    if (sourceScaleX != 0.0f)
        sourceScaleX = (float)(1.0 / (double)sourceScaleX);
    if (sourceScaleY != 0.0)
        sourceScaleY = 1.0 / sourceScaleY;
    if (dstLeft < boundsLeft)
    {
        dst->left = boundsLeft;
        src->left = (LONG)((double)srcLeft - (double)(dstLeft - boundsLeft) * sourceScaleX);
        dstLeft = originalDstLeft;
    }
    if (dstTop < boundsTop)
    {
        dst->top = boundsTop;
        dstLeft = originalDstLeft;
        src->top = (LONG)((double)srcTop - (double)(dstTop - boundsTop) * sourceScaleY);
    }
    if (dstWidth + dstLeft > boundsRight)
    {
        dst->right = boundsRight;
        src->right = (LONG)((double)srcRight - (double)(dstLeft + dstWidth - boundsRight) * sourceScaleX);
    }
    if (dstTop + dstHeight > boundsBottom)
    {
        dst->bottom = boundsBottom;
        src->bottom = (LONG)((double)srcBottom - (double)(dstTop + dstHeight - boundsBottom) * sourceScaleY);
    }
}

void __fastcall TWN_Blit(int surface, int x, int y, int flag)
{
    if (surface >= 0)
    {
        RECT src;
        RECT dst;
        g_renderer->GetSpriteRect(surface, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        TWN_ClipScreenRects(&src, &dst);
        g_renderer->DrawSpriteBlend(0, g_currentSurface, surface, &dst, &src, flag);
    }
}

void __fastcall TWN_BlitImage(int surface, int image, int x, int y, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        g_renderer->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        TWN_ClipScreenRects(&src, &dst);
        g_renderer->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
}

void __fastcall TWN_BlitRect(int surface, int image, RECT *rect, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        g_renderer->GetSpriteRect(image, &src);
        TWN_ClipScreenRects(&src, rect);
        g_renderer->DrawSpriteBlend(0, surface, image, rect, &src, flag);
    }
}

void __fastcall TWN_BlitRectOffset(int surface, int image, RECT *rect, int dx, int dy, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        g_renderer->GetSpriteRect(image, &src);
        OffsetRect(rect, dx, dy);
        TWN_ClipScreenRects(&src, rect);
        g_renderer->DrawSpriteBlend(0, surface, image, rect, &src, flag);
    }
}

void __fastcall TWN_BlitImageRect(int surface, int image, RECT *rect, int dx, int dy, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        src.left = 0;
        src.top = 0;
        src.right = rect->right - rect->left;
        src.bottom = rect->bottom - rect->top;
        OffsetRect(&src, dx, dy);
        TWN_ClipScreenRects(rect, &src);
        g_renderer->DrawSpriteBlend(0, surface, image, &src, rect, flag);
    }
}

void __fastcall TWN_BlitScaled(int surface, int image, RECT *rect, int, int, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src = *rect;
        RECT dst = *rect;
        RECT bounds;
        g_renderer->GetSpriteRect(surface, &bounds);
        TWN_ClipRects(&src, &dst, &bounds);
        g_renderer->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
}

void __fastcall TWN_BlitRects(int surface, int image, RECT *dst, RECT *src, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        TWN_ClipScreenRects(src, dst);
        g_renderer->DrawSpriteBlend(0, surface, image, dst, src, flag);
    }
}

// ---------------------------------------------------------------------------
// UI manager (global g_uiManager) helpers over RansackWindow objects.
// ---------------------------------------------------------------------------
TWN_UI_MANAGER::TWN_UI_MANAGER()
{
    redrawAll = 0;
    count = 0;
    active = -1;
    pressed = -1;
}

TWN_UI_MANAGER::~TWN_UI_MANAGER()
{
}

void TWN_UI_MANAGER::UiAdd(void *widget)
{
    if (!widget)
        return;
    int i;
    for (i = 0; i < this->count; ++i)
    {
        if (this->widgets[i] == widget)
            break;
    }
    if (i == this->count)
    {
        for (int j = this->count - 1; j >= 0; --j)
            this->widgets[j + 1] = this->widgets[j];
        int old = this->count;
        this->widgets[0] = widget;
        this->count = old + 1;
        static_cast<TWN_WINDOW_BASE *>(widget)->Show();
        this->active = 0;
        this->pressed = 0;
    }
    else
    {
        for (int j = i - 1; j >= 0; --j)
            this->widgets[j + 1] = this->widgets[j];
        this->widgets[0] = widget;
        this->active = 0;
        this->pressed = 0;
    }
}

int TWN_UI_MANAGER::UiRemove(void *widget)
{
    if (widget)
    {
        TWN_WINDOW_BASE *w = static_cast<TWN_WINDOW_BASE *>(widget);
        if (w->Activate())
        {
            for (int i = 0; i < this->count; ++i)
            {
                if (this->widgets[i] == widget)
                {
                    this->active = 0;
                    this->pressed = 0;
                    for (int j = i; j < this->count - 1; ++j)
                        this->widgets[j] = this->widgets[j + 1];
                    this->count = this->count - 1;
                    break;
                }
            }
        }
    }
    int result = this->count;
    if (result > 0)
    {
        for (int i = 0; i < result; ++i)
            static_cast<TWN_WINDOW_BASE *>(this->widgets[i])->m_refresh = 1;
        return 0;
    }
    return result;
}

int TWN_UI_MANAGER::UiUpdate()
{
    if (this->count <= 0)
        return 1;
    POINT pt;
    TWN_GetCursor(&pt);
    int target = -1;
    for (int i = 0; i < this->count; ++i)
    {
        TWN_WINDOW_BASE *w = static_cast<TWN_WINDOW_BASE *>(this->widgets[i]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt))
        {
            target = i;
            break;
        }
    }
    if (target >= 0)
        static_cast<TWN_WINDOW_BASE *>(this->widgets[target])->Input(15, 0, 0);
    for (int j = this->count - 1; j >= 0; --j)
    {
        if (this->redrawAll)
            static_cast<TWN_WINDOW_BASE *>(this->widgets[j])->m_redraw = 1;
        static_cast<TWN_WINDOW_BASE *>(this->widgets[j])->Update();
    }
    this->redrawAll = 0;
    return 1;
}

int TWN_UI_MANAGER::UiMouseMove(int delta)
{
    if (this->count <= 0)
        return 1;
    POINT pt;
    TWN_GetCursor(&pt);
    int target;
    for (target = 0; target < this->count; ++target)
    {
        TWN_WINDOW_BASE *w = static_cast<TWN_WINDOW_BASE *>(this->widgets[target]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt) || static_cast<TWN_WINDOW_BASE *>(this->widgets[target])->m_modal)
            break;
    }
    if (target >= this->count)
        target = -1;
    if (this->active >= 0)
        target = this->active;
    else if (this->pressed >= 0)
        target = this->pressed;
    if (target >= 0)
    {
        static_cast<TWN_WINDOW_BASE *>(this->widgets[target])->MouseMove(delta);
    }
    return 1;
}

int TWN_UI_MANAGER::UiNotify(int message)
{
    int count = this->count;
    for (int i = count - 1; i >= 0; --i)
    {
        TWN_WINDOW_BASE *w = static_cast<TWN_WINDOW_BASE *>(this->widgets[i]);
        w->OnNotify((void *)message);
    }
    return 1;
}

void TWN_UI_MANAGER::UiBringToFront(int index)
{
    if (index < 0)
        return;
    if (index >= this->count)
        return;
    if (static_cast<TWN_WINDOW_BASE *>(this->widgets[0])->m_modal)
        return;
    void *target = this->widgets[index];
    if (!static_cast<TWN_WINDOW_BASE *>(target)->m_canBringToFront)
        return;
    int i;
    for (i = 0; i < this->count; ++i)
    {
        if (this->widgets[i] == target)
            break;
    }
    if (i >= this->count)
    {
        this->active = 0;
        this->pressed = 0;
        return;
    }
    for (int j = i - 1; j >= 0; --j)
        this->widgets[j + 1] = this->widgets[j];
    this->widgets[0] = target;
}

int TWN_UI_MANAGER::UiDispatch(int event, int wParam, int lParam)
{
    if (this->count <= 0)
        return 1;
    if (event == 0x201)
        this->pressed = -1;
    POINT pt;
    TWN_GetCursor(&pt);
    int hit;
    for (hit = 0; hit < this->count; ++hit)
    {
        TWN_WINDOW_BASE *w = static_cast<TWN_WINDOW_BASE *>(this->widgets[hit]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt) || static_cast<TWN_WINDOW_BASE *>(this->widgets[hit])->m_modal)
            break;
    }
    if (hit >= this->count)
        hit = -1;
    if (this->active >= 0)
        hit = this->active;
    else if (this->pressed >= 0 && event != 512)
        hit = this->pressed;

    if (static_cast<TWN_WINDOW_BASE *>(this->widgets[0])->m_modal && hit != 0)
        return 1;
    if (hit >= 0)
    {
        static_cast<TWN_WINDOW_BASE *>(this->widgets[hit])->Input(event, wParam, lParam);
    }

    if (event == 0x201)
    {
        TWN_GetCursor(&pt);
        int index;
        for (index = 0; index < this->count; ++index)
        {
            TWN_WINDOW_BASE *w = static_cast<TWN_WINDOW_BASE *>(this->widgets[index]);
            RECT rc = w->m_screenRect;
            OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
            if (PtInRect(&rc, pt) || static_cast<TWN_WINDOW_BASE *>(this->widgets[index])->m_modal)
                break;
        }
        if (index >= this->count)
            index = -1;
        this->UiBringToFront(index);
        TWN_GetCursor(&pt);
        for (index = 0; index < this->count; ++index)
        {
            TWN_WINDOW_BASE *w = static_cast<TWN_WINDOW_BASE *>(this->widgets[index]);
            RECT rc = w->m_screenRect;
            OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
            if (PtInRect(&rc, pt) || static_cast<TWN_WINDOW_BASE *>(this->widgets[index])->m_modal)
                break;
        }
        if (index >= this->count)
            index = -1;
        this->active = index;
    }
    else if (event == 0x202)
    {
        int active = this->active;
        this->active = -1;
        this->pressed = active;
    }
    return 1;
}
