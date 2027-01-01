#include <windows.h>
#include "game_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "MAP.h"

struct MAP_SECTOR_INFO
{
    int cell;
    int unk_04[3];
    int dispatchResult;
    char name[MAP_SECTOR_NAME_CAPACITY];
    int type;
    int sectorCell;
    char unk_5C[0x100];
};

static inline float ComputeSectorAngle(float targetX, float targetY, float shipX, float shipY)
{
    float dx = targetX - shipX;
    float diffY = targetY - shipY;
    float angle;
    float slope;
    if (dx == g_zeroFloat)
        angle = 0.0f;
    else
    {
        slope = diffY / dx;
        if (targetX > shipX)
            angle = (float)(g_angleHalfPi - atan((double)slope));
        else
            angle = (float)(g_angleThreeHalfPi - atan((double)slope));
    }
    angle = (float)(angle - g_anglePi);
    return angle;
}

BOOL CMainMap::ShowIslandCell(long x, long y, long flag, long sprite)
{
    RECT rect;
    try
    {
        int readPos;
        int lineOffset;
        int topY;
        dword *dstPixels;
        dword *imagePixels;
        int destWidth;
        int inputWidth;
        int scanLine;
        int mapX;
        int srcColumn;
        int destXPos;
        dword *colorPtr;
        dword resultAlpha;
        int dy;
        g_api2d->GetSpriteRect(sprite, &rect);
        if (flag == 0 && m_cells[x][y] != 0)
            return 0;
        m_cells[x][y] = 1;
        mapX = (int)x - rect.right / 2;
        topY = (int)y - rect.bottom / 2;
        imagePixels = (dword *)g_api2d->LockSprite(sprite);
        inputWidth = rect.right;
        dstPixels = (dword *)g_api2d->LockSprite(m_mapOpenImage);
        destWidth = m_mapCloseRect.right;
        if ((int)imagePixels < 10000)
            MessageBoxA(0, "ShowIslandCell (DWORD*)_API_2D->SpriteLock(sprite) return < 10000", "Error", 0);
        if ((int)dstPixels < 10000)
            MessageBoxA(0, "ShowIslandCell (DWORD*)_API_2D->SpriteLock(map_open) return < 10000", "Error", 0);
        lineOffset = destWidth * topY;
        readPos = 0;
        for (scanLine = 0; scanLine < rect.right; ++scanLine)
        {
            for (srcColumn = 0; srcColumn < rect.bottom; ++srcColumn)
            {
                destXPos = srcColumn + mapX;
                dy = scanLine + topY;
                if (destXPos >= 0 && dy >= 0 && destXPos < m_mapCloseRect.right && dy < m_mapCloseRect.bottom)
                {
                    colorPtr = &dstPixels[srcColumn + lineOffset + mapX];
                    resultAlpha = (imagePixels[readPos + srcColumn] >> 24) + (*colorPtr >> 24);
                    *colorPtr &= 0xFFFFFF;
                    *colorPtr |= ((resultAlpha > 0xFF) ? 0xFF : resultAlpha) << 24;
                }
            }
            lineOffset += destWidth;
            readPos += inputWidth;
        }
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logShowIslandCell);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logShowIslandCell);
        throw;
    }
}

BOOL CMainMap::ShowCell(long x, long y, long flag, long sprite)
{
    RECT rect;
    try
    {
        int readPos;
        int lineOffset;
        int topY;
        dword *dstPixels;
        dword *imagePixels;
        int destWidth;
        int inputWidth;
        int scanLine;
        int mapX;
        int srcColumn;
        int destXPos;
        dword *colorPtr;
        dword resultAlpha;
        int dy;
        g_api2d->GetSpriteRect(sprite, &rect);
        if (flag == 0 && m_cells[x][y] != 0)
            return 0;
        m_cells[x][y] = 1;
        mapX = g_mapCellWidth * (int)x - (rect.right - g_mapCellWidth) / 2;
        topY = g_mapCellHeight * (int)y - (rect.bottom - g_mapCellHeight) / 2;
        imagePixels = (dword *)g_api2d->LockSprite(sprite);
        inputWidth = rect.right;
        dstPixels = (dword *)g_api2d->LockSprite(m_mapOpenImage);
        destWidth = m_mapCloseRect.right;
        if ((int)imagePixels < 10000)
            MessageBoxA(0, "ShowCell (DWORD*)_API_2D->SpriteLock(sprite) return < 10000", "Error", 0);
        if ((int)dstPixels < 10000)
            MessageBoxA(0, "ShowCell (DWORD*)_API_2D->SpriteLock(map_open) return < 10000", "Error", 0);
        lineOffset = destWidth * topY;
        readPos = 0;
        for (scanLine = 0; scanLine < rect.right; ++scanLine)
        {
            for (srcColumn = 0; srcColumn < rect.bottom; ++srcColumn)
            {
                destXPos = srcColumn + mapX;
                dy = scanLine + topY;
                if (destXPos >= 0 && dy >= 0 && destXPos < m_mapCloseRect.right && dy < m_mapCloseRect.bottom)
                {
                    colorPtr = &dstPixels[srcColumn + lineOffset + mapX];
                    resultAlpha = (imagePixels[readPos + srcColumn] >> 24) + (*colorPtr >> 24);
                    *colorPtr &= 0xFFFFFF;
                    *colorPtr |= ((resultAlpha > 0xFF) ? 0xFF : resultAlpha) << 24;
                }
            }
            lineOffset += destWidth;
            readPos += inputWidth;
        }
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logShowCell);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logShowCell);
        throw;
    }
}

