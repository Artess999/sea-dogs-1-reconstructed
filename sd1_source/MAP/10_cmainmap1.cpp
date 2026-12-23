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
        m_map2d = 0;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logCMainMapCtor);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logCMainMapCtor);
        throw;
    }
}

CMainMap::~CMainMap()
{
    try
    {
        SaveAllFiles();
        if (m_map2d)
        {
            m_map2d->~MAP_2D();
            operator delete(m_map2d);
            m_map2d = 0;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logCMainMapDtor);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logCMainMapDtor);
        throw;
    }
}

void CMainMap::SaveAllFiles()
{
    char Buffer[512];
    RECT rect;
    char ReturnedString[256];
    char spriteText[256];
    FILE *f;
    const char *valueTail;
    int i, x, y;
    MAP_PATH *ini;
    dword *image;
    int pitch;
    dword *dataPtr;
    try
    {
        f = fopen(g_mapDataPath, g_mapDataWriteMode);
        if (f)
        {
            g_api2d->GetSpriteRect(m_mapOpenImage, &rect);
            image = (dword *)g_api2d->LockSprite(m_mapOpenImage);
            if ((int)image < 10000)
                MessageBoxA(0, g_saveAllFilesPixelLockErrorText, g_saveAllFilesErrorCaption, 0);
            pitch = rect.right;
            if (image)
            {
                for (y = 0; y < rect.bottom; ++y)
                {
                    for (x = 0; x < rect.right; ++x)
                    {
                        dataPtr = &image[y * pitch + x];
                        m_cells[x][y] = (byte)(*dataPtr >> 24);
                    }
                }
            }
            fwrite(&m_cells[0][0], 0x107AC0, 1, f);
            fclose(f);
        }
        for (y = 0; y < rect.bottom / g_mapCellHeight; ++y)
        {
            for (x = 0; x < rect.right / g_mapCellWidth; ++x)
            {
                m_cells[x][y] = (m_cells[x * g_mapCellWidth][y * g_mapCellHeight] == 0xFF) ? 1 : 0;
            }
        }
        ini = new MAP_PATH(g_mapParamPath, g_emptyDirs[0], g_gameInfo->name);
        Buffer[0] = 0;
        for (i = 0; i < m_islandCount; ++i)
            sprintf(Buffer, g_islandActiveListFormat, Buffer, m_islands[i].active);
        ini->WriteKey(g_islandsSection, g_islandsSectionKey, Buffer);
        sprintf(Buffer, g_pointWriteFormat, (double)m_shipX, (double)m_shipY);
        ini->WriteKey(g_commonSectionPointWrite, g_pointWriteKey, Buffer);
        sprintf(Buffer, g_mapShiftWriteFormat, (double)m_mapShiftX, (double)m_mapShiftY);
        ini->WriteKey(g_commonSectionShiftWrite, g_mapShiftWriteKey, Buffer);
        sprintf(Buffer, g_firstStartWriteFormat, m_firstStart != 0 ? 1 : 0);
        ini->WriteKey(g_commonSectionFirstStartWrite, g_firstStartWriteKey, Buffer);
        sprintf(Buffer, g_crewAngryWriteFormat, m_crewAngryFlag);
        ini->WriteKey(g_commonSectionCrewAngryWrite, g_crewAngryWriteKey, Buffer);
        for (i = 0; i < m_spriteCount; ++i)
        {
            sprintf(Buffer, g_spriteKeyFormat, i);
            ini->GetKey(g_spritesSectionRead, Buffer, ReturnedString);
            valueTail = MapFindToken(ReturnedString, g_unk_1e31c);
            sprintf(spriteText, g_spriteValueFormat, m_sprites[i].active, valueTail);
            ini->WriteKey(g_spritesSectionWrite, Buffer, spriteText);
        }
        delete ini;
        _flushall();
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logSaveAllFiles);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logSaveAllFiles);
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
                sprintf(buffer, g_flagTexturePathFormat, i, j);
                if ((g_flagTextures[j + i * 10] = MapLoadImage(buffer, ReturnedString)) < 0)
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
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logLoadFlags);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logLoadFlags);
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
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logUpdateIslandsLayer);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logUpdateIslandsLayer);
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
        path = new MAP_PATH(g_mapParamPathPatterns, g_emptyDirs[1], g_gameInfo->name);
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
                    sprintf(group, g_nationPatternSectionFormat, g_worldData.m_nations[nationIndex].name);
                    for (int row = 0; row < 15; ++row)
                    {
                        sprintf(key, g_patternRowKeyFormat, row);
                        path->GetKey(group, key, buffer);
                        char *cursor = buffer;
                        for (int col = 0; col < 20; ++col)
                        {
                            cursor = MapSplitToken(cursor, token, g_patternRowDelim);
                            int cellValue = -1;
                            if (*token)
                                sscanf(token, g_patternCellFormat, &cellValue);
                            if (cellValue != -1)
                                m_patterns[nationIndex][col][row] = cellValue;
                        }
                    }
                }
                sscanf(path->GetKey(g_patternIslandSizeSection, g_patternSizeKey), g_patternSizeFormat, &m_patternWidth,
                       &m_patternHeight);
                for (int row = 0; row < m_patternHeight; ++row)
                {
                    sprintf(key, g_patternIslandRowKeyFormat, row);
                    path->GetKey(g_patternIslandSection, key, buffer);
                    char *cursor = buffer;
                    for (int col = 0; col < m_patternWidth; ++col)
                    {
                        cursor = MapSplitToken(cursor, token, g_patternIslandDelim);
                        int cellValue = -1;
                        if (*token)
                            sscanf(token, g_patternIslandCellFormat, &cellValue);
                        if (cellValue != -1)
                            m_patternIsland[row][col] = cellValue;
                    }
                }
                if (path)
                    delete path;
                return;
            }
            sprintf(key, g_patternKeyFormat, i);
            path->GetKey(g_mapPatternsSection, key, buffer);
            if (strlen(buffer))
            {
                sscanf(buffer, g_patternInfoFormat, &m_patternInfo[i].merchantCount, &m_patternInfo[i].merchantMaxClass,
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
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logLoadPatterns);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logLoadPatterns);
        throw;
    }
}

