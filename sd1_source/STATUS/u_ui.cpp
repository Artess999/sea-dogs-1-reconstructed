#include <windows.h>
#include "sound_api.h"
#include "api2d.h"
#include <stdio.h>
#include <string.h>
#include "STATUS.h"

// ---------------------------------------------------------------------------
// STATUS_UI_MANAGER (0x50 bytes at 0x100242C8)
// ---------------------------------------------------------------------------
STATUS_UI_MANAGER::STATUS_UI_MANAGER()
{
    m_count = 0;
    m_hover = -1;
    m_prevHover = -1;
    m_modal = 0;
}

STATUS_UI_MANAGER::~STATUS_UI_MANAGER()
{
}

// 0x10013510
void STATUS_UI_MANAGER::Add(UI_PANEL *panel)
{
    if (panel)
    {
        for (int i = 0; i < m_count; ++i)
        {
            if (m_widgets[i] == panel)
            {
                for (int j = i - 1; j >= 0; --j)
                    m_widgets[j + 1] = m_widgets[j];
                m_widgets[0] = panel;
                m_hover = 0;
                m_prevHover = 0;
                return;
            }
        }
        for (i = m_count - 1; i >= 0; --i)
            m_widgets[i + 1] = m_widgets[i];
        m_widgets[0] = panel;
        m_count++;
        panel->Start();
        m_hover = 0;
        m_prevHover = 0;
    }
}

// 0x10013590
void STATUS_UI_MANAGER::Remove(UI_PANEL *panel)
{
    if (panel && panel->Stop())
    {
        for (int i = 0; i < m_count; ++i)
        {
            if (m_widgets[i] == panel)
            {
                m_hover = 0;
                m_prevHover = 0;
                for (int j = i; j < m_count; ++j)
                    m_widgets[j] = m_widgets[j + 1];
                --m_count;
                break;
            }
        }
    }
    for (int i = 0; i < m_count; ++i)
        m_widgets[i]->m_rebuild = 1;
}

// 0x10013610
dword STATUS_UI_MANAGER::Realize()
{
    if (m_count <= 0)
        return 1;
    POINT pt;
    GetCursorPoint(&pt);
    int hovered = -1;
    int i;
    for (i = 0; i < m_count; ++i)
    {
        UI_PANEL *widget = m_widgets[i];
        RECT rc = widget->m_screenRect;
        OffsetRect(&rc, widget->m_offsetX, widget->m_offsetY);
        if (PtInRect(&rc, pt))
        {
            hovered = i;
            break;
        }
    }
    if (hovered >= 0)
        m_widgets[hovered]->ProcessMessage(15, 0, 0);
    for (i = m_count - 1; i >= 0; --i)
    {
        if (m_modal)
            m_widgets[i]->m_redraw = 1;
        m_widgets[i]->Realize();
    }
    m_modal = 0;
    return 1;
}

// 0x100136F0
dword STATUS_UI_MANAGER::Execute(dword delta)
{
    if (m_count <= 0)
        return 1;
    POINT pt;
    GetCursorPoint(&pt);
    int hit = 0;
    for (;;)
    {
        if (hit >= m_count)
        {
            hit = -1;
            break;
        }
        RECT rc = m_widgets[hit]->m_screenRect;
        OffsetRect(&rc, m_widgets[hit]->m_offsetX, m_widgets[hit]->m_offsetY);
        if (PtInRect(&rc, pt) || m_widgets[hit]->m_modal)
            break;
        ++hit;
    }
    if (m_hover >= 0)
        hit = m_hover;
    if (m_hover < 0 && m_prevHover >= 0)
        hit = m_prevHover;
    if (hit >= 0)
        m_widgets[hit]->Execute(delta);
    return 1;
}

// 0x100137C0
dword STATUS_UI_MANAGER::Broadcast(dword msg)
{
    int i;
    for (i = m_count - 1; i >= 0; --i)
        m_widgets[i]->ProcessMessage((LPBYTE)msg);
    return 1;
}

// 0x10013800
void STATUS_UI_MANAGER::BringToFront(int index)
{
    if (index < 0)
        return;
    if (index >= m_count)
        return;
    if (m_widgets[0]->m_modal)
        return;
    UI_PANEL *target = m_widgets[index];
    if (!target->m_canBringToFront)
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
    m_hover = 0;
    m_prevHover = 0;
}

