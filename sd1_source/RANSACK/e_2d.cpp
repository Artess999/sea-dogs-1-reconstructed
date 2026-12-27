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
// UI_2D manager (0x838 bytes).
// ---------------------------------------------------------------------------
UI_2D::UI_2D(VAPI *api, void *cookie)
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

    CButton *up = 0;
    CButton *createdUp = new CButton((API2D *)m_owner);
    if (!createdUp)
    {
        up = 0;
    }
    else
    {
        if (!createdUp->Setup(0, rc1, state, flags, (UI_NOTIFY)RansackNoopCallback, (dword)edit))
        {
            static_cast<CControl *>(createdUp)->~CControl();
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
    up->SetWidth(60);

    CButton *down = 0;
    CButton *createdDown = new CButton((API2D *)m_owner);
    if (!createdDown)
    {
        down = 0;
    }
    else
    {
        if (!createdDown->Setup(1, rc2, state, flags, (UI_NOTIFY)RansackNoopCallback, (dword)edit))
        {
            static_cast<CControl *>(createdDown)->~CControl();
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

    POINT localPoint;
    localPoint.x = pt->x;
    localPoint.y = pt->y;
    localPoint.x -= m_viewportX;
    localPoint.y -= m_viewportY;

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
                if (m_widgets[i]->ProcessMessage((int *)&localPoint, WM_LBUTTONDOWN, wParam, lParam))
                {
                    if (m_active >= 0 && m_active != i)
                        m_widgets[m_active]->OnNotify();
                    m_active = i;
                    if (m_widgets[i]->m_type != 2)
                        break;
                }
            }
            break;
        }
        case WM_LBUTTONUP:
        {
            m_mouseDown = 0;
            if (m_active < 0)
            {
                for (int i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->ProcessMessage((int *)&localPoint, WM_LBUTTONUP, wParam, lParam);
            }
            else
            {
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, WM_LBUTTONUP, wParam, lParam);
                if (m_widgets[m_active]->m_type != 2)
                    m_active = -1;
            }
            break;
        }
        case WM_RBUTTONDOWN:
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&localPoint, WM_RBUTTONDOWN, wParam, lParam);
            break;
        }
        case WM_MOUSEMOVE:
        {
            if (m_moveX != localPoint.x || m_moveY != localPoint.y)
            {
                if (m_active < 0 || m_widgets[m_active]->m_type == 2)
                {
                    for (int i = 0; i < m_widgetCount; ++i)
                        m_widgets[i]->ProcessMessage((int *)&localPoint, WM_MOUSEMOVE, wParam, lParam);
                }
                else
                {
                    m_widgets[m_active]->ProcessMessage((int *)&localPoint, WM_MOUSEMOVE, wParam, lParam);
                }
                m_moveX = localPoint.x;
                m_moveY = localPoint.y;
            }
            break;
        }
        case WM_KEYDOWN:
        {
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, WM_KEYDOWN, wParam, lParam);
            if (wParam == VK_TAB)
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
            break;
        }
        case WM_CHAR:
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, WM_CHAR, wParam, lParam);
            break;
        case WM_TIMER:
            if (m_active >= 0 && (m_widgets[m_active]->m_flags & 0x10))
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, WM_TIMER, wParam, lParam);
            break;
        case 0x0F:
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&localPoint, 0x0F, wParam, lParam);
            break;
        }
        default:
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, event, wParam, lParam);
            break;
    }

    m_drawPos = localPoint;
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
    RansackSplitToken(name, base, &g_assetDelimiter);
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

    int left = dst->left;
    int top = dst->top;
    int width = dst->right - dst->left;
    int height = dst->bottom - dst->top;

    int srcRight = src->right;
    int srcLeft = src->left;
    float scaleX = (float)width / (srcRight - srcLeft);
    int srcBottom = src->bottom;
    int srcTop = src->top;
    float scaleY = (float)height / (srcBottom - srcTop);

    if (left < 0)
    {
        dst->left = 0;
        src->left = (int)(srcLeft - left * scaleX);
    }
    if (top < 0)
    {
        dst->top = 0;
        src->top = (int)(srcTop - top * scaleY);
    }
    if (left + width > screenWidth)
    {
        dst->right = screenWidth;
        src->right = (int)(srcRight - (left + width - screenWidth) * scaleX);
    }
    if (top + height > screenHeight)
    {
        dst->bottom = screenHeight;
        src->bottom = (int)(srcBottom - (top + height - screenHeight) * scaleY);
    }
}

