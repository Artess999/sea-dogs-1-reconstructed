// CMainMap messages, callbacks, and event helpers.
#include <windows.h>
#include "ui_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"

struct REPUTATION_RANGE
{
    int step;
    int minLevel;
    int maxLevel;
};

void CMainMap::SetMessages(BOOL flag, long message, char *txt)
{
    try
    {
        if (flag && (g_pendingIslandOpen || m_messageDelay != 0))
            return;
        if (m_messageOpen == 0)
        {
            if (flag && m_pendingMessage >= 0 && m_pendingMessage != message)
                return;
        }
        else if (flag)
        {
            return;
        }
        m_messageOpen = flag;
        if (flag == 0)
        {
            CButton *exitButton = static_cast<CButton *>(m_buttons[0].widget);
            exitButton->SetState(1);
            m_editMessages->SetEnabled(0);
            static_cast<CControl *>(m_buttons[4].widget)->SetEnabled(0);
            static_cast<CControl *>(m_buttons[5].widget)->SetEnabled(0);
            static_cast<CControl *>(m_buttons[6].widget)->SetEnabled(0);
            static_cast<CControl *>(m_buttons[11].widget)->SetEnabled(0);
            static_cast<CControl *>(m_buttons[12].widget)->SetEnabled(0);
            static_cast<CControl *>(m_buttons[7].widget)->SetEnabled(0);
            static_cast<CControl *>(m_buttons[8].widget)->SetEnabled(0);
        }
        else
        {
            g_player->m_time.TimeSet(0.0f);
            CButton *exitButton = static_cast<CButton *>(m_buttons[0].widget);
            exitButton->SetState(0);
            static_cast<CControl *>(m_buttons[11].widget)->SetTitle(g_yes1DefaultTitle);
            static_cast<CControl *>(m_buttons[12].widget)->SetTitle(g_no1DefaultTitle);
            static_cast<CControl *>(m_buttons[5].widget)->SetTitle(g_yesDefaultTitle);
            static_cast<CControl *>(m_buttons[6].widget)->SetTitle(g_noDefaultTitle);
            if (message == 6)
            {
                g_soundApi->PlaySoundByName(g_soundMapEvent2, 0, 0);
                static_cast<CControl *>(m_buttons[5].widget)->SetTitle(g_payYesTitle);
                static_cast<CControl *>(m_buttons[6].widget)->SetTitle(g_payNoTitle);
            }
            m_messageType = (int)message;
            RECT rc = m_mapRect;
            OffsetRect(&rc, (int)m_mapShiftX, (int)m_mapShiftY);
            DrawIslandsFlags();
            rc = m_mapRect;
            OffsetRect(&rc, (int)m_mapPosX, (int)m_mapPosY);
            int shipX = (int)(m_shipX - m_mapShiftX + m_mapPosX - (float)(m_shipRect.right / 2));
            int shipY = (int)(m_shipY - m_mapShiftY + m_mapPosY - (float)(m_shipRect.bottom / 2));
            MapBlitClipped(m_canvasSurface, m_shipImage, &rc, shipX, shipY, 1);
            if (m_currentAnchor >= 0)
            {
                int anchorX = (int)(m_shipX - m_mapShiftX + m_mapPosX - (float)(m_anchorRect.right / 2));
                int anchorY = (int)(m_shipY - m_mapShiftY + m_mapPosY - (float)(m_anchorRect.bottom / 2));
                MapBlitClipped(m_canvasSurface, m_anchorTexture, &rc, anchorX, anchorY, 1);
            }
            RECT msgRect;
            msgRect.left = 0;
            msgRect.top = 0;
            msgRect.right = m_messageRect.right - m_messageRect.left;
            msgRect.bottom = m_messageRect.bottom - m_messageRect.top;
            if (g_mapMessageTexture2 < 0)
                g_mapMessageTexture2 = MapCreateSurface(&msgRect);
            MapBlitRectAt(g_mapMessageTexture2, m_canvasSurface, &m_messageRect, 0, 0, 0);
            MapBlitRect(g_mapMessageTexture2, m_messageTexture, &msgRect, 0);
            if (!txt)
                txt = g_emptyMessage;
            m_editMessages->SetText(txt);
            m_editMessages->SetEnabled(1);
            int msgNumber = m_messages[message].number;
            static_cast<CControl *>(m_buttons[4].widget)->SetEnabled(msgNumber == 1 ? 1 : 0);
            static_cast<CControl *>(m_buttons[5].widget)->SetEnabled(msgNumber == 0 ? 1 : 0);
            static_cast<CControl *>(m_buttons[6].widget)->SetEnabled(msgNumber == 0 ? 1 : 0);
            static_cast<CControl *>(m_buttons[11].widget)->SetEnabled(msgNumber == 4 ? 1 : 0);
            static_cast<CControl *>(m_buttons[12].widget)->SetEnabled(msgNumber == 4 ? 1 : 0);
            if (msgNumber == 3)
            {
                static_cast<CControl *>(m_buttons[7].widget)->SetEnabled(1);
                static_cast<CControl *>(m_buttons[8].widget)->SetEnabled(1);
                m_selectedNation = m_islands[m_nearIsland].nation;
                m_redraw = 1;
                return;
            }
        }
        m_redraw = 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logSetMessages);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logSetMessages);
        throw;
    }
}

