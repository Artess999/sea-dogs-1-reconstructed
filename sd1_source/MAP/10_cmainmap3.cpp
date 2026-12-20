// CMainMap selection, movement and generation helpers.
#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "MAP.h"

BOOL CMainMap::ShowIslandCell(long x, long y, long flag, long sprite)
{
    RECT rc;
    g_api2d->v07(sprite, &rc);
    if (flag == 0 && m_cells[x][y] != 0)
        return 0;
    m_cells[x][y] = 1;
    int startX = x - rc.right / 2;
    int startY = y - rc.bottom / 2;
    dword * srcPixels = (dword *)g_api2d->v11(sprite);
    dword * dstPixels = (dword *)g_api2d->v11(m_167BE4);
    int mapWidth = m_mapCloseRect.right;
    if ((int)srcPixels < 10000)
        MessageBoxA(0, aShowislandcell, aError_1, 0);
    if ((int)dstPixels < 10000)
        MessageBoxA(0, aShowislandcell_0, aError_2, 0);
    int rowOffset = mapWidth * startY;
    int srcOffset = 0;
    for (int row = 0; row < rc.bottom; ++row)
    {
        for (int col = 0; col < rc.right; ++col)
        {
            int dx = startX + col;
            int dy = startY + row;
            if (dx >= 0 && dy >= 0 && dx < m_mapCloseRect.right && dy < m_mapCloseRect.bottom)
            {
                dword * dst = &dstPixels[dx + rowOffset];
                dword src = srcPixels[srcOffset + col];
                dword alpha = (src >> 24) + (*dst >> 24);
                dword rgb = *dst & 0xFFFFFF;
                if (alpha > 0xFF)
                    alpha = 0xFF;
                *dst = (alpha << 24) | rgb;
            }
        }
        rowOffset += mapWidth;
        srcOffset += rc.right;
    }
    return 1;
}

BOOL CMainMap::ShowCell(long x, long y, long flag, long sprite)
{
    RECT rc;
    g_api2d->v07(sprite, &rc);
    if (flag == 0 && m_cells[x][y] != 0)
        return 0;
    m_cells[x][y] = 1;
    int startX = g_mapCellWidth * (int)x - (rc.right - g_mapCellWidth) / 2;
    int startY = g_mapCellHeight * (int)y - (rc.bottom - g_mapCellHeight) / 2;
    dword * srcPixels = (dword *)g_api2d->v11(sprite);
    dword * dstPixels = (dword *)g_api2d->v11(m_167BE4);
    int mapWidth = m_mapCloseRect.right;
    if ((int)srcPixels < 10000)
        MessageBoxA(0, aShowcellDwordA, aError_3, 0);
    if ((int)dstPixels < 10000)
        MessageBoxA(0, aShowcellDwordA_0, aError_4, 0);
    int rowOffset = mapWidth * startY;
    int srcOffset = 0;
    for (int row = 0; row < rc.bottom; ++row)
    {
        for (int col = 0; col < rc.right; ++col)
        {
            int dx = startX + col;
            int dy = startY + row;
            if (dx >= 0 && dy >= 0 && dx < m_mapCloseRect.right && dy < m_mapCloseRect.bottom)
            {
                dword * dst = &dstPixels[dx + rowOffset];
                dword src = srcPixels[srcOffset + col];
                dword alpha = (src >> 24) + (*dst >> 24);
                dword rgb = *dst & 0xFFFFFF;
                if (alpha > 0xFF)
                    alpha = 0xFF;
                *dst = (alpha << 24) | rgb;
            }
        }
        rowOffset += mapWidth;
        srcOffset += rc.right;
    }
    return 1;
}

BOOL CMainMap::Stop()
{
    try
    {
        m_014 = 1;
        return 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aBoolCmainmapSt);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aBoolCmainmapSt);
        throw;
    }
}

