#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"
#include "log.h"

// ---------------------------------------------------------------------------
// 0x10003AA0 . 0x10003D80: factory, constructor, destructor, Init.
// ---------------------------------------------------------------------------

LCORE::LCORE()
{
    m_selectedPlayer = -1;
    m_state = -1;
    m_field328 = -1;
    memset(&g_coreTable, 0, 0x1FF0);
    m_playerCount = 0;
    m_players = 0;
    m_2E8 = 0;
    m_buf73C = 0;
    m_bufSize740 = 0;
    m_scriptCount = 0;
    unk_32C = 0;
    unk_330 = 0;
    m_startup748 = 0;
    m_flag960 = 0;
    m_flag964 = 0;
    m_block968 = 0;
    unk_334 = 0;
    m_var970 = 0;
    m_block978 = 0;
    m_var980 = 0;
    dword_1002F898 = 0;
    m_var994 = 0;
    m_flag98C = 1;
}

LCORE::~LCORE()
{
    if (m_players)
    {
        for (int i = 0; i < m_playerCount; ++i)
        {
            CORE_PLAYER *p = m_players[i];
            if (p)
                delete p;
        }
        free(m_players);
        m_players = 0;
    }
    if (m_buf73C)
    {
        free(m_buf73C);
        m_buf73C = 0;
    }
    if (m_scriptCount > 0)
    {
        for (int i = 0; i < m_scriptCount; ++i)
        {
            CORE_SCRIPT *s = m_scripts[i];
            if (s)
            {
                s->FreeBuffer();
                operator delete(s);
            }
        }
        m_scriptCount = 0;
    }
    if (m_texture74C >= 0)
    {
        m_renderer->r20(m_texture74C);
        m_texture74C = -1;
    }
    for (int i = 0; i < 3; ++i)
    {
        if (dword_10022610[i] >= 0)
            m_renderer->r20(dword_10022610[i]);
    }
}

__declspec(dllexport) Entity *CreateEntity(char *)
{
    return new LCORE;
}

