#include <windows.h>
#include "api2d.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "RANSACK_2d.h"
#include "RANSACK_path.h"
#include "RANSACK_win.h"

// Extra module global used by 0x1000E160 (not in RANSACK.h).
dword g_backgroundOffsetY = 3000;

// ---------------------------------------------------------------------------
// Ransack2D manager (0x838 bytes).
// ---------------------------------------------------------------------------
Ransack2D::Ransack2D(VAPI *api, void *cookie)
{
    g_ransack2dApi = (dword)api;
    m_api = api;
    g_ransack2dApi2d = (dword)m_api->GetService(m_api->GetLayerId(), 1);
    g_ransack2dSound = (dword)m_api->GetService(m_api->GetLayerId(), 3);
    g_ransack2dDispatch = (dword)m_api->GetCoreInterface(0xFFFFFFFF);
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
    m_modal = 0;
    m_closeFlag = 0;
    m_viewportX = 0;
    m_viewportY = 0;
    m_cookie = cookie;
}

void Ransack2D::SetViewport(int x, int y)
{
    m_viewportX = x;
    m_viewportY = y;
}

RansackButton *Ransack2D::CreateButton(int id, RECT *rc, int state, int flags, int callback, int userData)
{
    RansackButton *w = new RansackButton(m_owner);
    if (!w)
        return 0;
    if (!w->Setup(id, rc, state, flags, callback, userData))
    {
        static_cast<RansackControl *>(w)->~RansackControl();
        operator delete(w);
        return 0;
    }
    m_widgets[m_widgetCount] = w;
    m_widgets[m_widgetCount]->m_type = 0;
    ++m_widgetCount;
    return w;
}

RansackTextPanel *Ransack2D::CreateTextPanel(int tag, RECT *rc, RansackFont *font, const char *fontName, int fontSize,
                                             int surface, int callback, int user)
{
    RansackTextPanel *w = new RansackTextPanel;
    if (!w)
        return 0;
    w->m_font = font;
    if (!w->Setup(tag, rc, fontName, fontSize, surface, callback, user))
    {
        static_cast<RansackControl *>(w)->~RansackControl();
        operator delete(w);
        return 0;
    }
    m_widgets[m_widgetCount] = w;
    m_widgets[m_widgetCount++]->m_type = 2;
    return w;
}

RansackEditBox *Ransack2D::CreateEditBox(int id, RECT *rc, int pageSize, int callback, int userData)
{
    RansackEditBox *w = new RansackEditBox;
    if (!w)
        return 0;
    w->m_flags |= 0x10;
    if (!w->Setup(id, rc, pageSize, callback, userData))
    {
        w->Reset();
        operator delete(w);
        return 0;
    }
    m_widgets[m_widgetCount] = w;
    m_widgets[m_widgetCount++]->m_type = 1;
    return w;
}

void Ransack2D::AttachEditBoxButtons(RansackEditBox *edit, RECT *rc1, RECT *rc2, int state, int extraFlags)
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

    RansackButton *up = 0;
    RansackButton *createdUp = new RansackButton(m_owner);
    if (!createdUp)
    {
        up = 0;
    }
    else
    {
        if (!createdUp->Setup(0, rc1, state, flags, (int)RansackNoopCallback, (int)edit))
        {
            static_cast<RansackControl *>(createdUp)->~RansackControl();
            operator delete(createdUp);
            up = 0;
        }
        else
        {
            m_widgets[m_widgetCount] = createdUp;
            m_widgets[m_widgetCount]->m_type = 0;
            ++m_widgetCount;
            up = createdUp;
        }
    }
    edit->m_scrollUp = up;
    up->SetSize(60);

    RansackButton *down = 0;
    RansackButton *createdDown = new RansackButton(m_owner);
    if (!createdDown)
    {
        down = 0;
    }
    else
    {
        if (!createdDown->Setup(1, rc2, state, flags, (int)RansackNoopCallback, (int)edit))
        {
            static_cast<RansackControl *>(createdDown)->~RansackControl();
            operator delete(createdDown);
            down = 0;
        }
        else
        {
            m_widgets[m_widgetCount] = createdDown;
            m_widgets[m_widgetCount]->m_type = 0;
            ++m_widgetCount;
            down = createdDown;
        }
    }
    edit->m_scrollDown = down;
    down->SetSize(60);
}

int Ransack2D::Reset()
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

int Ransack2D::SetModal(int mode)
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

