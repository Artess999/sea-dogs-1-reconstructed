#include "MENU_helpers.h"

// MenuUiManager methods (reference 0x100124A0..0x10012820).  Kept in a
// separate TU from GetMenuCursorPos so /Ob2 does not inline the cursor helper.

// 0x100124A0
MenuUiManager::MenuUiManager()
{
    count = 0;
    active = -1;
    pressed = -1;
    redrawAll = 0;
}

MenuUiManager::~MenuUiManager()
{
}

// 0x100124C0
void MenuUiManager::Add(MenuControl *widget)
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
    reinterpret_cast<MenuWindowBase *>(widget)->Show();
    active = 0;
    pressed = 0;
}

// 0x10012540
int MenuUiManager::Remove(MenuControl *widget)
{
    if (widget)
    {
        MenuWindowBase *w = reinterpret_cast<MenuWindowBase *>(widget);
        if (w->Activate())
        {
            for (int i = 0; i < count; ++i)
            {
                if (widgets[i] == widget)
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
    }
    int result = count;
    if (result > 0)
    {
        int i = 0;
        do
        {
            reinterpret_cast<MenuWindowBase *>(widgets[i])->m_refresh = 1;
            ++i;
        } while (--result);
    }
    return result;
}

// 0x100125C0
int MenuUiManager::Update()
{
    if (count <= 0)
        return 1;
    POINT pt;
    GetMenuCursorPos(&pt);
    for (int i = 0; i < count; ++i)
    {
        MenuWindowBase *w = reinterpret_cast<MenuWindowBase *>(widgets[i]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt))
        {
            if (i >= 0)
                reinterpret_cast<MenuWindowBase *>(widgets[i])->Input(15, 0, 0);
            break;
        }
    }
    for (int j = count - 1; j >= 0; --j)
    {
        if (redrawAll)
            reinterpret_cast<MenuWindowBase *>(widgets[j])->m_redraw = 1;
        reinterpret_cast<MenuWindowBase *>(widgets[j])->Update();
    }
    redrawAll = 0;
    return 1;
}

// 0x100126A0
int MenuUiManager::MouseMove(int delta)
{
    if (count <= 0)
        return 1;
    POINT pt;
    GetMenuCursorPos(&pt);
    int target = 0;
    for (;;)
    {
        if (target >= count)
        {
            target = -1;
            break;
        }
        MenuWindowBase *w = reinterpret_cast<MenuWindowBase *>(widgets[target]);
        RECT rc = w->m_screenRect;
        OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
        if (PtInRect(&rc, pt) || reinterpret_cast<MenuWindowBase *>(widgets[target])->m_modal)
            break;
        ++target;
    }
    if (active >= 0)
        target = active;
    if (active < 0 && pressed >= 0)
        target = pressed;
    if (target >= 0)
    {
        reinterpret_cast<MenuWindowBase *>(widgets[target])->MouseMove(delta);
    }
    return 1;
}

// 0x10012770
int MenuUiManager::Notify(int message)
{
    int n = count;
    for (int i = n - 1; i >= 0; --i)
    {
        MenuWindowBase *w = reinterpret_cast<MenuWindowBase *>(widgets[i]);
        w->OnNotify((void *)message);
    }
    return 1;
}

// 0x100127B0
void MenuUiManager::BringToFront(int index)
{
    if (index < 0)
        return;
    if (index >= count)
        return;
    if (reinterpret_cast<MenuWindowBase *>(widgets[0])->m_modal)
        return;
    MenuControl *target = widgets[index];
    if (!reinterpret_cast<MenuWindowBase *>(target)->unk_054)
        return;
    for (int i = 0; i < count; ++i)
    {
        if (widgets[i] == target)
        {
            for (int j = i - 1; j >= 0; --j)
                widgets[j + 1] = widgets[j];
            widgets[0] = target;
            return;
        }
    }
    active = 0;
    pressed = 0;
}

// 0x10012820
int MenuUiManager::Dispatch(int event, int wParam, int lParam)
{
    if (count <= 0)
        return 1;
    if (event == WM_LBUTTONDOWN)
        pressed = -1;
    POINT pt;
    GetMenuCursorPos(&pt);
    int index = 0;
    int hit;
    if (count > 0)
    {
        for (;;)
        {
            if (index >= count)
            {
                index = -1;
                break;
            }
            MenuWindowBase *w = reinterpret_cast<MenuWindowBase *>(widgets[index]);
            RECT rc = w->m_screenRect;
            OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
            if (PtInRect(&rc, pt) || reinterpret_cast<MenuWindowBase *>(widgets[index])->m_modal)
                break;
            ++index;
        }
        hit = index;
    }
    else
    {
        hit = -1;
    }
    if (active >= 0)
        hit = active;
    if (active < 0 && pressed >= 0 && event != WM_MOUSEMOVE)
        hit = pressed;
    if (reinterpret_cast<MenuWindowBase *>(widgets[0])->m_modal && hit != 0)
        return 1;
    if (hit >= 0)
        reinterpret_cast<MenuWindowBase *>(widgets[hit])->Input(event, wParam, lParam);
    switch (event)
    {
        case WM_LBUTTONDOWN:
        {
            GetMenuCursorPos(&pt);
            index = 0;
            for (;;)
            {
                if (index >= count)
                {
                    index = -1;
                    break;
                }
                MenuWindowBase *w = reinterpret_cast<MenuWindowBase *>(widgets[index]);
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
                if (PtInRect(&rc, pt) || reinterpret_cast<MenuWindowBase *>(widgets[index])->m_modal)
                    break;
                ++index;
            }
            BringToFront(index);
            GetMenuCursorPos(&pt);
            index = 0;
            for (;;)
            {
                if (index >= count)
                {
                    index = -1;
                    break;
                }
                MenuWindowBase *w = reinterpret_cast<MenuWindowBase *>(widgets[index]);
                RECT rc = w->m_screenRect;
                OffsetRect(&rc, (int)w->m_offsetX, (int)w->m_offsetY);
                if (PtInRect(&rc, pt) || reinterpret_cast<MenuWindowBase *>(widgets[index])->m_modal)
                    break;
                ++index;
            }
            active = index;
            break;
        }
        case WM_LBUTTONUP:
        {
            pressed = active;
            active = -1;
            return 1;
        }
    }
    return 1;
}
