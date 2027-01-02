#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "MAP.h"

void IDF::Close()
{
    if (m_hFile && m_hFile != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_hFile);
    }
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
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logCMainMapCtor);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logCMainMapCtor);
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
            delete m_map2d;
        }
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logCMainMapDtor);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logCMainMapDtor);
        throw;
    }
}

void CMainMap::SaveAllFiles()
{
    char Buffer[512];
    RECT rect = {0, 0, 0, 0};
    char ReturnedString[256];
    char spriteText[256];
    FILE *fileOutput;
    const char *valueTail;
    int i, x, y;
    LOCALIZED_PATH *ini;
    dword *image;
    int pitch;
    dword *dataPtr;
    try
    {
        fileOutput = fopen("RESOURCE\\IMAGES\\MAP\\map.dat", "w+b");
        if (fileOutput)
        {
            g_api2d->GetSpriteRect(m_mapOpenImage, &rect);
            image = (dword *)g_api2d->LockSprite(m_mapOpenImage);
            if ((int)image < 10000)
                MessageBoxA(0, "Destructor DST<10000", "Error", 0);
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
            fwrite(&m_cells[0][0], sizeof(m_cells), 1, fileOutput);
            fclose(fileOutput);
        }
        for (y = 0; y < rect.bottom / g_mapCellHeight; ++y)
        {
            for (x = 0; x < rect.right / g_mapCellWidth; ++x)
            {
                m_cells[x][y] = (m_cells[x * g_mapCellWidth][y * g_mapCellHeight] == 0xFF) ? 1 : 0;
            }
        }
        ini = new LOCALIZED_PATH("RESOURCE\\INI\\mapparam.ini", g_emptyDirs[0], g_gameInfo->language);
        Buffer[0] = 0;
        for (i = 0; i < m_islandCount; ++i)
            sprintf(Buffer, "%s%d,", Buffer, m_islands[i].active);
        ini->WriteKey("Islands", "islands", Buffer);
        sprintf(Buffer, "%.2f,%.2f", (double)m_shipX, (double)m_shipY);
        ini->WriteKey("Common", "pnt", Buffer);
        sprintf(Buffer, "%.2f,%.2f", (double)m_mapShiftX, (double)m_mapShiftY);
        ini->WriteKey("Common", "map_shift", Buffer);
        sprintf(Buffer, "%d", m_firstStart != 0 ? 1 : 0);
        ini->WriteKey("Common", "first_start", Buffer);
        sprintf(Buffer, "%d", m_crewAngryFlag);
        ini->WriteKey("Common", "crew_angry_event_message", Buffer);
        for (i = 0; i < m_spriteCount; ++i)
        {
            sprintf(Buffer, "sprite%d", i);
            ini->GetKey("Sprites", Buffer, ReturnedString);
            valueTail = MapFindToken(ReturnedString, ",");
            sprintf(spriteText, "%d,%s", m_sprites[i].active, valueTail);
            ini->WriteKey("Sprites", Buffer, spriteText);
        }
        delete ini;
        _flushall();
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logSaveAllFiles);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logSaveAllFiles);
        throw;
    }
}

void CMainMap::LoadFlags()
{
    char buffer[256];
    try
    {
        for (int i = 0; i < MAP_FLAG_TYPE_COUNT; ++i)
        {
            g_flagCounts[i] = 0;
            g_flagMissing[i] = MAP_FLAG_FRAME_COUNT;
            for (int j = 0; j < MAP_FLAG_FRAME_COUNT; ++j)
            {
                sprintf(buffer, "flags\\gerb%d-%d.tga", i, j);
                int texture = MapLoadImage(buffer, ReturnedString);
                g_flagTextures[i][j] = texture;
                if (texture < 0)
                {
                    g_flagMissing[i] = j;
                    break;
                }
            }
        }
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logLoadFlags);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logLoadFlags);
        throw;
    }
}

void CMainMap::UpdateIslandsLayer()
{
    try
    {
        int halfWidth = m_patternWidth / 2;
        int island;
        int halfRowSpan = m_patternHeight / 2;
        int col, rowLoop, cellRow, mapCol, pattern;
        for (island = 0; island < m_islandCount; ++island)
        {
            if (m_islands[island].mapCell < 0)
                continue;
            cellRow = m_islands[island].mapCell / MAP_PATTERN_WIDTH;
            mapCol = m_islands[island].mapCell - cellRow * MAP_PATTERN_WIDTH;
            for (rowLoop = cellRow - halfRowSpan; rowLoop <= cellRow + halfRowSpan; ++rowLoop)
            {
                for (col = mapCol - halfWidth; col <= mapCol + halfWidth; ++col)
                {
                    if (col < 0 || col >= MAP_PATTERN_WIDTH || rowLoop < 0 || rowLoop >= MAP_PATTERN_HEIGHT)
                        continue;
                    pattern = (m_islands[island].nation < 0)
                                  ? 0
                                  : m_patternIsland[rowLoop - cellRow + halfRowSpan][col - mapCol + halfWidth];
                    if (pattern != 0)
                        m_patterns[4][col][rowLoop] = pattern;
                }
            }
        }
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logUpdateIslandsLayer);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logUpdateIslandsLayer);
        throw;
    }
}

