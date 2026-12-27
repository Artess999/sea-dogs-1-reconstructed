// CMainMap::Execute (per-frame map logic).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"

BOOL CMainMap::Execute(DWORD DeltaTime)
{
    int sailGridY;
    float sailCoordX;
    int mapGridX;
    float mainYSail;
    int xShip;
    // Holds the -20 grid row step while mapCells is built, then the Y move delta.
    int mainMoveDy = -20;
    int mapMoveDx;
    int shipCoordY;
    int nearIslandPos;
    int cursorSpeed;
    int cellRowY;
    int colCell;
    POINT pt;
    int mapCells[9];
    int inner;
    int loopIdx;
    char format[512];
    int motion;
    char nationBuf[512];
    float deltaStep;
    char source[512];
    RECT rc;
    try
    {
        motion = 1;
        MapGetCursor(&pt);
        g_cursorIndex = 0;
        g_cursorOffsetX = 0;
        g_cursorOffsetY = 0;

        if (m_messageOpen == 0)
        {
            if (pt.x >= 10)
            {
                if (pt.x <= g_screenRect.right - 10 && pt.y < 10)
                {
                    g_cursorIndex = 1;
                    g_cursorOffsetX = -(g_cursorRects[6].right / 2);
                }
                if (pt.x <= g_screenRect.right - 10 && pt.y > g_screenRect.bottom - 10)
                {
                    g_cursorIndex = 5;
                    g_cursorOffsetY = -(g_cursorRects[4].bottom);
                    g_cursorOffsetX = -(g_cursorRects[6].right / 2);
                }
            }
            if (pt.x < 10)
            {
                if (pt.y >= 10 && pt.y <= g_screenRect.bottom - 10)
                {
                    g_cursorIndex = 7;
                    g_cursorOffsetY = -(g_cursorRects[6].bottom / 2);
                }
            }
            if (pt.x < 10)
            {
                if (pt.y < 10)
                {
                    g_cursorIndex = 8;
                }
                if (pt.y > g_screenRect.bottom - 10)
                {
                    g_cursorIndex = 6;
                    g_cursorOffsetY = -(g_cursorRects[5].bottom);
                }
            }
            if (pt.x > g_screenRect.right - 10 && pt.y >= 10 && pt.y <= g_screenRect.bottom - 10)
            {
                g_cursorIndex = 3;
                g_cursorOffsetY = -(g_cursorRects[2].bottom / 2);
                g_cursorOffsetX = -(g_cursorRects[2].right);
            }
            if (pt.x > g_screenRect.right - 10)
            {
                if (pt.y < 10)
                {
                    g_cursorIndex = 2;
                    g_cursorOffsetX = -(g_cursorRects[1].right);
                }
            }
            if (pt.x > g_screenRect.right - 10)
            {
                if (pt.y > g_screenRect.bottom - 10)
                {
                    g_cursorIndex = 4;
                    g_cursorOffsetX = -(g_cursorRects[3].right);
                    g_cursorOffsetY = -(g_cursorRects[3].bottom);
                }
            }
            g_api->SetCursorTexture((dword)g_cursorTex[g_cursorIndex]);
            g_moveSpeedRemainder += (int)DeltaTime;
            cursorSpeed = g_moveSpeedRemainder / 10;
            g_moveSpeedRemainder -= cursorSpeed * 10;
            rc = m_mapRect;
            OffsetRect(&rc, (int)m_mapPosX, (int)m_mapPosY);
            if (!PtInRect(&rc, pt) && GetAsyncKeyState(VK_LBUTTON) < 0 || GetAsyncKeyState(VK_SHIFT) < 0)
            {
                cursorSpeed *= 4;
            }
            if (cursorSpeed != 0)
            {
                switch (g_cursorIndex)
                {
                    case 1:
                        if (m_mapShiftY <= g_zeroFloat)
                            motion = 0;
                        m_mapShiftY -= (float)cursorSpeed;
                        m_redraw = 1;
                        break;
                    case 2:
                        m_mapShiftX += (float)cursorSpeed;
                        m_mapShiftY -= (float)cursorSpeed;
                        break;
                    case 3:
                        m_mapShiftX += (float)cursorSpeed;
                        break;
                    case 4:
                        m_mapShiftX += (float)cursorSpeed;
                        m_mapShiftY += (float)cursorSpeed;
                        break;
                    case 5:
                        m_mapShiftY += (float)cursorSpeed;
                        break;
                    case 6:
                        m_mapShiftY += (float)cursorSpeed;
                        m_mapShiftX -= (float)cursorSpeed;
                        break;
                    case 7:
                        if (m_mapShiftX <= g_zeroFloat)
                            motion = 0;
                        m_mapShiftX -= (float)cursorSpeed;
                        break;
                    case 8:
                        if (m_mapShiftX <= g_zeroFloat && m_mapShiftY <= g_zeroFloat)
                            motion = 0;
                        m_mapShiftY -= (float)cursorSpeed;
                        m_mapShiftX -= (float)cursorSpeed;
                        break;
                    default:
                        motion = 0;
                        break;
                }
            }
            if (motion)
                m_redraw = 1;
            if (m_mapShiftX < g_zeroFloat)
                m_mapShiftX = 0.0f;
            if (m_mapShiftY < g_zeroFloat)
                m_mapShiftY = 0.0f;
            if ((float)m_mapRect.right + m_mapShiftX > (float)m_mapCloseRect.right)
                m_mapShiftX = (float)(m_mapCloseRect.right - m_mapRect.right);
            if ((float)m_mapRect.bottom + m_mapShiftY > (float)m_mapCloseRect.bottom)
                m_mapShiftY = (float)(m_mapCloseRect.bottom - m_mapRect.bottom);
        }

        deltaStep = (float)DeltaTime * g_deltaTimeFactor;
        if (m_moving != 0 && m_messageOpen == 0)
        {
            m_redraw = 1;
            g_timeRate = (deltaStep * 1.0f) * g_sailingTimeRate;
            m_moveProgress += deltaStep;
            if (m_moveDistance < m_moveProgress)
            {
                if (m_pendingSectorStart != 0)
                    StartNewSector(m_currentIsland);
                m_moving = 0;
            }
            m_shipX = (m_moveDeltaX * m_moveProgress) / m_moveDistance + m_moveStartX;
            m_shipY = (m_moveDeltaY * m_moveProgress) / m_moveDistance + m_moveStartY;
            if (m_shipX < g_zeroFloat)
                m_shipX = 0.0f;
            if (m_shipY < g_zeroFloat)
                m_shipY = 0.0f;
            if ((float)m_mapCloseRect.right < m_shipX)
                m_shipX = (float)m_mapCloseRect.right;
            if ((float)m_mapCloseRect.bottom < m_shipY)
                m_shipY = (float)m_mapCloseRect.bottom;

            colCell = (int)(m_shipX / (float)g_mapCellWidth);
            cellRowY = (int)(m_shipY / (float)g_mapCellHeight);
            if (m_messageOpen == 0)
            {
                mapGridX = (int)((m_shipX * 1.0f) * g_cellGridScale);
                sailGridY = (int)((m_shipY * 1.0f) * g_cellGridScale);
                sailCoordX = (m_shipX - (float)(mapGridX * 60)) * g_cellGridScale + (float)mapGridX;
                mainYSail = (m_shipY - (float)(sailGridY * 60)) * g_cellGridScale + (float)sailGridY;
                if (sailCoordX != m_lastSailX || mainYSail != m_lastSailZ)
                    MapSailAndEvent(DeltaTime, sailCoordX, mainYSail);
            }

            rc = m_mapRect;
            rc.left = g_mapCellWidth * colCell - (g_mapWidth - g_mapCellWidth) / 2;
            rc.top = g_mapCellHeight * cellRowY - (g_mapHeight - g_mapCellHeight) / 2;
            rc.right = rc.left + g_mapWidth;
            rc.bottom = rc.top + g_mapWidth;

            mapCells[0] = (int)((m_shipX * 1.0f) * g_cellGridScale) - 20 * (int)((m_shipY * 1.0f) * g_negCellGridScale);
            mapCells[1] = (int)((m_shipX * 1.0f) * g_cellGridScale)
                          - mainMoveDy * (int)((m_shipY - (float)(g_mapHeight / 2)) * g_cellGridScale);
            mapCells[2] = (int)((m_shipX + (float)(g_mapWidth / 2)) * g_cellGridScale)
                          - mainMoveDy * (int)((m_shipY - (float)(g_mapHeight / 2)) * g_cellGridScale);
            mapCells[3] = 20 * (int)((m_shipY * 1.0f) * g_cellGridScale)
                          - (int)((m_shipX + (float)(g_mapWidth / 2)) * g_negCellGridScale);
            mapCells[4] = (int)((m_shipX + (float)(g_mapWidth / 2)) * g_cellGridScale)
                          - mainMoveDy * (int)((m_shipY + (float)(g_mapHeight / 2)) * g_cellGridScale);
            mapCells[5] = (int)((m_shipX * 1.0f) * g_cellGridScale)
                          - mainMoveDy * (int)((m_shipY + (float)(g_mapHeight / 2)) * g_cellGridScale);
            mapCells[6] = (int)((m_shipX - (float)(g_mapWidth / 2)) * g_cellGridScale)
                          - mainMoveDy * (int)((m_shipY + (float)(g_mapHeight / 2)) * g_cellGridScale);
            mapCells[7] = 20 * (int)((m_shipY * 1.0f) * g_cellGridScale)
                          - (int)((m_shipX - (float)(g_mapWidth / 2)) * g_negCellGridScale);
            mapCells[8] = (int)((m_shipX - (float)(g_mapWidth / 2)) * g_cellGridScale)
                          - mainMoveDy * (int)((m_shipY - (float)(g_mapHeight / 2)) * g_cellGridScale);

            CheckCell(mapCells[0]);
            if (ShowCell(colCell, cellRowY, 0, m_maskBlackImage))
            {
                MapBlitScaled(m_mapCloseImage, m_mapCloseSurface, &rc, 0, 0, 1);
                MapBlitScaled(m_mapCloseImage, m_mapOpenImage, &rc, 0, 0, 1);
                m_redraw = 1;
            }

            xShip = (int)(g_mainMapA->m_shipX - g_mainMapA->m_mapShiftX + g_mainMapA->m_mapPosX - g_shipCenterOffset);
            shipCoordY =
                (int)(g_mainMapA->m_shipY - g_mainMapA->m_mapShiftY + g_mainMapA->m_mapPosY - g_shipCenterOffset);
            mapMoveDx = (int)(m_targetX - m_moveStartX);
            mainMoveDy = (int)(m_targetY - m_moveStartY);
            if (shipCoordY > m_mapRect.top && shipCoordY < m_mapRect.top + 30 && mainMoveDy < 0)
            {
                m_mapShiftY -= (m_prevShipY - m_shipY);
                m_redraw = 1;
            }
            if (shipCoordY > m_mapRect.bottom - 30 && shipCoordY < m_mapRect.bottom && mainMoveDy > 0)
            {
                m_mapShiftY -= (m_prevShipY - m_shipY);
                m_redraw = 1;
            }
            if (xShip > m_mapRect.right - 30 && xShip < m_mapRect.right && mapMoveDx > 0)
            {
                m_mapShiftX -= (m_prevShipX - m_shipX);
                m_redraw = 1;
            }
            if (xShip > m_mapRect.left && xShip < m_mapRect.left + 30 && mapMoveDx < 0)
            {
                m_mapShiftX -= (m_prevShipX - m_shipX);
                m_redraw = 1;
            }
            if (m_mapShiftX < g_zeroFloat)
                m_mapShiftX = 0.0f;
            if (m_mapShiftY < g_zeroFloat)
                m_mapShiftY = 0.0f;
            if ((float)m_mapRect.right + m_mapShiftX > (float)m_mapCloseRect.right)
                m_mapShiftX = (float)(m_mapCloseRect.right - m_mapRect.right);
            if ((float)m_mapRect.bottom + m_mapShiftY > (float)m_mapCloseRect.bottom)
                m_mapShiftY = (float)(m_mapCloseRect.bottom - m_mapRect.bottom);

            nearIslandPos = -1;
            for (loopIdx = 0; loopIdx < m_islandCount; ++loopIdx)
            {
                for (inner = 0; inner < 9; ++inner)
                {
                    if (mapCells[inner] == m_islands[loopIdx].mapCell)
                    {
                        if (inner == 0)
                            nearIslandPos = loopIdx;
                        if (m_islands[loopIdx].active == 0)
                            OpenIsland((long)loopIdx, (long)mapCells[inner]);
                    }
                }
            }
            if (m_nearIsland != nearIslandPos && nearIslandPos >= 0)
            {
                m_nearIsland = nearIslandPos;
                if (m_islands[nearIslandPos].nation >= 0)
                {
                    sprintf(nationBuf, g_islandMessageNationTemplate,
                            g_worldData.m_nations[m_islands[nearIslandPos].nation].m_name);
                    g_path->ResolveTemplate(nationBuf);
                    sprintf(source, m_messages[8].text, m_islands[nearIslandPos].displayName, nationBuf);
                }
                else
                {
                    strcpy(format, g_islandNoNationTemplate);
                    g_path->ResolveTemplate(format);
                    sprintf(source, format, m_islands[nearIslandPos].displayName);
                }
                if (m_suppressIslandMessage == 0)
                {
                    SetMessages(1, 8, source);
                    g_soundApi->PlaySoundByName(g_soundMapIsland, 0, 0);
                }
            }
            m_nearIsland = nearIslandPos;
            m_prevShipX = m_shipX;
            m_prevShipY = m_shipY;

            if (m_cachedYears != ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[5]
                || m_cachedDays != ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[3]
                || m_cachedMonths != ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[4])
            {
                sprintf(source, g_intAndStringFormat, ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[3],
                        g_monthTable[((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[4]]);
                m_editTime->SetText(source);
                memcpy(&m_cachedSeconds, &((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[0], 6 * sizeof(int));
            }
        }

        for (loopIdx = 0; loopIdx < 4; ++loopIdx)
            g_flagCounts[loopIdx] += (int)DeltaTime;

        if (m_moving == 0
            && (m_cachedYears != ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[5]
                || m_cachedDays != ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[3]
                || m_cachedHours != ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[2]
                || m_cachedMinutes != ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[1]
                || m_cachedMonths != ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[4]))
        {
            if ((unsigned)((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[1] < 10)
            {
                sprintf(source, g_timeFormatSingleDigitMinute, ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[3],
                        g_monthTable[((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[4]],
                        (unsigned)((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[2] >= 12
                            ? ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[2] - 12
                            : ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[2],
                        ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[1],
                        (unsigned)((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[2] >= 12 ? g_periodPm : g_periodAm);
            }
            else
            {
                sprintf(source, g_timeFormatDoubleDigitMinute, ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[3],
                        g_monthTable[((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[4]],
                        (unsigned)((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[2] >= 12
                            ? ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[2] - 12
                            : ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[2],
                        ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[1],
                        (unsigned)(unsigned)((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[2] >= 12
                            ? g_periodPmUnused
                            : g_periodAmUnused);
            }
            m_editTime->SetText(source);
            memcpy(&m_cachedSeconds, &((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[0], 6 * sizeof(int));
        }

        if (m_messageDelay == 0)
        {
            if (((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[4] != g_playerMonth)
            {
                char work[256];
                int msgIndex;
                m_crewSalary = CalculateCrewSalary();
                g_playerMonth = ((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[4];
                msgIndex = (int)SetReputationMessage();
                sprintf(work, m_messages[6].text, m_crewSalary);
                SetMessages(0, 0, 0);
                SetMessages(1, 6, work);
            }
            else
            {
                if ((m_moving != 0 && m_messageOpen == 0) || m_messageType == 7)
                {
                    int week = (int)((unsigned)((MAP_PLAYER_TIME *)&g_player->m_date)->dateParts[3] / 7);
                    if (m_lastWeek != week)
                    {
                        m_lastWeek = week;
                        g_soundApi->PlaySoundByName(g_soundMapWeek, 0, 0);
                        if (m_crewAngryFlag != 0 && week != 0)
                        {
                            TryBunt();
                            m_crewSalary = CalculateCrewSalary();
                            int msgIndex = (int)SetReputationMessage();
                            sprintf(source, m_messages[msgIndex].text, m_crewSalary);
                            SetMessages(1, 0x20, source);
                        }
                    }
                }
            }
            if (m_currentAnchor >= 0)
                WaitForTime(DeltaTime);
            if (m_messageOpen != 0 && m_messageType != 7)
                g_timeRate = 0.0f;
            ((MAP_PLAYER_TIME *)&g_player->m_date)->TimeSet(g_timeRate);
            g_player->PlayerUpdate((int)DeltaTime);
        }
        g_timeRate = 0.0f;
        m_map2d->ProcessEvent(&pt, 0x113, (int)DeltaTime, 0);
        return 1;
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace(g_logExecute);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(g_logExecute);
        throw;
    }
}