BOOL CMainMap::Realize()
{
    try
    {
        if (m_03C)
        {
            MapBlitImage(m_008, m_004, 0, 0, 0);
            DrawIslands();
            DrawAnchors();
            m_2d->Reset();
            if (m_040)
                MapBlitRect(m_008, m_5685C, &m_messageRect, 0);
            m_03C = 0;
            m_038 = 1;
        }
        if (m_55788 == 0 && m_167C40 >= 0)
        {
            int idx = m_167C40;
            SetMessages(1, idx, m_messages[idx].text);
            m_167C40 = -1;
        }
        if (m_038)
        {
            if (m_040 == 0)
                DrawIslandsFlags();
            if (g_mainMapA->m_040 == 0)
            {
                RECT rc = m_mapRect;
                int dx = (int)m_167BCC;
                int dy = (int)m_167BD0;
                OffsetRect(&rc, dx, dy);
                int shipX = (int)(m_167BAC - m_167BD4 + m_167BCC - (float)(m_shipRect.right / 2));
                int shipY = (int)(m_167BB0 - m_167BD8 + m_167BD0 - (float)(m_shipRect.bottom / 2));
                MapBlitClipped(m_008, m_167BF4, &rc, shipX, shipY, 1);
            }
            MapBlit(m_008, m_018, m_01C, 0);
        }
        m_038 = 1;
        if (--m_55788 < 0)
            m_55788 = 0;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aBoolCmainmapRe);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aBoolCmainmapRe);
        throw;
    }
    return 1;
}

void CMainMap::CheckCell(long cell)
{
    try
    {
        for (int i = 0; i < m_spriteCount; ++i)
        {
            if (m_sprites[i].active > 0)
                continue;
            for (int j = 0; j < m_sprites[i].count; ++j)
            {
                if ((long)m_sprites[i].cells[j] == cell)
                {
                    m_sprites[i].active = 1;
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
            g_log->v01(aVoidCmainmapCh);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapCh);
        throw;
    }
}

void CMainMap::WaitForTime(DWORD deltaTime)
{
    try
    {
        if (!g_player || (m_040 != 0 && m_167C34 != 7))
            return;
        float f2 = (float)deltaTime * flt_1001bab8;
        float f3 = (float)deltaTime * flt_1001bab4 + m_56874;
        m_56874 = f3;
        if (flt_1001ba94 < f3)
            m_56874 = 300.0f;
        g_20734 = f2 * m_56874 * flt_1001bab0;
        if (m_040 == 0 && m_currentAnchor >= 0)
            SetMessages(1, 7, m_messages[7].text);
        int anchorVal = (m_currentAnchor >= 0) ? m_anchors[m_currentAnchor].island : m_spriteCount;
        if (anchorVal == -2)
        {
            if (g_player->m_time.dateParts[2] == 0x12)
            {
                SetMessages(0, 0, 0);
                m_currentAnchor = -1;
                DrawAnchors();
            }
        }
        else if (anchorVal == -1 && g_player->m_time.dateParts[2] == 6)
        {
            SetMessages(0, 0, 0);
            m_currentAnchor = -1;
            DrawAnchors();
        }
        if (anchorVal > 0 && g_player->m_time.dateParts[3] == m_167C3C)
        {
            SetMessages(0, 0, 0);
            m_currentAnchor = -1;
            DrawAnchors();
        }
        int ix = (int)(m_167BAC * flt_1001baa8);
        int iy = (int)(m_167BB0 * flt_1001baa8);
        float x = (m_167BAC - (float)(ix * 60)) * flt_1001baa8 + (float)ix;
        float y = (m_167BB0 - (float)(iy * 60)) * flt_1001baa8 + (float)iy;
        MapSailAndEvent(deltaTime, x, y);
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapWa);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapWa);
        throw;
    }
}

