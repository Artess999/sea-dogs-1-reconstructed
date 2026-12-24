// CMainMap island opening, message handling and drawing.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "MAP.h"

struct MAP_EVENT_MESSAGE
{
    int unk_00;    // +0x00
    int id;        // +0x04
    int unk_08;    // +0x08
    int unk_0C;    // +0x0C
    int value;     // +0x10
    int unk_14;    // +0x14
    char text[1];  // +0x18
};

void CMainMap::OpenIsland(char *_NewIslandName, BOOL set_ship)
{
    try
    {
        int islandIndex = -1;
        for (int i = 0; i < m_islandCount; ++i)
        {
            if (!_strcmpi(_NewIslandName, m_islands[i].name))
            {
                islandIndex = i;
                break;
            }
        }
        if (islandIndex < 0 || islandIndex >= m_islandCount)
            return;
        int cell = m_islands[islandIndex].mapCell;
        int row = cell / 20;
        int col = cell % 20;
        int tx = col * 60 + 30;
        int ty = row * 60 + 30;
        m_mapShiftX = (float)(tx - (int)((float)m_mapRect.right * g_half));
        m_mapShiftY = (float)(ty - (int)((float)m_mapRect.bottom * g_half));
        if (set_ship)
        {
            m_shipX = (float)tx;
            m_shipY = (float)ty;
        }
        OpenIsland((long)islandIndex, (long)cell);
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logOpenIslandByName);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logOpenIslandByName);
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
        int cellRow = cell / 20;
        int cellCol = cell - cellRow * 20;
        int islandX = cellCol * 60 + 30;
        int islandY = cellRow * 60 + 30;
        RECT rc;
        g_api2d->GetSpriteRect(m_islandMaskImage, &rc);
        OffsetRect(&rc, islandX - rc.right / 2, islandY - rc.bottom / 2);
        ShowIslandCell(islandX, islandY, 1, m_islandMaskImage);
        MapBlitScaled(m_mapCloseImage, m_mapCloseSurface, &rc, 0, 0, 1);
        MapBlitScaled(m_mapCloseImage, m_mapOpenImage, &rc, 0, 0, 1);
        DrawIslands();
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logOpenIslandByIndex);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logOpenIslandByIndex);
        throw;
    }
}

int CMainMap::CalculateCrewSalary()
{
    int total = g_player->unk_52C * 5;
    for (int i = 0; i < 6; ++i)
    {
        MAP_PLAYER_FLEET_SUB *sub = g_player->m_officerStats[i];
        if (sub)
            total += sub->unk_1D4;
    }
    for (int j = 0; j < 8; ++j)
    {
        MAP_PLAYER_FLEET_SUB *sub = g_player->unk_12C[j];
        if (sub && sub->unk_A3C == 0)
            total += sub->unk_52C * 5 + sub->unk_1D4;
    }
    if (g_player->m_gold < 0)
        g_player->m_gold = 0;
    return total;
}

BOOL CMainMap::ProcessMessage(LPBYTE pMData)
{
    try
    {
        if (!pMData)
            return 0;
        MAP_EVENT_MESSAGE *msg = (MAP_EVENT_MESSAGE *)pMData;
        int messageId = msg->id;
        if (messageId < 0x7D7)
        {
            if (messageId == 0x7D6)
            {
                if (g_sectorActive == 0)
                {
                    g_lastMessageValue = msg->value;
                    SetMessages(1, 0, msg->text);
                    return 1;
                }
            }
            else if (messageId == 0x17)
            {
                m_refresh = 1;
                g_sectorActive = 0;
                Start();
                SetMessages(0, 0, 0);
                g_cursorIndex = 0;
                if (g_player)
                {
                    MAP_PLAYER_ISLAND_ENTRY *list = g_player->m_pWorldTable;
                    if (list && list[0].count > 0)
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
            else if (messageId == 0x7D5 && g_sectorActive == 0)
            {
                g_lastMessageValue = msg->value;
                SetMessages(1, 3, msg->text);
                return 1;
            }
        }
        else if (messageId == 0xBC8)
        {
            SaveAllFiles();
        }
        return 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logProcessMessageData);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logProcessMessageData);
        throw;
    }
}

