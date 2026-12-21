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
    m_modal = 0;
    m_count = 0;
    m_hover = -1;
    m_prevHover = -1;
}

STATUS_UI_MANAGER::~STATUS_UI_MANAGER()
{
}

// 0x10013510
void STATUS_UI_MANAGER::Add(UI_PANEL *panel)
{
    if (!panel)
        return;
    int count = m_count;
    int index = -1;
    int i;
    for (i = 0; i < count; ++i)
    {
        if (m_widgets[i] == panel)
        {
            index = i;
            break;
        }
    }
    if (index >= 0)
    {
        for (i = index - 1; i >= 0; --i)
            m_widgets[i + 1] = m_widgets[i];
        m_widgets[0] = panel;
        m_hover = 0;
        m_prevHover = 0;
        return;
    }
    for (i = count - 1; i >= 0; --i)
        m_widgets[i + 1] = m_widgets[i];
    m_widgets[0] = panel;
    m_count = count + 1;
    panel->Start();
    m_hover = 0;
    m_prevHover = 0;
}

// 0x10013590
void STATUS_UI_MANAGER::Remove(UI_PANEL *panel)
{
    if (panel && panel->Stop())
    {
        int count = m_count;
        int index = 0;
        if (count > 0)
        {
            while (m_widgets[index] != panel)
            {
                ++index;
                if (index >= count)
                    break;
            }
            if (index < count)
            {
                m_hover = 0;
                m_prevHover = 0;
                int j = index;
                if (j < m_count)
                {
                    do
                    {
                        ++j;
                        m_widgets[j - 1] = m_widgets[j];
                    } while (j < m_count);
                }
                --m_count;
            }
        }
    }
    int remaining = m_count;
    if (remaining > 0)
    {
        UI_PANEL **widget = m_widgets;
        do
        {
            (*widget)->m_rebuild = 1;
            ++widget;
            --remaining;
        } while (remaining);
    }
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
    for (; hit < m_count; ++hit)
    {
        UI_PANEL *widget = m_widgets[hit];
        RECT rc = widget->m_screenRect;
        OffsetRect(&rc, widget->m_offsetX, widget->m_offsetY);
        if (PtInRect(&rc, pt) || widget->m_modal)
            break;
    }
    if (hit >= m_count)
        hit = -1;
    if (m_hover < 0)
    {
        if (m_prevHover >= 0)
            hit = m_prevHover;
    }
    else
    {
        hit = m_hover;
    }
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
    if (index < 0 || index >= m_count)
        return;
    if (m_widgets[0]->m_modal)
        return;
    UI_PANEL *widget = m_widgets[index];
    if (!widget->m_canBringToFront)
        return;
    int pos = 0;
    int i;
    for (i = 0; i < m_count; ++i)
    {
        if (m_widgets[i] == widget)
        {
            pos = i;
            break;
        }
    }
    if (i >= m_count)
    {
        m_hover = 0;
        m_prevHover = 0;
        return;
    }
    for (i = pos - 1; i >= 0; --i)
        m_widgets[i + 1] = m_widgets[i];
    m_widgets[0] = widget;
}

// 0x10013870
dword STATUS_UI_MANAGER::Dispatch(dword iMsg, dword wParam, dword lParam)
{
    if (m_count <= 0)
        return 1;
    if (iMsg == 0x201)
        m_prevHover = -1;
    POINT pt;
    GetCursorPoint(&pt);
    int hit = 0;
    for (; hit < m_count; ++hit)
    {
        UI_PANEL *widget = m_widgets[hit];
        RECT rc = widget->m_screenRect;
        OffsetRect(&rc, widget->m_offsetX, widget->m_offsetY);
        if (PtInRect(&rc, pt) || widget->m_modal)
            break;
    }
    if (hit >= m_count)
        hit = -1;
    int target = hit;
    if (m_hover >= 0)
        target = m_hover;
    else if (m_prevHover >= 0 && iMsg != 0x200)
        target = m_prevHover;

    if (m_widgets[0]->m_modal)
    {
        if (target != 0)
            return 1;
    }
    else if (target < 0)
    {
        // no widget under the cursor
    }

    if (target >= 0)
        m_widgets[target]->ProcessMessage(iMsg, wParam, lParam);

    if (iMsg == 0x201)
    {
        GetCursorPoint(&pt);
        int frontHit = 0;
        for (; frontHit < m_count; ++frontHit)
        {
            UI_PANEL *widget = m_widgets[frontHit];
            RECT rc = widget->m_screenRect;
            OffsetRect(&rc, widget->m_offsetX, widget->m_offsetY);
            if (PtInRect(&rc, pt) || widget->m_modal)
                break;
        }
        if (frontHit >= m_count)
            frontHit = -1;
        BringToFront(frontHit);
        GetCursorPoint(&pt);
        int hoverHit = 0;
        for (; hoverHit < m_count; ++hoverHit)
        {
            UI_PANEL *widget = m_widgets[hoverHit];
            RECT rc = widget->m_screenRect;
            OffsetRect(&rc, widget->m_offsetX, widget->m_offsetY);
            if (PtInRect(&rc, pt) || widget->m_modal)
                break;
        }
        if (hoverHit >= m_count)
            hoverHit = -1;
        m_hover = hoverHit;
        return 1;
    }
    if (iMsg == 0x202)
    {
        int oldHover = m_hover;
        m_hover = -1;
        m_prevHover = oldHover;
        return 1;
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
    g_uiApi2d = (API2D *)api->GetService(api->GetLayerId(), 1);
    g_sound = (SOUND_API *)api->GetService(api->GetLayerId(), 3);
    g_dispatchUi = (VAPI_DISPATCH_OBJECT *)api->GetCoreInterface((dword)-1);

    m_hover = -1;
    m_widgetCount = 0;
    m_pressed = 0;
    m_modal = 0;
    m_paused = 0;
    m_mouseX = 0;
    m_mouseY = 0;
    m_user = cookie;
}

// 0x100111F0
void STATUS_UI_WRAPPER::SetMousePosition(dword x, dword y)
{
    m_mouseX = (int)x;
    m_mouseY = (int)y;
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
    m_hover = -1;
    m_widgetCount = 0;
    m_pressed = 0;
}

// 0x10011210
CButton *STATUS_UI_WRAPPER::CreateButton(dword id, RECT *rect, int state, int flags, dword callback, dword user)
{
    CButton *button = new CButton((API2D *)unk_004);
    if (!button)
        return 0;
    if (!button->Setup(id, rect, state, flags, callback, user))
    {
        button->~CButton();
        delete button;
        return 0;
    }
    int index = m_widgetCount;
    m_widgets[index] = button;
    m_widgets[index]->m_type = 0;
    m_widgetCount = index + 1;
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
        edit->~CEdit();
        delete edit;
        return 0;
    }
    int index = m_widgetCount;
    m_widgets[index] = edit;
    m_widgets[index]->m_type = 2;
    m_widgetCount = index + 1;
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
        customControl->~CScroll();
        delete customControl;
        return 0;
    }
    int index = m_widgetCount;
    m_widgets[index] = customControl;
    m_widgets[index]->m_type = 1;
    m_widgetCount = index + 1;
    return customControl;
}

