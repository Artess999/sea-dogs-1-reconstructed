// CMainMap construction, persistence, and table loaders.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"

void IDF::Close()
{
    if (m_hFile)
        CloseHandle(m_hFile);
    if (m_offsets)
        free(m_offsets);
    if (m_keys)
        free(m_keys);
    m_offsets = 0;
    m_keys = 0;
    m_hFile = 0;
    m_cacheCount = 0;
    m_cacheNext = 0;
}

CMainMap::CMainMap()
{
    try
    {
        m_active = 1;
        m_created = 0;
        m_backgroundSurface = (int)0xFFFFFFFF;
        m_canvasSurface = (int)0xFFFFFFFF;
        m_redraw = 1;
        m_messageVisible = 0;
        unk_054 = 0;
        m_modal = 0;
        unk_05C = 0;
        m_refresh = 1;
        m_2d = 0;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aCmainmapCmainm);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aCmainmapCmainm);
        throw;
    }
}

CMainMap::~CMainMap()
{
    try
    {
        SaveAllFiles();
        if (m_2d)
        {
            m_2d->~MAP_2D();
            operator delete(m_2d);
            m_2d = 0;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aCmainmapCmainm_0);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aCmainmapCmainm_0);
        throw;
    }
}

void CMainMap::SaveAllFiles()
{
    char buffer[256];
    char key[256];
    char value[256];
    char spriteValue[512];
    try
    {
        int width = 0;
        int height = 0;
        FILE *f = fopen(FileName, Mode);
        if (f)
        {
            RECT rc;
            g_api2d->v07(m_mapOpenImage, &rc);
            width = rc.right;
            height = rc.bottom;
            dword *pixels = (dword *)g_api2d->v11(m_mapOpenImage);
            if ((int)pixels < 10000)
                MessageBoxA(0, Text, Caption, 0);
            if (pixels)
            {
                for (int y = 0; y < height; ++y)
                {
                    for (int x = 0; x < width; ++x)
                        m_cells[x][y] = (byte)(pixels[y * width + x] >> 24);
                }
            }
            fwrite(&m_cells[0][0], 0x107AC0, 1, f);
            fclose(f);
        }
        for (int y = 0; y < height / g_mapCellHeight; ++y)
        {
            for (int x = 0; x < width / g_mapCellWidth; ++x)
            {
                m_cells[x][y] = (m_cells[x * g_mapCellWidth][y * g_mapCellHeight] == 0xFF) ? 1 : 0;
            }
        }
        MAP_PATH *path = new MAP_PATH(aResourceIniMap, g_emptyDirs[0], g_gameInfo->name);
        buffer[0] = 0;
        for (int i = 0; i < m_islandCount; ++i)
            sprintf(buffer, Format, buffer, m_islands[i].active);
        path->WriteKey(aIslands_0, KeyName, buffer);
        sprintf(buffer, a2f2f, (double)m_shipX, (double)m_shipY);
        path->WriteKey(aCommon, aPnt, buffer);
        sprintf(buffer, a2f2f_0, (double)m_mapShiftX, (double)m_mapShiftY);
        path->WriteKey(aCommon_0, aMapShift, buffer);
        sprintf(buffer, aD, m_firstStart != 0 ? 1 : 0);
        path->WriteKey(aCommon_1, aFirstStart, buffer);
        sprintf(buffer, aD_0, m_crewAngryFlag);
        path->WriteKey(aCommon_2, aCrewAngryEvent, buffer);
        for (int si = 0; si < m_spriteCount; ++si)
        {
            sprintf(buffer, aSpriteD, si);
            path->GetKey(aSprites, buffer, value);
            const char *tail = MapFindToken(value, aDS);
            sprintf(spriteValue, aDS_0, m_sprites[si].active, tail);
            path->WriteKey(aSprites_0, buffer, spriteValue);
        }
        delete path;
        fflush(0);
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapSa);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapSa);
        throw;
    }
}