int Ransack2D::ProcessEvent(POINT *pt, int event, int wParam, int lParam)
{
    if (m_widgetCount <= 0)
        return 1;
    if (m_modal)
        return 1;

    POINT localPoint;
    localPoint.x = pt->x - m_viewportX;
    localPoint.y = pt->y - m_viewportY;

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

    if (event > WM_MOUSEMOVE)
    {
        if (event == WM_LBUTTONDOWN)
        {
            m_mouseDown = 1;
            for (int i = 0; i < m_widgetCount; ++i)
            {
                if (m_widgets[i]->Process(&localPoint, 513, wParam, lParam))
                {
                    if (m_active >= 0 && m_active != i)
                        m_widgets[m_active]->OnEvent();
                    m_active = i;
                    if (m_widgets[i]->m_type != 2)
                        break;
                }
            }
        }
        else if (event == WM_LBUTTONUP)
        {
            m_mouseDown = 0;
            if (m_active >= 0)
            {
                m_widgets[m_active]->Process(&localPoint, 514, wParam, lParam);
                if (m_widgets[m_active]->m_type != 2)
                    m_active = -1;
            }
            else
            {
                for (int i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->Process(&localPoint, 514, wParam, lParam);
            }
        }
        else if (event == WM_RBUTTONDOWN)
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->Process(&localPoint, 516, wParam, lParam);
        }
        else if (m_active >= 0)
        {
            m_widgets[m_active]->Process(&localPoint, event, wParam, lParam);
        }
    }
    else if (event == WM_MOUSEMOVE)
    {
        if (m_moveX != localPoint.x || m_moveY != localPoint.y)
        {
            if (m_active < 0 || m_widgets[m_active]->m_type == 2)
            {
                for (int i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->Process(&localPoint, 512, wParam, lParam);
            }
            else
            {
                m_widgets[m_active]->Process(&localPoint, 512, wParam, lParam);
            }
            m_moveX = localPoint.x;
            m_moveY = localPoint.y;
        }
    }
    else if (event > WM_CHAR)
    {
        if (event == WM_TIMER)
        {
            if (m_active >= 0 && (m_widgets[m_active]->m_flags & 0x10))
                m_widgets[m_active]->Process(&localPoint, 0x113, wParam, lParam);
        }
        else if (m_active >= 0)
        {
            m_widgets[m_active]->Process(&localPoint, event, wParam, lParam);
        }
    }
    else if (event == WM_CHAR)
    {
        if (m_active >= 0)
            m_widgets[m_active]->Process(&localPoint, 0x102, wParam, lParam);
    }
    else if (event == 0x0F)
    {
        for (int i = 0; i < m_widgetCount; ++i)
            m_widgets[i]->Process(&localPoint, 15, wParam, lParam);
    }
    else if (event == WM_KEYDOWN)
    {
        if (m_active >= 0)
            m_widgets[m_active]->Process(&localPoint, 0x100, wParam, lParam);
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
                    RansackControl *w = m_widgets[next];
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
        m_widgets[m_active]->Process(&localPoint, event, wParam, lParam);
    }

    m_drawX = localPoint.x;
    m_drawY = localPoint.y;
    return 1;
}

// ---------------------------------------------------------------------------
// 2D / file helpers.
// ---------------------------------------------------------------------------
int __fastcall RansackRegisterApi2D(API2D *api2d)
{
    g_renderer = api2d;
    for (int i = 0; i < 0x400; ++i)
        g_trackedSurfaces[i] = (dword)-1234;
    return -1234;
}

void __fastcall RansackSetCurrentSurface(dword surface)
{
    g_currentSurface = surface;
}

void __stdcall RansackSetScale(float sx, float sy)
{
    g_scaleX = sx;
    g_scaleY = sy;
}

int __fastcall RansackFileExists(const char *name)
{
    FILE *file = fopen(name, g_strReadMode);
    if (file)
    {
        fclose(file);
        return 1;
    }
    return 0;
}

void RansackBlitBackground()
{
    RECT src;
    RECT dst;
    int image = (int)g_backgroundImage;
    int dy = (int)g_backgroundOffsetY;
    int dx = (int)g_backgroundOffsetX;
    if (image >= 0)
    {
        g_renderer->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, dx, dy);
        RansackClipScreenRects(&src, &dst);
        g_renderer->DrawSpriteBlend(0, g_currentSurface, image, &dst, &src, 0);
    }
}

void __fastcall RansackScaleRect(RECT *rc)
{
    rc->left = (int)(rc->left * g_scaleX);
    rc->right = (int)(rc->right * g_scaleX);
    rc->top = (int)(rc->top * g_scaleY);
    rc->bottom = (int)(rc->bottom * g_scaleY);
}

int __fastcall RansackLoadImageVariant(const char *name, const char *suffix, const char *prefix)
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
    return RansackLoadImage(buffer, prefix);
}

