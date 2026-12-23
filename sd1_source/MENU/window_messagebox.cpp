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
    m_ui2d = 0;
    m_backgroundImage = (dword)-1;
}

// ref 0x100081E0
MessageBoxWindow::~MessageBoxWindow()
{
    Menu2D *d = m_ui2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
    if ((int)m_backgroundImage >= 0)
        g_api2d->ReleaseSprite(m_backgroundImage);
}

// ref 0x10008220 (slot 0)
void MessageBoxWindow::Create()
{
    m_ui2d = new Menu2D(g_vapi, 0);
    m_backgroundImage = LoadImageUncached(g_menuPath->GetKey(g_strMessageBox, g_strBackground_5), g_pathPrefix);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);
    m_screenRect = g_screenRect;
    m_screenSurface = CreateTrackedSurface(&m_screenRect);
    m_backgroundSurface = CreateTrackedSurface(&m_screenRect);
    m_modal = 1;
    g_menuPath->GetRect(g_strMessageBox_2, g_strFonRect, &m_frameRect, g_uiScaleX, g_uiScaleY);
    m_editControl = (MenuTextPanel *)CreateLayoutTextPanel(g_strMessageBox_3, g_strEditText, m_backgroundSurface, 1,
                                                           (int)MessageBoxEditNotify, (int)this, m_ui2d);
    CreateLayoutButton(g_strMessageBox_4, g_strLbYes, -1, 0, 0, 15, (int)MessageBoxButtonNotify, (int)this, &m_slots[0],
                       m_ui2d);
    CreateLayoutButton(g_strMessageBox_5, g_strLbOk_2, -1, 2, 0, 15, (int)MessageBoxButtonNotify, (int)this,
                       &m_slots[2], m_ui2d);
    CreateLayoutButton(g_strMessageBox_6, g_strLbNo, -1, 1, 0, 15, (int)MessageBoxButtonNotify, (int)this, &m_slots[1],
                       m_ui2d);
    CreateLayoutButton(g_strMessageBox_7, g_strLbCancel, -1, 3, 0, 15, (int)MessageBoxButtonNotify, (int)this,
                       &m_slots[3], m_ui2d);
    CreateLayoutButton(g_strMessageBox_8, g_strLbRetry, -1, 4, 0, 15, (int)MessageBoxButtonNotify, (int)this,
                       &m_slots[4], m_ui2d);
    m_buttonCount = 0;
}

// ref 0x10008410 (slot 1)
void MessageBoxWindow::Show()
{
    if (!m_created)
    {
        Create();
        m_created = 1;
    }
    m_dialogFlags = 0;
    DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
    m_ui2d->SetModal(0);
    m_ui2d->Reset();
    m_redraw = 1;
}

// ref 0x10008470 (slot 4)
int MessageBoxWindow::Update()
{
    if (m_refresh)
    {
        DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
        m_ui2d->Reset();
        m_refresh = 0;
        m_redraw = 1;
    }
    if (m_redraw)
    {
        MenuButton *button = (MenuButton *)m_slots[m_buttonOrder[m_currentButton]].m_widget;
        button->SetState(1);
        DrawSurfaceAt(m_screenSurface, m_offsetX, m_offsetY, 0);
    }
    m_redraw = 0;
    return 1;
}

// ref 0x10008500 (slot 5)
int MessageBoxWindow::MouseMove(int delta)
{
    POINT pt;
    GetMenuCursorPos(&pt);
    m_ui2d->ProcessEvent(&pt, 275, delta, 0);
    return 1;
}

