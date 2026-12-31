#include "MENU_helpers.h"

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
    UI_WINDOW_BASE *widgetBase = static_cast<UI_WINDOW_BASE *>(widget);
    if (!widgetBase)
        return;

    int i;
    for (i = 0; i < m_count; ++i)
    {
        if (m_widgets[i] == widgetBase)
        {
            for (int j = i - 1; j >= 0; --j)
                m_widgets[j + 1] = m_widgets[j];
            m_widgets[0] = widgetBase;
            m_active = 0;
            m_pressed = 0;
            return;
        }
    }
    for (int j = m_count - 1; j >= 0; --j)
        m_widgets[j + 1] = m_widgets[j];
    int old = m_count;
    m_widgets[0] = widgetBase;
    m_count = old + 1;
    widgetBase->Show();
    m_active = 0;
    m_pressed = 0;
}

int UI_MANAGER::Remove(void *widget)
{
    if (widget)
    {
        UI_WINDOW_BASE *window = static_cast<UI_WINDOW_BASE *>(widget);
        if (window->Activate())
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
    }
    int result = m_count;
    if (result > 0)
    {
        int i = 0;
        do
        {
            m_widgets[i]->m_refresh = 1;
            ++i;
        } while (--result);
    }
    return result;
}

int UI_MANAGER::Update()
{
    if (m_count <= 0)
        return 1;
    POINT point;
    GetMenuCursorPos(&point);
    for (int i = 0; i < m_count; ++i)
    {
        UI_WINDOW_BASE *window = m_widgets[i];
        RECT rect = window->m_screenRect;
        OffsetRect(&rect, window->m_offsetX, window->m_offsetY);
        if (PtInRect(&rect, point))
        {
            if (i >= 0)
                m_widgets[i]->Input(15, 0, 0);
            break;
        }
    }
    for (int j = m_count - 1; j >= 0; --j)
    {
        if (m_redrawAll)
            m_widgets[j]->m_redraw = 1;
        m_widgets[j]->Update();
    }
    m_redrawAll = 0;
    return 1;
}

int UI_MANAGER::MouseMove(int delta)
{
    if (m_count <= 0)
        return 1;
    POINT point;
    GetMenuCursorPos(&point);
    int target = 0;
    for (;;)
    {
        if (target >= m_count)
        {
            target = -1;
            break;
        }
        UI_WINDOW_BASE *window = m_widgets[target];
        RECT rect = window->m_screenRect;
        OffsetRect(&rect, window->m_offsetX, window->m_offsetY);
        if (PtInRect(&rect, point) || m_widgets[target]->m_modal)
            break;
        ++target;
    }
    if (m_active >= 0)
        target = m_active;
    if (m_active < 0 && m_pressed >= 0)
        target = m_pressed;
    if (target >= 0)
    {
        m_widgets[target]->MouseMove(delta);
    }
    return 1;
}

int UI_MANAGER::Notify(void *message)
{
    int widgetCount = m_count;
    for (int i = widgetCount - 1; i >= 0; --i)
    {
        UI_WINDOW_BASE *window = m_widgets[i];
        window->OnNotify(message);
    }
    return 1;
}

void UI_MANAGER::BringToFront(int index)
{
    if (index < 0)
        return;
    if (index >= m_count)
        return;
    if (m_widgets[0]->m_modal)
        return;
    UI_WINDOW_BASE *target = m_widgets[index];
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
    m_active = 0;
    m_pressed = 0;
}

int UI_MANAGER::Dispatch(int event, int wParam, int lParam)
{
    if (m_count <= 0)
        return 1;
    if (event == WM_LBUTTONDOWN)
        m_pressed = -1;
    POINT point;
    GetMenuCursorPos(&point);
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
            UI_WINDOW_BASE *window = m_widgets[index];
            RECT rect = window->m_screenRect;
            OffsetRect(&rect, window->m_offsetX, window->m_offsetY);
            if (PtInRect(&rect, point) || m_widgets[index]->m_modal)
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
    if (m_widgets[0]->m_modal && hit != 0)
        return 1;
    if (hit >= 0)
        m_widgets[hit]->Input(event, wParam, lParam);
    switch (event)
    {
        case WM_LBUTTONDOWN:
        {
            GetMenuCursorPos(&point);
            index = 0;
            for (;;)
            {
                if (index >= m_count)
                {
                    index = -1;
                    break;
                }
                UI_WINDOW_BASE *window = m_widgets[index];
                RECT rect = window->m_screenRect;
                OffsetRect(&rect, window->m_offsetX, window->m_offsetY);
                if (PtInRect(&rect, point) || m_widgets[index]->m_modal)
                    break;
                ++index;
            }
            BringToFront(index);
            GetMenuCursorPos(&point);
            index = 0;
            for (;;)
            {
                if (index >= m_count)
                {
                    index = -1;
                    break;
                }
                UI_WINDOW_BASE *window = m_widgets[index];
                RECT rect = window->m_screenRect;
                OffsetRect(&rect, window->m_offsetX, window->m_offsetY);
                if (PtInRect(&rect, point) || m_widgets[index]->m_modal)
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
            return 1;
        }
    }
    return 1;
}
