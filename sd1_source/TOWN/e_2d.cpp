#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TOWN.h"

// ---------------------------------------------------------------------------
// UI_2D manager (0x838 bytes).
// ---------------------------------------------------------------------------
UI_2D::UI_2D(VAPI *api, void *cookie)
{
    g_twn2dApi = (dword)api;
    m_api = api;
    g_twn2dApi2d = (dword)m_api->GetService(m_api->GetLayerId(), 1);
    g_twn2dSound = (dword)m_api->GetService(m_api->GetLayerId(), 3);
    g_twn2dDispatch = (dword)m_api->GetCoreInterface(0xFFFFFFFF);
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
    m_modal = 0;
    m_closeFlag = 0;
    m_viewportX = 0;
    m_viewportY = 0;
    m_callback = (UI_NOTIFY)cookie;
}

void UI_2D::SetViewport(int x, int y)
{
    m_viewportX = x;
    m_viewportY = y;
}

CButton *UI_2D::CreateButton(int id, RECT *rc, int state, int flags, UI_NOTIFY callback, dword userData)
{
    CButton *w = new CButton((API2D *)m_owner);
    if (!w)
        return 0;
    if (!w->Setup((dword)id, rc, (dword)state, (dword)flags, (UI_NOTIFY)callback, (dword)userData))
    {
        static_cast<CControl *>(w)->~CControl();
        operator delete(w);
        return 0;
    }
    m_widgets[m_widgetCount] = w;
    m_widgets[m_widgetCount]->m_type = 0;
    ++m_widgetCount;
    return w;
}

CEdit *UI_2D::CreateTextPanel(int tag, RECT *rc, FONT *font, const char *fontName, int fontSize, int surface,
                              UI_NOTIFY callback, dword user)
{
    CEdit *w = new CEdit;
    if (!w)
        return 0;
    w->m_font = font;
    if (!w->Setup((dword)tag, rc, fontName, fontSize, (dword)surface, (UI_NOTIFY)callback, (dword)user))
    {
        static_cast<CControl *>(w)->~CControl();
        operator delete(w);
        return 0;
    }
    m_widgets[m_widgetCount] = w;
    m_widgets[m_widgetCount++]->m_type = 2;
    return w;
}

CScrollBar *UI_2D::CreateEditBox(int id, RECT *rc, int pageSize, UI_NOTIFY callback, dword userData)
{
    CScrollBar *w = new CScrollBar;
    if (!w)
        return 0;
    w->m_flags |= 0x10;
    if (!w->Setup(id, rc, pageSize, (UI_NOTIFY)callback, (dword)userData))
    {
        w->Reset();
        operator delete(w);
        return 0;
    }
    m_widgets[m_widgetCount] = w;
    m_widgets[m_widgetCount++]->m_type = 1;
    return w;
}

void UI_2D::AttachEditBoxButtons(CScrollBar *edit, RECT *rc1, RECT *rc2, int state, int extraFlags)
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

    CButton *up = CreateButton(0, rc1, state, flags, (UI_NOTIFY)TWN_NoopCallback, (dword)edit);
    edit->m_scrollUp = up;
    up->SetWidth(60);

    CButton *down = CreateButton(1, rc2, state, flags, (UI_NOTIFY)TWN_NoopCallback, (dword)edit);
    edit->m_scrollDown = down;
    down->SetWidth(60);
}

int UI_2D::Reset()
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

int UI_2D::SetModal(int mode)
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