void CMainMap::PressExit()
{
    try
    {
        if (g_firstMovePending == 0 || g_dispatch == 0)
        {
            StartNewSector(m_nearIsland);
        }
        else
        {
            g_api->SetupCursor((dword)g_savedCursorMode, 0);
            g_dispatch->table->Send_Message(g_dispatch, 0xBBA, 5, 0, 0);
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logPressExit);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logPressExit);
        throw;
    }
}

BOOL CMainMap::Sail2Island(long island)
{
    try
    {
        int islandIndex = m_visibleIslands[island];
        if (islandIndex != m_currentIsland)
        {
            int row = m_islands[islandIndex].mapCell / 20;
            int col = m_islands[islandIndex].mapCell - row * 20;
            m_targetX = (float)(col * 60 + 30);
            m_targetY = (float)(row * 60 + 30);
            if (g_pendingIslandOpen == 0)
                GoGoGo();
            m_currentIsland = islandIndex;
            DrawIslands();
            return 1;
        }
        return 0;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logSail2Island);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logSail2Island);
        throw;
    }
}

BOOL CMainMap::TryBuntInSea()
{
    try
    {
        if (g_player->m_reputationScore < -0x23)
            g_player->m_reputationScore = -0x23;
        if (g_player->m_reputationScore < -0x1E)
        {
            int limit = (abs(g_player->m_reputationScore) - 0x1E) * 6;
            if (limit != 0)
            {
                if ((int)(rand() % limit) == (limit >> 1))
                {
                    m_pendingMessage = 0xC;
                    return 1;
                }
            }
        }
        return 0;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logTryBuntInSea);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logTryBuntInSea);
        throw;
    }
    return 0;
}

void CMainMap::TryBunt()
{
    try
    {
        if (g_player->m_reputationScore < -0x23)
            g_player->m_reputationScore = -0x23;
        if (g_player->m_reputationScore < 0)
        {
            for (int i = 1; i < abs(g_player->m_reputationScore); ++i)
            {
                if ((rand() % 100) == 0x32)
                {
                    m_pendingMessage = 0xC;
                    break;
                }
            }
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logTryBunt);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logTryBunt);
        throw;
    }
}

void CMainMap::ProcessButtonYes()
{
    try
    {
        SetMessages(0, 0, 0);
        switch (m_messageType)
        {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 9:
            case 10:
                m_eventType = m_messageType;
                g_dispatch->table->Send_Message(g_dispatch, 0x204, 5, 0, g_eventTagYes, 0xE8, &m_eventType);
                StartNewSector(m_nearIsland);
                break;
            case 6:
            case 0x20:
            {
                int salary = m_crewSalary;
                int gold = g_player->m_gold;
                if (salary <= gold)
                {
                    m_crewAngryFlag = 0;
                    g_player->m_gold = gold - salary;
                }
                else
                {
                    m_crewAngryFlag = 1;
                    m_pendingMessage = 0x21;
                }
                break;
            }
            case 0xC:
                g_dispatch->table->Send_Message(g_dispatch, 0xBD3, 5, 0, g_buntEventTag, 7, g_buntEventString);
                break;
            case 0x21:
                g_player->m_reputationScore -= 5;
                m_pendingMessage = 0xB;
                break;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logProcessButtonYes);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logProcessButtonYes);
        throw;
    }
}

long CMainMap::SetReputationMessage()
{
    try
    {
        int bucket;
        int msg;
        REPUTATION_RANGE range = {10, -3, 3};
        if (g_player->m_reputationScore < 0)
            bucket = (g_player->m_reputationScore - 5) / range.step;
        else
            bucket = (g_player->m_reputationScore + 5) / range.step;
        if (bucket < range.minLevel)
            bucket = range.minLevel;
        else if (bucket > range.maxLevel)
            bucket = range.maxLevel;
        bucket += 3;
        msg = bucket + 0x22;
        return msg;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logSetReputationMessage);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logSetReputationMessage);
        throw;
    }
}

