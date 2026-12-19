#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "TOWN.h"

TWN_WINDOW::TWN_WINDOW()
{
    m_994 = (dword)-1;
    m_2d = 0;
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
    TWN_2D * d = m_2d;
    if (d)
    {
        d->~TWN_2D();
        operator delete(d);
    }
    if ((int)m_994 >= 0)
        dword_1001F510->v08(m_994);
}

int TWN_WINDOW::Create()
{
    m_2d = new TWN_2D(dword_1001F508, 0);
    m_994 = TWN_CreateImage(
        lpFileName->GetKey(aMessagebox, aBackground), ReturnedString);
    m_018 = 0;
    m_01C = 0;
    m_2d->SetViewport(0, 0);
    m_screenRect.left = (LONG)dword_1001DC08;
    m_screenRect.top = (LONG)dword_1001DC0C;
    m_screenRect.right = (LONG)dword_1001DC10;
    m_screenRect.bottom = (LONG)dword_1001DC14;
    m_008 = TWN_CreateSurface(&m_screenRect);
    m_004 = TWN_CreateSurface(&m_screenRect);
    m_058 = 1;
    lpFileName->GetRectKey(aMessagebox_0, aFonRect, m_frame,
                           flt_1001F194, flt_1001F1D8);
    m_editControl = (TWN_TEXTPANEL *)TWN_CreateText(
        aMessagebox_1, aEdittext, (int)m_004, 1,
        (int)TWN_WindowEditNotify, (int)this, m_2d);
    TWN_CreateButton(aMessagebox_2, aLbYes, -1, 0, 0, 15,
                     (int)TWN_WindowButtonNotify, (int)this,
                     reinterpret_cast<char *>(&m_slots[0]), m_2d);
    TWN_CreateButton(aMessagebox_3, aLbOk, -1, 2, 0, 15,
                     (int)TWN_WindowButtonNotify, (int)this,
                     reinterpret_cast<char *>(&m_slots[2]), m_2d);
    TWN_CreateButton(aMessagebox_4, aLbNo, -1, 1, 0, 15,
                     (int)TWN_WindowButtonNotify, (int)this,
                     reinterpret_cast<char *>(&m_slots[1]), m_2d);
    TWN_CreateButton(aMessagebox_5, aLbCancel, -1, 3, 0, 15,
                     (int)TWN_WindowButtonNotify, (int)this,
                     reinterpret_cast<char *>(&m_slots[3]), m_2d);
    int result = TWN_CreateButton(aMessagebox_6, aLbRetry, -1, 4, 0, 15,
                                  (int)TWN_WindowButtonNotify, (int)this,
                                  reinterpret_cast<char *>(&m_slots[4]), m_2d);
    m_buttonCount = 0;
    return result;
}

void TWN_WINDOW::Show()
{
    if (!m_010)
    {
        Create();
        m_010 = 1;
    }
    m_dialogFlags = 0;
    TWN_BlitImage(m_008, m_004, 0, 0, 0);
    m_2d->SetModal(0);
    m_2d->Reset();
    m_038 = 1;
}

int TWN_WINDOW::Activate()
{
    m_014 = 1;
    return 1;
}

int TWN_WINDOW::Update()
{
    if (m_03C)
    {
        TWN_BlitImage(m_008, m_004, 0, 0, 0);
        m_2d->Reset();
        m_03C = 0;
        m_038 = 1;
    }
    if (m_038)
    {
        TWN_BUTTON * button =
            m_slots[m_buttonOrder[m_currentButton]].m_widget;
        button->SetState(1);
        TWN_Blit(m_008, m_018, m_01C, 0);
    }
    m_038 = 0;
    return 1;
}

int TWN_WINDOW::MouseMove(int a2)
{
    POINT pt;
    TWN_GetCursor(&pt);
    m_2d->ProcessEvent(&pt, 275, a2, 0);
    return 1;
}

BOOL TWN_WINDOW::OnNotify(void * p)
{
    return p != 0;
}

int TWN_WINDOW::Input(int a2, int a3, int a4)
{
    POINT pt;
    TWN_GetCursor(&pt);
    if (a2 == 256)
    {
        switch (a3)
        {
        default:
            break;
        case 27:
            if (m_dialogFlags & 8)
            {
                m_slots[3].m_widget->m_24 = 1;
                m_slots[3].m_widget->GetCallback();
            }
            if (m_dialogFlags & 2)
            {
                m_slots[1].m_widget->m_24 = 1;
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
                m_slots[m_buttonOrder[m_currentButton]].m_widget->m_24 = 1;
                m_slots[m_buttonOrder[m_currentButton]].m_widget->GetCallback();
            }
            break;
        }
    }
    m_2d->ProcessEvent(&pt, a2, a3, a4);
    return 1;
}