int UI_2D::ProcessEvent(POINT *pt, int event, int wParam, int lParam)
{
    if (m_widgetCount <= 0)
        return 1;
    if (m_modal)
        return 1;

    POINT p;
    p.x = pt->x;
    p.y = pt->y;
    p.x -= m_viewportX;
    p.y -= m_viewportY;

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

    switch ((unsigned int)event)
    {
        case WM_LBUTTONDOWN:
        {
            m_mouseDown = 1;
            for (int i = 0; i < m_widgetCount; ++i)
            {
                if (m_widgets[i]->ProcessMessage((int *)&p, WM_LBUTTONDOWN, wParam, lParam))
                {
                    if (m_active >= 0 && m_active != i)
                        m_widgets[m_active]->OnNotify();
                    m_active = i;
                    if (m_widgets[i]->m_type != 2)
                        break;
                }
            }
        }
        break;
        case WM_LBUTTONUP:
        {
            m_mouseDown = 0;
            if (m_active < 0)
            {
                for (int i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->ProcessMessage((int *)&p, WM_LBUTTONUP, wParam, lParam);
            }
            else
            {
                m_widgets[m_active]->ProcessMessage((int *)&p, WM_LBUTTONUP, wParam, lParam);
                if (m_widgets[m_active]->m_type != 2)
                    m_active = -1;
            }
        }
        break;
        case WM_RBUTTONDOWN:
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&p, WM_RBUTTONDOWN, wParam, lParam);
        }
        break;
        case WM_MOUSEMOVE:
        {
            if (m_moveX != p.x || m_moveY != p.y)
            {
                if (m_active < 0 || m_widgets[m_active]->m_type == 2)
                {
                    for (int i = 0; i < m_widgetCount; ++i)
                        m_widgets[i]->ProcessMessage((int *)&p, WM_MOUSEMOVE, wParam, lParam);
                }
                else
                {
                    m_widgets[m_active]->ProcessMessage((int *)&p, WM_MOUSEMOVE, wParam, lParam);
                }
                m_moveX = p.x;
                m_moveY = p.y;
            }
        }
        break;
        case WM_TIMER:
            if (m_active >= 0 && (m_widgets[m_active]->m_flags & 0x10))
                m_widgets[m_active]->ProcessMessage((int *)&p, WM_TIMER, wParam, lParam);
            break;
        case WM_CHAR:
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&p, WM_CHAR, wParam, lParam);
            break;
        case WM_PAINT:
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&p, WM_PAINT, wParam, lParam);
        }
        break;
        case WM_KEYDOWN:
        {
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&p, WM_KEYDOWN, wParam, lParam);
            if (wParam == 9)
            {
                int count = m_widgetCount;
                int step = 0;
                if (count >= 0)
                {
                    for (; step <= count && count >= 0; ++step)
                    {
                        int next = m_active + step + 1;
                        if (next >= count)
                            next -= count;
                        CControl *w = m_widgets[next];
                        if (w->m_type == 2 && w->m_inputActive != 0)
                        {
                            if (m_active >= 0)
                                m_widgets[m_active]->OnNotify();
                            m_active = next;
                            break;
                        }
                    }
                }
            }
        }
        break;
        default:
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&p, event, wParam, lParam);
            break;
    }

    m_drawPos = p;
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
    int surface = (int)g_draggedSurface;
    int dy = (int)g_dragOffsetY;
    int dx = (int)g_dragOffsetX;
    if (surface >= 0)
    {
        g_renderer->GetSpriteRect(surface, &src);
        dst = src;
        OffsetRect(&dst, dx, dy);
        TWN_ClipScreenRects(&src, &dst);
        return (int)g_renderer->DrawSpriteBlend(0, g_currentSurface, surface, &dst, &src, 0);
    }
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
    TWN_SplitToken(name, base, &g_assetDelimiter);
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
    g_trackedSurfaceCount++;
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
    int length = (int)strlen(s);
    while (length--)
    {
        char delimiter = *delim;
        if (*s == delimiter)
            break;
        *dst++ = *s++;
    }
    *dst = 0;
    return length > 0 ? s + 1 : s;
}

void __fastcall TWN_ClipScreenRects(RECT *src, RECT *dst)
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
    if (dstTop + height > screenHeight)
    {
        dst->bottom = screenHeight;
        src->bottom = (int)((float)src->bottom - (float)(dstTop + height - screenHeight) * scaleY);
    }
}

