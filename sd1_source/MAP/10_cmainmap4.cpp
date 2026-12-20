// CMainMap island opening, message handling and drawing.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "MAP.h"

struct MAP_EVENT_MESSAGE
{
    int pad_00;   // +0x00
    int id;       // +0x04
    int pad_08;   // +0x08
    int pad_0C;   // +0x0C
    int value;    // +0x10
    int pad_14;   // +0x14
    char text[1]; // +0x18
};

void CMainMap::OpenIsland(char * newIslandName, BOOL setShip)
{
    try
    {
        int found = -1;
        for (int i = 0; i < m_islandCount; ++i)
        {
            if (!_strcmpi(newIslandName, m_islands[i].name))
            {
                found = i;
                break;
            }
        }
        if (found < 0 || found >= m_islandCount)
            return;
        int cell = m_islands[found].mapCell;
        int row = cell / 20;
        int col = cell % 20;
        int tx = col * 60 + 30;
        int ty = row * 60 + 30;
        m_167BD4 = (float)(tx - (int)((float)m_mapRect.right * flt_1001ba90));
        m_167BD8 = (float)(ty - (int)((float)m_mapRect.bottom * flt_1001ba90));
        if (setShip)
        {
            m_167BAC = (float)tx;
            m_167BB0 = (float)ty;
        }
        OpenIsland((long)found, (long)cell);
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapOp);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapOp);
        throw;
    }
}

void CMainMap::OpenIsland(long i, long cell)
{
    try
    {
        m_visibleIslands[m_visibleIslandCount] = (int)i;
        ++m_visibleIslandCount;
        m_scroll->SetScrollRange(0, 0, m_visibleIslandCount);
        m_islands[i].active = 1;
        int row = (int)cell / 20;
        int col = (int)cell % 20;
        int tx = col * 60 + 30;
        int ty = row * 60 + 30;
        RECT rc;
        g_api2d->v07(m_167BF8, &rc);
        int cx = tx - rc.right / 2;
        int cy = ty - rc.bottom / 2;
        OffsetRect(&rc, cx, cy);
        ShowIslandCell(tx, ty, 1, m_167BF8);
        MapBlitScaled(m_167BE8, m_167BEC, &rc, 0, 0, 1);
        MapBlitScaled(m_167BE8, m_167BE4, &rc, 0, 0, 1);
        DrawIslands();
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapOp_0);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapOp_0);
        throw;
    }
}

int CMainMap::UpdatePlayerHP()
{
    int total = g_player->unk_52C * 5;
    for (int i = 0; i < 6; ++i)
    {
        MAP_PLAYER_FLEET_SUB * sub = g_player->unk_A40[i];
        if (sub)
            total += sub->unk_1D4;
    }
    for (int j = 0; j < 8; ++j)
    {
        MAP_PLAYER_FLEET_SUB * sub = g_player->unk_12C[j];
        if (sub && sub->unk_A3C == 0)
            total += sub->unk_52C * 5 + sub->unk_1D4;
    }
    if (g_player->unk_1D4 < 0)
        g_player->unk_1D4 = 0;
    return total;
}

BOOL CMainMap::ProcessMessage(LPBYTE data)
{
    try
    {
        if (!data)
            return 0;
        MAP_EVENT_MESSAGE * msg = (MAP_EVENT_MESSAGE *)data;
        int id = msg->id;
        if (id < 0x7D7)
        {
            if (id == 0x7D6)
            {
                if (g_20730 == 0)
                {
                    g_unk_1e05c = msg->value;
                    SetMessages(1, 0, msg->text);
                    return 1;
                }
            }
            else if (id == 0x17)
            {
                m_03C = 1;
                g_20730 = 0;
                Start();
                SetMessages(0, 0, 0);
                g_unk_10055544 = 0;
                if (g_player)
                {
                    MAP_PLAYER_ISLAND_ENTRY * list = g_player->unk_9C;
                    if (list && list[0].field_00 > 0)
                    {
                        int nation = list[0].nation;
                        m_islands[0].nation = nation;
                        if (nation == 4)
                            m_islands[0].nation = 1;
                    }
                }
                UpdateIslandsLayer();
                return 1;
            }
            else if (id == 0x7D5 && g_20730 == 0)
            {
                g_unk_1e05c = msg->value;
                SetMessages(1, 3, msg->text);
                return 1;
            }
        }
        else if (id == 0xBC8)
        {
            SaveAllFiles();
        }
        return 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aBoolCmainmapPr);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aBoolCmainmapPr);
        throw;
    }
}

