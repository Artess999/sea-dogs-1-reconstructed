#include <windows.h>
#include "MENU.h"
#include "MENU_2d.h"

// Kept out of path_2d.cpp so /Ob2 does not inline CControl::~CControl
// into the widget creation failure paths; the reference calls it out of line.

// 0x1000FEE0
CButton *UI_2D::CreateButton(int id, RECT *rc, int state, int flags, UI_NOTIFY callback, dword user)
{
    CButton *w = new CButton((API2D *)m_owner);
    if (!w)
        return 0;
    if (!w->Setup((dword)id, rc, (dword)state, (dword)flags, (UI_NOTIFY)callback, (dword)user))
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

// 0x1000FF80
CEdit *UI_2D::CreateTextPanel(int id, RECT *rc, FONT *font, const char *fontName, int fontSize, int surface,
                              UI_NOTIFY callback, dword user)
{
    CEdit *w = new CEdit;
    if (!w)
        return 0;
    w->m_font = font;
    if (!w->Setup((dword)id, rc, fontName, fontSize, (dword)surface, (UI_NOTIFY)callback, (dword)user))
    {
        static_cast<CControl *>(w)->~CControl();
        operator delete(w);
        return 0;
    }
    m_widgets[m_widgetCount] = w;
    m_widgets[m_widgetCount]->m_type = 2;
    ++m_widgetCount;
    return w;
}

// 0x10010020
CScrollBar *UI_2D::CreateEditBox(int id, RECT *rc, int pageSize, UI_NOTIFY callback, dword user)
{
    CScrollBar *w = new CScrollBar;
    if (!w)
        return 0;
    w->m_flags |= 0x10;
    if (!w->Setup(id, rc, pageSize, (UI_NOTIFY)callback, (dword)user))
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
void UI_2D::AttachEditBoxButtons(CScrollBar *edit, RECT *rc1, RECT *rc2, int state, int baseFlags)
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

    CButton *up = 0;
    CButton *createdUp = new CButton((API2D *)m_owner);
    if (!createdUp)
    {
        up = 0;
    }
    else
    {
        if (!createdUp->Setup(0, rc1, state, flags, (UI_NOTIFY)MenuEmptyCallback, (dword)edit))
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
        if (!createdDown->Setup(1, rc2, state, flags, (UI_NOTIFY)MenuEmptyCallback, (dword)edit))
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
