// CMainMap messages, callbacks, and event helpers.
#include <windows.h>
#include "ui_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"

void CMainMap::SetMessages(BOOL flag, long message, char *text)
{
    try
    {
        if (flag && (g_mapFlag100559F4 || m_55788 != 0))
            return;
        if (m_064 == 0)
        {
            if (flag && m_167C40 >= 0 && m_167C40 != message)
                return;
        }
        else if (flag)
        {
            return;
        }
        m_064 = flag;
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
            static_cast<CControl *>(m_buttons[11].widget)->SetTitle(aClick);
            static_cast<CControl *>(m_buttons[12].widget)->SetTitle(aClick_0);
            static_cast<CControl *>(m_buttons[5].widget)->SetTitle(aClick_1);
            static_cast<CControl *>(m_buttons[6].widget)->SetTitle(aClick_2);
            if (message == 6)
            {
                g_api3->v01(aMapevent2, 0, 0);
                static_cast<CControl *>(m_buttons[5].widget)->SetTitle(aPayYes);
                static_cast<CControl *>(m_buttons[6].widget)->SetTitle(aPayNo);
            }
            m_167C34 = (int)message;
            RECT rc = m_mapRect;
            OffsetRect(&rc, (int)m_167BD4, (int)m_167BD8);
            DrawIslandsFlags();
            rc = m_mapRect;
            OffsetRect(&rc, (int)m_167BCC, (int)m_167BD0);
            int shipX = (int)(m_167BAC - m_167BD4 + m_167BCC - (float)(m_shipRect.right / 2));
            int shipY = (int)(m_167BB0 - m_167BD8 + m_167BD0 - (float)(m_shipRect.bottom / 2));
            MapBlitClipped(m_008, m_167BF4, &rc, shipX, shipY, 1);
            if (m_currentAnchor >= 0)
            {
                int ax = (int)(m_167BAC - m_167BD4 + m_167BCC - (float)(m_anchorRect.right / 2));
                int ay = (int)(m_167BB0 - m_167BD8 + m_167BD0 - (float)(m_anchorRect.bottom / 2));
                MapBlitClipped(m_008, m_anchorTexture, &rc, ax, ay, 1);
            }
            RECT msgRect;
            msgRect.left = 0;
            msgRect.top = 0;
            msgRect.right = m_messageRect.right - m_messageRect.left;
            msgRect.bottom = m_messageRect.bottom - m_messageRect.top;
            if (g_mapMessageTexture2 < 0)
                g_mapMessageTexture2 = MapCreateSurface(&msgRect);
            MapBlitRectAt(g_mapMessageTexture2, m_008, &m_messageRect, 0, 0, 0);
            MapBlitRect(g_mapMessageTexture2, m_5685C, &msgRect, 0);
            if (!text)
                text = g_2075C;
            m_editMessages->SetText(text);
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
                m_167C38 = m_islands[m_2E938].nation;
                m_038 = 1;
                return;
            }
        }
        m_038 = 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapSe);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapSe);
        throw;
    }
}

void CMainMap::PressExit()
{
    try
    {
        if (g_unk_1e200 == 0 || g_dispatch == 0)
        {
            StartNewSector(m_2E938);
        }
        else
        {
            g_api->v77((dword)g_207C8, 0);
            g_dispatch->table->event(g_dispatch, 0xBBA, 5, 0, 0);
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapPr_0);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapPr_0);
        throw;
    }
}

BOOL CMainMap::Sail2Island(long island)
{
    try
    {
        int islandIndex = m_visibleIslands[island];
        if (islandIndex == m_currentIsland)
            return 0;
        int cell = m_islands[islandIndex].mapCell;
        m_167BBC = (float)((cell % 20) * 60 + 30);
        m_167BC0 = (float)((cell / 20) * 60 + 30);
        if (g_mapFlag100559F4 == 0)
            GoGoGo();
        m_currentIsland = islandIndex;
        DrawIslands();
        return 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aBoolCmainmapSa);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aBoolCmainmapSa);
        throw;
    }
}

