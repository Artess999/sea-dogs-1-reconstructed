#include <windows.h>
#include "ui_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "MENU.h"
#include "MENU_path.h"
#include "MENU_menu.h"
#include "MENU_2d.h"
#include "MENU_ui.h"
#include "MENU_font.h"
#include "MENU_helpers.h"
#include "w_messagebox.h"

// ---------------------------------------------------------------------------
// Message box window (vtable 0x1001A258, 0x9B4 bytes).
// ---------------------------------------------------------------------------

// ref 0x10008190
MessageBoxWindow::MessageBoxWindow()
{
    m_2d = 0;
    m_994 = (dword)-1;
}

// ref 0x100081E0
MessageBoxWindow::~MessageBoxWindow()
{
    Menu2D * d = m_2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
    if ((int)m_994 >= 0)
        dword_1001F770->v08(m_994);
}

// ref 0x10008220 (slot 0)
int MessageBoxWindow::Create()
{
    m_2d = new Menu2D(dword_1001F768, 0);
    m_994 = sub_10011AA0(lpFileName->GetKey(aMessagebox, aBackground_3),
                         ReturnedString);
    m_018 = 0;
    m_01C = 0;
    m_2d->SetViewport(0, 0);
    m_screenRect = dword_1001DB90;
    m_008 = sub_10011A70(&m_screenRect);
    m_004 = sub_10011A70(&m_screenRect);
    m_058 = 1;
    lpFileName->GetRect(aMessagebox_0, aFonRect, &m_frameRect,
                        flt_1001F2DC, flt_1001F320);
    m_editControl = (MenuTextPanel *)sub_10006A40(
        aMessagebox_1, aEdittext, m_004, 1, (int)MessageBoxEditNotify,
        (int)this, m_2d);
    sub_100072E0(aMessagebox_2, aLbYes, -1, 0, 0, 15,
                 (int)MessageBoxButtonNotify, (int)this, &m_slots[0], m_2d);
    sub_100072E0(aMessagebox_3, aLbOk_0, -1, 2, 0, 15,
                 (int)MessageBoxButtonNotify, (int)this, &m_slots[2], m_2d);
    sub_100072E0(aMessagebox_4, aLbNo, -1, 1, 0, 15,
                 (int)MessageBoxButtonNotify, (int)this, &m_slots[1], m_2d);
    sub_100072E0(aMessagebox_5, aLbCancel, -1, 3, 0, 15,
                 (int)MessageBoxButtonNotify, (int)this, &m_slots[3], m_2d);
    int result = sub_100072E0(aMessagebox_6, aLbRetry, -1, 4, 0, 15,
                              (int)MessageBoxButtonNotify, (int)this,
                              &m_slots[4], m_2d);
    m_buttonCount = 0;
    return result;
}

// ref 0x10008410 (slot 1)
void MessageBoxWindow::Show()
{
    if (!m_010)
    {
        Create();
        m_010 = 1;
    }
    m_dialogFlags = 0;
    sub_10012060(m_008, m_004, 0, 0, 0);
    m_2d->SetModal(0);
    m_2d->Reset();
    m_038 = 1;
}


// ref 0x10008470 (slot 4)
int MessageBoxWindow::Update()
{
    if (m_03C)
    {
        sub_10012060(m_008, m_004, 0, 0, 0);
        m_2d->Reset();
        m_03C = 0;
        m_038 = 1;
    }
    if (m_038)
    {
        MenuButton * button = (MenuButton *)
            m_slots[m_buttonOrder[m_currentButton]].m_widget;
        button->SetState(1);
        sub_10011FD0(m_008, m_018, m_01C, 0);
    }
    m_038 = 0;
    return 1;
}

// ref 0x10008500 (slot 5)
int MessageBoxWindow::MouseMove(int a2)
{
    POINT pt;
    sub_10011960(&pt);
    m_2d->ProcessEvent(&pt, 275, a2, 0);
    return 1;
}

