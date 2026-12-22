// CMainMap::Start
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"

void CMainMap::Start()
{
    char buffer[2048];
    char extra[256];
    try
    {
        for (int i = 0; i < 0x3A; ++i)
            ((int *)&m_eventType)[i] = -1;
        m_eventType = -1;
        m_patternNations[0] = -1;
        m_patternNations[1] = -1;
        m_messageDelay = 3;
        m_pendingMessage = -1;
        if (m_created == 0)
        {
            Init();
            m_created = 1;
        }
        else
        {
            m_moving = 0;
        }
        g_timeRate = 0.0f;
        for (int ci = 0; ci < 6; ++ci)
            m_playerState[ci] = (float)g_player->m_time.dateParts[ci];
        if (m_firstStart)
        {
            OpenIsland(g_initialIslandAvilia, 0);
            OpenIsland(g_initialIslandBelflor, 0);
            OpenIsland(g_initialIslandHighrock, 1);
            m_firstStart = 0;
        }
        srand(GetTickCount());
        MapBlitImage(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
        g_dispatch->table->Send_Message(g_dispatch, 0x205, 5, 0, g_startScriptName, 0, 3, g_mapScriptName, 10, 0x5DC);
        m_eventTimer = 0;
        m_lastEventType = -1;
        m_lastEventNation = -1.0f;
        m_messageType = -1;
        m_selectedNation = -1;
        int row = (int)(m_shipY * g_negCellGridScale);
        int col = (int)(m_shipX * g_cellGridScale);
        int cell = col - row * 20;
        for (int ii = 0; ii < m_islandCount; ++ii)
        {
            if (m_islands[ii].mapCell == cell)
            {
                m_nearIsland = ii;
                break;
            }
        }
        m_suppressIslandMessage = 1;
        g_sectorActive = 0;
        g_firstMovePending = 1;
        m_pendingSectorStart = 0;
        m_currentAnchor = -1;
        m_currentIsland = -1;
        SetMessages(0, 0, 0);
        m_map2d->SetModal(0);
        m_map2d->Reset();
        memset(buffer, 0, sizeof(buffer));
        int planks = g_player->GetGoods(g_itemPlanks);
        int sailcloth = g_player->GetGoods(g_itemSailcloth);
        int skill = g_player->GetSkill(1);
        float threshold = g_repairTimeFactor / ((float)abs(skill) + g_oneFloat);
        if (g_player->m_hullRatio < g_oneFloat)
        {
            if (g_player->m_hullRatio < threshold || planks == 0)
            {
                const char *text;
                if (g_player->m_hullRatio < threshold)
                    text = m_repairText[4];
                else
                    text = m_repairText[2];
                sprintf(buffer, g_repairLineFormat, text);
            }
            else
            {
                sprintf(buffer, g_repairLineFormat, m_repairText[0]);
            }
        }
        if (g_player->m_rigRatio < g_oneFloat)
        {
            if (g_player->GetSkill(1) > 0 && sailcloth != 0)
            {
                sprintf(extra, g_sailRepairLineFormat, m_repairText[1]);
            }
            else
            {
                const char *text;
                if (g_player->GetSkill(1) > 0)
                    text = m_repairText[3];
                else
                    text = m_repairText[5];
                sprintf(extra, g_sailRepairMissingLineFormat, text);
            }
            strcat(buffer, extra);
        }
        m_editDesc->SetText(buffer);
        g_savedCursorMode = (int)g_api->GetCursorState(0);
        g_api->SetupCursor(3, 0);
        m_mapShiftX = m_shipX - (float)m_mapRect.right * g_half;
        m_mapShiftY = m_shipY - (float)m_mapRect.bottom * g_half;
        m_redraw = 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logStart);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logStart);
        throw;
    }
}

static int MapPatternAt(CMainMap *map, int layer, int x, int z)
{
    if (layer < 4)
        return map->m_patterns[layer][x][z];
    return map->m_layer[x * 15 + z];
}

