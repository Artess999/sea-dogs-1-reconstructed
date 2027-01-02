#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"
#include "log.h"

enum
{
    CORE_DECOMPRESS_GUARD_BYTES = 16
};

int LCORE::WriteChunk(HANDLE hSaveFile, const char *fileName)
{
    if (!fileName)
        return 0;
    dword nameLen = (dword)strlen(fileName) + 1;
    HANDLE fileHandle = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
        return 0;
    dword fileSize = GetFileSize(fileHandle, 0);
    if (fileSize == INVALID_FILE_SIZE)
    {
        CloseHandle(fileHandle);
        return 0;
    }
    void *chunkData = malloc(fileSize);
    if (!chunkData)
    {
        CloseHandle(fileHandle);
        return 0;
    }
    dword read;
    BOOL readOk = ReadFile(fileHandle, chunkData, fileSize, &read, 0);
    CloseHandle(fileHandle);
    if (!readOk || read != fileSize)
    {
        free(chunkData);
        return 0;
    }
    WriteFile(hSaveFile, &nameLen, sizeof(nameLen), &read, 0);
    WriteFile(hSaveFile, fileName, nameLen, &read, 0);
    WriteFile(hSaveFile, &fileSize, sizeof(fileSize), &read, 0);
    WriteFile(hSaveFile, chunkData, fileSize, &read, 0);
    free(chunkData);
    return 1;
}

