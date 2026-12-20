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
            ((int *)&m_5578C)[i] = -1;
        m_5578C = -1;
        m_55790[0] = -1;
        m_55790[1] = -1;
        m_55788 = 3;
        m_167C40 = -1;
        if (m_010 == 0)
        {
            Init();
            m_010 = 1;
        }
        else
        {
            m_167BDC = 0;
        }
        g_20734 = 0.0f;
        for (int ci = 0; ci < 6; ++ci)
            m_playerState[ci] = (float)g_player->m_time.dateParts[ci];
        if (m_firstStart)
        {
            OpenIsland(aAvilia, 0);
            OpenIsland(aBelflor, 0);
            OpenIsland(aHighrock, 1);
            m_firstStart = 0;
        }
        srand(GetTickCount());
        MapBlitImage(m_008, m_004, 0, 0, 0);
        g_dispatch->table->event(g_dispatch, 0x205, 5, 0, aSll, 0, 3, aMap, 10, 0x5DC);
        m_167C28 = 0;
        m_167C2C = -1;
        m_167C30 = -1.0f;
        m_167C34 = -1;
        m_167C38 = -1;
        int row = (int)(m_167BB0 * flt_1001baac);
        int col = (int)(m_167BAC * flt_1001baa8);
        int cell = col - row * 20;
        for (int ii = 0; ii < m_islandCount; ++ii)
        {
            if (m_islands[ii].mapCell == cell)
            {
                m_2E938 = ii;
                break;
            }
        }
        m_060 = 1;
        g_20730 = 0;
        g_unk_1e200 = 1;
        m_55888 = 0;
        m_currentAnchor = -1;
        m_currentIsland = -1;
        SetMessages(0, 0, 0);
        m_2d->SetModal(0);
        m_2d->Reset();
        memset(buffer, 0, sizeof(buffer));
        int planks = g_player->FindItem(aPlanks);
        int sailcloth = g_player->FindItem(aSailcloth);
        int skill = g_player->GetCount(1);
        float threshold = flt_1001baa0 / ((float)abs(skill) + flt_1001baa4);
        if (g_player->unk_520 < flt_1001baa4)
        {
            if (g_player->unk_520 < threshold || planks == 0)
            {
                const char * text;
                if (g_player->unk_520 < threshold)
                    text = m_repairText[4];
                else
                    text = m_repairText[2];
                sprintf(buffer, aS, text);
            }
            else
            {
                sprintf(buffer, aS, m_repairText[0]);
            }
        }
        if (g_player->unk_7F8 < flt_1001baa4)
        {
            if (g_player->GetCount(1) > 0 && sailcloth != 0)
            {
                sprintf(extra, aS_1, m_repairText[1]);
            }
            else
            {
                const char * text;
                if (g_player->GetCount(1) > 0)
                    text = m_repairText[3];
                else
                    text = m_repairText[5];
                sprintf(extra, aS_2, text);
            }
            strcat(buffer, extra);
        }
        m_editDesc->SetText(buffer);
        g_207C8 = (int)g_api->v78(0);
        g_api->v77(3, 0);
        m_167BD4 = m_167BAC - (float)m_mapRect.right * flt_1001ba90;
        m_167BD8 = m_167BB0 - (float)m_mapRect.bottom * flt_1001ba90;
        m_038 = 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapSt_0);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapSt_0);
        throw;
    }
}

static int MapPatternAt(CMainMap * map, int layer, int x, int z)
{
    if (layer < 4)
        return map->m_patterns[layer][x][z];
    return map->m_layer[x * 15 + z];
}

