#include <windows.h>
#include "ui_types.h"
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
    m_frameImage = (dword)-1;
    m_ui2d = 0;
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
    Ransack2D *d = m_ui2d;
    if (d)
    {
        d->~Ransack2D();
        operator delete(d);
    }
    if ((int)m_frameImage >= 0)
        g_api2d->ReleaseSprite(m_frameImage);
}

// 0x100016D0 (slot 0)
int RansackWindow::Create()
{
    m_ui2d = new Ransack2D(g_api, 0);
    m_frameImage = RansackCreateImage(g_ransackPath->GetKey(g_strMessageBox, g_strBackground), g_pathPrefix);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);
    m_screenRect.left = (LONG)g_screenLeft;
    m_screenRect.top = (LONG)g_screenTop;
    m_screenRect.right = (LONG)g_screenRight;
    m_screenRect.bottom = (LONG)g_screenBottom;
    m_screenSurface = RansackCreateSurface(&m_screenRect);
    m_backgroundSurface = RansackCreateSurface(&m_screenRect);
    m_modal = 1;
    g_ransackPath->GetRectKey(g_strMessageBox_2, g_strFonRect, m_frame, g_uiScaleX, g_uiScaleY);
    m_editControl = (RansackTextPanel *)RansackCreateText(g_strMessageBox_3, g_strEditText, (int)m_backgroundSurface, 1,
                                                          (int)RansackWindowEditNotify, (int)this, m_ui2d);
    RansackCreateButton(g_strMessageBox_4, g_strLbYes, -1, 0, 0, 15, (int)RansackWindowButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_slots[0]), m_ui2d);
    RansackCreateButton(g_strMessageBox_5, g_strLbOk, -1, 2, 0, 15, (int)RansackWindowButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_slots[2]), m_ui2d);
    RansackCreateButton(g_strMessageBox_6, g_strLbNo, -1, 1, 0, 15, (int)RansackWindowButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_slots[1]), m_ui2d);
    RansackCreateButton(g_strMessageBox_7, g_strLbCancel, -1, 3, 0, 15, (int)RansackWindowButtonNotify, (int)this,
                        reinterpret_cast<char *>(&m_slots[3]), m_ui2d);
    int result = RansackCreateButton(g_strMessageBox_8, g_strLbRetry, -1, 4, 0, 15, (int)RansackWindowButtonNotify,
                                     (int)this, reinterpret_cast<char *>(&m_slots[4]), m_ui2d);
    m_buttonCount = 0;
    return result;
}

// 0x100018C0 (slot 1)
void RansackWindow::Show()
{
    if (!m_created)
    {
        Create();
        m_created = 1;
    }
    m_dialogFlags = 0;
    RansackBlitImage(m_screenSurface, m_backgroundSurface, 0, 0, 0);
    m_ui2d->SetModal(0);
    m_ui2d->Reset();
    m_redraw = 1;
}

// 0x10001920 (slot 2)
int RansackWindow::Activate()
{
    m_active = 1;
    return 1;
}

// 0x10001930 (slot 4)
int RansackWindow::Update()
{
    if (m_refresh)
    {
        RansackBlitImage(m_screenSurface, m_backgroundSurface, 0, 0, 0);
        m_ui2d->Reset();
        m_refresh = 0;
        m_redraw = 1;
    }
    if (m_redraw)
    {
        RansackButton *button = m_slots[m_buttonOrder[m_currentButton]].m_widget;
        button->SetState(1);
        RansackBlit(m_screenSurface, m_offsetX, m_offsetY, 0);
    }
    m_redraw = 0;
    return 1;
}

// 0x100019C0 (slot 5)
int RansackWindow::MouseMove(int delta)
{
    POINT pt;
    RansackGetCursor(&pt);
    m_ui2d->ProcessEvent(&pt, 275, delta, 0);
    return 1;
}

// 0x10001A00 (slot 7)
BOOL RansackWindow::OnNotify(void *message)
{
    return message != 0;
}

// 0x10001A10 (slot 6)
int RansackWindow::Input(int event, int wParam, int lParam)
{
    POINT pt;
    RansackGetCursor(&pt);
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
                    m_slots[3].m_widget->Update();
                }
                if (m_dialogFlags & 2)
                {
                    m_slots[1].m_widget->m_result = 1;
                    m_slots[1].m_widget->Update();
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
                    m_slots[m_buttonOrder[m_currentButton]].m_widget->Update();
                }
                break;
        }
    }
    m_ui2d->ProcessEvent(&pt, event, wParam, lParam);
    return 1;
}