// 0x10013870
dword STATUS_UI_MANAGER::Dispatch(dword iMsg, dword wParam, dword lParam)
{
    if (m_count <= 0)
        return 1;
    if (iMsg == WM_LBUTTONDOWN)
        m_prevHover = -1;
    POINT pt;
    GetCursorPoint(&pt);
    int index = 0;
    UI_PANEL **p = m_widgets;
    for (;;)
    {
        if (index >= m_count)
        {
            index = -1;
            break;
        }
        UI_PANEL *w = *p;
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, w->m_offsetX, w->m_offsetY);
        if (PtInRect(&rc, pt) || (*p)->m_modal)
            break;
        ++index;
        ++p;
    }
    if (m_hover >= 0)
        index = m_hover;
    if (m_hover < 0 && m_prevHover >= 0 && iMsg != WM_MOUSEMOVE)
        index = m_prevHover;
    if (m_widgets[0]->m_modal && index != 0)
        return 1;
    if (index >= 0)
        m_widgets[index]->ProcessMessage(iMsg, wParam, lParam);
    switch (iMsg)
    {
        case WM_LBUTTONDOWN:
        {
            GetCursorPoint(&pt);
            index = 0;
            for (;;)
            {
                if (index >= m_count)
                {
                    index = -1;
                    break;
                }
                UI_PANEL *w = m_widgets[index];
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, w->m_offsetX, w->m_offsetY);
                if (PtInRect(&rc, pt) || m_widgets[index]->m_modal)
                    break;
                ++index;
            }
            BringToFront(index);
            GetCursorPoint(&pt);
            index = 0;
            for (;;)
            {
                if (index >= m_count)
                {
                    index = -1;
                    break;
                }
                UI_PANEL *w = m_widgets[index];
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, w->m_offsetX, w->m_offsetY);
                if (PtInRect(&rc, pt) || m_widgets[index]->m_modal)
                    break;
                ++index;
            }
            m_hover = index;
            break;
        }
        case WM_LBUTTONUP:
        {
            m_prevHover = m_hover;
            m_hover = -1;
            return 1;
        }
    }
    return 1;
}

// ---------------------------------------------------------------------------
// STATUS_UI_WRAPPER (0x838 bytes)
// ---------------------------------------------------------------------------
// 0x100110F0
STATUS_UI_WRAPPER::STATUS_UI_WRAPPER(VAPI *api, dword cookie)
{
    g_uiApi = api;
    m_api = api;
    g_uiApi2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    g_sound = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    g_dispatchUi = (VAPI_DISPATCH_OBJECT *)m_api->GetCoreInterface(0xFFFFFFFF);

    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
    m_modal = 0;
    m_closeFlag = 0;
    m_viewportX = 0;
    m_viewportY = 0;
    m_user = cookie;
}

// 0x100111F0
void STATUS_UI_WRAPPER::SetMousePosition(dword x, dword y)
{
    m_viewportX = (int)x;
    m_viewportY = (int)y;
}

// 0x10011190
void STATUS_UI_WRAPPER::ReleaseWidgets()
{
    int i;
    for (i = 0; i < m_widgetCount; ++i)
    {
        CControl *widget = m_widgets[i];
        if (widget)
            delete widget;
    }
    m_active = -1;
    m_widgetCount = 0;
    m_mouseDown = 0;
}

// 0x10011210
CButton *STATUS_UI_WRAPPER::CreateButton(dword id, RECT *rect, int state, int flags, dword callback, dword user)
{
    CButton *button = new CButton((API2D *)m_owner);
    if (!button)
        return 0;
    if (!button->Setup(id, rect, state, flags, callback, user))
    {
        delete button;
        return 0;
    }
    m_widgets[m_widgetCount] = button;
    m_widgets[m_widgetCount]->m_type = 0;
    ++m_widgetCount;
    return button;
}

// 0x10011300
CEdit *STATUS_UI_WRAPPER::CreateEdit(dword id, RECT *rect, STATUS_FONT *font, const char *fontName, int fontSize,
                                     dword surface, int callback, int user)
{
    CEdit *edit = new CEdit();
    if (!edit)
        return 0;
    edit->m_font = font;
    if (!edit->Setup(id, rect, fontName, fontSize, surface, (void *)callback, (void *)user))
    {
        delete edit;
        return 0;
    }
    m_widgets[m_widgetCount] = edit;
    m_widgets[m_widgetCount]->m_type = 2;
    ++m_widgetCount;
    return edit;
}

// 0x10011400
CScroll *STATUS_UI_WRAPPER::CreateCustomControl(dword id, RECT *rect, int pageSize, int orientation, int user)
{
    CScroll *customControl = new CScroll();
    if (!customControl)
        return 0;
    customControl->m_flags |= 0x10;
    if (!customControl->Setup(id, rect, pageSize, orientation, user))
    {
        delete customControl;
        return 0;
    }
    m_widgets[m_widgetCount] = customControl;
    m_widgets[m_widgetCount]->m_type = 1;
    ++m_widgetCount;
    return customControl;
}

// 0x100114F0
int STATUS_UI_WRAPPER::RemoveWidget(CControl *widget)
{
    int active = m_active;
    if (active >= 0)
    {
        CControl *oldWidget = m_widgets[active];
        if (oldWidget != widget)
        {
            oldWidget->OnNotify();
            m_active = -1;
        }
    }
    int count = m_widgetCount;
    int result = 0;
    if (count > 0)
    {
        CControl **cursor = m_widgets;
        do
        {
            if (*cursor == widget)
            {
                if (m_active == result)
                    return result;
                m_active = result;
            }
            ++result;
            ++cursor;
        } while (result < count);
    }
    return result;
}