void CMainMap::MapSailAndEvent(DWORD deltaTime, float x, float z)
{
    char buffer[256];
    char format[256];
    char source[256];
    char temp[256];
    char message[256];
    try
    {
        int prev = m_56834;
        int cur = g_player->m_time.dateParts[2];
        m_56834 = cur;
        if (m_167C40 >= 0)
        {
            m_56878 = x;
            m_5687C = z;
            return;
        }
        int nearest = -1;
        float best = 10000.0f;
        float sum = 0.0f;
        for (int i = 0; i < m_islandCount; ++i)
        {
            int cell = m_islands[i].mapCell;
            float dz = z - ((float)(cell / 20) + flt_1001bacc);
            float dx = x - ((float)(cell % 20) + flt_1001bacc);
            float dist = dz * dz + dx * dx;
            if (dist < best)
            {
                nearest = i;
                best = dist;
            }
            sum += flt_1001baa4 / dist;
        }
        if (sum > flt_1001baa4)
            sum = 1.0f;
        int rnd = rand();
        float mult = 1.0f;
        if ((g_gameInfo->flags & 4) != 0)
            mult = 3.0f;
        if ((g_gameInfo->flags & 8) != 0)
            mult = 1.5f;
        float interval = mult * (flt_1001bac4 / ((float)(rnd % 0xE) * flt_1001bab8 + sum + flt_1001bac8));

        int patternCount = 0;
        long patternOut = -1;
        for (int li = 0; li < 5; ++li)
        {
            if (MapPatternAt(this, li, (int)x, (int)z) != 0)
                ++patternCount;
        }
        int eventType = -1;
        m_167C28 += (int)deltaTime;
        if (prev != cur && TryBuntInSea())
        {
            m_56878 = x;
            m_5687C = z;
            return;
        }
        if (prev != 0xF && cur == 0xF)
        {
            if ((int)rand() % 0x180 == 0x80)
            {
                m_55790[0] = -1;
                m_55790[1] = -1;
                SetMessages(1, 10, m_messages[10].text);
                m_56878 = x;
                m_5687C = z;
                return;
            }
        }
        if (prev != cur)
        {
            if ((int)rand() % 10000 == 5000)
            {
                m_5578C = 0;
                m_55858[6] = 1;
                int nation;
                do
                {
                    nation = rand() % (g_worldData.m_nationCount - 1);
                } while (nation == 1 && 1 < g_worldData.m_nationCount);
                sprintf(buffer, aMapS, g_worldData.m_nations[nation].name);
                g_path->ResolveTemplate(buffer);
                int count = rand() % 6 + 7;
                sprintf(message, m_armadaLabel, buffer, count);
                ProcessPattern(0, nation, 0xF);
                for (int j = count; j < 24; ++j)
                    m_enemyPatterns[0][j] = -1;
                SetMessages(1, m_5578C, message);
                return;
            }
            if ((int)rand() % 10000 == 5000)
            {
                m_5578C = 0;
                m_55858[6] = 0;
                int nation;
                do
                {
                    nation = rand() % (g_worldData.m_nationCount - 1);
                } while (nation == 1 && 1 < g_worldData.m_nationCount);
                sprintf(buffer, aMapS_0, g_worldData.m_nations[nation].name);
                g_path->ResolveTemplate(buffer);
                sprintf(message, m_fleetLabel, buffer);
                int pat = rand() % 3 + 0x10;
                ProcessPattern(0, nation, pat);
                SetMessages(1, 0, message);
                return;
            }
        }
        if ((float)m_167C28 > interval && patternCount != 0)
        {
            int pick = rand() % patternCount;
            int nation = -1;
            for (int li = 0; li < 5; ++li)
            {
                int pat = MapPatternAt(this, li, (int)x, (int)z);
                if (pat == 0)
                    continue;
                if (pick == 0)
                {
                    nation = (int)GetNationFromLayer(li, (int)x, (int)z, nearest, &patternOut);
                    pick = li;
                    break;
                }
                --pick;
            }
            if (nation == -1)
            {
                m_167C28 = 0;
                m_56878 = x;
                m_5687C = z;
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
                if (g_player->unk_1C8 == 1)
                    threshold += 40;
                bool roll = ((int)rand() % 300 > threshold + 30);
                shipCount = (int)ProcessPattern(0, 1, patternOut);
                long ourHP = 0;
                long enemyHP = 0;
                CalculateOurEnemyHP(&ourHP, &enemyHP);
                bool strong = ((float)ourHP * flt_1001bac0 <= (float)enemyHP);
                int evt = (strong && roll) ? 4 : 2;
                eventType = evt;
                int war = (int)GetWar(pick, (int)x, (int)z, 1, nearest, 0);
                if (war != 0)
                {
                    eventType = 9;
                    g_api3->v01(aMapattack, 0, 0);
                }
                else
                {
                    g_api3->v01((strong && roll) ? aMapattack_0 : aMapenemy, 0, 0);
                }
            }
            else if (m_patternInfo[patternOut].x != 0)
            {
                eventType = 1;
                shipCount = (int)ProcessPattern(0, nation, patternOut);
                g_api3->v01(aMapship, 0, 0);
            }
            else
            {
                int threshold = 0;
                if ((g_gameInfo->flags & 4) != 0)
                    threshold = 100;
                if ((g_gameInfo->flags & 8) != 0)
                    threshold = 50;
                bool roll = ((int)rand() % 300 > threshold + 30);
                int * relations = g_player->unk_90;
                if (g_player->unk_1C8 == nation)
                    roll = false;
                if (relations && relations[nation] != 2)
                    roll = false;
                shipCount = (int)ProcessPattern(0, nation, patternOut);
                long ourHP = 0;
                long enemyHP = 0;
                CalculateOurEnemyHP(&ourHP, &enemyHP);
                if ((float)enemyHP < (float)ourHP * flt_1001babc)
                    roll = false;
                eventType = roll ? 3 : 0;
                int war = (int)GetWar(pick, (int)x, (int)z, nation, nearest, 0);
                if (war != 0)
                {
                    roll = false;
                    eventType = 9;
                    g_api3->v01(aMapattack_1, 0, 0);
                }
                else
                {
                    if (relations && relations[nation] != 2)
                        g_api3->v01(aMapship_0, 0, 0);
                    else
                        g_api3->v01(roll ? aMapattack_2 : aMapenemy_0, 0, 0);
                }
            }
            m_167C2C = eventType;
            m_167C30 = nation;
            m_167C38 = nation;
            m_5578C = eventType;
            if (eventType == 9)
            {
                strcpy(format, aMapmessagewar);
                g_path->ResolveTemplate(format);
                sprintf(buffer, aMapS_1, g_worldData.m_nations[m_55790[0]].text);
                g_path->ResolveTemplate(buffer);
                sprintf(source, aMapS_2, g_worldData.m_nations[m_55790[1]].text);
                g_path->ResolveTemplate(source);
                sprintf(message, format, buffer, source);
            }
            else if (eventType == 3 || eventType == 4)
            {
                strcpy(format, aMapmessageatta);
                g_path->ResolveTemplate(format);
                sprintf(source, aAttackD, shipCount);
                g_path->ResolveTemplate(source);
                sprintf(temp, format, source);
                sprintf(buffer, aMapS_3, g_worldData.m_nations[m_55790[0]].text);
                g_path->ResolveTemplate(buffer);
                sprintf(message, temp, buffer);
            }
            else
            {
                sprintf(buffer, aMapS1, g_worldData.m_nations[m_55790[0]].text);
                g_path->ResolveTemplate(buffer);
                strcpy(format, aMapmessageship);
                g_path->ResolveTemplate(format);
                sprintf(source, aMapshipsD, shipCount);
                g_path->ResolveTemplate(source);
                sprintf(temp, aPatternD_0, patternOut);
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
            m_167C28 = 0;
        }
        m_56878 = x;
        m_5687C = z;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapMa);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapMa);
        throw;
    }
}