BOOL CMainMap::ProcessMessage(DWORD msg, DWORD wParam, DWORD lParam)
{
    try
    {
        POINT pt;
        MapGetCursor(&pt);
        if (msg == 0x201)
        {
            m_060 = 0;
        }
        else if (msg == 0x202)
        {
            m_060 = 0;
            if (m_064 == 0)
            {
                DWORD now = GetTickCount();
                if (now - g_unk_1e058 < 300)
                    m_55888 = 1;
                else
                    m_55888 = 0;
                g_unk_1e058 = GetTickCount();
                m_editDesc->SetText(g_20758);
                RECT rc = m_mapRect;
                OffsetRect(&rc, (int)m_167BCC, (int)m_167BD0);
                if (PtInRect(&rc, pt))
                {
                    m_167BBC = (float)pt.x + m_167BD4 - m_167BCC;
                    m_167BC0 = (float)pt.y + m_167BD8 - m_167BD0;
                    int row = (int)(m_167BC0 * flt_1001baac);
                    int col = (int)(m_167BBC * flt_1001baa8);
                    int cell = col - row * 20;
                    m_currentIsland = -1;
                    bool notFound = true;
                    for (int vi = 0; vi < m_visibleIslandCount; ++vi)
                    {
                        int islandIndex = m_visibleIslands[vi];
                        if (m_islands[islandIndex].mapCell == cell && m_islands[islandIndex].active != 0)
                        {
                            Sail2Island(vi);
                            notFound = false;
                            break;
                        }
                    }
                    m_167BBC = (float)pt.x + m_167BD4 - m_167BCC;
                    m_167BC0 = (float)pt.y + m_167BD8 - m_167BD0;
                    if (notFound)
                        DrawIslands();
                    if (g_mapFlag100559F4 == 0)
                        GoGoGo();
                }
            }
        }
        else if (msg == 0x100)
        {
            if (wParam == 0x0D || wParam == 0x20)
            {
                if (m_064 != 0)
                {
                    CControl * w;
                    w = static_cast<CControl *>(m_buttons[4].widget);
                    w->m_24 = 1;
                    w->Update();
                    w = static_cast<CControl *>(m_buttons[5].widget);
                    w->m_24 = 1;
                    w->Update();
                    w = static_cast<CControl *>(m_buttons[11].widget);
                    w->m_24 = 1;
                    w->Update();
                    w = static_cast<CControl *>(m_buttons[8].widget);
                    w->m_24 = 1;
                    w->Update();
                }
            }
            else if (wParam == 0x1B)
            {
                if (m_064 == 0)
                {
                    PressExit();
                }
                else
                {
                    if (m_currentAnchor >= 0 && m_167C34 == 7)
                    {
                        SetMessages(0, 0, 0);
                        m_currentAnchor = -1;
                        DrawAnchors();
                    }
                    CControl * w;
                    w = static_cast<CControl *>(m_buttons[6].widget);
                    w->m_24 = 1;
                    w->Update();
                    w = static_cast<CControl *>(m_buttons[12].widget);
                    w->m_24 = 1;
                    w->Update();
                    w = static_cast<CControl *>(m_buttons[7].widget);
                    w->m_24 = 1;
                    w->Update();
                }
            }
        }
        m_2d->ProcessEvent(&pt, (int)msg, (int)wParam, (int)lParam);
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aBoolCmainmapPr_0);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aBoolCmainmapPr_0);
        throw;
    }
    return 1;
}