dword LCORE::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;
    dword_1002050C = (LOG *)m_api->v12();
    try
    {
        m_service1 = (CORE_SERVICE1 *)m_api->v59(-1, 2);
        if (!m_service1)
            return 0;
        m_renderer = (CORE_RENDER *)m_api->v59(-1, 1);
        if (!m_renderer)
            return 0;
        m_audio = (CORE_AUDIO *)m_api->v59(-1, 3);
        if (!m_audio)
            return 0;
        m_service4 = m_api->v59(-1, 4);
        if (!m_service4)
            return 0;
        m_timer990 = 0;
        for (int i = 0; i < 3; ++i)
        {
            wsprintfA(NewFileName, aLoadingDTga, i);
            dword_10022610[i] = m_renderer->r0C(NewFileName);
        }
        m_fade96C = 1.0f;
        m_var984 = 0;
        m_var988 = 1;
        m_var97C = 0;
        m_ready = 1;
        m_api->v30(2);
        m_texture74C = -1;
        dword_1001F670 = 0;
        dword_1001F678 = 0;
        dword_1001F674 = 2;
        dword_1001F67C = 2;
        dword_1001F680 = 1;
        m_var974 = 1;
        for (int j = 0; j < 3; ++j)
        {
            int handle = m_api->v51(0);
            m_slots[j].handle = handle;
            if (handle < 0)
                return 0;
            VAPI *iface = (VAPI *)m_api->v60(handle);
            m_slots[j].iface = iface;
            if (!iface)
                return 0;
            m_slots[j].name[0] = 0;
        }
        LoadWorldTables();
        ClearGameData();
        LoadCharacterFiles();
        unk_32C = 0;
        if (m_selectedPlayer >= 0)
            m_location = m_players[m_selectedPlayer]->m_profile.location;
        m_startup748 = 1;
        m_state = 1;
        strcpy(m_menuName, aMenu);
        strcpy(m_subName, byte_1002F8A8);
        if (!_strcmpi(m_menuName, aCinema_1))
        {
            m_var970 = 1;
            m_var97C = 1;
            m_var988 = 0;
        }
        UpdateLoadingScreen();
        CORE_ENV *env = (CORE_ENV *)m_api->v31();
        if (!env)
            return 0;
        CORE_PATH *path = new CORE_PATH(unk_1002F8A4, unk_1002F8A0, env->lang);
        if (!path)
            return 0;
        for (int k = 0; k < 27; ++k)
        {
            g_eventText[k][0] = 0;
            path->ResolveText(g_eventText[k], g_eventNames[k]);
        }
        delete path;
        return 1;
    }
    catch (int e)
    {
        dword_1002050C->v01((void *)e);
        dword_1002050C->v01((void *)aLcoreInitVoidA);
        throw 0;
    }
    catch (...)
    {
        dword_1002050C->v01((void *)aLcoreInitVoidA);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x10004170 . 0x10004440: status message and update.
// ---------------------------------------------------------------------------

void LCORE::Tick(int delta)
{
    if (!strlen(m_message) && strlen(m_pendingMessage) && (m_flag954 & 1) != 0)
    {
        float v4 = m_audio->a1C(0);
        if (v4 >= 1.0 || v4 < 0.0)
        {
            dword flags = m_flag954 & ~1;
            m_flag954 = flags;
            SetStatusMessage(m_pendingMessage, flags, m_timer95C);
            return;
        }
    }
    if (strlen(m_message))
    {
        if ((m_flag950 & 6) != 0)
            m_timer958 -= delta;
        if (m_timer958 <= 0)
        {
            m_audio->a18(0);
            m_audio->a10(m_message, m_flag950 & 8);
            m_flag950 = 0;
            m_message[0] = 0;
        }
    }
}

void LCORE::SetStatusMessage(char *text, int flags, int time)
{
    char current[256];
    float v6 = m_audio->a1C(current);
    if (_strcmpi(current, text) || v6 < 0.0)
    {
        if (flags & 1)
        {
            if (!text || !strlen(text))
            {
                m_pendingMessage[0] = 0;
                m_flag954 = 0;
                m_timer95C = 0;
            }
            strcpy(m_pendingMessage, text);
            int v5 = m_flag950;
            m_flag954 = flags;
            m_timer95C = time;
            if (v5)
            {
                v5 &= ~8;
                m_flag950 = v5;
            }
            m_audio->a18(-1);
        }
        else if (text && strlen(text))
        {
            if (flags)
            {
                strcpy(m_message, text);
                m_flag950 = flags;
                m_timer958 = time;
                if (flags & 2)
                    m_audio->a18(time);
            }
            else
            {
                m_audio->a18(0);
                m_audio->a10(text, 0);
                m_message[0] = 0;
                m_flag950 = 0;
                m_timer958 = 0;
            }
            m_pendingMessage[0] = 0;
            m_flag954 = 0;
            m_timer95C = 0;
        }
        else
        {
            m_message[0] = 0;
            m_flag950 = 0;
            m_timer958 = 0;
        }
    }
}

dword LCORE::Realize(dword delta)
{
    try
    {
        if (!m_flag98C)
        {
            UpdateLoadingScreen();
            return 0;
        }
        int v4 = m_timer990;
        if (v4 > 0)
        {
            int v5 = v4 - (int)delta;
            m_timer990 = v5;
            if (v5 < 0)
                m_timer990 = 0;
            return 0;
        }
        int v6 = m_selectedPlayer;
        if (v6 >= 0 && m_players[v6]->m_flag)
        {
            wsprintfA(NewFileName, g_eventText[0]);
            g_action.LogMessage(0, NewFileName);
            m_players[m_selectedPlayer]->m_flag = 0;
        }
        int v7 = m_state;
        if (v7)
        {
            int v8 = v7 - 1;
            if (v8)
            {
                if (v8 == 1)
                    LoadSublevel(m_menuName, m_unk_9C);
            }
            else
            {
                LoadInterface(m_menuName, m_subName);
            }
        }
        else
        {
            m_var994 = 1;
            if (m_mode == 2)
            {
                m_api->v52(m_slots[2].handle);
                m_slots[2].handle = m_api->v51(0);
                m_slots[2].iface = (VAPI *)m_api->v60(m_slots[2].handle);
            }
            LoadMain(m_menuName, m_subName);
        }
        Tick(delta);
        m_state = -1;
        if (!m_block978 && m_mode)
            m_api->v33(1.0f, 0);
        return 1;
    }
    catch (int e)
    {
        dword_1002050C->v01((void *)e);
        dword_1002050C->v01((void *)aLcoreExecuteDw);
        throw 0;
    }
    catch (...)
    {
        dword_1002050C->v01((void *)aLcoreExecuteDw);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x10004680: ProcessMessage(iMsg, wParam, lParam).
// ---------------------------------------------------------------------------

dword LCORE::f5(dword a2, dword a3, dword a4)
{
    try
    {
        if (a2 != 256)
        {
            if (a2 == 257 && g_controls.Find(0, a3) == 15 && !m_block978)
                m_api->v33(1.0f, 0);
            return 0;
        }
        if (a3 == 19)
        {
            if (m_block978)
                SetPause(0);
            else
                SetPause(1);
            return 0;
        }
        if (a3 == 27)
        {
            if (m_timer990 > 0)
                m_timer990 = 0;
            if (!m_block968 && !m_mode)
            {
                VAPI *v12 = m_slots[0].iface;
                if (!v12 || v12->v42(aDialogTerminal_1, 0) <= 0)
                {
                    m_startup748 = 1;
                    m_state = 1;
                    strcpy(m_menuName, aMenu_0);
                    strcpy(m_subName, byte_1002F8A8);
                    if (!_strcmpi(m_menuName, aCinema_1))
                    {
                        m_var970 = 1;
                        m_var97C = 1;
                        m_var988 = 0;
                    }
                }
            }
            return 0;
        }
        switch (g_controls.Find(0, a3))
        {
            case 15:
                if (!m_mode && !m_block978)
                    m_api->v33(5.0f, 0);
                return 0;
            case 20:
                if (m_mode == 1 || m_mode == 2)
                    return 0;
                m_startup748 = 1;
                m_state = 1;
                strcpy(m_menuName, aStatus);
                strcpy(m_subName, byte_1002F8A8);
                if (_strcmpi(m_menuName, aCinema_1))
                    return 0;
                m_var970 = 1;
                m_var97C = 1;
                m_var988 = 0;
                return 0;
            case 22:
            {
                if (m_mode)
                    return 0;
                if (!strlen(m_slots[0].name) || m_slots[0].iface->v42(aDialogTerminal_0, 0) > 0)
                    return 0;
                m_api->v52(m_slots[1].handle);
                m_slots[1].handle = m_api->v51(0);
                if (m_slots[1].handle > 0)
                {
                    m_slots[1].iface = (VAPI *)m_api->v60(m_slots[1].handle);
                    strcpy(m_slots[1].name, aEmpty);
                }
                dword_1002F898 = 0;
                int tex = m_renderer->r0C(aQuickSaveTga);
                if (tex >= 0)
                {
                    RECT src;
                    m_renderer->r1C(tex, &src);
                    RECT rc = src;
                    OffsetRect(&rc, 5, 5);
                    m_renderer->r14(0, -1, tex, &rc, &src, 0);
                    m_renderer->r20(tex);
                }
                SaveGame(aResourceSavesQ);
                int v15[2];
                m_api->v29((RECT *)v15);
                int v14[4];
                v14[0] = 0;
                v14[2] = v15[0];
                v14[1] = 0;
                v14[3] = v15[1];
                if (m_texture74C >= 0)
                {
                    m_renderer->r20(m_texture74C);
                    m_texture74C = -1;
                }
                int v9 = m_renderer->r08((RECT *)v14);
                m_texture74C = v9;
                if (v9 >= 0)
                    m_renderer->r14(0, v9, -2, (RECT *)v14, (RECT *)v14, 0);
                if (m_texture74C < 0)
                    return 0;
                int v16[4];
                v16[0] = 0;
                v16[1] = 0;
                v16[2] = 116;
                v16[3] = 89;
                int v10 = m_renderer->r08((RECT *)v16);
                RECT v17;
                m_renderer->r1C(m_texture74C, &v17);
                m_renderer->r14(0, v10, m_texture74C, (RECT *)v16, &v17, 0);
                m_renderer->r3C(v10, aResourceSavesQ_0);
                m_renderer->r20(v10);
                return 0;
            }
            case 23:
                m_api->v52(m_slots[1].handle);
                m_slots[1].handle = m_api->v51(0);
                if (m_slots[1].handle > 0)
                {
                    m_slots[1].iface = (VAPI *)m_api->v60(m_slots[1].handle);
                    strcpy(m_slots[1].name, aEmpty_0);
                }
                LoadGame(aResourceSavesQ_1);
                return 0;
            default:
                return 0;
        }
    }
    catch (int e)
    {
        dword_1002050C->v01((void *)e);
        dword_1002050C->v01((void *)aLcoreProcessme);
        throw 0;
    }
    catch (...)
    {
        dword_1002050C->v01((void *)aLcoreProcessme);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x10006750 . 0x10006F30.
// ---------------------------------------------------------------------------

dword LCORE::f4(dword, dword)
{
    if (m_flag98C)
        return 0;
    CORE_VIEW view;
    view.field_6C = 16;
    view.field_A0 = 1;
    m_api->v32(&view, 0);
    m_api->v30(2);
    int v6 = m_renderer->r0C(aMessageNocdTga);
    if (v6 >= 0)
    {
        RECT src;
        m_renderer->r1C(v6, &src);
        RECT rc;
        rc.left = src.left;
        rc.top = src.top;
        rc.right = src.right;
        rc.bottom = src.bottom;
        int v13[2];
        m_api->v29(v13);
        OffsetRect(&rc, (v13[0] - src.right) / 2, (v13[1] - src.bottom) / 2);
        m_renderer->r14(0, -2, v6, &rc, &src, 0);
        m_renderer->r20(v6);
    }
    return 0;
}

void LCORE::ClearGameData()
{
    m_api->v52(m_slots[0].handle);
    m_slots[0].handle = m_api->v51(0);
    m_slots[0].iface = (VAPI *)m_api->v60(m_slots[0].handle);
    m_slots[0].name[0] = 0;
    m_api->v52(m_slots[2].handle);
    m_slots[2].handle = m_api->v51(0);
    m_slots[2].iface = (VAPI *)m_api->v60(m_slots[2].handle);
    m_slots[2].name[0] = 0;
    if (m_players)
    {
        for (int i = 0; i < m_playerCount; ++i)
        {
            CORE_PLAYER *p = m_players[i];
            if (p)
                delete p;
        }
    }
    if (m_players)
        free(m_players);
    m_players = 0;
}

int LCORE::LoadCharacterFiles()
{
    m_playerCount = 0;
    char fileName[256];
    WIN32_FIND_DATAA findData;
    wsprintfA(fileName, aResourceCharac);
    HANDLE first = FindFirstFileA(fileName, &findData);
    if (first == (HANDLE)-1)
        return 0;
    wsprintfA(fileName, aResourceCharac_0, findData.cFileName);
    HANDLE h = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
    DWORD fileSize = GetFileSize(h, 0);
    CloseHandle(h);
    m_playerCount = 1;
    while (FindNextFileA(first, &findData))
        ++m_playerCount;
    FindClose(first);
    CORE_PLAYER_SAVE *buf = (CORE_PLAYER_SAVE *)malloc(fileSize);
    if (!buf)
        return 0;
    m_players = (CORE_PLAYER **)malloc(4 * m_playerCount);
    if (!m_players)
        return 0;
    int v7 = 0;
    HANDLE hFind = first;
    while (v7 < m_playerCount)
    {
        wsprintfA(fileName, aResourceCharac_1);
        if (v7)
            FindNextFileA(hFind, &findData);
        else
            hFind = FindFirstFileA(fileName, &findData);
        CORE_PLAYER *p = new CORE_PLAYER;
        m_players[v7] = p;
        if (!p)
            break;
        wsprintfA(fileName, aResourceCharac_2, findData.cFileName);
        HANDLE f = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
        DWORD read = 0;
        ReadFile(f, buf, fileSize, &read, 0);
        CloseHandle(f);
        p->LoadFromBuffer(buf);
        if (p->m_profile.isPlayer == 1)
        {
            m_selectedPlayer = v7;
            m_prevLocation = p->m_profile.location;
            m_prevLocation.type = 0;
            CORE_ENV *env = (CORE_ENV *)m_api->v31();
            if (env)
                p->m_block.flags = env->flags;
            if (p->m_block.flags & 4)
                p->m_profile.reputation = 5;
            else if (p->m_block.flags & 8)
                p->m_profile.reputation = 4;
            else
                p->m_profile.reputation = 3;
        }
        p->SetNameTables(&g_goodsNames[0][0], &g_itemNames[0][0]);
        p->m_pFlags = &dword_1001F670;
        p->m_pNationCount = &dword_10022FA8;
        int len = (int)strlen(findData.cFileName) + 1;
        if (len > 32)
            len = 32;
        memcpy(p->m_profile.name, findData.cFileName, len);
        p->m_profile.name[len - 1] = 0;
        wsprintfA(fileName, aResourceShipsS_0, p->m_profile.shipName);
        HANDLE ship = CreateFileA(fileName, 0x80000000u, 1u, 0, 3u, 0x80u, 0);
        if (ship != (HANDLE)-1)
        {
            DWORD got = 0;
            ReadFile(ship, &read, 4u, &got, 0);
            ReadFile(ship, &p->m_ship, 0x2F0u, &got, 0);
            ReadFile(ship, p->m_unk_4B0, 0x24u, &got, 0);
            CloseHandle(ship);
        }
        p->AdvanceTime(0);
        p->m_date.Set(1601, 6, 12, 17, 0);
        p->m_state = 3;
        if (p->m_profile.isPlayer == 1)
            p->m_unk_4B0[2] = 5;
        ++v7;
    }
    if (v7 < m_playerCount)
    {
        for (int i2 = 0; i2 < v7; ++i2)
        {
            if (m_players[i2])
                delete m_players[i2];
        }
        FindClose(hFind);
        free(buf);
        return 0;
    }
    FindClose(hFind);
    free(buf);
    if (m_selectedPlayer >= 0)
        g_action.SetData(m_players[m_selectedPlayer], m_players, m_playerCount, (int)m_audio);
    return 1;
}

int LCORE::SyncLocationToPlayers()
{
    if (m_selectedPlayer < 0)
        return 0;
    CORE_PLAYER *selected = m_players[m_selectedPlayer];
    selected->m_profile.location = m_location;
    for (int ci = 1; ci < 8; ++ci)
    {
        CORE_PLAYER *p = selected->m_children[ci];
        if (p)
        {
            p->m_profile.location = m_location;
            if (m_location.type >= 3 && (m_location.type <= 6 || m_location.type == 8))
                p->m_profile.location.extra = 2;
        }
    }
    for (int si = 0; si < 6; ++si)
    {
        CORE_PLAYER *p = selected->m_slots[si];
        if (p)
        {
            p->m_profile.location = m_location;
            if (m_location.type >= 3 && (m_location.type <= 6 || m_location.type == 8))
                p->m_profile.location.extra = 2;
        }
    }
    return 1;
}

int LCORE::LoadWorldTables()
{
    CORE_IDF idf;
    if (!idf.Open(aResourceWorlds_2))
        return 0;
    int count = (int)idf.m_recordCount;
    for (int i = 0; i < count; ++i)
    {
        const char *v = idf.GetField(i, aName_1);
        if (v)
            strcpy(&g_goodsNames[i][0], v);
    }
    idf.Close();
    if (!idf.Open(aResourceWorlds_3))
        return 0;
    count = (int)idf.m_recordCount;
    for (int j = 0; j < count; ++j)
    {
        const char *v = idf.GetField(j, aName_2);
        if (v)
            strcpy(&g_itemNames[j][0], v);
    }
    idf.Close();
    if (!idf.Open(aResourceWorlds_4))
        return 0;
    count = (int)idf.m_recordCount;
    dword_10022FA8 = count;
    if (count >= 64)
    {
        count = 64;
        dword_10022FA8 = 64;
    }
    for (int k = 0; k < count; ++k)
    {
        const char *v = idf.GetField(k, aNation);
        g_nations[k].nation = v ? atoi(v) : 0;
        const char *name = idf.GetField(k, aName_3);
        if (name)
            strcpy(g_nations[k].name, name);
        else
            strcpy(g_nations[k].name, aUnknown);
    }
    idf.Close();
    return 1;
}