// 0x10001BE0
void RansackWindow::OpenDialog(int image, char *source, int callbackData, int flags, int callback)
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
    RansackBlitImage(m_backgroundSurface, image, 0, 0, 0);
    RansackBlitRect(m_backgroundSurface, m_frameImage, &m_frameRect, 0);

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

    RansackButton *current = m_slots[m_buttonOrder[m_currentButton]].m_widget;
    current->SetState(1);
    m_editControl->SetText(source);
    m_refresh = 1;
    m_callback = (RANSACK_WINDOW_CALLBACK)callback;
}

// 0x10001EF0
int __fastcall RansackWindowButtonNotify(RansackButton *button, RansackWindow *win)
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
    RansackBlitImage(win->m_screenSurface, win->m_slots[button->m_id].m_surfaces[state], button->m_rect.left,
                     button->m_rect.top, 1);
    int result = clicked;
    if (clicked)
    {
        switch (button->m_id)
        {
            case 0:
                if (win->m_callback)
                    win->m_callback(win->m_callbackData, 1);
                result = g_uiManager.UiRemove(win);
                break;
            case 1:
                if (win->m_callback)
                    win->m_callback(win->m_callbackData, 2);
                result = g_uiManager.UiRemove(win);
                break;
            case 2:
                if (win->m_callback)
                    win->m_callback(win->m_callbackData, 4);
                result = g_uiManager.UiRemove(win);
                break;
            case 3:
                if (win->m_callback)
                    win->m_callback(win->m_callbackData, 8);
                result = g_uiManager.UiRemove(win);
                break;
            case 4:
                if (win->m_callback)
                    win->m_callback(win->m_callbackData, 16);
                result = g_uiManager.UiRemove(win);
                break;
            default:
                break;
        }
    }
    win->m_redraw = 1;
    return result;
}

// 0x10002010
int __fastcall RansackWindowEditNotify(RansackTextPanel *edit, RansackWindow *win)
{
    win->m_redraw = 1;
    RansackBlitScaled(win->m_screenSurface, win->m_backgroundSurface, &edit->m_rect, 0, 0, 0);
    int top = edit->m_rect.top;
    int lineHeight;
    RansackMeasureText(g_ransackFont, edit->m_fontName, edit->m_fontSize, 1, g_strABCD, 0, &lineHeight);
    int yOffset = (int)((edit->m_rect.bottom - edit->m_lineCount * lineHeight - edit->m_rect.top) * 0.5f);
    int result = yOffset;
    int lineIndex = edit->m_topLine;
    if (lineIndex < edit->m_topLine + edit->m_visibleLines)
    {
        do
        {
            if (lineIndex < edit->m_lineCount)
            {
                TEXT_LINE *line = &edit->m_lines[lineIndex];
                char text[256];
                strncpy(text, line->start, line->count);
                text[line->count] = 0;
                int x = (int)((edit->m_rect.left + edit->m_rect.right) * 0.5f);
                int y = top + yOffset + lineHeight * (lineIndex - edit->m_topLine);
                RansackDrawText(g_ransackFont, edit->m_fontName, edit->m_fontSize, win->m_screenSurface, x, y, 1, 1,
                                edit->m_color, g_strFormatStr, text);
            }
            ++lineIndex;
            result = edit->m_topLine + edit->m_visibleLines;
        } while (lineIndex < result);
    }
    return result;
}

// 0x100021C0
int RANSACK_FLEET_OVERLAY::AddShip(void *shipPtr)
{
    if (!shipPtr)
        return 3;
    RANSACK_FLEET_SHIP_OVERLAY *ship = reinterpret_cast<RANSACK_FLEET_SHIP_OVERLAY *>(shipPtr);
    int slot = 1;
    for (int i = 0; m_ships[i]; ++i)
    {
        if (++slot >= 8)
            return 2;
    }
    RANSACK_FLEET_OVERLAY *oldFleet = ship->m_fleet;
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
            RANSACK_FLEET_SHIP_OVERLAY **dst = &oldFleet->m_ships[oldSlot - 1];
            int count = 7 - oldSlot;
            do
            {
                dst[0] = dst[1];
                ++dst;
            } while (--count);
        }
        oldFleet->m_ships[6] = 0;
    }
    ship->m_fleet = m_leader;
    return 0;
}

// 0x10002280
int RANSACK_FLEET_OVERLAY::RemoveSlot(void *shipPtr)
{
    RANSACK_FLEET_SHIP_OVERLAY *ship = reinterpret_cast<RANSACK_FLEET_SHIP_OVERLAY *>(shipPtr);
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
