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
        if (m_messageOpen != 0)
        {
            if (flag)
                return;
        }
        else
        {
            if (flag && m_pendingMessage >= 0 && m_pendingMessage != message)
                return;
        }
        m_messageOpen = flag;
        if (flag)
        {
            ((MAP_PLAYER_TIME *)&g_player->m_date)->TimeSet(0.0f);
            static_cast<CButton *>(m_buttons[0].widget)->SetEnabledState(0);
            static_cast<CControl *>(m_buttons[11].widget)->SetTitle("click");
            static_cast<CControl *>(m_buttons[12].widget)->SetTitle("click");
            static_cast<CControl *>(m_buttons[5].widget)->SetTitle("click");
            static_cast<CControl *>(m_buttons[6].widget)->SetTitle("click");
            if (message == MAP_MESSAGE_CREW_SALARY)
            {
                g_soundApi->PlaySoundByName("mapevent2", 0, 0);
                static_cast<CControl *>(m_buttons[5].widget)->SetTitle("pay_yes");
                static_cast<CControl *>(m_buttons[6].widget)->SetTitle("pay_no");
            }
            m_messageType = (int)message;
            RECT rc = m_mapRect;
            OffsetRect(&rc, (int)m_mapShiftX, (int)m_mapShiftY);
            DrawIslandsFlags();
            rc = m_mapRect;
            OffsetRect(&rc, (int)m_mapPosX, (int)m_mapPosY);
            MapBlitClipped(m_canvasSurface, m_shipImage, &rc,
                           (int)(m_shipX - m_mapShiftX + m_mapPosX - (float)(m_shipRect.right / 2)),
                           (int)(m_shipY - m_mapShiftY + m_mapPosY - (float)(m_shipRect.bottom / 2)), 1);
            if (m_currentAnchor >= 0)
            {
                MapBlitClipped(m_canvasSurface, m_anchorTexture, &rc,
                               (int)(m_shipX - m_mapShiftX + m_mapPosX - (float)(m_anchorRect.right / 2)),
                               (int)(m_shipY - m_mapShiftY + m_mapPosY - (float)(m_anchorRect.bottom / 2)), 1);
            }
            rc = m_messageRect;
            rc.right -= rc.left;
            rc.bottom -= rc.top;
            rc.left = 0;
            rc.top = 0;
            if (g_mapMessageTexture2 < 0)
                g_mapMessageTexture2 = MapCreateSurface(&rc);
            MapBlitRectAt(g_mapMessageTexture2, m_canvasSurface, &m_messageRect, 0, 0, 0);
            MapBlitRect(g_mapMessageTexture2, m_messageTexture, &rc, 0);
            m_editMessages->SetText(txt ? txt : g_emptyMessage);
            m_editMessages->SetEnabled(1);
            static_cast<CControl *>(m_buttons[4].widget)
                ->SetEnabled(m_messages[message].number == MAP_MESSAGE_BUTTON_OK ? 1 : 0);
            static_cast<CControl *>(m_buttons[5].widget)
                ->SetEnabled(m_messages[message].number == MAP_MESSAGE_BUTTON_ENGAGE_IGNORE ? 1 : 0);
            static_cast<CControl *>(m_buttons[6].widget)
                ->SetEnabled(m_messages[message].number == MAP_MESSAGE_BUTTON_ENGAGE_IGNORE ? 1 : 0);
            static_cast<CControl *>(m_buttons[11].widget)
                ->SetEnabled(m_messages[message].number == MAP_MESSAGE_BUTTON_YES_NO ? 1 : 0);
            static_cast<CControl *>(m_buttons[12].widget)
                ->SetEnabled(m_messages[message].number == MAP_MESSAGE_BUTTON_YES_NO ? 1 : 0);
            if (m_messages[message].number == MAP_MESSAGE_BUTTON_ISLAND_MENU)
            {
                static_cast<CControl *>(m_buttons[7].widget)->SetEnabled(1);
                static_cast<CControl *>(m_buttons[8].widget)->SetEnabled(1);
                m_selectedNation = m_islands[m_nearIsland].nation;
            }
            m_redraw = 1;
        }
        else
        {
            static_cast<CButton *>(m_buttons[0].widget)->SetEnabledState(1);
            m_editMessages->SetEnabled(0);
            static_cast<CControl *>(m_buttons[4].widget)->SetEnabled(0);
            static_cast<CControl *>(m_buttons[5].widget)->SetEnabled(0);
            static_cast<CControl *>(m_buttons[6].widget)->SetEnabled(0);
            static_cast<CControl *>(m_buttons[11].widget)->SetEnabled(0);
            static_cast<CControl *>(m_buttons[12].widget)->SetEnabled(0);
            static_cast<CControl *>(m_buttons[7].widget)->SetEnabled(0);
            static_cast<CControl *>(m_buttons[8].widget)->SetEnabled(0);
            m_redraw = 1;
        }
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_logSetMessages);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logSetMessages);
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
            g_dispatch->table->Send_Message(g_dispatch, MSG_CORE_RETURN_TO_MAIN_MENU, 5, 0, 0);
        }
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_logPressExit);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logPressExit);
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
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_logSail2Island);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logSail2Island);
        throw;
    }
}

