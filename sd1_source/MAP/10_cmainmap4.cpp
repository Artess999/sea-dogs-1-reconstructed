// CMainMap island opening, message handling and drawing.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "MAP.h"
#include "message_cursor.h"

void CMainMap::OpenIsland(char *_NewIslandName, BOOL set_ship)
{
    int i;
    try
    {
        for (i = 0; i < m_islandCount; ++i)
        {
            if (!_strcmpi(_NewIslandName, m_islands[i].name))
                break;
        }
        if (i < m_islandCount)
        {
            int cell = m_islands[i].mapCell;
            int cellRow = cell / 20;
            int col = cell - cellRow * 20;
            int shiftedX = (int)((float)(col * 60 + 30) - (float)m_mapRect.right * g_half);
            int shiftedY = (int)((float)(cellRow * 60 + 30) - (float)m_mapRect.bottom * g_half);
            m_mapShiftX = (float)shiftedX;
            m_mapShiftY = (float)shiftedY;
            if (set_ship)
            {
                m_shipX = (float)(col * 60 + 30);
                m_shipY = (float)(cellRow * 60 + 30);
            }
            OpenIsland((long)i, (long)cell);
        }
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace("void CMainMap::OpenIsland(char *_NewIslandName,BOOL set_ship)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("void CMainMap::OpenIsland(char *_NewIslandName,BOOL set_ship)");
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
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace("void CMainMap::OpenIsland(long i, long cell)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("void CMainMap::OpenIsland(long i, long cell)");
        throw;
    }
}

int CMainMap::CalculateCrewSalary()
{
    int total = g_player->m_ship.m_crewCur * 5;
    for (int i = 0; i < 6; ++i)
    {
        PLAYER *sub = g_player->m_slots[i];
        if (sub)
            total += sub->m_profile.m_items[0];
    }
    for (int j = 0; j < 8; ++j)
    {
        PLAYER *sub = g_player->m_children[j];
        if (sub && sub->m_slot == 0)
            total += sub->m_ship.m_crewCur * 5 + sub->m_profile.m_items[0];
    }
    if (g_player->m_profile.m_items[0] < 0)
        g_player->m_profile.m_items[0] = 0;
    return total;
}

BOOL CMainMap::ProcessMessage(LPBYTE pMData)
{
    try
    {
        if (!pMData)
            return 0;
        LPBYTE cursor = pMData;
        MESSAGE_HEAD head = *(MESSAGE_HEAD *)cursor;
        cursor += sizeof(MESSAGE_HEAD);
        dword argument;
        switch ((int)head.type)
        {
            case 0x7D5:
            {
                if (g_sectorActive == 0)
                {
                    g_lastMessageValue = *(int *)cursor;
                    cursor += sizeof(dword);
                    argument = *(dword *)cursor;
                    cursor += sizeof(dword);
                    SetMessages(1, 3, (char *)cursor);
                    break;
                }
                return 1;
            }
            case 0x17:
            {
                m_rebuild = 1;
                g_sectorActive = 0;
                Start();
                SetMessages(0, 0, 0);
                g_cursorIndex = 0;
                if (g_player)
                {
                    MAP_PLAYER_ISLAND_ENTRY *list = (MAP_PLAYER_ISLAND_ENTRY *)g_player->m_pWorldTable;
                    if (list)
                    {
                        int i = 0;
                        if (list[i].count > 0)
                        {
                            m_islands[i].nation = list[i].nation;
                            if (m_islands[i].nation == 4)
                                m_islands[i].nation = 1;
                        }
                    }
                }
                UpdateIslandsLayer();
                break;
            }
            case 0x7D6:
            {
                if (g_sectorActive == 0)
                {
                    g_lastMessageValue = *(int *)cursor;
                    cursor += sizeof(dword);
                    argument = *(dword *)cursor;
                    cursor += sizeof(dword);
                    SetMessages(1, 0, (char *)cursor);
                    break;
                }
                return 1;
            }
            case 0xBC8:
                SaveAllFiles();
                break;
        }
        return 1;
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace("BOOL CMainMap::ProcessMessage(LPBYTE pMData)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("BOOL CMainMap::ProcessMessage(LPBYTE pMData)");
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
        g_log->AppendTrace("BOOL CMainMap::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("BOOL CMainMap::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw;
    }
}

void CMainMap::DrawIslands()
{
    try
    {
        if (m_currentIsland >= 0)
            m_editDesc->SetText(m_islands[m_currentIsland].text);
        if (!m_editIsland->m_enabled)
            return;
        RECT rc = m_editIsland->m_rect;
        MapBlitScaled(m_canvasSurface, m_backgroundSurface, &m_editIsland->m_rect, 0, 0, 0);
        int textWidth;
        int textHeight;
        g_font->MeasureText(m_editIsland->m_fontName, m_editIsland->m_fontSize, 1, "WICKED", &textWidth, &textHeight);
        int lineNo = 0;
        int slot = m_scroll->m_scrollPos;
        for (; slot < m_scroll->m_scrollPos + m_scroll->m_pageSize; ++slot)
        {
            if (slot >= m_visibleIslandCount)
                continue;
            int y = lineNo * textHeight + m_editIsland->m_rect.top;
            int x = m_editIsland->m_rect.left;
            if (m_visibleIslands[slot] == m_currentIsland)
            {
                rc.left = m_editIsland->m_rect.left;
                rc.right = m_editIsland->m_rect.right;
                rc.top = y;
                rc.bottom = y + textHeight;
                MapBlitRect(m_canvasSurface, g_highlightTexture, &rc, 0);
            }
            MapDrawText(g_font, m_editIsland->m_fontName, m_editIsland->m_fontSize, m_canvasSurface, x, y, 0, 1,
                        (COLORREF)m_editIsland->m_color, "%s", m_islands[m_visibleIslands[slot]].displayName);
            ++lineNo;
        }
        m_redraw = 1;
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace("void CMainMap::DrawIslands()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("void CMainMap::DrawIslands()");
        throw;
    }
}

void CMainMap::DrawAnchors()
{
    try
    {
        if (!m_editAnchor->m_enabled)
            return;
        RECT highlightBox = m_editAnchor->m_rect;
        MapBlitScaled(m_canvasSurface, m_backgroundSurface, &m_editAnchor->m_rect, 0, 0, 0);
        int drawWidth;
        int drawHeight;
        g_font->MeasureText(m_editAnchor->m_fontName, m_editAnchor->m_fontSize, 1, "WICKED", &drawWidth, &drawHeight);
        int linePos = 0;
        for (int i = 0; i < m_anchorCount; ++i)
        {
            int y = linePos * drawHeight + m_editAnchor->m_rect.top;
            int x = m_editAnchor->m_rect.left;
            if (i == m_currentAnchor)
            {
                highlightBox.left = m_editAnchor->m_rect.left;
                highlightBox.right = m_editAnchor->m_rect.right;
                highlightBox.top = y;
                highlightBox.bottom = y + drawHeight;
                MapBlitRect(m_canvasSurface, g_highlightTexture, &highlightBox, 0);
            }
            MapDrawText(g_font, m_editAnchor->m_fontName, m_editAnchor->m_fontSize, m_canvasSurface, x, y, 0, 1,
                        (COLORREF)m_editAnchor->m_color, "%s", m_anchors[i].pos);
            ++linePos;
        }
        m_redraw = 1;
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace("void CMainMap::DrawAnchors()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("void CMainMap::DrawAnchors()");
        throw;
    }
}

void CMainMap::DrawIslandsFlags()
{
    try
    {
        RECT dstRect;
        RECT flagImageRect;
        int index;
        int flagX;
        int yPos;
        unsigned int flagVariant;
        dstRect = m_mapRect;
        OffsetRect(&dstRect, (int)m_mapShiftX, (int)m_mapShiftY);
        MapBlitRectAt(m_canvasSurface, m_mapCloseImage, &dstRect, (int)m_mapPosX, (int)m_mapPosY, 0);
        for (index = 0; index < m_islandCount; ++index)
        {
            if (m_islands[index].active == 0 || m_islands[index].nation < 0)
                continue;
            flagX = m_islands[index].flagX;
            yPos = m_islands[index].flagY;
            flagVariant = ((unsigned int)g_flagCounts[m_islands[index].nation] >> 8)
                          % (unsigned int)g_flagMissing[m_islands[index].nation];
            flagImageRect = m_mapRect;
            OffsetRect(&flagImageRect, (int)m_mapPosX, (int)m_mapPosY);
            MapBlitClipped(m_canvasSurface, g_flagTextures[flagVariant + m_islands[index].nation * 10], &flagImageRect,
                           (int)((float)flagX - m_mapShiftX + m_mapPosX), (int)((float)yPos - m_mapShiftY + m_mapPosY),
                           1);
        }
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace("void CMainMap::DrawIslandsFlags()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("void CMainMap::DrawIslandsFlags()");
        throw;
    }
}
