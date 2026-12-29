#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"
#include "log.h"

// ---------------------------------------------------------------------------
// 0x1000AEB0: LCORE::WriteChunk - write a named file chunk to a save file.
// ---------------------------------------------------------------------------

int LCORE::WriteChunk(HANDLE hSaveFile, const char *fileName)
{
    if (!fileName)
        return 0;
    dword nameLen = (dword)strlen(fileName) + 1;
    HANDLE h = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    dword fileSize = GetFileSize(h, 0);
    if (fileSize == INVALID_FILE_SIZE)
        return 0;
    void *buf = malloc(fileSize);
    if (!buf)
    {
        CloseHandle(h);
        return 0;
    }
    dword read;
    ReadFile(h, buf, fileSize, &read, 0);
    CloseHandle(h);
    WriteFile(hSaveFile, &nameLen, 4, &read, 0);
    WriteFile(hSaveFile, fileName, nameLen, &read, 0);
    WriteFile(hSaveFile, &fileSize, 4, &read, 0);
    WriteFile(hSaveFile, buf, fileSize, &read, 0);
    free(buf);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1000AFD0: CORE_ReadChunk - extract a named file chunk from a save file.
// ---------------------------------------------------------------------------

int LCORE::ReadChunk(HANDLE hFile)
{
    int nameLen;
    dword read;
    char fileName[260];
    dword fileSize;
    void *buf;
    HANDLE h;
    if (!ReadFile(hFile, &nameLen, 4, &read, 0))
        goto fail;
    if (!read)
        goto fail;
    if (nameLen < 0 || nameLen >= 0x104)
        goto fail;
    if (!ReadFile(hFile, fileName, nameLen, &read, 0))
        goto fail;
    if (!ReadFile(hFile, &fileSize, 4, &read, 0))
        goto fail;
    if (fileSize == -1)
        goto fail;
    buf = malloc(fileSize);
    if (!buf)
        goto fail;
    if (!ReadFile(hFile, buf, fileSize, &read, 0))
        goto fail;
    h = CreateFileA(fileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
    if (h == INVALID_HANDLE_VALUE)
        goto fail;
    WriteFile(h, buf, fileSize, &read, 0);
    CloseHandle(h);
    free(buf);
    return 1;
fail:
    return 0;
}

// ---------------------------------------------------------------------------
// 0x1000C000: CORE_CompressFile - run-length compress a file.
// ---------------------------------------------------------------------------

int LCORE::CORE_CompressFile(const char *lpFileName, const char *outName)
{
    HANDLE h = CreateFileA(lpFileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    dword size = GetFileSize(h, 0);
    if (size == INVALID_FILE_SIZE)
    {
        CloseHandle(h);
        return 0;
    }
    char *buf = (char *)malloc(size);
    if (!buf)
    {
        CloseHandle(h);
        return 0;
    }
    dword got;
    byte litCount;
    byte run;
    ReadFile(h, buf, size, &got, 0);
    if (got != size)
    {
        CloseHandle(h);
        free(buf);
        return 0;
    }
    CloseHandle(h);
    h = CreateFileA(outName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
    if (h == INVALID_HANDLE_VALUE)
    {
        free(buf);
        return 0;
    }
    WriteFile(h, &size, 4, &got, 0);
    int pos = 0;
    while (pos < (int)size)
    {
        litCount = 0;
        int k = 0;
        char *p = buf + pos;
        while (k < 126 && p[k] != p[k + 1])
        {
            ++k;
            ++litCount;
        }
        run = 1;
        int j = 0;
        while (j < 126 && *p == p[j + 1])
        {
            ++j;
            ++run;
        }
        if (litCount > 1)
        {
            litCount &= 0x7F;
            WriteFile(h, &litCount, 1, &got, 0);
            WriteFile(h, p, litCount, &got, 0);
            pos += litCount;
        }
        else
        {
            run |= 0x80;
            WriteFile(h, &run, 1, &got, 0);
            WriteFile(h, p, 1, &got, 0);
            run &= 0x7F;
            pos += run;
        }
    }
    free(buf);
    CloseHandle(h);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1000C210: CORE_DecompressFile - expand a compressed file.
// ---------------------------------------------------------------------------

int LCORE::CORE_DecompressFile(const char *lpFileName, const char *outName)
{
    HANDLE src = CreateFileA(lpFileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (src == INVALID_HANDLE_VALUE)
        return 0;
    dword size = GetFileSize(src, 0);
    if (size == INVALID_FILE_SIZE)
    {
        CloseHandle(src);
        return 0;
    }
    byte *buf = (byte *)malloc(size);
    if (!buf)
    {
        CloseHandle(src);
        return 0;
    }
    dword got;
    ReadFile(src, buf, size, &got, 0);
    if (got != size)
        goto read_fail;
    {
        CloseHandle(src);
        dword outSize;
        memcpy(&outSize, buf, sizeof(outSize));
        byte *out = (byte *)malloc(outSize + 16);
        if (!out)
        {
            free(buf);
            return 0;
        }
        int pos = 4;
        int outPos = 0;
        // Keep the shared run-length temporary memory-resident as in the
        // reference; a plain byte local is treated as a spilled register by
        // the scheduler and emits the surrounding moves in a different order.
        byte lenValue;
        byte &len = lenValue;
        while (pos < (int)size)
        {
            byte tag = buf[pos++];
            if (tag & 0x80)
            {
                len = tag & 0x7F;
                memset(out + outPos, buf[pos], len);
                outPos += len;
                ++pos;
            }
            else
            {
                len = tag & 0x7F;
                memcpy(out + outPos, buf + pos, len);
                outPos += len;
                pos += len;
            }
        }
        HANDLE dst = CreateFileA(outName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
        if (dst == INVALID_HANDLE_VALUE)
        {
            free(buf);
            free(out);
            return 0;
        }
        WriteFile(dst, out, outSize, &got, 0);
        CloseHandle(dst);
        free(buf);
        free(out);
        return 1;
    }
read_fail:
    CloseHandle(src);
    free(buf);
    return 0;
}

// ---------------------------------------------------------------------------
// 0x1000BE30: SaveDialogFiles.
// ---------------------------------------------------------------------------

int LCORE::SaveDialogFiles(HANDLE hFile)
{
    dword count = 0;
    WIN32_FIND_DATAA findData;
    wsprintfA(ExistingFileName, g_dialogFilePatternUpperAlt1);
    HANDLE findHandle = FindFirstFileA(ExistingFileName, &findData);
    dword written;
    if (findHandle == INVALID_HANDLE_VALUE)
    {
        WriteFile(hFile, &count, 4, &written, 0);
        return 0;
    }
    ++count;
    while (FindNextFileA(findHandle, &findData))
        ++count;
    WriteFile(hFile, &count, 4, &written, 0);
    wsprintfA(ExistingFileName, g_dialogFilePatternUpperAlt2);
    HANDLE dialogFindHandle = FindFirstFileA(ExistingFileName, &findData);
    if (dialogFindHandle == INVALID_HANDLE_VALUE)
        return 0;
    wsprintfA(ExistingFileName, g_dialogFileUpperPathFormatAlt1, findData.cFileName);
    WriteChunk(hFile, ExistingFileName);
    while (FindNextFileA(dialogFindHandle, &findData))
    {
        wsprintfA(ExistingFileName, g_dialogFileUpperPathFormatAlt2, findData.cFileName);
        WriteChunk(hFile, ExistingFileName);
    }
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1000BF90: FindPlayerByLocation.
// ---------------------------------------------------------------------------

PLAYER *LCORE::FindPlayerByLocation(PLAYER_LOCATION *loc)
{
    for (int playerIndex = 0; playerIndex < m_playerCount; ++playerIndex)
    {
        PLAYER *player = m_players[playerIndex];
        if (player->m_profile.m_isPlayer != 1)
        {
            int locationType = player->m_profile.m_location.m_type;
            if (locationType)
            {
                if (loc->m_type == locationType && !_strcmpi(loc->m_name, player->m_profile.m_location.m_name))
                    return m_players[playerIndex];
            }
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0x10009FF0: RestoreGameState.
// ---------------------------------------------------------------------------

void LCORE::RestoreGameState()
{
    IDF idf;
    WIN32_FIND_DATAA findData;
    int i;
    m_sequenceTimer = 0;
    m_returnToMenu = 0;
    DeleteFileA(g_defaultQuestFilePathDelete);
    memset(g_marqueStates, 0, sizeof(g_marqueStates));
    g_marqueStates[0] = 0;
    g_marqueStates[2] = 0;
    g_marqueStates[1] = 2;
    g_marqueStates[3] = 2;
    g_marqueStates[4] = 1;
    wsprintfA(ExistingFileName, g_dialogIniPattern);
    HANDLE findHandle = FindFirstFileA(ExistingFileName, &findData);
    if (findHandle != INVALID_HANDLE_VALUE)
    {
        wsprintfA(ExistingFileName, g_dialogIniPathFormat, findData.cFileName);
        wsprintfA(NewFileName, g_dialogCopyPathFormat, findData.cFileName);
        CopyFileA(ExistingFileName, NewFileName, 0);
        while (FindNextFileA(findHandle, &findData))
        {
            wsprintfA(ExistingFileName, g_dialogIniPathFormatAlt, findData.cFileName);
            wsprintfA(NewFileName, g_dialogCopyPathFormatAlt, findData.cFileName);
            CopyFileA(ExistingFileName, NewFileName, 0);
        }
        FindClose(findHandle);
    }
    ClearGameData();
    m_prevLocation.m_type = 0;
    if (m_interfaceData)
    {
        free(m_interfaceData);
        m_interfaceData = 0;
    }
    for (i = 0; i < m_scriptCount; ++i)
    {
        CORE_SCRIPT *script = m_scripts[i];
        if (script)
        {
            script->FreeBuffer();
            delete script;
        }
    }
    m_scriptCount = 0;
    LoadCharacterFiles();
    idf.Open(g_storyLinesIdfPath);
    for (i = 0; i < (int)idf.m_recordCount; ++i)
    {
        const char *name = idf.FindField(i, g_idfNameFieldStoryLines);
        if (*name)
        {
            strcpy(NewFileName, name);
            strcat(NewFileName, ".ql");
            LoadQuest(NewFileName, 1);
        }
    }
    idf.Close();
    if (m_selectedPlayer >= 0)
        m_location = m_players[m_selectedPlayer]->m_profile.m_location;
    switch (m_location.m_type)
    {
        case 1:
            m_questCheckPending = 1;
            m_state = 0;
            if (g_menuSeaSector)
            {
                strcpy(m_menuName, g_menuSeaSector);
                strcpy(m_subName, g_defaultSubName);
                if (!_strcmpi(m_menuName, g_menuCinema))
                {
                    m_forceInterfaceReload = 1;
                    m_cinemaMenu = 1;
                    m_cinemaMenuReady = 0;
                }
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            m_questCheckPending = 1;
            m_state = 0;
            if (g_menuLandSector)
            {
                strcpy(m_menuName, g_menuLandSector);
                strcpy(m_subName, g_defaultSubName);
                if (!_strcmpi(m_menuName, g_menuCinema))
                {
                    m_forceInterfaceReload = 1;
                    m_cinemaMenu = 1;
                    m_cinemaMenuReady = 0;
                }
            }
            break;
        case 8:
            m_questCheckPending = 1;
            m_state = 0;
            if (g_menuBoarding)
            {
                strcpy(m_menuName, g_menuBoarding);
                strcpy(m_subName, g_defaultSubName);
                if (!_strcmpi(m_menuName, g_menuCinema))
                {
                    m_forceInterfaceReload = 1;
                    m_cinemaMenu = 1;
                    m_cinemaMenuReady = 0;
                }
            }
            break;
        default:
            break;
    }
}

// ---------------------------------------------------------------------------
// 0x1000A430: SaveGame.
// ---------------------------------------------------------------------------

static void ClearStringTail(char *str, int capacity)
{
    if (str)
    {
        int len = (int)strlen(str);
        memset(str + len, 0, capacity - len);
    }
}

int LCORE::SaveGame(const char *file)
{
    char fileName[24];
    byte marker;
    byte worldData[0x61];
    int block[54];
    WIN32_FIND_DATAA findData;
    HANDLE h;
    HANDLE findHandle;
    HANDLE questFile;
    dword written;
    dword size;
    dword questSize;
    PLAYER *p;
    PLAYER *player;
    PLAYER_SAVE *buf;
    CORE_UI_NODE *node;
    CORE_UI_NODE *lookupNode;
    CORE_WORLD_STATE *worldState;
    CORE_UI_NODE *coordinatorNode;
    VAPI *iface;
    void *questBuffer;
    int k;
    int questCount;
    int valid;
    int windowHandle;
    int coordinatorHandle;
    int zombieEnd;

    if (m_selectedPlayer >= 0)
    {
        ENGINE_CONFIG *env = (ENGINE_CONFIG *)m_api->GetGameConfig();
        if (env && m_players[m_selectedPlayer])
            m_players[m_selectedPlayer]->m_block.m_flags = env->languageMask;
    }
    memcpy(fileName, g_tempSaveFilePathSave, sizeof(g_tempSaveFilePathSave));
    h = CreateFileA(fileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    ClearStringTail(m_prevLocation.m_name, 0x40);
    WriteFile(h, &m_prevLocation, 0x48, &written, 0);
    WriteFile(h, &m_playerCount, 4, &written, 0);
    for (int i = 0; i < m_playerCount; ++i)
    {
        p = m_players[i];
        WriteFile(h, &p, 4, &written, 0);
        char *name = m_players[i]->m_profile.m_name;
        ClearStringTail(name, 0x20);
        WriteFile(h, name, 0x20, &written, 0);
    }
    for (int playerIndex = 0; playerIndex < m_playerCount; ++playerIndex)
    {
        buf = m_players[playerIndex]->SaveToBuffer(&size);
        WriteFile(h, &size, 4, &written, 0);
        WriteFile(h, buf, size, &written, 0);
        if (buf)
            free(buf);
    }
    wsprintfA(ExistingFileName, g_questFilePatternSaveList);
    ClearStringTail(ExistingFileName, 0x100);
    findHandle = FindFirstFileA(ExistingFileName, &findData);
    if (findHandle == INVALID_HANDLE_VALUE)
    {
        questCount = 0;
        WriteFile(h, &questCount, 4, &written, 0);
    }
    else
    {
        questCount = 1;
        while (FindNextFileA(findHandle, &findData))
            ++questCount;
        FindClose(findHandle);
        WriteFile(h, &questCount, 4, &written, 0);
    }
    wsprintfA(ExistingFileName, g_questFilePatternSave);
    for (int questIndex = 0; questIndex < questCount; ++questIndex)
    {
        if (questIndex == 0)
            findHandle = FindFirstFileA(ExistingFileName, &findData);
        else
            FindNextFileA(findHandle, &findData);
        wsprintfA(ExistingFileName, g_questFileSavePathFormat, findData.cFileName);
        questFile = CreateFileA(ExistingFileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
        if (questFile != INVALID_HANDLE_VALUE)
        {
            questSize = GetFileSize(questFile, 0);
            if (questSize == INVALID_FILE_SIZE)
                questSize = 0;
        }
        else
        {
            questSize = 0;
        }
        WriteFile(h, findData.cFileName, 0x104, &written, 0);
        WriteFile(h, &questSize, 4, &written, 0);
        if ((int)questSize > 0)
        {
            questBuffer = malloc(questSize);
            if (!questBuffer)
            {
                CloseHandle(h);
                return 0;
            }
            ReadFile(questFile, questBuffer, questSize, &written, 0);
            WriteFile(h, questBuffer, questSize, &written, 0);
            free(questBuffer);
        }
        CloseHandle(questFile);
    }
    WriteFile(h, &m_scriptCount, 4, &written, 0);
    for (int scriptIndex = 0; scriptIndex < m_scriptCount; ++scriptIndex)
    {
        char *scriptName = m_scripts[scriptIndex]->m_fileName;
        ClearStringTail(scriptName, 0x104);
        WriteFile(h, scriptName, 0x104, &written, 0);
        WriteFile(h, &m_scripts[scriptIndex]->m_currentRecord, 4, &written, 0);
    }
    WriteFile(h, g_marqueStates, 0x14, &written, 0);
    WriteFile(h, &g_worldTable, 0xC504, &written, 0);
    SaveDialogFiles(h);
    iface = m_slots[0].iface;
    marker = (byte)m_slots[0].name[0];
    WriteFile(h, &marker, 1, &written, 0);
    if (marker != 'l')
    {
        int count = 0;
        if (marker != 's')
        {
            WriteFile(h, &count, 4, &written, 0);
        }
        else if (!iface || iface->FindEntityByName(g_shipWindowCheckName, 0) < 0)
        {
            WriteFile(h, &count, 4, &written, 0);
        }
        else
        {
            do
                ++count;
            while (iface->SelectNextEntity() > 0);
            g_coreTable.count = count;
            WriteFile(h, &count, 4, &written, 0);
            for (int j = 0; j < count; ++j)
            {
                if (j == 0)
                    windowHandle = iface->FindEntityByName(g_shipWindowDataName, 0);
                else
                    windowHandle = iface->SelectNextEntity();
                valid = 0;
                memset(block, 0, sizeof(block));
                node = (CORE_UI_NODE *)iface->GetEntity(windowHandle);
                if (node)
                {
                    valid = 1;
                    memcpy(block, node->data, sizeof(block));
                }
                WriteFile(h, &valid, 4, &written, 0);
                WriteFile(h, block, 0xD8, &written, 0);
                if (!m_slots[0].iface)
                {
                    player = 0;
                }
                else
                {
                    lookupNode = (CORE_UI_NODE *)m_slots[0].iface->GetEntity(windowHandle);
                    if (!lookupNode)
                        player = 0;
                    else
                        player = lookupNode->m_owner;
                }
                int found = 0;
                for (k = 0; k < m_playerCount; ++k)
                {
                    if (m_players[k] == player)
                    {
                        found = 1;
                        break;
                    }
                }
                if (!found)
                {
                    buf = player->SaveToBuffer(&size);
                    WriteFile(h, &size, 4, &written, 0);
                    WriteFile(h, buf, size, &written, 0);
                    if (buf)
                        free(buf);
                }
                else
                {
                    size = 0;
                    WriteFile(h, &size, 4, &written, 0);
                    WriteFile(h, player->m_profile.m_name, 0x20, &written, 0);
                }
            }
            memset(worldData, 0, sizeof(worldData));
            worldState = (CORE_WORLD_STATE *)iface->GetCamera(0);
            if (worldState)
                memcpy(worldData, worldState, sizeof(worldData));
            WriteFile(h, worldData, 0x61, &written, 0);
            coordinatorHandle = iface->FindEntityByName(g_coordinatorWindowNameSave, 0);
            if (coordinatorHandle)
            {
                coordinatorNode = (CORE_UI_NODE *)iface->GetEntity(coordinatorHandle);
                if (coordinatorNode)
                {
                    WriteFile(h, ((COORDINATOR *)coordinatorNode)->GetData(), 0x280, &written, 0);
                }
            }
        }
    }
    else
    {
        int count = 0;
        int found = iface && iface->FindEntityByName(g_manWindowName, 0) >= 0;
        if (!found)
        {
            WriteFile(h, &count, 4, &written, 0);
        }
        else
        {
            count = 1;
            if (iface->FindEntityByName(g_zombieWindowName, 0) > 0)
            {
                do
                    ++count;
                while (iface->SelectNextEntity() > 0);
            }
            zombieEnd = count;
            k = iface->FindEntityByName(g_drunkardWindowName, 0);
            while (k > 0)
            {
                ++count;
                k = iface->SelectNextEntity();
            }
            g_coreTable.count = count;
            WriteFile(h, &count, 4, &written, 0);
            for (int j = 0; j < count; ++j)
            {
                valid = 0;
                if (j == 0)
                    windowHandle = iface->FindEntityByName(g_manWindowDataName, 0);
                else if (j == 1)
                    windowHandle = iface->FindEntityByName(g_zombieWindowDataName, 0);
                else if (j > 1 && j < zombieEnd)
                    windowHandle = iface->SelectNextEntity();
                if (j == zombieEnd)
                    windowHandle = iface->FindEntityByName(g_drunkardWindowDataName, 0);
                else if (j > zombieEnd)
                    windowHandle = iface->SelectNextEntity();
                node = (CORE_UI_NODE *)iface->GetEntity(windowHandle);
                if (!m_slots[0].iface)
                {
                    player = 0;
                }
                else
                {
                    lookupNode = (CORE_UI_NODE *)m_slots[0].iface->GetEntity(windowHandle);
                    if (!lookupNode)
                        player = 0;
                    else
                        player = lookupNode->m_owner;
                }
                if (node && player)
                {
                    valid = 1;
                    WriteFile(h, &valid, 4, &written, 0);
                    WriteFile(h, player->m_profile.m_name, 0x20, &written, 0);
                    WriteFile(h, node->data, 0x10, &written, 0);
                }
                else
                {
                    WriteFile(h, &valid, 4, &written, 0);
                }
            }
            memset(worldData, 0, sizeof(worldData));
            worldState = (CORE_WORLD_STATE *)iface->GetCamera(0);
            if (worldState)
                memcpy(worldData, worldState, sizeof(worldData));
            WriteFile(h, worldData, 0x61, &written, 0);
        }
    }
    WriteChunk(h, g_mapParamIniPath);
    WriteChunk(h, g_mapImageDataPath);
    CloseHandle(h);
    CORE_CompressFile(fileName, file);
    DeleteFileA(fileName);
    wsprintfA(NewFileName, g_eventText[1]);
    if (m_slots[0].iface)
    {
        VAPI_SEND_MESSAGE_OF(m_slots[0].iface)(m_slots[0].iface, 14,
                                               m_slots[0].iface->FindEntityByName(g_saveGameMessageTerminal, 0), 0,
                                               g_saveGameMessageArgType, (dword)strlen(NewFileName) + 1, NewFileName);
    }
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1000B0F0: LoadGame.
// ---------------------------------------------------------------------------

static int FindPlayerIndexByName(PLAYER **players, int count, const char *name)
{
    for (int i = 0; i < count; ++i)
    {
        if (!strcmp(players[i]->m_profile.m_name, name))
            return i;
    }
    return -1;
}

static int FindScriptByName(CORE_SCRIPT **scripts, int count, const char *fileName)
{
    for (int i = 0; i < count; ++i)
    {
        if (!_strcmpi(scripts[i]->m_fileName, fileName))
            return i;
    }
    return -1;
}

int LCORE::LoadGame(const char *file)
{
    char fileName[24];
    char questName[276];
    char scriptName[304];
    char nameBuffer[32];
    dword read;
    int i;
    int count;
    dword size;
    HANDLE hFile;
    PLAYER_HEADER *playerHeaders;
    PLAYER_SAVE *saveBuffer;
    int headerIndex;
    int playerIndex;
    int questCount;
    dword questSize;
    int disposeIndex;
    int scriptCount;
    int recIndex;
    int chunkIndex;
    byte marker;
    int charIndex;
    ENGINE_CONFIG *env;
    int childIndex;
    PLAYER *oldChild;
    int slotIndex;
    PLAYER *oldSlot;
    void *questBuffer;
    HANDLE questFile;
    CORE_CHAR_RECORD *charRecord;
    CORE_TOWN_RECORD *townRecord;
    int townPlayerIndex;
    CORE_CHAR_RECORD *seaRecord;
    PLAYER_SAVE *seaBuffer;
    int seaPlayerIndex;

    memcpy(fileName, g_tempSaveFilePathLoad, sizeof(g_tempSaveFilePathLoad));
    m_sequenceTimer = 0;
    m_cinemaMenu = 0;
    CORE_DecompressFile(file, fileName);
    hFile = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    ClearGameData();
    ReadFile(hFile, &m_prevLocation, 0x48, &read, 0);
    ReadFile(hFile, &m_playerCount, 4, &read, 0);
    playerHeaders = (PLAYER_HEADER *)malloc(sizeof(PLAYER_HEADER) * m_playerCount);
    if (!playerHeaders)
        return 0;
    for (headerIndex = 0; headerIndex < m_playerCount; ++headerIndex)
    {
        ReadFile(hFile, &playerHeaders[headerIndex].pointer, 4, &read, 0);
        ReadFile(hFile, playerHeaders[headerIndex].name, 0x20, &read, 0);
    }
    m_players = (PLAYER **)malloc(4 * m_playerCount);
    if (!m_players)
        return 0;
    saveBuffer = 0;
    for (playerIndex = 0; playerIndex < m_playerCount; ++playerIndex)
    {
        if (!(m_players[playerIndex] = new PLAYER))
            return 0;
        ReadFile(hFile, &size, 4, &read, 0);
        if (!saveBuffer)
        {
            saveBuffer = (PLAYER_SAVE *)malloc(size);
            if (!saveBuffer)
                return 0;
        }
        ReadFile(hFile, saveBuffer, size, &read, 0);
        m_players[playerIndex]->LoadFromBuffer(saveBuffer);
        if (m_players[playerIndex]->m_profile.m_isPlayer == 1)
        {
            m_selectedPlayer = playerIndex;
            g_action.SetData(m_players[playerIndex], m_players, m_playerCount, (int)m_audio);
            env = (ENGINE_CONFIG *)m_api->GetGameConfig();
            if (env)
                env->languageMask = m_players[playerIndex]->m_block.m_flags;
        }
        m_players[playerIndex]->SetNameTables(&g_goodsNames[0][0], &g_itemNames[0][0]);
        PLAYER *p = m_players[playerIndex];
        p->m_pMarqueStates = &g_marqueStates[0];
        p->m_pWorldTable = &g_worldTable.count;
    }
    if (saveBuffer)
        free(saveBuffer);
    if (m_selectedPlayer >= 0)
    {
        for (childIndex = 1; childIndex < 8; ++childIndex)
        {
            oldChild = m_players[m_selectedPlayer]->m_children[childIndex];
            if (!oldChild)
                continue;
            for (headerIndex = 0; headerIndex < m_playerCount; ++headerIndex)
            {
                if (playerHeaders[headerIndex].pointer == oldChild)
                {
                    for (i = 0; i < m_playerCount; ++i)
                    {
                        if (!strcmp(playerHeaders[headerIndex].name, m_players[i]->m_profile.m_name))
                        {
                            m_players[m_selectedPlayer]->m_children[childIndex] = m_players[i];
                            break;
                        }
                    }
                    break;
                }
            }
        }
        for (slotIndex = 0; slotIndex < 6; ++slotIndex)
        {
            oldSlot = m_players[m_selectedPlayer]->m_slots[slotIndex];
            if (!oldSlot)
                continue;
            for (headerIndex = 0; headerIndex < m_playerCount; ++headerIndex)
            {
                if (playerHeaders[headerIndex].pointer == oldSlot)
                {
                    for (i = 0; i < m_playerCount; ++i)
                    {
                        if (!strcmp(playerHeaders[headerIndex].name, m_players[i]->m_profile.m_name))
                        {
                            m_players[m_selectedPlayer]->m_slots[slotIndex] = m_players[i];
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    free(playerHeaders);
    ReadFile(hFile, &questCount, 4, &read, 0);
    for (i = 0; i < questCount; ++i)
    {
        ReadFile(hFile, questName, 0x104, &read, 0);
        ReadFile(hFile, &questSize, 4, &read, 0);
        if ((int)questSize > 0)
        {
            questBuffer = malloc(questSize);
            if (!questBuffer)
            {
                CloseHandle(hFile);
                return 0;
            }
            ReadFile(hFile, questBuffer, questSize, &read, 0);
            wsprintfA(ExistingFileName, g_questFileLoadPathFormat, questName);
            questFile = CreateFileA(ExistingFileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
            if (questFile != INVALID_HANDLE_VALUE)
            {
                WriteFile(questFile, questBuffer, questSize, &read, 0);
                CloseHandle(questFile);
                free(questBuffer);
            }
        }
    }
    for (disposeIndex = 0; disposeIndex < m_scriptCount; ++disposeIndex)
    {
        if (m_scripts[disposeIndex])
        {
            m_scripts[disposeIndex]->FreeBuffer();
            delete m_scripts[disposeIndex];
        }
    }
    m_scriptCount = 0;
    ReadFile(hFile, &scriptCount, 4, &read, 0);
    for (i = 0; i < scriptCount; ++i)
    {
        ReadFile(hFile, scriptName, 0x104, &read, 0);
        ReadFile(hFile, &recIndex, 4, &read, 0);
        LoadQuest(scriptName, 0);
        int scriptIndex = FindScriptByName(m_scripts, m_scriptCount, scriptName);
        if (scriptIndex >= 0)
            m_scripts[scriptIndex]->LoadRecord(recIndex);
    }
    ReadFile(hFile, g_marqueStates, 0x14, &read, 0);
    ReadFile(hFile, &g_worldTable, 0xC504, &read, 0);
    {
        int chunkCount;
        dword chunkRead;
        ReadFile(hFile, &chunkCount, 4, &chunkRead, 0);
        for (chunkIndex = 0; chunkIndex < chunkCount; ++chunkIndex)
            ReadChunk(hFile);
    }
    ReadFile(hFile, &marker, 1, &read, 0);
    for (charIndex = 0; charIndex < g_coreTable.count; ++charIndex)
    {
        charRecord = &g_coreTable.chars[charIndex];
        if (charRecord->player && charRecord->active)
            delete charRecord->player;
    }
    memset(&g_coreTable, 0, 0x1FF0);
    switch (marker)
    {
        case 'l':
            m_loadedLandWorld = 1;
            ReadFile(hFile, &count, 4, &read, 0);
            if (count >= 32)
                return 0;
            g_townRecordCount = count;
            for (i = 0; i < count; ++i)
            {
                townRecord = &g_townRecords[i];
                ReadFile(hFile, &townRecord->active, 4, &read, 0);
                if (townRecord->active)
                {
                    ReadFile(hFile, nameBuffer, 0x20, &read, 0);
                    townPlayerIndex = FindPlayerIndexByName(m_players, m_playerCount, nameBuffer);
                    if (townPlayerIndex >= 0)
                    {
                        townRecord->player = m_players[townPlayerIndex];
                        townRecord->index = townPlayerIndex;
                    }
                    ReadFile(hFile, townRecord->data, 0x10, &read, 0);
                }
            }
            ReadFile(hFile, &g_townWorldBlock, 0x61, &read, 0);
            break;
        case 's':
            m_loadedSeaWorld = 1;
            ReadFile(hFile, &count, 4, &read, 0);
            if (count >= 32)
                return 0;
            g_coreTable.count = count;
            if (!g_coreTable.chars)
                return 0;
            for (i = 0; i < count; ++i)
            {
                seaRecord = &g_coreTable.chars[i];
                ReadFile(hFile, &seaRecord->unk_0C, 4, &read, 0);
                ReadFile(hFile, seaRecord->data, 0xD8, &read, 0);
                ReadFile(hFile, &size, 4, &read, 0);
                if (size)
                {
                    seaRecord->active = 1;
                    seaRecord->player = new PLAYER;
                    if (!seaRecord->player)
                        return 0;
                    seaBuffer = (PLAYER_SAVE *)malloc(size);
                    ReadFile(hFile, seaBuffer, size, &read, 0);
                    seaRecord->player->LoadFromBuffer(seaBuffer);
                    if (seaBuffer)
                        free(seaBuffer);
                }
                else
                {
                    seaRecord->active = 0;
                    ReadFile(hFile, nameBuffer, 0x20, &read, 0);
                    seaPlayerIndex = FindPlayerIndexByName(m_players, m_playerCount, nameBuffer);
                    if (seaPlayerIndex >= 0)
                        seaRecord->player = m_players[seaPlayerIndex];
                }
            }
            ReadFile(hFile, &g_coreTable.world, 0x61, &read, 0);
            g_coreTable.hasCoordData = 0;
            if (ReadFile(hFile, g_coreTable.coordData, 0x280, &read, 0) && read)
                g_coreTable.hasCoordData = 1;
            break;
        default:
            count = 0;
            ReadFile(hFile, &count, 4, &read, 0);
            break;
    }
    ReadChunk(hFile);
    ReadChunk(hFile);
    CloseHandle(hFile);
    if (m_selectedPlayer >= 0)
        m_location = m_players[m_selectedPlayer]->m_profile.m_location;
    switch (m_location.m_type)
    {
        case 1:
            m_questCheckPending = 1;
            m_state = 0;
            if (g_menuSeaSector)
            {
                strcpy(m_menuName, g_menuSeaSector);
                strcpy(m_subName, g_defaultSubName);
                if (!_strcmpi(m_menuName, g_menuCinema))
                {
                    m_cinemaMenuReady = 0;
                    m_forceInterfaceReload = 1;
                    m_cinemaMenu = 1;
                }
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            m_questCheckPending = 1;
            m_state = 0;
            if (g_menuLandSector)
            {
                strcpy(m_menuName, g_menuLandSector);
                strcpy(m_subName, g_defaultSubName);
                if (!_strcmpi(m_menuName, g_menuCinema))
                {
                    m_cinemaMenuReady = 0;
                    m_forceInterfaceReload = 1;
                    m_cinemaMenu = 1;
                }
            }
            break;
        case 8:
            m_questCheckPending = 1;
            m_state = 0;
            if (g_menuBoarding)
            {
                strcpy(m_menuName, g_menuBoarding);
                strcpy(m_subName, g_defaultSubName);
                if (!_strcmpi(m_menuName, g_menuCinema))
                {
                    m_cinemaMenuReady = 0;
                    m_forceInterfaceReload = 1;
                    m_cinemaMenu = 1;
                }
            }
            break;
        default:
            break;
    }
    DeleteFileA(fileName);
    m_returnToMenu = 0;
    m_forceInterfaceReload = 1;
    return 1;
}

// 0x1000C420: GetLocationText.
// ---------------------------------------------------------------------------

void LCORE::GetLocationText(PLAYER_LOCATION *loc, char *out)
{
    char locationBuffer[256];
    char locationText[256];
    char name[256];
    if (!loc->m_type)
    {
        strcpy(out, g_vacuumLocationName);
        return;
    }
    strcpy(name, loc->m_name);
    int len = (int)strlen(name);
    if (len > 0 && name[len - 1] == '_')
        name[len - 1] = 0;
    wsprintfA(locationText, g_locationNameFormat, name);
    ENGINE_CONFIG *env = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (env)
    {
        wsprintfA(locationBuffer, g_islandLocationTextFormat, env->language, locationText);
        HANDLE f = CreateFileA(locationBuffer, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
        if (f != INVALID_HANDLE_VALUE)
        {
            dword got;
            int size = (int)GetFileSize(f, 0);
            int textLength = size;
            if (size != -1)
            {
                if (size >= 250)
                    textLength = 250;
                ReadFile(f, locationText, textLength, &got, 0);
                locationText[textLength] = 0;
            }
            CloseHandle(f);
        }
    }
    switch (loc->m_type)
    {
        case 1:
            if (!loc->m_name[0])
            {
                strcpy(out, g_eventText[20]);
                return;
            }
            wsprintfA(out, g_seaLocationTextFormat, locationText);
            return;
        case 2:
            strcpy(locationBuffer, g_eventText[21]);
            break;
        case 3:
            strcpy(locationBuffer, g_eventText[22]);
            break;
        case 4:
            strcpy(locationBuffer, g_eventText[23]);
            break;
        case 5:
            strcpy(locationBuffer, g_eventText[24]);
            break;
        case 6:
            strcpy(locationBuffer, g_eventText[25]);
            break;
        case 8:
            strcpy(locationBuffer, g_eventText[26]);
            break;
        default:
            wsprintfA(out, g_unknownLocationText);
            return;
    }
    wsprintfA(out, g_locationSuffixFormat, locationText, locationBuffer);
}

// ---------------------------------------------------------------------------
// 0x1000C690: SetPause.
// ---------------------------------------------------------------------------

// The reference schedules the fade/paused stores between the GetSetTimeScale
// argument pushes; VC6 /Ow reproduces that ordering for this tail of the TU.
#pragma optimize("w", on)
void LCORE::SetPause(int pause)
{
    if (pause)
    {
        m_paused = 1;
        m_fadeLevel = 0.0f;
        wsprintfA(NewFileName, g_eventText[2]);
        if (m_slots[0].iface)
        {
            VAPI_SEND_MESSAGE_OF(m_slots[0].iface)(m_slots[0].iface, 14,
                                                   m_slots[0].iface->FindEntityByName(g_pauseTerminal, 0), 0,
                                                   g_pauseArgType, (dword)strlen(NewFileName) + 1, NewFileName);
        }
        m_api->GetSetTimeScale(m_fadeLevel, 0);
        if (m_selectedPlayer >= 0 && m_players[m_selectedPlayer])
            m_players[m_selectedPlayer]->m_stateFlags |= 0x80;
    }
    else
    {
        wsprintfA(NewFileName, g_eventText[3]);
        if (m_slots[0].iface)
        {
            VAPI_SEND_MESSAGE_OF(m_slots[0].iface)(m_slots[0].iface, 14,
                                                   m_slots[0].iface->FindEntityByName(g_unpauseTerminal, 0), 0,
                                                   g_unpauseArgType, (dword)strlen(NewFileName) + 1, NewFileName);
        }
        m_fadeLevel = 1.0f;
        m_paused = 0;
        m_api->GetSetTimeScale(m_fadeLevel, 0);
        if (m_selectedPlayer >= 0 && m_players[m_selectedPlayer])
            m_players[m_selectedPlayer]->m_stateFlags &= ~0x80;
    }
}

// ---------------------------------------------------------------------------
// 0x1000C810: UpdateLoadingScreen - check for a fixed drive (GOG no-CD patch).
// The reference image patches the CreateFile handle test to an unconditional
// jump, so the first fixed drive succeeds even when seadogs.dat is absent.
// ---------------------------------------------------------------------------

int LCORE::UpdateLoadingScreen()
{
    m_cdPresent = 0;
    m_api->SetFrameFlags(2);
    char driveBuf[256];
    char path[256];
    int len = (int)GetLogicalDriveStringsA(0x100, driveBuf);
    int pos = 0;
    while (pos < len)
    {
        while (driveBuf[pos] == 0)
        {
            ++pos;
            if (pos >= len)
                return 0;
        }
        if (GetDriveTypeA(&driveBuf[pos]) == 3)
        {
            strcpy(path, &driveBuf[pos]);
            strcat(path, "seadogs.dat");
            HANDLE h = CreateFileA(path, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
            // DRIVE_FIXED implies a non-empty root string; the second test
            // keeps the GOG no-CD patch's unconditional success path while
            // preserving the reference handle-test code shape.
            if (h != INVALID_HANDLE_VALUE || driveBuf[pos] != 0)
            {
                m_api->SetFrameFlags(4);
                m_cdPresent = 1;
                CloseHandle(h);
                return 1;
            }
        }
        while (driveBuf[pos] != 0)
        {
            ++pos;
            if (pos >= len)
                return 0;
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0x1000C950: SaveAuto.
// ---------------------------------------------------------------------------

void LCORE::SaveAuto()
{
    unk_994 = 0;
    ENGINE_CONFIG *env = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (!env)
        return;
    if (!(env->languageMask & 0x20) || m_mode)
        return;
    if (!strlen(m_slots[0].name))
        return;
    if (m_slots[0].iface->FindEntityByName(g_dialogTerminalAutoSaveCheckName, 0) > 0)
        return;
    m_api->DestroyCore(m_slots[1].handle);
    int h = m_api->CreateCore(0);
    m_slots[1].handle = h;
    if (h > 0)
    {
        m_slots[1].iface = (VAPI *)m_api->GetCoreInterface(h);
        strcpy(m_slots[1].name, g_autoSaveSlotName);
    }
    SaveGame(g_autoSavePath);
    int screen[2];
    m_api->GetScreenSize(screen);
    RECT fullRect;
    fullRect.left = 0;
    fullRect.right = screen[0];
    fullRect.top = 0;
    fullRect.bottom = screen[1];
    if (m_screenTexture >= 0)
    {
        m_renderer->ReleaseSprite(m_screenTexture);
        m_screenTexture = INVALID_TEXTURE;
    }
    m_screenTexture = m_renderer->CreateSprite(&fullRect);
    if (m_screenTexture >= 0)
        m_renderer->DrawSpriteBlend(0, m_screenTexture, -2, &fullRect, &fullRect, 0);
    if (m_screenTexture >= 0)
    {
        RECT rc;
        rc.left = 0;
        rc.top = 0;
        rc.right = 116;
        rc.bottom = 89;
        int tex = m_renderer->CreateSprite(&rc);
        RECT uv;
        m_renderer->GetSpriteRect(m_screenTexture, &uv);
        m_renderer->DrawSpriteBlend(0, tex, m_screenTexture, &rc, &uv, 0);
        m_renderer->SaveScreenTga(tex, g_autoSaveThumbnailPath);
        m_renderer->ReleaseSprite(tex);
    }
}