// ref 0x10008540 (slot 6)
// The reference switch tables at 0x100086D4 (jump targets) and 0x100086E8
// (27-byte case index map, listed as sub_100086E8 in the IDA inventory) are
// compiler-generated data for this switch, not a separate source function.
int MessageBoxWindow::Input(int msg, int wParam, int lParam)
{
    POINT pt;
    GetMenuCursorPos(&pt);
    if (msg == WM_KEYDOWN)
    {
        switch (wParam)
        {
            case VK_RETURN:
                if (m_currentButton >= 0)
                {
                    MenuButton *button = (MenuButton *)m_slots[m_buttonOrder[m_currentButton]].m_widget;
                    button->m_clickCode = 1;
                    button->Update();
                }
                break;
            case VK_ESCAPE:
                if (m_dialogFlags & 8)
                {
                    MenuButton *button = (MenuButton *)m_slots[3].m_widget;
                    button->m_clickCode = 1;
                    button->Update();
                }
                if (m_dialogFlags & 2)
                {
                    MenuButton *button = (MenuButton *)m_slots[1].m_widget;
                    button->m_clickCode = 1;
                    button->Update();
                }
                break;
            case VK_LEFT:
            {
                MenuButton *button = (MenuButton *)m_slots[m_buttonOrder[m_currentButton]].m_widget;
                button->SetState(0);
                if (m_currentButton > 0)
                    m_currentButton = m_currentButton - 1;
                else
                    m_currentButton = m_buttonCount - 1;
                button = (MenuButton *)m_slots[m_buttonOrder[m_currentButton]].m_widget;
                button->SetState(1);
                break;
            }
            case VK_RIGHT:
            {
                MenuButton *button = (MenuButton *)m_slots[m_buttonOrder[m_currentButton]].m_widget;
                button->SetState(0);
                if (m_currentButton < m_buttonCount - 1)
                    m_currentButton = m_currentButton + 1;
                else
                    m_currentButton = 0;
                button = (MenuButton *)m_slots[m_buttonOrder[m_currentButton]].m_widget;
                button->SetState(1);
                break;
            }
            default:
                break;
        }
    }
    m_ui2d->ProcessEvent(&pt, msg, wParam, lParam);
    return 1;
}