BOOL CMainMap::TryBuntInSea()
{
    try
    {
        if (g_player->unk_3D8 < -0x23)
            g_player->unk_3D8 = -0x23;
        int rep = g_player->unk_3D8;
        if (rep < -0x1E)
        {
            int limit = (-rep - 0x1E) * 6;
            if (limit != 0)
            {
                if ((int)(rand() % limit) == limit / 2)
                {
                    m_167C40 = 0xC;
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
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapTr);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapTr);
        throw;
    }
    return 0;
}

void CMainMap::TryBunt()
{
    try
    {
        if (g_player->unk_3D8 < -0x23)
            g_player->unk_3D8 = -0x23;
        if (g_player->unk_3D8 < 0)
        {
            int rep = -g_player->unk_3D8;
            for (int i = 1; i < rep; ++i)
            {
                int r = rand();
                if ((r % 100) == 0x32)
                {
                    m_167C40 = 0xC;
                    break;
                }
            }
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapTr_0);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapTr_0);
        throw;
    }
}

void CMainMap::ProcessButtonYes()
{
    try
    {
        SetMessages(0, 0, 0);
        switch (m_167C34)
        {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 9:
            case 10:
                m_5578C = m_167C34;
                g_dispatch->table->event(g_dispatch, 0x204, 5, 0, aS_9, 0xE8, &m_5578C);
                StartNewSector(m_2E938);
                break;
            case 6:
            case 0x20:
            {
                int cost = m_167C44;
                int hp = g_player->unk_1D4;
                if (cost <= hp)
                {
                    m_167C48 = 0;
                    g_player->unk_1D4 = hp - cost;
                }
                else
                {
                    m_167C48 = 1;
                    m_167C40 = 0x21;
                }
                break;
            }
            case 0xC:
                g_dispatch->table->event(g_dispatch, 0xBD3, 5, 0, aS_8, 7, aBuntr1);
                break;
            case 0x21:
                g_player->unk_3D8 -= 5;
                m_167C40 = 0xB;
                break;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapPr);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapPr);
        throw;
    }
}

long CMainMap::SetReputationMessage()
{
    try
    {
        int rep = g_player->unk_3D8;
        int q;
        if (rep < 0)
            q = (rep - 5) / 6;
        else
            q = (rep + 5) / 6;
        if (q < -3)
            q = -3;
        else if (q > 3)
            q = 3;
        q += 3;
        return q + 0x22;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aLongCmainmapSe);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aLongCmainmapSe);
        throw;
    }
}

void __fastcall MapButtonCallback(void *sender_, dword user)
{
    CButton *button = static_cast<CButton *>(static_cast<CControl *>(sender_));
    CMainMap *owner = reinterpret_cast<CMainMap *>(user);
    try
    {
        int pressed = (button->m_24 == 1) ? 1 : 0;
        button->m_24 = 0;
        int oldState = button->m_20;
        int dragStep = button->m_dragStep;
        button->m_dragStep = 0;
        if (pressed || dragStep)
        {
            switch (button->m_1C)
            {
                case 9:
                {
                    for (int si1 = 0; si1 < dragStep; ++si1)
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
                    for (int si2 = 0; si2 < dragStep; ++si2)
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
                    owner->StartNewSector(owner->m_2E938);
                    break;
                case 6:
                case 12:
                {
                    owner->m_55858[6] = -1;
                    owner->m_55790[0] = -1;
                    owner->m_55790[1] = -1;
                    for (int si3 = 0; si3 < 24; ++si3)
                    {
                        owner->m_enemyPatterns[0][si3] = -1;
                        owner->m_enemyPatterns[1][si3] = -1;
                    }
                    if (owner->m_167C34 == 0x20)
                    {
                        g_player->unk_3D8 -= 5;
                        owner->m_167C48 = 1;
                        owner->m_167C40 = 0xB;
                    }
                    owner->SetMessages(0, 0, 0);
                    if (owner->m_167C34 == 6)
                    {
                        g_player->unk_3D8 -= 5;
                        owner->m_167C48 = 1;
                        owner->m_167C40 = 0xB;
                    }
                    break;
                }
                case 7:
                    owner->m_55790[0] = -1;
                    owner->m_55790[1] = -1;
                    owner->SetMessages(0, 0, 0);
                    break;
                case 0:
                    owner->PressExit();
                    break;
            }
        }
        int action = button->m_1C;
        if (action >= 0 && action < 20)
            MapBlitImage(owner->m_008, owner->m_buttons[action].surfaces[oldState], button->m_rect.left,
                         button->m_rect.top, 1);
        owner->m_038 = 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapBu);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapBu);
        throw;
    }
}

