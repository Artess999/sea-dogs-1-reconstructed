// CMainMap selection, movement and generation helpers.
#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "MAP.h"

struct MAP_SECTOR_INFO
{
    char name[0x40];
    int type;
    int cell;
};

BOOL CMainMap::ShowIslandCell(long x, long y, long flag, long sprite)
{
    RECT rc;
    g_api2d->GetSpriteRect(sprite, &rc);
    if (flag == 0 && m_cells[x][y] != 0)
        return 0;
    m_cells[x][y] = 1;
    int startX = x - rc.right / 2;
    int startY = y - rc.bottom / 2;
    dword *srcPixels = (dword *)g_api2d->LockSprite(sprite);
    dword *dstPixels = (dword *)g_api2d->LockSprite(m_mapOpenImage);
    int mapWidth = m_mapCloseRect.right;
    if ((int)srcPixels < 10000)
        MessageBoxA(0, g_showIslandCellSpriteLockErrorText, g_showIslandCellSpriteErrorCaption, 0);
    if ((int)dstPixels < 10000)
        MessageBoxA(0, g_showIslandCellMapLockErrorText, g_showIslandCellMapErrorCaption, 0);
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
                dword *dst = &dstPixels[dx + rowOffset];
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
    g_api2d->GetSpriteRect(sprite, &rc);
    if (flag == 0 && m_cells[x][y] != 0)
        return 0;
    m_cells[x][y] = 1;
    int startX = g_mapCellWidth * (int)x - (rc.right - g_mapCellWidth) / 2;
    int startY = g_mapCellHeight * (int)y - (rc.bottom - g_mapCellHeight) / 2;
    dword *srcPixels = (dword *)g_api2d->LockSprite(sprite);
    dword *dstPixels = (dword *)g_api2d->LockSprite(m_mapOpenImage);
    int mapWidth = m_mapCloseRect.right;
    if ((int)srcPixels < 10000)
        MessageBoxA(0, g_showCellSpriteLockErrorText, g_showCellSpriteErrorCaption, 0);
    if ((int)dstPixels < 10000)
        MessageBoxA(0, g_showCellMapLockErrorText, g_showCellMapErrorCaption, 0);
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
                dword *dst = &dstPixels[dx + rowOffset];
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
        m_active = 1;
        return 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logStop);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logStop);
        throw;
    }
}

BOOL CMainMap::Realize()
{
    try
    {
        if (m_refresh)
        {
            MapBlitImage(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
            DrawIslands();
            DrawAnchors();
            m_map2d->Reset();
            if (m_messageOpen)
                MapBlitRect(m_canvasSurface, m_messageTexture, &m_messageRect, 0);
            m_refresh = 0;
            m_redraw = 1;
        }
        if (m_messageDelay == 0 && m_pendingMessage >= 0)
        {
            SetMessages(1, m_pendingMessage, m_messages[m_pendingMessage].text);
            m_pendingMessage = -1;
        }
        if (m_redraw)
        {
            if (m_messageOpen == 0)
                DrawIslandsFlags();
            if (g_mainMapA->m_messageOpen == 0)
            {
                RECT rc = m_mapRect;
                OffsetRect(&rc, (int)m_mapPosX, (int)m_mapPosY);
                MapBlitClipped(m_canvasSurface, m_shipImage, &rc,
                               (int)(m_shipX - m_mapShiftX + m_mapPosX - (float)(m_shipRect.right / 2)),
                               (int)(m_shipY - m_mapShiftY + m_mapPosY - (float)(m_shipRect.bottom / 2)), 1);
            }
            MapBlit(m_canvasSurface, m_offsetX, m_offsetY, 0);
        }
        m_redraw = 1;
        if (--m_messageDelay < 0)
            m_messageDelay = 0;
        return 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logRealize);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logRealize);
        throw;
    }
}

void CMainMap::CheckCell(long CELL)
{
    try
    {
        for (int i = 0; i < m_spriteCount; ++i)
        {
            if (m_sprites[i].active > 0)
                continue;
            for (int j = 0; j < m_sprites[i].count; ++j)
            {
                if ((long)m_sprites[i].cells[j] == CELL)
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
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logCheckCell);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logCheckCell);
        throw;
    }
}

