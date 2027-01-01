#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"

void CMainMap::Start()
{
    char Buffer[2048];
    char extra[256];
    try
    {
        memset(&m_eventType, -1,
               sizeof(m_eventType) + sizeof(m_patternNations) + sizeof(m_enemyPatterns) + sizeof(m_savedState));
        m_eventType = -1;
        m_patternNations[0] = -1;
        m_patternNations[1] = -1;
        m_messageDelay = 3;
        m_pendingMessage = -1;
        if (m_initialized == 0)
        {
            Init();
            m_initialized = 1;
        }
        else
        {
            m_moving = 0;
        }
        g_timeRate = 0.0f;
        memcpy(m_playerState, &g_player->m_date.m_time.m_milliseconds, sizeof(m_playerState));
        if (m_firstStart)
        {
            OpenIsland("avilia", 0);
            OpenIsland("Belflor", 0);
            OpenIsland("Highrock", 1);
            m_firstStart = 0;
        }
        srand(GetTickCount());
        MapBlitImage(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
        g_dispatch->table->Send_Message(g_dispatch, MSG_CORE_SET_STATUS_MESSAGE, 5, 0, "sll", strlen("Map") + 1, "Map",
                                        10, 0x5DC);
        m_eventTimer = 0;
        m_lastEventType = -1;
        m_lastEventNation = -1;
        m_messageType = -1;
        m_selectedNation = -1;
        int currentCell = (int)((double)m_shipX * g_cellGridScale) - (int)((double)m_shipY * g_negCellGridScale) * 20;
        for (int islandIdx = 0; islandIdx < m_islandCount; ++islandIdx)
        {
            if (currentCell == m_islands[islandIdx].mapCell)
            {
                m_nearIsland = islandIdx;
                break;
            }
        }
        m_suppressIslandMessage = 1;
        g_sectorActive = 0;
        g_firstMovePending = 1;
        m_pendingSectorStart = 0;
        m_currentAnchor = -1;
        m_currentIsland = -1;
        SetMessages(0, MAP_MESSAGE_NONE, 0);
        m_map2d->SetModal(0);
        m_map2d->Reset();
        memset(Buffer, 0, sizeof(Buffer));
        int planks = g_player->GetGoods("Planks");
        int sailCloth = g_player->GetGoods("Sailcloth");
        float threshold = g_repairTimeFactor / (fabsf((float)g_player->GetSkill(1)) + g_oneFloat);
        if (g_player->m_ship.m_hullRatio < g_oneFloat)
        {
            if (g_player->m_ship.m_hullRatio < threshold || planks == 0)
            {
                sprintf(Buffer, "%s\x0a",
                        (g_player->m_ship.m_hullRatio >= threshold) ? m_repairText[2] : m_repairText[4]);
            }
            else
            {
                sprintf(Buffer, "%s\x0a", m_repairText[0]);
            }
        }
        if (g_player->m_rig.m_rigRatio < g_oneFloat)
        {
            if (g_player->GetSkill(1) > 0 && sailCloth != 0)
            {
                sprintf(extra, "%s\x0a", m_repairText[1]);
            }
            else
            {
                sprintf(extra, "%s\x0a", (g_player->GetSkill(1) > 0) ? m_repairText[3] : m_repairText[5]);
            }
            strcat(Buffer, extra);
        }
        m_editDesc->SetText(Buffer);
        g_savedCursorMode = (int)g_api->GetCursorState(0);
        g_api->SetupCursor(3, 0);
        m_mapShiftX = m_shipX - (float)m_mapRect.right * g_half;
        m_mapShiftY = m_shipY - (float)m_mapRect.bottom * g_half;
        m_redraw = 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logStart);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logStart);
        throw;
    }
}

struct MapCellPosition : CVECTOR
{
    MapCellPosition(int cell)
    {
        x = (float)(cell % 20) + g_cellCenterOffset;
        y = 0.0f;
        z = (float)(cell / 20) + g_cellCenterOffset;
    }
};

static inline int MapPlayerNation()
{
    return g_player->m_profile.m_nation;
}

static inline void MapIgnorePlayerNation(int value)
{
}