BOOL CMainMap::TryBuntInSea()
{
    try
    {
        if (g_player->m_profile.m_reputation < -0x23)
            g_player->m_profile.m_reputation = -0x23;
        if (g_player->m_profile.m_reputation < -0x1E)
        {
            int limit = (abs(g_player->m_profile.m_reputation) - 0x1E) * 6;
            if (limit != 0)
            {
                if ((int)(rand() % limit) == (limit >> 1))
                {
                    m_pendingMessage = MAP_MESSAGE_MUTINY;
                    return 1;
                }
            }
        }
        return 0;
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_logTryBuntInSea);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logTryBuntInSea);
        throw;
    }
    return 0;
}

void CMainMap::TryBunt()
{
    try
    {
        if (g_player->m_profile.m_reputation < -0x23)
            g_player->m_profile.m_reputation = -0x23;
        if (g_player->m_profile.m_reputation < 0)
        {
            for (int i = 1; i < abs(g_player->m_profile.m_reputation); ++i)
            {
                if ((rand() % 100) == 0x32)
                {
                    m_pendingMessage = MAP_MESSAGE_MUTINY;
                    break;
                }
            }
        }
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_logTryBunt);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logTryBunt);
        throw;
    }
}

void CMainMap::ProcessButtonYes()
{
    try
    {
        SetMessages(0, MAP_MESSAGE_NONE, 0);
        switch (m_messageType)
        {
            case MAP_MESSAGE_NOT_ENOUGH_MONEY:
                g_player->m_profile.m_reputation -= 5;
                m_pendingMessage = MAP_MESSAGE_REPUTATION_DOWN;
                break;
            case MAP_MESSAGE_CREW_SALARY:
                if (m_crewSalary > g_player->m_profile.m_items[0])
                {
                    m_crewAngryFlag = 1;
                    m_pendingMessage = MAP_MESSAGE_NOT_ENOUGH_MONEY;
                }
                else
                {
                    m_crewAngryFlag = 0;
                    g_player->m_profile.m_items[0] -= m_crewSalary;
                }
                break;
            case MAP_MESSAGE_WEEK_MONEY:
                if (m_crewSalary > g_player->m_profile.m_items[0])
                {
                    m_crewAngryFlag = 1;
                    m_pendingMessage = MAP_MESSAGE_NOT_ENOUGH_MONEY;
                }
                else
                {
                    m_crewAngryFlag = 0;
                    g_player->m_profile.m_items[0] -= m_crewSalary;
                }
                break;
            case MAP_MESSAGE_MUTINY:
                g_dispatch->table->Send_Message(g_dispatch, MSG_CORE_PLAY_CINEMA, 5, 0, "s", 7, "BuntR1");
                break;
            case MAP_MESSAGE_FLEET_ON_HORIZON:
            case MAP_MESSAGE_MERCHANT:
            case MAP_MESSAGE_PIRATES_ON_HORIZON:
            case MAP_MESSAGE_ATTACKED_BY_SHIPS:
            case MAP_MESSAGE_ATTACKED_BY_PIRATES:
            case MAP_MESSAGE_STORM_WARNING:
            case MAP_MESSAGE_WAR:
            case MAP_MESSAGE_TORNADO:
                m_eventType = m_messageType;
                g_dispatch->table->Send_Message(g_dispatch, MSG_CORE_SET_INTERFACE_DATA, 5, 0, "s", 0xE8, &m_eventType);
                StartNewSector(m_nearIsland);
                break;
        }
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_logProcessButtonYes);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logProcessButtonYes);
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
        if (g_player->m_profile.m_reputation < 0)
            bucket = (g_player->m_profile.m_reputation - 5) / range.step;
        else
            bucket = (g_player->m_profile.m_reputation + 5) / range.step;
        if (bucket < range.minLevel)
            bucket = range.minLevel;
        else if (bucket > range.maxLevel)
            bucket = range.maxLevel;
        bucket += 3;
        msg = bucket + MAP_MESSAGE_REPUTATION_BASE;
        return msg;
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_logSetReputationMessage);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logSetReputationMessage);
        throw;
    }
}