// ref 0x10008540 (slot 6)
// The reference switch tables at 0x100086D4 (jump targets) and 0x100086E8
// (27-byte case index map, listed as sub_100086E8 in the IDA inventory) are
// compiler-generated data for this switch, not a separate source function.
int MessageBoxWindow::Input(int a2, int a3, int a4)
{
    POINT pt;
    sub_10011960(&pt);
    if (a2 == 256)
    {
        switch (a3)
        {
        case 13:
            if (m_currentButton >= 0)
            {
                MenuButton * button = (MenuButton *)
                    m_slots[m_buttonOrder[m_currentButton]].m_widget;
                button->m_24 = 1;
                button->GetCallback();
            }
            break;
        case 27:
            if (m_dialogFlags & 8)
            {
                MenuButton * button = (MenuButton *)m_slots[3].m_widget;
                button->m_24 = 1;
                button->GetCallback();
            }
            if (m_dialogFlags & 2)
            {
                MenuButton * button = (MenuButton *)m_slots[1].m_widget;
                button->m_24 = 1;
                button->GetCallback();
            }
            break;
        case 37:
        {
            MenuButton * button = (MenuButton *)
                m_slots[m_buttonOrder[m_currentButton]].m_widget;
            button->SetState(0);
            if (m_currentButton > 0)
                m_currentButton = m_currentButton - 1;
            else
                m_currentButton = m_buttonCount - 1;
            button = (MenuButton *)
                m_slots[m_buttonOrder[m_currentButton]].m_widget;
            button->SetState(1);
            break;
        }
        case 39:
        {
            MenuButton * button = (MenuButton *)
                m_slots[m_buttonOrder[m_currentButton]].m_widget;
            button->SetState(0);
            if (m_currentButton < m_buttonCount - 1)
                m_currentButton = m_currentButton + 1;
            else
                m_currentButton = 0;
            button = (MenuButton *)
                m_slots[m_buttonOrder[m_currentButton]].m_widget;
            button->SetState(1);
            break;
        }
        default:
            break;
        }
    }
    m_2d->ProcessEvent(&pt, a2, a3, a4);
    return 1;
}