void CMainMap::StartNewSector(long island)
{
    char nameBuf[64];
    try
    {
        if (!g_dispatch)
        {
            try
            {
                throw aCmainmapStartn_0;
            }
            catch (int e)
            {
                if (g_log)
                {
                    g_log->v01(&e);
                    g_log->v01(aCmainmapStartn_0);
                }
                throw;
            }
            catch (...)
            {
                if (g_log)
                    g_log->v01(aCmainmapStartn_0);
                throw;
            }
        }
        m_55888 = 0;
        int cell = (int)(m_167BAC * flt_1001baa8) - (int)(m_167BB0 * flt_1001baac) * 20;
        g_20730 = 1;
        g_player->m_time.TimeSet(1.0f);
        g_dispatch->table->event(g_dispatch, 0xBCA, 5, 0, 0);
        memcpy(m_55858, m_playerState, 6 * sizeof(float));
        if (island < 0)
        {
            nameBuf[0] = 0;
            m_55790[0] = 1;
            m_55790[1] = cell;
        }
        else
        {
            MAP_ISLAND_ENTRY * isl = &m_islands[island];
            int row = isl->mapCell / 20;
            int col = isl->mapCell % 20;
            m_167BBC = (float)(col * 60 + 30);
            m_167BC0 = (float)(row * 60 + 30);
            float dx = m_167BBC - m_167BAC;
            float angle;
            if (dx == 0.0f)
                angle = 0.0f;
            else
            {
                float at = (float)atan((double)((m_167BC0 - m_167BB0) / dx));
                double base = (m_167BAC < m_167BBC) ? dbl_1001ba28 : dbl_1001ba20;
                angle = (float)(base - at);
            }
            g_player->unk_170 = (float)(angle - dbl_1001ba30);
            strcpy(nameBuf, isl->name);
            m_55790[0] = 1;
            m_55790[1] = isl->mapCell;
            if (m_167C34 == 8)
            {
                m_5578C = 8;
                m_55790[0] = -1;
                int n = rand() % 3;
                for (int i = 0; i < n; ++i)
                {
                    int r = rand() % 2;
                    if (isl->nation == 1 && (rand() % 100) > 20)
                        r = 0;
                }
                int extra = n;
                for (;;)
                {
                    int r = rand() % 4;
                    if (r + n <= extra)
                        break;
                    ++extra;
                }
                g_dispatch->table->event(g_dispatch, 0x204, 5, 0, aS_3, 0xE8, &m_5578C);
            }
        }
        g_dispatch->table->event(g_dispatch, 0x204, 5, 0, aS_4, 0xE8, &m_5578C);
        g_dispatch->table->event(g_dispatch, 0x1F40, 5, 0, aS_5, 0x48, nameBuf);
        g_dispatch->table->event(g_dispatch, 0xBC2, 5, 0, 0);
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapSt);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapSt);
        throw;
    }
}

long CMainMap::GetNationFromLayer(long layer, long x, long z, long nearIsland, long * pattern)
{
    try
    {
        int p = (layer < 4) ? m_patterns[layer][x][z] : m_layer[x * 15 + z];
        if (p == 0)
            return -1;
        if (pattern)
            *pattern = p;
        long nation = layer;
        if (layer == 4)
        {
            if (nearIsland < 0)
                nation = -1;
            else
                nation = m_islands[nearIsland].nation;
            if (nation == 1 && pattern && *pattern < 0x15)
                *pattern = rand() % m_patternCount2 + 0x15;
        }
        return nation;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aLongCmainmapGe);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aLongCmainmapGe);
        throw;
    }
}

long CMainMap::GetShipType(BOOL merchant, long classCode)
{
    int matches[128];
    int count = 0;
    try
    {
        if (merchant)
        {
            for (int i = 0; i < g_worldData.m_shipCount; ++i)
            {
                GAME_SHIP_RECORD * ship = &g_worldData.m_ships[i];
                if (ship->shipClass == classCode && (ship->name & 2) != 0)
                    matches[count++] = i;
            }
        }
        else
        {
            for (int i = 0; i < g_worldData.m_shipCount; ++i)
            {
                GAME_SHIP_RECORD * ship = &g_worldData.m_ships[i];
                if (ship->shipClass == classCode && (ship->name & 1) != 0)
                    matches[count++] = i;
            }
        }
        if (count > 0)
            return matches[rand() % count];
        return -1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aLongCmainmapGe_1);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aLongCmainmapGe_1);
        throw;
    }
}

long CMainMap::GetShipType(BOOL merchant, long minClass, long maxClass)
{
    try
    {
        long cur = maxClass + rand() % (minClass - maxClass + 1);
        long result = -1;
        int tries = 0;
        while (result < 0)
        {
            if (tries >= 64)
            {
                for (int i = 0; i < g_worldData.m_shipCount; ++i)
                {
                    if (g_worldData.m_ships[i].shipClass == cur)
                        return i;
                }
                return result;
            }
            result = GetShipType(merchant, cur);
            ++cur;
            if (cur > minClass)
            {
                cur = maxClass;
                ++tries;
                continue;
            }
            if (cur < maxClass)
                cur = minClass;
            ++tries;
        }
        return result;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aLongCmainmapGe_0);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aLongCmainmapGe_0);
        throw;
    }
}