void __fastcall CMainMap::ButtonCallback(CButton *b, char *Temp)
{
    CButton *button = static_cast<CButton *>(static_cast<CControl *>(b));
    CMainMap *owner = reinterpret_cast<CMainMap *>(Temp);
    try
    {
        int pressed = (button->m_result == 1) ? 1 : 0;
        button->m_result = 0;
        int oldState = button->m_state;
        int dragStep = button->m_dragStep;
        button->m_dragStep = 0;
        if (pressed || dragStep)
        {
            switch (button->m_id)
            {
                case 9:
                {
                    for (int scrollStep = 0; scrollStep < dragStep; ++scrollStep)
                    {
                        CScrollBar *scroll = owner->m_scroll;
                        if (scroll->m_scrollPos > 0)
                            scroll->SetScrollPos(scroll->m_scrollPos - 1);
                        owner->DrawIslands();
                    }
                    break;
                }
                case 10:
                {
                    for (int scrollStep = 0; scrollStep < dragStep; ++scrollStep)
                    {
                        CScrollBar *scroll = owner->m_scroll;
                        if (scroll->m_scrollPos + scroll->m_pageSize < scroll->m_scrollMax)
                            scroll->SetScrollPos(scroll->m_scrollPos + 1);
                        owner->DrawIslands();
                    }
                    break;
                }
                case 4:
                case 5:
                case 11:
                    owner->ProcessButtonYes();
                    break;
                case 8:
                    owner->StartNewSector(owner->m_nearIsland);
                    break;
                case 6:
                case 12:
                {
                    owner->m_savedState[6] = -1;
                    owner->m_patternNations[0] = -1;
                    owner->m_patternNations[1] = -1;
                    for (int patternIndex = 0; patternIndex < 24; ++patternIndex)
                    {
                        owner->m_enemyPatterns[0][patternIndex] = -1;
                        owner->m_enemyPatterns[1][patternIndex] = -1;
                    }
                    if (owner->m_messageType == 0x20)
                    {
                        g_player->m_reputationScore -= 5;
                        owner->m_crewAngryFlag = 1;
                        owner->m_pendingMessage = 0xB;
                    }
                    owner->SetMessages(0, 0, 0);
                    if (owner->m_messageType == 6)
                    {
                        g_player->m_reputationScore -= 5;
                        owner->m_crewAngryFlag = 1;
                        owner->m_pendingMessage = 0xB;
                    }
                    break;
                }
                case 7:
                    owner->m_patternNations[0] = -1;
                    owner->m_patternNations[1] = -1;
                    owner->SetMessages(0, 0, 0);
                    break;
                case 0:
                    owner->PressExit();
                    break;
            }
        }
        int action = button->m_id;
        if (action >= 0 && action < 20)
            MapBlitImage(owner->m_canvasSurface, owner->m_buttons[action].surfaces[oldState], button->m_rect.left,
                         button->m_rect.top, 1);
        owner->m_redraw = 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logButtonCallback);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logButtonCallback);
        throw;
    }
}

void __fastcall CMainMap::EditCallback(CEdit *e, char *Temp)
{
    CEdit *edit = static_cast<CEdit *>(static_cast<CControl *>(e));
    CMainMap *owner = reinterpret_cast<CMainMap *>(Temp);
    try
    {
        owner->m_redraw = 1;
        RECT rc = edit->m_rect;
        MapBlitScaled(owner->m_canvasSurface, owner->m_backgroundSurface, &rc, 0, 0, 0);
        int lineCount = edit->m_lineCount;
        int visible = edit->m_visibleLines;
        int shown = (lineCount > visible) ? visible : lineCount;
        int block = shown * edit->m_measuredHeight;
        int top = edit->m_rect.top;
        int remaining = edit->m_rect.bottom - top - block;
        int bottomPad = (int)((float)remaining * g_half);
        int baseY = bottomPad + top;
        int x = (int)((float)(edit->m_rect.left + edit->m_rect.right) * g_half);
        char text[1024];
        for (int i = edit->m_topLine; i < edit->m_topLine + visible; ++i)
        {
            if (i >= lineCount)
                continue;
            TEXT_LINE *line = &edit->m_lines[i];
            size_t count = (size_t)line->count;
            strncpy(text, line->start, count);
            text[count] = 0;
            int y = (i - edit->m_topLine) * edit->m_measuredHeight + baseY;
            MapDrawText(g_font, edit->m_fontName, edit->m_fontSize, owner->m_canvasSurface, x, y, 1, 1,
                        (COLORREF)edit->m_color, g_editTextFormat, text);
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logEditCallback);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logEditCallback);
        throw;
    }
}