void CMainMap::LoadMessages()
{
    char key[2048];
    char buffer[2048];
    int month;
    try
    {
        memset(m_messages, 0, sizeof(m_messages));
        MAP_PATH *ini = new MAP_PATH(g_mapParamPathMessages, g_emptyDirs[2], g_gameInfo->name);
        sscanf(ini->GetKey(g_commonSectionFirstStartLoad, g_firstStartLoadKey), g_firstStartLoadFormat, &m_firstStart);
        sscanf(ini->GetKey(g_messagesSectionRead, g_numMessagesKey), g_messageCountFormat, &m_messageCount);
        char *cursor;
        for (int i = 0; i < m_messageCount; ++i)
        {
            sprintf(key, g_messageKeyFormat, i);
            ini->GetKey(g_messagesSectionGet, key, buffer);
            sscanf(buffer, g_messageNumberFormat, &m_messages[i].number);
            cursor = MapFindToken(buffer, g_messageNumberDelim);
            if (cursor)
                strncpy(m_messages[i].text, cursor, 0x800);
            ini->GetText(m_messages[i].text);
        }
        delete ini;
        strcpy(key, g_monthsTemplateKey);
        g_path->ResolveTemplate(key);
        cursor = key;
        month = 1;
        memset(g_monthTable, 0, sizeof(g_monthTable));
        while (cursor && strlen(cursor))
        {
            cursor = MapSplitToken(cursor, g_monthTable[month], g_monthDelim);
            ++month;
        }
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logLoadMessages);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logLoadMessages);
        throw;
    }
}