void CMainMap::LoadFlags()
{
    char buffer[256];
    try
    {
        for (int i = 0; i < 4; ++i)
        {
            g_flagCounts[i] = 0;
            for (int j = 0; j < 10; ++j)
            {
                sprintf(buffer, aFlagsGerbDDTga, i, j);
                int image = MapLoadImage(buffer, ReturnedString);
                g_flagTextures[j + i * 10] = image;
                if (image < 0)
                {
                    g_flagMissing[i] = j;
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
            g_log->v01(aVoidCmainmapLo);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapLo);
        throw;
    }
}

void CMainMap::UpdateIslandsLayer()
{
    try
    {
        int halfW = m_patternWidth / 2;
        int halfH = m_patternHeight / 2;
        for (int i = 0; i < m_islandCount; ++i)
        {
            int cell = m_islands[i].mapCell;
            if (cell < 0)
                continue;
            int row = cell / 20;
            int col = cell % 20;
            for (int r = row - halfH; r <= row + halfH; ++r)
            {
                for (int c = col - halfW; c <= col + halfW; ++c)
                {
                    if (c < 0 || c >= 20 || r < 0 || r >= 15)
                        continue;
                    int pattern = (m_islands[i].nation < 0) ? 0 : m_patternIsland[r - row + halfH][c - col + halfW];
                    if (pattern != 0)
                        m_layer[r + c * 15] = pattern;
                }
            }
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapUp);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapUp);
        throw;
    }
}

void CMainMap::LoadPatterns()
{
    char key[256];
    char group[256];
    char buffer[512];
    char token[256];
    MAP_PATH *path = 0;
    try
    {
        path = new MAP_PATH(aResourceIniMap_0, g_emptyDirs[1], g_gameInfo->name);
        m_patternCount2 = 0;
        memset(m_patterns, 0, (0x5DC) * 4);
        memset(m_patternIsland, 0, 0x400 * 4);
        memset(m_patternInfo, 0, 0x180 * 4);
        int i = 0;
        for (;;)
        {
            if (i >= 64)
            {
                for (int nationIndex = 0; nationIndex < 4; ++nationIndex)
                {
                    sprintf(group, aPatternS, g_worldData.m_nations[nationIndex].name);
                    for (int row = 0; row < 15; ++row)
                    {
                        sprintf(key, aMapD, row);
                        path->GetKey(group, key, buffer);
                        char *cursor = buffer;
                        for (int col = 0; col < 20; ++col)
                        {
                            cursor = MapSplitToken(cursor, token, g_patternRowDelim);
                            int cellValue = -1;
                            if (*token)
                                sscanf(token, aD_1, &cellValue);
                            if (cellValue != -1)
                                m_patterns[nationIndex][col][row] = cellValue;
                        }
                    }
                }
                sscanf(path->GetKey(aPatternisland, aDxdy), aDD_0, &m_patternWidth, &m_patternHeight);
                for (int row = 0; row < m_patternHeight; ++row)
                {
                    sprintf(key, aMapD_0, row);
                    path->GetKey(aPatternisland_0, key, buffer);
                    char *cursor = buffer;
                    for (int col = 0; col < m_patternWidth; ++col)
                    {
                        cursor = MapSplitToken(cursor, token, g_patternIslandDelim);
                        int cellValue = -1;
                        if (*token)
                            sscanf(token, aD_2, &cellValue);
                        if (cellValue != -1)
                            m_patternIsland[row][col] = cellValue;
                    }
                }
                if (path)
                    delete path;
                return;
            }
            sprintf(key, aPatternD, i);
            path->GetKey(aMappatterns, key, buffer);
            if (strlen(buffer))
            {
                sscanf(buffer, aDDDDDD, &m_patternInfo[i].merchantCount, &m_patternInfo[i].merchantMaxClass,
                       &m_patternInfo[i].merchantMinClass, &m_patternInfo[i].enemyCount,
                       &m_patternInfo[i].enemyMaxClass, &m_patternInfo[i].enemyMinClass);
                if (i > 20)
                    ++m_patternCount2;
            }
            ++i;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapLo_0);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapLo_0);
        throw;
    }
}

void CMainMap::LoadMessages()
{
    char key[256];
    char buffer[2048];
    char monthBuf[2048];
    MAP_PATH *path = 0;
    try
    {
        memset(m_messages, 0, sizeof(m_messages));
        path = new MAP_PATH(aResourceIniMap_1, g_emptyDirs[2], g_gameInfo->name);
        sscanf(path->GetKey(aCommon_3, aFirstStart_0), aD_3, &m_firstStart);
        sscanf(path->GetKey(aMessages, aNummessages), aD_4, &m_messageCount);
        for (int i = 0; i < m_messageCount; ++i)
        {
            sprintf(key, aMessageD, i);
            path->GetKey(aMessages_0, key, buffer);
            sscanf(buffer, aD_5, &m_messages[i].number);
            const char *text = MapFindToken(buffer, g_messageNumberDelim);
            if (text)
                strncpy(m_messages[i].text, text, 0x800);
            path->GetText(m_messages[i].text);
        }
        if (path)
            delete path;
        strcpy(monthBuf, aMonths);
        g_path->ResolveTemplate(monthBuf);
        memset(&g_unk_1e060, 0, sizeof(g_unk_1e060));
        memset(g_monthTable, 0, sizeof(g_monthTable));
        char *cursor = monthBuf;
        int index = 0;
        for (;;)
        {
            if (!cursor || !*cursor)
                break;
            cursor = MapSplitToken(cursor, g_monthTable[index], g_monthDelim);
            ++index;
            if (index >= 12)
                break;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapLo_1);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapLo_1);
        throw;
    }
}