void CMainMap::WaitForTime(DWORD DeltaTime)
{
    try
    {
        if (!g_player || (m_messageOpen != 0 && m_messageType != 7))
            return;
        float deltaRate = (float)DeltaTime * g_deltaTimeFactor;
        m_timeFactor = (float)DeltaTime * g_anchorTimeStep + m_timeFactor;
        if (m_timeFactor > g_designHalfHeight)
            m_timeFactor = 300.0f;
        g_timeRate = g_anchorTimeRate * (deltaRate * m_timeFactor);
        if (m_messageOpen == 0 && m_currentAnchor >= 0)
            SetMessages(1, 7, m_messages[7].text);
        if (m_anchors[m_currentAnchor].island != -2)
        {
            if (m_anchors[m_currentAnchor].island == -1 && g_player->m_time.dateParts[2] == 6)
            {
                SetMessages(0, 0, 0);
                m_currentAnchor = -1;
                DrawAnchors();
            }
        }
        else
        {
            if (g_player->m_time.dateParts[2] == 0x12)
            {
                SetMessages(0, 0, 0);
                m_currentAnchor = -1;
                DrawAnchors();
            }
        }
        if (m_anchors[m_currentAnchor].island > 0 && g_player->m_time.dateParts[3] == m_anchorExpireDay)
        {
            SetMessages(0, 0, 0);
            m_currentAnchor = -1;
            DrawAnchors();
        }
        int tileGridX = (int)(m_shipX * g_cellGridScale);
        int tileGridY = (int)(m_shipY * g_cellGridScale);
        float worldPositionX = (m_shipX - (float)(tileGridX * 60)) * g_cellGridScale + (float)tileGridX;
        float worldPositionY = (m_shipY - (float)(tileGridY * 60)) * g_cellGridScale + (float)tileGridY;
        MapSailAndEvent(DeltaTime, worldPositionX, worldPositionY);
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logWaitForTime);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logWaitForTime);
        throw;
    }
}

void CMainMap::StartNewSector(long island)
{
    MAP_SECTOR_INFO sector;
    try
    {
        if (!g_dispatch)
        {
            try
            {
                throw g_logStartNewSectorNoApi;
            }
            catch (int e)
            {
                if (g_log)
                {
                    g_log->AppendTrace((void *)e);
                    g_log->AppendTrace(g_logStartNewSectorNoApi);
                }
                throw 0;
            }
            catch (...)
            {
                if (g_log)
                    g_log->AppendTrace(g_logStartNewSectorNoApi);
                throw;
            }
        }
        m_pendingSectorStart = 0;
        int cell = (int)(m_shipX * g_cellGridScale) - (int)(m_shipY * g_negCellGridScale) * 20;
        g_sectorActive = 1;
        g_player->m_time.TimeSet(1.0f);
        g_dispatch->table->Send_Message(g_dispatch, 0xBCA, 5, 0, 0);
        memcpy(m_savedState, m_playerState, 6 * sizeof(float));
        if (island < 0)
        {
            sector.name[0] = 0;
            sector.type = 1;
            sector.cell = cell;
        }
        else
        {
            MAP_ISLAND_ENTRY *isl = &m_islands[island];
            int row = isl->mapCell / 20;
            int col = isl->mapCell % 20;
            m_targetX = (float)(col * 60 + 30);
            m_targetY = (float)(row * 60 + 30);
            float dx = m_targetX - m_shipX;
            float angle;
            if (dx == 0.0f)
                angle = 0.0f;
            else
            {
                float atanAngle = (float)atan((double)((m_targetY - m_shipY) / dx));
                double baseAngle = (m_shipX < m_targetX) ? g_angleHalfPi : g_angleThreeHalfPi;
                angle = (float)(baseAngle - atanAngle);
            }
            g_player->unk_170 = (float)(angle - g_anglePi);
            strcpy(sector.name, isl->name);
            sector.type = 1;
            sector.cell = isl->mapCell;
            if (m_messageType == 8)
            {
                m_eventType = 8;
                m_patternNations[0] = -1;
                int rollCount = rand() % 3;
                for (int i = 0; i < rollCount; ++i)
                {
                    int roll = rand() % 2;
                    if (isl->nation == 1 && (rand() % 100) > 20)
                        roll = 0;
                }
                int extraCount = rollCount;
                for (;;)
                {
                    int roll = rand() % 4;
                    if (roll + rollCount <= extraCount)
                        break;
                    ++extraCount;
                }
                g_dispatch->table->Send_Message(g_dispatch, 0x204, 5, 0, g_sectorEventTag1, 0xE8, &m_eventType);
            }
        }
        g_dispatch->table->Send_Message(g_dispatch, 0x204, 5, 0, g_sectorEventTag2, 0xE8, &m_eventType);
        g_dispatch->table->Send_Message(g_dispatch, 0x1F40, 5, 0, g_sectorEventTag3, 0x48, (char *)&sector);
        g_dispatch->table->Send_Message(g_dispatch, 0xBC2, 5, 0, 0);
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logStartNewSector);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logStartNewSector);
        throw;
    }
}

long CMainMap::GetNationFromLayer(long layer, long x, long z, long near_island, long *pattern)
{
    try
    {
        if (m_patterns[layer][x][z] != 0)
        {
            if (pattern)
                *pattern = m_patterns[layer][x][z];
            long nation = layer;
            if (layer == 4)
            {
                nation = (near_island >= 0) ? m_islands[near_island].nation : -1;
                if (nation == 1 && pattern && *pattern <= 0x14)
                    *pattern = rand() % m_patternCount2 + 0x15;
            }
            return nation;
        }
        return -1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logGetNationFromLayer);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logGetNationFromLayer);
        throw;
    }
}