int LCORE::ReadChunk(HANDLE hFile)
{
    int nameLen;
    dword read;
    char fileName[MAX_PATH];
    dword fileSize;
    void *chunkData;
    HANDLE fileHandle;
    if (!ReadFile(hFile, &nameLen, sizeof(nameLen), &read, 0))
        goto fail;
    if (!read)
        goto fail;
    if (nameLen < 0 || nameLen >= MAX_PATH)
        goto fail;
    if (!ReadFile(hFile, fileName, nameLen, &read, 0))
        goto fail;
    if (!ReadFile(hFile, &fileSize, sizeof(fileSize), &read, 0))
        goto fail;
    if (fileSize == -1)
        goto fail;
    chunkData = malloc(fileSize);
    if (!chunkData)
        goto fail;
    if (!ReadFile(hFile, chunkData, fileSize, &read, 0))
        goto fail;
    fileHandle = CreateFileA(fileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
        goto fail;
    WriteFile(fileHandle, chunkData, fileSize, &read, 0);
    CloseHandle(fileHandle);
    free(chunkData);
    return 1;
fail:
    return 0;
}

int LCORE::CORE_CompressFile(const char *lpFileName, const char *outName)
{
    HANDLE fileHandle = CreateFileA(lpFileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
        return 0;
    dword size = GetFileSize(fileHandle, 0);
    if (size == INVALID_FILE_SIZE)
    {
        CloseHandle(fileHandle);
        return 0;
    }
    char *inputData = (char *)malloc(size);
    if (!inputData)
    {
        CloseHandle(fileHandle);
        return 0;
    }
    dword got;
    byte litCount;
    byte run;
    ReadFile(fileHandle, inputData, size, &got, 0);
    if (got != size)
    {
        CloseHandle(fileHandle);
        free(inputData);
        return 0;
    }
    CloseHandle(fileHandle);
    fileHandle = CreateFileA(outName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
    {
        free(inputData);
        return 0;
    }
    WriteFile(fileHandle, &size, sizeof(size), &got, 0);
    int pos = 0;
    while (pos < (int)size)
    {
        litCount = 0;
        int k = 0;
        char *cursor = inputData + pos;
        while (k < 126 && pos + k + 1 < (int)size && cursor[k] != cursor[k + 1])
        {
            ++k;
            ++litCount;
        }
        run = 1;
        int j = 0;
        while (j < 126 && pos + j + 1 < (int)size && *cursor == cursor[j + 1])
        {
            ++j;
            ++run;
        }
        if (litCount > 1)
        {
            litCount &= 0x7F;
            WriteFile(fileHandle, &litCount, sizeof(litCount), &got, 0);
            WriteFile(fileHandle, cursor, litCount, &got, 0);
            pos += litCount;
        }
        else
        {
            run |= 0x80;
            WriteFile(fileHandle, &run, sizeof(run), &got, 0);
            WriteFile(fileHandle, cursor, sizeof(*cursor), &got, 0);
            run &= 0x7F;
            pos += run;
        }
    }
    free(inputData);
    CloseHandle(fileHandle);
    return 1;
}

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
    byte *compressedData = (byte *)malloc(size);
    if (!compressedData)
    {
        CloseHandle(src);
        return 0;
    }
    dword got;
    ReadFile(src, compressedData, size, &got, 0);
    if (got != size)
        goto read_fail;
    {
        CloseHandle(src);
        if (size < sizeof(dword))
        {
            free(compressedData);
            return 0;
        }
        dword outSize;
        memcpy(&outSize, compressedData, sizeof(outSize));
        if (outSize > 0xFFFFFFFFu - CORE_DECOMPRESS_GUARD_BYTES)
        {
            free(compressedData);
            return 0;
        }
        byte *out = (byte *)malloc(outSize + CORE_DECOMPRESS_GUARD_BYTES);
        if (!out)
        {
            free(compressedData);
            return 0;
        }
        int pos = 4;
        int outPos = 0;
        byte lenValue;
        byte &length = lenValue;
        while (pos < (int)size)
        {
            byte tag = compressedData[pos++];
            length = tag & 0x7F;
            if (tag & 0x80)
            {
                if (pos >= (int)size)
                {
                    free(compressedData);
                    free(out);
                    return 0;
                }
                dword remaining = outPos < (int)outSize ? outSize - (dword)outPos : 0;
                dword writeLength = length < remaining ? length : remaining;
                memset(out + outPos, compressedData[pos], writeLength);
                outPos += (int)writeLength;
                ++pos;
            }
            else
            {
                if ((dword)pos + length > size)
                {
                    free(compressedData);
                    free(out);
                    return 0;
                }
                dword remaining = outPos < (int)outSize ? outSize - (dword)outPos : 0;
                dword writeLength = length < remaining ? length : remaining;
                memcpy(out + outPos, compressedData + pos, writeLength);
                outPos += (int)writeLength;
                pos += length;
            }
        }
        if (outPos != (int)outSize)
        {
            free(compressedData);
            free(out);
            return 0;
        }
        HANDLE dst = CreateFileA(outName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
        if (dst == INVALID_HANDLE_VALUE)
        {
            free(compressedData);
            free(out);
            return 0;
        }
        WriteFile(dst, out, (dword)outPos, &got, 0);
        CloseHandle(dst);
        free(compressedData);
        free(out);
        return 1;
    }
read_fail:
    CloseHandle(src);
    free(compressedData);
    return 0;
}

int LCORE::SaveDialogFiles(HANDLE hFile)
{
    dword count = 0;
    WIN32_FIND_DATAA findData;
    wsprintfA(ExistingFileName, "RESOURCE\\DIALOGS\\*.d");
    HANDLE findHandle = FindFirstFileA(ExistingFileName, &findData);
    dword written;
    if (findHandle == INVALID_HANDLE_VALUE)
    {
        WriteFile(hFile, &count, sizeof(count), &written, 0);
        return 0;
    }
    ++count;
    while (FindNextFileA(findHandle, &findData))
        ++count;
    FindClose(findHandle);
    WriteFile(hFile, &count, sizeof(count), &written, 0);
    wsprintfA(ExistingFileName, "RESOURCE\\DIALOGS\\*.d");
    HANDLE dialogFindHandle = FindFirstFileA(ExistingFileName, &findData);
    if (dialogFindHandle == INVALID_HANDLE_VALUE)
        return 0;
    wsprintfA(ExistingFileName, "RESOURCE\\DIALOGS\\%s", findData.cFileName);
    WriteChunk(hFile, ExistingFileName);
    while (FindNextFileA(dialogFindHandle, &findData))
    {
        wsprintfA(ExistingFileName, "RESOURCE\\DIALOGS\\%s", findData.cFileName);
        WriteChunk(hFile, ExistingFileName);
    }
    FindClose(dialogFindHandle);
    return 1;
}

PLAYER *LCORE::FindPlayerByLocation(PLAYER_LOCATION *loc)
{
    for (int playerIndex = 0; playerIndex < m_playerCount; ++playerIndex)
    {
        PLAYER *player = m_players[playerIndex];
        if (player->m_profile.m_isPlayer != PLAYER_KIND_HUMAN)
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

void LCORE::RestoreGameState()
{
    IDF idf;
    WIN32_FIND_DATAA findData;
    int i;
    m_sequenceTimer = 0;
    m_returnToMenu = 0;
    DeleteFileA("resource\\quests\\english.qst");
    memset(g_marqueStates, 0, sizeof(g_marqueStates));
    g_marqueStates[NATION_ENGLAND] = MARQUE_NEUTRAL;
    g_marqueStates[NATION_FRANCE] = MARQUE_NEUTRAL;
    g_marqueStates[NATION_PIRATE] = MARQUE_HOSTILE;
    g_marqueStates[NATION_SPAIN] = MARQUE_HOSTILE;
    g_marqueStates[NATION_AMERICA] = MARQUE_LOYAL;
    wsprintfA(ExistingFileName, "RESOURCE\\INI\\DIALOGS\\*.d");
    HANDLE findHandle = FindFirstFileA(ExistingFileName, &findData);
    if (findHandle != INVALID_HANDLE_VALUE)
    {
        wsprintfA(ExistingFileName, "RESOURCE\\INI\\DIALOGS\\%s", findData.cFileName);
        wsprintfA(NewFileName, "RESOURCE\\DIALOGS\\%s", findData.cFileName);
        CopyFileA(ExistingFileName, NewFileName, 0);
        while (FindNextFileA(findHandle, &findData))
        {
            wsprintfA(ExistingFileName, "RESOURCE\\INI\\DIALOGS\\%s", findData.cFileName);
            wsprintfA(NewFileName, "RESOURCE\\DIALOGS\\%s", findData.cFileName);
            CopyFileA(ExistingFileName, NewFileName, 0);
        }
        FindClose(findHandle);
    }
    ClearGameData();
    m_prevLocation.m_type = PLAYER_LOCATION_TYPE_VOID;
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
    idf.Open("resource\\worlds\\story_lines.idf");
    for (i = 0; i < (int)idf.m_recordCount; ++i)
    {
        const char *name = idf.FindField(i, "name");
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
        case PLAYER_LOCATION_TYPE_SHIP:
            m_questCheckPending = 1;
            m_state = LCORE_STATE_MAIN;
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
        case PLAYER_LOCATION_TYPE_STREET:
        case PLAYER_LOCATION_TYPE_TAVERN:
        case PLAYER_LOCATION_TYPE_STORE:
        case PLAYER_LOCATION_TYPE_SHIPYARD:
        case PLAYER_LOCATION_TYPE_TOWNHALL:
            m_questCheckPending = 1;
            m_state = LCORE_STATE_MAIN;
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
        case PLAYER_LOCATION_TYPE_FORT:
            m_questCheckPending = 1;
            m_state = LCORE_STATE_MAIN;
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

static void ClearStringTail(char *str, int capacity)
{
    if (str)
    {
        int length = (int)strlen(str);
        memset(str + length, 0, capacity - length);
    }
}

int LCORE::SaveGame(const char *file)
{
    byte marker;
    byte worldData[0x61];
    int block[54];
    WIN32_FIND_DATAA findData;
    HANDLE fileHandle;
    HANDLE findHandle;
    HANDLE questFile;
    dword written;
    dword size;
    dword questSize;
    PLAYER *targetPlayer;
    PLAYER *player;
    PLAYER_RECORD *playerSave;
    CORE_UI_NODE *node;
    CORE_UI_NODE *lookupNode;
    ENGINE_CAMERA_RECORD *worldState;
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
    char fileName[] = "resource\\saves\\temp.dat";
    fileHandle = CreateFileA(fileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
    if (fileHandle == INVALID_HANDLE_VALUE)
        return 0;
    ClearStringTail(m_prevLocation.m_name, sizeof(m_prevLocation.m_name));
    WriteFile(fileHandle, &m_prevLocation, sizeof(m_prevLocation), &written, 0);
    WriteFile(fileHandle, &m_playerCount, sizeof(m_playerCount), &written, 0);
    for (int i = 0; i < m_playerCount; ++i)
    {
        targetPlayer = m_players[i];
        WriteFile(fileHandle, &targetPlayer, sizeof(PLAYER *), &written, 0);
        char *name = m_players[i]->m_profile.m_name;
        ClearStringTail(name, sizeof(m_players[i]->m_profile.m_name));
        WriteFile(fileHandle, name, sizeof(m_players[i]->m_profile.m_name), &written, 0);
    }
    for (int playerIndex = 0; playerIndex < m_playerCount; ++playerIndex)
    {
        playerSave = m_players[playerIndex]->SaveToBuffer(&size);
        WriteFile(fileHandle, &size, sizeof(size), &written, 0);
        WriteFile(fileHandle, playerSave, size, &written, 0);
        if (playerSave)
            free(playerSave);
    }
    wsprintfA(ExistingFileName, "RESOURCE\\QUESTS\\*.qst");
    ClearStringTail(ExistingFileName, sizeof(ExistingFileName));
    findHandle = FindFirstFileA(ExistingFileName, &findData);
    if (findHandle == INVALID_HANDLE_VALUE)
    {
        questCount = 0;
        WriteFile(fileHandle, &questCount, sizeof(questCount), &written, 0);
    }
    else
    {
        questCount = 1;
        while (FindNextFileA(findHandle, &findData))
            ++questCount;
        FindClose(findHandle);
        WriteFile(fileHandle, &questCount, sizeof(questCount), &written, 0);
    }
    wsprintfA(ExistingFileName, "RESOURCE\\QUESTS\\*.qst");
    for (int questIndex = 0; questIndex < questCount; ++questIndex)
    {
        if (questIndex == 0)
            findHandle = FindFirstFileA(ExistingFileName, &findData);
        else
            FindNextFileA(findHandle, &findData);
        wsprintfA(ExistingFileName, "RESOURCE\\QUESTS\\%s", findData.cFileName);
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
        WriteFile(fileHandle, findData.cFileName, sizeof(findData.cFileName), &written, 0);
        WriteFile(fileHandle, &questSize, sizeof(questSize), &written, 0);
        if ((int)questSize > 0)
        {
            questBuffer = malloc(questSize);
            if (!questBuffer)
            {
                CloseHandle(fileHandle);
                return 0;
            }
            ReadFile(questFile, questBuffer, questSize, &written, 0);
            WriteFile(fileHandle, questBuffer, questSize, &written, 0);
            free(questBuffer);
        }
        CloseHandle(questFile);
    }
    WriteFile(fileHandle, &m_scriptCount, sizeof(m_scriptCount), &written, 0);
    for (int scriptIndex = 0; scriptIndex < m_scriptCount; ++scriptIndex)
    {
        char *scriptName = m_scripts[scriptIndex]->m_fileName;
        ClearStringTail(scriptName, MAX_PATH);
        WriteFile(fileHandle, scriptName, MAX_PATH, &written, 0);
        WriteFile(fileHandle, &m_scripts[scriptIndex]->m_currentRecord, sizeof(m_scripts[scriptIndex]->m_currentRecord),
                  &written, 0);
    }
    WriteFile(fileHandle, g_marqueStates, sizeof(g_marqueStates), &written, 0);
    WriteFile(fileHandle, &g_worldTable, sizeof(g_worldTable), &written, 0);
    SaveDialogFiles(fileHandle);
    iface = m_slots[0].iface;
    marker = (byte)m_slots[0].name[0];
    WriteFile(fileHandle, &marker, sizeof(marker), &written, 0);
    if (marker != 'l')
    {
        int count = 0;
        if (marker != 's')
        {
            WriteFile(fileHandle, &count, sizeof(count), &written, 0);
        }
        else if (!iface || iface->FindEntityByName("ship", 0) < 0)
        {
            WriteFile(fileHandle, &count, sizeof(count), &written, 0);
        }
        else
        {
            do
                ++count;
            while (iface->SelectNextEntity() > 0);
            g_coreTable.count = count;
            WriteFile(fileHandle, &count, sizeof(count), &written, 0);
            for (int j = 0; j < count; ++j)
            {
                if (j == 0)
                    windowHandle = iface->FindEntityByName("ship", 0);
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
                WriteFile(fileHandle, &valid, sizeof(valid), &written, 0);
                WriteFile(fileHandle, block, sizeof(block), &written, 0);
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
                if (!player)
                {
                    size = 0;
                    WriteFile(fileHandle, &size, sizeof(size), &written, 0);
                    memset(block, 0, PLAYER_PROFILE_NAME_CAPACITY);
                    WriteFile(fileHandle, block, PLAYER_PROFILE_NAME_CAPACITY, &written, 0);
                }
                else if (!found)
                {
                    playerSave = player->SaveToBuffer(&size);
                    WriteFile(fileHandle, &size, sizeof(size), &written, 0);
                    WriteFile(fileHandle, playerSave, size, &written, 0);
                    if (playerSave)
                        free(playerSave);
                }
                else
                {
                    size = 0;
                    WriteFile(fileHandle, &size, sizeof(size), &written, 0);
                    WriteFile(fileHandle, player->m_profile.m_name, sizeof(player->m_profile.m_name), &written, 0);
                }
            }
            memset(worldData, 0, sizeof(worldData));
            worldState = (ENGINE_CAMERA_RECORD *)iface->GetCamera(0);
            if (worldState)
                memcpy(worldData, worldState, sizeof(worldData));
            WriteFile(fileHandle, worldData, sizeof(worldData), &written, 0);
            coordinatorHandle = iface->FindEntityByName("coordinator", 0);
            if (coordinatorHandle)
            {
                coordinatorNode = (CORE_UI_NODE *)iface->GetEntity(coordinatorHandle);
                if (coordinatorNode)
                {
                    WriteFile(fileHandle, ((COORDINATOR *)coordinatorNode)->GetData(), sizeof(g_coreTable.coordData),
                              &written, 0);
                }
            }
        }
    }
    else
    {
        int count = 0;
        int found = iface && iface->FindEntityByName("man", 0) >= 0;
        if (!found)
        {
            WriteFile(fileHandle, &count, sizeof(count), &written, 0);
        }
        else
        {
            count = 1;
            if (iface->FindEntityByName("zombi", 0) > 0)
            {
                do
                    ++count;
                while (iface->SelectNextEntity() > 0);
            }
            zombieEnd = count;
            k = iface->FindEntityByName("drunkard", 0);
            while (k > 0)
            {
                ++count;
                k = iface->SelectNextEntity();
            }
            g_coreTable.count = count;
            WriteFile(fileHandle, &count, sizeof(count), &written, 0);
            for (int j = 0; j < count; ++j)
            {
                valid = 0;
                if (j == 0)
                    windowHandle = iface->FindEntityByName("man", 0);
                else if (j == 1)
                    windowHandle = iface->FindEntityByName("zombi", 0);
                else if (j > 1 && j < zombieEnd)
                    windowHandle = iface->SelectNextEntity();
                if (j == zombieEnd)
                    windowHandle = iface->FindEntityByName("drunkard", 0);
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
                    WriteFile(fileHandle, &valid, sizeof(valid), &written, 0);
                    WriteFile(fileHandle, player->m_profile.m_name, sizeof(player->m_profile.m_name), &written, 0);
                    WriteFile(fileHandle, node->data, sizeof(g_townRecords[0].data), &written, 0);
                }
                else
                {
                    WriteFile(fileHandle, &valid, sizeof(valid), &written, 0);
                }
            }
            memset(worldData, 0, sizeof(worldData));
            worldState = (ENGINE_CAMERA_RECORD *)iface->GetCamera(0);
            if (worldState)
                memcpy(worldData, worldState, sizeof(worldData));
            WriteFile(fileHandle, worldData, sizeof(worldData), &written, 0);
        }
    }
    WriteChunk(fileHandle, "resource\\ini\\mapparam.ini");
    WriteChunk(fileHandle, "resource\\images\\map\\map.dat");
    CloseHandle(fileHandle);
    CORE_CompressFile(fileName, file);
    DeleteFileA(fileName);
    wsprintfA(NewFileName, g_eventText[1]);
    if (m_slots[0].iface)
    {
        VAPI_SEND_MESSAGE_OF(m_slots[0].iface)(m_slots[0].iface, MSG_ENGINE_SET_DATA,
                                               m_slots[0].iface->FindEntityByName("message_terminal", 0), 0, "s",
                                               (dword)strlen(NewFileName) + 1, NewFileName);
    }
    return 1;
}

static int FindPlayerIndexByName(PLAYER **players, int playerCount, const char *name)
{
    for (int i = 0; i < playerCount; ++i)
    {
        if (!strcmp(players[i]->m_profile.m_name, name))
            return i;
    }
    return -1;
}

static int FindScriptByName(CORE_SCRIPT **scripts, int scriptCount, const char *fileName)
{
    for (int i = 0; i < scriptCount; ++i)
    {
        if (!_strcmpi(scripts[i]->m_fileName, fileName))
            return i;
    }
    return -1;
}

int LCORE::LoadGame(const char *file)
{
    char fileName[] = "resource\\saves\\temp.dat";
    char questName[276];
    char scriptName[304];
    char nameBuffer[32];
    dword read;
    int i;
    int count;
    dword size;
    HANDLE hFile;
    PLAYER_HEADER *playerHeaders;
    PLAYER_RECORD *saveBuffer;
    dword saveBufferCapacity;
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
    PLAYER_RECORD *seaBuffer;
    int seaPlayerIndex;

    m_sequenceTimer = 0;
    m_cinemaMenu = 0;
    CORE_DecompressFile(file, fileName);
    hFile = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    ClearGameData();
    ReadFile(hFile, &m_prevLocation, sizeof(m_prevLocation), &read, 0);
    ReadFile(hFile, &m_playerCount, sizeof(m_playerCount), &read, 0);
    playerHeaders = (PLAYER_HEADER *)malloc(sizeof(PLAYER_HEADER) * m_playerCount);
    if (!playerHeaders)
    {
        CloseHandle(hFile);
        return 0;
    }
    for (headerIndex = 0; headerIndex < m_playerCount; ++headerIndex)
    {
        ReadFile(hFile, &playerHeaders[headerIndex].pointer, sizeof(PLAYER *), &read, 0);
        ReadFile(hFile, playerHeaders[headerIndex].name, sizeof(playerHeaders[headerIndex].name), &read, 0);
    }
    m_players = (PLAYER **)malloc(sizeof(PLAYER *) * m_playerCount);
    if (!m_players)
    {
        free(playerHeaders);
        CloseHandle(hFile);
        return 0;
    }
    saveBuffer = 0;
    saveBufferCapacity = 0;
    for (playerIndex = 0; playerIndex < m_playerCount; ++playerIndex)
    {
        m_players[playerIndex] = new PLAYER;
        if (!m_players[playerIndex])
        {
            if (saveBuffer)
            {
                free(saveBuffer);
            }
            free(playerHeaders);
            CloseHandle(hFile);
            return 0;
        }
        ReadFile(hFile, &size, sizeof(size), &read, 0);
        if (!saveBuffer || size > saveBufferCapacity)
        {
            PLAYER_RECORD *newSaveBuffer = (PLAYER_RECORD *)malloc(size);
            if (!newSaveBuffer)
            {
                if (saveBuffer)
                {
                    free(saveBuffer);
                }
                free(playerHeaders);
                CloseHandle(hFile);
                return 0;
            }
            if (saveBuffer)
            {
                free(saveBuffer);
            }
            saveBuffer = newSaveBuffer;
            saveBufferCapacity = size;
        }
        ReadFile(hFile, saveBuffer, size, &read, 0);
        m_players[playerIndex]->LoadFromBuffer(saveBuffer);
        if (m_players[playerIndex]->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
        {
            m_selectedPlayer = playerIndex;
            g_action.SetData(m_players[playerIndex], m_players, m_playerCount, (int)m_audio);
            env = (ENGINE_CONFIG *)m_api->GetGameConfig();
            if (env)
                env->languageMask = m_players[playerIndex]->m_block.m_flags;
        }
        m_players[playerIndex]->SetNameTables(g_goodsNames, g_itemNames);
        PLAYER *player = m_players[playerIndex];
        player->m_pointers.m_pMarqueStates = &g_marqueStates[0];
        player->m_pointers.m_pWorldTable = &g_worldTable.count;
    }
    if (saveBuffer)
        free(saveBuffer);
    if (m_selectedPlayer >= 0)
    {
        for (childIndex = 1; childIndex < (int)(PLAYER_CHILD_CAPACITY); ++childIndex)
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
        for (slotIndex = 0; slotIndex < (int)(PLAYER_SLOT_CAPACITY); ++slotIndex)
        {
            oldSlot = m_players[m_selectedPlayer]->m_slotBlock.m_slots[slotIndex];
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
                            m_players[m_selectedPlayer]->m_slotBlock.m_slots[slotIndex] = m_players[i];
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    free(playerHeaders);
    ReadFile(hFile, &questCount, sizeof(questCount), &read, 0);
    for (i = 0; i < questCount; ++i)
    {
        ReadFile(hFile, questName, MAX_PATH, &read, 0);
        ReadFile(hFile, &questSize, sizeof(questSize), &read, 0);
        if ((int)questSize > 0)
        {
            questBuffer = malloc(questSize);
            if (!questBuffer)
            {
                CloseHandle(hFile);
                return 0;
            }
            ReadFile(hFile, questBuffer, questSize, &read, 0);
            wsprintfA(ExistingFileName, "RESOURCE\\QUESTS\\%s", questName);
            questFile = CreateFileA(ExistingFileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
            if (questFile != INVALID_HANDLE_VALUE)
            {
                WriteFile(questFile, questBuffer, questSize, &read, 0);
                CloseHandle(questFile);
            }
            free(questBuffer);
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
    ReadFile(hFile, &scriptCount, sizeof(scriptCount), &read, 0);
    for (i = 0; i < scriptCount; ++i)
    {
        ReadFile(hFile, scriptName, MAX_PATH, &read, 0);
        ReadFile(hFile, &recIndex, sizeof(recIndex), &read, 0);
        LoadQuest(scriptName, 0);
        int scriptIndex = FindScriptByName(m_scripts, m_scriptCount, scriptName);
        if (scriptIndex >= 0)
            m_scripts[scriptIndex]->LoadRecord(recIndex);
    }
    ReadFile(hFile, g_marqueStates, sizeof(g_marqueStates), &read, 0);
    ReadFile(hFile, &g_worldTable, sizeof(g_worldTable), &read, 0);
    {
        int chunkCount;
        dword chunkRead;
        ReadFile(hFile, &chunkCount, sizeof(chunkCount), &chunkRead, 0);
        for (chunkIndex = 0; chunkIndex < chunkCount; ++chunkIndex)
            ReadChunk(hFile);
    }
    ReadFile(hFile, &marker, sizeof(marker), &read, 0);
    for (charIndex = 0; charIndex < g_coreTable.count; ++charIndex)
    {
        charRecord = &g_coreTable.chars[charIndex];
        if (charRecord->player && charRecord->active)
            delete charRecord->player;
    }
    memset(&g_coreTable, 0, sizeof(g_coreTable));
    switch (marker)
    {
        case 'l':
            m_loadedLandWorld = 1;
            ReadFile(hFile, &count, sizeof(count), &read, 0);
            if (count >= CORE_TOWN_RECORD_COUNT)
            {
                CloseHandle(hFile);
                return 0;
            }
            g_townRecordCount = count;
            for (i = 0; i < count; ++i)
            {
                townRecord = &g_townRecords[i];
                ReadFile(hFile, &townRecord->active, sizeof(townRecord->active), &read, 0);
                if (townRecord->active)
                {
                    ReadFile(hFile, nameBuffer, sizeof(nameBuffer), &read, 0);
                    townPlayerIndex = FindPlayerIndexByName(m_players, m_playerCount, nameBuffer);
                    if (townPlayerIndex >= 0)
                    {
                        townRecord->player = m_players[townPlayerIndex];
                        townRecord->index = townPlayerIndex;
                    }
                    ReadFile(hFile, townRecord->data, sizeof(townRecord->data), &read, 0);
                }
            }
            ReadFile(hFile, &g_townWorldBlock, sizeof(g_townWorldBlock), &read, 0);
            break;
        case 's':
            m_loadedSeaWorld = 1;
            ReadFile(hFile, &count, sizeof(count), &read, 0);
            if (count >= CORE_SEA_RECORD_COUNT)
            {
                CloseHandle(hFile);
                return 0;
            }
            g_coreTable.count = count;
            if (!g_coreTable.chars)
            {
                CloseHandle(hFile);
                return 0;
            }
            for (i = 0; i < count; ++i)
            {
                seaRecord = &g_coreTable.chars[i];
                ReadFile(hFile, &seaRecord->unk_0C, sizeof(seaRecord->unk_0C), &read, 0);
                ReadFile(hFile, seaRecord->data, sizeof(seaRecord->data), &read, 0);
                ReadFile(hFile, &size, sizeof(size), &read, 0);
                if (size)
                {
                    seaRecord->active = 1;
                    seaRecord->player = new PLAYER;
                    if (!seaRecord->player)
                    {
                        CloseHandle(hFile);
                        return 0;
                    }
                    seaBuffer = (PLAYER_RECORD *)malloc(size);
                    if (!seaBuffer)
                    {
                        delete seaRecord->player;
                        seaRecord->player = 0;
                        seaRecord->active = 0;
                        CloseHandle(hFile);
                        return 0;
                    }
                    ReadFile(hFile, seaBuffer, size, &read, 0);
                    seaRecord->player->LoadFromBuffer(seaBuffer);
                    free(seaBuffer);
                }
                else
                {
                    seaRecord->active = 0;
                    ReadFile(hFile, nameBuffer, sizeof(nameBuffer), &read, 0);
                    seaPlayerIndex = FindPlayerIndexByName(m_players, m_playerCount, nameBuffer);
                    if (seaPlayerIndex >= 0)
                        seaRecord->player = m_players[seaPlayerIndex];
                }
            }
            ReadFile(hFile, &g_coreTable.world, sizeof(g_coreTable.world), &read, 0);
            g_coreTable.hasCoordData = 0;
            if (ReadFile(hFile, g_coreTable.coordData, sizeof(g_coreTable.coordData), &read, 0) && read)
                g_coreTable.hasCoordData = 1;
            break;
        default:
            count = 0;
            ReadFile(hFile, &count, sizeof(count), &read, 0);
            break;
    }
    ReadChunk(hFile);
    ReadChunk(hFile);
    CloseHandle(hFile);
    if (m_selectedPlayer >= 0)
        m_location = m_players[m_selectedPlayer]->m_profile.m_location;
    switch (m_location.m_type)
    {
        case PLAYER_LOCATION_TYPE_SHIP:
            m_questCheckPending = 1;
            m_state = LCORE_STATE_MAIN;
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
        case PLAYER_LOCATION_TYPE_STREET:
        case PLAYER_LOCATION_TYPE_TAVERN:
        case PLAYER_LOCATION_TYPE_STORE:
        case PLAYER_LOCATION_TYPE_SHIPYARD:
        case PLAYER_LOCATION_TYPE_TOWNHALL:
            m_questCheckPending = 1;
            m_state = LCORE_STATE_MAIN;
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
        case PLAYER_LOCATION_TYPE_FORT:
            m_questCheckPending = 1;
            m_state = LCORE_STATE_MAIN;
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

void LCORE::GetLocationText(PLAYER_LOCATION *loc, char *out)
{
    char locationBuffer[256];
    char locationText[256];
    char name[256];
    if (!loc->m_type)
    {
        strcpy(out, "Vacuum");
        return;
    }
    strcpy(name, loc->m_name);
    int length = (int)strlen(name);
    if (length > 0 && name[length - 1] == '_')
        name[length - 1] = 0;
    wsprintfA(locationText, "%s", name);
    ENGINE_CONFIG *env = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (env)
    {
        wsprintfA(locationBuffer, "resource\\texts\\%s\\goods\\islands\\%s.nme", env->language, locationText);
        HANDLE fileHandle = CreateFileA(locationBuffer, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
        if (fileHandle != INVALID_HANDLE_VALUE)
        {
            dword got;
            int size = (int)GetFileSize(fileHandle, 0);
            int textLength = size;
            if (size != -1)
            {
                if (size >= 250)
                    textLength = 250;
                ReadFile(fileHandle, locationText, textLength, &got, 0);
                locationText[textLength] = 0;
            }
            CloseHandle(fileHandle);
        }
    }
    switch (loc->m_type)
    {
        case PLAYER_LOCATION_TYPE_SHIP:
            if (!loc->m_name[0])
            {
                strcpy(out, g_eventText[20]);
                return;
            }
            wsprintfA(out, "%s", locationText);
            return;
        case PLAYER_LOCATION_TYPE_STREET:
            strcpy(locationBuffer, g_eventText[21]);
            break;
        case PLAYER_LOCATION_TYPE_TAVERN:
            strcpy(locationBuffer, g_eventText[22]);
            break;
        case PLAYER_LOCATION_TYPE_STORE:
            strcpy(locationBuffer, g_eventText[23]);
            break;
        case PLAYER_LOCATION_TYPE_SHIPYARD:
            strcpy(locationBuffer, g_eventText[24]);
            break;
        case PLAYER_LOCATION_TYPE_TOWNHALL:
            strcpy(locationBuffer, g_eventText[25]);
            break;
        case PLAYER_LOCATION_TYPE_FORT:
            strcpy(locationBuffer, g_eventText[26]);
            break;
        default:
            wsprintfA(out, "Unknown location");
            return;
    }
    wsprintfA(out, "%s, %s", locationText, locationBuffer);
}

void LCORE::SetPause(int pause)
{
    if (pause)
    {
        m_paused = 1;
        m_fadeLevel = 0.0f;
        wsprintfA(NewFileName, g_eventText[2]);
        if (m_slots[0].iface)
        {
            VAPI_SEND_MESSAGE_OF(m_slots[0].iface)(m_slots[0].iface, MSG_ENGINE_SET_DATA,
                                                   m_slots[0].iface->FindEntityByName("message_terminal", 0), 0, "s",
                                                   (dword)strlen(NewFileName) + 1, NewFileName);
        }
        m_api->GetSetTimeScale(m_fadeLevel, 0);
        if (m_selectedPlayer >= 0 && m_players[m_selectedPlayer])
            m_players[m_selectedPlayer]->m_pointers.m_stateFlags |= 0x80;
    }
    else
    {
        wsprintfA(NewFileName, g_eventText[3]);
        if (m_slots[0].iface)
        {
            VAPI_SEND_MESSAGE_OF(m_slots[0].iface)(m_slots[0].iface, MSG_ENGINE_SET_DATA,
                                                   m_slots[0].iface->FindEntityByName("message_terminal", 0), 0, "s",
                                                   (dword)strlen(NewFileName) + 1, NewFileName);
        }
        m_fadeLevel = 1.0f;
        m_paused = 0;
        m_api->GetSetTimeScale(m_fadeLevel, 0);
        if (m_selectedPlayer >= 0 && m_players[m_selectedPlayer])
            m_players[m_selectedPlayer]->m_pointers.m_stateFlags &= ~0x80;
    }
}

int LCORE::UpdateLoadingScreen()
{
    m_cdPresent = 0;
    m_api->SetFrameFlags(2);
    char driveBuf[256];
    char path[256];
    int length = (int)GetLogicalDriveStringsA(0x100, driveBuf);
    int pos = 0;
    while (pos < length)
    {
        while (driveBuf[pos] == 0)
        {
            ++pos;
            if (pos >= length)
                return 0;
        }
        if (GetDriveTypeA(&driveBuf[pos]) == 3)
        {
            strcpy(path, &driveBuf[pos]);
            strcat(path, "seadogs.dat");
            HANDLE fileHandle = CreateFileA(path, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
            if (fileHandle != INVALID_HANDLE_VALUE || driveBuf[pos] != 0)
            {
                m_api->SetFrameFlags(4);
                m_cdPresent = 1;
                CloseHandle(fileHandle);
                return 1;
            }
        }
        while (driveBuf[pos] != 0)
        {
            ++pos;
            if (pos >= length)
                return 0;
        }
    }
    return 0;
}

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
    if (m_slots[0].iface->FindEntityByName("dialog_terminal", 0) > 0)
        return;
    m_api->DestroyCore(m_slots[1].handle);
    int coreHandle = m_api->CreateCore(0);
    m_slots[1].handle = coreHandle;
    if (coreHandle > 0)
    {
        m_slots[1].iface = (VAPI *)m_api->GetCoreInterface(coreHandle);
        strcpy(m_slots[1].name, "empty");
    }
    SaveGame("resource\\saves\\autosave.sav");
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
        RECT rect;
        rect.left = 0;
        rect.top = 0;
        rect.right = 116;
        rect.bottom = 89;
        int tex = m_renderer->CreateSprite(&rect);
        RECT uv;
        m_renderer->GetSpriteRect(m_screenTexture, &uv);
        m_renderer->DrawSpriteBlend(0, tex, m_screenTexture, &rect, &uv, 0);
        m_renderer->SaveScreenTga(tex, "resource\\saves\\autosave.tga");
        m_renderer->ReleaseSprite(tex);
    }
}
