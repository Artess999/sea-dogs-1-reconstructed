#include <windows.h>
#include "sound_api.h"
#include "api2d.h"
#include <stdio.h>
#include <string.h>
#include "STATUS.h"
#include "ui_2d.h"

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

void STATUS_UI_MANAGER::Add(UI_PANEL *panel)
{
    if (panel)
    {
        int i;
        for (i = 0; i < m_count; ++i)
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

dword STATUS_UI_MANAGER::Realize()
{
    if (m_count <= 0)
        return 1;
    POINT point;
    GetCursorPoint(&point);
    int hovered = -1;
    int i;
    for (i = 0; i < m_count; ++i)
    {
        UI_PANEL *widget = m_widgets[i];
        RECT rect = widget->m_screenRect;
        OffsetRect(&rect, widget->m_offsetX, widget->m_offsetY);
        if (PtInRect(&rect, point))
        {
            hovered = i;
            break;
        }
    }
    if (hovered >= 0)
        m_widgets[hovered]->ProcessMessage(WM_PAINT, 0, 0);
    for (i = m_count - 1; i >= 0; --i)
    {
        if (m_modal)
            m_widgets[i]->m_redraw = 1;
        m_widgets[i]->Realize();
    }
    m_modal = 0;
    return 1;
}

dword STATUS_UI_MANAGER::Execute(dword delta)
{
    if (m_count <= 0)
        return 1;
    POINT point;
    GetCursorPoint(&point);
    int hit = 0;
    for (;;)
    {
        if (hit >= m_count)
        {
            hit = -1;
            break;
        }
        RECT rect = m_widgets[hit]->m_screenRect;
        OffsetRect(&rect, m_widgets[hit]->m_offsetX, m_widgets[hit]->m_offsetY);
        if (PtInRect(&rect, point) || m_widgets[hit]->m_modal)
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

dword STATUS_UI_MANAGER::Broadcast(dword msg)
{
    int i;
    for (i = m_count - 1; i >= 0; --i)
        m_widgets[i]->ProcessMessage((LPBYTE)msg);
    return 1;
}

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

dword STATUS_UI_MANAGER::Dispatch(dword iMsg, dword wParam, dword lParam)
{
    if (m_count <= 0)
        return 1;
    if (iMsg == WM_LBUTTONDOWN)
        m_prevHover = -1;
    POINT point;
    GetCursorPoint(&point);
    int i = 0;
    int index;
    for (;;)
    {
        if (i >= m_count)
        {
            index = -1;
            break;
        }
        UI_PANEL *widget = m_widgets[i];
        RECT rect = widget->m_screenRect;
        OffsetRect(&rect, widget->m_offsetX, widget->m_offsetY);
        if (PtInRect(&rect, point) || m_widgets[i]->m_modal)
        {
            index = i;
            break;
        }
        ++i;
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
            GetCursorPoint(&point);
            index = 0;
            for (;;)
            {
                if (index >= m_count)
                {
                    index = -1;
                    break;
                }
                UI_PANEL *widget = m_widgets[index];
                RECT rect = widget->m_screenRect;
                OffsetRect(&rect, widget->m_offsetX, widget->m_offsetY);
                if (PtInRect(&rect, point) || m_widgets[index]->m_modal)
                    break;
                ++index;
            }
            BringToFront(index);
            GetCursorPoint(&point);
            index = 0;
            for (;;)
            {
                if (index >= m_count)
                {
                    index = -1;
                    break;
                }
                UI_PANEL *widget = m_widgets[index];
                RECT rect = widget->m_screenRect;
                OffsetRect(&rect, widget->m_offsetX, widget->m_offsetY);
                if (PtInRect(&rect, point) || m_widgets[index]->m_modal)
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

UI_2D::UI_2D(VAPI *api, void *cookie)
{
    g_uiApi = api;
    m_api = api;
    g_uiApi2d = (API2D *)m_api->GetService(m_api->GetLayerId(), 1);
    g_sound = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    g_dispatchUi = (VAPI_DISPATCH_OBJECT *)m_api->GetCoreInterface(-1);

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
        delete button;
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
    CEdit *edit = new CEdit();
    if (!edit)
        return 0;
    edit->m_font = font;
    if (!edit->Setup((dword)id, rect, fontName, fontSize, (dword)surface, callback, user))
    {
        delete edit;
        return 0;
    }
    m_widgets[m_widgetCount] = edit;
    m_widgets[m_widgetCount]->m_type = 2;
    ++m_widgetCount;
    return edit;
}

CScroll *UI_2D::CreateCustomControl(dword id, RECT *rect, int pageSize, int orientation, int user)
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

int UI_2D::SelectWidget(CControl *widget)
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
    int widgetCount = m_widgetCount;
    int result = 0;
    if (widgetCount > 0)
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
        } while (result < widgetCount);
    }
    return result;
}

int UI_2D::Reset()
{
    int result = m_modal;
    if (result)
    {
        m_closeFlag = 1;
        return result;
    }
    UI_NOTIFY callback = m_callback;
    if (callback)
        callback(this, 0);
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
    if (!mode && m_modal == 1)
    {
        UI_NOTIFY callback = m_callback;
        m_modal = 0;
        if (callback)
            callback(this, 0);
        if (m_modal)
        {
            m_closeFlag = 1;
        }
        else
        {
            callback = m_callback;
            if (callback)
                callback(this, 0);
            for (int i = 0; i < m_widgetCount; ++i)
            {
                m_widgets[i]->m_result = 0;
                m_widgets[i]->Update();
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

    POINT localPoint;
    localPoint.x = point->x;
    localPoint.y = point->y;
    localPoint.x -= m_viewportX;
    localPoint.y -= m_viewportY;

    if (m_closeFlag)
    {
        UI_NOTIFY callback = m_callback;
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
    switch ((unsigned int)event)
    {
        case WM_LBUTTONDOWN:
            m_mouseDown = 1;
            for (i = 0; i < m_widgetCount; ++i)
            {
                if (m_widgets[i]->ProcessMessage((int *)&localPoint, 513, wParam, lParam))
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
                    m_widgets[i]->ProcessMessage((int *)&localPoint, 514, wParam, lParam);
            }
            else
            {
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, 514, wParam, lParam);
                if (m_widgets[m_active]->m_type != 2)
                    m_active = -1;
            }
            break;
        case WM_RBUTTONDOWN:
            for (i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&localPoint, 516, wParam, lParam);
            break;
        case WM_MOUSEMOVE:
            if (m_moveX != localPoint.x || m_moveY != localPoint.y)
            {
                if (m_active < 0 || m_widgets[m_active]->m_type == 2)
                {
                    for (i = 0; i < m_widgetCount; ++i)
                        m_widgets[i]->ProcessMessage((int *)&localPoint, 512, wParam, lParam);
                }
                else
                {
                    m_widgets[m_active]->ProcessMessage((int *)&localPoint, 512, wParam, lParam);
                }
                m_moveX = localPoint.x;
                m_moveY = localPoint.y;
            }
            break;
        case WM_TIMER:
            if (m_active >= 0 && (m_widgets[m_active]->m_flags & 0x10))
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, 275, wParam, lParam);
            break;
        case WM_CHAR:
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, 258, wParam, lParam);
            break;
        case WM_PAINT:
            for (i = 0; i < m_widgetCount; ++i)
                m_widgets[i]->ProcessMessage((int *)&localPoint, WM_PAINT, wParam, lParam);
            break;
        case WM_KEYDOWN:
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, 256, wParam, lParam);
            if (wParam == 9)
            {
                int widgetCount = m_widgetCount;
                int searchOffset = 0;
                if (widgetCount >= 0)
                {
                    for (; searchOffset <= widgetCount && widgetCount >= 0; ++searchOffset)
                    {
                        int nextWidgetIndex = m_active + searchOffset + 1;
                        if (nextWidgetIndex >= widgetCount)
                            nextWidgetIndex -= widgetCount;
                        CControl *widget = m_widgets[nextWidgetIndex];
                        if (widget->m_type == 2 && widget->m_inputActive)
                        {
                            if (m_active >= 0)
                                m_widgets[m_active]->OnNotify();
                            m_active = nextWidgetIndex;
                            break;
                        }
                    }
                }
            }
            break;
        default:
            if (m_active >= 0)
                m_widgets[m_active]->ProcessMessage((int *)&localPoint, event, wParam, lParam);
            break;
    }

    m_drawPos = localPoint;
    return 1;
}
