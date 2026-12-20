#include <windows.h>
#include "ui_types.h"
#include <stdio.h>
#include <string.h>
#include "TOWN.h"

TWN_WINDOW::TWN_WINDOW()
{
    m_frameImage = (dword)-1;
    m_ui2d = 0;
}

int TWN_WINDOW_BASE::AlwaysOne()
{
    return 1;
}

void TWN_WINDOW_BASE::NoopArg(int)
{
}

TWN_WINDOW::~TWN_WINDOW()
{
    TWN_2D *ui2d = m_ui2d;
    if (ui2d)
    {
        ui2d->~TWN_2D();
        operator delete(ui2d);
    }
    if ((int)m_frameImage >= 0)
        g_api2d->ReleaseSprite(m_frameImage);
}

int TWN_WINDOW::Create()
{
    m_ui2d = new TWN_2D(g_api, 0);
    m_frameImage = TWN_CreateImage(g_townPath->GetKey(g_strMessageBox, g_strBackground), g_pathPrefix);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);
    m_screenRect.left = (LONG)g_screenLeft;
    m_screenRect.top = (LONG)g_screenTop;
    m_screenRect.right = (LONG)g_screenRight;
    m_screenRect.bottom = (LONG)g_screenBottom;
    m_screenSurface = TWN_CreateSurface(&m_screenRect);
    m_backgroundSurface = TWN_CreateSurface(&m_screenRect);
    m_modal = 1;
    g_townPath->GetRectKey(g_strMessageBox_2, g_strFonRect, m_frame, g_uiScaleX, g_uiScaleY);
    m_editControl = (TWN_TEXTPANEL *)TWN_CreateText(g_strMessageBox_3, g_strEditText, (int)m_backgroundSurface, 1,
                                                    (int)TWN_WindowEditNotify, (int)this, m_ui2d);
    TWN_CreateButton(g_strMessageBox_4, g_strLbYes, -1, 0, 0, 15, (int)TWN_WindowButtonNotify, (int)this,
                     reinterpret_cast<char *>(&m_slots[0]), m_ui2d);
    TWN_CreateButton(g_strMessageBox_5, g_strLbOk, -1, 2, 0, 15, (int)TWN_WindowButtonNotify, (int)this,
                     reinterpret_cast<char *>(&m_slots[2]), m_ui2d);
    TWN_CreateButton(g_strMessageBox_6, g_strLbNo, -1, 1, 0, 15, (int)TWN_WindowButtonNotify, (int)this,
                     reinterpret_cast<char *>(&m_slots[1]), m_ui2d);
    TWN_CreateButton(g_strMessageBox_7, g_strLbCancel, -1, 3, 0, 15, (int)TWN_WindowButtonNotify, (int)this,
                     reinterpret_cast<char *>(&m_slots[3]), m_ui2d);
    int result = TWN_CreateButton(g_strMessageBox_8, g_strLbRetry, -1, 4, 0, 15, (int)TWN_WindowButtonNotify, (int)this,
                                  reinterpret_cast<char *>(&m_slots[4]), m_ui2d);
    m_buttonCount = 0;
    return result;
}

void TWN_WINDOW::Show()
{
    if (!m_created)
    {
        Create();
        m_created = 1;
    }
    m_dialogFlags = 0;
    TWN_BlitImage(m_screenSurface, m_backgroundSurface, 0, 0, 0);
    m_ui2d->SetModal(0);
    m_ui2d->Reset();
    m_redraw = 1;
}

int TWN_WINDOW::Activate()
{
    m_active = 1;
    return 1;
}

int TWN_WINDOW::Update()
{
    if (m_refresh)
    {
        TWN_BlitImage(m_screenSurface, m_backgroundSurface, 0, 0, 0);
        m_ui2d->Reset();
        m_refresh = 0;
        m_redraw = 1;
    }
    if (m_redraw)
    {
        TWN_BUTTON *button = m_slots[m_buttonOrder[m_currentButton]].m_widget;
        button->SetState(1);
        TWN_Blit(m_screenSurface, m_offsetX, m_offsetY, 0);
    }
    m_redraw = 0;
    return 1;
}

int TWN_WINDOW::MouseMove(int delta)
{
    POINT pt;
    TWN_GetCursor(&pt);
    m_ui2d->ProcessEvent(&pt, 275, delta, 0);
    return 1;
}

BOOL TWN_WINDOW::OnNotify(void *message)
{
    return message != 0;
}

int TWN_WINDOW::Input(int event, int wParam, int lParam)
{
    POINT pt;
    TWN_GetCursor(&pt);
    if (event == 256)
    {
        switch (wParam)
        {
            default:
                break;
            case 27:
                if (m_dialogFlags & 8)
                {
                    m_slots[3].m_widget->m_result = 1;
                    m_slots[3].m_widget->GetCallback();
                }
                if (m_dialogFlags & 2)
                {
                    m_slots[1].m_widget->m_result = 1;
                    m_slots[1].m_widget->GetCallback();
                }
                break;
            case 37:
                m_slots[m_buttonOrder[m_currentButton]].m_widget->SetState(0);
                if (m_currentButton > 0)
                    m_currentButton = m_currentButton - 1;
                else
                    m_currentButton = m_buttonCount - 1;
                m_slots[m_buttonOrder[m_currentButton]].m_widget->SetState(1);
                break;
            case 39:
                m_slots[m_buttonOrder[m_currentButton]].m_widget->SetState(0);
                if (m_currentButton < m_buttonCount - 1)
                    m_currentButton = m_currentButton + 1;
                else
                    m_currentButton = 0;
                m_slots[m_buttonOrder[m_currentButton]].m_widget->SetState(1);
                break;
            case 13:
                if (m_currentButton >= 0)
                {
                    m_slots[m_buttonOrder[m_currentButton]].m_widget->m_result = 1;
                    m_slots[m_buttonOrder[m_currentButton]].m_widget->GetCallback();
                }
                break;
        }
    }
    m_ui2d->ProcessEvent(&pt, event, wParam, lParam);
    return 1;
}

