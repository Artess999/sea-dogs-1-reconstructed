#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CORE.h"
#include "log.h"

// ---------------------------------------------------------------------------
// 0x10004D40: ProcessMessage(LPBYTE pMData) - packet dispatcher.
// ---------------------------------------------------------------------------

dword LCORE::ProcessMessage(LPBYTE pMData)
{
    try
    {
        if (m_sequenceTimer > 0 || !pMData)
            return 0;
        CORE_PACKET *packet = reinterpret_cast<CORE_PACKET *>(pMData);
        dword cmd = packet->command;
        dword arg = packet->argument;
        char *data = packet->data;
        switch (cmd)
        {
            case 42:
            {
                DWORD tickCount = GetTickCount();
                if (tickCount - (DWORD)g_lastLoadingTick >= 0x1E)
                {
                    g_lastLoadingTick = (int)tickCount;
                    int idx = g_loadingFrame + 1;
                    g_loadingFrame = idx;
                    if (idx >= 3)
                    {
                        idx = 0;
                        g_loadingFrame = 0;
                    }
                    RECT src;
                    m_renderer->GetSpriteRect(g_loadingTextures[idx], &src);
                    RECT rc = src;
                    OffsetRect(&rc, 5, 5);
                    m_renderer->DrawSpriteBlend(0, -1, g_loadingTextures[g_loadingFrame], &rc, &src, 0);
                    return 1;
                }
                return 1;
            }
            case 21:
                HandlePlayerDeath(packet);
                return 1;
            case 516:
            {
                m_cinemaMenu = 0;
                m_interfaceDataSize = (int)arg;
                if ((int)arg <= 0)
                    return 1;
                void *buf = realloc(m_interfaceData, arg);
                m_interfaceData = buf;
                if (buf)
                    memcpy(buf, data, arg);
                else
                    m_interfaceDataSize = 0;
                return 1;
            }
            case 517:
            {
                dword len = arg;
                if ((int)len <= 0)
                {
                    SetStatusMessage(0, 0, 0);
                }
                else
                {
                    const char *text = (const char *)data;
                    memcpy(&m_messageFlags, data + len, sizeof(m_messageFlags));
                    int time;
                    memcpy(&time, data + len + 4, sizeof(time));
                    SetStatusMessage((char *)text, m_messageFlags, time);
                }
                return 1;
            }
            case 803:
                g_action.LoadAction(m_slots[m_mode].iface, (const char *)data);
                return 1;
            case 804:
            {
                int target = (int)arg;
                if (target >= 0 && target != m_selectedPlayer)
                {
                    CORE_PLAYER *p = m_players[target];
                    memcpy(&p->m_profile.location, data + 4, sizeof(p->m_profile.location));
                    return 1;
                }
                SaveAuto();
                m_prevLocation = m_location;
                memcpy(&m_location, data + 4, sizeof(m_location));
                SyncLocationToPlayers();
                if (!m_cinemaMenu)
                {
                    switch (m_location.type)
                    {
                        case 1:
                            m_questCheckPending = 1;
                            m_state = 0;
                            strcpy(m_menuName, g_menuSeaSector);
                            strcpy(m_subName, g_defaultSubName);
                            if (!_strcmpi(m_menuName, g_menuCinema))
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
                            strcpy(m_menuName, g_menuLandSector);
                            strcpy(m_subName, g_defaultSubName);
                            if (!_strcmpi(m_menuName, g_menuCinema))
                            {
                                m_forceInterfaceReload = 1;
                                m_cinemaMenu = 1;
                                unk_988 = 0;
                            }
                            break;
                        case 8:
                            m_questCheckPending = 1;
                            m_state = 0;
                            strcpy(m_menuName, g_menuBoarding);
                            strcpy(m_subName, g_defaultSubName);
                            if (!_strcmpi(m_menuName, g_menuCinema))
                            {
                                m_forceInterfaceReload = 1;
                                m_cinemaMenu = 1;
                                unk_988 = 0;
                            }
                            break;
                        default:
                            break;
                    }
                }
                unk_984 = 1;
                unk_988 = 1;
                return 0;
            }
            case 805:
            {
                int target = (int)arg;
                int newIdx;
                memcpy(&newIdx, data, sizeof(newIdx));
                if (target != m_selectedPlayer)
                    return 1;
                CORE_PLAYER *p = m_players[m_selectedPlayer];
                if (p->m_profile.nation > 4)
                    p->m_profile.nation = 0;
                if (newIdx > 4)
                    newIdx = 0;
                if (g_marqueStates[newIdx] == 1)
                    g_marqueStates[newIdx] = 2;
                g_marqueStates[p->m_profile.nation] = 1;
                return 1;
            }
            case 2010:
                m_api->SetupCursor(2, 0);
                return 1;
            case 2017:
            {
                char name[72];
                memcpy(name, data, sizeof(name));
                int nation;
                memcpy(&nation, data + sizeof(name), sizeof(nation));
                for (int i = 0; i < (int)g_worldTable.count; ++i)
                {
                    if (!_strcmpi(g_worldTable.islands[i].name, name))
                    {
                        g_worldTable.islands[i].nation = nation;
                        return 0;
                    }
                }
                return 1;
            }
            case 3001:
            {
                dword argLength = arg;
                const char *menu = data;
                const char *subName = data + argLength + 4;
                m_questCheckPending = 1;
                m_state = 1;
                strcpy(m_menuName, menu);
                strcpy(m_subName, subName ? subName : g_defaultSubName);
                if (!_strcmpi(m_menuName, g_menuCinema))
                {
                    m_forceInterfaceReload = 1;
                    m_cinemaMenu = 1;
                    unk_988 = 0;
                }
                return 1;
            }
            case 3002:
                m_mode = 0;
                m_cinemaMenu = 0;
                m_api->SetWorldState(2, m_slots[0].handle, 0);
                {
                    VAPI *iface = m_slots[0].iface;
                    VAPI_SEND_MESSAGE_OF(iface)(iface, 23, iface->GetSelectedEntityId(), 0,
                                                g_argTypeRefreshSubInterface, 1);
                    CORE_ENV *env = (CORE_ENV *)m_api->GetGameConfig();
                    if (env && (env->unk_000[20] & 1))
                        m_service->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_SORTINDEPENDENT);
                }
                m_api->SetupCursor(m_previousViewMode, 0);
                {
                    ENGINE_CONFIG view;
                    view.changeFlags = 16;
                    view.clearScreen = 0;
                    m_api->ChangeMode(&view, 0);
                }
                return 1;
            case 3003:
            {
                dword argLength = arg;
                const char *menu = data;
                const char *subName = data + argLength + 4;
                m_questCheckPending = 1;
                m_state = 0;
                strcpy(m_menuName, menu);
                strcpy(m_subName, subName ? subName : g_defaultSubName);
                if (!_strcmpi(m_menuName, g_menuCinema))
                {
                    m_forceInterfaceReload = 1;
                    m_cinemaMenu = 1;
                    unk_988 = 0;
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
                memcpy(&m_subPlayer, data + len, sizeof(m_subPlayer));
                m_state = 2;
                return 1;
            }
            case 3009:
                OpenDialogTerminal(packet->dialogPlayer);
                return 1;
            case 3010:
                if (m_cinemaMenu)
                {
                    unk_988 = 1;
                    return 1;
                }
                switch (m_location.type)
                {
                    case 1:
                        m_questCheckPending = 1;
                        m_state = 0;
                        strcpy(m_menuName, g_menuSeaSector);
                        strcpy(m_subName, g_defaultSubName);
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
                        break;
                    case 8:
                        m_questCheckPending = 1;
                        m_state = 0;
                        strcpy(m_menuName, g_menuBoarding);
                        strcpy(m_subName, g_defaultSubName);
                        break;
                    default:
                        return 1;
                }
                if (!_strcmpi(m_menuName, g_menuCinema))
                {
                    m_forceInterfaceReload = 1;
                    m_cinemaMenu = 1;
                    unk_988 = 0;
                }
                return 1;
            case 3011:
                unk_330 = 0;
                if (m_returnToMenu)
                {
                    m_questCheckPending = 1;
                    m_state = 1;
                    strcpy(m_menuName, g_menuReturn);
                    strcpy(m_subName, g_defaultSubName);
                    if (!_strcmpi(m_menuName, g_menuCinema))
                    {
                        m_forceInterfaceReload = 1;
                        m_cinemaMenu = 1;
                        unk_988 = 0;
                    }
                }
                m_slots[0].iface->SetWatcherLimit(-1);
                return 1;
            case 3012:
                return strlen(m_slots[0].name) != 0;
            case 3013:
                if (m_selectedPlayer < 0)
                    return 0;
                return (dword)m_players[m_selectedPlayer];
            case 3014:
                if (GetAsyncKeyState(VK_SHIFT) >= 0)
                {
                    m_questCheckPending = 1;
                    m_state = 1;
                    strcpy(m_menuName, g_menuCinemaIntro);
                    strcpy(m_subName, g_subMenuIntro);
                    if (!_strcmpi(m_menuName, g_menuCinema))
                    {
                        m_forceInterfaceReload = 1;
                        m_cinemaMenu = 1;
                        unk_988 = 0;
                    }
                    m_slots[0].name[0] = 0;
                    m_returnToMenu = 0;
                    return 1;
                }
                RestoreGameState();
                return 1;
            case 3015:
            {
                const char *name = (const char *)data;
                wsprintfA(NewFileName, g_saveLoadPathFormat, name);
                LoadGame(NewFileName);
                return 1;
            }
            case 3016:
            {
                const char *name = (const char *)data;
                wsprintfA(NewFileName, g_saveSavePathFormat, name);
                SaveGame(NewFileName);
                return 1;
            }
            case 3017:
                return (dword)m_screenTexture;
            case 3018:
                return (dword)m_slots[0].iface;
            case 3021:
                m_escapeBlocked = arg ? 1 : 0;
                return 1;
            case 3022:
                m_musicPending = 1;
                strcpy(m_musicName, (const char *)data);
                return 1;
            case 3023:
                return (dword)FindPlayerByLocation(&packet->location);
            case 3024:
                if (!m_questCheckPending)
                    return 1;
                g_action.SetInterface(m_slots[0].iface, 5000);
                do
                {
                    m_questAdvanced = 0;
                    CheckQuests();
                } while (m_questAdvanced);
                m_questCheckPending = 0;
                return 1;
            case 3025:
                unk_330 = 0;
                if (m_returnToMenu)
                {
                    m_questCheckPending = 1;
                    m_state = 1;
                    strcpy(m_menuName, g_menuQuit);
                    strcpy(m_subName, g_defaultSubName);
                    if (!_strcmpi(m_menuName, g_menuCinema))
                    {
                        m_forceInterfaceReload = 1;
                        m_cinemaMenu = 1;
                        unk_988 = 0;
                    }
                    m_cinemaMenu = 0;
                    return 1;
                }
                if (m_slots[0].name[0])
                {
                    if (m_cinemaMenu && unk_988)
                    {
                        m_cinemaMenu = 0;
                        switch (m_location.type)
                        {
                            case 1:
                                m_questCheckPending = 1;
                                m_state = 0;
                                strcpy(m_menuName, g_menuSeaSector);
                                strcpy(m_subName, g_defaultSubName);
                                if (!_strcmpi(m_menuName, g_menuCinema))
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
                                strcpy(m_menuName, g_menuLandSector);
                                strcpy(m_subName, g_defaultSubName);
                                if (!_strcmpi(m_menuName, g_menuCinema))
                                {
                                    m_forceInterfaceReload = 1;
                                    m_cinemaMenu = 1;
                                    unk_988 = 0;
                                }
                                break;
                            case 8:
                                m_questCheckPending = 1;
                                m_state = 0;
                                strcpy(m_menuName, g_menuBoarding);
                                strcpy(m_subName, g_defaultSubName);
                                if (!_strcmpi(m_menuName, g_menuCinema))
                                {
                                    m_forceInterfaceReload = 1;
                                    m_cinemaMenu = 1;
                                    unk_988 = 0;
                                }
                                break;
                            default:
                                break;
                        }
                        unk_988 = 0;
                        return 1;
                    }
                    if (_strcmpi(m_slots[m_mode].name, g_menuCinemaCurrent))
                        m_mode = 0;
                    else
                        m_mode = m_previousMode;
                    m_api->SetWorldState(2, m_slots[m_mode].handle, 0);
                    VAPI *iface = m_slots[m_mode].iface;
                    VAPI_SEND_MESSAGE_OF(iface)(iface, 23, iface->GetSelectedEntityId(), 0,
                                                g_argTypeRefreshMainInterface, 1);
                    CORE_ENV *env = (CORE_ENV *)m_api->GetGameConfig();
                    if (env && (env->unk_000[20] & 1))
                        m_service->SetRenderState(RENDER_STATE_ANTIALIAS, RENDER_ANTIALIAS_SORTINDEPENDENT);
                    m_api->SetFrameFlags(4);
                    {
                        ENGINE_CONFIG view;
                        view.changeFlags = 16;
                        view.clearScreen = 0;
                        m_api->ChangeMode(&view, 0);
                    }
                    m_cinemaMenu = 0;
                    return 1;
                }
                RestoreGameState();
                m_cinemaMenu = 0;
                return 1;
            case 3027:
            {
                m_questCheckPending = 1;
                m_state = 1;
                strcpy(m_menuName, g_menuCinemaPlay);
                if (data)
                    strcpy(m_subName, (const char *)data);
                else
                    strcpy(m_subName, g_defaultSubName);
                if (!_strcmpi(m_menuName, g_menuCinema))
                {
                    m_forceInterfaceReload = 1;
                    m_cinemaMenu = 1;
                    unk_988 = 0;
                }
                m_returnToMenu = 1;
                unk_330 = 1;
                m_slots[0].iface->SetWatcherLimit(1);
                m_slots[0].name[0] = 0;
                return 1;
            }
            case 3028:
                return (dword)&g_controls;
            case 8000:
                SaveAuto();
                m_prevLocation = m_location;
                memcpy(&m_location, data, sizeof(m_location));
                SyncLocationToPlayers();
                return 1;
            case 9001:
            {
                char name[256];
                wsprintfA(name, g_questScriptExtensionFormat, (const char *)data);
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
            case 9002:
            {
                dword len = arg;
                const char *story = data;
                strcpy(ExistingFileName, story);
                const char *quest = data + len + 4;
                SetStoryLineQuest(ExistingFileName, (char *)quest);
                return 1;
            }
            case 9003:
            {
                const char *name = data;
                strcpy(NewFileName, name);
                strcat(NewFileName, g_questListExtension);
                LoadQuest(NewFileName, 1);
                m_questCheckPending = 1;
                g_action.SetInterface(m_slots[0].iface, 5000);
                do
                {
                    m_questAdvanced = 0;
                    CheckQuests();
                } while (m_questAdvanced);
                m_questCheckPending = 0;
                return 1;
            }
            default:
                return 1;
        }
    }
    catch (int e)
    {
        g_log->AppendTrace((void *)e);
        g_log->AppendTrace((void *)g_lcoreProcessMessageName);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_lcoreProcessMessageName);
        throw;
    }
}