BOOL CMainMap::Stop()
{
    try
    {
        m_stopRequested = 1;
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logStop);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logStop);
        throw;
    }
}

BOOL CMainMap::Realize()
{
    try
    {
        if (m_rebuild)
        {
            MapBlitImage(m_canvasSurface, m_backgroundSurface, 0, 0, 0);
            DrawIslands();
            DrawAnchors();
            m_map2d->Reset();
            if (m_messageOpen)
                MapBlitRect(m_canvasSurface, m_messageTexture, &m_messageRect, 0);
            m_rebuild = 0;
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
                RECT rect = m_mapRect;
                OffsetRect(&rect, (int)m_mapPosX, (int)m_mapPosY);
                MapBlitClipped(m_canvasSurface, m_shipImage, &rect,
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
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logRealize);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logRealize);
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
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logCheckCell);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logCheckCell);
        throw;
    }
}

void CMainMap::WaitForTime(DWORD DeltaTime)
{
    try
    {
        if (!g_player || (m_messageOpen != 0 && m_messageType != MAP_MESSAGE_ANCHOR))
            return;
        float deltaRate = (float)DeltaTime * g_deltaTimeFactor;
        m_timeFactor = (float)DeltaTime * g_anchorTimeStep + m_timeFactor;
        if (m_timeFactor > g_designHalfHeight)
            m_timeFactor = 300.0f;
        g_timeRate = g_anchorTimeRate * (deltaRate * m_timeFactor);
        if (m_messageOpen == 0 && m_currentAnchor >= 0)
            SetMessages(1, MAP_MESSAGE_ANCHOR, m_messages[MAP_MESSAGE_ANCHOR].text);
        if (m_anchors[m_currentAnchor].island != -2)
        {
            if (m_anchors[m_currentAnchor].island == -1 && g_player->m_date.m_time.m_hour == 6)
            {
                SetMessages(0, MAP_MESSAGE_NONE, 0);
                m_currentAnchor = -1;
                DrawAnchors();
            }
        }
        else
        {
            if (g_player->m_date.m_time.m_hour == 0x12)
            {
                SetMessages(0, MAP_MESSAGE_NONE, 0);
                m_currentAnchor = -1;
                DrawAnchors();
            }
        }
        if (m_anchors[m_currentAnchor].island > 0 && g_player->m_date.m_time.m_day == m_anchorExpireDay)
        {
            SetMessages(0, MAP_MESSAGE_NONE, 0);
            m_currentAnchor = -1;
            DrawAnchors();
        }
        int tileGridX = (int)((m_shipX * 1.0f) * g_cellGridScale);
        int tileGridY = (int)((m_shipY * 1.0f) * g_cellGridScale);
        float worldPositionX = (m_shipX - (float)(tileGridX * 60)) * g_cellGridScale + (float)tileGridX;
        float worldPositionY = (m_shipY - (float)(tileGridY * 60)) * g_cellGridScale + (float)tileGridY;
        MapSailAndEvent(DeltaTime, worldPositionX, worldPositionY);
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logWaitForTime);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logWaitForTime);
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
                throw "CMainMap::StartNewSector(long island); api_core == NULL";
            }
            catch (int exceptionCode)
            {
                g_log->AppendTrace((void *)exceptionCode);
                g_log->AppendTrace((void *)g_logStartNewSectorNoApi);
                throw 0;
            }
            catch (...)
            {
                g_log->AppendTrace((void *)g_logStartNewSectorNoApi);
                throw;
            }
        }
        m_pendingSectorStart = 0;
        sector.cell = (int)((double)m_shipX * g_cellGridScale) - (int)((double)m_shipY * g_negCellGridScale) * 20;
        g_sectorActive = 1;
        g_player->m_date.TimeSet(1.0f);
        sector.dispatchResult = g_dispatch->table->Send_Message(g_dispatch, MSG_CORE_GET_INTERFACE, 5, 0, 0);
        memcpy(m_savedState, m_playerState, sizeof(m_playerState));
        if (island >= 0)
        {
            int row = m_islands[island].mapCell / 20;
            int col = m_islands[island].mapCell - row * 20;
            m_targetX = (float)(col * 60 + 30);
            m_targetY = (float)(row * 60 + 30);
            g_player->m_tail.m_sectorAngle = ComputeSectorAngle(m_targetX, m_targetY, m_shipX, m_shipY);
            strcpy(sector.name, m_islands[island].name);
            sector.type = 1;
            sector.sectorCell = m_islands[island].mapCell;
            if (m_messageType == MAP_MESSAGE_ISLAND_INFO)
            {
                m_eventType = MAP_MESSAGE_ISLAND_INFO;
                m_patternNations[0] = -1;
                int i;
                for (i = 0; i < rand() % 3; ++i)
                {
                    int roll = rand() % 2;
                    if (m_islands[island].nation == NATION_PIRATE && (rand() % 100) > 20)
                        roll = 0;
                }
                for (int j = i; j < i + rand() % 4; ++j)
                {
                }
                g_dispatch->table->Send_Message(g_dispatch, MSG_CORE_SET_INTERFACE_DATA, 5, 0, "s",
                                                sizeof(m_eventType) + sizeof(m_patternNations) + sizeof(m_enemyPatterns)
                                                    + sizeof(m_savedState),
                                                &m_eventType);
            }
        }
        else
        {
            sector.name[0] = 0;
            sector.type = 1;
            sector.sectorCell = sector.cell;
        }
        g_dispatch->table->Send_Message(g_dispatch, MSG_CORE_SET_INTERFACE_DATA, 5, 0, "s",
                                        sizeof(m_eventType) + sizeof(m_patternNations) + sizeof(m_enemyPatterns)
                                            + sizeof(m_savedState),
                                        &m_eventType);
        g_dispatch->table->Send_Message(g_dispatch, MSG_CORE_SET_LOCATION, 5, 0, "s", sizeof(PLAYER_LOCATION),
                                        sector.name);
        g_dispatch->table->Send_Message(g_dispatch, MSG_CORE_ACTIVATE_INTERFACE, 5, 0, 0);
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logStartNewSector);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logStartNewSector);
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
            if (layer == MAP_PATTERN_LAYER_COUNT - 1)
            {
                nation = (near_island >= 0) ? m_islands[near_island].nation : -1;
                if (nation == NATION_PIRATE && pattern && *pattern <= MAP_PATTERN_FIXED_MAX)
                    *pattern = rand() % m_patternCount2 + MAP_PATTERN_RANDOM_BASE;
            }
            return nation;
        }
        return -1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logGetNationFromLayer);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logGetNationFromLayer);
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
                if (g_worldData.m_ships[i].m_class == class_code && (g_worldData.m_ships[i].m_nameId & 2) != 0)
                    matches[count++] = i;
            }
        }
        else
        {
            for (int i = 0; i < g_worldData.m_shipCount; ++i)
            {
                if (g_worldData.m_ships[i].m_class == class_code && (g_worldData.m_ships[i].m_nameId & 1) != 0)
                    matches[count++] = i;
            }
        }
        if (count > 0)
            return matches[rand() % count];
        return -1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logGetShipTypeByClass);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logGetShipTypeByClass);
        throw;
    }
}