void RansackReleaseSurfaces()
{
    for (int i = 0; i < (int)g_trackedSurfaceCount; ++i)
    {
        if ((int)g_trackedSurfaces[i] >= 0)
            g_renderer->ReleaseSprite(g_trackedSurfaces[i]);
    }
    if ((int)g_backgroundImage >= 0)
        g_renderer->ReleaseSprite(g_backgroundImage);
    g_trackedSurfaceCount = 0;
}

int __fastcall RansackCreateSurface(RECT *rc)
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

int __fastcall RansackCreateImage(const char *name, const char *prefix)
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

int __fastcall RansackLoadImage(const char *name, const char *prefix)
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
        if (RansackFindToken(g_surfacePathCache[i], path))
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

void __fastcall RansackReadFile(const char *name, void *buf, size_t size)
{
    memset(buf, 0, size);
    FILE *file = fopen(name, g_strReadBinaryMode);
    if (file)
    {
        fread(buf, size, 1, file);
        fclose(file);
    }
}

const char *__fastcall RansackSplitToken(const char *s, char *out, const char *delim)
{
    if (!s || !out || !delim)
        return 0;
    char *dst = out;
    int remaining = (int)strlen(s);
    while (remaining--)
    {
        if (*s == *delim)
            break;
        *dst++ = *s++;
    }
    *dst = 0;
    return remaining > 0 ? s + 1 : s;
}

void __fastcall RansackClipScreenRects(RECT *src, RECT *dst)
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

void __fastcall RansackClipRects(RECT *src, RECT *dst, RECT *bounds)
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

void __fastcall RansackBlit(int surface, int x, int y, int flag)
{
    if (surface >= 0)
    {
        RECT src;
        RECT dst;
        g_renderer->GetSpriteRect(surface, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        RansackClipScreenRects(&src, &dst);
        g_renderer->DrawSpriteBlend(0, g_currentSurface, surface, &dst, &src, flag);
    }
}

void __fastcall RansackBlitImage(int surface, int image, int x, int y, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        RECT dst;
        g_renderer->GetSpriteRect(image, &src);
        dst = src;
        OffsetRect(&dst, x, y);
        RansackClipScreenRects(&src, &dst);
        g_renderer->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
}

void __fastcall RansackBlitRect(int surface, int image, RECT *rect, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        g_renderer->GetSpriteRect(image, &src);
        RansackClipScreenRects(&src, rect);
        g_renderer->DrawSpriteBlend(0, surface, image, rect, &src, flag);
    }
}

void __fastcall RansackBlitRectOffset(int surface, int image, RECT *rect, int dx, int dy, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src;
        g_renderer->GetSpriteRect(image, &src);
        OffsetRect(rect, dx, dy);
        RansackClipScreenRects(&src, rect);
        g_renderer->DrawSpriteBlend(0, surface, image, rect, &src, flag);
    }
}

void __fastcall RansackBlitScaled(int surface, int image, RECT *rect, int, int, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RECT src = *rect;
        RECT dst = *rect;
        RECT bounds;
        g_renderer->GetSpriteRect(surface, &bounds);
        RansackClipRects(&src, &dst, &bounds);
        g_renderer->DrawSpriteBlend(0, surface, image, &dst, &src, flag);
    }
}

void __fastcall RansackBlitRects(int surface, int image, RECT *dst, RECT *src, int flag)
{
    if (surface >= -2 && image >= 0)
    {
        RansackClipScreenRects(src, dst);
        g_renderer->DrawSpriteBlend(0, surface, image, dst, src, flag);
    }
}

// ---------------------------------------------------------------------------
// UI manager (global g_uiManager) helpers over RansackWindow objects.
// ---------------------------------------------------------------------------
RANSACK_UI_MANAGER::RANSACK_UI_MANAGER()
{
    count = 0;
    active = -1;
    pressed = -1;
    redrawAll = 0;
}

RANSACK_UI_MANAGER::~RANSACK_UI_MANAGER()
{
}

void RANSACK_UI_MANAGER::UiAdd(void *widget)
{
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
    static_cast<RansackWindowBase *>(widget)->Show();
    active = 0;
    pressed = 0;
}

int RANSACK_UI_MANAGER::UiRemove(void *widget)
{
    RansackWindowBase *window = static_cast<RansackWindowBase *>(widget);
    if (window && window->Activate())
    {
        for (int i = 0; i < count; ++i)
        {
            if (widgets[i] == window)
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
            static_cast<RansackWindowBase *>(widgets[i])->m_refresh = 1;
            ++i;
        } while (--result);
    }
    return result;
}

