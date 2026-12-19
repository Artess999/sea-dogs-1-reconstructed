#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"
#include "log.h"

// ---------------------------------------------------------------------------
// 0x1000AEB0: CORE_WriteChunk - write a named file chunk to a save file.
// ---------------------------------------------------------------------------

int __stdcall CORE_WriteChunk(HANDLE hFile, const char * lpFileName)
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
    void * buf = malloc(fileSize);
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
    void * buf = malloc(fileSize);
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

int __stdcall CORE_CompressFile(const char * lpFileName, const char * outName)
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
    char * buf = (char *)malloc(size);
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
        char * p = buf + pos;
        do
        {
            if (p[k] == p[k + 1])
                break;
            ++k;
            ++litCount;
        }
        while (k < 126);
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

int __stdcall CORE_DecompressFile(const char * lpFileName, const char * outName)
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
    byte * buf = (byte *)malloc(size);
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
    dword outSize = *(dword *)buf;
    byte * out = (byte *)malloc(outSize + 16);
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
    wsprintfA(ExistingFileName, "RESOURCE\\DIALOGS\\%s", findData.cFileName);
    CORE_WriteChunk(hFile, ExistingFileName);
    while (FindNextFileA(ff2, &findData))
    {
        wsprintfA(ExistingFileName, "RESOURCE\\DIALOGS\\%s",
                  findData.cFileName);
        CORE_WriteChunk(hFile, ExistingFileName);
    }
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1000BF90: FindPlayerByLocation.
// ---------------------------------------------------------------------------

CORE_PLAYER * LCORE::FindPlayerByLocation(CORE_LOCATION * loc)
{
    int v3 = 0;
    if (m_playerCount <= 0)
        return 0;
    for (;;)
    {
        CORE_PLAYER * v4 = m_players[v3];
        if (v4->m_profile.isPlayer != 1)
        {
            int v5 = v4->m_profile.location.type;
            if (v5)
            {
                if (loc->type == v5 &&
                    !_strcmpi(loc->name, v4->m_profile.location.name))
                    break;
            }
        }
        if (++v3 >= m_playerCount)
            return 0;
    }
    return m_players[v3];
}

// ---------------------------------------------------------------------------
// 0x10009FF0: RestoreGameState.
// ---------------------------------------------------------------------------