long CMainMap::GetShipType(BOOL merchant, long min_class, long max_class)
{
    try
    {
        int attempts = 0;
        long shipIndex = -1;
        long shipClass = max_class + rand() % (min_class - max_class + 1);
        while (shipIndex < 0)
        {
            if (attempts >= 64)
                break;
            shipIndex = GetShipType(merchant, shipClass);
            ++shipClass;
            if (shipClass > min_class)
                shipClass = max_class;
            else if (shipClass < max_class)
                shipClass = min_class;
            ++attempts;
        }
        if (shipIndex < 0)
        {
            for (int i = 0; i < g_worldData.m_shipCount; ++i)
            {
                if (g_worldData.m_ships[i].m_class == shipClass)
                    return i;
            }
        }
        return shipIndex;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logGetShipTypeByClassRange);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logGetShipTypeByClassRange);
        throw;
    }
}

long CMainMap::ProcessPattern(long idx, long _nation, long _pattern)
{
    try
    {
        m_patternNations[idx] = (int)_nation;
        memset(m_enemyPatterns[idx], -1, sizeof(m_enemyPatterns[idx]));
        if (idx == 0)
            memset(m_enemyPatterns[1], -1, sizeof(m_enemyPatterns[1]));
        int i;
        for (i = 0; i < m_patternInfo[_pattern].merchantCount; ++i)
            m_enemyPatterns[idx][i] =
                (int)GetShipType(1, m_patternInfo[_pattern].merchantMinClass, m_patternInfo[_pattern].merchantMaxClass);
        for (i = 0; i < m_patternInfo[_pattern].enemyCount; ++i)
            m_enemyPatterns[idx][12 + i] =
                (int)GetShipType(0, m_patternInfo[_pattern].enemyMinClass, m_patternInfo[_pattern].enemyMaxClass);
        return m_patternInfo[_pattern].enemyCount + m_patternInfo[_pattern].merchantCount;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logProcessPattern);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logProcessPattern);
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
        for (i = 0; i < (int)(MAP_PATTERN_NATION_COUNT); ++i)
        {
            if (m_patternNations[i] < 0)
                continue;
            for (j = 0; j < (int)(MAP_ENEMY_PATTERN_FLEET_COUNT); ++j)
            {
                if (m_enemyPatterns[i][j] >= 0)
                    enemy_total += g_worldData.m_ships[m_enemyPatterns[i][j]].m_hitpoint;
            }
        }
        our_total += g_player->m_ship.m_hullMax;
        for (i = 1; i < (int)(PLAYER_CHILD_CAPACITY); ++i)
        {
            if (g_player->m_children[i])
            {
                PLAYER *sub = g_player->m_children[i];
                our_total += sub->m_ship.m_hullMax;
            }
        }
        if (our_hp)
            *our_hp = our_total;
        if (enemy_hp)
            *enemy_hp = enemy_total;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logCalculateOurEnemyHP);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logCalculateOurEnemyHP);
        throw;
    }
}