long CMainMap::ProcessPattern(long idx, long nation, long pattern)
{
    try
    {
        m_55790[idx] = (int)nation;
        int * row = &m_enemyPatterns[idx][0];
        for (int i = 0; i < 24; ++i)
            row[i] = -1;
        if (idx == 0)
        {
            for (int i = 0; i < 24; ++i)
                m_enemyPatterns[1][i] = -1;
        }
        MAP_PATTERN_INFO * info = &m_patternInfo[pattern];
        int n1 = 0;
        for (; n1 < info->x; ++n1)
            row[n1] = (int)GetShipType(1, info->dx, info->y);
        int n2 = 0;
        for (; n2 < info->dy; ++n2)
            row[12 + n2] = (int)GetShipType(0, info->b, info->a);
        return info->dy + info->x;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aLongCmainmapPr);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aLongCmainmapPr);
        throw;
    }
}

void CMainMap::CalculateOurEnemyHP(long * ourHp, long * enemyHp)
{
    try
    {
        long enemy = 0;
        long our = 0;
        for (int i = 0; i < 2; ++i)
        {
            if (m_55790[i] < 0)
                continue;
            for (int j = 0; j < 24; ++j)
            {
                int shipIndex = m_enemyPatterns[i][j];
                if (shipIndex >= 0)
                    enemy += g_worldData.m_ships[shipIndex].hitPoint;
            }
        }
        our += g_player->unk_518;
        for (int k = 1; k < 8; ++k)
        {
            MAP_PLAYER_FLEET_SUB * sub = g_player->unk_12C[k];
            if (sub)
                our += sub->unk_518;
        }
        if (ourHp)
            *ourHp = our;
        if (enemyHp)
            *enemyHp = enemy;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapCa);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapCa);
        throw;
    }
}

BOOL CMainMap::isEnemy(long nation1, long nation2)
{
    try
    {
        if (nation1 < 0 || nation2 < 0 || nation1 == nation2)
            return 0;
        BOOL withPlayer = (nation1 == 1 || nation2 == 1);
        if (!withPlayer)
        {
            int ourNation = g_player->unk_1C8;
            if ((ourNation == nation1 || ourNation == nation2) && g_player->unk_90 != 0)
            {
                if (ourNation != nation1)
                    nation2 = nation1;
                if (g_player->unk_90[nation2] != 2)
                    return 0;
            }
        }
        return 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aBoolCmainmapIs);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aBoolCmainmapIs);
        throw;
    }
}

BOOL CMainMap::GetWar(long existLayer, long x, long y, long firstNation, long nearIsland, long * nation)
{
    int nations[5];
    int patterns[5];
    int layers[5];
    try
    {
        int count = 0;
        int li;
        for (li = 0; li < 5; ++li)
        {
            int pp = (li < 4) ? m_patterns[li][x][y] : m_layer[x * 15 + y];
            if (pp != 0)
                ++count;
        }
        if (count <= 1)
            return 0;
        int matches = 0;
        for (li = 0; li < 5; ++li)
        {
            long p = (li < 4) ? m_patterns[li][x][y] : m_layer[x * 15 + y];
            if (p != 0 && p != existLayer)
            {
                long n1 = GetNationFromLayer(existLayer, x, y, nearIsland, 0);
                long localPattern = 0;
                long n2 = GetNationFromLayer(li, x, y, nearIsland, &localPattern);
                if (isEnemy(n1, n2))
                {
                    nations[matches] = (int)n2;
                    patterns[matches] = localPattern;
                    layers[matches] = li;
                    ++matches;
                }
            }
        }
        if (matches > 0)
        {
            int roll = rand() % 300;
            if (roll > 0xDC)
            {
                int pick = rand() % matches;
                m_5578C = 9;
                ProcessPattern(1, nations[pick], patterns[pick]);
                if (nation)
                    *nation = nations[pick];
                return 1;
            }
        }
        return 0;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aBoolCmainmapGe);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aBoolCmainmapGe);
        throw;
    }
}

int CMainMap::Slot12()
{
    m_014 = 1;
    return 1;
}
