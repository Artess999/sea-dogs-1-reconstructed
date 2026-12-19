#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "RANSACK.h"
#include "RANSACK_widget.h"
#include "RANSACK_2d.h"
#include "RANSACK_path.h"
#include "RANSACK_uifw.h"
#include "RANSACK_win.h"

// ---------------------------------------------------------------------------
// RansackWindow (message-box window, 0x9B4 bytes)
// ---------------------------------------------------------------------------

// 0x10001610
RansackWindow::RansackWindow()
{
    m_014 = 1;
    m_010 = 0;
    m_004 = (dword)-1;
    m_008 = (dword)-1;
    m_038 = 1;
    m_040 = 0;
    m_054 = 0;
    m_058 = 0;
    m_05C = 0;
    m_03C = 1;
    m_994 = (dword)-1;
    m_2d = 0;
}

// 0x10001660 (slot 3)
int RansackWindowBase::AlwaysOne()
{
    return 1;
}

// 0x10001670 (slot 8)
void RansackWindowBase::NoopArg(int)
{
}

// 0x10001690
RansackWindow::~RansackWindow()
{
    if (m_2d)
    {
        m_2d->~Ransack2D();
        operator delete(m_2d);
    }
    if ((int)m_994 >= 0)
        dword_1001C040->v08(m_994);
}

// 0x100016D0 (slot 0)
int RansackWindow::Create()
{
    m_2d = new Ransack2D(dword_1001C038, 0);
    m_994 = RansackCreateImage(
        lpFileName->GetKey(aMessagebox, aBackground), ReturnedString);
    m_018 = 0;
    m_01C = 0;
    m_2d->SetViewport(0, 0);
    m_screenRect.left = (LONG)dword_1001A828;
    m_screenRect.top = (LONG)dword_1001A82C;
    m_screenRect.right = (LONG)dword_1001A830;
    m_screenRect.bottom = (LONG)dword_1001A834;
    m_008 = RansackCreateSurface(&m_screenRect);
    m_004 = RansackCreateSurface(&m_screenRect);
    m_058 = 1;
    lpFileName->GetRectKey(aMessagebox_0, aFonRect, m_frame,
                           flt_1001BCAC, flt_1001BCF0);
    m_editControl = (RansackTextPanel *)RansackCreateText(
        aMessagebox_1, aEdittext, (int)m_004, 1,
        (int)RansackWindowEditNotify, (int)this, m_2d);
    RansackCreateButton(aMessagebox_2, aLbYes, -1, 0, 0, 15,
                        (int)RansackWindowButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_slots[0]), m_2d);
    RansackCreateButton(aMessagebox_3, aLbOk, -1, 2, 0, 15,
                        (int)RansackWindowButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_slots[2]), m_2d);
    RansackCreateButton(aMessagebox_4, aLbNo, -1, 1, 0, 15,
                        (int)RansackWindowButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_slots[1]), m_2d);
    RansackCreateButton(aMessagebox_5, aLbCancel, -1, 3, 0, 15,
                        (int)RansackWindowButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_slots[3]), m_2d);
    int result = RansackCreateButton(aMessagebox_6, aLbRetry, -1, 4, 0, 15,
                                     (int)RansackWindowButtonNotify, (int)this,
                                     reinterpret_cast<char *>(&m_slots[4]), m_2d);
    m_buttonCount = 0;
    return result;
}

// 0x100018C0 (slot 1)
int RansackWindow::Show()
{
    if (!m_010)
    {
        Create();
        m_010 = 1;
    }
    m_dialogFlags = 0;
    RansackBlitImage(m_008, m_004, 0, 0, 0);
    m_2d->SetModal(0);
    int result = m_2d->Reset();
    m_038 = 1;
    return result;
}

// 0x10001920 (slot 2)
int RansackWindow::Activate()
{
    m_014 = 1;
    return 1;
}

