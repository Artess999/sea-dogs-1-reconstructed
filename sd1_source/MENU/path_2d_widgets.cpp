#include <windows.h>
#include "MENU.h"
#include "MENU_2d.h"

CButton *UI_2D::CreateButton(int id, RECT *rect, int state, int flags, UI_NOTIFY callback, dword user)
{
    CButton *button = new CButton((API2D *)m_owner);
    if (!button)
        return 0;
    if (!button->Setup((dword)id, rect, (dword)state, (dword)flags, (UI_NOTIFY)callback, (dword)user))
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
    CEdit *editBox = new CEdit;
    if (!editBox)
        return 0;
    editBox->m_font = font;
    if (!editBox->Setup((dword)id, rect, fontName, fontSize, (dword)surface, (UI_NOTIFY)callback, (dword)user))
    {
        static_cast<CControl *>(editBox)->~CControl();
        operator delete(editBox);
        return 0;
    }
    m_widgets[m_widgetCount] = editBox;
    m_widgets[m_widgetCount]->m_type = 2;
    ++m_widgetCount;
    return editBox;
}

CScrollBar *UI_2D::CreateEditBox(int id, RECT *rect, int pageSize, UI_NOTIFY callback, dword user)
{
    CScrollBar *scrollBar = new CScrollBar;
    if (!scrollBar)
        return 0;
    scrollBar->m_flags |= 0x10;
    if (!scrollBar->Setup(id, rect, pageSize, (UI_NOTIFY)callback, (dword)user))
    {
        scrollBar->Reset();
        operator delete(scrollBar);
        return 0;
    }
    m_widgets[m_widgetCount] = scrollBar;
    m_widgets[m_widgetCount]->m_type = 1;
    ++m_widgetCount;
    return scrollBar;
}

void UI_2D::AttachEditBoxButtons(CScrollBar *edit, RECT *upRect, RECT *downRect, int state, int baseFlags)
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

    int flags = baseFlags | 0x10;

    CButton *up = 0;
    CButton *createdUp = new CButton((API2D *)m_owner);
    if (!createdUp)
    {
        up = 0;
    }
    else
    {
        if (!createdUp->Setup(0, upRect, state, flags, (UI_NOTIFY)MenuEmptyCallback, (dword)edit))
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
        if (!createdDown->Setup(1, downRect, state, flags, (UI_NOTIFY)MenuEmptyCallback, (dword)edit))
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