void __fastcall CMainMap::ButtonCallback(CButton *b, char *Temp)
{
    try
    {
        CMainMap *owner = reinterpret_cast<CMainMap *>(Temp);
        int isPressed = b->m_result == 1;
        b->m_result = 0;
        int oldState = b->m_state;
        int dragStep = b->m_dragStep;
        b->m_dragStep = 0;
        if (isPressed || dragStep)
        {
            int scrollStep;
            switch (b->m_id)
            {
                case 9:
                {
                    for (scrollStep = 0; scrollStep < dragStep; ++scrollStep)
                    {
                        if (owner->m_scroll->m_scrollPos > 0)
                            owner->m_scroll->SetScrollPos(owner->m_scroll->m_scrollPos - 1);
                        owner->DrawIslands();
                    }
                    break;
                }
                case 10:
                {
                    for (scrollStep = 0; scrollStep < dragStep; ++scrollStep)
                    {
                        if (owner->m_scroll->m_scrollPos + owner->m_scroll->m_pageSize < owner->m_scroll->m_scrollMax)
                            owner->m_scroll->SetScrollPos(owner->m_scroll->m_scrollPos + 1);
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
                    memset(owner->m_enemyPatterns[0], -1, sizeof(owner->m_enemyPatterns[0]));
                    memset(owner->m_enemyPatterns[1], -1, sizeof(owner->m_enemyPatterns[1]));
                    if (owner->m_messageType == MAP_MESSAGE_WEEK_MONEY)
                    {
                        g_player->m_profile.m_reputation -= 5;
                        owner->m_crewAngryFlag = 1;
                        owner->m_pendingMessage = MAP_MESSAGE_REPUTATION_DOWN;
                    }
                    owner->SetMessages(0, MAP_MESSAGE_NONE, 0);
                    if (owner->m_messageType == MAP_MESSAGE_CREW_SALARY)
                    {
                        g_player->m_profile.m_reputation -= 5;
                        owner->m_crewAngryFlag = 1;
                        owner->m_pendingMessage = MAP_MESSAGE_REPUTATION_DOWN;
                    }
                    break;
                }
                case 7:
                    owner->m_patternNations[0] = -1;
                    owner->m_patternNations[1] = -1;
                    owner->SetMessages(0, MAP_MESSAGE_NONE, 0);
                    break;
                case 0:
                    owner->PressExit();
                    break;
            }
        }
        MapBlitImage(owner->m_canvasSurface, owner->m_buttons[b->m_id].surfaces[oldState], b->m_rect.left,
                     b->m_rect.top, 1);
        owner->m_redraw = 1;
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_logButtonCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logButtonCallback);
        throw;
    }
}

void __fastcall CMainMap::EditCallback(CEdit *e, char *Temp)
{
    try
    {
        CMainMap *mapOwner = reinterpret_cast<CMainMap *>(Temp);
        mapOwner->m_redraw = 1;
        RECT rc = e->m_rect;
        MapBlitScaled(mapOwner->m_canvasSurface, mapOwner->m_backgroundSurface, &rc, 0, 0, 0);
        const char *sourceText = (e->m_mode == 1) ? e->m_maskedText : e->m_text;
        int top = e->m_rect.top;
        int textBlock =
            ((e->m_lineCount > e->m_visibleLines) ? e->m_visibleLines : e->m_lineCount) * e->m_measuredHeight;
        int bottom = (int)((float)(e->m_rect.bottom - e->m_rect.top - textBlock) * g_half);
        char text[256];
        for (int i = e->m_topLine; i < e->m_topLine + e->m_visibleLines; ++i)
        {
            if (i >= e->m_lineCount)
                continue;
            strncpy(text, e->m_lines[i].start, e->m_lines[i].count);
            text[e->m_lines[i].count] = 0;
            MapDrawText(g_font, e->m_fontName, e->m_fontSize, mapOwner->m_canvasSurface,
                        (int)((float)(e->m_rect.left + e->m_rect.right) * g_half),
                        (i - e->m_topLine) * e->m_measuredHeight + bottom + top, 1, 1, (COLORREF)e->m_color, "%s",
                        text);
        }
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_logEditCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logEditCallback);
        throw;
    }
}