void CMainMap::MapSailAndEvent(DWORD DeltaTime, float x, float z)
{
    char buffer[256];
    char format[256];
    char source[256];
    char temp[256];
    char message[256];
    try
    {
        int previousHourCopy = m_prevHour;
        int currentHourVal = g_player->m_time.dateParts[2];
        m_prevHour = currentHourVal;
        if (m_pendingMessage >= 0)
        {
            m_lastSailX = x;
            m_lastSailZ = z;
            return;
        }
        int nearestIslandIndex = -1;
        float best = 10000.0f;
        float densitySum = 0.0f;
        for (int i = 0; i < m_islandCount; ++i)
        {
            int cell = m_islands[i].mapCell;
            float dz = z - ((float)(cell / 20) + g_cellCenterOffset);
            float dx = x - ((float)(cell % 20) + g_cellCenterOffset);
            float currentDistSq = dz * dz + dx * dx;
            if (currentDistSq < best)
            {
                nearestIslandIndex = i;
                best = currentDistSq;
            }
            densitySum += g_oneFloat / currentDistSq;
        }
        if (densitySum > g_oneFloat)
            densitySum = 1.0f;
        int randNumber = rand();
        float intervalMultiplier = 1.0f;
        if ((g_gameInfo->flags & 4) != 0)
            intervalMultiplier = 3.0f;
        if ((g_gameInfo->flags & 8) != 0)
            intervalMultiplier = 1.5f;
        float checkInterval = intervalMultiplier
                              * (g_encounterIntervalBase
                                 / ((float)(randNumber % 0xE) * g_deltaTimeFactor + densitySum + g_encounterEpsilon));

        int patternCount = 0;
        long patternId = -1;
        for (int layerPos = 0; layerPos < 5; ++layerPos)
        {
            if (MapPatternAt(this, layerPos, (int)x, (int)z) != 0)
                ++patternCount;
        }
        int eventType = -1;
        m_eventTimer += (int)DeltaTime;
        if (previousHourCopy != currentHourVal && TryBuntInSea())
        {
            m_lastSailX = x;
            m_lastSailZ = z;
            return;
        }
        if (previousHourCopy != 0xF && currentHourVal == 0xF)
        {
            if ((int)rand() % 0x180 == 0x80)
            {
                m_patternNations[0] = -1;
                m_patternNations[1] = -1;
                SetMessages(1, 10, m_messages[10].text);
                m_lastSailX = x;
                m_lastSailZ = z;
                return;
            }
        }
        if (previousHourCopy != currentHourVal)
        {
            if ((int)rand() % 10000 == 5000)
            {
                m_eventType = 0;
                m_savedState[6] = 1;
                int nation;
                do
                {
                    nation = rand() % (g_worldData.m_nationCount - 1);
                } while (nation == 1 && 1 < g_worldData.m_nationCount);
                sprintf(buffer, g_armadaNationTemplate, g_worldData.m_nations[nation].name);
                g_path->ResolveTemplate(buffer);
                int shipTotal = rand() % 6 + 7;
                sprintf(message, m_armadaLabel, buffer, shipTotal);
                ProcessPattern(0, nation, 0xF);
                for (int j = shipTotal; j < 24; ++j)
                    m_enemyPatterns[0][j] = -1;
                SetMessages(1, m_eventType, message);
                return;
            }
            if ((int)rand() % 10000 == 5000)
            {
                m_eventType = 0;
                m_savedState[6] = 0;
                int nation;
                do
                {
                    nation = rand() % (g_worldData.m_nationCount - 1);
                } while (nation == 1 && 1 < g_worldData.m_nationCount);
                sprintf(buffer, g_fleetNationTemplate, g_worldData.m_nations[nation].name);
                g_path->ResolveTemplate(buffer);
                sprintf(message, m_fleetLabel, buffer);
                int patternIdValue = rand() % 3 + 0x10;
                ProcessPattern(0, nation, patternIdValue);
                SetMessages(1, 0, message);
                return;
            }
        }
        if ((float)m_eventTimer > checkInterval && patternCount != 0)
        {
            int pickedIdx = rand() % patternCount;
            int nation = -1;
            for (int layerPos = 0; layerPos < 5; ++layerPos)
            {
                int patternIdValue = MapPatternAt(this, layerPos, (int)x, (int)z);
                if (patternIdValue == 0)
                    continue;
                if (pickedIdx == 0)
                {
                    nation = (int)GetNationFromLayer(layerPos, (int)x, (int)z, nearestIslandIndex, &patternId);
                    pickedIdx = layerPos;
                    break;
                }
                --pickedIdx;
            }
            if (nation == -1)
            {
                m_eventTimer = 0;
                m_lastSailX = x;
                m_lastSailZ = z;
                return;
            }
            int shipCount = 0;
            if (nation == 1)
            {
                int threshold = 0;
                if ((g_gameInfo->flags & 4) != 0)
                    threshold = 200;
                if ((g_gameInfo->flags & 8) != 0)
                    threshold = 110;
                if (g_player->m_nation == 1)
                    threshold += 40;
                bool roll = ((int)rand() % 300 > threshold + 30);
                shipCount = (int)ProcessPattern(0, 1, patternId);
                long ourHP = 0;
                long enemyHP = 0;
                CalculateOurEnemyHP(&ourHP, &enemyHP);
                bool strong = ((float)ourHP * g_enemyStrongHpRatio <= (float)enemyHP);
                int computedEventVal = (strong && roll) ? 4 : 2;
                eventType = computedEventVal;
                int warStatus = (int)GetWar(pickedIdx, (int)x, (int)z, 1, nearestIslandIndex, 0);
                if (warStatus != 0)
                {
                    eventType = 9;
                    g_soundApi->PlaySoundByName(g_soundMapAttackHostile1, 0, 0);
                }
                else
                {
                    g_soundApi->PlaySoundByName(
                        (strong && roll) ? g_soundMapAttackStrongNation : g_soundMapEnemyStrongNation, 0, 0);
                }
            }
            else if (m_patternInfo[patternId].merchantCount != 0)
            {
                eventType = 1;
                shipCount = (int)ProcessPattern(0, nation, patternId);
                g_soundApi->PlaySoundByName(g_soundMapShipMerchant, 0, 0);
            }
            else
            {
                int threshold = 0;
                if ((g_gameInfo->flags & 4) != 0)
                    threshold = 100;
                if ((g_gameInfo->flags & 8) != 0)
                    threshold = 50;
                bool roll = ((int)rand() % 300 > threshold + 30);
                int *relations = g_player->m_pMarqueStates;
                if (g_player->m_nation == nation)
                    roll = false;
                if (relations && relations[nation] != 2)
                    roll = false;
                shipCount = (int)ProcessPattern(0, nation, patternId);
                long ourHP = 0;
                long enemyHP = 0;
                CalculateOurEnemyHP(&ourHP, &enemyHP);
                if ((float)enemyHP < (float)ourHP * g_minEnemyHpRatio)
                    roll = false;
                eventType = roll ? 3 : 0;
                int warStatus = (int)GetWar(pickedIdx, (int)x, (int)z, nation, nearestIslandIndex, 0);
                if (warStatus != 0)
                {
                    roll = false;
                    eventType = 9;
                    g_soundApi->PlaySoundByName(g_soundMapAttackHostile2, 0, 0);
                }
                else
                {
                    if (relations && relations[nation] != 2)
                        g_soundApi->PlaySoundByName(g_soundMapShipNoRelation, 0, 0);
                    else
                        g_soundApi->PlaySoundByName(roll ? g_soundMapAttackStrongOther : g_soundMapEnemyStrongOther, 0,
                                                    0);
                }
            }
            m_lastEventType = eventType;
            m_lastEventNation = nation;
            m_selectedNation = nation;
            m_eventType = eventType;
            if (eventType == 9)
            {
                strcpy(format, g_warMessageTemplate);
                g_path->ResolveTemplate(format);
                sprintf(buffer, g_warMessageNation1Template, g_worldData.m_nations[m_patternNations[0]].text);
                g_path->ResolveTemplate(buffer);
                sprintf(source, g_warMessageNation2Template, g_worldData.m_nations[m_patternNations[1]].text);
                g_path->ResolveTemplate(source);
                sprintf(message, format, buffer, source);
            }
            else if (eventType == 3 || eventType == 4)
            {
                strcpy(format, g_attackMessageTemplate);
                g_path->ResolveTemplate(format);
                sprintf(source, g_attackCountTemplate, shipCount);
                g_path->ResolveTemplate(source);
                sprintf(temp, format, source);
                sprintf(buffer, g_attackMessageNationTemplate, g_worldData.m_nations[m_patternNations[0]].text);
                g_path->ResolveTemplate(buffer);
                sprintf(message, temp, buffer);
            }
            else
            {
                sprintf(buffer, g_shipMessageNationTemplate, g_worldData.m_nations[m_patternNations[0]].text);
                g_path->ResolveTemplate(buffer);
                strcpy(format, g_shipMessageTemplate);
                g_path->ResolveTemplate(format);
                sprintf(source, g_shipCountTemplate, shipCount);
                g_path->ResolveTemplate(source);
                sprintf(temp, g_patternIdTemplate, patternId);
                g_path->ResolveTemplate(temp);
                sprintf(message, format, buffer, source, temp);
            }
            SetMessages(0, 0, 0);
            if (m_currentAnchor >= 0 && m_anchors[m_currentAnchor].island == -3)
            {
                m_currentAnchor = -1;
                DrawAnchors();
            }
            SetMessages(1, eventType, message);
            m_eventTimer = 0;
        }
        m_lastSailX = x;
        m_lastSailZ = z;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logMapSailAndEvent);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logMapSailAndEvent);
        throw;
    }
}
