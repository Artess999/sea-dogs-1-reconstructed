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
    if (h == (HANDLE)-1)
        return 0;
    dword fileSize = GetFileSize(h, 0);
    if (fileSize == 0xFFFFFFFF)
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

int __stdcall CORE_ReadChunk(HANDLE hFile)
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
    if (fileSize == 0xFFFFFFFF)
        goto fail;
    buf = malloc(fileSize);
    if (!buf)
        goto fail;
    if (!ReadFile(hFile, buf, fileSize, &read, 0))
        goto fail;
    h = CreateFileA(fileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
    if (h == (HANDLE)-1)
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

int __stdcall CORE_CompressFile(const char *lpFileName, const char *outName)
{
    HANDLE src = CreateFileA(lpFileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (src == (HANDLE)-1)
        return 0;
    dword size = GetFileSize(src, 0);
    if (size == 0xFFFFFFFF)
    {
        CloseHandle(src);
        return 0;
    }
    char *buf = (char *)malloc(size);
    if (!buf)
    {
        CloseHandle(src);
        return 0;
    }
    dword got = 0;
    ReadFile(src, buf, size, &got, 0);
    if (got != size)
    {
        CloseHandle(src);
        free(buf);
        return 0;
    }
    CloseHandle(src);
    HANDLE dst = CreateFileA(outName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
    if (dst == (HANDLE)-1)
    {
        free(buf);
        return 0;
    }
    WriteFile(dst, &size, 4, &got, 0);
    int pos = 0;
    while (pos < (int)size)
    {
        byte litCount = 0;
        int k = 0;
        char *p = buf + pos;
        do
        {
            if (p[k] == p[k + 1])
                break;
            ++k;
            ++litCount;
        } while (k < 126);
        byte run = 1;
        for (int j = 0; j < 126; ++j)
        {
            if (*p != p[j + 1])
                break;
            ++run;
        }
        if (litCount <= 1)
        {
            byte tag = (byte)(run | 0x80);
            WriteFile(dst, &tag, 1, &got, 0);
            WriteFile(dst, p, 1, &got, 0);
            pos += run;
        }
        else
        {
            byte tag = (byte)(litCount & 0x7F);
            WriteFile(dst, &tag, 1, &got, 0);
            WriteFile(dst, p, tag, &got, 0);
            pos += tag;
        }
    }
    free(buf);
    CloseHandle(dst);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1000C210: CORE_DecompressFile - expand a compressed file.
// ---------------------------------------------------------------------------

int __stdcall CORE_DecompressFile(const char *lpFileName, const char *outName)
{
    HANDLE src = CreateFileA(lpFileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (src == (HANDLE)-1)
        return 0;
    dword size = GetFileSize(src, 0);
    if (size == 0xFFFFFFFF)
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
    dword got = 0;
    ReadFile(src, buf, size, &got, 0);
    if (got != size)
    {
        CloseHandle(src);
        free(buf);
        return 0;
    }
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
    while (pos < (int)size)
    {
        signed char tag = (signed char)buf[pos];
        int next = pos + 1;
        if (tag >= 0)
        {
            int len = tag & 0x7F;
            memcpy(out + outPos, buf + next, len);
            outPos += len;
            pos = next + len;
        }
        else
        {
            int len = tag & 0x7F;
            byte val = buf[next];
            memset(out + outPos, val, len);
            outPos += len;
            pos = next + 1;
        }
    }
    HANDLE dst = CreateFileA(outName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
    if (dst == (HANDLE)-1)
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
    if (findHandle == (HANDLE)-1)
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
    if (dialogFindHandle == (HANDLE)-1)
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

CORE_PLAYER *LCORE::FindPlayerByLocation(CORE_LOCATION *loc)
{
    for (int playerIndex = 0; playerIndex < m_playerCount; ++playerIndex)
    {
        CORE_PLAYER *player = m_players[playerIndex];
        if (player->m_profile.isPlayer != 1)
        {
            int locationType = player->m_profile.location.type;
            if (locationType)
            {
                if (loc->type == locationType && !_strcmpi(loc->name, player->m_profile.location.name))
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
    CORE_IDF idf;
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
    if (findHandle != (HANDLE)-1)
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
    m_prevLocation.type = 0;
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
        const char *name = idf.GetField(i, g_idfNameFieldStoryLines);
        if (*name)
        {
            strcpy(NewFileName, name);
            strcat(NewFileName, ".ql");
            LoadQuest(NewFileName, 1);
        }
    }
    idf.Close();
    if (m_selectedPlayer >= 0)
        m_location = m_players[m_selectedPlayer]->m_profile.location;
    switch (m_location.type)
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
                    unk_988 = 0;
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
                    unk_988 = 0;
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
                    unk_988 = 0;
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

int LCORE::SaveGame(const char *file)
{
    if (m_selectedPlayer >= 0)
    {
        CORE_ENV *env = (CORE_ENV *)m_api->GetGameConfig();
        if (env && m_players[m_selectedPlayer])
            m_players[m_selectedPlayer]->m_block.flags = env->flags;
    }
    char fileName[24];
    memcpy(fileName, g_tempSaveFilePathSave, sizeof(g_tempSaveFilePathSave));
    HANDLE h = CreateFileA(fileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
    if (h == (HANDLE)-1)
        return 0;
    dword written = 0;
    int prevLen = (int)strlen(m_prevLocation.name) + 1;
    memset(m_prevLocation.name + prevLen - 1, 0, 64 - (prevLen - 1));
    WriteFile(h, &m_prevLocation, 0x48, &written, 0);
    WriteFile(h, &m_playerCount, 4, &written, 0);
    for (int i = 0; i < m_playerCount; ++i)
    {
        CORE_PLAYER *p = m_players[i];
        WriteFile(h, &p, 4, &written, 0);
        int len = (int)strlen(p->m_profile.name) + 1;
        memset(&p->m_profile.name[len - 1], 0, 32 - (len - 1));
        WriteFile(h, p->m_profile.name, 0x20, &written, 0);
    }
    for (int playerIndex = 0; playerIndex < m_playerCount; ++playerIndex)
    {
        dword size = 0;
        CORE_PLAYER_SAVE *buf = m_players[playerIndex]->SaveToBuffer(&size);
        WriteFile(h, &size, 4, &written, 0);
        WriteFile(h, buf, size, &written, 0);
        if (buf)
            free(buf);
    }
    wsprintfA(ExistingFileName, g_questFilePatternSaveList);
    WIN32_FIND_DATAA findData;
    HANDLE findHandle = FindFirstFileA(ExistingFileName, &findData);
    int count = 0;
    if (findHandle == (HANDLE)-1)
    {
        WriteFile(h, &count, 4, &written, 0);
    }
    else
    {
        count = 1;
        while (FindNextFileA(findHandle, &findData))
            ++count;
        FindClose(findHandle);
        WriteFile(h, &count, 4, &written, 0);
    }
    wsprintfA(ExistingFileName, g_questFilePatternSave);
    HANDLE questFindHandle = (HANDLE)-1;
    for (int questIndex = 0; questIndex < count; ++questIndex)
    {
        if (questIndex == 0)
            questFindHandle = FindFirstFileA(ExistingFileName, &findData);
        else
            FindNextFileA(questFindHandle, &findData);
        wsprintfA(ExistingFileName, g_questFileSavePathFormat, findData.cFileName);
        HANDLE questFile = CreateFileA(ExistingFileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
        dword questSize = 0;
        if (questFile != (HANDLE)-1)
        {
            questSize = GetFileSize(questFile, 0);
            if (questSize == 0xFFFFFFFF)
                questSize = 0;
        }
        WriteFile(h, findData.cFileName, 0x104, &written, 0);
        WriteFile(h, &questSize, 4, &written, 0);
        if ((int)questSize > 0)
        {
            void *questBuffer = malloc(questSize);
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
        CORE_SCRIPT *script = m_scripts[scriptIndex];
        int len = (int)strlen(script->m_fileName) + 1;
        memset(&script->m_fileName[len - 1], 0, 260 - (len - 1));
        WriteFile(h, script->m_fileName, 0x104, &written, 0);
        WriteFile(h, &script->m_currentRecord, 4, &written, 0);
    }
    WriteFile(h, g_marqueStates, 0x14, &written, 0);
    WriteFile(h, &g_worldTable, 0xC504, &written, 0);
    SaveDialogFiles(h);
    VAPI *iface = m_slots[0].iface;
    byte marker = (byte)m_slots[0].name[0];
    WriteFile(h, &marker, 1, &written, 0);
    if (marker != 'l')
    {
        int count = 0;
        if (marker == 's' && iface && iface->FindEntityByName(g_shipWindowCheckName, 0) >= 0)
        {
            do
                ++count;
            while (iface->SelectNextEntity() > 0);
            g_coreTable.count = count;
            WriteFile(h, &count, 4, &written, 0);
            for (int j = 0; j < count; ++j)
            {
                int windowHandle;
                if (j)
                    windowHandle = iface->SelectNextEntity();
                else
                    windowHandle = iface->FindEntityByName(g_shipWindowDataName, 0);
                int valid = 0;
                int block[54];
                memset(block, 0, sizeof(block));
                CORE_UI_NODE *node = (CORE_UI_NODE *)iface->GetEntity(windowHandle);
                if (node)
                {
                    valid = 1;
                    memcpy(block, node->data, sizeof(block));
                }
                WriteFile(h, &valid, 4, &written, 0);
                WriteFile(h, block, 0xD8, &written, 0);
                CORE_PLAYER *player = 0;
                if (m_slots[0].iface)
                {
                    CORE_UI_NODE *lookupNode = (CORE_UI_NODE *)m_slots[0].iface->GetEntity(windowHandle);
                    if (lookupNode)
                        player = lookupNode->player;
                }
                int idx = -1;
                for (int k = 0; k < m_playerCount; ++k)
                {
                    if (m_players[k] == player)
                    {
                        idx = k;
                        break;
                    }
                }
                if (idx >= 0)
                {
                    dword zero = 0;
                    WriteFile(h, &zero, 4, &written, 0);
                    WriteFile(h, player->m_profile.name, 0x20, &written, 0);
                }
                else
                {
                    dword size = 0;
                    CORE_PLAYER_SAVE *buf = player ? player->SaveToBuffer(&size) : 0;
                    WriteFile(h, &size, 4, &written, 0);
                    if (buf)
                    {
                        WriteFile(h, buf, size, &written, 0);
                        free(buf);
                    }
                }
            }
            byte worldData[0x61];
            memset(worldData, 0, sizeof(worldData));
            CORE_WORLD_STATE *worldState = (CORE_WORLD_STATE *)iface->GetCamera(0);
            if (worldState)
                memcpy(worldData, worldState, sizeof(worldData));
            WriteFile(h, worldData, 0x61, &written, 0);
            int coordinatorHandle = iface->FindEntityByName(g_coordinatorWindowNameSave, 0);
            if (coordinatorHandle)
            {
                CORE_UI_NODE *coordinatorNode = (CORE_UI_NODE *)iface->GetEntity(coordinatorHandle);
                if (coordinatorNode)
                {
                    dword *coordData = ((COORDINATOR_API *)coordinatorNode)->GetData();
                    WriteFile(h, coordData, 0x280, &written, 0);
                }
            }
        }
        else
        {
            WriteFile(h, &count, 4, &written, 0);
        }
    }
    else
    {
        int count = 0;
        if (iface && iface->FindEntityByName(g_manWindowName, 0) >= 0)
        {
            count = 1;
            if (iface->FindEntityByName(g_zombieWindowName, 0) > 0)
            {
                do
                    ++count;
                while (iface->SelectNextEntity() > 0);
            }
            int zombieEnd = count;
            int k = iface->FindEntityByName(g_drunkardWindowName, 0);
            while (k > 0)
            {
                ++count;
                k = iface->SelectNextEntity();
            }
            g_coreTable.count = count;
            WriteFile(h, &count, 4, &written, 0);
            for (int j = 0; j < count; ++j)
            {
                int windowHandle;
                if (j == 0)
                    windowHandle = iface->FindEntityByName(g_manWindowDataName, 0);
                else if (j == 1)
                    windowHandle = iface->FindEntityByName(g_zombieWindowDataName, 0);
                else if (j < zombieEnd)
                    windowHandle = iface->SelectNextEntity();

                if (j == zombieEnd)
                    windowHandle = iface->FindEntityByName(g_drunkardWindowDataName, 0);
                else if (j > zombieEnd)
                    windowHandle = iface->SelectNextEntity();
                int valid = 0;
                CORE_UI_NODE *node = (CORE_UI_NODE *)iface->GetEntity(windowHandle);
                CORE_PLAYER *player = 0;
                if (m_slots[0].iface)
                {
                    CORE_UI_NODE *lookupNode = (CORE_UI_NODE *)m_slots[0].iface->GetEntity(windowHandle);
                    if (lookupNode)
                        player = lookupNode->player;
                }
                if (node && player)
                {
                    valid = 1;
                    WriteFile(h, &valid, 4, &written, 0);
                    WriteFile(h, player->m_profile.name, 0x20, &written, 0);
                    WriteFile(h, node->data, 0x10, &written, 0);
                }
                else
                {
                    WriteFile(h, &valid, 4, &written, 0);
                }
            }
            byte worldData[0x61];
            memset(worldData, 0, sizeof(worldData));
            CORE_WORLD_STATE *worldState = (CORE_WORLD_STATE *)iface->GetCamera(0);
            if (worldState)
                memcpy(worldData, worldState, sizeof(worldData));
            WriteFile(h, worldData, 0x61, &written, 0);
        }
        else
        {
            WriteFile(h, &count, 4, &written, 0);
        }
    }
    WriteChunk(h, g_mapParamIniPath);
    WriteChunk(h, g_mapImageDataPath);
    CloseHandle(h);
    CORE_CompressFile(fileName, file);
    DeleteFileA(fileName);
    wsprintfA(NewFileName, g_eventText[1]);
    VAPI *msgIface = m_slots[0].iface;
    if (msgIface)
    {
        VAPI_SEND_MESSAGE_OF(msgIface)(msgIface, 14, msgIface->FindEntityByName(g_saveGameMessageTerminal, 0), 0,
                                       g_saveGameMessageArgType, (dword)strlen(NewFileName) + 1, NewFileName);
    }
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1000B0F0: LoadGame.
// ---------------------------------------------------------------------------

static CORE_PLAYER *FindPlayerByNamePtr(CORE_PLAYER **players, int count, const char *name)
{
    for (int i = 0; i < count; ++i)
    {
        if (players[i] && !strcmp(players[i]->m_profile.name, name))
            return players[i];
    }
    return 0;
}

static int FindPlayerIndexByName(CORE_PLAYER **players, int count, const char *name)
{
    for (int i = 0; i < count; ++i)
    {
        if (players[i] && !strcmp(players[i]->m_profile.name, name))
            return i;
    }
    return -1;
}

int LCORE::LoadGame(const char *file)
{
    char fileName[24];
    strcpy(fileName, g_tempSaveFilePathLoad);
    m_sequenceTimer = 0;
    m_cinemaMenu = 0;
    CORE_DecompressFile(file, fileName);
    HANDLE h = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == (HANDLE)-1)
        return 0;
    ClearGameData();
    dword read = 0;
    ReadFile(h, &m_prevLocation, 0x48, &read, 0);
    ReadFile(h, &m_playerCount, 4, &read, 0);
    int totalSize = sizeof(CORE_PLAYER_HEADER) * m_playerCount;
    CORE_PLAYER_HEADER *playerHeaders = (CORE_PLAYER_HEADER *)malloc(totalSize);
    if (!playerHeaders)
    {
        CloseHandle(h);
        return 0;
    }
    for (int headerIndex = 0; headerIndex < m_playerCount; ++headerIndex)
    {
        ReadFile(h, &playerHeaders[headerIndex].pointer, 4, &read, 0);
        ReadFile(h, playerHeaders[headerIndex].name, 0x20, &read, 0);
    }
    m_players = (CORE_PLAYER **)malloc(4 * m_playerCount);
    if (!m_players)
    {
        free(playerHeaders);
        CloseHandle(h);
        return 0;
    }
    CORE_PLAYER_SAVE *saveBuffer = 0;
    for (int playerIndex = 0; playerIndex < m_playerCount; ++playerIndex)
    {
        CORE_PLAYER *p = new CORE_PLAYER;
        m_players[playerIndex] = p;
        if (!p)
        {
            free(playerHeaders);
            CloseHandle(h);
            return 0;
        }
        dword size = 0;
        ReadFile(h, &size, 4, &read, 0);
        if (!saveBuffer)
        {
            saveBuffer = (CORE_PLAYER_SAVE *)malloc(size);
            if (!saveBuffer)
            {
                free(playerHeaders);
                CloseHandle(h);
                return 0;
            }
        }
        ReadFile(h, saveBuffer, size, &read, 0);
        p->LoadFromBuffer(saveBuffer);
        if (p->m_profile.isPlayer == 1)
        {
            m_selectedPlayer = playerIndex;
            g_action.SetData(p, m_players, m_playerCount, (int)m_audio);
            CORE_ENV *env = (CORE_ENV *)m_api->GetGameConfig();
            if (env)
                env->flags = p->m_block.flags;
        }
        p->SetNameTables(&g_goodsNames[0][0], &g_itemNames[0][0]);
        p->m_pMarqueStates = &g_marqueStates[0];
        p->m_pWorldTable = &g_worldTable.count;
    }
    if (saveBuffer)
        free(saveBuffer);
    if (m_selectedPlayer >= 0)
    {
        CORE_PLAYER *selectedPlayer = m_players[m_selectedPlayer];
        for (int childIndex = 1; childIndex < 8; ++childIndex)
        {
            CORE_PLAYER *oldChild = selectedPlayer->m_children[childIndex];
            if (!oldChild)
                continue;
            int idx = -1;
            for (int headerIndex = 0; headerIndex < m_playerCount; ++headerIndex)
            {
                if (playerHeaders[headerIndex].pointer == oldChild)
                {
                    idx = FindPlayerIndexByName(m_players, m_playerCount, playerHeaders[headerIndex].name);
                    break;
                }
            }
            if (idx >= 0)
                selectedPlayer->m_children[childIndex] = m_players[idx];
        }
        for (int slotIndex = 0; slotIndex < 6; ++slotIndex)
        {
            CORE_PLAYER *oldSlot = selectedPlayer->m_slots[slotIndex];
            if (!oldSlot)
                continue;
            int idx = -1;
            for (int headerIndex = 0; headerIndex < m_playerCount; ++headerIndex)
            {
                if (playerHeaders[headerIndex].pointer == oldSlot)
                {
                    idx = FindPlayerIndexByName(m_players, m_playerCount, playerHeaders[headerIndex].name);
                    break;
                }
            }
            if (idx >= 0)
                selectedPlayer->m_slots[slotIndex] = m_players[idx];
        }
    }
    free(playerHeaders);
    int dialogCount = 0;
    ReadFile(h, &dialogCount, 4, &read, 0);
    for (int dialogIndex = 0; dialogIndex < dialogCount; ++dialogIndex)
    {
        char nameBuffer[260];
        dword size = 0;
        ReadFile(h, nameBuffer, 0x104, &read, 0);
        ReadFile(h, &size, 4, &read, 0);
        if ((int)size > 0)
        {
            void *buf = malloc(size);
            if (!buf)
            {
                CloseHandle(h);
                return 0;
            }
            ReadFile(h, buf, size, &read, 0);
            wsprintfA(ExistingFileName, g_questFileLoadPathFormat, nameBuffer);
            HANDLE questFile = CreateFileA(ExistingFileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
            if (questFile != (HANDLE)-1)
            {
                WriteFile(questFile, buf, size, &read, 0);
                CloseHandle(questFile);
            }
            free(buf);
        }
    }
    if (m_scriptCount > 0)
    {
        for (int i = 0; i < m_scriptCount; ++i)
        {
            if (m_scripts[i])
            {
                m_scripts[i]->FreeBuffer();
                delete m_scripts[i];
            }
        }
    }
    m_scriptCount = 0;
    int scriptCount = 0;
    ReadFile(h, &scriptCount, 4, &read, 0);
    for (int savedScriptIndex = 0; savedScriptIndex < scriptCount; ++savedScriptIndex)
    {
        char nameBuffer[260];
        int recIndex = 0;
        ReadFile(h, nameBuffer, 0x104, &read, 0);
        ReadFile(h, &recIndex, 4, &read, 0);
        LoadQuest(nameBuffer, 0);
        for (int i = 0; i < m_scriptCount; ++i)
        {
            if (!_strcmpi(m_scripts[i]->m_fileName, nameBuffer))
            {
                m_scripts[i]->LoadRecord(recIndex);
                break;
            }
        }
    }
    ReadFile(h, g_marqueStates, 0x14, &read, 0);
    ReadFile(h, &g_worldTable, 0xC504, &read, 0);
    dword chunkCount = 0;
    ReadFile(h, &chunkCount, 4, &read, 0);
    for (dword k = 0; k < chunkCount; ++k)
        CORE_ReadChunk(h);
    byte marker = 0;
    ReadFile(h, &marker, 1, &read, 0);
    for (int charIndex = 0; charIndex < g_coreTable.count; ++charIndex)
    {
        CORE_CHAR_RECORD *record = &g_coreTable.chars[charIndex];
        if (record->player && record->active)
            delete record->player;
    }
    memset(&g_coreTable, 0, 0x1FF0);
    if (marker == 'l')
    {
        m_loadedLandWorld = 1;
        dword count = 0;
        ReadFile(h, &count, 4, &read, 0);
        if (count >= 32)
        {
            CloseHandle(h);
            return 0;
        }
        g_townRecordCount = (int)count;
        for (dword j = 0; j < count; ++j)
        {
            CORE_TOWN_RECORD *record = &g_townRecords[j];
            ReadFile(h, &record->active, 4, &read, 0);
            if (record->active)
            {
                char nameBuffer[32];
                ReadFile(h, nameBuffer, 0x20, &read, 0);
                int idx = FindPlayerIndexByName(m_players, m_playerCount, nameBuffer);
                if (idx >= 0)
                {
                    record->player = m_players[idx];
                    record->index = idx;
                }
                ReadFile(h, record->data, 0x10, &read, 0);
            }
        }
        ReadFile(h, &g_townWorldBlock, 0x61, &read, 0);
    }
    else if (marker == 's')
    {
        m_loadedSeaWorld = 1;
        dword count = 0;
        ReadFile(h, &count, 4, &read, 0);
        if (count >= 32)
        {
            CloseHandle(h);
            return 0;
        }
        g_coreTable.count = (int)count;
        for (dword j = 0; j < count; ++j)
        {
            CORE_CHAR_RECORD *record = &g_coreTable.chars[j];
            ReadFile(h, &record->unk_0C, 4, &read, 0);
            ReadFile(h, record->data, 0xD8, &read, 0);
            dword size = 0;
            ReadFile(h, &size, 4, &read, 0);
            if (size)
            {
                record->active = 1;
                record->player = new CORE_PLAYER;
                if (!record->player)
                {
                    CloseHandle(h);
                    return 0;
                }
                CORE_PLAYER_SAVE *buf = (CORE_PLAYER_SAVE *)malloc(size);
                ReadFile(h, buf, size, &read, 0);
                record->player->LoadFromBuffer(buf);
                free(buf);
            }
            else
            {
                record->active = 0;
                char nameBuffer[32];
                ReadFile(h, nameBuffer, 0x20, &read, 0);
                record->player = FindPlayerByNamePtr(m_players, m_playerCount, nameBuffer);
            }
        }
        ReadFile(h, &g_coreTable.world, 0x61, &read, 0);
        g_coreTable.hasCoordData = 0;
        dword got = 0;
        if (ReadFile(h, g_coreTable.coordData, 0x280, &got, 0) && got)
            g_coreTable.hasCoordData = 1;
    }
    else
    {
        dword trailingCount = 0;
        ReadFile(h, &trailingCount, 4, &read, 0);
    }
    CORE_ReadChunk(h);
    CORE_ReadChunk(h);
    CloseHandle(h);
    if (m_selectedPlayer >= 0)
        m_location = m_players[m_selectedPlayer]->m_profile.location;
    switch (m_location.type)
    {
        case 1:
            m_questCheckPending = 1;
            m_state = 0;
            strcpy(m_menuName, g_menuSeaSector);
            strcpy(m_subName, g_defaultSubName);
            if (!_strcmpi(m_menuName, g_menuCinema))
            {
                unk_988 = 0;
                m_forceInterfaceReload = 1;
                m_cinemaMenu = 1;
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            m_questCheckPending = 1;
            m_state = 0;
            strcpy(m_menuName, g_menuLandSector);
            strcpy(m_subName, g_defaultSubName);
            if (!_strcmpi(m_menuName, g_menuCinema))
            {
                unk_988 = 0;
                m_forceInterfaceReload = 1;
                m_cinemaMenu = 1;
            }
            break;
        case 8:
            m_questCheckPending = 1;
            m_state = 0;
            strcpy(m_menuName, g_menuBoarding);
            strcpy(m_subName, g_defaultSubName);
            if (!_strcmpi(m_menuName, g_menuCinema))
            {
                unk_988 = 0;
                m_forceInterfaceReload = 1;
                m_cinemaMenu = 1;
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

// ---------------------------------------------------------------------------
// 0x1000C420: GetLocationText.
// ---------------------------------------------------------------------------

dword LCORE::GetLocationText(CORE_LOCATION *loc, char *out)
{
    char locationBuffer[256];
    char locationText[256];
    char name[256];
    if (loc->type)
    {
        strcpy(name, loc->name);
        int len = (int)strlen(name);
        if (len > 0 && name[len - 1] == '_')
            name[len - 1] = 0;
        wsprintfA(locationText, g_locationNameFormat, name);
        CORE_ENV *env = (CORE_ENV *)m_api->GetGameConfig();
        if (env)
        {
            wsprintfA(locationBuffer, g_islandLocationTextFormat, env->lang, locationText);
            HANDLE f = CreateFileA(locationBuffer, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
            if (f != (HANDLE)-1)
            {
                dword got;
                int size = (int)GetFileSize(f, 0);
                dword textLength = (dword)size;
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
        switch (loc->type)
        {
            case 1:
                if (!loc->name[0])
                {
                    int n = (int)strlen(g_eventText[20]) + 1;
                    memcpy(out, g_eventText[20], n);
                    return (dword)n;
                }
                return (dword)wsprintfA(out, g_seaLocationTextFormat, locationText);
            case 2:
                strcpy(locationBuffer, g_eventText[21]);
                return (dword)wsprintfA(out, "%s, %s", locationText, locationBuffer);
            case 3:
                strcpy(locationBuffer, g_eventText[22]);
                return (dword)wsprintfA(out, "%s, %s", locationText, locationBuffer);
            case 4:
                strcpy(locationBuffer, g_eventText[23]);
                return (dword)wsprintfA(out, "%s, %s", locationText, locationBuffer);
            case 5:
                strcpy(locationBuffer, g_eventText[24]);
                return (dword)wsprintfA(out, "%s, %s", locationText, locationBuffer);
            case 6:
                strcpy(locationBuffer, g_eventText[25]);
                return (dword)wsprintfA(out, "%s, %s", locationText, locationBuffer);
            case 8:
                strcpy(locationBuffer, g_eventText[26]);
                return (dword)wsprintfA(out, "%s, %s", locationText, locationBuffer);
            default:
                return (dword)wsprintfA(out, g_unknownLocationText);
        }
    }
    dword n = (dword)strlen(g_vacuumLocationName) + 1;
    memcpy(out, g_vacuumLocationName, n);
    return n;
}

// ---------------------------------------------------------------------------
// 0x1000C690: SetPause.
// ---------------------------------------------------------------------------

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
// 0x1000C810: UpdateLoadingScreen - find a CD-ROM drive with seadogs.dat.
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
        while (pos < len && !driveBuf[pos])
            ++pos;
        if (pos >= len)
            break;
        if (GetDriveTypeA(&driveBuf[pos]) == 3)
        {
            strcpy(path, &driveBuf[pos]);
            char *end = path + strlen(path);
            memcpy(end, g_cdCheckFileName, sizeof(g_cdCheckFileName));
            HANDLE h = CreateFileA(path, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
            m_api->SetFrameFlags(4);
            m_cdPresent = 1;
            CloseHandle(h);
            return 1;
        }
        while (pos < len && driveBuf[pos])
            ++pos;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0x1000C950: SaveAuto.
// ---------------------------------------------------------------------------

void LCORE::SaveAuto()
{
    unk_994 = 0;
    CORE_ENV *env = (CORE_ENV *)m_api->GetGameConfig();
    if (!env)
        return;
    if (!(env->flags & 0x20) || m_mode)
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
    int fullRect[4];
    fullRect[0] = 0;
    fullRect[2] = screen[0];
    fullRect[1] = 0;
    fullRect[3] = screen[1];
    if (m_screenTexture >= 0)
    {
        m_renderer->ReleaseSprite(m_screenTexture);
        m_screenTexture = -1;
    }
    m_screenTexture = m_renderer->CreateSprite((RECT *)fullRect);
    if (m_screenTexture >= 0)
        m_renderer->DrawSpriteBlend(0, m_screenTexture, -2, (RECT *)fullRect, (RECT *)fullRect, 0);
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