// ref 0x10008710
int MessageBoxWindow::OpenDialog(int a2, char * source, int a4, int a5,
                                 int callback)
{
    m_callbackData = a4;
    m_buttonCount = 0;
    unk_1001DBA8.Add((MenuControl *)this);
    m_dialogFlags = a5;
    if (m_dialogFlags & 1)
        m_buttonOrder[m_buttonCount++] = 0;
    if (m_dialogFlags & 2)
        m_buttonOrder[m_buttonCount++] = 1;
    if (m_dialogFlags & 4)
        m_buttonOrder[m_buttonCount++] = 2;
    if (m_dialogFlags & 8)
        m_buttonOrder[m_buttonCount++] = 3;
    if (m_dialogFlags & 0x10)
        m_buttonOrder[m_buttonCount++] = 4;

    int x = (int)(flt_1001A284 * flt_1001F2DC -
                  (float)(130 * m_buttonCount - 130) * flt_1001A19C);
    m_currentButton = 0;
    sub_10012060(m_004, a2, 0, 0, 0);
    sub_10012180(m_004, m_994, &m_frameRect, 0);

    ((MenuButton *)m_slots[0].m_widget)->SetActive(0);
    ((MenuButton *)m_slots[2].m_widget)->SetActive(0);
    ((MenuButton *)m_slots[4].m_widget)->SetActive(0);
    ((MenuButton *)m_slots[1].m_widget)->SetActive(0);
    ((MenuButton *)m_slots[3].m_widget)->SetActive(0);

    if (m_dialogFlags & 1)
    {
        MenuButton * button = (MenuButton *)m_slots[0].m_widget;
        button->SetActive(1);
        button->OffsetPosition((int)(x - flt_1001A280),
                               button->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 4)
    {
        MenuButton * button = (MenuButton *)m_slots[2].m_widget;
        button->SetActive(1);
        button->OffsetPosition((int)(x - flt_1001A280),
                               button->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 0x10)
    {
        MenuButton * button = (MenuButton *)m_slots[4].m_widget;
        button->SetActive(1);
        button->OffsetPosition((int)(x - flt_1001A280),
                               button->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 2)
    {
        MenuButton * button = (MenuButton *)m_slots[1].m_widget;
        button->SetActive(1);
        button->OffsetPosition((int)(x - flt_1001A280),
                               button->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 8)
    {
        MenuButton * button = (MenuButton *)m_slots[3].m_widget;
        button->SetActive(1);
        button->OffsetPosition((int)(x - flt_1001A280),
                               button->m_rect.top);
    }

    MenuButton * current = (MenuButton *)
        m_slots[m_buttonOrder[m_currentButton]].m_widget;
    current->SetState(1);
    int result = m_editControl->SetText(source);
    m_03C = 1;
    m_callback = (MENU_BOX_CALLBACK)callback;
    return result;
}

// ref 0x10008A20
int __fastcall MessageBoxButtonNotify(MenuButton * button,
                                      MessageBoxWindow * window)
{
    int state = button->m_20;
    BOOL clicked = button->m_24 == 1;
    button->m_24 = 0;
    if (state == 1)
    {
        int count = window->m_buttonCount;
        if (count > 0)
        {
            int id = button->m_1C;
            for (int i = 0; i < count; ++i)
            {
                if (window->m_buttonOrder[i] == id)
                    window->m_currentButton = i;
            }
        }
    }
    int id = button->m_1C;
    sub_10012060(window->m_008,
                 window->m_slots[id].m_surfaces[state],
                 button->m_rect.left, button->m_rect.top, 1);
    int result = clicked;
    if (clicked)
    {
        switch (id)
        {
        case 0:
            if (window->m_callback)
                window->m_callback(window->m_callbackData, 1);
            result = unk_1001DBA8.Remove((MenuControl *)window);
            break;
        case 1:
            if (window->m_callback)
                window->m_callback(window->m_callbackData, 2);
            result = unk_1001DBA8.Remove((MenuControl *)window);
            break;
        case 2:
            if (window->m_callback)
                window->m_callback(window->m_callbackData, 4);
            result = unk_1001DBA8.Remove((MenuControl *)window);
            break;
        case 3:
            if (window->m_callback)
                window->m_callback(window->m_callbackData, 8);
            result = unk_1001DBA8.Remove((MenuControl *)window);
            break;
        case 4:
            if (window->m_callback)
                window->m_callback(window->m_callbackData, 16);
            result = unk_1001DBA8.Remove((MenuControl *)window);
            break;
        default:
            break;
        }
    }
    window->m_038 = 1;
    return result;
}

// ref 0x10008B40
int __fastcall MessageBoxEditNotify(MenuTextPanel * edit,
                                    MessageBoxWindow * window)
{
    window->m_038 = 1;
    sub_10012240(window->m_008, window->m_004, &edit->m_rect, 0, 0, 0);
    int lineHeight = 0;
    int top = edit->m_rect.top;
    ArgList->MeasureText(edit->m_fontName, edit->m_fontSize, 1, aAbcd_1,
                         0, &lineHeight);
    int yOffset = (int)((edit->m_rect.bottom -
                         edit->m_lineCount * lineHeight -
                         top) * flt_1001A19C);
    char Destination[256];
    for (int i = edit->m_topLine;
         i < edit->m_topLine + edit->m_visibleLines; ++i)
    {
        if (i < edit->m_lineCount)
        {
            TEXT_LINE * line = &edit->m_lines[i];
            strncpy(Destination, line->start, line->count);
            Destination[line->count] = 0;
            int x = (int)((edit->m_rect.left +
                           edit->m_rect.right) * flt_1001A19C);
            int y = top + yOffset +
                    lineHeight * (i - edit->m_topLine);
            MenuDrawText(ArgList, edit->m_fontName, edit->m_fontSize,
                         window->m_008, x, y, 1, 1,
                         edit->m_color, aS_2, Destination);
        }
    }
    return 0;
}