long CMainMap::GetShipType(BOOL merchant, long class_code)
{
    try
    {
        int matches[128];
        int count = 0;
        if (merchant)
        {
            for (int i = 0; i < g_worldData.m_shipCount; ++i)
            {
                if (g_worldData.m_ships[i].shipClass == class_code && (g_worldData.m_ships[i].name & 2) != 0)
                    matches[count++] = i;
            }
        }
        else
        {
            for (int i = 0; i < g_worldData.m_shipCount; ++i)
            {
                if (g_worldData.m_ships[i].shipClass == class_code && (g_worldData.m_ships[i].name & 1) != 0)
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
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logGetShipTypeByClass);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logGetShipTypeByClass);
        throw;
    }
}

long CMainMap::GetShipType(BOOL merchant, long min_class, long max_class)
{
    try
    {
        long cur = max_class + rand() % (min_class - max_class + 1);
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
            if (cur > min_class)
            {
                cur = max_class;
                ++tries;
                continue;
            }
            if (cur < max_class)
                cur = min_class;
            ++tries;
        }
        return result;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logGetShipTypeByClassRange);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logGetShipTypeByClassRange);
        throw;
    }
}

long CMainMap::ProcessPattern(long idx, long _nation, long _pattern)
{
    try
    {
        m_patternNations[idx] = (int)_nation;
        int *row = &m_enemyPatterns[idx][0];
        for (int i = 0; i < 24; ++i)
            row[i] = -1;
        if (idx == 0)
        {
            for (int i = 0; i < 24; ++i)
                m_enemyPatterns[1][i] = -1;
        }
        MAP_PATTERN_INFO *info = &m_patternInfo[_pattern];
        int shipIdx = 0;
        for (; shipIdx < info->merchantCount; ++shipIdx)
            row[shipIdx] = (int)GetShipType(1, info->merchantMinClass, info->merchantMaxClass);
        int enemyIndex = 0;
        for (; enemyIndex < info->enemyCount; ++enemyIndex)
            row[12 + enemyIndex] = (int)GetShipType(0, info->enemyMinClass, info->enemyMaxClass);
        return info->enemyCount + info->merchantCount;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logProcessPattern);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logProcessPattern);
        throw;
    }
}

void CMainMap::CalculateOurEnemyHP(long *our_hp, long *enemy_hp)
{
    try
    {
        long enemy_total = 0;
        long our_total = 0;
        int i, j;
        for (i = 0; i < 2; ++i)
        {
            if (m_patternNations[i] < 0)
                continue;
            for (j = 0; j < 24; ++j)
            {
                if (m_enemyPatterns[i][j] >= 0)
                    enemy_total += g_worldData.m_ships[m_enemyPatterns[i][j]].hitPoint;
            }
        }
        our_total += g_player->unk_518;
        for (i = 1; i < 8; ++i)
        {
            if (g_player->unk_12C[i])
            {
                MAP_PLAYER_FLEET_SUB *sub = g_player->unk_12C[i];
                our_total += sub->unk_518;
            }
        }
        if (our_hp)
            *our_hp = our_total;
        if (enemy_hp)
            *enemy_hp = enemy_total;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logCalculateOurEnemyHP);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logCalculateOurEnemyHP);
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
            int ourNation = g_player->m_nation;
            if ((ourNation == nation1 || ourNation == nation2) && g_player->m_pMarqueStates != 0)
            {
                if (ourNation != nation1)
                    nation2 = nation1;
                if (g_player->m_pMarqueStates[nation2] != 2)
                    return 0;
            }
        }
        return 1;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logIsEnemy);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logIsEnemy);
        throw;
    }
}

BOOL CMainMap::GetWar(long exist_layer, long x, long y, long first_nation, long near_island, long *nation)
{
    int nations[5];
    int patterns[5];
    int layers[5];
    try
    {
        int layerCount = 0;
        int layerIndex;
        for (layerIndex = 0; layerIndex < 5; ++layerIndex)
        {
            int layerPattern = (layerIndex < 4) ? m_patterns[layerIndex][x][y] : m_layer[x * 15 + y];
            if (layerPattern != 0)
                ++layerCount;
        }
        if (layerCount <= 1)
            return 0;
        int matchCount = 0;
        for (layerIndex = 0; layerIndex < 5; ++layerIndex)
        {
            long patternValue = (layerIndex < 4) ? m_patterns[layerIndex][x][y] : m_layer[x * 15 + y];
            if (patternValue != 0 && patternValue != exist_layer)
            {
                long existNation = GetNationFromLayer(exist_layer, x, y, near_island, 0);
                long localPattern = 0;
                long otherNation = GetNationFromLayer(layerIndex, x, y, near_island, &localPattern);
                if (isEnemy(existNation, otherNation))
                {
                    nations[matchCount] = (int)otherNation;
                    patterns[matchCount] = localPattern;
                    layers[matchCount] = layerIndex;
                    ++matchCount;
                }
            }
        }
        if (matchCount > 0)
        {
            int eventRoll = rand() % 300;
            if (eventRoll > 0xDC)
            {
                int pickedIndex = rand() % matchCount;
                m_eventType = 9;
                ProcessPattern(1, nations[pickedIndex], patterns[pickedIndex]);
                if (nation)
                    *nation = nations[pickedIndex];
                return 1;
            }
        }
        return 0;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logGetWar);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logGetWar);
        throw;
    }
}