static inline int MapPlayerNation()
{
    return g_player->m_profile.m_nation;
}

BOOL CMainMap::isEnemy(long nation1, long nation2)
{
    try
    {
        if (nation1 < 0)
            return 0;
        if (nation2 < 0)
            return 0;
        if (nation1 == nation2)
            return 0;
        BOOL withPlayer = (nation1 == NATION_PIRATE || nation2 == NATION_PIRATE);
        int *relations = (int *)g_player->m_pointers.m_pMarqueStates;
        if (!withPlayer)
        {
            if ((MapPlayerNation() == nation1 || MapPlayerNation() == nation2) && relations != 0)
            {
                long enemyNation = (MapPlayerNation() == nation1) ? nation2 : nation1;
                if (relations[enemyNation] != MARQUE_HOSTILE)
                    return 0;
            }
        }
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logIsEnemy);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logIsEnemy);
        throw;
    }
}

BOOL CMainMap::GetWar(long exist_layer, long x, long y, long first_nation, long near_island, long *nation)
{
    int patterns[MAP_PATTERN_LAYER_COUNT];
    long localPattern;
    int layerCount;
    try
    {
        int layerIndex;
        int matchCount = 0;
        int layers[MAP_PATTERN_LAYER_COUNT];
        int nations[MAP_PATTERN_LAYER_COUNT];
        layerCount = 0;
        for (layerIndex = 0; layerIndex < MAP_PATTERN_LAYER_COUNT; ++layerIndex)
        {
            if (m_patterns[layerIndex][x][y] != 0)
                ++layerCount;
        }
        if (layerCount <= 1)
            return 0;
        for (layerIndex = 0; layerIndex < MAP_PATTERN_LAYER_COUNT; ++layerIndex)
        {
            if (m_patterns[layerIndex][x][y] != 0 && m_patterns[layerIndex][x][y] != exist_layer)
            {
                long otherNation;
                long existNation = GetNationFromLayer(exist_layer, x, y, near_island, 0);
                otherNation = GetNationFromLayer(layerIndex, x, y, near_island, &localPattern);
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
            if (rand() % 300 > 0xDC)
            {
                int pickedIndex = rand() % matchCount;
                m_eventType = MAP_MESSAGE_WAR;
                ProcessPattern(1, nations[pickedIndex], patterns[pickedIndex]);
                return 1;
            }
        }
        return 0;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logGetWar);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logGetWar);
        throw;
    }
}