int TWN_WINDOW::OpenDialog(int a2, char * source, int a4, int a5, int a6)
{
    m_callbackData = (dword)a4;
    m_buttonCount = 0;
    unk_1001DC20.UiAdd(this);
    m_dialogFlags = (dword)a5;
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

    int x = (int)(flt_1001F194 * 400.0f -
                  (130 * m_buttonCount - 130) * 0.5f);
    m_currentButton = 0;
    TWN_BlitImage(m_004, a2, 0, 0, 0);
    TWN_BlitRect(m_004, m_994, &m_frameRect, 0);

    m_slots[0].m_widget->SetActive(0);
    m_slots[2].m_widget->SetActive(0);
    m_slots[4].m_widget->SetActive(0);
    m_slots[1].m_widget->SetActive(0);
    m_slots[3].m_widget->SetActive(0);

    if (m_dialogFlags & 1)
    {
        m_slots[0].m_widget->SetActive(1);
        m_slots[0].m_widget->OffsetPosition(
            (int)(x - 65.0f), m_slots[0].m_widget->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 4)
    {
        m_slots[2].m_widget->SetActive(1);
        m_slots[2].m_widget->OffsetPosition(
            (int)(x - 65.0f), m_slots[2].m_widget->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 0x10)
    {
        m_slots[4].m_widget->SetActive(1);
        m_slots[4].m_widget->OffsetPosition(
            (int)(x - 65.0f), m_slots[4].m_widget->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 2)
    {
        m_slots[1].m_widget->SetActive(1);
        m_slots[1].m_widget->OffsetPosition(
            (int)(x - 65.0f), m_slots[1].m_widget->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 8)
    {
        m_slots[3].m_widget->SetActive(1);
        m_slots[3].m_widget->OffsetPosition(
            (int)(x - 65.0f), m_slots[3].m_widget->m_rect.top);
    }

    TWN_BUTTON * current =
        m_slots[m_buttonOrder[m_currentButton]].m_widget;
    current->SetState(1);
    int result = m_editControl->SetText(source);
    m_03C = 1;
    m_callback = (TOWN_WINDOW_CALLBACK)a6;
    return result;
}

int __fastcall TWN_WindowButtonNotify(TWN_BUTTON * button, TWN_WINDOW * win)
{
    int state = button->m_20;
    BOOL clicked = button->m_24 == 1;
    button->m_24 = 0;
    if (state == 1)
    {
        int count = win->m_buttonCount;
        if (count > 0)
        {
            int id = button->m_1C;
            for (int i = 0; i < count; ++i)
            {
                if (win->m_buttonOrder[i] == id)
                    win->m_currentButton = i;
            }
        }
    }
    TWN_BlitImage(win->m_008,
                  win->m_slots[button->m_1C].m_surfaces[state],
                  button->m_rect.left,
                  button->m_rect.top,
                  1);
    int result = clicked;
    if (clicked)
    {
        switch (button->m_1C)
        {
        case 0:
            if (win->m_callback)
                win->m_callback(win->m_callbackData, 1);
            result = unk_1001DC20.UiRemove(win);
            break;
        case 1:
            if (win->m_callback)
                win->m_callback(win->m_callbackData, 2);
            result = unk_1001DC20.UiRemove(win);
            break;
        case 2:
            if (win->m_callback)
                win->m_callback(win->m_callbackData, 4);
            result = unk_1001DC20.UiRemove(win);
            break;
        case 3:
            if (win->m_callback)
                win->m_callback(win->m_callbackData, 8);
            result = unk_1001DC20.UiRemove(win);
            break;
        case 4:
            if (win->m_callback)
                win->m_callback(win->m_callbackData, 16);
            result = unk_1001DC20.UiRemove(win);
            break;
        default:
            break;
        }
    }
    win->m_038 = 1;
    return result;
}

int __fastcall TWN_WindowEditNotify(TWN_TEXTPANEL * edit, TWN_WINDOW * win)
{
    win->m_038 = 1;
    TWN_BlitScaled(win->m_008, win->m_004, &edit->m_rect, 0, 0, 0);
    int top = edit->m_rect.top;
    int lineHeight = 0;
    ArgList->MeasureText(edit->m_fontName, edit->m_fontSize, 1,
                         aAbcd, 0, &lineHeight);
    int yOffset = (int)((edit->m_rect.bottom -
                         edit->m_lineCount * lineHeight - top) * 0.5f);
    int result = yOffset;
    for (int lineIndex = edit->m_topLine;
         lineIndex < edit->m_topLine + edit->m_visibleLines;
         ++lineIndex)
    {
        if (lineIndex < edit->m_lineCount)
        {
            TWN_LINE * line = &edit->m_lines[lineIndex];
            char text[256];
            strncpy(text, line->start, line->count);
            text[line->count] = 0;
            int x = (int)((edit->m_rect.left + edit->m_rect.right) * 0.5f);
            int y = top + yOffset +
                    lineHeight * (lineIndex - edit->m_topLine);
            TWN_DrawText(ArgList, edit->m_fontName, edit->m_fontSize,
                         win->m_008, x, y, 1, 1, edit->m_color,
                         aS, text);
        }
        result = edit->m_topLine + edit->m_visibleLines;
    }
    return result;
}