void CMainMap::LoadPatterns()
{
    char key[256];
    char groupText[256];
    char rowBuffer[512];
    char token[256];
    char *cursor;
    try
    {
        LOCALIZED_PATH *path = new LOCALIZED_PATH("RESOURCE\\INI\\mapparam.ini", g_emptyDirs[1], g_gameInfo->language);
        int mapIndex;
        int rowIdx;
        int colNum;
        m_patternCount2 = 0;
        memset(m_patterns, 0, sizeof(m_patterns));
        memset(m_patternInfo, 0, sizeof(m_patternInfo));
        memset(m_patternIsland, 0, sizeof(m_patternIsland));
        for (mapIndex = 0; mapIndex < (int)(MAP_PATTERN_INFO_COUNT); ++mapIndex)
        {
            sprintf(key, "pattern%d", mapIndex);
            path->GetKey("MapPatterns", key, rowBuffer);
            if (strlen(rowBuffer))
            {
                sscanf(rowBuffer, "%d,%d,%d,%d,%d,%d", &m_patternInfo[mapIndex].merchantCount,
                       &m_patternInfo[mapIndex].merchantMaxClass, &m_patternInfo[mapIndex].merchantMinClass,
                       &m_patternInfo[mapIndex].enemyCount, &m_patternInfo[mapIndex].enemyMaxClass,
                       &m_patternInfo[mapIndex].enemyMinClass);
                if (mapIndex > MAP_PATTERN_FIXED_MAX)
                    ++m_patternCount2;
            }
        }
        for (mapIndex = 0; mapIndex < 4; ++mapIndex)
        {
            sprintf(groupText, "Pattern%s", g_worldData.m_nations[mapIndex].m_name);
            for (rowIdx = 0; rowIdx < MAP_PATTERN_HEIGHT; ++rowIdx)
            {
                sprintf(key, "map%d", rowIdx);
                path->GetKey(groupText, key, rowBuffer);
                cursor = rowBuffer;
                for (colNum = 0; colNum < MAP_PATTERN_WIDTH; ++colNum)
                {
                    cursor = MapSplitToken(cursor, token, ",");
                    if (strlen(token))
                        sscanf(token, "%d", &m_patterns[mapIndex][colNum][rowIdx]);
                }
            }
        }
        sscanf(path->GetKey("PatternIsland", "dxdy"), "%d,%d", &m_patternWidth, &m_patternHeight);
        for (mapIndex = 0; mapIndex < m_patternHeight; ++mapIndex)
        {
            sprintf(key, "map%d", mapIndex);
            path->GetKey("PatternIsland", key, rowBuffer);
            cursor = rowBuffer;
            for (rowIdx = 0; rowIdx < m_patternWidth; ++rowIdx)
            {
                cursor = MapSplitToken(cursor, token, ",");
                if (strlen(token))
                    sscanf(token, "%d", &m_patternIsland[mapIndex][rowIdx]);
            }
        }
        delete path;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logLoadPatterns);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logLoadPatterns);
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
        LOCALIZED_PATH *ini = new LOCALIZED_PATH("RESOURCE\\INI\\mapparam.ini", g_emptyDirs[2], g_gameInfo->language);
        sscanf(ini->GetKey("Common", "first_start"), "%d", &m_firstStart);
        sscanf(ini->GetKey("Messages", "nummessages"), "%d", &m_messageCount);
        char *cursor;
        for (int i = 0; i < m_messageCount; ++i)
        {
            sprintf(key, "message%d", i);
            ini->GetKey("Messages", key, buffer);
            sscanf(buffer, "%d", &m_messages[i].number);
            cursor = MapFindToken(buffer, ",");
            if (cursor)
                strncpy(m_messages[i].text, cursor, sizeof(m_messages[i].text));
            ini->GetText(m_messages[i].text);
        }
        delete ini;
        strcpy(key, "#months#");
        g_path->ResolveTemplate(key);
        cursor = key;
        month = 1;
        memset(g_monthTable, 0, sizeof(g_monthTable));
        while (cursor && strlen(cursor))
        {
            cursor = MapSplitToken(cursor, g_monthTable[month], ",");
            ++month;
        }
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logLoadMessages);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logLoadMessages);
        throw;
    }
}

void CMainMap::LoadSprites()
{
    LOCALIZED_PATH *path = 0;
    try
    {
        path = new LOCALIZED_PATH("RESOURCE\\INI\\mapparam.ini", g_emptyDirs[3], g_gameInfo->language);
        sscanf(path->GetKey("Common", "pnt"), "%f,%f", &m_shipX, &m_shipY);
        sscanf(path->GetKey("Common", "map_shift"), "%f,%f", &m_mapShiftX, &m_mapShiftY);
        sscanf(path->GetKey("Common", "crew_angry_event_message"), "%d", &m_crewAngryFlag);
        delete path;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logLoadSprites);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logLoadSprites);
        throw;
    }
}