void __fastcall CMainMap::EditMessagesCallback(CEdit *e, char *Temp)
{
    try
    {
        CMainMap *mapOwner = reinterpret_cast<CMainMap *>(Temp);
        mapOwner->m_redraw = 1;
        RECT rc = mapOwner->m_messageRect;
        g_messageEditRect = e->m_rect;
        MapBlitImage(mapOwner->m_canvasSurface, g_mapMessageTexture2, rc.left, rc.top, 0);
        const char *sourceText = (e->m_mode == 1) ? e->m_maskedText : e->m_text;
        int top = e->m_rect.top;
        int textBlock = ((e->m_lineCount > e->m_visibleLines) ? e->m_visibleLines : e->m_lineCount) * e->m_lineHeight;
        int bottom = (int)((float)(e->m_rect.bottom - e->m_rect.top - textBlock) * g_half);
        char text[256];
        for (int i = e->m_topLine; i < e->m_topLine + e->m_visibleLines; ++i)
        {
            if (i >= e->m_lineCount)
                continue;
            strncpy(text, e->m_lines[i].start, e->m_lines[i].count);
            text[e->m_lines[i].count] = 0;
            MapDrawText(g_font, e->m_fontName, e->m_fontSize, mapOwner->m_canvasSurface,
                        (int)((float)(e->m_rect.left + e->m_rect.right) * g_half),
                        (i - e->m_topLine) * e->m_lineHeight + bottom + top, 1, 1, (COLORREF)e->m_color, "%s", text);
        }

        static_cast<CControl *>(mapOwner->m_buttons[4].widget)->Update();
        static_cast<CControl *>(mapOwner->m_buttons[5].widget)->Update();
        static_cast<CControl *>(mapOwner->m_buttons[6].widget)->Update();
        static_cast<CControl *>(mapOwner->m_buttons[11].widget)->Update();
        static_cast<CControl *>(mapOwner->m_buttons[12].widget)->Update();
        static_cast<CControl *>(mapOwner->m_buttons[7].widget)->Update();
        static_cast<CControl *>(mapOwner->m_buttons[8].widget)->Update();
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_logEditMessagesCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logEditMessagesCallback);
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
                g_soundApi->PlaySoundByName("yakor", 0, 0);
                owner->m_currentAnchor = line;
                owner->m_timeFactor = 20.0f;
                if (owner->m_anchors[owner->m_currentAnchor].island != -2)
                {
                    if (owner->m_anchors[owner->m_currentAnchor].island == -1
                        && ((MAP_PLAYER_TIME *)&g_player->m_date)->m_hour == 6)
                        ((MAP_PLAYER_TIME *)&g_player->m_date)->m_hour = 7;
                }
                else if (((MAP_PLAYER_TIME *)&g_player->m_date)->m_hour == 0x12)
                {
                    ((MAP_PLAYER_TIME *)&g_player->m_date)->m_hour = 0x13;
                }
                if (owner->m_anchors[owner->m_currentAnchor].island > 0)
                    owner->m_anchorExpireDay = (dword)(((MAP_PLAYER_TIME *)&g_player->m_date)->m_day
                                                       + owner->m_anchors[owner->m_currentAnchor].island)
                                               % 0x1F;
                owner->DrawAnchors();
                owner->SetMessages(1, MAP_MESSAGE_ANCHOR, owner->m_messages[MAP_MESSAGE_ANCHOR].text);
                g_firstMovePending = 0;
            }
            owner->m_redraw = 1;
        }
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_logEditAnchorCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logEditAnchorCallback);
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
        g_log->AppendTrace((void *)g_logEditIslandCallback);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logEditIslandCallback);
        throw;
    }
}