int TWN_WINDOW::OpenDialog(int image, char *source, int callbackData, int flags, int callback)
{
    m_callbackData = (dword)callbackData;
    m_buttonCount = 0;
    g_uiManager.UiAdd(this);
    m_dialogFlags = (dword)flags;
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

    int x = (int)(g_uiScaleX * 400.0f - (130 * m_buttonCount - 130) * 0.5f);
    m_currentButton = 0;
    TWN_BlitImage(m_backgroundSurface, image, 0, 0, 0);
    TWN_BlitRect(m_backgroundSurface, m_frameImage, &m_frameRect, 0);

    m_slots[0].m_widget->SetActive(0);
    m_slots[2].m_widget->SetActive(0);
    m_slots[4].m_widget->SetActive(0);
    m_slots[1].m_widget->SetActive(0);
    m_slots[3].m_widget->SetActive(0);

    if (m_dialogFlags & 1)
    {
        m_slots[0].m_widget->SetActive(1);
        m_slots[0].m_widget->OffsetPosition((int)(x - 65.0f), m_slots[0].m_widget->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 4)
    {
        m_slots[2].m_widget->SetActive(1);
        m_slots[2].m_widget->OffsetPosition((int)(x - 65.0f), m_slots[2].m_widget->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 0x10)
    {
        m_slots[4].m_widget->SetActive(1);
        m_slots[4].m_widget->OffsetPosition((int)(x - 65.0f), m_slots[4].m_widget->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 2)
    {
        m_slots[1].m_widget->SetActive(1);
        m_slots[1].m_widget->OffsetPosition((int)(x - 65.0f), m_slots[1].m_widget->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 8)
    {
        m_slots[3].m_widget->SetActive(1);
        m_slots[3].m_widget->OffsetPosition((int)(x - 65.0f), m_slots[3].m_widget->m_rect.top);
    }

    TWN_BUTTON *current = m_slots[m_buttonOrder[m_currentButton]].m_widget;
    current->SetState(1);
    int result = m_editControl->SetText(source);
    m_refresh = 1;
    m_callback = (TOWN_WINDOW_CALLBACK)callback;
    return result;
}

void __fastcall TWN_WindowButtonNotify(TWN_BUTTON *button, TWN_WINDOW *win)
{
    int state = button->m_state;
    BOOL clicked = button->m_result == 1;
    button->m_result = 0;
    if (state == 1)
    {
        int count = win->m_buttonCount;
        if (count > 0)
        {
            int id = button->m_id;
            for (int i = 0; i < count; ++i)
            {
                if (win->m_buttonOrder[i] == id)
                    win->m_currentButton = i;
            }
        }
    }
    TWN_BlitImage(win->m_screenSurface, win->m_slots[button->m_id].m_surfaces[state], button->m_rect.left,
                  button->m_rect.top, 1);
    if (clicked)
    {
        switch (button->m_id)
        {
            case 0:
                if (win->m_callback)
                    win->m_callback(win->m_callbackData, 1);
                g_uiManager.UiRemove(win);
                break;
            case 1:
                if (win->m_callback)
                    win->m_callback(win->m_callbackData, 2);
                g_uiManager.UiRemove(win);
                break;
            case 2:
                if (win->m_callback)
                    win->m_callback(win->m_callbackData, 4);
                g_uiManager.UiRemove(win);
                break;
            case 3:
                if (win->m_callback)
                    win->m_callback(win->m_callbackData, 8);
                g_uiManager.UiRemove(win);
                break;
            case 4:
                if (win->m_callback)
                    win->m_callback(win->m_callbackData, 16);
                g_uiManager.UiRemove(win);
                break;
            default:
                break;
        }
    }
    win->m_redraw = 1;
}

void __fastcall TWN_WindowEditNotify(TWN_TEXTPANEL *edit, TWN_WINDOW *win)
{
    win->m_redraw = 1;
    TWN_BlitScaled(win->m_screenSurface, win->m_backgroundSurface, &edit->m_rect, 0, 0, 0);
    int top = edit->m_rect.top;
    int lineHeight = 0;
    g_townFont->MeasureText(edit->m_fontName, edit->m_fontSize, 1, g_strSampleText, 0, &lineHeight);
    int yOffset = (int)((edit->m_rect.bottom - edit->m_lineCount * lineHeight - top) * 0.5f);
    for (int lineIndex = edit->m_topLine; lineIndex < edit->m_topLine + edit->m_visibleLines; ++lineIndex)
    {
        if (lineIndex < edit->m_lineCount)
        {
            TEXT_LINE *line = &edit->m_lines[lineIndex];
            char text[256];
            strncpy(text, line->start, line->count);
            text[line->count] = 0;
            int x = (int)((edit->m_rect.left + edit->m_rect.right) * 0.5f);
            int y = top + yOffset + lineHeight * (lineIndex - edit->m_topLine);
            TWN_DrawText(g_townFont, edit->m_fontName, edit->m_fontSize, win->m_screenSurface, x, y, 1, 1,
                         edit->m_color, g_strFormatStr, text);
        }
    }
}