void CMainMap::DrawIslands()
{
    try
    {
        if (m_currentIsland >= 0)
            m_editDesc->SetText(m_islands[m_currentIsland].text);
        CEdit * edit = m_editIsland;
        if (edit->m_enabled)
        {
            RECT saved = edit->m_rect;
            MapBlitScaled(m_008, m_004, &edit->m_rect, 0, 0, 0);
            int outWidth = 0;
            int outHeight = 0;
            g_font->MeasureText(edit->m_fontName, edit->m_fontSize, 1, aWicked, &outWidth, &outHeight);
            int line = 0;
            int start = m_scroll->m_scrollPos;
            int end = start + m_scroll->m_pageSize;
            for (int pos = start; pos < end; ++pos)
            {
                if (pos >= m_visibleIslandCount)
                    continue;
                int y = line * outHeight + edit->m_rect.top;
                int x = edit->m_rect.left;
                int islandIndex = m_visibleIslands[pos];
                if (islandIndex == m_currentIsland)
                {
                    RECT hl;
                    hl.left = x;
                    hl.top = y;
                    hl.right = edit->m_rect.right;
                    hl.bottom = y + outHeight;
                    MapBlitRect(m_008, g_207CC, &hl, 0);
                }
                MapDrawText(g_font, edit->m_fontName, edit->m_fontSize, m_008, x, y, 0, 1, (COLORREF)edit->m_color,
                            aS_6, m_islands[islandIndex].unk_048);
                ++line;
            }
            m_038 = 1;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapDr);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapDr);
        throw;
    }
}

void CMainMap::DrawAnchors()
{
    try
    {
        CEdit * edit = m_editAnchor;
        if (edit->m_enabled)
        {
            RECT saved = edit->m_rect;
            MapBlitScaled(m_008, m_004, &edit->m_rect, 0, 0, 0);
            int outWidth = 0;
            int outHeight = 0;
            g_font->MeasureText(edit->m_fontName, edit->m_fontSize, 1, aWicked_0, &outWidth, &outHeight);
            int line = 0;
            for (int i = 0; i < m_anchorCount; ++i)
            {
                int y = line * outHeight + edit->m_rect.top;
                int x = edit->m_rect.left;
                if (i == m_currentAnchor)
                {
                    RECT hl;
                    hl.left = x;
                    hl.top = y;
                    hl.right = edit->m_rect.right;
                    hl.bottom = y + outHeight;
                    MapBlitRect(m_008, g_207CC, &hl, 0);
                }
                MapDrawText(g_font, edit->m_fontName, edit->m_fontSize, m_008, x, y, 0, 1, (COLORREF)edit->m_color,
                            aS_7, m_anchors[i].pos);
                ++line;
            }
            m_038 = 1;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapDr_0);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapDr_0);
        throw;
    }
}

void CMainMap::DrawIslandsFlags()
{
    try
    {
        RECT rc = m_mapRect;
        OffsetRect(&rc, (int)m_167BD4, (int)m_167BD8);
        MapBlitRectAt(m_008, m_167BE8, &rc, (int)m_167BCC, (int)m_167BD0, 0);
        for (int i = 0; i < m_islandCount; ++i)
        {
            MAP_ISLAND_ENTRY * isl = &m_islands[i];
            if (isl->active == 0 || isl->nation < 0)
                continue;
            int flagX = isl->flagX;
            int flagY = isl->flagY;
            int nation = isl->nation;
            int missing = g_flagMissing[nation];
            int flagIndex = 0;
            if (missing != 0)
                flagIndex = (g_flagCounts[nation] >> 8) % missing;
            RECT r = m_mapRect;
            OffsetRect(&r, (int)m_167BCC, (int)m_167BD0);
            int dx = (int)((float)flagX - m_167BD4 + m_167BCC);
            int dy = (int)((float)flagY - m_167BD8 + m_167BD0);
            MapBlitClipped(m_008, g_flagTextures[flagIndex + nation * 10], &r, dx, dy, 1);
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapDr_1);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapDr_1);
        throw;
    }
}