void CMainMap::LoadIslands()
{
    char buffer[256];
    try
    {
        const char *namePtr;
        const char *flagsStr;
        int position;
        LOCALIZED_PATH *mapPath =
            new LOCALIZED_PATH("RESOURCE\\INI\\mapparam.ini", g_emptyDirs[4], g_gameInfo->language);
        MAP_PLAYER_ISLAND_ENTRY *worldTable;
        if (!m_idf.Open("RESOURCE\\WORLDS\\islands_x.idf"))
        {
            delete mapPath;
            return;
        }
        m_visibleIslandCount = 0;
        memset(m_islands, 0, sizeof(m_islands));
        flagsStr = mapPath->GetKey("Islands", "islands");
        position = 0;
        while (position < MAP_ISLAND_CAPACITY)
        {
            namePtr = m_idf.FindField(position, "name");
            if (!namePtr)
                break;
            strcpy(m_islands[position].name, namePtr);
            m_islands[position].active = 0;
            if (flagsStr)
            {
                sscanf(flagsStr, "%d", &m_islands[position].active);
                flagsStr = MapFindToken(flagsStr, ",");
            }
            const char *mapCellField = m_idf.FindField(position, "map_cell");
            if (mapCellField)
            {
                sscanf(
                    mapCellField,
                    "%d,%d,%d",
                    &m_islands[position].mapCell,
                    &m_islands[position].flagX,
                    &m_islands[position].flagY);
            }
            const char *classField = m_idf.FindField(position, "class");
            if (classField)
            {
                strcpy(m_islands[position].className, classField);
            }
            else
            {
                m_islands[position].className[0] = 0;
            }
            const char *townField = m_idf.FindField(position, "town");
            if (townField)
            {
                strcpy(m_islands[position].town, townField);
            }
            else
            {
                m_islands[position].town[0] = 0;
            }
            m_islands[position].nation = -1;
            worldTable = (MAP_PLAYER_ISLAND_ENTRY *)g_player->m_pointers.m_pWorldTable;
            if (worldTable)
            {
                for (int j = 0; j < worldTable[0].count; ++j)
                {
                    if (!_strcmpi(namePtr, worldTable[j].name))
                    {
                        m_islands[position].nation = worldTable[j].nation;
                        if (m_islands[position].nation == NATION_AMERICA)
                            m_islands[position].nation = NATION_PIRATE;
                        break;
                    }
                }
            }
            if (m_islands[position].nation < 0)
            {
                const char *nationField = m_idf.FindField(position, "nation");
                if (nationField)
                {
                    sscanf(nationField, "%d", &m_islands[position].nation);
                }
            }
            if (m_islands[position].active != 0 && m_visibleIslandCount < MAP_ISLAND_CAPACITY)
            {
                m_visibleIslands[m_visibleIslandCount] = position;
                ++m_visibleIslandCount;
            }
            sprintf(buffer, "RESOURCE\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.txt", g_gameInfo->language, namePtr);
            MapReadFile(buffer, m_islands[position].text, sizeof(m_islands[position].text));
            sprintf(buffer, "RESOURCE\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.nme", g_gameInfo->language, namePtr);
            MapReadFile(buffer, m_islands[position].displayName, sizeof(m_islands[position].displayName));
            if (m_islands[position].mapCell < 0)
                break;
            ++position;
        }
        m_islandCount = position;
        m_scroll->SetScrollRange(0, 0, m_visibleIslandCount);
        m_idf.Close();
        delete mapPath;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logLoadIslands);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logLoadIslands);
        throw;
    }
}

void CMainMap::LoadAnchors()
{
    char key[256];
    char buffer[256];
    const char *found;
    int anchorReadIndex;
    try
    {
        LOCALIZED_PATH *path = new LOCALIZED_PATH("RESOURCE\\INI\\mapparam.ini", g_emptyDirs[5], g_gameInfo->language);
        m_anchorCount = 0;
        sscanf(path->GetKey("Anchors", "numanchors"), "%d", &m_anchorCount);
        if (m_anchorCount > MAP_ANCHOR_CAPACITY)
        {
            m_anchorCount = MAP_ANCHOR_CAPACITY;
        }
        if (m_anchorCount < 0)
        {
            m_anchorCount = 0;
        }
        for (anchorReadIndex = 0; anchorReadIndex < m_anchorCount; ++anchorReadIndex)
        {
            sprintf(key, "anchor%d", anchorReadIndex);
            path->GetKey("Anchors", key, buffer);
            sscanf(buffer, "%d", &m_anchors[anchorReadIndex].island);
            found = MapFindToken(buffer, "\"");
            MapSplitToken(found, m_anchors[anchorReadIndex].pos, "\"");
        }
        delete path;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_logLoadAnchors);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_logLoadAnchors);
        throw;
    }
}
