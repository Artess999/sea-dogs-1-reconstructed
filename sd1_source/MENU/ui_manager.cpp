#include "MENU_helpers.h"

// UI_MANAGER methods (reference 0x100124A0..0x10012820).  Kept in a
// separate TU from GetMenuCursorPos so /Ob2 does not inline the cursor helper.

// 0x100124A0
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

// 0x100124C0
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
    reinterpret_cast<UI_WINDOW_BASE *>(widget)->Show();
    m_active = 0;
    m_pressed = 0;
}

// 0x10012540
int UI_MANAGER::Remove(void *widget)
{
    if (widget)
    {
        UI_WINDOW_BASE *w = reinterpret_cast<UI_WINDOW_BASE *>(widget);
        if (w->Activate())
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
    }
    int result = m_count;
    if (result > 0)
    {
        int i = 0;
        do
        {
            reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[i])->m_refresh = 1;
            ++i;
        } while (--result);
    }
    return result;
}

// 0x100125C0
int UI_MANAGER::Update()
{
    if (m_count <= 0)
        return 1;
    POINT pt;
    GetMenuCursorPos(&pt);
    for (int i = 0; i < m_count; ++i)
    {
        UI_WINDOW_BASE *w = reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[i]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt))
        {
            if (i >= 0)
                reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[i])->Input(15, 0, 0);
            break;
        }
    }
    for (int j = m_count - 1; j >= 0; --j)
    {
        if (m_redrawAll)
            reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[j])->m_redraw = 1;
        reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[j])->Update();
    }
    m_redrawAll = 0;
    return 1;
}

// 0x100126A0
int UI_MANAGER::MouseMove(int delta)
{
    if (m_count <= 0)
        return 1;
    POINT pt;
    GetMenuCursorPos(&pt);
    int target = 0;
    for (;;)
    {
        if (target >= m_count)
        {
            target = -1;
            break;
        }
        UI_WINDOW_BASE *w = reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[target]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt) || reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[target])->m_modal)
            break;
        ++target;
    }
    if (m_active >= 0)
        target = m_active;
    if (m_active < 0 && m_pressed >= 0)
        target = m_pressed;
    if (target >= 0)
    {
        reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[target])->MouseMove(delta);
    }
    return 1;
}

// 0x10012770
int UI_MANAGER::Notify(void *message)
{
    int n = m_count;
    for (int i = n - 1; i >= 0; --i)
    {
        UI_WINDOW_BASE *w = reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[i]);
        w->OnNotify(message);
    }
    return 1;
}

// 0x100127B0
void UI_MANAGER::BringToFront(int index)
{
    if (index < 0)
        return;
    if (index >= m_count)
        return;
    if (reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[0])->m_modal)
        return;
    void *target = m_widgets[index];
    if (!reinterpret_cast<UI_WINDOW_BASE *>(target)->m_canBringToFront)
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

// 0x10012820
int UI_MANAGER::Dispatch(int event, int wParam, int lParam)
{
    if (m_count <= 0)
        return 1;
    if (event == WM_LBUTTONDOWN)
        m_pressed = -1;
    POINT pt;
    GetMenuCursorPos(&pt);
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
            UI_WINDOW_BASE *w = reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[index]);
            RECT rc = w->m_screenRect;
            OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
            if (PtInRect(&rc, pt) || reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[index])->m_modal)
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
    if (reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[0])->m_modal && hit != 0)
        return 1;
    if (hit >= 0)
        reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[hit])->Input(event, wParam, lParam);
    switch (event)
    {
        case WM_LBUTTONDOWN:
        {
            GetMenuCursorPos(&pt);
            index = 0;
            for (;;)
            {
                if (index >= m_count)
                {
                    index = -1;
                    break;
                }
                UI_WINDOW_BASE *w = reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[index]);
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
                if (PtInRect(&rc, pt) || reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[index])->m_modal)
                    break;
                ++index;
            }
            BringToFront(index);
            GetMenuCursorPos(&pt);
            index = 0;
            for (;;)
            {
                if (index >= m_count)
                {
                    index = -1;
                    break;
                }
                UI_WINDOW_BASE *w = reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[index]);
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
                if (PtInRect(&rc, pt) || reinterpret_cast<UI_WINDOW_BASE *>(m_widgets[index])->m_modal)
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
