// CMainMap::Execute (per-frame map logic).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"

BOOL CMainMap::Execute(DWORD deltaTime)
{
    POINT pt;
    char buffer[512];
    char format[512];
    char work[512];
    RECT rc;
    RECT cellRect;
    int cells[9];
    try
    {
        MapGetCursor(&pt);
        g_unk_10055544 = 0;
        g_10054094 = 0;
        g_10054098 = 0;

        if (m_064 == 0)
        {
            int cursorIndex = 0;
            if (pt.x < 10)
            {
                if (pt.y > 9 && pt.y <= g_screenRect.bottom - 10)
                {
                    cursorIndex = 7;
                    g_unk_10055544 = 7;
                    g_10054098 = -(g_cursorRects[6].bottom);
                }
                if (pt.x < 10)
                {
                    if (pt.y < 10)
                    {
                        cursorIndex = 8;
                        g_unk_10055544 = 8;
                    }
                    if (g_screenRect.bottom - 10 < pt.y)
                    {
                        cursorIndex = 6;
                        g_unk_10055544 = 6;
                        g_10054098 = -(g_cursorRects[5].bottom);
                    }
                }
            }
            else
            {
                if (pt.x <= g_screenRect.right - 10 && pt.y < 10)
                {
                    cursorIndex = 1;
                    g_unk_10055544 = 1;
                    g_10054094 = -(g_cursorRects[6].right);
                }
                if (pt.x <= g_screenRect.right - 10 && g_screenRect.bottom - 10 < pt.y)
                {
                    cursorIndex = 5;
                    g_unk_10055544 = 5;
                    g_10054098 = -(g_cursorRects[4].bottom);
                    g_10054094 = -(g_cursorRects[6].right);
                }
            }
            int rightEdge = g_screenRect.right - 10;
            if (rightEdge < pt.x && pt.y > 9 && pt.y <= g_screenRect.bottom - 10)
            {
                cursorIndex = 3;
                g_unk_10055544 = 3;
                g_10054098 = -(g_cursorRects[2].bottom);
                g_10054094 = -(g_cursorRects[2].right);
            }
            if (rightEdge < pt.x)
            {
                if (pt.y < 10)
                {
                    cursorIndex = 2;
                    g_unk_10055544 = 2;
                    g_10054094 = -(g_cursorRects[1].right);
                }
                if (rightEdge < pt.x && g_screenRect.bottom - 10 < pt.y)
                {
                    cursorIndex = 4;
                    g_unk_10055544 = 4;
                    g_10054094 = -(g_cursorRects[3].right);
                    g_10054098 = -(g_cursorRects[3].bottom);
                }
            }
            g_api->v76((dword)g_cursorTex[cursorIndex]);
            int speed = (int)(g_2073C + (int)deltaTime) / 10;
            g_2073C = (int)(g_2073C + (int)deltaTime) % 10;
            cellRect = m_mapRect;
            OffsetRect(&cellRect, (int)m_167BD4, (int)m_167BD8);
            if (PtInRect(&cellRect, pt))
            {
                if (GetAsyncKeyState(VK_SHIFT) < 0)
                    speed *= 4;
            }
            else if (GetAsyncKeyState(VK_LBUTTON) < 0)
            {
                speed *= 4;
            }
            bool moving = true;
            if (speed == 0)
            {
                m_038 = 1;
            }
            else
            {
                switch (g_unk_10055544)
                {
                    case 1:
                        if (m_167BD8 <= 0.0f)
                            moving = false;
                        m_167BD8 -= (float)speed;
                        m_038 = 1;
                        break;
                    case 2:
                        m_167BD4 += (float)speed;
                        m_167BD8 -= (float)speed;
                        m_038 = 1;
                        break;
                    case 3:
                        m_167BD4 += (float)speed;
                        m_038 = 1;
                        break;
                    case 4:
                        m_167BD4 += (float)speed;
                        m_167BD8 += (float)speed;
                        m_038 = 1;
                        break;
                    case 5:
                        m_167BD8 += (float)speed;
                        m_038 = 1;
                        break;
                    case 6:
                        m_167BD8 += (float)speed;
                        m_167BD4 -= (float)speed;
                        m_038 = 1;
                        break;
                    case 7:
                        if (m_167BD4 <= 0.0f)
                            moving = false;
                        m_167BD4 -= (float)speed;
                        m_038 = 1;
                        break;
                    case 8:
                        if (m_167BD4 <= 0.0f && m_167BD8 <= 0.0f)
                            moving = false;
                        m_167BD8 -= (float)speed;
                        m_167BD4 -= (float)speed;
                        m_038 = 1;
                        break;
                    default:
                        moving = false;
                        break;
                }
            }
            if (m_167BD4 < 0.0f)
                m_167BD4 = 0.0f;
            if (m_167BD8 < 0.0f)
                m_167BD8 = 0.0f;
            if ((float)m_mapCloseRect.right < (float)m_mapRect.right + m_167BD4)
                m_167BD4 = (float)(m_mapCloseRect.right - m_mapRect.right);
            if ((float)m_mapCloseRect.bottom < (float)m_mapRect.bottom + m_167BD8)
                m_167BD8 = (float)(m_mapCloseRect.bottom - m_mapRect.bottom);
        }

        float stepTime = (float)deltaTime * flt_1001bab8;
        if (m_167BDC != 0 && m_064 == 0)
        {
            m_038 = 1;
            g_20734 = stepTime * flt_1001bad4;
            m_167BA0 += stepTime;
            if (m_167B9C < m_167BA0)
            {
                if (m_55888 != 0)
                    StartNewSector(m_currentIsland);
                m_167BDC = 0;
            }
            m_167BAC = (m_167BA4 * m_167BA0) / m_167B9C + m_167BC4;
            m_167BB0 = (m_167BA8 * m_167BA0) / m_167B9C + m_167BC8;
            if (m_167BAC < 0.0f)
                m_167BAC = 0.0f;
            if (m_167BB0 < 0.0f)
                m_167BB0 = 0.0f;
            if ((float)m_mapCloseRect.right < m_167BAC)
                m_167BAC = (float)m_mapCloseRect.right;
            if ((float)m_mapCloseRect.bottom < m_167BB0)
                m_167BB0 = (float)m_mapCloseRect.bottom;

            int cellX = (int)(m_167BAC / (float)g_mapCellWidth);
            int cellY = (int)(m_167BB0 / (float)g_mapCellHeight);

            int gridX = (int)(m_167BAC * flt_1001baa8);
            int gridY = (int)(m_167BB0 * flt_1001baa8);
            float sailX = (m_167BAC - (float)(gridX * 60)) * flt_1001baa8 + (float)gridX;
            float sailY = (m_167BB0 - (float)(gridY * 60)) * flt_1001baa8 + (float)gridY;
            if (sailX != m_56878 || sailY != m_5687C)
                MapSailAndEvent(deltaTime, sailX, sailY);

            rc = m_mapRect;
            rc.left = g_mapCellWidth * cellX - (g_mapWidth - g_mapCellWidth) / 2;
            rc.top = g_mapCellHeight * cellY - (g_mapHeight - g_mapCellHeight) / 2;
            rc.right = rc.left + g_mapWidth;
            rc.bottom = rc.top + g_mapWidth;

            int gx = (int)(m_167BAC * flt_1001baa8);
            int gy = (int)(m_167BB0 * flt_1001baa8);
            int negGy = (int)(m_167BB0 * flt_1001baac);
            int ayTop = (int)((m_167BB0 - (float)(g_mapHeight / 2)) * flt_1001baa8);
            int ayBot = (int)((m_167BB0 + (float)(g_mapHeight / 2)) * flt_1001baa8);
            int gxR = (int)((m_167BAC + (float)(g_mapWidth / 2)) * flt_1001baa8);
            int gxL = (int)((m_167BAC - (float)(g_mapWidth / 2)) * flt_1001baa8);
            cells[0] = gx - negGy * 20;
            cells[1] = gx + ayTop * 20;
            cells[2] = gxR + ayTop * 20;
            cells[3] = gxR + gy * 20;
            cells[4] = gxR + ayBot * 20;
            cells[5] = gx + ayBot * 20;
            cells[6] = gxL + ayBot * 20;
            cells[7] = gxL + gy * 20;
            cells[8] = gxL + ayTop * 20;

            CheckCell(cells[0]);
            if (ShowCell(cellX, cellY, 0, m_167BF0))
            {
                MapBlitScaled(m_167BE8, m_167BEC, &rc, 0, 0, 1);
                MapBlitScaled(m_167BE8, m_167BE4, &rc, 0, 0, 1);
                m_038 = 1;
            }

            int shipX = (int)(g_mainMapA->m_167BAC - g_mainMapA->m_167BD4 + g_mainMapA->m_167BCC - flt_1001bad0);
            int shipY = (int)(g_mainMapA->m_167BB0 - g_mainMapA->m_167BD8 + g_mainMapA->m_167BD0 - flt_1001bad0);
            int dxTarget = (int)(m_167BBC - m_167BC4);
            int dyTarget = (int)(m_167BC0 - m_167BC8);
            if (shipY > m_mapRect.top && shipY < m_mapRect.top + 30 && dyTarget < 0)
            {
                m_167BD8 -= (m_167BB8 - m_167BB0);
                m_038 = 1;
            }
            if (shipY > m_mapRect.bottom - 30 && shipY < m_mapRect.bottom && dyTarget > 0)
            {
                m_167BD8 -= (m_167BB8 - m_167BB0);
                m_038 = 1;
            }
            if (shipX > m_mapRect.right - 30 && shipX < m_mapRect.right && dxTarget > 0)
            {
                m_167BD4 -= (m_167BB4 - m_167BAC);
                m_038 = 1;
            }
            if (shipX > m_mapRect.left && shipX < m_mapRect.left + 30 && dxTarget < 0)
            {
                m_167BD4 -= (m_167BB4 - m_167BAC);
                m_038 = 1;
            }
            if (m_167BD4 < 0.0f)
                m_167BD4 = 0.0f;
            if (m_167BD8 < 0.0f)
                m_167BD8 = 0.0f;
            if ((float)m_mapCloseRect.right < (float)m_mapRect.right + m_167BD4)
                m_167BD4 = (float)(m_mapCloseRect.right - m_mapRect.right);
            if ((float)m_mapCloseRect.bottom < (float)m_mapRect.bottom + m_167BD8)
                m_167BD8 = (float)(m_mapCloseRect.bottom - m_mapRect.bottom);

            int nearIsland = -1;
            for (int ii = 0; ii < m_islandCount; ++ii)
            {
                for (int jj = 0; jj < 9; ++jj)
                {
                    if (cells[jj] == m_islands[ii].mapCell)
                    {
                        if (jj == 0)
                            nearIsland = ii;
                        if (m_islands[ii].active == 0)
                            OpenIsland((long)ii, (long)cells[jj]);
                    }
                }
            }
            if (m_2E938 != nearIsland && nearIsland >= 0)
            {
                m_2E938 = nearIsland;
                int nation = m_islands[nearIsland].nation;
                if (nation < 0)
                {
                    strcpy(format, aMapparamisland);
                    g_path->ResolveTemplate(format);
                    sprintf(buffer, format, m_islands[nearIsland].unk_048);
                }
                else
                {
                    sprintf(work, aMapS_4, g_worldData.m_nations[nation].name);
                    g_path->ResolveTemplate(work);
                    sprintf(buffer, m_messages[8].text, work, m_islands[nearIsland].unk_048);
                }
                if (m_060 == 0)
                {
                    SetMessages(1, 8, buffer);
                    g_api3->v01(aMapisland, 0, 0);
                }
            }
            m_2E938 = nearIsland;
            m_167BB4 = m_167BAC;
            m_167BB8 = m_167BB0;

            if (m_167B98 != g_player->m_time.dateParts[5] || m_167B90 != g_player->m_time.dateParts[3]
                || m_167B94 != g_player->m_time.dateParts[4])
            {
                int month = g_player->m_time.dateParts[4];
                const char *monthName = (month >= 1 && month <= 12) ? g_monthTable[month - 1] : "";
                sprintf(buffer, aDS_0, g_player->m_time.dateParts[3], monthName);
                m_editTime->SetText(buffer);
                m_167B84 = g_player->m_time.dateParts[0];
                m_167B88 = g_player->m_time.dateParts[1];
                m_167B8C = g_player->m_time.dateParts[2];
                m_167B90 = g_player->m_time.dateParts[3];
                m_167B94 = g_player->m_time.dateParts[4];
                m_167B98 = g_player->m_time.dateParts[5];
            }
        }

        for (int fi = 0; fi < 4; ++fi)
            g_flagCounts[fi] += (int)deltaTime;

        if (m_167BDC == 0
            && (m_167B98 != g_player->m_time.dateParts[5] || m_167B90 != g_player->m_time.dateParts[3]
                || m_167B8C != g_player->m_time.dateParts[2] || m_167B88 != g_player->m_time.dateParts[1]
                || m_167B94 != g_player->m_time.dateParts[4]))
        {
            int hour = g_player->m_time.dateParts[2];
            int minute = g_player->m_time.dateParts[1];
            int day = g_player->m_time.dateParts[3];
            int month = g_player->m_time.dateParts[4];
            const char *monthName = (month >= 1 && month <= 12) ? g_monthTable[month - 1] : "";
            const char *period;
            int displayHour = hour;
            if (hour < 12)
                period = aAm;
            else
                period = aPm;
            if (displayHour >= 12)
                displayHour -= 12;
            if (minute < 10)
                sprintf(buffer, aDSD0DS, day, monthName, displayHour, minute, period);
            else
                sprintf(buffer, aDSDDS, day, monthName, displayHour, minute, period);
            m_editTime->SetText(buffer);
            m_167B84 = g_player->m_time.dateParts[0];
            m_167B88 = g_player->m_time.dateParts[1];
            m_167B8C = g_player->m_time.dateParts[2];
            m_167B90 = g_player->m_time.dateParts[3];
            m_167B94 = g_player->m_time.dateParts[4];
            m_167B98 = g_player->m_time.dateParts[5];
        }

        if (m_55788 == 0)
        {
            if (g_player->m_time.dateParts[4] == g_playerF4)
            {
                if (((m_167BDC != 0 && m_064 == 0) || m_167C34 == 7)
                    && (int)(g_player->m_time.dateParts[3] / 7) != m_56870)
                {
                    int week = g_player->m_time.dateParts[3] / 7;
                    m_56870 = week;
                    g_api3->v01(aMapweek, 0, 0);
                    if (m_167C48 != 0 && week != 0)
                    {
                        TryBunt();
                        m_167C44 = UpdatePlayerHP();
                        int msgIndex = (int)SetReputationMessage();
                        sprintf(buffer, m_messages[msgIndex].text, m_167C44);
                        SetMessages(1, 0x20, buffer);
                    }
                }
            }
            else
            {
                m_167C44 = UpdatePlayerHP();
                g_playerF4 = g_player->m_time.dateParts[4];
                int msgIndex = (int)SetReputationMessage();
                sprintf(work, m_messages[6].text, m_167C44);
                SetMessages(0, 0, 0);
                SetMessages(1, 6, work);
            }
            if (m_currentAnchor >= 0)
                WaitForTime(deltaTime);
            if (m_064 != 0 && m_167C34 != 7)
                g_20734 = 0.0f;
            g_player->m_time.TimeSet(g_20734);
            g_player->PlayerUpdate((int)deltaTime);
        }
        g_20734 = 0.0f;
        m_2d->ProcessEvent(&pt, 0x113, (int)deltaTime, 0);
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aBoolCmainmapEx);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aBoolCmainmapEx);
        throw;
    }
    return 1;
}