void __fastcall MapEditCallback(void *sender_, dword user)
{
    CEdit *edit = static_cast<CEdit *>(static_cast<CControl *>(sender_));
    CMainMap *owner = reinterpret_cast<CMainMap *>(user);
    try
    {
        owner->m_038 = 1;
        RECT rc = edit->m_rect;
        MapBlitScaled(owner->m_008, owner->m_004, &rc, 0, 0, 0);
        int lineCount = edit->m_lineCount;
        int visible = edit->m_visibleLines;
        int shown = (lineCount > visible) ? visible : lineCount;
        int block = shown * edit->m_measuredHeight;
        int top = edit->m_rect.top;
        int remaining = edit->m_rect.bottom - top - block;
        int bottomPad = (int)((float)remaining * flt_1001ba90);
        int baseY = bottomPad + top;
        int x = (int)((float)(edit->m_rect.left + edit->m_rect.right) * flt_1001ba90);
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
            MapDrawText(g_font, edit->m_fontName, edit->m_fontSize, owner->m_008, x, y, 1, 1, (COLORREF)edit->m_color,
                        aS_10, text);
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapEd);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapEd);
        throw;
    }
}

void __fastcall MapEditMessagesCallback(void *sender_, dword user)
{
    CEdit *edit = static_cast<CEdit *>(static_cast<CControl *>(sender_));
    CMainMap *owner = reinterpret_cast<CMainMap *>(user);
    try
    {
        owner->m_038 = 1;
        RECT mr = owner->m_messageRect;
        g_20720Rect = edit->m_rect;
        MapBlitImage(owner->m_008, g_mapMessageTexture2, mr.left, mr.top, 0);
        int lineCount = edit->m_lineCount;
        int visible = edit->m_visibleLines;
        int shown = (lineCount > visible) ? visible : lineCount;
        int block = shown * edit->m_lineHeight;
        int top = edit->m_rect.top;
        int remaining = edit->m_rect.bottom - top - block;
        int bottomPad = (int)((float)remaining * flt_1001ba90);
        int baseY = bottomPad + top;
        int x = (int)((float)(edit->m_rect.left + edit->m_rect.right) * flt_1001ba90);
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
            MapDrawText(g_font, edit->m_fontName, edit->m_fontSize, owner->m_008, x, y, 1, 1, (COLORREF)edit->m_color,
                        aS_11, text);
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
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapEd_0);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapEd_0);
        throw;
    }
}

void __fastcall MapEditAnchorCallback(void *sender_, dword user)
{
    CEdit *edit = static_cast<CEdit *>(static_cast<CControl *>(sender_));
    CMainMap *owner = reinterpret_cast<CMainMap *>(user);
    try
    {
        if (edit->m_24 == 100 && owner->m_064 == 0)
        {
            int line = edit->m_clickLine;
            if (line < 0 || line >= owner->m_anchorCount)
                return;
            if (owner->m_currentAnchor < 0)
            {
                g_api3->v01(aYakor, 0, 0);
                owner->m_currentAnchor = line;
                owner->m_56874 = 20.0f;
                int islandRef = owner->m_anchors[owner->m_currentAnchor].island;
                if (islandRef == -2)
                {
                    if (g_player->m_time.dateParts[2] == 0x12)
                        g_player->m_time.dateParts[2] = 0x13;
                }
                else if (islandRef == -1 && g_player->m_time.dateParts[2] == 6)
                {
                    g_player->m_time.dateParts[2] = 7;
                }
                if (islandRef > 0)
                    owner->m_167C3C = (g_player->m_time.dateParts[3] + islandRef) % 0x1F;
                owner->DrawAnchors();
                owner->SetMessages(1, 7, owner->m_messages[7].text);
                g_unk_1e200 = 0;
            }
            owner->m_038 = 1;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapEd_1);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapEd_1);
        throw;
    }
}

void __fastcall MapEditIslandCallback(void *sender_, dword user)
{
    CEdit *edit = static_cast<CEdit *>(static_cast<CControl *>(sender_));
    CMainMap *owner = reinterpret_cast<CMainMap *>(user);
    try
    {
        if (edit->m_24 == 100 && owner->m_064 == 0)
        {
            int line = edit->m_clickLine;
            if (line < 0 || line >= owner->m_visibleIslandCount)
                return;
            owner->m_55888 = 1;
            if (owner->Sail2Island(line))
                owner->m_038 = 1;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapEd_2);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapEd_2);
        throw;
    }
}
