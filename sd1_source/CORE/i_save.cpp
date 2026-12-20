#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"
#include "log.h"

// ---------------------------------------------------------------------------
// 0x1000AEB0: CORE_WriteChunk - write a named file chunk to a save file.
// ---------------------------------------------------------------------------

int __stdcall CORE_WriteChunk(HANDLE hFile, const char *lpFileName)
{
    if (!lpFileName)
        return 0;
    dword nameLen = (dword)strlen(lpFileName) + 1;
    HANDLE h = CreateFileA(lpFileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == (HANDLE)-1)
        return 0;
    dword fileSize = GetFileSize(h, 0);
    if (fileSize == (dword)-1)
        return 0;
    void *buf = malloc(fileSize);
    if (!buf)
    {
        CloseHandle(h);
        return 0;
    }
    dword read = 0;
    ReadFile(h, buf, fileSize, &read, 0);
    CloseHandle(h);
    WriteFile(hFile, &nameLen, 4, &read, 0);
    WriteFile(hFile, lpFileName, nameLen, &read, 0);
    WriteFile(hFile, &fileSize, 4, &read, 0);
    WriteFile(hFile, buf, fileSize, &read, 0);
    free(buf);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1000AFD0: CORE_ReadChunk - extract a named file chunk from a save file.
// ---------------------------------------------------------------------------

int __stdcall CORE_ReadChunk(HANDLE hFile)
{
    dword nameLen = 0;
    dword read = 0;
    if (!ReadFile(hFile, &nameLen, 4, &read, 0))
        return 0;
    if (!read)
        return 0;
    if (nameLen >= 0x104)
        return 0;
    char fileName[260];
    if (!ReadFile(hFile, fileName, nameLen, &read, 0))
        return 0;
    dword fileSize = 0;
    if (!ReadFile(hFile, &fileSize, 4, &read, 0))
        return 0;
    if (fileSize == (dword)-1)
        return 0;
    void *buf = malloc(fileSize);
    if (!buf)
        return 0;
    if (!ReadFile(hFile, buf, fileSize, &read, 0))
        return 0;
    HANDLE h = CreateFileA(fileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
    if (h == (HANDLE)-1)
        return 0;
    WriteFile(h, buf, fileSize, &read, 0);
    CloseHandle(h);
    free(buf);
    return 1;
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
    if (size == (dword)-1)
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
    if (size == (dword)-1)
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
    wsprintfA(ExistingFileName, aResourceDialog_3);
    HANDLE ff = FindFirstFileA(ExistingFileName, &findData);
    dword written = 0;
    if (ff == (HANDLE)-1)
    {
        WriteFile(hFile, &count, 4, &written, 0);
        return 0;
    }
    ++count;
    while (FindNextFileA(ff, &findData))
        ++count;
    WriteFile(hFile, &count, 4, &written, 0);
    wsprintfA(ExistingFileName, aResourceDialog_4);
    HANDLE ff2 = FindFirstFileA(ExistingFileName, &findData);
    if (ff2 == (HANDLE)-1)
        return 0;
    wsprintfA(ExistingFileName, aResourceDialog_5, findData.cFileName);
    CORE_WriteChunk(hFile, ExistingFileName);
    while (FindNextFileA(ff2, &findData))
    {
        wsprintfA(ExistingFileName, aResourceDialog_6, findData.cFileName);
        CORE_WriteChunk(hFile, ExistingFileName);
    }
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1000BF90: FindPlayerByLocation.
// ---------------------------------------------------------------------------

CORE_PLAYER *LCORE::FindPlayerByLocation(CORE_LOCATION *loc)
{
    int playerIndex = 0;
    if (m_playerCount <= 0)
        return 0;
    for (;;)
    {
        CORE_PLAYER *player = m_players[playerIndex];
        if (player->m_profile.isPlayer != 1)
        {
            int locationType = player->m_profile.location.type;
            if (locationType)
            {
                if (loc->type == locationType && !_strcmpi(loc->name, player->m_profile.location.name))
                    break;
            }
        }
        if (++playerIndex >= m_playerCount)
            return 0;
    }
    return m_players[playerIndex];
}

// ---------------------------------------------------------------------------
// 0x10009FF0: RestoreGameState.
// ---------------------------------------------------------------------------

int LCORE::RestoreGameState()
{
    CORE_IDF idf;
    m_sequenceTimer = 0;
    m_returnToMenu = 0;
    DeleteFileA(FileName);
    g_marqueStates[0] = 0;
    g_marqueStates[2] = 0;
    g_marqueStates[1] = 2;
    g_marqueStates[3] = 2;
    g_marqueStates[4] = 1;
    WIN32_FIND_DATAA findData;
    wsprintfA(ExistingFileName, aResourceIniDia);
    HANDLE ff = FindFirstFileA(ExistingFileName, &findData);
    if (ff != (HANDLE)-1)
    {
        wsprintfA(ExistingFileName, aResourceIniDia_0, findData.cFileName);
        wsprintfA(NewFileName, aResourceDialog_1, findData.cFileName);
        CopyFileA(ExistingFileName, NewFileName, 0);
        while (FindNextFileA(ff, &findData))
        {
            wsprintfA(ExistingFileName, aResourceIniDia_1, findData.cFileName);
            wsprintfA(NewFileName, aResourceDialog_2, findData.cFileName);
            CopyFileA(ExistingFileName, NewFileName, 0);
        }
        FindClose(ff);
    }
    ClearGameData();
    m_prevLocation.type = 0;
    if (m_interfaceData)
    {
        free(m_interfaceData);
        m_interfaceData = 0;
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
    LoadCharacterFiles();
    idf.Open(aResourceWorlds_6);
    int count = (int)idf.m_recordCount;
    for (int i = 0; i < count; ++i)
    {
        const char *name = idf.GetField(i, aName_5);
        if (name && *name)
        {
            strcpy(NewFileName, name);
            strcat(NewFileName, aQl);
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
            strcpy(m_menuName, aSeaSector);
            strcpy(m_subName, g_defaultSubName);
            if (!_strcmpi(m_menuName, aCinema_1))
            {
                m_forceInterfaceReload = 1;
                m_cinemaMenu = 1;
                unk_988 = 0;
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            m_questCheckPending = 1;
            m_state = 0;
            strcpy(m_menuName, aLandSector);
            strcpy(m_subName, g_defaultSubName);
            if (!_strcmpi(m_menuName, aCinema_1))
            {
                m_forceInterfaceReload = 1;
                m_cinemaMenu = 1;
                unk_988 = 0;
            }
            break;
        case 8:
            m_questCheckPending = 1;
            m_state = 0;
            strcpy(m_menuName, aBoarding);
            strcpy(m_subName, g_defaultSubName);
            if (!_strcmpi(m_menuName, aCinema_1))
            {
                m_forceInterfaceReload = 1;
                m_cinemaMenu = 1;
                unk_988 = 0;
            }
            break;
        default:
            break;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0x1000A430: SaveGame.
// ---------------------------------------------------------------------------

int LCORE::SaveGame(const char *file)
{
    if (m_selectedPlayer >= 0)
    {
        CORE_ENV *env = (CORE_ENV *)m_api->v31();
        if (env && m_players[m_selectedPlayer])
            m_players[m_selectedPlayer]->m_block.flags = env->flags;
    }
    char fileName[24];
    memcpy(fileName, aResourceSavesT, sizeof(aResourceSavesT));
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
    wsprintfA(ExistingFileName, aResourceQuests_2);
    WIN32_FIND_DATAA findData;
    HANDLE ff = FindFirstFileA(ExistingFileName, &findData);
    int count = 0;
    if (ff == (HANDLE)-1)
    {
        WriteFile(h, &count, 4, &written, 0);
    }
    else
    {
        count = 1;
        while (FindNextFileA(ff, &findData))
            ++count;
        FindClose(ff);
        WriteFile(h, &count, 4, &written, 0);
    }
    wsprintfA(ExistingFileName, aResourceQuests_3);
    HANDLE hFind = (HANDLE)-1;
    for (int questIndex = 0; questIndex < count; ++questIndex)
    {
        if (questIndex == 0)
            hFind = FindFirstFileA(ExistingFileName, &findData);
        else
            FindNextFileA(hFind, &findData);
        wsprintfA(ExistingFileName, aResourceQuests_4, findData.cFileName);
        HANDLE qf = CreateFileA(ExistingFileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
        dword qsize = 0;
        if (qf != (HANDLE)-1)
        {
            qsize = GetFileSize(qf, 0);
            if (qsize == (dword)-1)
                qsize = 0;
        }
        WriteFile(h, findData.cFileName, 0x104, &written, 0);
        WriteFile(h, &qsize, 4, &written, 0);
        if ((int)qsize > 0)
        {
            void *qbuf = malloc(qsize);
            if (!qbuf)
            {
                CloseHandle(h);
                return 0;
            }
            ReadFile(qf, qbuf, qsize, &written, 0);
            WriteFile(h, qbuf, qsize, &written, 0);
            free(qbuf);
        }
        CloseHandle(qf);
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
    WriteFile(h, &g_nationTable, 0xC504, &written, 0);
    SaveDialogFiles(h);
    VAPI *iface = m_slots[0].iface;
    byte marker = (byte)m_slots[0].name[0];
    WriteFile(h, &marker, 1, &written, 0);
    if (marker != 'l')
    {
        int count = 0;
        if (marker == 's' && iface && iface->v42(aShip_0, 0) >= 0)
        {
            do
                ++count;
            while (iface->v43() > 0);
            g_coreTable.count = count;
            WriteFile(h, &count, 4, &written, 0);
            for (int j = 0; j < count; ++j)
            {
                int hnd;
                if (j)
                    hnd = iface->v43();
                else
                    hnd = iface->v42(aShip_1, 0);
                int valid = 0;
                int block[54];
                memset(block, 0, sizeof(block));
                CORE_UI_NODE *node = (CORE_UI_NODE *)iface->v40(hnd);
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
                    CORE_UI_NODE *n = (CORE_UI_NODE *)m_slots[0].iface->v40(hnd);
                    if (n)
                        player = n->player;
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
            byte world[0x61];
            memset(world, 0, sizeof(world));
            CORE_WORLD_STATE *ws = (CORE_WORLD_STATE *)iface->v75(0);
            if (ws)
                memcpy(world, ws, sizeof(world));
            WriteFile(h, world, 0x61, &written, 0);
            int ch = iface->v42(aCoordinator_0, 0);
            if (ch)
            {
                CORE_UI_NODE *cn = (CORE_UI_NODE *)iface->v40(ch);
                if (cn)
                {
                    void *data = cn->vtable->getData(cn);
                    WriteFile(h, data, 0x280, &written, 0);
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
        if (iface && iface->v42(aMan, 0) >= 0)
        {
            count = 1;
            if (iface->v42(aZombi, 0) > 0)
            {
                do
                    ++count;
                while (iface->v43() > 0);
            }
            int zombieEnd = count;
            int k = iface->v42(aDrunkard, 0);
            while (k > 0)
            {
                ++count;
                k = iface->v43();
            }
            g_coreTable.count = count;
            WriteFile(h, &count, 4, &written, 0);
            for (int j = 0; j < count; ++j)
            {
                int hnd;
                if (j == 0)
                    hnd = iface->v42(aMan_0, 0);
                else if (j == 1)
                    hnd = iface->v42(aZombi_0, 0);
                else if (j < zombieEnd)
                    hnd = iface->v43();
                else if (j == zombieEnd)
                    hnd = iface->v42(aDrunkard_0, 0);
                else
                    hnd = iface->v43();
                int valid = 0;
                CORE_UI_NODE *node = (CORE_UI_NODE *)iface->v40(hnd);
                CORE_PLAYER *player = 0;
                if (m_slots[0].iface)
                {
                    CORE_UI_NODE *n = (CORE_UI_NODE *)m_slots[0].iface->v40(hnd);
                    if (n)
                        player = n->player;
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
            byte world[0x61];
            memset(world, 0, sizeof(world));
            CORE_WORLD_STATE *ws = (CORE_WORLD_STATE *)iface->v75(0);
            if (ws)
                memcpy(world, ws, sizeof(world));
            WriteFile(h, world, 0x61, &written, 0);
        }
        else
        {
            WriteFile(h, &count, 4, &written, 0);
        }
    }
    CORE_WriteChunk(h, aResourceIniMap);
    CORE_WriteChunk(h, aResourceImages);
    CloseHandle(h);
    CORE_CompressFile(fileName, file);
    DeleteFileA(fileName);
    wsprintfA(NewFileName, g_eventText[1]);
    VAPI *msgIface = m_slots[0].iface;
    if (msgIface)
    {
        CORE_ApiTable(msgIface)->event(msgIface, 14, msgIface->v42(aMessageTermina_3, 0), 0, aS_15,
                                       (dword)strlen(NewFileName) + 1, NewFileName);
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
    strcpy(fileName, aResourceSavesT_0);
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
    CORE_PLAYER_HEADER *lpBuffer = (CORE_PLAYER_HEADER *)malloc(totalSize);
    if (!lpBuffer)
    {
        CloseHandle(h);
        return 0;
    }
    for (int headerIndex = 0; headerIndex < m_playerCount; ++headerIndex)
    {
        ReadFile(h, &lpBuffer[headerIndex].pointer, 4, &read, 0);
        ReadFile(h, lpBuffer[headerIndex].name, 0x20, &read, 0);
    }
    m_players = (CORE_PLAYER **)malloc(4 * m_playerCount);
    if (!m_players)
    {
        free(lpBuffer);
        CloseHandle(h);
        return 0;
    }
    CORE_PLAYER_SAVE *recBuf = 0;
    for (int playerIndex = 0; playerIndex < m_playerCount; ++playerIndex)
    {
        CORE_PLAYER *p = new CORE_PLAYER;
        m_players[playerIndex] = p;
        if (!p)
        {
            free(lpBuffer);
            CloseHandle(h);
            return 0;
        }
        dword size = 0;
        ReadFile(h, &size, 4, &read, 0);
        if (!recBuf)
        {
            recBuf = (CORE_PLAYER_SAVE *)malloc(size);
            if (!recBuf)
            {
                free(lpBuffer);
                CloseHandle(h);
                return 0;
            }
        }
        ReadFile(h, recBuf, size, &read, 0);
        p->LoadFromBuffer(recBuf);
        if (p->m_profile.isPlayer == 1)
        {
            m_selectedPlayer = playerIndex;
            g_action.SetData(p, m_players, m_playerCount, (int)m_audio);
            CORE_ENV *env = (CORE_ENV *)m_api->v31();
            if (env)
                env->flags = p->m_block.flags;
        }
        p->SetNameTables(&g_goodsNames[0][0], &g_itemNames[0][0]);
        p->m_pMarqueStates = &g_marqueStates[0];
        p->m_pNationCount = &g_nationTable.count;
    }
    if (recBuf)
        free(recBuf);
    if (m_selectedPlayer >= 0)
    {
        CORE_PLAYER *sel = m_players[m_selectedPlayer];
        for (int childIndex = 1; childIndex < 8; ++childIndex)
        {
            CORE_PLAYER *old = sel->m_children[childIndex];
            if (!old)
                continue;
            int idx = -1;
            for (int headerIndex = 0; headerIndex < m_playerCount; ++headerIndex)
            {
                if (lpBuffer[headerIndex].pointer == old)
                {
                    idx = FindPlayerIndexByName(m_players, m_playerCount, lpBuffer[headerIndex].name);
                    break;
                }
            }
            if (idx >= 0)
                sel->m_children[childIndex] = m_players[idx];
        }
        for (int slotIndex = 0; slotIndex < 6; ++slotIndex)
        {
            CORE_PLAYER *old = sel->m_slots[slotIndex];
            if (!old)
                continue;
            int idx = -1;
            for (int headerIndex = 0; headerIndex < m_playerCount; ++headerIndex)
            {
                if (lpBuffer[headerIndex].pointer == old)
                {
                    idx = FindPlayerIndexByName(m_players, m_playerCount, lpBuffer[headerIndex].name);
                    break;
                }
            }
            if (idx >= 0)
                sel->m_slots[slotIndex] = m_players[idx];
        }
    }
    free(lpBuffer);
    int dialogCount = 0;
    ReadFile(h, &dialogCount, 4, &read, 0);
    for (int dialogIndex = 0; dialogIndex < dialogCount; ++dialogIndex)
    {
        char nameBuf[260];
        dword size = 0;
        ReadFile(h, nameBuf, 0x104, &read, 0);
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
            wsprintfA(ExistingFileName, aResourceQuests_5, nameBuf);
            HANDLE qf = CreateFileA(ExistingFileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
            if (qf != (HANDLE)-1)
            {
                WriteFile(qf, buf, size, &read, 0);
                CloseHandle(qf);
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
        char nameBuf[260];
        int recIndex = 0;
        ReadFile(h, nameBuf, 0x104, &read, 0);
        ReadFile(h, &recIndex, 4, &read, 0);
        LoadQuest(nameBuf, 0);
        for (int i = 0; i < m_scriptCount; ++i)
        {
            if (!_strcmpi(m_scripts[i]->m_fileName, nameBuf))
            {
                m_scripts[i]->LoadRecord(recIndex);
                break;
            }
        }
    }
    ReadFile(h, g_marqueStates, 0x14, &read, 0);
    ReadFile(h, &g_nationTable, 0xC504, &read, 0);
    dword chunkCount = 0;
    ReadFile(h, &chunkCount, 4, &read, 0);
    for (dword k = 0; k < chunkCount; ++k)
        CORE_ReadChunk(h);
    byte marker = 0;
    ReadFile(h, &marker, 1, &read, 0);
    for (int charIndex = 0; charIndex < g_coreTable.count; ++charIndex)
    {
        CORE_CHAR_RECORD *rec = &g_coreTable.chars[charIndex];
        if (rec->player && rec->active)
            delete rec->player;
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
            CORE_TOWN_RECORD *rec = &g_townRecords[j];
            ReadFile(h, &rec->active, 4, &read, 0);
            if (rec->active)
            {
                char nameBuf[32];
                ReadFile(h, nameBuf, 0x20, &read, 0);
                int idx = FindPlayerIndexByName(m_players, m_playerCount, nameBuf);
                if (idx >= 0)
                {
                    rec->player = m_players[idx];
                    rec->index = idx;
                }
                ReadFile(h, rec->data, 0x10, &read, 0);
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
            CORE_CHAR_RECORD *rec = &g_coreTable.chars[j];
            ReadFile(h, &rec->unk_0C, 4, &read, 0);
            ReadFile(h, rec->data, 0xD8, &read, 0);
            dword size = 0;
            ReadFile(h, &size, 4, &read, 0);
            if (size)
            {
                rec->active = 1;
                rec->player = new CORE_PLAYER;
                if (!rec->player)
                {
                    CloseHandle(h);
                    return 0;
                }
                CORE_PLAYER_SAVE *buf = (CORE_PLAYER_SAVE *)malloc(size);
                ReadFile(h, buf, size, &read, 0);
                rec->player->LoadFromBuffer(buf);
                free(buf);
            }
            else
            {
                rec->active = 0;
                char nameBuf[32];
                ReadFile(h, nameBuf, 0x20, &read, 0);
                rec->player = FindPlayerByNamePtr(m_players, m_playerCount, nameBuf);
            }
        }
        ReadFile(h, &g_coreTable.world, 0x61, &read, 0);
        g_coreTable.flag = 0;
        dword got = 0;
        if (ReadFile(h, g_coreTable.coordData, 0x280, &got, 0) && got)
            g_coreTable.flag = 1;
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
            strcpy(m_menuName, aSeaSector);
            strcpy(m_subName, g_defaultSubName);
            if (!_strcmpi(m_menuName, aCinema_1))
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
            strcpy(m_menuName, aLandSector);
            strcpy(m_subName, g_defaultSubName);
            if (!_strcmpi(m_menuName, aCinema_1))
            {
                unk_988 = 0;
                m_forceInterfaceReload = 1;
                m_cinemaMenu = 1;
            }
            break;
        case 8:
            m_questCheckPending = 1;
            m_state = 0;
            strcpy(m_menuName, aBoarding);
            strcpy(m_subName, g_defaultSubName);
            if (!_strcmpi(m_menuName, aCinema_1))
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
    char FileName2[256];
    char Buffer[256];
    char name[256];
    if (loc->type)
    {
        strcpy(name, loc->name);
        int len = (int)strlen(name);
        if (len > 0 && name[len - 1] == '_')
            name[len - 1] = 0;
        wsprintfA(Buffer, aS_16, name);
        CORE_ENV *env = (CORE_ENV *)m_api->v31();
        if (env)
        {
            wsprintfA(FileName2, aResourceTextsS_1, env->lang, Buffer);
            HANDLE f = CreateFileA(FileName2, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
            if (f != (HANDLE)-1)
            {
                dword got;
                int size = (int)GetFileSize(f, 0);
                dword len2 = (dword)size;
                if (size != -1)
                {
                    if (size >= 250)
                        len2 = 250;
                    ReadFile(f, Buffer, len2, &got, 0);
                    Buffer[len2] = 0;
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
                return (dword)wsprintfA(out, aS_17, Buffer);
            case 2:
                strcpy(FileName2, g_eventText[21]);
                return (dword)wsprintfA(out, "%s, %s", Buffer, FileName2);
            case 3:
                strcpy(FileName2, g_eventText[22]);
                return (dword)wsprintfA(out, "%s, %s", Buffer, FileName2);
            case 4:
                strcpy(FileName2, g_eventText[23]);
                return (dword)wsprintfA(out, "%s, %s", Buffer, FileName2);
            case 5:
                strcpy(FileName2, g_eventText[24]);
                return (dword)wsprintfA(out, "%s, %s", Buffer, FileName2);
            case 6:
                strcpy(FileName2, g_eventText[25]);
                return (dword)wsprintfA(out, "%s, %s", Buffer, FileName2);
            case 8:
                strcpy(FileName2, g_eventText[26]);
                return (dword)wsprintfA(out, "%s, %s", Buffer, FileName2);
            default:
                return (dword)wsprintfA(out, aUnknownLocatio);
        }
    }
    dword n = (dword)strlen(aVacuum) + 1;
    memcpy(out, aVacuum, n);
    return n;
}

// ---------------------------------------------------------------------------
// 0x1000C690: SetPause.
// ---------------------------------------------------------------------------

int LCORE::SetPause(int pause)
{
    if (pause)
    {
        m_paused = 1;
        m_fadeLevel = 0.0f;
        wsprintfA(NewFileName, g_eventText[2]);
        VAPI *iface = m_slots[0].iface;
        if (iface)
        {
            CORE_ApiTable(iface)->event(iface, 14, iface->v42(aMessageTermina_4, 0), 0, aS_18,
                                        (dword)strlen(NewFileName) + 1, NewFileName);
        }
        m_api->v33(m_fadeLevel, 0);
        if (m_selectedPlayer >= 0 && m_players[m_selectedPlayer])
            m_players[m_selectedPlayer]->m_stateFlags |= 0x80;
    }
    else
    {
        wsprintfA(NewFileName, g_eventText[3]);
        VAPI *iface = m_slots[0].iface;
        if (iface)
        {
            CORE_ApiTable(iface)->event(iface, 14, iface->v42(aMessageTermina_5, 0), 0, aS_19,
                                        (dword)strlen(NewFileName) + 1, NewFileName);
        }
        m_fadeLevel = 1.0f;
        m_paused = 0;
        m_api->v33(m_fadeLevel, 0);
        if (m_selectedPlayer >= 0 && m_players[m_selectedPlayer])
            m_players[m_selectedPlayer]->m_stateFlags &= ~0x80;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0x1000C810: UpdateLoadingScreen - find a CD-ROM drive with seadogs.dat.
// ---------------------------------------------------------------------------

int LCORE::UpdateLoadingScreen()
{
    m_cdPresent = 0;
    m_api->v30(2);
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
            memcpy(end, aSeadogsDat, sizeof(aSeadogsDat));
            HANDLE h = CreateFileA(path, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
            m_api->v30(4);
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

int LCORE::SaveAuto()
{
    unk_994 = 0;
    CORE_ENV *env = (CORE_ENV *)m_api->v31();
    if (!env)
        return 0;
    if (!(env->flags & 0x20) || m_mode)
        return 0;
    if (!strlen(m_slots[0].name))
        return 0;
    if (m_slots[0].iface->v42(aDialogTerminal_4, 0) > 0)
        return 0;
    m_api->v52(m_slots[1].handle);
    int h = m_api->v51(0);
    m_slots[1].handle = h;
    if (h > 0)
    {
        m_slots[1].iface = (VAPI *)m_api->v60(h);
        strcpy(m_slots[1].name, aEmpty_1);
    }
    SaveGame(aResourceSavesA);
    int screen[2];
    m_api->v29(screen);
    int rcFull[4];
    rcFull[0] = 0;
    rcFull[2] = screen[0];
    rcFull[1] = 0;
    rcFull[3] = screen[1];
    if (m_screenTexture >= 0)
    {
        m_renderer->ReleaseSprite(m_screenTexture);
        m_screenTexture = -1;
    }
    m_screenTexture = m_renderer->CreateSprite((RECT *)rcFull);
    if (m_screenTexture >= 0)
        m_renderer->DrawSpriteBlend(0, -2, m_screenTexture, (RECT *)rcFull, (RECT *)rcFull, 0);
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
        m_renderer->SaveScreenTga(tex, aResourceSavesA_0);
        return m_renderer->ReleaseSprite(tex);
    }
    return 0;
}