// 0x100114F0
int STATUS_UI_WRAPPER::RemoveWidget(CControl *widget)
{
    int hover = m_hover;
    if (hover >= 0)
    {
        CControl *oldWidget = m_widgets[hover];
        if (oldWidget != widget)
        {
            oldWidget->OnNotify();
            m_hover = -1;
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
                if (m_hover == result)
                    return result;
                m_hover = result;
            }
            ++result;
            ++cursor;
        } while (result < count);
    }
    return result;
}

// 0x10011550
dword STATUS_UI_WRAPPER::UpdateAll()
{
    if (m_modal)
    {
        m_paused = 1;
        return (dword)m_modal;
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
    m_paused = 0;
    return (dword)m_widgetCount;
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
            m_paused = 1;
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
            m_paused = 0;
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
    int dx = point->x - m_mouseX;
    int dy = point->y - m_mouseY;
    int i;
    if (m_paused)
    {
        UI_NOTIFY callback = (UI_NOTIFY)m_user;
        if (callback)
            callback(this, 0);
        for (i = 0; i < m_widgetCount; ++i)
        {
            m_widgets[i]->m_result = 0;
            m_widgets[i]->Update();
        }
        m_paused = 0;
    }

    switch (msg)
    {
        case 0x201:
            m_pressed = 1;
            for (i = 0; i < m_widgetCount; ++i)
            {
                if (m_widgets[i]->ProcessMessage(&dx, 513, wParam, lParam))
                {
                    if (m_hover >= 0 && m_hover != i)
                        m_widgets[m_hover]->OnNotify();
                    m_hover = i;
                    if (m_widgets[i]->m_type != 2)
                        break;
                }
            }
            break;
        case 0x202:
            m_pressed = 0;
            if (m_hover >= 0)
            {
                m_widgets[m_hover]->ProcessMessage(&dx, 514, wParam, lParam);
                if (m_widgets[m_hover]->m_type != 2)
                    m_hover = -1;
            }
            else
            {
                for (i = 0; i < m_widgetCount; ++i)
                    m_widgets[i]->ProcessMessage(&dx, 514, wParam, lParam);
            }
            break;
        case 0x204:
            for (i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage(&dx, 516, wParam, lParam);
            break;
        case 512:
            if (m_mouseX != dx || m_mouseY != dy)
            {
                if (m_hover < 0 || m_widgets[m_hover]->m_type == 2)
                {
                    for (i = 0; i < m_widgetCount; ++i)
                        m_widgets[i]->ProcessMessage(&dx, 512, wParam, lParam);
                    m_mouseX = dx;
                    m_mouseY = dy;
                }
                else
                {
                    m_widgets[m_hover]->ProcessMessage(&dx, 512, wParam, lParam);
                    m_mouseX = dx;
                    m_mouseY = dy;
                }
            }
            break;
        case 275:
            if (m_hover >= 0 && (m_widgets[m_hover]->m_flags & 0x10))
                m_widgets[m_hover]->ProcessMessage(&dx, 275, wParam, lParam);
            break;
        case 0x102:
            if (m_hover >= 0)
                m_widgets[m_hover]->ProcessMessage(&dx, 258, wParam, lParam);
            break;
        case 0x0F:
            for (i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage(&dx, 15, wParam, lParam);
            break;
        case 0x100:
            if (m_hover >= 0)
                m_widgets[m_hover]->ProcessMessage(&dx, 256, wParam, lParam);
            if (wParam == 9)
            {
                int count = m_widgetCount;
                if (count >= 0)
                {
                    int searchOffset;
                    for (searchOffset = 0; searchOffset <= count; ++searchOffset)
                    {
                        int idx = m_hover + searchOffset + 1;
                        if (idx >= count)
                            idx -= count;
                        CControl *widget = m_widgets[idx];
                        if (widget->m_type == 2 && widget->m_inputActive)
                        {
                            if (m_hover >= 0)
                                m_widgets[m_hover]->OnNotify();
                            m_hover = idx;
                            break;
                        }
                    }
                }
            }
            break;
        default:
            if (m_hover >= 0)
                m_widgets[m_hover]->ProcessMessage(&dx, msg, wParam, lParam);
            break;
    }
    m_mouseX = dx;
    m_mouseY = dy;
    return 1;
}