void CMainMap::LoadSprites()
{
    MAP_PATH *path = 0;
    try
    {
        path = new MAP_PATH(aResourceIniMap_2, g_emptyDirs[3], g_gameInfo->name);
        sscanf(path->GetKey(aCommon_4, aPnt_0), aFF, &m_shipX, &m_shipY);
        sscanf(path->GetKey(aCommon_5, aMapShift_0), aFF_0, &m_mapShiftX, &m_mapShiftY);
        sscanf(path->GetKey(aCommon_6, aCrewAngryEvent_0), aD_6, &m_crewAngryFlag);
        if (path)
            delete path;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapLo_2);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapLo_2);
        throw;
    }
}

void CMainMap::LoadIslands()
{
    char buffer[256];
    char file[256];
    MAP_PATH *path = 0;
    try
    {
        path = new MAP_PATH(aResourceIniMap_3, g_emptyDirs[4], g_gameInfo->name);
        if (m_idf.Open(aResourceWorlds))
        {
            m_visibleIslandCount = 0;
            memset(m_islands, 0, sizeof(m_islands));
            const char *list = path->GetKey(aIslands_2, aIslands_1);
            int index = 0;
            while (true)
            {
                const char *name = m_idf.FindField(index, String1);
                if (!name)
                    break;
                MAP_ISLAND_ENTRY *island = &m_islands[index];
                strcpy(island->name, name);
                island->active = 0;
                if (list)
                {
                    sscanf(list, aD_7, &island->active);
                    list = MapFindToken(list, g_islandListDelim);
                }
                int extra1 = 0;
                int extra2 = 0;
                sscanf(m_idf.FindField(index, aMapCell), aDDD, &island->mapCell, &extra1, &extra2);
                const char *cls = m_idf.FindField(index, aClass);
                if (cls)
                    strcpy(island->className, cls);
                const char *town = m_idf.FindField(index, aTown);
                if (town)
                    strcpy(island->town, town);
                island->nation = -1;
                MAP_PLAYER_ISLAND_ENTRY *plist = g_player ? g_player->unk_9C : 0;
                if (plist)
                {
                    int plistCount = plist[0].count;
                    for (int j = 0; j < plistCount; ++j)
                    {
                        if (!_strcmpi(name, plist[j].name))
                        {
                            island->nation = plist[j].nation;
                            if (island->nation == 4)
                                island->nation = 1;
                            break;
                        }
                    }
                }
                if (island->nation < 0)
                    sscanf(m_idf.FindField(index, aNation), aD_8, &island->nation);
                if (island->active != 0)
                {
                    m_visibleIslands[m_visibleIslandCount] = index;
                    ++m_visibleIslandCount;
                }
                sprintf(file, aResourceTextsS, g_gameInfo->name, name);
                MapReadFile(file, island->text, 0x200);
                sprintf(file, aResourceTextsS_0, g_gameInfo->name, name);
                MapReadFile(file, island->unk_048, 0x40);
                if (island->mapCell < 0)
                    break;
                ++index;
            }
            m_islandCount = index;
            m_scroll->SetScrollRange(0, 0, m_visibleIslandCount);
            if (path)
                delete path;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapLo_3);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapLo_3);
        throw;
    }
}

void CMainMap::LoadAnchors()
{
    char key[256];
    char buffer[256];
    MAP_PATH *path = 0;
    try
    {
        path = new MAP_PATH(aResourceIniMap_4, g_emptyDirs[5], g_gameInfo->name);
        sscanf(path->GetKey(aAnchors, aNumanchors), aD_9, &m_anchorCount);
        for (int i = 0; i < m_anchorCount; ++i)
        {
            sprintf(key, aAnchorD, i);
            path->GetKey(aAnchors_0, key, buffer);
            sscanf(buffer, aD_10, &m_anchors[i].island);
            const char *quote = MapFindToken(buffer, g_anchorQuoteSearch);
            if (quote)
                MapSplitToken(quote, m_anchors[i].pos, g_anchorQuoteDelim);
        }
        if (path)
            delete path;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->v01(&e);
            g_log->v01(aVoidCmainmapLo_4);
        }
        throw;
    }
    catch (...)
    {
        if (g_log)
            g_log->v01(aVoidCmainmapLo_4);
        throw;
    }
}