BOOL CMainMap::ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam)
{
    try
    {
        POINT pt;
        RECT rc;
        int cell;
        int i;
        BOOL islandMissing;
        MapGetCursor(&pt);
        switch (iMsg)
        {
            case WM_LBUTTONUP:
                m_suppressIslandMessage = 0;
                if (m_messageOpen == 0)
                {
                    if (GetTickCount() - g_lastClickTick < 300)
                        m_pendingSectorStart = 1;
                    else
                        m_pendingSectorStart = 0;
                    g_lastClickTick = GetTickCount();
                    m_editDesc->SetText(g_emptyDescription);
                    rc = m_mapRect;
                    OffsetRect(&rc, (int)m_mapPosX, (int)m_mapPosY);
                    if (PtInRect(&rc, pt))
                    {
                        m_targetX = (float)pt.x + m_mapShiftX - m_mapPosX;
                        m_targetY = (float)pt.y + m_mapShiftY - m_mapPosY;
                        cell = (int)(m_targetX * g_cellGridScale) - (int)(m_targetY * g_negCellGridScale) * 20;
                        m_currentIsland = -1;
                        islandMissing = TRUE;
                        for (i = 0; i < m_visibleIslandCount; ++i)
                        {
                            if (m_islands[m_visibleIslands[i]].mapCell == cell
                                && m_islands[m_visibleIslands[i]].active != 0)
                            {
                                Sail2Island(i);
                                islandMissing = FALSE;
                                break;
                            }
                        }
                        m_targetX = (float)pt.x + m_mapShiftX - m_mapPosX;
                        m_targetY = (float)pt.y + m_mapShiftY - m_mapPosY;
                        if (islandMissing)
                            DrawIslands();
                        if (g_pendingIslandOpen == 0)
                            GoGoGo();
                    }
                }
                break;

            case WM_LBUTTONDOWN:
                m_suppressIslandMessage = 0;
                break;

            case WM_KEYDOWN:
                switch (wParam)
                {
                    case VK_RETURN:
                    case VK_SPACE:
                        if (m_messageOpen != 0)
                        {
                            static_cast<CControl *>(m_buttons[4].widget)->m_result = 1;
                            static_cast<CControl *>(m_buttons[4].widget)->Update();
                            static_cast<CControl *>(m_buttons[5].widget)->m_result = 1;
                            static_cast<CControl *>(m_buttons[5].widget)->Update();
                            static_cast<CControl *>(m_buttons[11].widget)->m_result = 1;
                            static_cast<CControl *>(m_buttons[11].widget)->Update();
                            static_cast<CControl *>(m_buttons[8].widget)->m_result = 1;
                            static_cast<CControl *>(m_buttons[8].widget)->Update();
                        }
                        break;

                    case VK_ESCAPE:
                        if (m_messageOpen == 0)
                        {
                            PressExit();
                        }
                        else
                        {
                            if (m_currentAnchor >= 0 && m_messageType == 7)
                            {
                                SetMessages(0, 0, 0);
                                m_currentAnchor = -1;
                                DrawAnchors();
                            }
                            static_cast<CControl *>(m_buttons[6].widget)->m_result = 1;
                            static_cast<CControl *>(m_buttons[6].widget)->Update();
                            static_cast<CControl *>(m_buttons[12].widget)->m_result = 1;
                            static_cast<CControl *>(m_buttons[12].widget)->Update();
                            static_cast<CControl *>(m_buttons[7].widget)->m_result = 1;
                            static_cast<CControl *>(m_buttons[7].widget)->Update();
                        }
                        break;
                }
                break;
        }
        m_map2d->ProcessEvent(&pt, (int)iMsg, (int)wParam, (int)lParam);
        return 1;
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace(g_logProcessMessage);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_logProcessMessage);
        throw;
    }
}

void CMainMap::DrawIslands()
{
    try
    {
        if (m_currentIsland >= 0)
            m_editDesc->SetText(m_islands[m_currentIsland].text);
        CEdit *edit = m_editIsland;
        if (edit->m_enabled)
        {
            MapBlitScaled(m_canvasSurface, m_backgroundSurface, &edit->m_rect, 0, 0, 0);
            int outWidth = 0;
            int outHeight = 0;
            g_font->MeasureText(edit->m_fontName, edit->m_fontSize, 1, g_islandListMeasureChars, &outWidth, &outHeight);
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
                    MapBlitRect(m_canvasSurface, g_highlightTexture, &hl, 0);
                }
                MapDrawText(g_font, edit->m_fontName, edit->m_fontSize, m_canvasSurface, x, y, 0, 1,
                            (COLORREF)edit->m_color, g_islandListTextFormat, m_islands[islandIndex].displayName);
                ++line;
            }
            m_redraw = 1;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logDrawIslands);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logDrawIslands);
        throw;
    }
}

void CMainMap::DrawAnchors()
{
    try
    {
        CEdit *edit = m_editAnchor;
        if (edit->m_enabled)
        {
            MapBlitScaled(m_canvasSurface, m_backgroundSurface, &edit->m_rect, 0, 0, 0);
            int outWidth = 0;
            int outHeight = 0;
            g_font->MeasureText(edit->m_fontName, edit->m_fontSize, 1, g_anchorListMeasureChars, &outWidth, &outHeight);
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
                    MapBlitRect(m_canvasSurface, g_highlightTexture, &hl, 0);
                }
                MapDrawText(g_font, edit->m_fontName, edit->m_fontSize, m_canvasSurface, x, y, 0, 1,
                            (COLORREF)edit->m_color, g_anchorListTextFormat, m_anchors[i].pos);
                ++line;
            }
            m_redraw = 1;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logDrawAnchors);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logDrawAnchors);
        throw;
    }
}

void CMainMap::DrawIslandsFlags()
{
    try
    {
        RECT rc = m_mapRect;
        OffsetRect(&rc, (int)m_mapShiftX, (int)m_mapShiftY);
        MapBlitRectAt(m_canvasSurface, m_mapCloseImage, &rc, (int)m_mapPosX, (int)m_mapPosY, 0);
        for (int i = 0; i < m_islandCount; ++i)
        {
            MAP_ISLAND_ENTRY *isl = &m_islands[i];
            if (isl->active == 0 || isl->nation < 0)
                continue;
            int flagX = isl->flagX;
            int flagY = isl->flagY;
            int nation = isl->nation;
            int missing = g_flagMissing[nation];
            int flagIndex = 0;
            if (missing != 0)
                flagIndex = (g_flagCounts[nation] >> 8) % missing;
            RECT flagRect = m_mapRect;
            OffsetRect(&flagRect, (int)m_mapPosX, (int)m_mapPosY);
            int dx = (int)((float)flagX - m_mapShiftX + m_mapPosX);
            int dy = (int)((float)flagY - m_mapShiftY + m_mapPosY);
            MapBlitClipped(m_canvasSurface, g_flagTextures[flagIndex + nation * 10], &flagRect, dx, dy, 1);
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logDrawIslandsFlags);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logDrawIslandsFlags);
        throw;
    }
}