void __fastcall CMainMap::EditMessagesCallback(CEdit *e, char *Temp)
{
    CEdit *edit = static_cast<CEdit *>(static_cast<CControl *>(e));
    CMainMap *owner = reinterpret_cast<CMainMap *>(Temp);
    try
    {
        owner->m_redraw = 1;
        RECT mr = owner->m_messageRect;
        g_messageEditRect = edit->m_rect;
        MapBlitImage(owner->m_canvasSurface, g_mapMessageTexture2, mr.left, mr.top, 0);
        int lineCount = edit->m_lineCount;
        int visible = edit->m_visibleLines;
        int shown = (lineCount > visible) ? visible : lineCount;
        int block = shown * edit->m_lineHeight;
        int top = edit->m_rect.top;
        int remaining = edit->m_rect.bottom - top - block;
        int bottomPad = (int)((float)remaining * g_half);
        int baseY = bottomPad + top;
        int x = (int)((float)(edit->m_rect.left + edit->m_rect.right) * g_half);
        char text[1024];
        for (int i = edit->m_topLine; i < edit->m_topLine + visible; ++i)
        {
            if (i >= lineCount)
                continue;
            TEXT_LINE *line = &edit->m_lines[i];
            size_t count = (size_t)line->count;
            strncpy(text, line->start, count);
            text[count] = 0;
            int y = (i - edit->m_topLine) * edit->m_lineHeight + baseY;
            MapDrawText(g_font, edit->m_fontName, edit->m_fontSize, owner->m_canvasSurface, x, y, 1, 1,
                        (COLORREF)edit->m_color, g_editMessagesTextFormat, text);
        }

        static_cast<CControl *>(owner->m_buttons[4].widget)->Update();
        static_cast<CControl *>(owner->m_buttons[5].widget)->Update();
        static_cast<CControl *>(owner->m_buttons[6].widget)->Update();
        static_cast<CControl *>(owner->m_buttons[11].widget)->Update();
        static_cast<CControl *>(owner->m_buttons[12].widget)->Update();
        static_cast<CControl *>(owner->m_buttons[7].widget)->Update();
        static_cast<CControl *>(owner->m_buttons[8].widget)->Update();
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logEditMessagesCallback);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logEditMessagesCallback);
        throw;
    }
}

void __fastcall CMainMap::EditAnchorCallback(CEdit *e, char *Temp)
{
    try
    {
        CMainMap *owner = reinterpret_cast<CMainMap *>(Temp);
        if (e->m_result == 100 && owner->m_messageOpen == 0)
        {
            int line = e->m_clickLine;
            if (line < 0 || line >= owner->m_anchorCount)
                return;
            if (owner->m_currentAnchor < 0)
            {
                g_soundApi->PlaySoundByName(g_soundAnchor, 0, 0);
                owner->m_currentAnchor = line;
                owner->m_timeFactor = 20.0f;
                if (owner->m_anchors[owner->m_currentAnchor].island != -2)
                {
                    if (owner->m_anchors[owner->m_currentAnchor].island == -1 && g_player->m_time.dateParts[2] == 6)
                        g_player->m_time.dateParts[2] = 7;
                }
                else if (g_player->m_time.dateParts[2] == 0x12)
                {
                    g_player->m_time.dateParts[2] = 0x13;
                }
                if (owner->m_anchors[owner->m_currentAnchor].island > 0)
                    owner->m_anchorExpireDay =
                        (dword)(g_player->m_time.dateParts[3] + owner->m_anchors[owner->m_currentAnchor].island) % 0x1F;
                owner->DrawAnchors();
                owner->SetMessages(1, 7, owner->m_messages[7].text);
                g_firstMovePending = 0;
            }
            owner->m_redraw = 1;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logEditAnchorCallback);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logEditAnchorCallback);
        throw;
    }
}

void __fastcall CMainMap::EditIslandCallback(CEdit *e, char *Temp)
{
    try
    {
        CMainMap *owner = reinterpret_cast<CMainMap *>(Temp);
        if (e->m_result == 100 && owner->m_messageOpen == 0)
        {
            int line = e->m_clickLine;
            if (line < 0 || line >= owner->m_visibleIslandCount)
                return;
            owner->m_pendingSectorStart = 1;
            if (owner->Sail2Island(line))
                owner->m_redraw = 1;
        }
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace(g_logEditIslandCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_logEditIslandCallback);
        throw;
    }
}