void CMainMap::LoadSprites()
{
    MAP_PATH *path = 0;
    try
    {
        path = new MAP_PATH(g_mapParamPathSprites, g_emptyDirs[3], g_gameInfo->name);
        sscanf(path->GetKey(g_commonSectionPointLoad, g_pointLoadKey), g_pointLoadFormat, &m_shipX, &m_shipY);
        sscanf(path->GetKey(g_commonSectionShiftLoad, g_mapShiftLoadKey), g_mapShiftLoadFormat, &m_mapShiftX,
               &m_mapShiftY);
        sscanf(path->GetKey(g_commonSectionCrewAngryLoad, g_crewAngryLoadKey), g_crewAngryLoadFormat, &m_crewAngryFlag);
        delete path;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logLoadSprites);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logLoadSprites);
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
        path = new MAP_PATH(g_mapParamPathIslands, g_emptyDirs[4], g_gameInfo->name);
        if (m_idf.Open(g_mapIslandsIdfPath))
        {
            m_visibleIslandCount = 0;
            memset(m_islands, 0, sizeof(m_islands));
            const char *list = path->GetKey(g_islandsSectionLoad, g_islandsListKey);
            int index = 0;
            while (true)
            {
                const char *name = m_idf.FindField(index, g_islandNameFieldKey);
                if (!name)
                    break;
                MAP_ISLAND_ENTRY *island = &m_islands[index];
                strcpy(island->name, name);
                island->active = 0;
                if (list)
                {
                    sscanf(list, g_islandActiveFormat, &island->active);
                    list = MapFindToken(list, g_islandListDelim);
                }
                sscanf(m_idf.FindField(index, g_islandMapCellParseKey), g_islandMapCellParseFormat, &island->mapCell,
                       &island->flagX, &island->flagY);
                const char *cls = m_idf.FindField(index, g_islandClassFieldKey);
                if (cls)
                    strcpy(island->className, cls);
                const char *town = m_idf.FindField(index, g_islandTownFieldKey);
                if (town)
                    strcpy(island->town, town);
                island->nation = -1;
                MAP_PLAYER_ISLAND_ENTRY *plist = g_player ? g_player->m_pWorldTable : 0;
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
                    sscanf(m_idf.FindField(index, g_islandNationFieldKey), g_islandNationLoadFormat, &island->nation);
                if (island->active != 0)
                {
                    m_visibleIslands[m_visibleIslandCount] = index;
                    ++m_visibleIslandCount;
                }
                sprintf(file, g_islandTextFilePathFormat, g_gameInfo->name, name);
                MapReadFile(file, island->text, 0x200);
                sprintf(file, g_islandNameFilePathFormat, g_gameInfo->name, name);
                MapReadFile(file, island->displayName, 0x40);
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
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logLoadIslands);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logLoadIslands);
        throw;
    }
}

void CMainMap::LoadAnchors()
{
    char key[256];
    char buffer[256];
    const char *found;
    int n;
    try
    {
        MAP_PATH *path = new MAP_PATH(g_mapParamPathAnchors, g_emptyDirs[5], g_gameInfo->name);
        sscanf(path->GetKey(g_anchorsSectionRead, g_numAnchorsKey), g_anchorCountFormat, &m_anchorCount);
        for (n = 0; n < m_anchorCount; ++n)
        {
            sprintf(key, g_anchorKeyFormat, n);
            path->GetKey(g_anchorsSectionGet, key, buffer);
            sscanf(buffer, g_anchorIslandFormat, &m_anchors[n].island);
            found = MapFindToken(buffer, g_anchorQuoteSearch);
            MapSplitToken(found, m_anchors[n].pos, g_anchorQuoteDelim);
        }
        delete path;
    }
    catch (int e)
    {
        if (g_log)
        {
            g_log->AppendTrace((void *)e);
            g_log->AppendTrace(g_logLoadAnchors);
        }
        throw 0;
    }
    catch (...)
    {
        if (g_log)
            g_log->AppendTrace(g_logLoadAnchors);
        throw;
    }
}