int RANSACK_UI_MANAGER::UiUpdate()
{
    if (this->count <= 0)
        return 1;
    POINT pt;
    RansackGetCursor(&pt);
    for (int i = 0; i < this->count; ++i)
    {
        RansackWindowBase *w = static_cast<RansackWindowBase *>(this->widgets[i]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt))
        {
            if (i >= 0)
                static_cast<RansackWindowBase *>(this->widgets[i])->Input(15, 0, 0);
            break;
        }
    }
    for (int j = this->count - 1; j >= 0; --j)
    {
        if (this->redrawAll)
            static_cast<RansackWindowBase *>(this->widgets[j])->m_redraw = 1;
        static_cast<RansackWindowBase *>(this->widgets[j])->Update();
    }
    this->redrawAll = 0;
    return 1;
}

int RANSACK_UI_MANAGER::UiMouseMove(int delta)
{
    if (this->count <= 0)
        return 1;
    POINT pt;
    RansackGetCursor(&pt);
    int target = 0;
    for (;;)
    {
        if (target >= this->count)
        {
            target = -1;
            break;
        }
        RansackWindowBase *w = static_cast<RansackWindowBase *>(this->widgets[target]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt) || static_cast<RansackWindowBase *>(this->widgets[target])->m_modal)
            break;
        ++target;
    }
    if (this->active >= 0)
        target = this->active;
    if (this->active < 0 && this->pressed >= 0)
        target = this->pressed;
    if (target >= 0)
    {
        static_cast<RansackWindowBase *>(this->widgets[target])->MouseMove(delta);
    }
    return 1;
}

int RANSACK_UI_MANAGER::UiNotify(int message)
{
    int count = this->count;
    for (int i = count - 1; i >= 0; --i)
    {
        RansackWindowBase *w = static_cast<RansackWindowBase *>(this->widgets[i]);
        w->OnNotify((void *)message);
    }
    return 1;
}

void RANSACK_UI_MANAGER::UiBringToFront(int index)
{
    if (index < 0)
        return;
    if (index >= this->count)
        return;
    if (static_cast<RansackWindowBase *>(this->widgets[0])->m_modal)
        return;
    void *target = this->widgets[index];
    if (!static_cast<RansackWindowBase *>(target)->m_canBringToFront)
        return;
    for (int i = 0; i < this->count; ++i)
    {
        if (this->widgets[i] == target)
        {
            for (int j = i - 1; j >= 0; --j)
                this->widgets[j + 1] = this->widgets[j];
            this->widgets[0] = target;
            return;
        }
    }
    this->active = 0;
    this->pressed = 0;
}

int RANSACK_UI_MANAGER::UiDispatch(int event, int wParam, int lParam)
{
    if (this->count <= 0)
        return 1;
    if (event == WM_LBUTTONDOWN)
        this->pressed = -1;
    POINT pt;
    RansackGetCursor(&pt);
    int index = 0;
    for (;;)
    {
        if (index >= this->count)
        {
            index = -1;
            break;
        }
        RansackWindowBase *w = static_cast<RansackWindowBase *>(this->widgets[index]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt) || static_cast<RansackWindowBase *>(this->widgets[index])->m_modal)
            break;
        ++index;
    }
    if (this->active >= 0)
        index = this->active;
    if (this->active < 0 && this->pressed >= 0 && event != WM_MOUSEMOVE)
        index = this->pressed;
    if (static_cast<RansackWindowBase *>(this->widgets[0])->m_modal && index != 0)
        return 1;
    if (index >= 0)
    {
        static_cast<RansackWindowBase *>(this->widgets[index])->Input(event, wParam, lParam);
    }
    switch (event)
    {
        case WM_LBUTTONDOWN:
        {
            RansackGetCursor(&pt);
            index = 0;
            for (;;)
            {
                if (index >= this->count)
                {
                    index = -1;
                    break;
                }
                RansackWindowBase *w = static_cast<RansackWindowBase *>(this->widgets[index]);
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
                if (PtInRect(&rc, pt) || static_cast<RansackWindowBase *>(this->widgets[index])->m_modal)
                    break;
                ++index;
            }
            this->UiBringToFront(index);
            RansackGetCursor(&pt);
            index = 0;
            for (;;)
            {
                if (index >= this->count)
                {
                    index = -1;
                    break;
                }
                RansackWindowBase *w = static_cast<RansackWindowBase *>(this->widgets[index]);
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
                if (PtInRect(&rc, pt) || static_cast<RansackWindowBase *>(this->widgets[index])->m_modal)
                    break;
                ++index;
            }
            this->active = index;
            break;
        }
        case WM_LBUTTONUP:
        {
            int active = this->active;
            this->active = -1;
            this->pressed = active;
            break;
        }
    }
    return 1;
}
