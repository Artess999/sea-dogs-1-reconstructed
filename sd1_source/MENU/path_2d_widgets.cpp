#include <windows.h>
#include "MENU.h"
#include "MENU_2d.h"

// Kept out of path_2d.cpp so /Ob2 does not inline MenuControl::~MenuControl
// into the widget creation failure paths; the reference calls it out of line.

// 0x1000FEE0
MenuButton *Menu2D::CreateButton(int id, RECT *rc, int state, int flags, int callback, int user)
{
    MenuButton *w = new MenuButton(m_owner);
    if (!w)
        return 0;
    if (!w->Setup(id, rc, state, flags, callback, user))
    {
        static_cast<MenuControl *>(w)->~MenuControl();
        operator delete(w);
        return 0;
    }
    m_widgets[m_widgetCount] = w;
    m_widgets[m_widgetCount]->m_type = 0;
    ++m_widgetCount;
    return w;
}

// 0x1000FF80
MenuTextPanel *Menu2D::CreateTextPanel(int id, RECT *rc, MenuFont *font, const char *fontName, int fontSize,
                                       int surface, int callback, int user)
{
    MenuTextPanel *w = new MenuTextPanel;
    if (!w)
        return 0;
    w->m_font = font;
    if (!w->Setup(id, rc, fontName, fontSize, surface, callback, user))
    {
        static_cast<MenuControl *>(w)->~MenuControl();
        operator delete(w);
        return 0;
    }
    m_widgets[m_widgetCount] = w;
    m_widgets[m_widgetCount]->m_type = 2;
    ++m_widgetCount;
    return w;
}

// 0x10010020
MenuEditBox *Menu2D::CreateEditBox(int id, RECT *rc, int pageSize, int callback, int user)
{
    MenuEditBox *w = new MenuEditBox;
    if (!w)
        return 0;
    w->m_flags |= 0x10;
    if (!w->Setup(id, rc, pageSize, callback, user))
    {
        w->Reset();
        operator delete(w);
        return 0;
    }
    m_widgets[m_widgetCount] = w;
    m_widgets[m_widgetCount]->m_type = 1;
    ++m_widgetCount;
    return w;
}

// 0x100100C0
void Menu2D::AttachEditBoxButtons(MenuEditBox *edit, RECT *rc1, RECT *rc2, int state, int baseFlags)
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

    int flags = baseFlags | 0x10;

    MenuButton *up = 0;
    MenuButton *createdUp = new MenuButton(m_owner);
    if (!createdUp)
    {
        up = 0;
    }
    else
    {
        if (!createdUp->Setup(0, rc1, state, flags, (int)MenuEmptyCallback, (int)edit))
        {
            static_cast<MenuControl *>(createdUp)->~MenuControl();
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

    MenuButton *down = 0;
    MenuButton *createdDown = new MenuButton(m_owner);
    if (!createdDown)
    {
        down = 0;
    }
    else
    {
        if (!createdDown->Setup(1, rc2, state, flags, (int)MenuEmptyCallback, (int)edit))
        {
            static_cast<MenuControl *>(createdDown)->~MenuControl();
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
