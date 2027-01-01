#include <windows.h>
#include "sound_api.h"
#include "api2d.h"
#include <stdio.h>
#include <string.h>
#include "MAP.h"

void __fastcall MapScrollNullCallback(void *sender)
{
}

UI_2D::UI_2D(VAPI *api, void *cookie)
{
    g_uiApi = api;
    m_api = api;
    g_uiApi2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    g_sound = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    g_uiDispatch = (VAPI_DISPATCH_OBJECT *)m_api->GetCoreInterface(-1);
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

CButton *UI_2D::CreateButton(int id, RECT *rect, int state, int flags, UI_NOTIFY callback, dword user)
{
    CButton *button = new CButton((API2D *)m_owner);
    if (!button)
        return 0;
    if (!button->Setup((dword)id, rect, (dword)state, (dword)flags, callback, user))
    {
        static_cast<CControl *>(button)->~CControl();
        operator delete(button);
        return 0;
    }
    m_widgets[m_widgetCount] = button;
    m_widgets[m_widgetCount]->m_type = 0;
    ++m_widgetCount;
    return button;
}

CEdit *UI_2D::CreateTextPanel(int id, RECT *rect, FONT *font, const char *fontName, int fontSize, int surface,
                              UI_NOTIFY callback, dword user)
{
    CEdit *panel = new CEdit;
    if (!panel)
        return 0;
    panel->m_font = font;
    if (!panel->Setup((dword)id, rect, fontName, fontSize, (dword)surface, callback, user))
    {
        static_cast<CControl *>(panel)->~CControl();
        operator delete(panel);
        return 0;
    }
    m_widgets[m_widgetCount] = panel;
    m_widgets[m_widgetCount]->m_type = 2;
    ++m_widgetCount;
    return panel;
}

CScrollBar *UI_2D::CreateEditBox(int id, RECT *rect, int pageSize, UI_NOTIFY callback, dword user)
{
    CScrollBar *scroll = new CScrollBar;
    if (!scroll)
        return 0;
    scroll->m_flags |= 0x10;
    if (!scroll->Setup(id, rect, pageSize, callback, user))
    {
        scroll->Reset();
        operator delete(scroll);
        return 0;
    }
    m_widgets[m_widgetCount] = scroll;
    m_widgets[m_widgetCount]->m_type = 1;
    ++m_widgetCount;
    return scroll;
}

void UI_2D::AttachEditBoxButtons(CScrollBar *edit, RECT *upRect, RECT *downRect, int state, int flags)
{
    if (!edit)
        return;

    int widgetCount = m_widgetCount;
    int i;
    for (i = 0; i < widgetCount; ++i)
    {
        if (m_widgets[i] == edit)
            break;
    }
    if (i == widgetCount)
        return;

    int buttonFlags = flags | 0x10;

    CButton *up = 0;
    CButton *createdUp = new CButton((API2D *)m_owner);
    if (!createdUp)
    {
        up = 0;
    }
    else
    {
        if (!createdUp->Setup(0, upRect, (dword)state, (dword)buttonFlags, (UI_NOTIFY)MapScrollNullCallback,
                              (dword)edit))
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
    if (up)
    {
        up->SetWidth(60);
    }

    CButton *down = 0;
    CButton *createdDown = new CButton((API2D *)m_owner);
    if (!createdDown)
    {
        down = 0;
    }
    else
    {
        if (!createdDown->Setup(1, downRect, (dword)state, (dword)buttonFlags, (UI_NOTIFY)MapScrollNullCallback,
                                (dword)edit))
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
    if (down)
    {
        down->SetWidth(60);
    }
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
    int widgetCount = m_widgetCount;
    for (int i = 0; i < widgetCount; ++i)
    {
        m_widgets[i]->m_result = 0;
        m_widgets[i]->Update();
        widgetCount = m_widgetCount;
    }
    m_closeFlag = 0;
    return widgetCount;
}

int UI_2D::SetModal(int mode)
{
    POINT point;
    point.x = 3000;
    point.y = 3000;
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
            int widgetCount = m_widgetCount;
            for (int i = 0; i < widgetCount; ++i)
            {
                m_widgets[i]->m_result = 0;
                m_widgets[i]->Update();
                widgetCount = m_widgetCount;
            }
            m_closeFlag = 0;
        }
    }
    m_modal = mode;
    return ProcessEvent(&point, 512, 3000, 3000);
}

int UI_2D::ProcessEvent(POINT *point, int event, int wParam, int lParam)
{
    if (m_widgetCount <= 0)
        return 1;
    if (m_modal)
        return 1;

    POINT localPt;
    localPt.x = point->x;
    localPt.y = point->y;
    localPt.x -= m_viewportX;
    localPt.y -= m_viewportY;

    if (m_closeFlag)
    {
        if (m_callback)
            m_callback(this, 0);
        int widgetCount = m_widgetCount;
        for (int i = 0; i < widgetCount; ++i)
        {
            m_widgets[i]->m_result = 0;
            m_widgets[i]->Update();
            widgetCount = m_widgetCount;
        }
        m_closeFlag = 0;
    }

    switch ((unsigned int)event)
    {
        case WM_KEYDOWN:
        {
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPt, 0x100, wParam, lParam);
            if (wParam == 9)
            {
                int widgetCount = m_widgetCount;
                int step = 0;
                if (widgetCount >= 0)
                {
                    for (; step <= widgetCount && widgetCount >= 0; ++step)
                    {
                        int next = m_active + step + 1;
                        if (next >= widgetCount)
                            next -= widgetCount;
                        CControl *widget = m_widgets[next];
                        if (widget->m_type == 2 && widget->m_inputActive != 0)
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
        case WM_PAINT:
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&localPt, WM_PAINT, wParam, lParam);
            break;
        }
        case WM_CHAR:
        {
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPt, 0x102, wParam, lParam);
            break;
        }
        case WM_TIMER:
        {
            if (m_active >= 0 && (m_widgets[m_active]->m_flags & 0x10))
                m_widgets[m_active]->ProcessMessage((int *)&localPt, 0x113, wParam, lParam);
            break;
        }
        case WM_MOUSEMOVE:
        {
            if (m_moveX != localPt.x || m_moveY != localPt.y)
            {
                if (m_active < 0 || m_widgets[m_active]->m_type == 2)
                {
                    for (int i = 0; i < m_widgetCount; ++i)
                        m_widgets[i]->ProcessMessage((int *)&localPt, 512, wParam, lParam);
                }
                else
                {
                    m_widgets[m_active]->ProcessMessage((int *)&localPt, 512, wParam, lParam);
                }
                m_moveX = localPt.x;
                m_moveY = localPt.y;
            }
            break;
        }
        default:
        {
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPt, event, wParam, lParam);
            break;
        }
        case WM_RBUTTONDOWN:
        {
            for (int i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&localPt, 516, wParam, lParam);
            break;
        }
        case WM_LBUTTONUP:
        {
            m_mouseDown = 0;
            if (m_active < 0)
            {
                for (int i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->ProcessMessage((int *)&localPt, 514, wParam, lParam);
            }
            else
            {
                m_widgets[m_active]->ProcessMessage((int *)&localPt, 514, wParam, lParam);
                if (m_widgets[m_active]->m_type != 2)
                    m_active = -1;
            }
            break;
        }
        case WM_LBUTTONDOWN:
        {
            m_mouseDown = 1;
            for (int i = 0; i < m_widgetCount; ++i)
            {
                if (m_widgets[i]->ProcessMessage((int *)&localPt, 513, wParam, lParam))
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
    }

    m_drawPos = localPt;
    return 1;
}