void __fastcall RansackClipRects(RECT *src, RECT *dst, RECT *bounds)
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
    float sourceScaleX = (float)dstWidth / (srcRight - srcLeft);
    int srcBottom = src->bottom;
    int srcTop = src->top;
    float sourceScaleY = (float)dstHeight / (srcBottom - srcTop);
    if (sourceScaleX != 0.0f)
        sourceScaleX = 1.0f / sourceScaleX;
    if (sourceScaleY != 0.0f)
        sourceScaleY = 1.0f / sourceScaleY;
    if (dstLeft < boundsLeft)
    {
        dst->left = boundsLeft;
        src->left = (LONG)(srcLeft - (dstLeft - boundsLeft) * sourceScaleX);
    }
    if (dstTop < boundsTop)
    {
        dst->top = boundsTop;
        src->top = (LONG)(srcTop - (dstTop - boundsTop) * sourceScaleY);
    }
    if (dstWidth + dstLeft > boundsRight)
    {
        dst->right = boundsRight;
        src->right = (LONG)(srcRight - (dstLeft + dstWidth - boundsRight) * sourceScaleX);
    }
    if (dstTop + dstHeight > boundsBottom)
    {
        dst->bottom = boundsBottom;
        src->bottom = (LONG)(srcBottom - (dstTop + dstHeight - boundsBottom) * sourceScaleY);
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
    static_cast<RansackWindowBase *>(widget)->Show();
    m_active = 0;
    m_pressed = 0;
}

int UI_MANAGER::Remove(void *widget)
{
    RansackWindowBase *window = static_cast<RansackWindowBase *>(widget);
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
        int i = 0;
        do
        {
            static_cast<RansackWindowBase *>(m_widgets[i])->m_refresh = 1;
            ++i;
        } while (--result);
    }
    return result;
}

int UI_MANAGER::Update()
{
    if (this->m_count <= 0)
        return 1;
    POINT pt;
    RansackGetCursor(&pt);
    for (int i = 0; i < this->m_count; ++i)
    {
        RansackWindowBase *w = static_cast<RansackWindowBase *>(this->m_widgets[i]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt))
        {
            if (i >= 0)
                static_cast<RansackWindowBase *>(this->m_widgets[i])->Input(15, 0, 0);
            break;
        }
    }
    for (int j = this->m_count - 1; j >= 0; --j)
    {
        if (this->m_redrawAll)
            static_cast<RansackWindowBase *>(this->m_widgets[j])->m_redraw = 1;
        static_cast<RansackWindowBase *>(this->m_widgets[j])->Update();
    }
    this->m_redrawAll = 0;
    return 1;
}

int UI_MANAGER::MouseMove(int delta)
{
    if (this->m_count <= 0)
        return 1;
    POINT pt;
    RansackGetCursor(&pt);
    int target = 0;
    for (;;)
    {
        if (target >= this->m_count)
        {
            target = -1;
            break;
        }
        RansackWindowBase *w = static_cast<RansackWindowBase *>(this->m_widgets[target]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt) || static_cast<RansackWindowBase *>(this->m_widgets[target])->m_modal)
            break;
        ++target;
    }
    if (this->m_active >= 0)
        target = this->m_active;
    if (this->m_active < 0 && this->m_pressed >= 0)
        target = this->m_pressed;
    if (target >= 0)
    {
        static_cast<RansackWindowBase *>(this->m_widgets[target])->MouseMove(delta);
    }
    return 1;
}

int UI_MANAGER::Notify(void *message)
{
    int widgetCount = this->m_count;
    for (int i = widgetCount - 1; i >= 0; --i)
    {
        RansackWindowBase *w = static_cast<RansackWindowBase *>(this->m_widgets[i]);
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
    if (static_cast<RansackWindowBase *>(this->m_widgets[0])->m_modal)
        return;
    void *target = this->m_widgets[index];
    if (!static_cast<RansackWindowBase *>(target)->m_canBringToFront)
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
    RansackGetCursor(&pt);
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
            RansackWindowBase *w = static_cast<RansackWindowBase *>(this->m_widgets[index]);
            RECT rc = w->m_screenRect;
            OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
            if (PtInRect(&rc, pt) || static_cast<RansackWindowBase *>(this->m_widgets[index])->m_modal)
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
    if (static_cast<RansackWindowBase *>(this->m_widgets[0])->m_modal && hit != 0)
        return 1;
    if (hit >= 0)
    {
        static_cast<RansackWindowBase *>(this->m_widgets[hit])->Input(event, wParam, lParam);
    }
    switch (event)
    {
        case WM_LBUTTONDOWN:
        {
            RansackGetCursor(&pt);
            index = 0;
            for (;;)
            {
                if (index >= this->m_count)
                {
                    index = -1;
                    break;
                }
                RansackWindowBase *w = static_cast<RansackWindowBase *>(this->m_widgets[index]);
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
                if (PtInRect(&rc, pt) || static_cast<RansackWindowBase *>(this->m_widgets[index])->m_modal)
                    break;
                ++index;
            }
            this->BringToFront(index);
            RansackGetCursor(&pt);
            index = 0;
            for (;;)
            {
                if (index >= this->m_count)
                {
                    index = -1;
                    break;
                }
                RansackWindowBase *w = static_cast<RansackWindowBase *>(this->m_widgets[index]);
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
                if (PtInRect(&rc, pt) || static_cast<RansackWindowBase *>(this->m_widgets[index])->m_modal)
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