// 0x10001930 (slot 4)
int RansackWindow::Update()
{
    if (m_03C)
    {
        RansackBlitImage(m_008, m_004, 0, 0, 0);
        m_2d->Reset();
        m_03C = 0;
        m_038 = 1;
    }
    if (m_038)
    {
        RansackButton * button =
            m_slots[m_buttonOrder[m_currentButton]].m_widget;
        button->SetState(1);
        RansackBlit(m_008, m_018, m_01C, 0);
    }
    m_038 = 0;
    return 1;
}

// 0x100019C0 (slot 5)
int RansackWindow::MouseMove(int a2)
{
    POINT pt;
    RansackGetCursor(&pt);
    m_2d->ProcessEvent(&pt, 275, a2, 0);
    return 1;
}

// 0x10001A00 (slot 7)
BOOL RansackWindow::OnNotify(void * p)
{
    return p != 0;
}

// 0x10001A10 (slot 6)
int RansackWindow::Input(int a2, int a3, int a4)
{
    POINT pt;
    RansackGetCursor(&pt);
    if (a2 == 256)
    {
        switch (a3)
        {
        case 13:
            if (m_currentButton >= 0)
            {
                RansackButton * button =
                    m_slots[m_buttonOrder[m_currentButton]].m_widget;
                button->m_24 = 1;
                button->GetCallback();
            }
            break;
        case 27:
            if (m_dialogFlags & 8)
            {
                RansackButton * button = m_slots[3].m_widget;
                button->m_24 = 1;
                button->GetCallback();
            }
            if (m_dialogFlags & 2)
            {
                RansackButton * button = m_slots[1].m_widget;
                button->m_24 = 1;
                button->GetCallback();
            }
            break;
        case 37:
        {
            RansackButton * button =
                m_slots[m_buttonOrder[m_currentButton]].m_widget;
            button->SetState(0);
            if (m_currentButton <= 0)
                m_currentButton = m_buttonCount - 1;
            else
                m_currentButton = m_currentButton - 1;
            button = m_slots[m_buttonOrder[m_currentButton]].m_widget;
            button->SetState(1);
            break;
        }
        case 39:
        {
            RansackButton * button =
                m_slots[m_buttonOrder[m_currentButton]].m_widget;
            button->SetState(0);
            if (m_currentButton >= m_buttonCount - 1)
                m_currentButton = 0;
            else
                m_currentButton = m_currentButton + 1;
            button = m_slots[m_buttonOrder[m_currentButton]].m_widget;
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

// 0x10001BE0
int RansackWindow::OpenDialog(int a2, char * source, int a4, int a5, int a6)
{
    m_callbackData = (dword)a4;
    m_buttonCount = 0;
    unk_1001A840.UiAdd(this);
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

    int x = (int)(flt_1001BCAC * 400.0f -
                  (130 * m_buttonCount - 130) * 0.5f);
    m_currentButton = 0;
    RansackBlitImage(m_004, a2, 0, 0, 0);
    RansackBlitRect(m_004, m_994, &m_frameRect, 0);

    m_slots[0].m_widget->SetActive(0);
    m_slots[2].m_widget->SetActive(0);
    m_slots[4].m_widget->SetActive(0);
    m_slots[1].m_widget->SetActive(0);
    m_slots[3].m_widget->SetActive(0);

    if (m_dialogFlags & 1)
    {
        RansackButton * button = m_slots[0].m_widget;
        button->SetActive(1);
        button->OffsetPosition((int)(x - 65.0f), button->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 4)
    {
        RansackButton * button = m_slots[2].m_widget;
        button->SetActive(1);
        button->OffsetPosition((int)(x - 65.0f), button->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 0x10)
    {
        RansackButton * button = m_slots[4].m_widget;
        button->SetActive(1);
        button->OffsetPosition((int)(x - 65.0f), button->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 2)
    {
        RansackButton * button = m_slots[1].m_widget;
        button->SetActive(1);
        button->OffsetPosition((int)(x - 65.0f), button->m_rect.top);
        x += 130;
    }
    if (m_dialogFlags & 8)
    {
        RansackButton * button = m_slots[3].m_widget;
        button->SetActive(1);
        button->OffsetPosition((int)(x - 65.0f), button->m_rect.top);
    }

    RansackButton * current =
        m_slots[m_buttonOrder[m_currentButton]].m_widget;
    current->SetState(1);
    int result = m_editControl->SetText(source);
    m_03C = 1;
    m_callback = (RANSACK_WINDOW_CALLBACK)a6;
    return result;
}

// 0x10001EF0
int __fastcall RansackWindowButtonNotify(RansackButton * button,
                                         RansackWindow * win)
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
    RansackBlitImage(win->m_008,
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
            result = unk_1001A840.UiRemove(win);
            break;
        case 1:
            if (win->m_callback)
                win->m_callback(win->m_callbackData, 2);
            result = unk_1001A840.UiRemove(win);
            break;
        case 2:
            if (win->m_callback)
                win->m_callback(win->m_callbackData, 4);
            result = unk_1001A840.UiRemove(win);
            break;
        case 3:
            if (win->m_callback)
                win->m_callback(win->m_callbackData, 8);
            result = unk_1001A840.UiRemove(win);
            break;
        case 4:
            if (win->m_callback)
                win->m_callback(win->m_callbackData, 16);
            result = unk_1001A840.UiRemove(win);
            break;
        default:
            break;
        }
    }
    win->m_038 = 1;
    return result;
}

// 0x10002010
int __fastcall RansackWindowEditNotify(RansackTextPanel * edit,
                                       RansackWindow * win)
{
    win->m_038 = 1;
    RansackBlitScaled(win->m_008, win->m_004, &edit->m_rect, 0, 0, 0);
    int lineHeight = 0;
    int top = edit->m_rect.top;
    RansackMeasureText(ArgList, edit->m_fontName, edit->m_fontSize, 1,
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
            RANSACK_LINE * line = &edit->m_lines[lineIndex];
            char text[256];
            strncpy(text, line->start, line->count);
            text[line->count] = 0;
            int x = (int)((edit->m_rect.left + edit->m_rect.right) * 0.5f);
            int y = top + yOffset +
                    lineHeight * (lineIndex - edit->m_topLine);
            RansackDrawText(ArgList, edit->m_fontName, edit->m_fontSize,
                            win->m_008, x, y, 1, 1, edit->m_color,
                            aS, text);
        }
        result = edit->m_topLine + edit->m_visibleLines;
    }
    return result;
}

// 0x100021C0
int RANSACK_FLEET_OVERLAY::AddShip(void * shipPtr)
{
    if (!shipPtr)
        return 3;
    RANSACK_FLEET_SHIP_OVERLAY * ship =
        reinterpret_cast<RANSACK_FLEET_SHIP_OVERLAY *>(shipPtr);
    int slot = 1;
    for (int i = 0; m_ships[i]; ++i)
    {
        if (++slot >= 8)
            return 2;
    }
    RANSACK_FLEET_OVERLAY * oldFleet = ship->m_fleet;
    m_ships[slot - 1] = ship;
    if (oldFleet)
    {
        int oldSlot = 1;
        for (int j = 0; oldFleet->m_ships[j] != ship; ++j)
        {
            if (++oldSlot >= 8)
            {
                ship->m_fleet = m_leader;
                return 0;
            }
        }
        if (oldSlot < 7)
        {
            RANSACK_FLEET_SHIP_OVERLAY ** dst =
                &oldFleet->m_ships[oldSlot - 1];
            int count = 7 - oldSlot;
            do
            {
                dst[0] = dst[1];
                ++dst;
            }
            while (--count);
        }
        oldFleet->m_ships[6] = 0;
    }
    ship->m_fleet = m_leader;
    return 0;
}

// 0x10002280
int RANSACK_FLEET_OVERLAY::RemoveSlot(void * shipPtr)
{
    RANSACK_FLEET_SHIP_OVERLAY * ship =
        reinterpret_cast<RANSACK_FLEET_SHIP_OVERLAY *>(shipPtr);
    if (!ship)
        return 3;
    int slot = 0;
    while (m_reserve[slot] != ship)
    {
        if (++slot >= 6)
            return -1;
    }
    if (slot < 0)
        return -1;
    m_reserve[slot] = 0;
    return 0;
}
