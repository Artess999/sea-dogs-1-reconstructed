#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"
#include "log.h"

// ---------------------------------------------------------------------------
// 0x10004D40: ProcessMessage(MESSAGE * message) - packet dispatcher.
// ---------------------------------------------------------------------------

dword LCORE::ProcessMessage(MESSAGE * message)
{
    try
    {
        if (m_timer990 > 0 || !message)
            return 0;
        CORE_PACKET * packet = (CORE_PACKET *)message;
        dword cmd = packet->command;
        dword arg = packet->argument;
        byte * data = packet->data;
        if (cmd > 3012)
        {
            if (cmd > 8000)
            {
                if (cmd == 9001)
                {
                    char name[256];
                    wsprintfA(name, "%s.ql", (const char *)data);
                    int index = -1;
                    for (int i = 0; i < m_scriptCount; ++i)
                    {
                        if (!_strcmpi(m_scripts[i]->m_fileName, name))
                        {
                            index = i;
                            break;
                        }
                    }
                    AdvanceStoryLine(index);
                    return 1;
                }
                if (cmd == 9002)
                {
                    dword len = arg;
                    const char * story = (const char *)data;
                    strcpy(ExistingFileName, story);
                    const char * quest =
                        (const char *)(data + len + 4);
                    SetStoryLineQuest(ExistingFileName, (char *)quest);
                    return 1;
                }
                if (cmd == 9003)
                {
                    const char * name = (const char *)data;
                    strcpy(NewFileName, name);
                    strcat(NewFileName, aQl);
                    LoadQuest(NewFileName, 1);
                    m_startup748 = 1;
                    g_action.SetInterface(m_slots[0].iface, 5000);
                    do
                    {
                        m_flag744 = 0;
                        CheckQuests();
                    }
                    while (m_flag744);
                    m_startup748 = 0;
                    return 1;
                }
                return 1;
            }
            if (cmd == 8000)
            {
                SaveAuto();
                m_prevLocation = m_location;
                memcpy(&m_location, data, sizeof(m_location));
                SyncLocationToPlayers();
                return 1;
            }
            switch (cmd)
            {
            case 3013:
                if (m_selectedPlayer < 0)
                    return 0;
                return (dword)m_players[m_selectedPlayer];
            case 3014:
                if (GetAsyncKeyState(16) >= 0)
                {
                    m_startup748 = 1;
                    m_state = 1;
                    if (aCinema_4)
                    {
                        strcpy(m_menuName, aCinema_4);
                        if (aIntro)
                            strcpy(m_subName, aIntro);
                        else
                            strcpy(m_subName, byte_1002F8A8);
                        if (!_strcmpi(m_menuName, aCinema_1))
                        {
                            m_var970 = 1;
                            m_var97C = 1;
                            m_var988 = 0;
                        }
                    }
                    m_slots[0].name[0] = 0;
                    unk_32C = 0;
                    return 1;
                }
                RestoreGameState();
                return 1;
            case 3015:
            {
                const char * name = (const char *)data;
                wsprintfA(NewFileName, "resource\\saves\\%s", name);
                LoadGame(NewFileName);
                return 1;
            }
            case 3016:
            {
                const char * name = (const char *)data;
                wsprintfA(NewFileName, "resource\\saves\\%s", name);
                SaveGame(NewFileName);
                return 1;
            }
            case 3017:
                return (dword)m_texture74C;
            case 3018:
                return (dword)m_slots[0].iface;
            case 3021:
                m_block968 = arg ? 1 : 0;
                return 1;
            case 3022:
                unk_334 = 1;
                strcpy(m_musicName, (const char *)data);
                return 1;
            case 3023:
                return (dword)FindPlayerByLocation(
                    (CORE_LOCATION *)data);
            case 3024:
                if (!m_startup748)
                    return 1;
                g_action.SetInterface(m_slots[0].iface, 5000);
                do
                {
                    m_flag744 = 0;
                    CheckQuests();
                }
                while (m_flag744);
                m_startup748 = 0;
                return 1;
            case 3025:
                unk_330 = 0;
                if (unk_32C)
                {
                    m_startup748 = 1;
                    m_state = 1;
                    if (aMenu_2)
                    {
                        strcpy(m_menuName, aMenu_2);
                        strcpy(m_subName, byte_1002F8A8);
                        if (!_strcmpi(m_menuName, aCinema_1))
                        {
                            m_var970 = 1;
                            m_var97C = 1;
                            m_var988 = 0;
                        }
                    }
                    m_var97C = 0;
                    return 1;
                }
                if (m_slots[0].name[0])
                {
                    if (m_var97C && m_var988)
                    {
                        m_var97C = 0;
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
                        m_var988 = 0;
                        return 1;
                    }
                    if (_strcmpi(m_slots[m_mode].name, aCinema_3))
                        m_mode = 0;
                    else
                        m_mode = m_var980;
                    m_api->s49(2, m_slots[m_mode].handle, 0);
                    CORE_API * iface = m_slots[m_mode].iface;
                    int v49 = ((CORE_API_CALL *)(iface))->S66_3(0, aStr_10019bb4, 1);
                    CORE_ApiDispatch(iface)->table->event(iface, 23, v49);
                    CORE_ENV * env = m_api->s31();
                    if (env && (env->unk_000[20] & 1))
                        m_service1->f6C(2, 2);
                    m_api->s30(4);
                    CORE_VIEW view;
                    view.field_6C = 16;
                    view.field_A0 = 0;
                    m_api->s32(&view, 0);
                    m_var97C = 0;
                    return 1;
                }
                RestoreGameState();
                m_var97C = 0;
                return 1;
            case 3027:
            {
                m_startup748 = 1;
                m_state = 1;
                if (aCinema_2)
                {
                    strcpy(m_menuName, aCinema_2);
                    if (data)
                        strcpy(m_subName, (const char *)data);
                    else
                        strcpy(m_subName, byte_1002F8A8);
                    if (!_strcmpi(m_menuName, aCinema_1))
                    {
                        m_var970 = 1;
                        m_var97C = 1;
                        m_var988 = 0;
                    }
                }
                unk_32C = 1;
                unk_330 = 1;
                m_slots[0].iface->s63(1);
                m_slots[0].name[0] = 0;
                return 1;
            }
            case 3028:
                return (dword)&g_controls;
            default:
                return 1;
            }
        }
        if (cmd == 3012)
            return strlen(m_slots[0].name) != 0;
        if (cmd > 2017)
        {
            switch (cmd)
            {
            case 3001:
            {
                dword len1 = arg;
                const char * menu = (const char *)data;
                const char * subName =
                    (const char *)(data + len1 + 4);
                m_startup748 = 1;
                m_state = 1;
                strcpy(m_menuName, menu);
                strcpy(m_subName, subName ? subName : byte_1002F8A8);
                if (!_strcmpi(m_menuName, aCinema_1))
                {
                    m_var970 = 1;
                    m_var97C = 1;
                    m_var988 = 0;
                }
                return 1;
            }
            case 3002:
                m_mode = 0;
                m_var97C = 0;
                m_api->s49(2, m_slots[0].handle, 0);
                {
                    CORE_API * iface = m_slots[0].iface;
                    int v31 = ((CORE_API_CALL *)(iface))->S66_3(0, aStr_10019bd4, 1);
                    CORE_ApiDispatch(iface)->table->event(iface, 23, v31);
                    CORE_ENV * env = m_api->s31();
                    if (env && (env->unk_000[20] & 1))
                        m_service1->f6C(2, 2);
                }
                m_api->s77(m_var974, 0);
                {
                    CORE_VIEW view;
                    view.field_6C = 16;
                    view.field_A0 = 0;
                    m_api->s32(&view, 0);
                }
                return 1;
            case 3003:
            {
                dword len1 = arg;
                const char * menu = (const char *)data;
                const char * subName =
                    (const char *)(data + len1 + 4);
                m_startup748 = 1;
                m_state = 0;
                strcpy(m_menuName, menu);
                strcpy(m_subName, subName ? subName : byte_1002F8A8);
                if (!_strcmpi(m_menuName, aCinema_1))
                {
                    m_var970 = 1;
                    m_var97C = 1;
                    m_var988 = 0;
                }
                return 1;
            }
            case 3006:
                RestoreGameState();
                return 1;
            case 3007:
            {
                dword len = arg;
                strcpy(m_menuName, (const char *)data);
                m_unk_9C = *(int *)(data + len);
                m_state = 2;
                return 1;
            }
            case 3009:
                OpenDialogTerminal((CORE_PLAYER *)packet->field3);
                return 1;
            case 3010:
                if (m_var97C)
                {
                    m_var988 = 1;
                    return 1;
                }
                switch (m_location.type)
                {
                case 1:
                    m_startup748 = 1;
                    m_state = 0;
                    if (!aSeaSector)
                        return 1;
                    strcpy(m_menuName, aSeaSector);
                    strcpy(m_subName, byte_1002F8A8);
                    break;
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                    m_startup748 = 1;
                    m_state = 0;
                    if (!aLandSector)
                        return 1;
                    strcpy(m_menuName, aLandSector);
                    strcpy(m_subName, byte_1002F8A8);
                    break;
                case 8:
                    m_startup748 = 1;
                    m_state = 0;
                    if (!aBoarding)
                        return 1;
                    strcpy(m_menuName, aBoarding);
                    strcpy(m_subName, byte_1002F8A8);
                    break;
                default:
                    return 1;
                }
                if (!_strcmpi(m_menuName, aCinema_1))
                {
                    m_var970 = 1;
                    m_var97C = 1;
                    m_var988 = 0;
                }
                return 1;
            case 3011:
                unk_330 = 0;
                if (unk_32C)
                {
                    m_startup748 = 1;
                    m_state = 1;
                    if (aMenu_1)
                    {
                        strcpy(m_menuName, aMenu_1);
                        strcpy(m_subName, byte_1002F8A8);
                        if (!_strcmpi(m_menuName, aCinema_1))
                        {
                            m_var970 = 1;
                            m_var97C = 1;
                            m_var988 = 0;
                        }
                    }
                }
                m_slots[0].iface->s63(-1);
                return 1;
            default:
                return 1;
            }
        }
        if (cmd == 2017)
        {
            char name[72];
            memcpy(name, data, sizeof(name));
            int nation = *(int *)(data + sizeof(name));
            for (int i = 0; i < (int)dword_10022FA8; ++i)
            {
                if (!_strcmpi(g_nations[i].name, name))
                {
                    g_nations[i].nation = nation;
                    return 0;
                }
            }
            return 1;
        }
        if (cmd <= 803)
        {
            if (cmd == 803)
            {
                g_action.LoadAction(m_slots[m_mode].iface,
                                    (const char *)data);
                return 1;
            }
            if (cmd > 516)
            {
                if (cmd != 517)
                    return 1;
                dword len = arg;
                if ((int)len <= 0)
                {
                    SetStatusMessage(0, 0, 0);
                }
                else
                {
                    const char * text = (const char *)data;
                    m_flag950 = *(int *)(data + len);
                    int time = *(int *)(data + len + 4);
                    SetStatusMessage((char *)text, m_flag950, time);
                }
                return 1;
            }
            if (cmd != 516)
            {
                if (cmd == 21)
                {
                    SomeEventA(packet);
                    return 1;
                }
                if (cmd == 42)
                {
                    DWORD tc = GetTickCount();
                    if (tc - (DWORD)dword_1002F89C >= 0x1E)
                    {
                        dword_1002F89C = (int)tc;
                        int idx = dword_1002F898 + 1;
                        dword_1002F898 = idx;
                        if (idx >= 3)
                        {
                            idx = 0;
                            dword_1002F898 = 0;
                        }
                        RECT src;
                        m_renderer->r1C(dword_10022610[idx], &src);
                        RECT rc = src;
                        OffsetRect(&rc, 5, 5);
                        m_renderer->r14(
                            0, -1, dword_10022610[dword_1002F898],
                            &rc, &src, 0);
                        return 1;
                    }
                }
                return 1;
            }
            m_var97C = 0;
            m_bufSize740 = (int)arg;
            if ((int)arg <= 0)
                return 1;
            void * buf = realloc(m_buf73C, arg);
            m_buf73C = buf;
            if (buf)
                memcpy(buf, data, arg);
            else
                m_bufSize740 = 0;
            return 1;
        }
        if (cmd == 804)
        {
            int target = (int)arg;
            if (target >= 0 && target != m_selectedPlayer)
            {
                CORE_PLAYER * p = m_players[target];
                memcpy(&p->m_profile.location, data + 4,
                       sizeof(p->m_profile.location));
                return 1;
            }
            SaveAuto();
            m_prevLocation = m_location;
            memcpy(&m_location, data + 4, sizeof(m_location));
            SyncLocationToPlayers();
            if (!m_var97C)
            {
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
            }
            m_var984 = 1;
            m_var988 = 1;
            return 0;
        }
        int v15 = cmd - 805;
        if (v15 != 0)
        {
            if (v15 == 1205)
            {
                m_api->s77(2, 0);
                return 1;
            }
            return 1;
        }
        {
            int target = (int)arg;
            int newIdx = *(int *)data;
            if (target != m_selectedPlayer)
                return 1;
            CORE_PLAYER * p = m_players[m_selectedPlayer];
            if (p->m_profile.field_1C8 > 4)
                p->m_profile.field_1C8 = 0;
            if (newIdx > 4)
                newIdx = 0;
            if (g_flagBlock[newIdx] == 1)
                g_flagBlock[newIdx] = 2;
            g_flagBlock[p->m_profile.field_1C8] = 1;
            return 1;
        }
    }
    catch (int e)
    {
        ((LOG *)dword_1002050C)->v01((void *)e);
        ((LOG *)dword_1002050C)->v01((void *)aLcoreProcessme_0);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)dword_1002050C)->v01((void *)aLcoreProcessme_0);
        throw;
    }
}