int LCORE::RestoreGameState()
{
    CORE_IDF idf;
    m_timer990 = 0;
    unk_32C = 0;
    DeleteFileA(FileName);
    dword_1001F670 = 0;
    dword_1001F678 = 0;
    dword_1001F674 = 2;
    dword_1001F67C = 2;
    dword_1001F680 = 1;
    WIN32_FIND_DATAA findData;
    wsprintfA(ExistingFileName, aResourceIniDia);
    HANDLE ff = FindFirstFileA(ExistingFileName, &findData);
    if (ff != (HANDLE)-1)
    {
        wsprintfA(ExistingFileName, "RESOURCE\\INI\\DIALOGS\\%s",
                  findData.cFileName);
        wsprintfA(NewFileName, "RESOURCE\\DIALOGS\\%s", findData.cFileName);
        CopyFileA(ExistingFileName, NewFileName, 0);
        while (FindNextFileA(ff, &findData))
        {
            wsprintfA(ExistingFileName, "RESOURCE\\INI\\DIALOGS\\%s",
                      findData.cFileName);
            wsprintfA(NewFileName, "RESOURCE\\DIALOGS\\%s",
                      findData.cFileName);
            CopyFileA(ExistingFileName, NewFileName, 0);
        }
        FindClose(ff);
    }
    ClearGameData();
    m_prevLocation.type = 0;
    if (m_buf73C)
    {
        free(m_buf73C);
        m_buf73C = 0;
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
        const char * name = idf.GetField(i, aName_5);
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
        m_startup748 = 1;
        m_state = 0;
        if (aSeaSector)
        {
            strcpy(m_menuName, aSeaSector);
            strcpy(m_subName, byte_1002F8A8);
            if (!_strcmpi(m_menuName, aCinema_1))
            {
                m_var970 = 1;
                m_var97C = 1;
                m_var988 = 0;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        m_startup748 = 1;
        m_state = 0;
        if (aLandSector)
        {
            strcpy(m_menuName, aLandSector);
            strcpy(m_subName, byte_1002F8A8);
            if (!_strcmpi(m_menuName, aCinema_1))
            {
                m_var970 = 1;
                m_var97C = 1;
                m_var988 = 0;
            }
        }
        break;
    case 8:
        m_startup748 = 1;
        m_state = 0;
        if (aBoarding)
        {
            strcpy(m_menuName, aBoarding);
            strcpy(m_subName, byte_1002F8A8);
            if (!_strcmpi(m_menuName, aCinema_1))
            {
                m_var970 = 1;
                m_var97C = 1;
                m_var988 = 0;
            }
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

int LCORE::SaveGame(const char * file)
{
    if (m_selectedPlayer >= 0)
    {
        CORE_ENV * env = m_api->s31();
        if (env && m_players[m_selectedPlayer])
            m_players[m_selectedPlayer]->m_block.flags = env->flags;
    }
    char fileName[24];
    strcpy(fileName, "resource\\saves\\temp.dat");
    HANDLE h = CreateFileA(fileName, 0x40000000u, 1u, 0, 2u, 0x80u, 0);
    if (h == (HANDLE)-1)
        return 0;
    dword written = 0;
    CORE_LOCATION prev = m_prevLocation;
    int prevLen = (int)strlen(prev.name) + 1;
    memset(prev.name + prevLen - 1, 0, 64 - (prevLen - 1));
    WriteFile(h, &prev, 0x48, &written, 0);
    WriteFile(h, &m_playerCount, 4, &written, 0);
    for (int i = 0; i < m_playerCount; ++i)
    {
        CORE_PLAYER * p = m_players[i];
        WriteFile(h, &p, 4, &written, 0);
        int len = (int)strlen(p->m_profile.name) + 1;
        memset(&p->m_profile.name[len - 1], 0, 32 - (len - 1));
        WriteFile(h, p->m_profile.name, 0x20, &written, 0);
    }
    for (int jp = 0; jp < m_playerCount; ++jp)
    {
        dword size = 0;
        void * buf = m_players[jp]->SaveToBuffer(&size);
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
    for (int jq = 0; jq < count; ++jq)
    {
        if (jq == 0)
            hFind = FindFirstFileA(ExistingFileName, &findData);
        else
            FindNextFileA(hFind, &findData);
        wsprintfA(ExistingFileName, "RESOURCE\\QUESTS\\%s",
                  findData.cFileName);
        HANDLE qf = CreateFileA(ExistingFileName, 0x80000000u, 1u, 0, 3u,
                                0x80u, 0);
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
            void * qbuf = malloc(qsize);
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
    for (int js = 0; js < m_scriptCount; ++js)
    {
        CORE_SCRIPT * s = m_scripts[js];
        int len = (int)strlen(s->m_fileName) + 1;
        memset(&s->m_fileName[len - 1], 0, 260 - (len - 1));
        WriteFile(h, s->m_fileName, 0x104, &written, 0);
        WriteFile(h, &s->m_currentRecord, 4, &written, 0);
    }
    WriteFile(h, g_flagBlock, 0x14, &written, 0);
    WriteFile(h, &g_nationTable, 0xC504, &written, 0);
    SaveDialogFiles(h);
    CORE_API * iface = m_slots[0].iface;
    byte marker = (byte)m_slots[0].name[0];
    WriteFile(h, &marker, 1, &written, 0);
    if (marker != 'l')
    {
        int count = 0;
        if (marker == 's' && iface && iface->s42(aShip_0, 0) >= 0)
        {
            do
                ++count;
            while (iface->s43() > 0);
            g_coreTable.count = count;
            WriteFile(h, &count, 4, &written, 0);
            for (int j = 0; j < count; ++j)
            {
                int hnd;
                if (j)
                    hnd = iface->s43();
                else
                    hnd = iface->s42(aShip_1, 0);
                int valid = 0;
                int block[54];
                memset(block, 0, sizeof(block));
                CORE_UI_NODE * node =
                    (CORE_UI_NODE *)iface->s40(hnd);
                if (node)
                {
                    valid = 1;
                    memcpy(block, node->data, sizeof(block));
                }
                WriteFile(h, &valid, 4, &written, 0);
                WriteFile(h, block, 0xD8, &written, 0);
                CORE_PLAYER * player = 0;
                if (m_slots[0].iface)
                {
                    CORE_UI_NODE * n =
                        (CORE_UI_NODE *)m_slots[0].iface->s40(hnd);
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
                    void * buf = player ? player->SaveToBuffer(&size) : 0;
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
            CORE_WORLD_STATE * ws = (CORE_WORLD_STATE *)iface->s75(0);
            if (ws)
                memcpy(world, ws, sizeof(world));
            WriteFile(h, world, 0x61, &written, 0);
            int ch = iface->s42(aCoordinator_0, 0);
            if (ch)
            {
                CORE_UI_NODE * cn = (CORE_UI_NODE *)iface->s40(ch);
                if (cn)
                {
                    void * data = cn->vtable->getData(cn);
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
        if (iface && iface->s42(aMan, 0) >= 0)
        {
            count = 1;
            if (iface->s42(aZombi, 0) > 0)
            {
                do
                    ++count;
                while (iface->s43() > 0);
            }
            int zombieEnd = count;
            int k = iface->s42(aDrunkard, 0);
            while (k > 0)
            {
                ++count;
                k = iface->s43();
            }
            g_coreTable.count = count;
            WriteFile(h, &count, 4, &written, 0);
            for (int j = 0; j < count; ++j)
            {
                int hnd;
                if (j == 0)
                    hnd = iface->s42(aMan_0, 0);
                else if (j == 1)
                    hnd = iface->s42(aZombi_0, 0);
                else if (j < zombieEnd)
                    hnd = iface->s43();
                else if (j == zombieEnd)
                    hnd = iface->s42(aDrunkard_0, 0);
                else
                    hnd = iface->s43();
                int valid = 0;
                CORE_UI_NODE * node =
                    (CORE_UI_NODE *)iface->s40(hnd);
                CORE_PLAYER * player = 0;
                if (m_slots[0].iface)
                {
                    CORE_UI_NODE * n =
                        (CORE_UI_NODE *)m_slots[0].iface->s40(hnd);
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
            CORE_WORLD_STATE * ws = (CORE_WORLD_STATE *)iface->s75(0);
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
    if (m_slots[0].iface)
    {
        int hnd = ((CORE_API_CALL *)(m_slots[0].iface))->S42_6(
            aMessageTermina_3, 0, 0, aS_15,
            (dword)strlen(NewFileName) + 1, NewFileName);
        CORE_ApiDispatch(m_slots[0].iface)->table->event(
            m_slots[0].iface, 14, hnd);
    }
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1000B0F0: LoadGame.
// ---------------------------------------------------------------------------

static CORE_PLAYER * FindPlayerByNamePtr(CORE_PLAYER ** players, int count,
                                         const char * name)
{
    for (int i = 0; i < count; ++i)
    {
        if (players[i] && !strcmp(players[i]->m_profile.name, name))
            return players[i];
    }
    return 0;
}

static int FindPlayerIndexByName(CORE_PLAYER ** players, int count,
                                 const char * name)
{
    for (int i = 0; i < count; ++i)
    {
        if (players[i] && !strcmp(players[i]->m_profile.name, name))
            return i;
    }
    return -1;
}

int LCORE::LoadGame(const char * file)
{
    char fileName[24];
    strcpy(fileName, "resource\\saves\\temp.dat");
    m_timer990 = 0;
    m_var97C = 0;
    CORE_DecompressFile(file, fileName);
    HANDLE h = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    if (h == (HANDLE)-1)
        return 0;
    ClearGameData();
    dword read = 0;
    ReadFile(h, &m_prevLocation, 0x48, &read, 0);
    ReadFile(h, &m_playerCount, 4, &read, 0);
    int totalSize = 36 * m_playerCount;
    void * lpBuffer = malloc(totalSize);
    if (!lpBuffer)
    {
        CloseHandle(h);
        return 0;
    }
    for (int i0 = 0; i0 < m_playerCount; ++i0)
    {
        byte * e = (byte *)lpBuffer + 36 * i0;
        ReadFile(h, e, 4, &read, 0);
        ReadFile(h, e + 4, 0x20, &read, 0);
    }
    m_players = (CORE_PLAYER **)malloc(4 * m_playerCount);
    if (!m_players)
    {
        free(lpBuffer);
        CloseHandle(h);
        return 0;
    }
    void * recBuf = 0;
    for (int i1 = 0; i1 < m_playerCount; ++i1)
    {
        CORE_PLAYER * p = new CORE_PLAYER;
        m_players[i1] = p;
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
            recBuf = malloc(size);
            if (!recBuf)
            {
                free(lpBuffer);
                CloseHandle(h);
                return 0;
            }
        }
        ReadFile(h, recBuf, size, &read, 0);
        p->LoadFromBuffer((dword *)recBuf);
        if (p->m_profile.isPlayer == 1)
        {
            m_selectedPlayer = i1;
            g_action.SetData(p, m_players, m_playerCount, (int)m_audio);
            CORE_ENV * env = m_api->s31();
            if (env)
                env->flags = p->m_block.flags;
        }
        p->SetNameTables(&g_goodsNames[0][0], &g_itemNames[0][0]);
        p->m_pFlags = &dword_1001F670;
        p->m_pNationCount = &dword_10022FA8;
    }
    if (recBuf)
        free(recBuf);
    if (m_selectedPlayer >= 0)
    {
        CORE_PLAYER * sel = m_players[m_selectedPlayer];
        for (int i2 = 1; i2 < 8; ++i2)
        {
            CORE_PLAYER * old = sel->m_children[i2];
            if (!old)
                continue;
            int idx = -1;
            for (int k = 0; k < m_playerCount; ++k)
            {
                byte * e = (byte *)lpBuffer + 36 * k;
                if (*(CORE_PLAYER **)e == old)
                {
                    const char * nm = (const char *)(e + 4);
                    idx = FindPlayerIndexByName(m_players, m_playerCount, nm);
                    break;
                }
            }
            if (idx >= 0)
                sel->m_children[i2] = m_players[idx];
        }
        for (int i3 = 0; i3 < 6; ++i3)
        {
            CORE_PLAYER * old = sel->m_slots[i3];
            if (!old)
                continue;
            int idx = -1;
            for (int k = 0; k < m_playerCount; ++k)
            {
                byte * e = (byte *)lpBuffer + 36 * k;
                if (*(CORE_PLAYER **)e == old)
                {
                    const char * nm = (const char *)(e + 4);
                    idx = FindPlayerIndexByName(m_players, m_playerCount, nm);
                    break;
                }
            }
            if (idx >= 0)
                sel->m_slots[i3] = m_players[idx];
        }
    }
    free(lpBuffer);
    int dialogCount = 0;
    ReadFile(h, &dialogCount, 4, &read, 0);
    for (int j0 = 0; j0 < dialogCount; ++j0)
    {
        char nameBuf[260];
        dword size = 0;
        ReadFile(h, nameBuf, 0x104, &read, 0);
        ReadFile(h, &size, 4, &read, 0);
        if ((int)size > 0)
        {
            void * buf = malloc(size);
            if (!buf)
            {
                CloseHandle(h);
                return 0;
            }
            ReadFile(h, buf, size, &read, 0);
            wsprintfA(ExistingFileName, "RESOURCE\\QUESTS\\%s", nameBuf);
            HANDLE qf = CreateFileA(ExistingFileName, 0x40000000u, 1u, 0, 2u,
                                    0x80u, 0);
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
    for (int j1 = 0; j1 < scriptCount; ++j1)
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
    ReadFile(h, g_flagBlock, 0x14, &read, 0);
    ReadFile(h, &g_nationTable, 0xC504, &read, 0);
    dword chunkCount = 0;
    ReadFile(h, &chunkCount, 4, &read, 0);
    for (dword k = 0; k < chunkCount; ++k)
        CORE_ReadChunk(h);
    byte marker = 0;
    ReadFile(h, &marker, 1, &read, 0);
    for (int i4 = 0; i4 < g_coreTable.count; ++i4)
    {
        CORE_CHAR_RECORD * rec = &g_coreTable.chars[i4];
        if (rec->player && rec->active)
            delete rec->player;
    }
    memset(&g_coreTable, 0, 0x1FF0);
    if (marker == 'l')
    {
        m_flag964 = 1;
        dword count = 0;
        ReadFile(h, &count, 4, &read, 0);
        if (count >= 32)
        {
            CloseHandle(h);
            return 0;
        }
        dword_1002F4B0 = (int)count;
        for (dword j = 0; j < count; ++j)
        {
            CORE_TOWN_RECORD * rec = &g_townRecords[j];
            ReadFile(h, &rec->active, 4, &read, 0);
            if (rec->active)
            {
                char nameBuf[32];
                ReadFile(h, nameBuf, 0x20, &read, 0);
                int idx = FindPlayerIndexByName(m_players, m_playerCount,
                                                nameBuf);
                if (idx >= 0)
                {
                    rec->player = m_players[idx];
                    rec->index = idx;
                }
                ReadFile(h, rec->data, 0x10, &read, 0);
            }
        }
        ReadFile(h, &unk_1002F834, 0x61, &read, 0);
    }
    else if (marker == 's')
    {
        m_flag960 = 1;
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
            CORE_CHAR_RECORD * rec = &g_coreTable.chars[j];
            ReadFile(h, &rec->field_0C, 4, &read, 0);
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
                void * buf = malloc(size);
                ReadFile(h, buf, size, &read, 0);
                rec->player->LoadFromBuffer((dword *)buf);
                free(buf);
            }
            else
            {
                rec->active = 0;
                char nameBuf[32];
                ReadFile(h, nameBuf, 0x20, &read, 0);
                rec->player = FindPlayerByNamePtr(m_players, m_playerCount,
                                                  nameBuf);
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
        dword dummy = 0;
        ReadFile(h, &dummy, 4, &read, 0);
    }
    CORE_ReadChunk(h);
    CORE_ReadChunk(h);
    CloseHandle(h);
    if (m_selectedPlayer >= 0)
        m_location = m_players[m_selectedPlayer]->m_profile.location;
    switch (m_location.type)
    {
    case 1:
        m_startup748 = 1;
        m_state = 0;
        if (aSeaSector)
        {
            strcpy(m_menuName, aSeaSector);
            strcpy(m_subName, byte_1002F8A8);
            if (!_strcmpi(m_menuName, aCinema_1))
            {
                m_var988 = 0;
                m_var970 = 1;
                m_var97C = 1;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        m_startup748 = 1;
        m_state = 0;
        if (aLandSector)
        {
            strcpy(m_menuName, aLandSector);
            strcpy(m_subName, byte_1002F8A8);
            if (!_strcmpi(m_menuName, aCinema_1))
            {
                m_var988 = 0;
                m_var970 = 1;
                m_var97C = 1;
            }
        }
        break;
    case 8:
        m_startup748 = 1;
        m_state = 0;
        if (aBoarding)
        {
            strcpy(m_menuName, aBoarding);
            strcpy(m_subName, byte_1002F8A8);
            if (!_strcmpi(m_menuName, aCinema_1))
            {
                m_var988 = 0;
                m_var970 = 1;
                m_var97C = 1;
            }
        }
        break;
    default:
        break;
    }
    DeleteFileA(fileName);
    unk_32C = 0;
    m_var970 = 1;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x1000C420: GetLocationText.
// ---------------------------------------------------------------------------

dword LCORE::GetLocationText(CORE_LOCATION * loc, char * out)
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
        wsprintfA(Buffer, "%s", name);
        CORE_ENV * env = m_api->s31();
        if (env)
        {
            wsprintfA(FileName2,
                      "resource\\texts\\%s\\goods\\islands\\%s.nme",
                      env->lang, Buffer);
            HANDLE f = CreateFileA(FileName2, 0x80000000u, 1u, 0, 3u,
                                   0x80u, 0);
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
            return (dword)wsprintfA(out, "%s", Buffer);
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
        m_block978 = 1;
        m_fade96C = 0.0f;
        wsprintfA(NewFileName, g_eventText[2]);
        CORE_API * iface = m_slots[0].iface;
        if (iface)
        {
            int hnd = ((CORE_API_CALL *)(iface))->S42_6(aMessageTermina_4, 0, 0, aS_18,
                                 (dword)strlen(NewFileName) + 1, NewFileName);
            CORE_ApiDispatch(iface)->table->event(iface, 14, hnd);
        }
        m_api->s33(m_fade96C, 0);
        if (m_selectedPlayer >= 0 && m_players[m_selectedPlayer])
            m_players[m_selectedPlayer]->m_stateFlags |= 0x80;
    }
    else
    {
        wsprintfA(NewFileName, g_eventText[3]);
        CORE_API * iface = m_slots[0].iface;
        if (iface)
        {
            int hnd = ((CORE_API_CALL *)(iface))->S42_6(aMessageTermina_5, 0, 0, aS_19,
                                 (dword)strlen(NewFileName) + 1, NewFileName);
            CORE_ApiDispatch(iface)->table->event(iface, 14, hnd);
        }
        m_fade96C = 1.0f;
        m_block978 = 0;
        m_api->s33(m_fade96C, 0);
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
    m_flag98C = 0;
    m_api->s30(2);
    char driveBuf[256];
    int len = (int)GetLogicalDriveStringsA(0x100, driveBuf);
    int pos = 0;
    while (pos < len)
    {
        if (!driveBuf[pos])
        {
            ++pos;
            continue;
        }
        if (GetDriveTypeA(&driveBuf[pos]) == 3)
        {
            char path[256];
            strcpy(path, &driveBuf[pos]);
            strcat(path, aSeadogsDat);
            HANDLE h = CreateFileA(path, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
            m_api->s30(4);
            m_flag98C = 1;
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
    m_var994 = 0;
    CORE_ENV * env = m_api->s31();
    if (!env)
        return 0;
    if (!(env->flags & 0x20) || m_mode)
        return 0;
    if (!strlen(m_slots[0].name))
        return 0;
    if (m_slots[0].iface->s42(aDialogTerminal_4, 0) > 0)
        return 0;
    m_api->s52(m_slots[1].handle);
    int h = m_api->s51(0);
    m_slots[1].handle = h;
    if (h > 0)
    {
        m_slots[1].iface = (CORE_API *)m_api->s60(h);
        strcpy(m_slots[1].name, aEmpty_1);
    }
    SaveGame(aResourceSavesA);
    int screen[2];
    m_api->s29(screen);
    int rcFull[4];
    rcFull[0] = 0;
    rcFull[2] = screen[0];
    rcFull[1] = 0;
    rcFull[3] = screen[1];
    if (m_texture74C >= 0)
    {
        m_renderer->r20(m_texture74C);
        m_texture74C = -1;
    }
    m_texture74C = m_renderer->r08((RECT *)rcFull);
    if (m_texture74C >= 0)
        m_renderer->r14(0, -2, m_texture74C, (RECT *)rcFull,
                        (RECT *)rcFull, 0);
    if (m_texture74C >= 0)
    {
        RECT rc;
        rc.left = 0;
        rc.top = 0;
        rc.right = 116;
        rc.bottom = 89;
        int tex = m_renderer->r08(&rc);
        RECT uv;
        m_renderer->r1C(m_texture74C, &uv);
        m_renderer->r14(0, tex, m_texture74C, &rc, &uv, 0);
        m_renderer->r3C(tex, aResourceSavesA_0);
        return m_renderer->r20(tex);
    }
    return 0;
}