void __fastcall TWN_ClipRects(RECT *src, RECT *dst, RECT *bounds)
{
    int boundsRight = bounds->right;
    int boundsBottom = bounds->bottom;
    int boundsLeft = bounds->left;
    int boundsTop = bounds->top;
    int dstLeft = dst->left;
    int dstTop = dst->top;
    int dstWidth = dst->right - dst->left;
    int dstHeight = dst->bottom - dst->top;
    int srcRight = src->right;
    int srcLeft = src->left;
    float sourceScaleX = (float)dstWidth / (float)(srcRight - srcLeft);
    int srcBottom = src->bottom;
    int srcTop = src->top;
    float sourceScaleY = (float)dstHeight / (float)(srcBottom - srcTop);
    if (sourceScaleX != 0.0f)
        sourceScaleX = 1.0f / sourceScaleX;
    if (sourceScaleY != 0.0f)
        sourceScaleY = 1.0f / sourceScaleY;
    if (dstLeft < boundsLeft)
    {
        dst->left = boundsLeft;
        src->left = (long)(srcLeft - (dstLeft - boundsLeft) * sourceScaleX);
    }
    if (dstTop < boundsTop)
    {
        dst->top = boundsTop;
        src->top = (long)(srcTop - (dstTop - boundsTop) * sourceScaleY);
    }
    if (dstWidth + dstLeft > boundsRight)
    {
        dst->right = boundsRight;
        src->right = (long)(srcRight - (dstLeft + dstWidth - boundsRight) * sourceScaleX);
    }
    if (dstTop + dstHeight > boundsBottom)
    {
        dst->bottom = boundsBottom;
        src->bottom = (long)(srcBottom - (dstTop + dstHeight - boundsBottom) * sourceScaleY);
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
        RECT src = *rect;
        src.right -= src.left;
        src.left = 0;
        src.bottom -= src.top;
        src.top = 0;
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

void UI_MANAGER::Add(void *widget)
{
    TWN_WINDOW_BASE *window = static_cast<TWN_WINDOW_BASE *>(widget);
    if (!window)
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
    window->Show();
    m_active = 0;
    m_pressed = 0;
}

int UI_MANAGER::Remove(void *widget)
{
    TWN_WINDOW_BASE *window = static_cast<TWN_WINDOW_BASE *>(widget);
    if (window && window->Activate())
    {
        for (int i = 0; i < m_count; ++i)
        {
            if (m_widgets[i] == window)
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
        TWN_WINDOW_BASE **p = reinterpret_cast<TWN_WINDOW_BASE **>(m_widgets);
        do
        {
            (*p)->m_refresh = 1;
            ++p;
        } while (--result);
    }
    return result;
}

int UI_MANAGER::Update()
{
    if (this->m_count <= 0)
        return 1;
    POINT pt;
    TWN_GetCursor(&pt);
    int target = -1;
    for (int i = 0; i < this->m_count; ++i)
    {
        TWN_WINDOW_BASE *w = static_cast<TWN_WINDOW_BASE *>(this->m_widgets[i]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt))
        {
            target = i;
            break;
        }
    }
    if (target >= 0)
        static_cast<TWN_WINDOW_BASE *>(this->m_widgets[target])->Input(15, 0, 0);
    for (int j = this->m_count - 1; j >= 0; --j)
    {
        if (this->m_redrawAll)
            static_cast<TWN_WINDOW_BASE *>(this->m_widgets[j])->m_redraw = 1;
        static_cast<TWN_WINDOW_BASE *>(this->m_widgets[j])->Update();
    }
    this->m_redrawAll = 0;
    return 1;
}

int UI_MANAGER::MouseMove(int delta)
{
    if (this->m_count <= 0)
        return 1;
    POINT pt;
    TWN_GetCursor(&pt);
    int target = 0;
    for (;;)
    {
        if (target >= this->m_count)
        {
            target = -1;
            break;
        }
        TWN_WINDOW_BASE *w = static_cast<TWN_WINDOW_BASE *>(this->m_widgets[target]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt) || static_cast<TWN_WINDOW_BASE *>(this->m_widgets[target])->m_modal)
            break;
        ++target;
    }
    if (this->m_active >= 0)
        target = this->m_active;
    if (this->m_active < 0 && this->m_pressed >= 0)
        target = this->m_pressed;
    if (target >= 0)
    {
        static_cast<TWN_WINDOW_BASE *>(this->m_widgets[target])->MouseMove(delta);
    }
    return 1;
}

int UI_MANAGER::Notify(void *message)
{
    int widgetCount = this->m_count;
    for (int i = widgetCount - 1; i >= 0; --i)
    {
        TWN_WINDOW_BASE *w = static_cast<TWN_WINDOW_BASE *>(this->m_widgets[i]);
        w->OnNotify(message);
    }
    return 1;
}

void UI_MANAGER::BringToFront(int index)
{
    if (index < 0)
        return;
    if (index >= this->m_count)
        return;
    if (static_cast<TWN_WINDOW_BASE *>(this->m_widgets[0])->m_modal)
        return;
    void *target = this->m_widgets[index];
    if (!static_cast<TWN_WINDOW_BASE *>(target)->m_canBringToFront)
        return;
    for (int i = 0; i < this->m_count; ++i)
    {
        if (this->m_widgets[i] == target)
        {
            for (int j = i - 1; j >= 0; --j)
                this->m_widgets[j + 1] = this->m_widgets[j];
            this->m_widgets[0] = target;
            return;
        }
    }
    this->m_active = 0;
    this->m_pressed = 0;
}

int UI_MANAGER::Dispatch(int event, int wParam, int lParam)
{
    if (this->m_count <= 0)
        return 1;
    if (event == WM_LBUTTONDOWN)
        this->m_pressed = -1;
    POINT pt;
    TWN_GetCursor(&pt);
    int index = 0;
    int hit;
    if (this->m_count > 0)
    {
        for (;;)
        {
            if (index >= this->m_count)
            {
                index = -1;
                break;
            }
            TWN_WINDOW_BASE *w = static_cast<TWN_WINDOW_BASE *>(this->m_widgets[index]);
            RECT rc = w->m_screenRect;
            OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
            if (PtInRect(&rc, pt) || static_cast<TWN_WINDOW_BASE *>(this->m_widgets[index])->m_modal)
                break;
            ++index;
        }
        hit = index;
    }
    else
    {
        hit = -1;
    }
    if (this->m_active >= 0)
        hit = this->m_active;
    if (this->m_active < 0 && this->m_pressed >= 0 && event != WM_MOUSEMOVE)
        hit = this->m_pressed;
    if (static_cast<TWN_WINDOW_BASE *>(this->m_widgets[0])->m_modal && hit != 0)
        return 1;
    if (hit >= 0)
    {
        static_cast<TWN_WINDOW_BASE *>(this->m_widgets[hit])->Input(event, wParam, lParam);
    }
    switch (event)
    {
        case WM_LBUTTONDOWN:
        {
            TWN_GetCursor(&pt);
            index = 0;
            for (;;)
            {
                if (index >= this->m_count)
                {
                    index = -1;
                    break;
                }
                TWN_WINDOW_BASE *w = static_cast<TWN_WINDOW_BASE *>(this->m_widgets[index]);
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
                if (PtInRect(&rc, pt) || static_cast<TWN_WINDOW_BASE *>(this->m_widgets[index])->m_modal)
                    break;
                ++index;
            }
            this->BringToFront(index);
            TWN_GetCursor(&pt);
            index = 0;
            for (;;)
            {
                if (index >= this->m_count)
                {
                    index = -1;
                    break;
                }
                TWN_WINDOW_BASE *w = static_cast<TWN_WINDOW_BASE *>(this->m_widgets[index]);
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
                if (PtInRect(&rc, pt) || static_cast<TWN_WINDOW_BASE *>(this->m_widgets[index])->m_modal)
                    break;
                ++index;
            }
            this->m_active = index;
            break;
        }
        case WM_LBUTTONUP:
        {
            this->m_pressed = this->m_active;
            this->m_active = -1;
            break;
        }
    }
    return 1;
}