// 0x10011550
void STATUS_UI_WRAPPER::UpdateAll()
{
    if (m_modal)
    {
        m_closeFlag = 1;
        return;
    }
    UI_NOTIFY callback = (UI_NOTIFY)m_user;
    if (callback)
        callback(this, 0);
    int i;
    for (i = 0; i < m_widgetCount; ++i)
    {
        m_widgets[i]->m_result = 0;
        m_widgets[i]->Update();
    }
    m_closeFlag = 0;
}

// 0x100115B0
dword STATUS_UI_WRAPPER::SetModal(dword modal)
{
    POINT pt;
    pt.x = 3000;
    pt.y = 3000;
    if (!modal && m_modal == 1)
    {
        UI_NOTIFY callback = (UI_NOTIFY)m_user;
        m_modal = 0;
        if (callback)
            callback(this, 0);
        if (m_modal)
        {
            m_closeFlag = 1;
        }
        else
        {
            callback = (UI_NOTIFY)m_user;
            if (callback)
                callback(this, 0);
            int i;
            for (i = 0; i < m_widgetCount; ++i)
            {
                m_widgets[i]->m_result = 0;
                m_widgets[i]->Update();
            }
            m_closeFlag = 0;
        }
    }
    m_modal = (int)modal;
    return ProcessMessage(&pt, 512, 3000, 3000);
}

// 0x10011670
dword STATUS_UI_WRAPPER::ProcessMessage(POINT *point, dword msg, dword wParam, dword lParam)
{
    if (m_widgetCount <= 0)
        return 1;
    if (m_modal)
        return 1;

    int p[2];
    p[0] = point->x;
    p[1] = point->y;
    p[0] -= m_viewportX;
    p[1] -= m_viewportY;

    if (m_closeFlag)
    {
        UI_NOTIFY callback = (UI_NOTIFY)m_user;
        if (callback)
            callback(this, 0);
        int i;
        for (i = 0; i < m_widgetCount; ++i)
        {
            m_widgets[i]->m_result = 0;
            m_widgets[i]->Update();
        }
        m_closeFlag = 0;
    }

    int i;
    switch (msg)
    {
        case WM_LBUTTONDOWN:
            m_mouseDown = 1;
            for (i = 0; i < m_widgetCount; ++i)
            {
                if (m_widgets[i]->ProcessMessage(p, 513, wParam, lParam))
                {
                    if (m_active >= 0 && m_active != i)
                        m_widgets[m_active]->OnNotify();
                    m_active = i;
                    if (m_widgets[i]->m_type != 2)
                        break;
                }
            }
            break;
        case WM_LBUTTONUP:
            m_mouseDown = 0;
            if (m_active < 0)
            {
                for (i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->ProcessMessage(p, 514, wParam, lParam);
            }
            else
            {
                m_widgets[m_active]->ProcessMessage(p, 514, wParam, lParam);
                if (m_widgets[m_active]->m_type != 2)
                    m_active = -1;
            }
            break;
        case WM_RBUTTONDOWN:
            for (i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage(p, 516, wParam, lParam);
            break;
        case WM_MOUSEMOVE:
            if (m_moveX != p[0] || m_moveY != p[1])
            {
                if (m_active < 0 || m_widgets[m_active]->m_type == 2)
                {
                    for (i = 0; i < m_widgetCount; ++i)
                        m_widgets[i]->ProcessMessage(p, 512, wParam, lParam);
                }
                else
                {
                    m_widgets[m_active]->ProcessMessage(p, 512, wParam, lParam);
                }
                m_moveX = p[0];
                m_moveY = p[1];
            }
            break;
        case WM_TIMER:
            if (m_active >= 0 && (m_widgets[m_active]->m_flags & 0x10))
                m_widgets[m_active]->ProcessMessage(p, 275, wParam, lParam);
            break;
        case WM_CHAR:
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage(p, 258, wParam, lParam);
            break;
        case 0x0F:
            for (i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage(p, 15, wParam, lParam);
            break;
        case WM_KEYDOWN:
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage(p, 256, wParam, lParam);
            if (wParam == 9)
            {
                int count = m_widgetCount;
                int searchOffset = 0;
                if (count >= 0)
                {
                    for (; searchOffset <= count && count >= 0; ++searchOffset)
                    {
                        int idx = m_active + searchOffset + 1;
                        if (idx >= count)
                            idx -= count;
                        CControl *widget = m_widgets[idx];
                        if (widget->m_type == 2 && widget->m_inputActive)
                        {
                            if (m_active >= 0)
                                m_widgets[m_active]->OnNotify();
                            m_active = idx;
                            break;
                        }
                    }
                }
            }
            break;
        default:
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage(p, msg, wParam, lParam);
            break;
    }

    m_drawX = p[0];
    m_drawY = p[1];
    return 1;
}