// ref 0x10008710
void MessageBoxWindow::OpenDialog(int surface, char *source, int callbackData, int flags, int callback)
{
    m_callbackData = callbackData;
    m_buttonCount = 0;
    g_uiManager.Add((MenuControl *)this);
    m_dialogFlags = flags;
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

    int x = (int)(g_dialogCenterX * g_uiScaleX - (float)(130 * m_buttonCount - 130) * g_half);
    m_currentButton = 0;
    DrawImageAt(m_backgroundSurface, surface, 0, 0, 0);
    DrawImageRect(m_backgroundSurface, m_backgroundImage, &m_frameRect, 0);

    ((MenuButton *)m_slots[0].m_widget)->SetActive(0);
    ((MenuButton *)m_slots[2].m_widget)->SetActive(0);
    ((MenuButton *)m_slots[4].m_widget)->SetActive(0);
    ((MenuButton *)m_slots[1].m_widget)->SetActive(0);
    ((MenuButton *)m_slots[3].m_widget)->SetActive(0);

    if (m_dialogFlags & 1)
    {
        ((MenuButton *)m_slots[0].m_widget)->SetActive(1);
        ((MenuButton *)m_slots[0].m_widget)
            ->OffsetPosition((int)(x - g_dialogButtonOffset), ((MenuButton *)m_slots[0].m_widget)->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 4)
    {
        ((MenuButton *)m_slots[2].m_widget)->SetActive(1);
        ((MenuButton *)m_slots[2].m_widget)
            ->OffsetPosition((int)(x - g_dialogButtonOffset), ((MenuButton *)m_slots[2].m_widget)->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 0x10)
    {
        ((MenuButton *)m_slots[4].m_widget)->SetActive(1);
        ((MenuButton *)m_slots[4].m_widget)
            ->OffsetPosition((int)(x - g_dialogButtonOffset), ((MenuButton *)m_slots[4].m_widget)->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 2)
    {
        ((MenuButton *)m_slots[1].m_widget)->SetActive(1);
        ((MenuButton *)m_slots[1].m_widget)
            ->OffsetPosition((int)(x - g_dialogButtonOffset), ((MenuButton *)m_slots[1].m_widget)->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 8)
    {
        ((MenuButton *)m_slots[3].m_widget)->SetActive(1);
        ((MenuButton *)m_slots[3].m_widget)
            ->OffsetPosition((int)(x - g_dialogButtonOffset), ((MenuButton *)m_slots[3].m_widget)->m_rect.top);
    }

    MenuButton *current = (MenuButton *)m_slots[m_buttonOrder[m_currentButton]].m_widget;
    current->SetState(1);
    m_editControl->SetText(source);
    m_refresh = 1;
    m_callback = (MENU_BOX_CALLBACK)callback;
}

// ref 0x10008A20
int __fastcall MessageBoxButtonNotify(MenuButton *button, MessageBoxWindow *window)
{
    int state = button->m_state;
    BOOL clicked = button->m_clickCode == 1;
    button->m_clickCode = 0;
    if (state == 1)
    {
        int count = window->m_buttonCount;
        if (count > 0)
        {
            int id = button->m_id;
            for (int i = 0; i < count; ++i)
            {
                if (window->m_buttonOrder[i] == id)
                    window->m_currentButton = i;
            }
        }
    }
    int id = button->m_id;
    DrawImageAt(window->m_screenSurface, window->m_slots[id].m_surfaces[state], button->m_rect.left, button->m_rect.top,
                1);
    int result = clicked;
    if (clicked)
    {
        switch (id)
        {
            case 0:
                if (window->m_callback)
                    window->m_callback(window->m_callbackData, 1);
                result = g_uiManager.Remove((MenuControl *)window);
                break;
            case 1:
                if (window->m_callback)
                    window->m_callback(window->m_callbackData, 2);
                result = g_uiManager.Remove((MenuControl *)window);
                break;
            case 2:
                if (window->m_callback)
                    window->m_callback(window->m_callbackData, 4);
                result = g_uiManager.Remove((MenuControl *)window);
                break;
            case 3:
                if (window->m_callback)
                    window->m_callback(window->m_callbackData, 8);
                result = g_uiManager.Remove((MenuControl *)window);
                break;
            case 4:
                if (window->m_callback)
                    window->m_callback(window->m_callbackData, 16);
                result = g_uiManager.Remove((MenuControl *)window);
                break;
            default:
                break;
        }
    }
    window->m_redraw = 1;
    return result;
}

// ref 0x10008B40
void __fastcall MessageBoxEditNotify(MenuTextPanel *edit, MessageBoxWindow *window)
{
    window->m_redraw = 1;
    DrawImageClippedToSurface(window->m_screenSurface, window->m_backgroundSurface, &edit->m_rect, 0, 0, 0);
    int lineHeight;
    int top = edit->m_rect.top;
    g_menuFont->MeasureText(edit->m_fontName, edit->m_fontSize, 1, g_strAbcd_4, 0, &lineHeight);
    int yOffset = (int)((edit->m_rect.bottom - edit->m_lineCount * lineHeight - edit->m_rect.top) * g_half);
    char Destination[256];
    for (int i = edit->m_topLine; i < edit->m_topLine + edit->m_visibleLines; ++i)
    {
        if (i < edit->m_lineCount)
        {
            TEXT_LINE *line = &edit->m_lines[i];
            strncpy(Destination, line->start, line->count);
            Destination[line->count] = 0;
            int x = (int)((edit->m_rect.left + edit->m_rect.right) * g_half);
            int y = top + yOffset + lineHeight * (i - edit->m_topLine);
            MenuDrawText(g_menuFont, edit->m_fontName, edit->m_fontSize, window->m_screenSurface, x, y, 1, 1,
                         edit->m_color, g_strFormatStr_8, Destination);
        }
    }
}
