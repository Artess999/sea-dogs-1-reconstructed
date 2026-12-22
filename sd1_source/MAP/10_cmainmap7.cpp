// CMainMap::Execute (per-frame map logic).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"

BOOL CMainMap::Execute(DWORD DeltaTime)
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
        g_cursorIndex = 0;
        g_cursorOffsetX = 0;
        g_cursorOffsetY = 0;

        if (m_messageOpen == 0)
        {
            int cursorIndex = 0;
            if (pt.x < 10)
            {
                if (pt.y > 9 && pt.y <= g_screenRect.bottom - 10)
                {
                    cursorIndex = 7;
                    g_cursorIndex = 7;
                    g_cursorOffsetY = -(g_cursorRects[6].bottom);
                }
                if (pt.x < 10)
                {
                    if (pt.y < 10)
                    {
                        cursorIndex = 8;
                        g_cursorIndex = 8;
                    }
                    if (g_screenRect.bottom - 10 < pt.y)
                    {
                        cursorIndex = 6;
                        g_cursorIndex = 6;
                        g_cursorOffsetY = -(g_cursorRects[5].bottom);
                    }
                }
            }
            else
            {
                if (pt.x <= g_screenRect.right - 10 && pt.y < 10)
                {
                    cursorIndex = 1;
                    g_cursorIndex = 1;
                    g_cursorOffsetX = -(g_cursorRects[6].right);
                }
                if (pt.x <= g_screenRect.right - 10 && g_screenRect.bottom - 10 < pt.y)
                {
                    cursorIndex = 5;
                    g_cursorIndex = 5;
                    g_cursorOffsetY = -(g_cursorRects[4].bottom);
                    g_cursorOffsetX = -(g_cursorRects[6].right);
                }
            }
            int rightEdge = g_screenRect.right - 10;
            if (rightEdge < pt.x && pt.y > 9 && pt.y <= g_screenRect.bottom - 10)
            {
                cursorIndex = 3;
                g_cursorIndex = 3;
                g_cursorOffsetY = -(g_cursorRects[2].bottom);
                g_cursorOffsetX = -(g_cursorRects[2].right);
            }
            if (rightEdge < pt.x)
            {
                if (pt.y < 10)
                {
                    cursorIndex = 2;
                    g_cursorIndex = 2;
                    g_cursorOffsetX = -(g_cursorRects[1].right);
                }
                if (rightEdge < pt.x && g_screenRect.bottom - 10 < pt.y)
                {
                    cursorIndex = 4;
                    g_cursorIndex = 4;
                    g_cursorOffsetX = -(g_cursorRects[3].right);
                    g_cursorOffsetY = -(g_cursorRects[3].bottom);
                }
            }
            g_api->SetCursorTexture((dword)g_cursorTex[cursorIndex]);
            int speed = (int)(g_moveSpeedRemainder + (int)DeltaTime) / 10;
            g_moveSpeedRemainder = (int)(g_moveSpeedRemainder + (int)DeltaTime) % 10;
            cellRect = m_mapRect;
            OffsetRect(&cellRect, (int)m_mapShiftX, (int)m_mapShiftY);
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
                m_redraw = 1;
            }
            else
            {
                switch (g_cursorIndex)
                {
                    case 1:
                        if (m_mapShiftY <= 0.0f)
                            moving = false;
                        m_mapShiftY -= (float)speed;
                        m_redraw = 1;
                        break;
                    case 2:
                        m_mapShiftX += (float)speed;
                        m_mapShiftY -= (float)speed;
                        m_redraw = 1;
                        break;
                    case 3:
                        m_mapShiftX += (float)speed;
                        m_redraw = 1;
                        break;
                    case 4:
                        m_mapShiftX += (float)speed;
                        m_mapShiftY += (float)speed;
                        m_redraw = 1;
                        break;
                    case 5:
                        m_mapShiftY += (float)speed;
                        m_redraw = 1;
                        break;
                    case 6:
                        m_mapShiftY += (float)speed;
                        m_mapShiftX -= (float)speed;
                        m_redraw = 1;
                        break;
                    case 7:
                        if (m_mapShiftX <= 0.0f)
                            moving = false;
                        m_mapShiftX -= (float)speed;
                        m_redraw = 1;
                        break;
                    case 8:
                        if (m_mapShiftX <= 0.0f && m_mapShiftY <= 0.0f)
                            moving = false;
                        m_mapShiftY -= (float)speed;
                        m_mapShiftX -= (float)speed;
                        m_redraw = 1;
                        break;
                    default:
                        moving = false;
                        break;
                }
            }
            if (m_mapShiftX < 0.0f)
                m_mapShiftX = 0.0f;
            if (m_mapShiftY < 0.0f)
                m_mapShiftY = 0.0f;
            if ((float)m_mapCloseRect.right < (float)m_mapRect.right + m_mapShiftX)
                m_mapShiftX = (float)(m_mapCloseRect.right - m_mapRect.right);
            if ((float)m_mapCloseRect.bottom < (float)m_mapRect.bottom + m_mapShiftY)
                m_mapShiftY = (float)(m_mapCloseRect.bottom - m_mapRect.bottom);
        }

        float stepTime = (float)DeltaTime * g_deltaTimeFactor;
        if (m_moving != 0 && m_messageOpen == 0)
        {
            m_redraw = 1;
            g_timeRate = stepTime * g_sailingTimeRate;
            m_moveProgress += stepTime;
            if (m_moveDistance < m_moveProgress)
            {
                if (m_pendingSectorStart != 0)
                    StartNewSector(m_currentIsland);
                m_moving = 0;
            }
            m_shipX = (m_moveDeltaX * m_moveProgress) / m_moveDistance + m_moveStartX;
            m_shipY = (m_moveDeltaY * m_moveProgress) / m_moveDistance + m_moveStartY;
            if (m_shipX < 0.0f)
                m_shipX = 0.0f;
            if (m_shipY < 0.0f)
                m_shipY = 0.0f;
            if ((float)m_mapCloseRect.right < m_shipX)
                m_shipX = (float)m_mapCloseRect.right;
            if ((float)m_mapCloseRect.bottom < m_shipY)
                m_shipY = (float)m_mapCloseRect.bottom;

            int cellX = (int)(m_shipX / (float)g_mapCellWidth);
            int cellY = (int)(m_shipY / (float)g_mapCellHeight);

            int gridX = (int)(m_shipX * g_cellGridScale);
            int gridY = (int)(m_shipY * g_cellGridScale);
            float sailX = (m_shipX - (float)(gridX * 60)) * g_cellGridScale + (float)gridX;
            float sailY = (m_shipY - (float)(gridY * 60)) * g_cellGridScale + (float)gridY;
            if (sailX != m_lastSailX || sailY != m_lastSailZ)
                MapSailAndEvent(DeltaTime, sailX, sailY);

            rc = m_mapRect;
            rc.left = g_mapCellWidth * cellX - (g_mapWidth - g_mapCellWidth) / 2;
            rc.top = g_mapCellHeight * cellY - (g_mapHeight - g_mapCellHeight) / 2;
            rc.right = rc.left + g_mapWidth;
            rc.bottom = rc.top + g_mapWidth;

            int gx = (int)(m_shipX * g_cellGridScale);
            int gy = (int)(m_shipY * g_cellGridScale);
            int negGy = (int)(m_shipY * g_negCellGridScale);
            int ayTop = (int)((m_shipY - (float)(g_mapHeight / 2)) * g_cellGridScale);
            int ayBot = (int)((m_shipY + (float)(g_mapHeight / 2)) * g_cellGridScale);
            int gxR = (int)((m_shipX + (float)(g_mapWidth / 2)) * g_cellGridScale);
            int gxL = (int)((m_shipX - (float)(g_mapWidth / 2)) * g_cellGridScale);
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
            if (ShowCell(cellX, cellY, 0, m_maskBlackImage))
            {
                MapBlitScaled(m_mapCloseImage, m_mapCloseSurface, &rc, 0, 0, 1);
                MapBlitScaled(m_mapCloseImage, m_mapOpenImage, &rc, 0, 0, 1);
                m_redraw = 1;
            }

            int shipX =
                (int)(g_mainMapA->m_shipX - g_mainMapA->m_mapShiftX + g_mainMapA->m_mapPosX - g_shipCenterOffset);
            int shipY =
                (int)(g_mainMapA->m_shipY - g_mainMapA->m_mapShiftY + g_mainMapA->m_mapPosY - g_shipCenterOffset);
            int dxTarget = (int)(m_targetX - m_moveStartX);
            int dyTarget = (int)(m_targetY - m_moveStartY);
            if (shipY > m_mapRect.top && shipY < m_mapRect.top + 30 && dyTarget < 0)
            {
                m_mapShiftY -= (m_prevShipY - m_shipY);
                m_redraw = 1;
            }
            if (shipY > m_mapRect.bottom - 30 && shipY < m_mapRect.bottom && dyTarget > 0)
            {
                m_mapShiftY -= (m_prevShipY - m_shipY);
                m_redraw = 1;
            }
            if (shipX > m_mapRect.right - 30 && shipX < m_mapRect.right && dxTarget > 0)
            {
                m_mapShiftX -= (m_prevShipX - m_shipX);
                m_redraw = 1;
            }
            if (shipX > m_mapRect.left && shipX < m_mapRect.left + 30 && dxTarget < 0)
            {
                m_mapShiftX -= (m_prevShipX - m_shipX);
                m_redraw = 1;
            }
            if (m_mapShiftX < 0.0f)
                m_mapShiftX = 0.0f;
            if (m_mapShiftY < 0.0f)
                m_mapShiftY = 0.0f;
            if ((float)m_mapCloseRect.right < (float)m_mapRect.right + m_mapShiftX)
                m_mapShiftX = (float)(m_mapCloseRect.right - m_mapRect.right);
            if ((float)m_mapCloseRect.bottom < (float)m_mapRect.bottom + m_mapShiftY)
                m_mapShiftY = (float)(m_mapCloseRect.bottom - m_mapRect.bottom);

            int nearIsland = -1;
            for (int islandIndex = 0; islandIndex < m_islandCount; ++islandIndex)
            {
                for (int cellIndex = 0; cellIndex < 9; ++cellIndex)
                {
                    if (cells[cellIndex] == m_islands[islandIndex].mapCell)
                    {
                        if (cellIndex == 0)
                            nearIsland = islandIndex;
                        if (m_islands[islandIndex].active == 0)
                            OpenIsland((long)islandIndex, (long)cells[cellIndex]);
                    }
                }
            }
            if (m_nearIsland != nearIsland && nearIsland >= 0)
            {
                m_nearIsland = nearIsland;
                int nation = m_islands[nearIsland].nation;
                if (nation < 0)
                {
                    strcpy(format, g_islandNoNationTemplate);
                    g_path->ResolveTemplate(format);
                    sprintf(buffer, format, m_islands[nearIsland].displayName);
                }
                else
                {
                    sprintf(work, g_islandMessageNationTemplate, g_worldData.m_nations[nation].name);
                    g_path->ResolveTemplate(work);
                    sprintf(buffer, m_messages[8].text, work, m_islands[nearIsland].displayName);
                }
                if (m_suppressIslandMessage == 0)
                {
                    SetMessages(1, 8, buffer);
                    g_soundApi->PlaySoundByName(g_soundMapIsland, 0, 0);
                }
            }
            m_nearIsland = nearIsland;
            m_prevShipX = m_shipX;
            m_prevShipY = m_shipY;

            if (m_cachedYears != g_player->m_time.dateParts[5] || m_cachedDays != g_player->m_time.dateParts[3]
                || m_cachedMonths != g_player->m_time.dateParts[4])
            {
                int month = g_player->m_time.dateParts[4];
                const char *monthName = (month >= 1 && month <= 12) ? g_monthTable[month - 1] : "";
                sprintf(buffer, g_intAndStringFormat, g_player->m_time.dateParts[3], monthName);
                m_editTime->SetText(buffer);
                m_cachedSeconds = g_player->m_time.dateParts[0];
                m_cachedMinutes = g_player->m_time.dateParts[1];
                m_cachedHours = g_player->m_time.dateParts[2];
                m_cachedDays = g_player->m_time.dateParts[3];
                m_cachedMonths = g_player->m_time.dateParts[4];
                m_cachedYears = g_player->m_time.dateParts[5];
            }
        }

        for (int fi = 0; fi < 4; ++fi)
            g_flagCounts[fi] += (int)DeltaTime;

        if (m_moving == 0
            && (m_cachedYears != g_player->m_time.dateParts[5] || m_cachedDays != g_player->m_time.dateParts[3]
                || m_cachedHours != g_player->m_time.dateParts[2] || m_cachedMinutes != g_player->m_time.dateParts[1]
                || m_cachedMonths != g_player->m_time.dateParts[4]))
        {
            int hour = g_player->m_time.dateParts[2];
            int minute = g_player->m_time.dateParts[1];
            int day = g_player->m_time.dateParts[3];
            int month = g_player->m_time.dateParts[4];
            const char *monthName = (month >= 1 && month <= 12) ? g_monthTable[month - 1] : "";
            const char *period;
            int displayHour = hour;
            if (hour < 12)
                period = g_periodAm;
            else
                period = g_periodPm;
            if (displayHour >= 12)
                displayHour -= 12;
            if (minute < 10)
                sprintf(buffer, g_timeFormatSingleDigitMinute, day, monthName, displayHour, minute, period);
            else
                sprintf(buffer, g_timeFormatDoubleDigitMinute, day, monthName, displayHour, minute, period);
            m_editTime->SetText(buffer);
            m_cachedSeconds = g_player->m_time.dateParts[0];
            m_cachedMinutes = g_player->m_time.dateParts[1];
            m_cachedHours = g_player->m_time.dateParts[2];
            m_cachedDays = g_player->m_time.dateParts[3];
            m_cachedMonths = g_player->m_time.dateParts[4];
            m_cachedYears = g_player->m_time.dateParts[5];
        }

        if (m_messageDelay == 0)
        {
            if (g_player->m_time.dateParts[4] == g_playerMonth)
            {
                if (((m_moving != 0 && m_messageOpen == 0) || m_messageType == 7)
                    && (int)(g_player->m_time.dateParts[3] / 7) != m_lastWeek)
                {
                    int week = g_player->m_time.dateParts[3] / 7;
                    m_lastWeek = week;
                    g_soundApi->PlaySoundByName(g_soundMapWeek, 0, 0);
                    if (m_crewAngryFlag != 0 && week != 0)
                    {
                        TryBunt();
                        m_crewSalary = CalculateCrewSalary();
                        int msgIndex = (int)SetReputationMessage();
                        sprintf(buffer, m_messages[msgIndex].text, m_crewSalary);
                        SetMessages(1, 0x20, buffer);
                    }
                }
            }
            else
            {
                m_crewSalary = CalculateCrewSalary();
                g_playerMonth = g_player->m_time.dateParts[4];
                int msgIndex = (int)SetReputationMessage();
                sprintf(work, m_messages[6].text, m_crewSalary);
                SetMessages(0, 0, 0);
                SetMessages(1, 6, work);
            }
            if (m_currentAnchor >= 0)
                WaitForTime(DeltaTime);
            if (m_messageOpen != 0 && m_messageType != 7)
                g_timeRate = 0.0f;
            g_player->m_time.TimeSet(g_timeRate);
            g_player->PlayerUpdate((int)DeltaTime);
        }
        g_timeRate = 0.0f;
        m_map2d->ProcessEvent(&pt, 0x113, (int)DeltaTime, 0);
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logExecute);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logExecute);
        throw;
    }
    return 1;
}