void CMainMap::MapSailAndEvent(DWORD DeltaTime, float x, float z)
{
    try
    {
        char textBuf[256];
        char formatLine[256];
        char source[256];
        char stageText[256];
        char msgText[256];
        int fleetIndex;
        int previousHour = m_prevHour;
        m_prevHour = g_player->m_date.m_time.m_hour;
        if (m_pendingMessage >= 0)
        {
            m_lastSailX = x;
            m_lastSailZ = z;
            return;
        }
        CVECTOR currentPos = CVECTOR(x, 0.0f, z);
        int shipsFound = 0;
        int nearIslandIndex = -1;
        float closestDistSq = 10000.0f;
        float sumDensity = g_zeroFloat;
        int patternLayer = 0;
        long ourHitPoints;
        long adversaryHP;
        for (; patternLayer < m_islandCount; ++patternLayer)
        {
            int cell = m_islands[patternLayer].mapCell;
            CVECTOR gridPos = MapCellPosition(cell);
            float distSq = ~(currentPos - gridPos);
            if (closestDistSq > distSq)
            {
                closestDistSq = distSq;
                nearIslandIndex = patternLayer;
            }
            sumDensity += g_oneFloat / distSq;
        }
        if (sumDensity > g_oneFloat)
            sumDensity = 1.0f;
        float randInterval =
            g_encounterIntervalBase / (((float)(rand() % 0xE) * g_deltaTimeFactor + sumDensity) + g_encounterEpsilon);
        float intervalMultiplier = 1.0f;
        if ((g_gameInfo->languageMask & 4) != 0)
            intervalMultiplier = 3.0f;
        if ((g_gameInfo->languageMask & 8) != 0)
            intervalMultiplier = 1.5f;
        randInterval *= intervalMultiplier;
        int initial = 1;
        int nationIndex = NATION_PIRATE;
        long pattern = -1;
        int patternNum = 0;
        for (patternLayer = 0; patternLayer < MAP_PATTERN_LAYER_COUNT; ++patternLayer)
        {
            if (m_patterns[patternLayer][(int)x][(int)z] != 0)
                ++patternNum;
        }
        int eventType = -1;
        m_eventTimer += (int)DeltaTime;
        if (previousHour != m_prevHour && TryBuntInSea())
            return;
        if (previousHour != 0xF && g_player->m_date.m_time.m_hour == 0xF)
        {
            if ((int)rand() % 0x180 == 0x80)
            {
                m_patternNations[0] = -1;
                m_patternNations[1] = -1;
                SetMessages(1, MAP_MESSAGE_TORNADO, m_messages[MAP_MESSAGE_TORNADO].text);
                m_lastSailX = x;
                m_lastSailZ = z;
                return;
            }
        }
        if (previousHour != m_prevHour)
        {
            if ((int)rand() % 10000 == 5000)
            {
                m_eventType = MAP_MESSAGE_FLEET_ON_HORIZON;
                m_savedState[6] = 1;
                do
                {
                    nationIndex = rand() % (g_worldData.m_nationCount - 1);
                } while (nationIndex == NATION_PIRATE && 1 < g_worldData.m_nationCount);
                sprintf(textBuf, "#map%s#", g_worldData.m_nations[nationIndex].m_name);
                g_path->ResolveTemplate(textBuf);
                int shipTotal = rand() % 6 + 7;
                sprintf(msgText, m_armadaLabel, textBuf, shipTotal);
                ProcessPattern(0, nationIndex, 0xF);
                for (fleetIndex = shipTotal; fleetIndex < (int)(MAP_ENEMY_PATTERN_FLEET_COUNT); ++fleetIndex)
                    m_enemyPatterns[0][fleetIndex] = -1;
                SetMessages(1, m_eventType, msgText);
                return;
            }
        }
        if (previousHour != m_prevHour)
        {
            if ((int)rand() % 10000 == 5000)
            {
                m_eventType = MAP_MESSAGE_FLEET_ON_HORIZON;
                m_savedState[6] = 0;
                do
                {
                    nationIndex = rand() % (g_worldData.m_nationCount - 1);
                } while (nationIndex == NATION_PIRATE && 1 < g_worldData.m_nationCount);
                sprintf(textBuf, "#map%s#", g_worldData.m_nations[nationIndex].m_name);
                g_path->ResolveTemplate(textBuf);
                sprintf(msgText, m_fleetLabel, textBuf);
                ProcessPattern(0, nationIndex, rand() % MAP_PATTERN_FLEET_VARIANT_COUNT + MAP_PATTERN_FLEET_BASE);
                SetMessages(1, m_eventType, msgText);
                return;
            }
        }
        if ((float)m_eventTimer > randInterval && patternNum != 0)
        {
            int pickedIdx = rand() % patternNum;
            int layerIndex = 0;
            for (; layerIndex < MAP_PATTERN_LAYER_COUNT; ++layerIndex)
            {
                if (m_patterns[layerIndex][(int)x][(int)z] == 0)
                    continue;
                if (pickedIdx == 0)
                {
                    nationIndex = (int)GetNationFromLayer(layerIndex, (int)x, (int)z, nearIslandIndex, &pattern);
                    pickedIdx = layerIndex;
                    break;
                }
                --pickedIdx;
            }
            if (nationIndex == -1)
            {
                m_eventTimer = 0;
                return;
            }
            if (nationIndex == NATION_PIRATE)
            {
                int threshold = 0;
                if ((g_gameInfo->languageMask & 4) != 0)
                    threshold = 200;
                if ((g_gameInfo->languageMask & 8) != 0)
                    threshold = 110;
                if (MapPlayerNation() == NATION_PIRATE)
                    threshold += 40;
                int roll = ((int)rand() % 300 > threshold + 30);
                shipsFound = (int)ProcessPattern(0, NATION_PIRATE, pattern);
                CalculateOurEnemyHP(&ourHitPoints, &adversaryHP);
                if ((float)ourHitPoints * g_enemyStrongHpRatio > (float)adversaryHP)
                    roll = 0;
                eventType = roll ? MAP_MESSAGE_ATTACKED_BY_PIRATES : MAP_MESSAGE_PIRATES_ON_HORIZON;
                if (GetWar(pickedIdx, (int)x, (int)z, NATION_PIRATE, nearIslandIndex, 0) != 0)
                {
                    roll = 0;
                    eventType = MAP_MESSAGE_WAR;
                    g_soundApi->PlaySoundByName("mapattack", 0, 0);
                }
                else
                {
                    g_soundApi->PlaySoundByName(roll ? "mapattack" : "mapenemy", 0, 0);
                }
            }
            else if (m_patternInfo[pattern].merchantCount != 0)
            {
                eventType = MAP_MESSAGE_MERCHANT;
                shipsFound = (int)ProcessPattern(0, nationIndex, pattern);
                g_soundApi->PlaySoundByName("mapship", 0, 0);
            }
            else
            {
                int threshold = 0;
                if ((g_gameInfo->languageMask & 4) != 0)
                    threshold = 100;
                if ((g_gameInfo->languageMask & 8) != 0)
                    threshold = 50;
                int roll = ((int)rand() % 300 > threshold + 30);
                if (MapPlayerNation() == nationIndex)
                    roll = 0;
                int *relations = (int *)g_player->m_pointers.m_pMarqueStates;
                if (relations && relations[nationIndex] != MARQUE_HOSTILE)
                    roll = 0;
                shipsFound = (int)ProcessPattern(0, nationIndex, pattern);
                CalculateOurEnemyHP(&ourHitPoints, &adversaryHP);
                if ((float)ourHitPoints * g_minEnemyHpRatio > (float)adversaryHP)
                    roll = 0;
                eventType = roll ? MAP_MESSAGE_ATTACKED_BY_SHIPS : MAP_MESSAGE_FLEET_ON_HORIZON;
                if (GetWar(pickedIdx, (int)x, (int)z, nationIndex, nearIslandIndex, 0) != 0)
                {
                    roll = 0;
                    eventType = MAP_MESSAGE_WAR;
                    g_soundApi->PlaySoundByName("mapattack", 0, 0);
                }
                else
                {
                    if (relations && relations[nationIndex] != MARQUE_HOSTILE)
                        g_soundApi->PlaySoundByName("mapship", 0, 0);
                    else
                        g_soundApi->PlaySoundByName(roll ? "mapattack" : "mapenemy", 0, 0);
                }
            }
            if (eventType >= 0)
            {
                m_lastEventType = eventType;
                m_lastEventNation = nationIndex;
                m_selectedNation = nationIndex;
                m_eventType = eventType;
                if (eventType == MAP_MESSAGE_WAR)
                {
                    strcpy(formatLine, "#MapMessageWAR#");
                    g_path->ResolveTemplate(formatLine);
                    sprintf(textBuf, "#map%s#", g_worldData.m_nations[m_patternNations[0]].m_text);
                    g_path->ResolveTemplate(textBuf);
                    sprintf(source, "#map%s#", g_worldData.m_nations[m_patternNations[1]].m_text);
                    g_path->ResolveTemplate(source);
                    sprintf(msgText, formatLine, textBuf, source);
                }
                else if (eventType == MAP_MESSAGE_ATTACKED_BY_SHIPS || eventType == MAP_MESSAGE_ATTACKED_BY_PIRATES)
                {
                    strcpy(formatLine, "#MapMessageAttack#");
                    g_path->ResolveTemplate(formatLine);
                    sprintf(source, "#attack%d#", shipsFound);
                    g_path->ResolveTemplate(source);
                    sprintf(stageText, formatLine, source);
                    sprintf(textBuf, "#map%s#", g_worldData.m_nations[m_patternNations[0]].m_text);
                    g_path->ResolveTemplate(textBuf);
                    sprintf(msgText, stageText, textBuf);
                }
                else
                {
                    sprintf(textBuf, "#map%s1#", g_worldData.m_nations[m_patternNations[0]].m_text);
                    g_path->ResolveTemplate(textBuf);
                    strcpy(formatLine, "#MapMessageShips#");
                    g_path->ResolveTemplate(formatLine);
                    sprintf(source, "#mapships_%d#", shipsFound);
                    g_path->ResolveTemplate(source);
                    sprintf(stageText, "#pattern%d#", pattern);
                    g_path->ResolveTemplate(stageText);
                    sprintf(msgText, formatLine, textBuf, source, stageText);
                }
                SetMessages(0, MAP_MESSAGE_NONE, 0);
                if (m_currentAnchor >= 0 && m_anchors[m_currentAnchor].island == -3)
                {
                    m_currentAnchor = -1;
                    DrawAnchors();
                }
                SetMessages(1, eventType, msgText);
                m_eventTimer = 0;
                if (m_lastEventType != MAP_MESSAGE_FLEET_ON_HORIZON
                    && m_lastEventType == MAP_MESSAGE_PIRATES_ON_HORIZON)
                    MapIgnorePlayerNation(MapPlayerNation());
            }
        }
        m_lastSailX = x;
        m_lastSailZ = z;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logMapSailAndEvent);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logMapSailAndEvent);
        throw;
    }
}
